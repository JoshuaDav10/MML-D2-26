"""Two independent worker slices, one checked batch and one final merge."""

import contextlib
import csv
import fcntl
import os

WORKERS = ("claude", "codex")


def allocate(tasks, each):
    selected, seen = [], set()
    for task in tasks:
        if task["Tier"] != "standard" or task["Target"].startswith("rock_neo/"):
            continue
        if task["Leader"] in seen:
            continue
        seen.add(task["Leader"])
        selected.append(task)
        if len(selected) == 2 * each:
            break
    if len(selected) < 2:
        raise ValueError("Need at least two independent stage families.")
    return list(zip((WORKERS[i % 2] for i in range(len(selected))), selected))


def create(world, batch, each):
    path = batch.dir / "pair.csv"
    if path.exists() or any(batch.rows(name) for name in ("attempts", "results", "deferred")):
        raise ValueError("Choose a fresh batch name. Existing assignments are never replaced.")
    plan = allocate(world.tasks, each)
    tmp = path.with_suffix(".tmp")
    with tmp.open("w", newline="") as f:
        out = csv.writer(f)
        out.writerow(["commit", "worker", "leader", "target", "bytes", "unlocks", "miss", "locations"])
        for worker, task in plan:
            family = world.families[task["Leader"]]
            where = " ".join(t["Locations"] for t in family)
            out.writerow([world.head, worker, task["Leader"], task["Target"],
                          task["Bytes"], task["Unlocks"], task["Machine miss"], where])
    tmp.replace(path)
    for worker in WORKERS:
        mine = [t for w, t in plan if w == worker]
        limit = sum(int(t["Unlocks"]) for t in mine)
        print(f"{worker}  {len(mine)} families, up to {limit:,} bytes")
    print(path)
    return 0


def authorize(args, world, batch, worker):
    plan = batch.rows("pair")
    if not plan:
        raise ValueError("Missing assignments. Use pair start with a fresh batch.")
    if any(row["commit"] != world.head for row in plan):
        raise ValueError("This pair belongs to another commit.")
    pending = [w for w in WORKERS if not (batch.dir / (w + ".done")).exists()]
    if args.cmd == "batch":
        if args.action in ("spread", "merge", "replay") and (pending or worker != "lead"):
            raise ValueError("Both workers must finish before the lead spreads, replays or merges.")
        return
    if args.cmd == "auto":
        raise ValueError("Run auto in a separate batch before making assignments.")
    if args.cmd == "pair" and args.action == "status":
        print("Waiting for", ", ".join(pending) or "neither worker")
        return
    if args.cmd in ("switches", "brief"):
        return
    if worker not in pending:
        raise ValueError("Need an active MML_WORKER=claude or MML_WORKER=codex.")
    if args.cmd == "pair":
        return
    import workqueue
    label = workqueue.label(world.row(args.function, args.archive))
    if not any(row["worker"] == worker and label in row["locations"].split() for row in plan):
        raise ValueError("Not assigned to this worker. See pair.csv.")


@contextlib.contextmanager
def session(args, world, batch, worker):
    """All workers can run concurrently. Barriers and merges require quiescence."""
    pair = batch.dir / "pair.csv"
    if args.cmd != "pair" and not pair.exists():
        yield
        return
    exclusive = args.cmd == "pair" or (args.cmd == "batch" and args.action != "status")
    with (batch.dir / "locks/pair").open("a") as guard:
        fcntl.flock(guard, fcntl.LOCK_EX if exclusive else fcntl.LOCK_SH)
        if args.cmd != "pair" or args.action != "start":
            authorize(args, world, batch, worker)
        yield


def copies(world, recorded, target):
    """How many of a group's look-alikes are recorded. A group is finished at all of them."""
    group = [target, *world.family(target)]
    left = sum(x not in recorded for x in group)
    done = f"{len(group) - left}/{len(group)} copies"
    return done if not left or left == len(group) else done + f", {left} LEFT"


def run(args, world, batch):
    if args.action == "start":
        return create(world, batch, args.each)
    if args.action == "done":
        (batch.dir / (os.environ["MML_WORKER"] + ".done")).write_text(world.head + "\n")
    else:
        recorded = batch.recorded()
        deferred = {row["label"] for row in batch.rows("deferred")}
        for row in batch.rows("pair"):
            target = row["target"]
            status = "exact" if target in recorded else "deferred" if target in deferred else "open"
            print(row["worker"], target, status, row["unlocks"], copies(world, recorded, target))
    return 0

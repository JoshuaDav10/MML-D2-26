"""The timeline: what each verified commit added, and when.

./mml verify keeps a record of every commit it verified under .mml/runs. Those folders are
large and get deleted. This module copies the few numbers the timeline needs into
.mml/history.csv, which is small and stays, and joins them with the time and the message of
each commit.
"""

import csv
import json

NUMBERS = [
    "functions", "bytes", "total_functions", "total_bytes",
    "main_functions", "main_bytes", "stage_functions", "stage_bytes",
]  # fmt: skip


def numbers(result):
    """The numbers the timeline keeps from one verified result."""
    c = result["coverage"]
    whole, main, stage = c["combined"], c["engine"], c["unique_stages"]
    return dict(
        functions=whole["functions"], bytes=whole["bytes"],
        total_functions=whole["total_functions"], total_bytes=whole["total_bytes"],
        main_functions=main["functions"], main_bytes=main["bytes"],
        stage_functions=stage["functions"], stage_bytes=stage["bytes"],
    )  # fmt: skip


def records(runs):
    """The numbers of every verified commit that still has a run folder."""
    out = {}
    for path in sorted(runs.glob("*/result.json"), key=lambda p: p.stat().st_mtime):
        try:
            result = json.loads(path.read_text())
            if result.get("mode") == "VERIFIED":
                out[result["commit"]] = numbers(result)
        except (OSError, ValueError, KeyError, TypeError):
            continue  # an unfinished or older record
    return out


def remember(path, fresh):
    """Add fresh records to the kept file. Returns every record, old and new."""
    kept = {}
    if path.is_file():
        with path.open() as f:
            for r in csv.DictReader(f):
                kept[r["commit"]] = {k: int(r[k]) for k in NUMBERS}
    kept.update(fresh)
    tmp = path.with_suffix(".tmp")
    with tmp.open("w", newline="") as f:
        out = csv.writer(f)
        out.writerow(["commit", *NUMBERS])
        for commit in sorted(kept):
            out.writerow([commit, *(kept[commit][k] for k in NUMBERS)])
    tmp.replace(path)
    return kept


def commits(git, head):
    """(commit, time, message) of the history that leads to head, oldest first."""
    text = git("log", "--first-parent", "--reverse", "--format=%H%x09%cI%x09%s", head)
    return [tuple(line.split("\t", 2)) for line in text.splitlines() if line.count("\t") >= 2]


def chapters(path):
    """The milestones written down for the timeline: rows of commit, title, text.

    The commit may be shortened. The text explains in words what happened there, above all
    where the list of functions itself grew. It holds no counts: the page takes those from
    the verified records.
    """
    if not path.is_file():
        return []
    with path.open(newline="") as stream:
        return [row for row in csv.DictReader(stream) if row.get("commit") and row.get("title")]


def steps(kept, log, notes=()):
    """One step for each verified commit in the log, oldest first.

    A step carries what was matched at that commit, how much that is more than at the step
    before, and the messages of the commits since then. The first step has no "added": the
    records start there. "listed" is how much the list of functions itself grew since the
    step before, which makes the share fall without anything being lost. A milestone from
    notes goes to the step of its commit, or to the next verified step after it.
    """
    out, since, due = [], [], []
    for commit, when, subject in log:
        since.append(subject)
        due += [dict(title=n["title"], text=n.get("text", "")) for n in notes
                if commit.startswith(n["commit"])]  # fmt: skip
        if commit not in kept:
            continue
        now = dict(kept[commit], commit=commit, when=when, chapters=due)
        if out:
            now["subjects"] = since
            now["added_functions"] = now["functions"] - out[-1]["functions"]
            now["added_bytes"] = now["bytes"] - out[-1]["bytes"]
            now["listed_functions"] = now["total_functions"] - out[-1]["total_functions"]
            now["listed_bytes"] = now["total_bytes"] - out[-1]["total_bytes"]
        else:
            now["subjects"] = [subject]
            now["added_functions"] = now["added_bytes"] = None
            now["listed_functions"] = now["listed_bytes"] = None
        out.append(now)
        since, due = [], []
    return out


def days(timeline):
    """What each calendar day added, by the date written in each commit."""
    out = {}
    for i, step in enumerate(timeline):
        if step["added_functions"] is None:
            continue
        day = out.setdefault(step["when"][:10], dict(functions=0, bytes=0, steps=0))
        day["functions"] += step["added_functions"]
        day["bytes"] += step["added_bytes"]
        day["steps"] += 1
        day["last"] = i
    return [dict(day=day, **numbers) for day, numbers in sorted(out.items())]

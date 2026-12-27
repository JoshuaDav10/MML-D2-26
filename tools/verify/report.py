"""Write the progress report: what is matched, when it was matched and what is left.

  .mml/report.html   one page. A timeline to scrub through, then every open function with
                     a difficulty and a note. Opens in any browser. Loads nothing from the web.
  .mml/report.csv    the open functions, one row each.
  .mml/history.csv   one row for each verified commit. Kept between runs.

It reads the last verified result and the work queue of the same commit, and compiles
nothing. ./mml queue runs it too, so the page follows every round.
"""

import csv
import datetime
import json
import subprocess as sp

import difficulty
import history
import workqueue
from toolchain import HERE, STATE

PAGE = HERE / "report_page.html"
# Milestones of the timeline, in words. Counts come from the verified records.
CHAPTERS = HERE / "chapters.csv"
MARK = "/*DATA*/null"
UNREAD = "Machine translation. Byte-exact"
# Work the function count does not show and no file measures. Edit here when it changes.
STANDING = [
    ("Check the names in matched code", 2, "not measured",
     "Names of fields and functions in matched code are inferred from how the code uses "
     "them, and two workers sometimes named the same thing differently. A consistency pass "
     "has no effect on the percentage."),
    ("Code outside the measured map", 0, "not measured",
     "Library code from the console's development kit and the boot program are not in any "
     "number here. They are not rated."),
]  # fmt: skip


def register(sub):
    sub.add_parser(
        "report", help="write the page of what is matched, when, and what is left with a difficulty"
    )


def total(rows):
    return sum(r["bytes"] for r in rows)


def other(rated, result, unread):
    """Groundwork and clean-up beside the function count. Rows vanish when their count is zero."""
    def size(rows, lead=""):
        return f"{lead}{len(rows):,} function{'' if len(rows) == 1 else 's'}, {total(rows):,} bytes"

    def of(*kinds):
        return [r for r in rated if r["kind"] in kinds]

    rows = []
    if unread:
        rows.append((
            "Read and name the machine-translated functions", 2, f"{unread:,} functions",
            "They already match byte for byte, so they do not change the percentage. They "
            "still reach fields by raw offset and carry the line \"Machine translation\". "
            "Giving them names and comments is reading work, cheap per function.",
        ))  # fmt: skip
    unsplit = [r for r in rated if r["tier"] == "map-first"]
    if unsplit:
        rows.append((
            "Split the main program's raw assembly into functions", 3, size(unsplit),
            "These are still blocks of raw assembly. Each needs its start and end set and a "
            "C file to live in before anyone can write it. Mostly mechanical, and it must "
            "come first for all of them.",
        ))  # fmt: skip
    if of("main-menu"):
        rows.append((
            "Jump-table support for the main program", 4, size(of("main-menu"), "unblocks "),
            "A stage C file can own the jump tables of its functions. The main program is "
            "built differently and needs its own version. One-time tool work.",
        ))  # fmt: skip
    if of("split"):
        rows.append((
            "Fix the wrong function splits", 2, size(of("split")),
            "The map cuts these at the wrong spot, so nothing can match as mapped. Correct "
            "the stage map. The parked drafts cover the true functions.",
        ))  # fmt: skip
    if of("asm"):
        rows.append((
            "Decide what to do with hand-written assembly", 5, size(of("asm")),
            "Stack swaps, break instructions and hand-tuned loops that C cannot produce. "
            "The likely end state is to keep them as documented assembly.",
        ))  # fmt: skip
    apart = result["coverage"].get("by_hand")
    if apart:
        n = apart["written"]["functions"] + apart["tuned"]["functions"]
        size_ = apart["written"]["bytes"] + apart["tuned"]["bytes"]
        rows.append((
            "Assembly in the original game", 0, f"{n} functions, {size_:,} bytes",
            f"{apart['written']['functions']} routines the original programmers wrote in "
            f"assembly and {apart['tuned']['functions']} that no C reproduces without pinning "
            "registers. They stay assembly, rebuild byte for byte, and are counted apart from "
            "the percentage. The evidence for each is in tools/verify/baseline/AMENDMENTS.md.",
        ))  # fmt: skip
    places, distinct = result["coverage"]["stage_occurrences"], result["coverage"]["unique_stages"]
    extra = (places["total_functions"] - places["functions"]) - (
        distinct["total_functions"] - distinct["functions"]
    )
    if extra > 0:
        rows.append((
            "The same code again in other stage programs", 1, f"{extra:,} more places",
            "Stage programs share a lot of identical code. This page counts each distinct "
            "function once, as the headline number does. The tool carries a finished "
            "function to its other places, so this needs no writing.",
        ))  # fmt: skip
    return [dict(title=t, level=lv, size=s, note=n) for t, lv, s, n in rows + STANDING]


def data(result, rated, timeline, unread, made):
    """Everything the page shows, checked against the verified totals."""
    cover = result["coverage"]
    whole, main, stage = cover["combined"], cover["engine"], cover["unique_stages"]
    if len(rated) != whole["total_functions"] - whole["functions"] or total(rated) != (
        whole["total_bytes"] - whole["bytes"]
    ):
        raise ValueError("The work queue and the verified totals disagree. Run ./mml queue.")
    order = sorted(difficulty.KINDS, key=lambda k: (
        difficulty.KINDS[k][0], -total([r for r in rated if r["kind"] == k]),
    ))  # fmt: skip
    kinds = []
    for k in order:
        rows = [r for r in rated if r["kind"] == k]
        if rows:
            level, title, what, takes = difficulty.KINDS[k]
            kinds.append(dict(id=k, title=title, what=what, takes=takes, level=level,
                              n=len(rows), bytes=total(rows)))  # fmt: skip
    levels = []
    for level, name in difficulty.LEVELS.items():
        rows = [r for r in rated if r["level"] == level]
        levels.append(dict(level=level, name=name, takes=difficulty.TAKES[level],
                           n=len(rows), bytes=total(rows)))  # fmt: skip
    programs = {}
    for r in rated:
        p = programs.setdefault(r["program"], dict(id=r["program"], n=0, bytes=0,
                                                   lv=[0] * 6, ln=[0] * 6))  # fmt: skip
        p["n"] += 1
        p["bytes"] += r["bytes"]
        p["lv"][r["level"]] += r["bytes"]
        p["ln"][r["level"]] += 1
    place = {k: i for i, k in enumerate(order)}
    return dict(
        commit=result["commit"][:7], made=made, verified=result["finished_utc"][:10],
        total=dict(functions=whole["total_functions"], bytes=whole["total_bytes"],
                   done_functions=whole["functions"], done_bytes=whole["bytes"]),
        main=dict(done_bytes=main["bytes"], total_bytes=main["total_bytes"]),
        stage=dict(done_bytes=stage["bytes"], total_bytes=stage["total_bytes"]),
        need=sum(1 for r in rated if r["level"] > 1),
        twins=dict(near=sum(1 for r in rated if r["kind"] == "twin-near"),
                   far=sum(1 for r in rated if r["kind"] == "twin-far")),
        levels=levels, kinds=kinds, kind_order=order,
        programs=sorted(programs.values(), key=lambda p: -p["bytes"]),
        other=other(rated, result, unread),
        rules=[list(rule) for rule in difficulty.RULES],
        history=[dict(s, commit=s["commit"][:7]) for s in timeline],
        days=history.days(timeline),
        rows=[[r["name"], r["program"], r["bytes"], r["instructions"], r["level"],
               place[r["kind"]], r["note"]] for r in rated],
    )  # fmt: skip


def page(shown):
    """The page with its data written in. One file, nothing loaded from anywhere."""
    template = PAGE.read_text()
    if template.count(MARK) != 1:
        raise ValueError(f"{PAGE.name} must hold the data mark exactly once.")
    return template.replace(MARK, json.dumps(shown, separators=(",", ":")).replace("</", "<\\/"))


def main(args, git):
    latest = STATE / "latest.json"
    if not latest.is_file():
        raise ValueError("Run ./mml verify first.")
    result = json.loads(latest.read_text())
    if result.get("mode") != "VERIFIED":
        raise ValueError("The last result is a preview. Run ./mml verify.")
    commit = result["commit"]
    rated = difficulty.rate(workqueue.load(commit), difficulty.parked(STATE))
    fresh = history.records(STATE / "runs")
    fresh[commit] = history.numbers(result)
    kept = history.remember(STATE / "history.csv", fresh)
    timeline = history.steps(kept, history.commits(git, commit), history.chapters(CHAPTERS))
    try:
        found = git("grep", "-c", "-F", UNREAD, commit, "--", "src")
    except sp.CalledProcessError:
        found = ""  # git grep finds nothing
    unread = sum(int(line.rsplit(":", 1)[1]) for line in found.splitlines())
    shown = data(result, rated, timeline, unread, datetime.date.today().isoformat())
    names = {k["id"]: k["title"] for k in shown["kinds"]}
    rated.sort(key=lambda r: (r["level"], shown["kind_order"].index(r["kind"]), -r["bytes"]))
    with (STATE / "report.csv").open("w", newline="") as f:
        out = csv.writer(f)
        out.writerow(["Function", "Program", "Bytes", "Instructions", "Difficulty", "Level",
                      "Kind", "Note"])  # fmt: skip
        for r in rated:
            out.writerow([r["name"], r["program"], r["bytes"], r["instructions"],
                          difficulty.LEVELS[r["level"]], r["level"], names[r["kind"]],
                          r["note"]])  # fmt: skip
    (STATE / "report.html").write_text(page(shown))
    whole = result["coverage"]["combined"]
    print(f"{commit[:12]}  {whole['functions']:,} of {whole['total_functions']:,} functions "
          f"matched, {len(rated):,} left ({total(rated):,} bytes).")  # fmt: skip
    for level in shown["levels"]:
        print(f"  {level['name']:<10} {level['n']:>5,} functions  {level['bytes']:>9,} bytes")
    print(f"  Timeline: {len(timeline)} verified commits.")
    if git("rev-parse", "HEAD") != commit or git("status", "--porcelain"):
        print("STALE  The page describes the last verified commit, not the files as they are now.")
    print("Page:", STATE / "report.html")
    print("List:", STATE / "report.csv")
    return 0

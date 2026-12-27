import csv
import tempfile
import unittest
from pathlib import Path

import difficulty
import history
import report
import workqueue


def task(target="ST05/func_80100000", **over):
    row = dict.fromkeys(workqueue.COLUMNS, "")
    row.update(Target=target, Tier="standard", Reason="try up to two drafts", Leader=target,
               Bytes="160", Instructions="40", Family="1", Unlocks="160")  # fmt: skip
    row.update({k.replace("_", " "): str(v) for k, v in over.items()})
    return row


def result(done, total, done_bytes, total_bytes):
    part = dict(functions=done, total_functions=total, bytes=done_bytes, total_bytes=total_bytes)
    return dict(commit="c" * 40, mode="VERIFIED", finished_utc="2026-01-02T03:04:05+00:00",
                coverage=dict(combined=part, engine=part, unique_stages=part,
                              stage_occurrences=dict(part, total_functions=total + 5)))  # fmt: skip


class DifficultyTests(unittest.TestCase):
    def test_each_kind_of_function_gets_the_first_rule_that_fits(self):
        cases = [
            (task(Tier="reuse", Reason="wait for one verified example"), "", "twin"),
            (task(Tier="hard", Reason="previous miss"), "likely hand-written: odd loop", "asm"),
            (task(Tier="hard", Reason="previous miss"), "Bad function boundary: two halves", "split"),
            (task(Tier="hard", Geometry_ops=3, Computed_jumps=1), "", "chip"),
            (task("rock_neo/func_80012345", Tier="map-first", Instructions=59), "", "raw-s"),
            (task("rock_neo/func_80012345", Tier="map-first", Instructions=60), "", "raw-m"),
            (task("rock_neo/func_80012345", Tier="map-first", Instructions=250), "", "raw-l"),
            (task("rock_neo/func_80012345", Tier="map-first", Computed_jumps=1), "", "main-menu"),
            (task("rock_neo/func_80012345", Tier="hard", Computed_jumps=1), "", "main-menu"),
            (task(Tier="hard", Reason="computed jump", Computed_jumps=1, Instructions=149), "", "menu-s"),
            (task(Tier="hard", Reason="computed jump, many paths", Computed_jumps=1), "", "menu-m"),
            (task(Tier="hard", Reason="computed jump", Computed_jumps=1, Instructions=150), "", "menu-m"),
            (task(Tier="hard", Reason="computed jump", Computed_jumps=2, Instructions=250), "", "menu-l"),
            (task(Tier="hard", Reason="250+ instructions", Instructions=500), "", "huge"),
            (task(Tier="hard", Reason="previous miss"), "registers swapped", "missed"),
            (task(Tier="hard", Reason="250+ instructions", Instructions=300), "", "long"),
            (task(Tier="hard", Reason="many paths, indirect call with complex flow"), "", "long"),
            (task(Tier="hard", Reason="indirect call with complex flow", Instructions=120), "", "tangled"),
            (task(Instructions=99), "", "easy"),
            (task(Instructions=200, Machine_miss=4), "", "easy"),
            (task(Instructions=200, Similar_C="ST00/func_80100100"), "", "easy"),
            (task(Instructions=200, Machine_miss=5), "", "ordinary"),
            (task(Instructions=200, Machine_miss="error"), "", "ordinary"),
        ]  # fmt: skip
        for row, note, expected in cases:
            self.assertEqual(difficulty.kind(row, note), expected, (row["Reason"], note))

    def test_every_level_and_kind_has_its_words(self):
        for name, (level, title, what, takes) in difficulty.KINDS.items():
            self.assertIn(level, difficulty.LEVELS, name)
            self.assertTrue(title and what and takes, name)
        self.assertEqual(set(difficulty.TAKES), set(difficulty.LEVELS))

    def test_a_twin_is_rated_by_the_function_it_waits_for(self):
        hard = task("ST00/func_80100200", Tier="hard", Reason="250+ instructions", Instructions=300)
        easy = task("ST00/func_80100300")
        rows = difficulty.rate([
            hard, easy,
            task("ST01/func_80100400", Tier="reuse", Leader="ST00/func_80100200"),
            task("ST01/func_80100500", Tier="reuse", Leader="ST00/func_80100300"),
        ], {})  # fmt: skip
        self.assertEqual([r["kind"] for r in rows], ["long", "easy", "twin-far", "twin-near"])
        self.assertEqual([r["level"] for r in rows], [4, 2, 1, 1])
        self.assertIn("Twin of ST00/func_80100200, which is hard", rows[2]["note"])
        self.assertEqual((rows[3]["program"], rows[3]["name"]), ("ST01", "func_80100500"))

    def test_the_note_carries_what_a_worker_wrote_and_the_head_start(self):
        row = task(Tier="hard", Reason="previous miss", Machine_miss=3, Family=3, Unlocks=480)
        text = difficulty.rate([row], {row["Target"]: "v0 and v1 are swapped"})[0]["note"]
        self.assertIn("Automatic draft was 3 instructions off: start from it.", text)
        self.assertIn("Has 2 twins: matching it gives 480 bytes in all.", text)
        self.assertTrue(text.endswith("Parked draft, with the worker's note: v0 and v1 are swapped"))

    def test_parked_notes_are_read_from_every_batch(self):
        with tempfile.TemporaryDirectory() as tmp:
            for batch, note in (("a", "first\n  try"), ("b", "second")):
                folder = Path(tmp) / "batches" / batch
                folder.mkdir(parents=True)
                with (folder / "deferred.csv").open("w", newline="") as f:
                    out = csv.writer(f)
                    out.writerows([["label", "who", "note"], [f"ST00/func_{batch}", "w1", note]])
            self.assertEqual(difficulty.parked(Path(tmp)),
                             {"ST00/func_a": "first try", "ST00/func_b": "second"})  # fmt: skip


class HistoryTests(unittest.TestCase):
    KEPT = {
        "a": dict(dict.fromkeys(history.NUMBERS, 0), functions=10, bytes=100),
        "c": dict(dict.fromkeys(history.NUMBERS, 0), functions=25, bytes=260),
        "d": dict(dict.fromkeys(history.NUMBERS, 0), functions=25, bytes=260),
        "z": dict(dict.fromkeys(history.NUMBERS, 0), functions=99, bytes=999),  # another history
    }
    LOG = [
        ("0", "2026-01-01T09:00:00-06:00", "before the records"),
        ("a", "2026-01-01T10:00:00-06:00", "first verified"),
        ("b", "2026-01-01T23:00:00-06:00", "not verified"),
        ("c", "2026-01-02T01:00:00-06:00", "match fifteen"),
        ("d", "2026-01-02T02:00:00-06:00", "notes only"),
    ]

    def test_a_step_is_what_a_verified_commit_added_since_the_one_before(self):
        steps = history.steps(self.KEPT, self.LOG)
        self.assertEqual([s["commit"] for s in steps], ["a", "c", "d"])
        self.assertEqual(steps[0]["subjects"], ["first verified"])
        self.assertIsNone(steps[0]["added_functions"])
        self.assertEqual(steps[1]["subjects"], ["not verified", "match fifteen"])
        self.assertEqual((steps[1]["added_functions"], steps[1]["added_bytes"]), (15, 160))
        self.assertEqual((steps[2]["added_functions"], steps[2]["added_bytes"]), (0, 0))

    def test_a_step_says_how_much_the_list_itself_grew(self):
        kept = {
            "a": dict(self.KEPT["a"], total_functions=10, total_bytes=100),
            "c": dict(self.KEPT["c"], total_functions=40, total_bytes=400),
        }
        steps = history.steps(kept, self.LOG)
        self.assertIsNone(steps[0]["listed_functions"])
        self.assertEqual((steps[1]["listed_functions"], steps[1]["listed_bytes"]), (30, 300))

    def test_a_milestone_goes_to_its_commit_or_to_the_next_verified_one(self):
        notes = [
            dict(commit="b", title="listed more", text="why"),
            dict(commit="d", title="done", text=""),
            dict(commit="q", title="another history", text=""),
        ]
        steps = history.steps(self.KEPT, self.LOG, notes)
        self.assertEqual(steps[0]["chapters"], [])
        self.assertEqual(steps[1]["chapters"], [dict(title="listed more", text="why")])
        self.assertEqual([c["title"] for c in steps[2]["chapters"]], ["done"])

    def test_milestones_are_read_from_a_file_and_a_missing_file_is_none(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "chapters.csv"
            self.assertEqual(history.chapters(path), [])
            path.write_text('commit,title,text\nabc1234,First,"One, two"\n,no commit,x\n')
            self.assertEqual(history.chapters(path), [dict(commit="abc1234", title="First", text="One, two")])

    def test_the_project_s_milestones_name_commits_and_carry_no_counts(self):
        rows = history.chapters(report.CHAPTERS)
        self.assertTrue(rows)
        for row in rows:
            self.assertRegex(row["commit"], r"^[0-9a-f]{7,40}$")
            # "12 programs" and "100%" are names here, not measurements. A count would rot.
            self.assertNotRegex((row["text"] + row["title"]).replace("100%", ""), r"\d[\d,]{2,}")

    def test_days_add_up_the_steps_by_the_date_in_the_commit(self):
        days = history.days(history.steps(self.KEPT, self.LOG))
        self.assertEqual(days, [dict(day="2026-01-02", functions=15, bytes=160, steps=2, last=2)])

    def test_records_stay_after_their_run_folder_is_gone(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "history.csv"
            history.remember(path, {"a": self.KEPT["a"]})
            kept = history.remember(path, {"c": self.KEPT["c"]})
            self.assertEqual(kept, {"a": self.KEPT["a"], "c": self.KEPT["c"]})

    def test_only_finished_verified_results_count(self):
        with tempfile.TemporaryDirectory() as tmp:
            for name, text in (("good", None), ("preview", "STAGED PREVIEW"), ("broken", "")):
                folder = Path(tmp) / name
                folder.mkdir()
                if text == "":
                    (folder / "result.json").write_text("{")
                    continue
                made = result(3, 9, 30, 90)
                made.update(commit=name, mode=text or "VERIFIED")
                (folder / "result.json").write_text(report.json.dumps(made))
            found = history.records(Path(tmp))
            self.assertEqual(list(found), ["good"])
            self.assertEqual((found["good"]["functions"], found["good"]["total_bytes"]), (3, 90))


class ReportTests(unittest.TestCase):
    def rated(self):
        return difficulty.rate([
            task("ST00/func_80100200", Tier="hard", Reason="250+ instructions", Instructions=300, Bytes=1200),
            task("ST01/func_80100400", Tier="reuse", Leader="ST00/func_80100200", Bytes=1200),
            task("rock_neo/func_80012345", Tier="map-first", Reason="assembly block", Bytes=96, Instructions=24),
        ], {})  # fmt: skip

    def test_the_page_data_adds_up_to_the_verified_totals(self):
        shown = report.data(result(7, 10, 5000, 7496), self.rated(), [], 4, "2026-01-03")
        self.assertEqual(sum(level["n"] for level in shown["levels"]), 3)
        self.assertEqual(sum(level["bytes"] for level in shown["levels"]), 2496)
        self.assertEqual(sum(k["bytes"] for k in shown["kinds"]), 2496)
        self.assertEqual([k["id"] for k in shown["kinds"]], ["twin-far", "raw-s", "long"])
        self.assertEqual((shown["need"], shown["twins"]), (2, dict(near=0, far=1)))
        self.assertEqual(shown["programs"][0]["id"], "ST00")
        self.assertEqual(shown["rows"][2][:6], ["func_80012345", "rock_neo", 96, 24, 3,
                                                 shown["kind_order"].index("raw-s")])  # fmt: skip
        titles = [row["title"] for row in shown["other"]]
        self.assertIn("Read and name the machine-translated functions", titles)
        self.assertIn("Split the main program's raw assembly into functions", titles)
        self.assertIn("The same code again in other stage programs", titles)
        self.assertNotIn("Decide what to do with hand-written assembly", titles)

    def test_a_queue_from_other_totals_is_refused(self):
        with self.assertRaisesRegex(ValueError, "disagree"):
            report.data(result(7, 10, 5000, 9999), self.rated(), [], 0, "2026-01-03")

    def test_the_page_is_one_file_that_loads_nothing(self):
        template = report.PAGE.read_text()
        self.assertEqual(template.count(report.MARK), 1)
        for word in ("<link", "<script src", "<img", "<iframe", "@import", "url(", "fetch(", "XMLHttpRequest"):
            self.assertNotIn(word, template)
        self.assertEqual(template.count("http"), 1)  # the name of the drawing language, not a link
        made = report.page(dict(note="</script><b>"))
        self.assertIn('{"note":"<\\/script><b>"}', made)
        self.assertNotIn(report.MARK, made)


if __name__ == "__main__":
    unittest.main()

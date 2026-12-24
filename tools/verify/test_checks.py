"""Negative controls for reporting and input checks. No disc required."""

import contextlib
import io
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import cli
from toolchain import installed_hash


class Checks(unittest.TestCase):
    def setUp(self):
        t = tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        self.root = Path(t.name)
        for field, value in [
            ("STATE", self.root),
            ("LATEST", self.root / "latest.json"),
        ]:
            p = patch.object(cli, field, value)
            p.start()
            self.addCleanup(p.stop)
        cli.write_json(cli.LATEST, dict(commit="abc"))

    def show(self, head="abc", dirty=""):
        with (
            patch.object(cli, "current_head", return_value=head),
            patch.object(cli, "dirty", return_value=dirty),
            patch.object(cli, "report_line"),
            contextlib.redirect_stdout(io.StringIO()),
        ):
            return cli.status()

    def test_only_current_clean_pass_is_fresh(self):
        self.assertEqual(self.show(), 0)
        self.assertEqual(self.show(head="def"), 1)
        self.assertEqual(self.show(dirty=" M src/foo.c"), 1)

    def test_interruption_cannot_hide_behind_old_pass(self):
        cli.write_json(
            self.root / "last-attempt.json", dict(commit="abc", state="incomplete")
        )
        self.assertEqual(self.show(), 1)

    def test_invalid_disc_data(self):
        with self.assertRaisesRegex(ValueError, "Wrong input"):
            cli.check_input(cli.LATEST, "0" * 40)
        with self.assertRaisesRegex(ValueError, "Missing"):
            cli.check_input(self.root / "unknown", "0" * 40)

    def test_install_tree_detects_renames_and_edits(self):
        start = installed_hash(self.root)
        moved = cli.LATEST.rename(self.root / "moved")
        self.assertNotEqual(start, installed_hash(self.root))
        moved.rename(cli.LATEST)
        cli.LATEST.write_text("changed")
        self.assertNotEqual(start, installed_hash(self.root))

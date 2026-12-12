#!/usr/bin/env python3
"""Tests for tools/crossport_tool.py on synthetic donors — no game data."""
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import crossport_tool as cp


class TableTest(unittest.TestCase):
    def test_read_table_skips_prose_comments(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "t.tsv"
            path.write_text(
                "# prose line without any tabs\n# symbol\tname\nfunc_A\tAlpha\n",
                encoding="utf-8")
            cols, rows = cp.read_table(path)
            self.assertEqual(cols, ["symbol", "name"])
            self.assertEqual(rows[0]["name"], "Alpha")

    def test_matched_names_reads_positional_columns(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "map.tsv"
            path.write_text(
                "# prose comment\n"
                "func_A\tsrc/a.c\tmatch\tfunc_A\tmain:core.text:0:4\t100.00\n"
                "func_B\tsrc/b.c\tnear\tfunc_B\tmain:core.text:8:4\t90.00\n",
                encoding="utf-8")
            self.assertEqual(cp.matched_names(path), {"func_A"})


class DonorTest(unittest.TestCase):
    def donor(self, tmp):
        d = Path(tmp)
        for sub in ("config/pal/levels", "config/pal/boot", "src/levels/shared"):
            (d / sub).mkdir(parents=True)
        (d / "config" / "pal" / "levels" / "functions.tsv").write_text(
            "# name\tkind\tsize\tfingerprint\tlevels\tplaces\n"
            "func_L00_00000100\tshared\t32\tabcd1234abcd1234\t2\t00:00000100,01:00000200\n"
            "func_L00_00000200\tlevel\t8\teeee0000eeee0000\t1\t00:00000200\n",
            encoding="utf-8")
        (d / "config" / "pal" / "boot" / "functions.tsv").write_text(
            "# name\taddress\tsize\nfunc_00000100\t00000100\t32\n", encoding="utf-8")
        (d / "config" / "names.tsv").write_text(
            "# prose about names, no tabs\n"
            "# symbol\tname\ttier\tsource\tevidence\talternatives\n"
            "func_L00_00000100\tDrawWidget\trecovered\ttest\t\t\n",
            encoding="utf-8")
        (d / "src" / "levels" / "shared" / "a.c").write_text(
            "extern void DrawWidget(int);\n"
            "void DrawWidget(int x) {\n}\n",
            encoding="utf-8")
        return d

    def test_build_index_joins_names_paths_and_boot(self):
        with tempfile.TemporaryDirectory() as tmp:
            index = cp.build_index(self.donor(tmp), "pal")
            self.assertIn("abcd1234abcd1234", index["by_fingerprint"])
            self.assertEqual(index["names"]["func_L00_00000100"], "DrawWidget")
            # the definition is found even though the extern line names it first
            self.assertEqual(index["paths"]["func_L00_00000100"],
                             "src/levels/shared/a.c")
            self.assertEqual(len(index["boot"]), 1)

    def test_candidate_rows_reports_status_and_min_size(self):
        with tempfile.TemporaryDirectory() as tmp:
            d = self.donor(tmp)
            index = cp.build_index(d, "pal")
            row = {"name": "func_L00_00000900", "size": "32",
                   "fingerprint": "abcd1234abcd1234"}
            cands = cp.candidate_rows(index, row, d)
            self.assertEqual(len(cands), 1)
            self.assertEqual(cands[0]["status"], "exact")
            self.assertEqual(cands[0]["donor_name"], "DrawWidget")
            smaller = dict(row, size="16")
            self.assertEqual(cp.candidate_rows(index, smaller, d)[0]["status"], "fp-only")
            self.assertEqual(cp.candidate_rows(index, smaller, d, min_size=32), [])

    def test_extern_only_symbol_is_not_adaptable(self):
        with tempfile.TemporaryDirectory() as tmp:
            d = Path(tmp)
            (d / "config" / "pal" / "levels").mkdir(parents=True)
            (d / "config" / "pal" / "levels" / "functions.tsv").write_text(
                "# name\tkind\tsize\tfingerprint\tlevels\tplaces\n"
                "func_L00_00000100\tshared\t32\tabcd1234abcd1234\t1\t00:00000100\n",
                encoding="utf-8")
            (d / "src").mkdir()
            (d / "src" / "user.c").write_text(
                "extern void func_L00_00000100(int);\n"
                "void caller(void) {\n    func_L00_00000100(1);\n}\n",
                encoding="utf-8")
            index = cp.build_index(d, "pal")
            # the mention is still reported, but honestly as "unknown", not "c"
            self.assertEqual(index["paths"]["func_L00_00000100"], "src/user.c")
            self.assertEqual(index["kinds"]["func_L00_00000100"], "unknown")

    def test_prototype_only_is_not_a_definition(self):
        with tempfile.TemporaryDirectory() as tmp:
            d = Path(tmp)
            (d / "config" / "pal" / "levels").mkdir(parents=True)
            (d / "config" / "pal" / "levels" / "functions.tsv").write_text(
                "# name\tkind\tsize\tfingerprint\tlevels\tplaces\n"
                "func_L00_00000100\tshared\t32\tabcd1234abcd1234\t1\t00:00000100\n",
                encoding="utf-8")
            (d / "src").mkdir()
            (d / "src" / "proto.c").write_text(
                "void func_L00_00000100(void);\n"
                "void user(void) {\n    func_L00_00000100();\n}\n",
                encoding="utf-8")
            index = cp.build_index(d, "pal")
            # a prototype mentions the symbol but does not define it
            self.assertEqual(index["paths"]["func_L00_00000100"], "src/proto.c")
            self.assertEqual(index["kinds"]["func_L00_00000100"], "unknown")

    def test_asm_marker_kind(self):
        with tempfile.TemporaryDirectory() as tmp:
            d = Path(tmp)
            (d / "config" / "pal" / "levels").mkdir(parents=True)
            (d / "config" / "pal" / "levels" / "functions.tsv").write_text(
                "# name\tkind\tsize\tfingerprint\tlevels\tplaces\n"
                "func_L00_00000100\tshared\t32\tabcd1234abcd1234\t1\t00:00000100\n",
                encoding="utf-8")
            (d / "src").mkdir()
            (d / "src" / "marker.c").write_text(
                'ASM_FUNC("asm/game", func_L00_00000100);\n', encoding="utf-8")
            index = cp.build_index(d, "pal")
            self.assertEqual(index["kinds"]["func_L00_00000100"], "asm")

    def test_rank_matches_picks_biggest_donor_first(self):
        rows = [
            {"rac4_name": "func_A", "donor_size": 8, "donor_func": "d1"},
            {"rac4_name": "func_A", "donor_size": 64, "donor_func": "d2"},
            {"rac4_name": "func_B", "donor_size": 32, "donor_func": "d3"},
        ]
        ranked, counts = cp.rank_matches(rows)
        self.assertEqual([r["donor_func"] for r in ranked], ["d2", "d3"])
        self.assertEqual(counts, {"func_A": 2, "func_B": 1})

    def test_donor_label_strips_download_suffix(self):
        self.assertEqual(cp.donor_label(Path("rac2-decomp-master")), "OpenRAC/rac2-decomp")
        self.assertEqual(cp.donor_label(Path("rac3-decomp")), "OpenRAC/rac3-decomp")


if __name__ == "__main__":
    unittest.main()
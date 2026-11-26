#!/usr/bin/env python3
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
#
# The PPL is free software; you can redistribute it and/or modify it
# under the terms of the GNU Affero General Public License as published by
# the Free Software Foundation; version 3 of the License only.
#
# The PPL is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
# License for more details.
#
# You should have received a copy of the GNU Affero General Public License
# along with this program; if not, see <https://www.gnu.org/licenses/>.

"""Check the authoritative specification index used by every API manual."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import unittest

PERL = sys.argv.pop(1) if len(sys.argv) > 1 else "perl"
GENERATOR = Path(__file__).resolve().parents[1] / "requirements_to_doxygen.pl"


class RequirementRegistry(unittest.TestCase):
    def invoke(self, texts):
        with tempfile.TemporaryDirectory(prefix="PPL specifications ") as work:
            paths = []
            for number, text in enumerate(texts):
                path = Path(work) / (str(number) + ".sdoc")
                path.write_bytes(text.encode("utf-8"))
                paths.append(str(path))
            return subprocess.run([PERL, str(GENERATOR), *paths],
                                  text=True, capture_output=True)

    def test_deterministic_unicode_and_comment_safe_titles(self):
        texts = ["[SW_SPEC]\nUID: PPL-SPEC-900002\nTITLE: λ <T> & */ @x\\n\n",
                 "[SW_SPEC]\r\nUID: PPL-SPEC-900001\r\nTITLE: First\r\n"]
        first = self.invoke(texts)
        second = self.invoke(list(reversed(texts)))
        self.assertEqual(first.returncode, 0, first.stderr)
        self.assertEqual(first.stdout, second.stdout)
        self.assertLess(first.stdout.index("900001"), first.stdout.index("900002"))
        self.assertIn("λ &lt;T&gt; &amp; &#42;/ &#64;x&#92;n", first.stdout)

    def test_duplicate_id_is_rejected(self):
        record = "[SW_SPEC]\nUID: PPL-SPEC-900001\nTITLE: First\n"
        result = self.invoke([record, record])
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("duplicate specification", result.stderr)

    def test_duplicate_higher_level_identifiers_are_rejected(self):
        for kind in ("HLR", "LLR"):
            with self.subTest(kind=kind):
                record = f"[{kind}]\nUID: PPL-{kind}-900001\nTITLE: First\n"
                result = self.invoke([record, record])
                self.assertNotEqual(result.returncode, 0)
                self.assertIn(f"duplicate requirement PPL-{kind}-900001", result.stderr)

    def test_all_higher_level_requirements_are_navigation_links(self):
        root = Path(__file__).resolve().parent
        paths = sorted([*root.glob("hlr/*.sdoc"), *root.glob("llr/*.sdoc")])
        expected = {uid for path in paths for uid in re.findall(
            r"^UID: (PPL-(?:HLR|LLR)-\d+)\s*$", path.read_text(), re.M)}
        self.assertTrue(expected)
        result = subprocess.run([PERL, str(GENERATOR), *map(str, paths)],
                                text=True, capture_output=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertNotRegex(result.stdout, r"\\requirement PPL-(?:HLR|LLR)-")
        actual = re.findall(r"\[(PPL-(?:HLR|LLR)-\d+)\]", result.stdout)
        self.assertEqual(set(actual), expected)
        self.assertEqual(len(actual), len(expected))

    def test_incomplete_or_empty_input_is_rejected(self):
        for text in ["[SW_SPEC]\nUID: PPL-SPEC-900001\n", "[DOCUMENT]\nTITLE: Empty\n"]:
            with self.subTest(text=text):
                self.assertNotEqual(self.invoke([text]).returncode, 0)

    def test_higher_levels_are_navigation_only(self):
        result = self.invoke([
            "[HLR]\nUID: PPL-HLR-900001\nTITLE: Capability\n",
            "[LLR]\nUID: PPL-LLR-900001\nTITLE: Behavior\n",
            "[SW_SPEC]\nUID: PPL-SPEC-900001\nTITLE: Contract\n"])
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(re.findall(r"\\requirement (PPL-\w+-\d+)", result.stdout),
                         ["PPL-SPEC-900001"])
        for uid in ("PPL-HLR-900001", "PPL-LLR-900001", "PPL-SPEC-900001"):
            self.assertIn("requirements/index.html#" + uid, result.stdout)
        self.assertIn(r"\page ppl_requirement_hierarchy", result.stdout)

    def test_wrong_level_and_noncanonical_identifiers_are_rejected(self):
        for kind, uid in [("SW_SPEC", "PPL-LLR-900001"),
                          ("HLR", "PPL-HLR-1"),
                          ("LLR", "PPL-LLR-9000001")]:
            with self.subTest(kind=kind, uid=uid):
                self.assertNotEqual(self.invoke([
                    "[%s]\nUID: %s\nTITLE: Wrong\n" % (kind, uid)
                ]).returncode, 0)

    def test_all_authoritative_specifications_are_registered(self):
        paths = sorted(Path(__file__).resolve().parent.rglob("*.sdoc"))
        expected = set()
        for path in paths:
            expected.update(re.findall(r"^UID: (PPL-SPEC-\d+)\s*$", path.read_text(), re.M))
        result = subprocess.run([PERL, str(GENERATOR), *map(str, paths)],
                                text=True, capture_output=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        actual = re.findall(r"\\requirement (PPL-SPEC-\d+)", result.stdout)
        self.assertEqual(set(actual), expected)
        self.assertEqual(len(actual), len(expected))


if __name__ == "__main__":
    unittest.main()

#!/usr/bin/env python3
# Check parser-only test-source transformations and original line positions.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
#
# The PPL is free software; you can redistribute it and/or modify it under
# the terms of the GNU Affero General Public License as published by the Free
# Software Foundation; version 3 of the License only.
#
# The PPL is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
# more details. A copy is available in the project's COPYING file.

import os
from pathlib import Path
import runpy
import unittest


FILTER = Path(os.environ.get(
    "PPL_FILTER_UNDER_TEST", Path(__file__).with_name("doxygen_test_filter.py")))
API = runpy.run_path(str(FILTER))


class TestSourceFilter(unittest.TestCase):
    def test_non_test_sources_are_unchanged(self):
        source = b'namespace { auto text=R"(one\ntwo)"; }\n'
        for path in ("src/a.cc", "tests/a.hh", "documentation/test.dox"):
            with self.subTest(path=path):
                self.assertEqual(API["filter_source"](source, path), source)

    def test_raw_literal_prefixes_keep_all_following_positions(self):
        for prefix in (b'R"', b'u8R"', b'uR"', b'UR"', b'LR"'):
            with self.subTest(prefix=prefix):
                raw = prefix + b'TAG(first\r\n\nnamespace { @verifies fake; }\nlast)TAG"'
                source = (b'void first() { auto value=' + raw + b'; }\n'
                          b'/*! @verifies PPL-SPEC-900001 */\n'
                          b'bool second() { return true; }\n')
                filtered = API["filter_source"](source, "tests/a.cc")
                first = source.index(prefix)
                last = first + len(raw)
                expected = (source[:first] + b'""' + bytes(
                    byte if byte in (10, 13) else 32
                    for byte in source[first + 2:last]) + source[last:])
                self.assertEqual(filtered, expected)
                self.assertEqual(filtered.index(b'bool second'), source.index(b'bool second'))
                self.assertEqual(filtered.count(b'\n'), source.count(b'\n'))
                self.assertIn(b'/*! @verifies PPL-SPEC-900001 */', filtered)

    def test_namespace_identity_ignores_literal_and_comment_contents(self):
        source = (b'// namespace { is a comment\n'
                  b'namespace {\n auto text=R"(namespace {\n})";\n'
                  b'const char* ordinary="namespace {";\n}\n')
        first = API["filter_source"](source, "tests/one/a.cc")
        second = API["filter_source"](source, "tests/two/a.cc")
        self.assertNotEqual(first, second)
        self.assertEqual(first.count(b'ppl_doxygen_anonymous_tu_'), 1)
        self.assertIn(b'// namespace { is a comment', first)
        self.assertIn(b'ordinary="namespace {"', first)
        self.assertEqual(first.count(b'\n'), source.count(b'\n'))


if __name__ == "__main__":
    unittest.main()

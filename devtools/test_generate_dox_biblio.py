#!/usr/bin/env python3
# Copyright (C) 2026 BUGSENG srl (https://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
#
# The PPL is free software: you can redistribute it and/or modify it under
# the terms of the GNU Affero General Public License as published by the
# Free Software Foundation, version 3 only.
#
# The PPL is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public
# License for more details.
#
# You should have received a copy of the GNU Affero General Public License
# along with the PPL. If not, see <https://www.gnu.org/licenses/>.
"""Exercise bibliography publication without requiring bibtex2html."""
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

HERE = Path(__file__).resolve().parent
HTML = '''<table>
<tr><td>[<a name="Paper">Pap26</a>]</td><td>
Example paper.
[&nbsp;<a href="https://doi.org/10.1/example">DOI</a>&nbsp;]
</td></tr>
</table>
'''


class GenerateBibliography(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory(prefix='ppl-bibliography-test-')
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)
        self.tools = self.root / 'tools with spaces'
        self.tools.mkdir()
        self.bin = self.root / 'bin'
        self.bin.mkdir()
        self.cwd = self.root / 'unrelated working directory'
        self.cwd.mkdir()
        self.source = self.root / 'papers with spaces.bib'
        self.source.write_text('@article{Paper, title={Example}, year={2026}}\n')
        self.output = self.cwd / 'papers with spaces.dox'
        self.output.write_text('PREVIOUS OUTPUT\n')
        for name in ['generate_dox_biblio.sh', 'generate_dox_biblio.sed']:
            shutil.copyfile(HERE / name, self.tools / name)
        converter = self.bin / 'bibtex2html'
        converter.write_text('#!' + sys.executable + '\n' +
            'import os, pathlib, sys\n' +
            'assert sys.argv[-1] == "bibliography.bib"\n' +
            'assert pathlib.Path(sys.argv[-1]).read_text().startswith("@article")\n' +
            'if os.environ.get("FAIL_GENERATOR"): sys.exit(17)\n' +
            'if os.environ.get("CHANGE_SOURCE"): pathlib.Path(os.environ["CHANGE_SOURCE"]).write_text("changed")\n' +
            'if not os.environ.get("EMPTY_GENERATOR"): print(' + repr(HTML) + ')\n')
        converter.chmod(0o755)
        self.env = dict(os.environ, PATH=str(self.bin) + os.pathsep + os.environ['PATH'],
                        PYTHONDONTWRITEBYTECODE='1')

    def run_helper(self):
        result = subprocess.run(['/bin/sh', str(self.tools / 'generate_dox_biblio.sh'), str(self.source)],
                                cwd=self.cwd, env=self.env, text=True, capture_output=True)
        self.assertEqual(list(self.cwd.glob('.ppl-dox-biblio.*')), [])
        return result

    def assert_preserved(self):
        self.assertEqual(self.output.read_text(), 'PREVIOUS OUTPUT\n')

    def test_success_with_spaces_from_unrelated_directory(self):
        (self.cwd / 'generate_dox_biblio.sed').write_text('INVALID SED\n')
        self.assertEqual(self.run_helper().returncode, 0)
        result = self.output.read_text()
        self.assertIn('\\anchor Pap26', result)
        self.assertIn('Example paper.', result)
        self.assertIn('href="https://doi.org/10.1/example">10.1/example</a>', result)
        self.assertIn('</DL>', result)

    def test_preserves_existing_permissions(self):
        self.output.chmod(0o600)
        self.assertEqual(self.run_helper().returncode, 0)
        self.assertEqual(self.output.stat().st_mode & 0o777, 0o600)

    def test_generator_failure(self):
        self.env['FAIL_GENERATOR'] = '1'
        self.assertEqual(self.run_helper().returncode, 17)
        self.assert_preserved()

    def test_generator_failure_without_previous_output(self):
        self.output.unlink()
        self.env['FAIL_GENERATOR'] = '1'
        self.assertEqual(self.run_helper().returncode, 17)
        self.assertFalse(self.output.exists())

    def test_conversion_failure(self):
        sed = self.bin / 'sed'
        sed.write_text('#!/bin/sh\nexit 23\n')
        sed.chmod(0o755)
        self.assertEqual(self.run_helper().returncode, 23)
        self.assert_preserved()

    def test_empty_generator_output(self):
        self.env['EMPTY_GENERATOR'] = '1'
        self.assertNotEqual(self.run_helper().returncode, 0)
        self.assert_preserved()

    def test_missing_conversion_rules(self):
        (self.tools / 'generate_dox_biblio.sed').unlink()
        self.assertNotEqual(self.run_helper().returncode, 0)
        self.assert_preserved()

    def test_changed_source(self):
        self.env['CHANGE_SOURCE'] = str(self.source)
        self.assertNotEqual(self.run_helper().returncode, 0)
        self.assert_preserved()

    def test_output_symlink(self):
        target = self.root / 'important output'
        target.write_text('KEEP\n')
        self.output.unlink()
        self.output.symlink_to(target)
        self.assertNotEqual(self.run_helper().returncode, 0)
        self.assertTrue(self.output.is_symlink())
        self.assertEqual(target.read_text(), 'KEEP\n')

    def test_output_directory(self):
        self.output.unlink()
        self.output.mkdir()
        self.assertNotEqual(self.run_helper().returncode, 0)
        self.assertEqual(list(self.output.iterdir()), [])

    def test_missing_input(self):
        self.source.unlink()
        self.assertNotEqual(self.run_helper().returncode, 0)
        self.assert_preserved()


if __name__ == '__main__':
    unittest.main()

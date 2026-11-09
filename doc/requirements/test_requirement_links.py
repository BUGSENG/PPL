#!/usr/bin/env python3
# Check requirement-link publication against independent synthetic XML/HTML fixtures.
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

"""Check exact XML ownership and safe publication of requirement links."""

import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
import xml.etree.ElementTree as ET


ADAPTER = Path(__file__).resolve().with_name("repair_doxygen_requirements_html.py")
# Keep fixture identifiers separate from the library's requirements.
UIDS = tuple("PPL-SPEC-%06d" % number for number in range(900001, 900005))


def encoded_uid(uid):
    return "requirement_" + "".join(
        "_" + character.lower() if character.isupper() else character
        for character in uid)


def snapshot(directory):
    return {str(path.relative_to(directory)): path.read_bytes()
            for path in directory.rglob("*") if path.is_file()}


def write_fixture(directory):
    """Make four contracts with overload, global-main and compound owners."""
    xml = directory / "xml"
    html = directory / "html"
    xml.mkdir(parents=True)
    html.mkdir()
    associations = (
        (UIDS[0], "satisfiedby", (("classN_1a1", "N::f"),
                                     ("classN_1a2", "N::f"))),
        (UIDS[1], "verifiedby", (("one_8cc_1a1", "main"),
                                    ("two_8cc_1a1", "main"))),
        (UIDS[2], "satisfiedby", (("classWhole", "Whole"),)),
        (UIDS[3], "verifiedby", (("dup_8cc_1a1", "test"),)),
    )
    requirements = ET.Element("doxygen")
    compounds = {}
    for uid, kind, owners in associations:
        requirement = ET.SubElement(requirements, "requirement", refid=uid)
        for refid, name in owners:
            ET.SubElement(requirement, kind, refid=refid)
            compound = refid.rsplit("_1", 1)[0] if "_1" in refid else refid
            compounds.setdefault(compound, []).append((uid, kind, refid, name))
    ET.ElementTree(requirements).write(xml / "requirements.xml", encoding="utf-8")
    index = ET.Element("doxygenindex")
    for compound, owners in compounds.items():
        ET.SubElement(index, "compound", refid=compound)
        document = ET.Element("doxygen")
        for uid, kind, refid, name in owners:
            if compound == "dup_8cc":
                declaration = ET.SubElement(document, "memberdef", id=refid)
                ET.SubElement(declaration, "qualifiedname").text = "unassociated declaration"
            whole_compound = refid == compound
            owner = ET.SubElement(document,
                                  "compounddef" if whole_compound else "memberdef",
                                  id=refid)
            ET.SubElement(owner, "compoundname" if whole_compound
                          else "qualifiedname").text = name
            if not whole_compound:
                ET.SubElement(owner, "argsstring").text = "(int)"
            relation = ET.SubElement(owner, "satisfies" if kind == "satisfiedby"
                                     else "verifies")
            ET.SubElement(relation, "requirement", refid=encoded_uid(uid))
        ET.ElementTree(document).write(xml / (compound + ".xml"), encoding="utf-8")
        anchors = "".join('<a id="%s"></a>' % refid.rsplit("_1", 1)[1]
                          for _, _, refid, _ in owners if refid != compound)
        backlinks = "".join('<a href="requirements.html#%s">%s</a>' % (uid, uid)
                            for uid, _, _, _ in owners)
        (html / (compound + ".html")).write_text(anchors + backlinks + "\n")
    ET.ElementTree(index).write(xml / "index.xml", encoding="utf-8")
    native = (
        'header preserved\n'
        '<tr><td><a class="anchor" id="%s"></a>contract <code>f</code></td>'
        '<td><div class="satisfiedby">Satisfied by '
        '<a class="el" title="first" href="classN.html#a1">N::f(int)</a> and '
        '<a class="el" title="second" href="classN.html#a1">N::f(double)</a>.'
        '</div></td></tr>\n'
        '<tr><td><a class="anchor" id="%s"></a>test</td>'
        '<td><div class="verifiedby">Verified by '
        '<a href="one_8cc.html#a1">one main</a> and '
        '<a href="one_8cc.html#a1">two main</a>.</div></td></tr>\n'
        '<tr><td><a class="anchor" id="%s"></a>compound</td>'
        '<td><div class="satisfiedby">Satisfied by Whole.</div></td></tr>\n'
        '<tr><td><a class="anchor" id="%s"></a>duplicate declaration</td>'
        '<td><div class="verifiedby">Verified by '
        '<a title="leave intact" href="dup_8cc.html#a1">original label</a>.'
        '</div></td></tr>\n'
        'footer preserved\n'
    ) % UIDS
    (html / "requirements.html").write_text(native)
    return native


class RequirementLinks(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory(prefix="ppl requirement links ")
        self.addCleanup(self.temporary.cleanup)
        self.directory = Path(self.temporary.name)
        self.native = write_fixture(self.directory)

    def invoke(self, output=None, receipt=None, optimized=False):
        if output is None:
            output = self.directory / "corrected.html"
        command = [sys.executable, "-B"]
        if optimized:
            command.append("-O")
        command += [str(ADAPTER), str(self.directory), "--output", str(output)]
        if receipt is not None:
            command += ["--receipt", str(receipt)]
        return subprocess.run(command, text=True, capture_output=True, check=False)

    def successful_output(self, optimized=False):
        result = self.invoke(optimized=optimized)
        self.assertEqual(result.returncode, 0, result.stderr)
        return (self.directory / "corrected.html").read_text()

    def expected_output(self):
        return (self.native
                .replace('title="second" href="classN.html#a1"',
                         'title="second" href="classN.html#a2"')
                .replace('href="one_8cc.html#a1">two main',
                         'href="two_8cc.html#a1">two main')
                .replace('Satisfied by Whole.',
                         'Satisfied by <a class="el" href="classWhole.html">Whole</a>.'))

    def test_exact_overloads_and_global_main_preserve_other_html(self):
        original = snapshot(self.directory)
        output = self.successful_output()
        self.assertEqual(output, self.expected_output())
        self.assertEqual(output.count("\n"), self.native.count("\n"))
        for filename, content in original.items():
            self.assertEqual((self.directory / filename).read_bytes(), content, filename)
        self.assertFalse((self.directory / "html/requirements.native.html").exists())

    def test_omitted_compound_link_is_reconstructed(self):
        output = self.successful_output()
        self.assertIn('Satisfied by <a class="el" href="classWhole.html">Whole</a>.',
                      output)

    def test_duplicate_owner_id_uses_the_associated_entity(self):
        path = self.directory / "html/requirements.html"
        path.write_text(self.native.replace(
            '<a title="leave intact" href="dup_8cc.html#a1">original label</a>',
            'test'))
        output = self.successful_output()
        self.assertIn('Verified by <a class="el" href="dup_8cc.html#a1">test()</a>.',
                      output)
        self.assertNotIn("unassociated declaration", output)

    def test_optional_receipt(self):
        result = self.invoke()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertFalse((self.directory / "corrected.json").exists())
        receipt = self.directory / "receipt.json"
        result = self.invoke(output=self.directory / "with receipt.html", receipt=receipt)
        self.assertEqual(result.returncode, 0, result.stderr)
        data = json.loads(receipt.read_text())
        self.assertTrue(data["passed"])
        self.assertEqual(data["output_sha256"], hashlib.sha256(
            (self.directory / "with receipt.html").read_bytes()).hexdigest())
        self.assertEqual({entry["href"] for entry in data["checked"]}, {
            "classN.html#a1", "classN.html#a2", "one_8cc.html#a1",
            "two_8cc.html#a1", "classWhole.html", "dup_8cc.html#a1"})

    def test_corrected_publication_is_idempotent_under_optimization(self):
        output = self.successful_output()
        (self.directory / "html/requirements.html").write_text(output)
        receipt = self.directory / "idempotent.json"
        result = self.invoke(output=self.directory / "idempotent.html", receipt=receipt,
                             optimized=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual((self.directory / "idempotent.html").read_text(), output)
        self.assertEqual(json.loads(receipt.read_text())["changed_hrefs"], 0)

    def test_in_place_publication_preserves_original_backup(self):
        original = snapshot(self.directory)
        result = self.invoke(output=self.directory / "html/requirements.html")
        self.assertEqual(result.returncode, 0, result.stderr)
        backup = self.directory / "html/requirements.native.html"
        self.assertEqual(backup.read_text(), self.native)
        self.assertEqual((self.directory / "html/requirements.html").read_text(),
                         self.expected_output())
        for filename, content in original.items():
            if filename != "html/requirements.html":
                self.assertEqual((self.directory / filename).read_bytes(), content, filename)
        before_failure = snapshot(self.directory)
        result = self.invoke(output=self.directory / "html/requirements.html", optimized=True)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("Existing native backup differs", result.stderr)
        self.assertEqual(snapshot(self.directory), before_failure)

    def test_validation_failure_preserves_existing_outputs(self):
        target = self.directory / "html/classN.html"
        target.write_text(target.read_text().replace('<a id="a2"></a>', ""))
        output = self.directory / "existing.html"
        receipt = self.directory / "existing.json"
        output.write_bytes(b"previous publication\n")
        receipt.write_bytes(b"previous receipt\n")
        before_failure = snapshot(self.directory)
        result = self.invoke(output=output, receipt=receipt, optimized=True)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("Missing HTML anchor", result.stderr)
        self.assertEqual(snapshot(self.directory), before_failure)

    def test_validation_gates_remain_active_with_python_optimization(self):
        def replace(path, old, new):
            path.write_text(path.read_text().replace(old, new, 1))

        def duplicate_requirement(directory):
            path = directory / "xml/requirements.xml"
            tree = ET.parse(path)
            tree.getroot().append(ET.Element("requirement", refid=UIDS[0]))
            tree.write(path, encoding="utf-8")

        mutations = (
            ("missing exact forward owner", "Exact XML owner lacks forward association",
             lambda d: replace(d / "xml/classN.xml",
                               '<satisfies><requirement refid="%s" /></satisfies>'
                               % encoded_uid(UIDS[0]), "")),
            ("missing target anchor", "Missing HTML anchor",
             lambda d: replace(d / "html/classN.html", '<a id="a2"></a>', "")),
            ("missing target backlink", "Missing HTML forward backlink",
             lambda d: (d / "html/one_8cc.html").write_text('<a id="a1"></a>\n')),
            ("duplicate HTML UID", "Unknown/duplicate HTML UID",
             lambda d: replace(d / "html/requirements.html", UIDS[3], UIDS[2])),
            ("missing relation section", "Unexpected relation sections",
             lambda d: replace(d / "html/requirements.html", 'class="verifiedby"',
                               'class="other"')),
            ("unknown compound", "Unknown XML compound",
             lambda d: replace(d / "xml/index.xml", '<compound refid="two_8cc" />', "")),
            ("duplicate XML UID", "Duplicate XML requirement", duplicate_requirement),
            ("non-specification native UID", "Non-specification Doxygen requirement",
             lambda d: replace(d / "xml/requirements.xml", UIDS[0], "PPL-LLR-900001")),
            ("missing exact entity", "Missing exact XML entity",
             lambda d: replace(d / "xml/classN.xml", 'id="classN_1a2"',
                               'id="unrelated"')),
        )
        for name, diagnostic, mutate in mutations:
            with self.subTest(case=name):
                with tempfile.TemporaryDirectory(prefix="ppl invalid links ") as name:
                    self.directory = Path(name)
                    write_fixture(self.directory)
                    mutate(self.directory)
                    before_failure = snapshot(self.directory)
                    for optimized in (False, True):
                        with self.subTest(optimized=optimized):
                            output = (self.directory / "html/requirements.html" if optimized
                                      else self.directory / "rejected.html")
                            result = self.invoke(output=output, optimized=optimized)
                            self.assertNotEqual(result.returncode, 0)
                            self.assertIn(diagnostic, result.stderr)
                            self.assertEqual(snapshot(self.directory), before_failure)



class RequirementsDistribution(unittest.TestCase):
    def test_all_strictdoc_sources_are_registered_for_distribution(self):
        root = Path(__file__).resolve().parent
        lines = iter((root / "Makefile.am").read_text().splitlines())
        for line in lines:
            if line.startswith("requirements_sources ="):
                sources = line.partition("=")[2]
                while sources.rstrip().endswith("\\"):
                    sources = sources.rstrip()[:-1] + " " + next(lines)
                break
        else:
            self.fail("requirements_sources is missing from Makefile.am")
        registered = {name for name in sources.split()
                      if Path(name).suffix in {".sdoc", ".sgra"}}
        present = {path.relative_to(root).as_posix()
                   for pattern in ("*.sdoc", "*.sgra")
                   for path in root.rglob(pattern) if path.is_file()}
        self.assertEqual(registered, present)


if __name__ == "__main__":
    unittest.main()

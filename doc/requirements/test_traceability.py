#!/usr/bin/env python3
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.

"""Check rejected hierarchy/annotation endpoints and parser-only file docs."""
from pathlib import Path
import tempfile
import unittest
import xml.etree.ElementTree as ET

from check_traceability import check_parent_applicability, check_sources, check_xml, read_model
from doxygen_protocol_filter import filter_source


MODEL = '''[HLR]
UID: PPL-HLR-900001
STATUS: APPROVED
[LLR]
UID: PPL-LLR-900001
STATUS: APPROVED
RELATIONS:
- TYPE: Parent
  VALUE: PPL-HLR-900001
  ROLE: Refines
[SW_SPEC]
UID: PPL-SPEC-900001
STATUS: DRAFT
VERIFICATION_METHODS: Test, Analysis, Inspection
RELATIONS:
- TYPE: Parent
  VALUE: PPL-LLR-900001
  ROLE: Specifies
'''


class TraceabilityGates(unittest.TestCase):
    def setUp(self):
        self.work = tempfile.TemporaryDirectory(prefix="ppl trace fixture ")
        self.addCleanup(self.work.cleanup)
        self.root = Path(self.work.name)
        (self.root / "doc/requirements").mkdir(parents=True)
        self.model = self.root / "doc/requirements/model.sdoc"
        self.model.write_text(MODEL)
        for directory in ("src", "tests", "interfaces", "demos", "m4", "utils"):
            (self.root / directory).mkdir()
        (self.root / "configure.ac").write_text("")
        (self.root / "Makefile.am").write_text("")
        self.implementation = self.root / "src/value.hh"
        self.test = self.root / "tests/check.cc"
        self.implementation.write_text("/*! @satisfies PPL-SPEC-900001 */\nclass Value {};\n")
        self.test.write_text("/*! @verifies PPL-SPEC-900001 */\nbool checks() { return true; }\n")

    def test_complete_three_level_fixture(self):
        nodes, children = read_model(self.root)
        self.assertEqual(len(nodes), 3)
        self.assertEqual(children["PPL-LLR-900001"], {"PPL-SPEC-900001"})
        self.assertEqual(check_sources(self.root, nodes)["PPL-SPEC-900001"],
                         {"satisfies", "verifies"})

    def test_shell_verification_endpoint_is_discovered(self):
        self.test.unlink()
        (self.root / "tests/check.sh").write_text("# @verifies PPL-SPEC-900001\n")
        nodes, _ = read_model(self.root)
        self.assertEqual(check_sources(self.root, nodes)["PPL-SPEC-900001"],
                         {"satisfies", "verifies"})

    def test_parent_must_share_an_applicable_interface(self):
        vocabulary = self.model.parent / "model/vocabularies.sdoc"
        vocabulary.parent.mkdir()
        vocabulary.write_text("""[TEXT]
TITLE: Interface
STATEMENT: >>>
* IF_C
* IF_CPP
<<<
[TEXT]
TITLE: Coefficient
STATEMENT: >>>
* COEFF_MPZ
* COEFF_NATIVE_I8
<<<
""")
        model = MODEL.replace("UID: PPL-LLR-900001\n",
                              "UID: PPL-LLR-900001\nAPPLICABILITY: IF_CPP\n")
        for applicability in ("IF_C", "IF_C, IF_CPP, COEFF_MPZ"):
            with self.subTest(applicability=applicability):
                self.model.write_text(model.replace("UID: PPL-SPEC-900001\n",
                    "UID: PPL-SPEC-900001\nAPPLICABILITY: " + applicability + "\n"))
                nodes, _ = read_model(self.root)
                if applicability == "IF_C":
                    with self.assertRaisesRegex(ValueError, "no common applicability context"):
                        check_parent_applicability(self.root, nodes)
                else:
                    check_parent_applicability(self.root, nodes)

    def test_non_specification_and_unknown_endpoints_are_rejected(self):
        nodes, _ = read_model(self.root)
        for uid in ("PPL-HLR-900001", "PPL-LLR-900001", "PPL-SPEC-999999"):
            with self.subTest(uid=uid):
                self.implementation.write_text("/*! @satisfies " + uid + " */\n")
                with self.assertRaisesRegex(ValueError, "not a SW_SPEC"):
                    check_sources(self.root, nodes)

    def test_missing_required_test_association_is_rejected(self):
        nodes, _ = read_model(self.root)
        self.test.write_text("/*! @satisfies PPL-SPEC-900001 */\n")
        with self.assertRaisesRegex(ValueError, "incomplete source"):
            check_sources(self.root, nodes)
        self.test.write_text("")
        with self.assertRaisesRegex(ValueError, "incomplete source"):
            check_sources(self.root, nodes)

    def test_test_support_can_supply_implementation_and_verification(self):
        nodes, _ = read_model(self.root)
        self.implementation.write_text("")
        self.test.write_text("/*! @satisfies PPL-SPEC-900001 */\n"
                             "/*! @verifies PPL-SPEC-900001 */\n")
        self.assertEqual(check_sources(self.root, nodes)["PPL-SPEC-900001"],
                         {"satisfies", "verifies"})
        self.test.write_text("/*! @verifies PPL-SPEC-900001 */\n")
        with self.assertRaisesRegex(ValueError, "incomplete source"):
            check_sources(self.root, nodes)

    def test_inspection_contract_needs_implementation_without_a_test_role(self):
        self.implementation.write_text("")
        self.test.write_text("/*! @satisfies PPL-SPEC-900001 */\n")
        xml = self.root / "xml"
        xml.mkdir()
        (xml / "requirements.xml").write_text(
            '<doxygen><requirement refid="PPL-SPEC-900001">'
            '<satisfiedby refid="impl"/></requirement></doxygen>')
        (xml / "index.xml").write_text(
            '<doxygenindex><compound refid="impl"/></doxygenindex>')
        (xml / "impl.xml").write_text(
            '<doxygen><compounddef id="impl"><satisfies>'
            '<requirement refid="requirement_PPL-SPEC-900001"/>'
            '</satisfies></compounddef></doxygen>')
        nodes, _ = read_model(self.root)
        with self.assertRaisesRegex(ValueError, "missing native"):
            check_xml(xml, nodes)
        self.model.write_text(MODEL.replace("Test, Analysis, Inspection",
                                          "Analysis, Inspection"))
        nodes, _ = read_model(self.root)
        self.assertEqual(check_sources(self.root, nodes)["PPL-SPEC-900001"],
                         {"satisfies"})
        self.assertEqual(check_xml(xml, nodes), 1)
        self.test.write_text("")
        with self.assertRaisesRegex(ValueError, "incomplete source"):
            check_sources(self.root, nodes)

    def test_nonadjacent_parent_and_unresolved_link_are_rejected(self):
        self.model.write_text(MODEL.replace("VALUE: PPL-LLR-900001", "VALUE: PPL-HLR-900001"))
        with self.assertRaisesRegex(ValueError, "invalid parent level"):
            read_model(self.root)
        self.model.write_text(MODEL + "STATEMENT: [LINK: PPL-SPEC-999999]\n")
        with self.assertRaisesRegex(ValueError, "unresolved inline link"):
            read_model(self.root)

    def test_missing_refinement_requires_explicit_direct_allocation(self):
        without_spec = MODEL.partition("[SW_SPEC]")[0]
        self.model.write_text(without_spec)
        with self.assertRaisesRegex(ValueError, "lacks specification"):
            read_model(self.root)
        self.model.write_text(without_spec + "COMMENT: Direct source-analysis allocation.\n")
        nodes, _ = read_model(self.root)
        self.assertEqual(len(nodes), 2)

    def test_native_exact_forward_and_reverse_owners(self):
        nodes, _ = read_model(self.root)
        xml = self.root / "xml"
        xml.mkdir()
        (xml / "requirements.xml").write_text('''<doxygen><requirement refid="PPL-SPEC-900001">
<satisfiedby refid="impl"/><verifiedby refid="test"/></requirement></doxygen>''')
        (xml / "index.xml").write_text('<doxygenindex><compound refid="impl"/><compound refid="test"/></doxygenindex>')
        for target in ("requirement__p_p_l-_s_p_e_c-900001",
                       "requirement_PPL-SPEC-900001"):
            with self.subTest(target=target):
                for owner, role in (("impl", "satisfies"), ("test", "verifies")):
                    (xml / (owner + ".xml")).write_text(
                        '<doxygen><compounddef id="%s"><%s><requirement refid="%s"/></%s></compounddef></doxygen>'
                        % (owner, role, target, role))
                self.assertEqual(check_xml(xml, nodes), 2)
                path = xml / "test.xml"
                path.write_text(path.read_text().replace('id="test"', 'id="unrelated"'))
                with self.assertRaisesRegex(ValueError, "owner mismatch"):
                    check_xml(xml, nodes)
                path.write_text(path.read_text().replace(target, target.replace("900001", "999999")))
                with self.assertRaisesRegex(ValueError, "Unknown native forward target"):
                    check_xml(xml, nodes)
        path = xml / "requirements.xml"
        path.write_text(path.read_text().replace("PPL-SPEC-900001", "PPL-LLR-900001"))
        with self.assertRaisesRegex(ValueError, "Non-specification"):
            check_xml(xml, nodes)


class ProtocolFilter(unittest.TestCase):
    def test_marked_file_docs_keep_lines_and_original_source_is_not_rewritten(self):
        examples = [
            ("check-tool", '#!/bin/sh\n#/** @file\n# @verifies PPL-SPEC-900001 Literal test.\n# */\necho "@satisfies fake"\n'),
            ("tests.ml", '(** @file\n @verifies PPL-SPEC-900001 Literal test.\n*)\nlet x = "not C++"\n'),
            ("tests.pl", '%/** @file\n% @verifies PPL-SPEC-900001 Literal test.\n% */\ncheck :- true.\n')]
        for path, text in examples:
            with self.subTest(path=path):
                filtered = filter_source(text, path)
                self.assertEqual(filtered.count("\n"), text.count("\n"))
                self.assertIn("/*! @file", filtered)
                self.assertIn("@verifies PPL-SPEC-900001", filtered)
                self.assertNotIn("fake", filtered)
                self.assertNotIn("let x", filtered)
                self.assertNotIn("check :-", filtered)

    def test_native_input_is_unchanged(self):
        text = "/*! @satisfies PPL-SPEC-900001 */\nvoid f();\n"
        for path in ("a.hh", "a.cc", "a.c", "a.java", "a.py", "a.hh.in"):
            self.assertEqual(filter_source(text, path), text)

    def test_unterminated_documentation_is_rejected(self):
        with self.assertRaisesRegex(ValueError, "Unterminated"):
            filter_source("#/** @file\nnot a comment\n", "Makefile.am")


if __name__ == "__main__":
    unittest.main()

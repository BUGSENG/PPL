#!/usr/bin/env python3
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.

"""Validate the StrictDoc refinement graph and Doxygen trace endpoints.

Source associations and native XML associations are independent checks. Neither
establishes test execution, semantic completeness or acceptance of evidence.
"""
import argparse
from collections import Counter, defaultdict
from pathlib import Path
import re
import xml.etree.ElementTree as ET


NODE = re.compile(r"^\[(HLR|LLR|SW_SPEC)\]\n(.*?)(?=^\[(?:/?SECTION|TEXT|DOCUMENT|HLR|LLR|SW_SPEC)\]|\Z)", re.M | re.S)
TAG = re.compile(r"[@\\](satisfies|verifies)\s+(PPL-(?:SPEC|HLR|LLR)-[\w-]+)")


def require(condition, message):
    if not condition:
        raise ValueError(message)


def field(record, name):
    match = re.search(r"^" + name + r": (>>>\n(.*?)\n<<<|[^\n]*)", record, re.M | re.S)
    return (match.group(2) if match.group(2) is not None else match.group(1)) if match else ""


def read_model(root):
    nodes = {}
    for path in sorted((root / "doc/requirements").rglob("*.sdoc")):
        for kind, record in NODE.findall(path.read_text()):
            uid = field(record, "UID")
            prefix = "SPEC" if kind == "SW_SPEC" else kind
            require(re.fullmatch(r"PPL-" + prefix + r"-\d{6}", uid), str(path) + ": invalid UID " + uid)
            require(uid not in nodes, "Duplicate UID " + uid)
            parents = re.findall(r"- TYPE: (\w+)\n  VALUE: ([^\n]+)\n  ROLE: ([^\n]+)", record)
            nodes[uid] = (kind, record, parents)
    require(nodes, "Empty requirements model")
    children = defaultdict(set)
    for uid, (kind, record, parents) in nodes.items():
        expected = {"HLR": None, "LLR": ("HLR", "Refines"), "SW_SPEC": ("LLR", "Specifies")}[kind]
        require(len(parents) == len(set(parents)), "Duplicate parent of " + uid)
        require(kind != "HLR" or not parents, "HLR has a parent: " + uid)
        if kind != "HLR" and field(record, "STATUS") != "RETIRED":
            require(parents, "Missing parent of " + uid)
        for relation, parent, role in parents:
            require(parent in nodes, uid + ": unknown parent " + parent)
            require(expected and relation == "Parent" and (nodes[parent][0], role) == expected,
                    uid + ": invalid parent level/role " + parent)
            children[parent].add(uid)
        for target in re.findall(r"\[LINK: ([^\]]+)\]", record):
            require(target in nodes, uid + ": unresolved inline link " + target)
    for uid, (kind, record, _) in nodes.items():
        if field(record, "STATUS") == "RETIRED":
            continue
        if kind == "HLR":
            require(children[uid], "Unrefined HLR " + uid)
        if kind == "LLR" and not children[uid]:
            require(re.search(r"\bdirect\b", field(record, "COMMENT"), re.I),
                    "LLR lacks specification refinement or explicit direct allocation: " + uid)
    return nodes, children


def check_parent_applicability(root, nodes):
    """Reject a parent edge when its child and parent share no value in a facet."""
    vocabulary = (root / "doc/requirements/model/vocabularies.sdoc").read_text()
    facets = {
        token: facet
        for facet, section in enumerate(vocabulary.split("[TEXT]"))
        for token in re.findall(r"^\* ([A-Z][A-Z0-9_]*)$", field(section, "STATEMENT"), re.M)
    }
    require(facets, "Empty applicability vocabulary")
    contexts = {}
    for uid, (_, record, _) in nodes.items():
        applicability = field(record, "APPLICABILITY")
        context = defaultdict(set)
        if applicability and applicability != "ALL":
            tokens = [token.strip() for token in applicability.split(",")]
            require(len(tokens) == len(set(tokens)), uid + ": duplicate applicability token")
            for token in tokens:
                require(token in facets, uid + ": unknown applicability token " + token)
                context[facets[token]].add(token)
        contexts[uid] = context

    for uid, (_, _, parents) in nodes.items():
        child = contexts[uid]
        for _, parent_uid, _ in parents:
            parent = contexts[parent_uid]
            for facet in child.keys() & parent.keys():
                require(child[facet] & parent[facet],
                        uid + ": no common applicability context with " + parent_uid
                        + " (" + ", ".join(sorted(child[facet])) + " versus "
                        + ", ".join(sorted(parent[facet])) + ")")


def source_paths(root):
    suffixes = {".cc", ".hh", ".h", ".c", ".in", ".m4", ".java", ".ml", ".mli", ".pl", ".py", ".sh", ".ac", ".am"}
    for directory in ("src", "tests", "interfaces", "demos", "m4", "utils"):
        for path in sorted((root / directory).rglob("*")):
            if path.is_file() and (path.suffix in suffixes or not path.suffix):
                yield path
    for name in ("configure.ac", "Makefile.am"):
        yield root / name


def required_roles(record):
    """Use the specification's verification methods for allocation obligations."""
    roles = {"satisfies"}
    methods = {method.strip() for method in field(record, "VERIFICATION_METHODS").split(",")}
    if "Test" in methods:
        roles.add("verifies")
    return roles


def check_sources(root, nodes):
    found = defaultdict(set)
    for path in source_paths(root):
        text = path.read_text(errors="replace")
        for match in TAG.finditer(text):
            role, uid = match.groups()
            line = text.count("\n", 0, match.start()) + 1
            location = str(path.relative_to(root)) + ":" + str(line)
            require(uid in nodes and nodes[uid][0] == "SW_SPEC", location + ": trace endpoint is not a SW_SPEC: " + uid)
            # Test support can implement its own contracts. A pathname does not
            # determine whether an entity implements or verifies a requirement.
            found[uid].add(role)
    for uid, (kind, record, _) in nodes.items():
        if kind == "SW_SPEC" and field(record, "STATUS") != "RETIRED":
            require(required_roles(record) <= found[uid], uid + ": incomplete source implementation/test associations")
    return found


def _check_xml(directory, nodes):
    """Compare exact native XML owners in one documented configuration."""
    tree = ET.parse(directory / "requirements.xml")
    requirements = tree.findall(".//requirement")
    seen, reverse = set(), set()
    for entry in requirements:
        uid = entry.get("refid", "")
        require(uid in nodes and nodes[uid][0] == "SW_SPEC", "Non-specification native requirement: " + uid)
        require(uid not in seen, "Duplicate native requirement: " + uid)
        seen.add(uid)
        for kind, role in (("satisfiedby", "satisfies"), ("verifiedby", "verifies")):
            owners = entry.findall(kind)
            for owner in owners:
                reverse.add((uid, role, owner.get("refid")))
    expected = {uid for uid, (kind, record, _) in nodes.items()
                if kind == "SW_SPEC" and field(record, "STATUS") != "RETIRED"}
    require(seen == expected, "Native/source specification sets differ: " + str(sorted(seen ^ expected)))
    # CASE_SENSE_NAMES selects literal or escaped requirement IDs in Doxygen XML.
    encoded = {"requirement_" + uid: uid for uid in seen}
    encoded.update({"requirement_" + "".join("_" + c.lower() if c.isupper() else c for c in uid): uid for uid in seen})
    forward = set()
    for compound in ET.parse(directory / "index.xml").findall("compound"):
        xml = ET.parse(directory / (compound.get("refid") + ".xml"))
        for entity in xml.findall("compounddef") + xml.findall(".//memberdef"):
            for role in ("satisfies", "verifies"):
                for ref in entity.findall(role + "/requirement"):
                    target = ref.get("refid")
                    require(target in encoded, "Unknown native forward target: " + str(target))
                    forward.add((encoded[target], role, entity.get("id")))
    require(reverse == forward, "Native forward/reverse owner mismatch: " + str(sorted(reverse ^ forward)[:20]))
    return reverse


def check_xml(directories, nodes):
    """Require complete association presence across the documented configurations.

    Each export must independently preserve its exact owners in both directions.
    Union coverage accommodates contracts conditional on a coefficient profile;
    it does not establish semantic completeness in every applicable context.
    """
    if isinstance(directories, Path):
        directories = [directories]
    associations = set()
    for directory in directories:
        associations.update(_check_xml(directory, nodes))
    for uid, (kind, record, _) in nodes.items():
        if kind == "SW_SPEC" and field(record, "STATUS") != "RETIRED":
            roles = {role for target, role, _ in associations if target == uid}
            require(required_roles(record) <= roles, uid + ": missing native implementation/test association")
    return len(associations)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source-root", type=Path, default=Path(__file__).resolve().parents[2])
    parser.add_argument("--xml-dir", type=Path, action="append",
                        help="Native XML export; repeat for documented configurations")
    args = parser.parse_args()
    nodes, children = read_model(args.source_root)
    check_parent_applicability(args.source_root, nodes)
    found = check_sources(args.source_root, nodes)
    counts = Counter(kind for kind, _, _ in nodes.values())
    print("Model:", dict(counts), "; source-linked specifications:", len(found))
    print("Direct LLR allocations:", sum(kind == "LLR" and not children[uid] for uid, (kind, _, _) in nodes.items()))
    if args.xml_dir:
        print("Bidirectional native associations:", check_xml(args.xml_dir, nodes))


if __name__ == "__main__":
    main()

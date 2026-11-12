#!/usr/bin/env python3
# Publish requirement links using exact Doxygen XML identities.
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

"""Publish Doxygen requirement links from authoritative, ordered XML refids.

Only requirement relation lists in requirements.html change. Native source/XML/HTML pages remain
inputs; an in-place publication output first preserves requirements.native.html.
"""
import argparse
import hashlib
import html
import json
from pathlib import Path
import re
import xml.etree.ElementTree as ET


def sha(data):
    return hashlib.sha256(data).hexdigest()


def require(condition, diagnostic):
    if not condition:
        raise ValueError(diagnostic)


def repair(variant, output):
    variant = Path(variant)
    output = Path(output)
    native = variant / "html/requirements.html"
    raw = native.read_bytes()
    text = raw.decode("utf-8")
    xml_path = variant / "xml/requirements.xml"
    xml_bytes = xml_path.read_bytes()
    requirements = ET.fromstring(xml_bytes).findall(".//requirement")
    require(all(re.fullmatch(r"PPL-SPEC-\d{6}", node.get("refid", ""))
                for node in requirements), "Non-specification Doxygen requirement")
    expected = {node.get("refid"): node for node in requirements}
    require(len(expected) == len(requirements), "Duplicate XML requirement")
    pages, compounds = {}, {}
    index_path = variant / "xml/index.xml"
    index_bytes = index_path.read_bytes()
    compound_ids = {node.get("refid") for node in ET.fromstring(index_bytes).findall("compound")}
    checked, edits, seen = [], [], set()

    def target(uid, kind, refid):
        if refid not in compound_ids:
            compound, anchor = refid.rsplit("_1", 1)
        else:
            compound, anchor = refid, None
        require(compound in compound_ids, (uid, kind, refid, "Unknown XML compound"))
        if compound not in compounds:
            xml_file = variant / "xml" / (compound + ".xml")
            content = xml_file.read_bytes()
            tree = ET.fromstring(content)
            by_id = {}
            for node in tree.iter():
                if node.get("id"):
                    by_id.setdefault(node.get("id"), []).append(node)
            compounds[compound] = (by_id, sha(content))
        entities, xml_hash = compounds[compound]
        require(refid in entities, (uid, kind, refid, "Missing exact XML entity"))
        forward = "satisfies" if kind == "satisfiedby" else "verifies"
        encoded_uid = "requirement_" + "".join(
            "_" + c.lower() if c.isupper() else c for c in uid)
        matching = [entity for entity in entities[refid]
                    if any(node.get("refid") == encoded_uid
                           for node in entity.findall(forward + "/requirement"))]
        require(matching, (uid, kind, refid, "Exact XML owner lacks forward association"))
        entity = matching[0]
        filename = compound + ".html"
        if filename not in pages:
            page = (variant / "html" / filename).read_bytes()
            source = page.decode("utf-8")
            pages[filename] = {
                "sha256": sha(page),
                "ids": set(re.findall(r'\bid=["\']([^"\']+)["\']', source)),
                "backlinks": set(re.findall(
                    r'href=["\']requirements\.html#(PPL-SPEC-\d{6})["\']', source))}
        page = pages[filename]
        require(anchor is None or anchor in page["ids"], (uid, refid, "Missing HTML anchor"))
        require(uid in page["backlinks"], (uid, refid, "Missing HTML forward backlink"))
        href = filename + ("#" + anchor if anchor else "")
        checked.append({"uid": uid, "kind": kind, "refid": refid,
                        "href": href, "owner_xml_sha256": xml_hash,
                        "target_html_sha256": page["sha256"]})
        name = entity.findtext("qualifiedname") or entity.findtext("compoundname") or entity.findtext("name")
        require(name, (uid, refid, "Missing exact entity name"))
        if entity.find("argsstring") is not None:
            name += "()"
        return href, name

    rows = list(re.finditer(
        r'<tr>\s*<td\b[^>]*>\s*<a class="anchor" id="(PPL-SPEC-\d{6})"></a>.*?</tr>',
        text, re.S))
    require(len(rows) == len(expected), "HTML/XML requirement counts differ")
    for row in rows:
        uid = row.group(1)
        require(uid in expected and uid not in seen, (uid, "Unknown/duplicate HTML UID"))
        seen.add(uid)
        for kind in ("satisfiedby", "verifiedby"):
            refs = expected[uid].findall(kind)
            sections = list(re.finditer(
                r'<div class="' + kind + r'">(.*?)</div>', row.group(), re.S))
            require(len(sections) == bool(refs), (uid, kind, "Unexpected relation sections"))
            if not refs:
                continue
            section = sections[0]
            links = list(re.finditer(
                r'<a\b[^>]*?\bhref=(?P<quote>["\'])(?P<href>.*?)(?P=quote)[^>]*>(?P<label>.*?)</a>',
                section.group(1), re.S))
            replacement_links = []
            new_hrefs = []
            for ref in refs:
                href, label = target(uid, kind, ref.get("refid"))
                new_hrefs.append(href)
                replacement_links.append('<a class="el" href="' + html.escape(href, quote=True)
                                         + '">' + html.escape(label) + '</a>')
            if len(replacement_links) == 1:
                rendered = replacement_links[0]
            elif len(replacement_links) == 2:
                rendered = " and ".join(replacement_links)
            else:
                rendered = ", ".join(replacement_links[:-1]) + ", and " + replacement_links[-1]
            rendered = ("Satisfied by " if kind == "satisfiedby" else "Verified by ") + rendered + "."
            old_hrefs = [html.unescape(link.group("href")) for link in links]
            if old_hrefs == new_hrefs:
                continue
            if len(links) == len(refs):
                # Keep existing labels, titles and punctuation when only
                # Doxygen's ambiguous name lookup selected the wrong href.
                for index, (link, href) in enumerate(zip(links, new_hrefs)):
                    old_href = html.unescape(link.group("href"))
                    if old_href == href:
                        continue
                    start = row.start() + section.start(1) + link.start("href")
                    end = row.start() + section.start(1) + link.end("href")
                    edits.append((start, end, html.escape(href, quote=True),
                                  {"uid": uid, "kind": kind, "position": index,
                                   "native_hrefs": [old_href], "xml_hrefs": [href],
                                   "ordered_refids": [refs[index].get("refid")],
                                   "href_list_changed": True,
                                   "reconstructed_list": False}))
            else:
                # Native rendering can leave an XML-associated entity as
                # plain text. Rebuild that list from exact owner identities.
                start = row.start() + section.start(1)
                end = row.start() + section.end(1)
                edits.append((start, end, rendered,
                              {"uid": uid, "kind": kind,
                               "native_hrefs": old_hrefs, "xml_hrefs": new_hrefs,
                               "ordered_refids": [ref.get("refid") for ref in refs],
                               "href_list_changed": True,
                               "reconstructed_list": True}))
    require(seen == set(expected), 'Publication artifact validation failed')
    chunks = []
    previous = 0
    for start, end, content, _ in edits:
        require(start >= previous, "Overlapping or unordered relation edits")
        chunks.extend((text[previous:start], content))
        previous = end
    chunks.append(text[previous:])
    corrected = "".join(chunks)
    require(corrected.count("\n") == text.count("\n"), 'Publication artifact validation failed')
    result_bytes = corrected.encode("utf-8")
    if output.resolve() == native.resolve():
        backup = native.with_name("requirements.native.html")
        if backup.exists():
            require(backup.read_bytes() == raw, "Existing native backup differs; use fresh artifact")
        else:
            backup.write_bytes(raw)
    else:
        backup = native
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(result_bytes)
    return {"passed": True, "native_input": str(backup),
            "native_sha256": sha(raw), "requirements_xml": str(xml_path),
            "requirements_xml_sha256": sha(xml_bytes),
            "index_xml_sha256": sha(index_bytes),
            "output": str(output), "output_sha256": sha(result_bytes),
            "requirements": len(expected), "associations_checked": len(checked),
            "changed_hrefs": sum(entry[3]["href_list_changed"] for entry in edits),
            "changed_relation_lists": len(edits), "changes": [entry[3] for entry in edits],
            "checked": checked, "html_target_pages_read": len(pages),
            "xml_owner_files_read": len(compounds),
            "checks": ["Exact ordered XML refids and labels", "Exact XML entity forward requirement",
                       "Actual target HTML anchor", "Actual target HTML forward requirement backlink"],
            "scope": "Only requirement relation lists; native source listings and original artifacts preserved."}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("variant", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--receipt", type=Path)
    args = parser.parse_args()
    result = repair(args.variant, args.output)
    if args.receipt is not None:
        args.receipt.write_text(json.dumps(result, indent=2) + "\n")
    print(json.dumps({k: result[k] for k in ("passed", "requirements", "associations_checked", "changed_hrefs")}))


if __name__ == "__main__":
    main()

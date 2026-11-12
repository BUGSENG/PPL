#!/usr/bin/env python3
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.

"""Expose explicit file documentation in protocol and unsupported-language inputs.

Only marked documentation is passed to Doxygen, without inventing C++ symbols
for OCaml, Prolog, shell, Make or Autoconf operations. Preserve physical line
numbers. FILTER_SOURCE_FILES must remain NO so source links show original text.
Native C/C++/Java/Python input is passed through unchanged.
"""
from pathlib import Path
import re
import sys


def filter_source(text, path):
    path = Path(path)
    if path.suffix in {".cc", ".hh", ".c", ".h", ".java", ".py", ".dox"} or path.name.endswith((".hh.in", ".cc.in")):
        return text
    result = ["\n" if line.endswith("\n") else "" for line in text.splitlines(keepends=True)]
    lines = text.splitlines(keepends=True)
    index = 0
    while index < len(lines):
        line = lines[index]
        ocaml = re.match(r"\s*\(\*\*\s+@file\b", line)
        prefixed = re.match(r"\s*([#%])/\*\*\s+@file\b", line)
        if not ocaml and not prefixed:
            index += 1
            continue
        if ocaml:
            result[index] = line.replace("(**", "/*!", 1)
            closing = "*)"
        else:
            prefix = prefixed.group(1)
            result[index] = re.sub(r"^\s*" + re.escape(prefix), "", line, count=1).replace("/**", "/*!", 1)
            closing = "*/"
        index += 1
        while index < len(lines):
            line = lines[index]
            if prefixed:
                require_prefix = re.match(r"\s*" + re.escape(prefix), line)
                if not require_prefix:
                    raise ValueError("Unterminated protocol documentation in " + str(path))
                line = re.sub(r"^\s*" + re.escape(prefix), "", line, count=1)
            result[index] = line.replace("*)", "*/", 1) if ocaml else line
            index += 1
            if closing in line:
                break
        else:
            raise ValueError("Unterminated protocol documentation in " + str(path))
    return "".join(result)


if __name__ == "__main__":
    path = Path(sys.argv[1])
    sys.stdout.write(filter_source(path.read_text(), path))

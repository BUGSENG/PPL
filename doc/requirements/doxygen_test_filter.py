#!/usr/bin/env python3
# Preserve translation-unit identities of anonymous test namespaces in Doxygen.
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

"""Assign per-file names only in Doxygen's parser input for test .cc files.

Doxygen can merge anonymous namespaces from files sharing a basename. C++
gives each translation unit its own identity. Derive that identity from the
path starting at tests/. Raw literals are masked only for parsing, preserving
line breaks and the byte positions of subsequent tokens.
FILTER_SOURCE_FILES must remain NO so source listings show original text.
"""

import hashlib
from pathlib import Path
import sys

from doxygen_protocol_filter import filter_source as protocol_source


def test_path(path):
    """Return a stable test-source path, or None for a pass-through input."""
    parts = Path(path).parts
    if not parts or not parts[-1].endswith(".cc"):
        return None
    for index in range(len(parts) - 1, -1, -1):
        if parts[index] == "tests":
            return "/".join(parts[index:])
    return None


def identifier_byte(byte):
    return byte == 95 or 65 <= byte <= 90 or 97 <= byte <= 122 or byte >= 128


def raw_string_end(source, start):
    """Recognize all standard prefixes and arbitrary valid raw delimiters."""
    for prefix in (b'R"', b'u8R"', b'uR"', b'UR"', b'LR"'):
        if not source.startswith(prefix, start):
            continue
        first = start + len(prefix)
        opening = source.find(b"(", first, first + 17)
        if opening < 0:
            return None
        delimiter = source[first:opening]
        if any(c in b" ()\\\t\r\n\v\f" for c in delimiter):
            return None
        closing = source.find(b")" + delimiter + b'"', opening + 1)
        return len(source) if closing < 0 else closing + len(delimiter) + 2
    return None


def tokens(source):
    """Yield significant token spans; comments and literals stay opaque."""
    index = 0
    size = len(source)
    while index < size:
        byte = source[index]
        if byte in b" \t\r\n\v\f":
            index += 1
            continue
        if source.startswith(b"//", index):
            end = index + 2
            while True:
                end = source.find(b"\n", end)
                if end < 0:
                    end = size
                    break
                previous = end - 1 if source[end - 1:end] != b"\r" else end - 2
                end += 1
                if previous < 0 or source[previous] != 92:
                    break
            index = end
            continue
        if source.startswith(b"/*", index):
            end = source.find(b"*/", index + 2)
            index = size if end < 0 else end + 2
            continue
        end = raw_string_end(source, index)
        if end is not None:
            yield index, end
            index = end
            continue
        if byte in (34, 39):
            end = index + 1
            while end < size:
                current = source[end]
                end += 1
                if current == 92:
                    end += 1
                elif current == byte:
                    break
            end = min(end, size)
        elif 48 <= byte <= 57 or (
            byte == 46 and index + 1 < size and 48 <= source[index + 1] <= 57
        ):
            # Preprocessing numbers include digit separators. Treating their
            # apostrophes as character quotes would mask following declarations.
            end = index + 1
            while end < size:
                current = source[end]
                if identifier_byte(current) or 48 <= current <= 57 or current == 46:
                    end += 1
                elif current == 39 and end + 1 < size and (
                    identifier_byte(source[end + 1]) or 48 <= source[end + 1] <= 57
                ):
                    end += 2
                elif current in (43, 45) and source[end - 1] in b"eEpP":
                    end += 1
                else:
                    break
        elif identifier_byte(byte):
            end = index + 1
            while end < size and (
                identifier_byte(source[end]) or 48 <= source[end] <= 57
            ):
                end += 1
        else:
            end = index + 1
        yield index, end
        index = end


def anonymous_openings(source):
    pending = False
    for start, end in tokens(source):
        token = source[start:end]
        if pending and token == b"{":
            yield start
        pending = token == b"namespace"


def filter_source(source, path):
    key = test_path(path)
    if key is None:
        return protocol_source(source.decode("utf-8"), path).encode("utf-8")
    # Doxygen can lose line counts inside multiline raw literals. Bodies of
    # test literals carry no declaration information; source listings remain
    # unfiltered, so mask their parser input without moving following tokens.
    masked = bytearray(source)
    for first, last in tokens(source):
        if raw_string_end(source, first) == last:
            masked[first:last] = b'""' + bytes(
                byte if byte in (10, 13) else 32
                for byte in source[first + 2:last])
    source = bytes(masked)
    name = b"ppl_doxygen_anonymous_tu_" + hashlib.sha256(key.encode()).hexdigest().encode()
    result = []
    previous = 0
    for offset in anonymous_openings(source):
        result.extend((source[previous:offset], name, b" "))
        previous = offset
    result.append(source[previous:])
    return b"".join(result)


def main():
    if len(sys.argv) != 2:
        raise SystemExit("Usage: doxygen_test_filter.py INPUT")
    path = Path(sys.argv[1])
    sys.stdout.buffer.write(filter_source(path.read_bytes(), path))


if __name__ == "__main__":
    main()

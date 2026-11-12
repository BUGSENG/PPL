#!/bin/sh
# Copyright (C) 2001-2010 Roberto Bagnara
# Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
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
#
# For the most up-to-date information see the Parma Polyhedra Library
# site: https://bugseng.com/ppl .

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu

if [ "$#" -ne 1 ]; then
    printf 'Usage: %s file.bib\n' "$(basename "$0")" >&2
    exit 1
fi

script_dir=$(CDPATH= cd -- "$(dirname "$0")" && pwd)
case $1 in
    /*) input=$1 ;;
    *) input=$PWD/$1 ;;
esac
output=./$(basename "$input" .bib).dox
if [ ! -f "$input" ] || [ ! -r "$input" ]; then
    printf 'Cannot read bibliography: %s\n' "$input" >&2
    exit 1
fi
if [ -L "$output" ] || { [ -e "$output" ] && [ ! -f "$output" ]; }; then
    printf 'Refusing to replace a non-regular output: %s\n' "$output" >&2
    exit 1
fi

# The completed output is renamed on the same filesystem. Neither generator
# failures nor interrupted runs may truncate a preceding bibliography.
temporary=$(mktemp -d './.ppl-dox-biblio.XXXXXX')
trap 'rm -rf "$temporary"' 0
trap 'exit 1' 1 2 3 15
cp "$input" "$temporary/bibliography.bib"
if [ -f "$output" ]; then
    cp -p "$output" "$temporary/bibliography.dox"
fi

# Use a simple local filename for BibTeX, including when the caller's paths
# contain spaces. All of bibtex2html's temporary files stay in this directory.
if (
    cd "$temporary" || exit 1
    TMPDIR=. bibtex2html -no-header -quiet -sort-as-bibtex -nodoc -noabstract \
        -nobibsource -style alpha --output - -doi-prefix https://doi.org/ \
        -named-field SOURCE 'Source code' bibliography.bib > bibliography.html
); then
    :
else
    status=$?
    printf 'Bibliography generation failed; preserved %s\n' "$output" >&2
    exit "$status"
fi

if sed -f "$script_dir/generate_dox_biblio.sed" \
    "$temporary/bibliography.html" > "$temporary/bibliography.dox"; then
    :
else
    status=$?
    printf 'Bibliography conversion failed; preserved %s\n' "$output" >&2
    exit "$status"
fi
if ! $GREP -q '^<DT>' "$temporary/bibliography.dox" \
    || ! $GREP -q '^</DL>' "$temporary/bibliography.dox"; then
    printf 'No complete bibliography generated; preserved %s\n' "$output" >&2
    exit 1
fi
if ! cmp -s "$input" "$temporary/bibliography.bib"; then
    printf 'Bibliography source changed; preserved %s\n' "$output" >&2
    exit 1
fi
mv -f "$temporary/bibliography.dox" "$output"

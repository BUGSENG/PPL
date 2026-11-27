#!/bin/bash
# This file is part of the Parma Polyhedra Library (PPL).
#
# The PPL is free software; you can redistribute it and/or modify it
# under the terms of the GNU Affero General Public License as published by
# the Free Software Foundation; version 3 of the License only.
#
# The PPL is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public
# License for more details.
#
# You should have received a copy of the GNU Affero General Public License
# along with this program. See COPYING or <https://www.gnu.org/licenses/>.

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -e
export LC_ALL=C

from_year=${1:-2025}
to_year=${2:-2026}
if [[ $# -gt 2 || ! $from_year =~ ^[0-9]{4}$
      || ! $to_year =~ ^[0-9]{4}$ || $to_year < $from_year ]]; then
  printf 'Usage: %s [from-year [to-year]]\n' "$0" >&2
  exit 1
fi
if [[ $from_year == "$to_year" ]]; then
  exit 0
fi

copyright='Copyright[[:blank:]]+(\([Cc]\)[[:blank:]]+|\\copyright\\[[:blank:]]+)?'
year='[0-9]{4}'
separator='[[:blank:]]*(--?|\\-)[[:blank:]]*'
earlier_years="($year($separator$year)?[[:blank:]]*,[[:blank:]]*)*"
holder='[[:blank:]]+BUGSENG[[:blank:]]+srl'
end_holder='[^[:alnum:]_]|$'
start_notice="$copyright$earlier_years"
notice="$start_notice($year$separator)?$from_year$holder($end_holder)"

file_list=$(mktemp "${TMPDIR:-/tmp}/bump_copyright_years.XXXXXXXXXX")
temp_file=
cleanup() {
  rm -f "$file_list"
  if [[ -n $temp_file ]]; then
    rm -f "$temp_file"
  fi
}
trap cleanup EXIT
trap 'exit 1' HUP INT TERM

# Read tracked paths relative to the current directory. Use working files
# so local edits to those files are preserved.
git ls-files -z -- . > "$file_list"
while IFS= read -r -d '' file; do
  file=./$file
  [[ -f $file && ! -L $file ]] || continue
  directory=${file%/*}
  parent=$directory
  while [[ $parent != . && ! -L $parent ]]; do
    parent=${parent%/*}
  done
  [[ $parent == . ]] || continue

  if $GREP -IEq "$notice" "$file"; then
    case $file in
      *.tex) new_separator='--' ;;
      *.[0-9]|*_extra_man_text) new_separator='\\-' ;;
      *) new_separator='-' ;;
    esac
    temp_file=$(mktemp "$directory/.ppl-copyright.XXXXXXXXXX")
    # cp -p preserves permissions on both BSD and GNU systems.
    cp -p "$file" "$temp_file"
    # The first rule keeps the last range's start and separator. The second
    # extends a final single year to a range, leaving earlier list items intact.
    sed -E \
      -e "s/($start_notice$year$separator)$from_year($holder)($end_holder)/\\1$to_year\\7\\8/g" \
      -e "s/($start_notice)$from_year($holder)($end_holder)/\\1$from_year$new_separator$to_year\\6\\7/g" \
      "$file" > "$temp_file"
    if cmp -s "$file" "$temp_file"; then
      rm -f "$temp_file"
    else
      status=$?
      if [[ $status -ne 1 ]]; then
        exit "$status"
      fi
      mv -f "$temp_file" "$file"
    fi
    temp_file=
  else
    status=$?
    if [[ $status -ne 1 ]]; then
      exit "$status"
    fi
  fi
done < "$file_list"

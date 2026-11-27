#!/bin/sh
# Check the complete solver transcript and each invocation's exit status.
# Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
# The PPL is free software; you can redistribute it and/or modify it under
# the terms of the GNU Affero General Public License as published by the Free
# Software Foundation; version 3 of the License only. The PPL is distributed WITHOUT ANY WARRANTY; without
# even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
# PURPOSE. See the GNU Affero General Public License for more details.
# You should have received a copy of the GNU Affero General Public License along
# with the PPL; see the file COPYING. If not, see <https://www.gnu.org/licenses/>.

if test "$#" -ne 4 && test "$#" -ne 5; then
  echo "Usage: $0 EXPECTED OBTAINED STATUSES HOST_OS [EXAMPLES_DIR]" >&2
  exit 2
fi
expected=$1
obtained=$2
statuses=$3
host_os=$4
LC_ALL=C
export LC_ALL

if test "$#" -eq 5; then
  examples=$5
  omitted=
  while IFS= read -r example; do
    if test ! -f "$examples/$example"; then
      omitted="$omitted $example"
    fi
  done <"$examples/checkout_only.txt" || exit 1
  if test -n "$omitted"; then
    # Only a documented checkout-only input may be absent. Select complete
    # expected command blocks so their exit statuses are filtered identically.
    ${AWK-awk} -v omitted="$omitted" '
      BEGIN {
        count = split(omitted, files, " ")
        for (i = 1; i <= count; ++i) absent[files[i]] = 1
        keep = 1
      }
      /^\*\*\* / { keep = !($NF in absent) }
      keep
    ' "$expected" >"$obtained.expected-selected" || exit 1
    expected=$obtained.expected-selected
  fi
fi

# The fixture, not the observed diagnostic, determines whether failure is
# expected. The solver's error handler exits with 1 for these overflows.
${AWK-awk} '
  /^\*\*\* / {
    if (seen) print status
    seen = 1
    status = 0
    next
  }
  /^PPL error code -6: (Positive|Negative) overflow\.$/ { status = 1 }
  END {
    if (!seen) exit 1
    print status
  }
' "$expected" >"$statuses.expected" || exit 1

normalize () {
  case $host_os in
    cygwin*)
      cr=`printf '\015'`
      ${SED-sed} -e "s/$cr\$//" -e 's/ppl_lpsol\.exe/ppl_lpsol/g' "$1" ;;
    mingw*)
      cr=`printf '\015'`
      # Keep the established Windows formatting concessions, but compare
      # every line, including status messages and optimum coordinates.
      ${SED-sed} -e "s/$cr\$//" -e 's/ppl_lpsol\.exe/ppl_lpsol/g' \
        -e 's/1e+012/1e+12/g' "$1" ;;
    solaris*)
      # Retain the historical precision concession for optimum values only.
      ${SED-sed} 's/^\(Optimum value: -*[0-9.]\{9\}\)[0-9]*$/\1/' "$1" ;;
    *) cat "$1" ;;
  esac
}

normalize "$expected" >"$obtained.expected-normalized" || exit 1
normalize "$obtained" >"$obtained.normalized" || exit 1
result=0
diff -u "$obtained.expected-normalized" "$obtained.normalized" || result=1
diff -u "$statuses.expected" "$statuses" || result=1
exit "$result"

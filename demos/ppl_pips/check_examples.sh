#!/bin/sh
# Check PIP examples without hiding producer or digest failures.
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

# References contain an output digest or the explicit result "overflow".
# Overflow requires exit 1 and the single checked-arithmetic diagnostic.
set -eu
LC_ALL=C
export LC_ALL

if test "$#" -lt 6; then
  echo "Usage: $0 PRODUCER EXAMPLES EXPECTED OBTAINED TOUGH MD5 [ARGS...]" >&2
  exit 1
fi
producer=$1
examples=$(CDPATH= cd "$2" && pwd)
expected=$3
obtained=$4
tough=$5
shift 5
workdir=$(pwd)/"check pips examples.$$"
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
: >"$obtained"
: >"$workdir/selected names"
for path in "$examples"/*.dat "$examples"/*.pip; do
  test -f "$path" || continue
  file=${path##*/}
  skip=no
  while IFS= read -r excluded; do
    if test "$file" = "$excluded"; then skip=yes; break; fi
  done <"$tough"
  test "$skip" = no || continue
  printf '%s\n' "$file" >>"$workdir/selected names"
done
if test ! -s "$workdir/selected names"; then
  echo 'No PIP examples were checked.' >&2
  exit 1
fi
sed 's/  [^ ][^ ]*  -$//' "$expected" >"$workdir/reference names"
if ! cmp "$workdir/reference names" "$workdir/selected names" \
    >/dev/null 2>&1; then
  echo 'Example selection does not match reference names.' >&2
  diff "$workdir/reference names" "$workdir/selected names" >&2 || :
  exit 1
fi
run_producer () {
  # CHECKER follows the existing configure/make convention: command plus args.
  # Keep input paths separately quoted and disable expansion of checker globs.
  input=$1
  format=$2
  set -f
  set -- ${PPL_PIPS_CHECKER-}
  "$@" "$producer" "$format" "$input"
}
while IFS= read -r file; do
  IFS= read -r reference <&3
  case $file in *.dat) format=-p ;; *.pip) format=-P ;; esac
  echo "ppl_pips $format $examples/$file"
  if run_producer "$examples/$file" "$format" \
      >"$workdir/stdout" 2>"$workdir/stderr"; then
    status=0
  else
    status=$?
  fi
  cat "$workdir/stderr" >&2
  if test "$reference" = "$file  overflow  -"; then
    tr -d '\015' <"$workdir/stderr" >"$workdir/diagnostic"
    if test "$status" -ne 1 \
        || ! awk '
          /^.+: arithmetic overflow \((Positive|Negative) overflow\.\)$/ {
            valid = 1
          }
          END { exit !(NR == 1 && valid) }
        ' "$workdir/diagnostic"; then
      echo "Expected checked-arithmetic overflow for $file (exit $status)." >&2
      exit 1
    fi
    printf '%s  overflow  -\n' "$file" >>"$obtained"
    continue
  fi
  if test "$status" -ne 0; then
    echo "ppl_pips failed for $file (exit $status)." >&2
    exit "$status"
  fi
  if test ! -s "$workdir/stdout"; then
    echo "ppl_pips produced no output for $file." >&2
    exit 1
  fi
  # Separate stages so a digest cannot mask a failed solver or normalizer.
  tr -d '\015' <"$workdir/stdout" >"$workdir/normalized"
  "$@" <"$workdir/normalized" >"$workdir/digest"
  printf '%s  ' "$file" >>"$obtained"
  cat "$workdir/digest" >>"$obtained"
done <"$workdir/selected names" 3<"$expected"
cmp "$obtained" "$expected"

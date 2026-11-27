#!/bin/sh
#/** @file
# @verifies PPL-SPEC-001734
# */
# Check lcdd examples without hiding producer or digest failures.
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

if test "$#" -lt 7; then
  echo "Usage: $0 PRODUCER MODE EXAMPLES EXPECTED OBTAINED TOUGH MD5 [ARGS...]" >&2
  exit 1
fi
producer=$1
mode=$2
examples=$(CDPATH= cd "$3" && pwd)
expected=$4
obtained=$5
tough=$6
shift 6
case $mode in file|directory) ;; *) exit 1 ;; esac
workdir=$(pwd)/"check lcdd examples.$$"
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
: >"$obtained"
: >"$workdir/selected names"
for path in "$examples"/*.ext "$examples"/*.ine; do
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
  echo 'No lcdd examples were checked.' >&2
  exit 1
fi
# Check the reference set before starting potentially expensive conversions.
# Drop references to optional inputs absent from this source tree.
if test -f "$examples/checkout_only.txt"; then
  omitted=
  while IFS= read -r file; do
    if test ! -f "$examples/$file"; then
      omitted="$omitted $file"
    fi
  done <"$examples/checkout_only.txt"
  if test -n "$omitted"; then
    awk -v omitted="$omitted" '
      BEGIN {
        count = split(omitted, files, " ")
        for (i = 1; i <= count; ++i) absent[files[i]] = 1
      }
      {
        name = $0
        sub(/  [^ ][^ ]*  -$/, "", name)
        if (!(name in absent)) print
      }
    ' "$expected" >"$workdir/expected"
    expected="$workdir/expected"
  fi
fi
# Strip only the digest suffix, preserving spaces within example names.
sed 's/  [^ ][^ ]*  -$//' "$expected" >"$workdir/reference names"
if ! cmp "$workdir/reference names" "$workdir/selected names" \
    >/dev/null 2>&1; then
  echo 'Example selection does not match reference names.' >&2
  diff "$workdir/reference names" "$workdir/selected names" >&2 || :
  exit 1
fi
while IFS= read -r file; do
  IFS= read -r reference <&3
  path="$examples/$file"
  case_dir="$workdir/case"
  mkdir "$case_dir"
  echo "ppl_lcdd $path"
  if (cd "$case_dir" && "$producer" "$path") \
      >"$case_dir/stdout" 2>"$case_dir/stderr"; then
    status=0
  else
    status=$?
  fi
  cat "$case_dir/stderr" >&2
  if test "$reference" = "$file  overflow  -"; then
    tr -d '\015' <"$case_dir/stderr" >"$case_dir/diagnostic"
    if test "$status" -ne 1 \
        || ! awk '
          /^.+: arithmetic overflow \((Positive|Negative) overflow\.\)$/ {
            valid = 1
          }
          END { exit !(NR == 1 && valid) }
        ' "$case_dir/diagnostic"; then
      echo "Expected checked-arithmetic overflow for $file (exit $status)." >&2
      exit 1
    fi
    printf '%s  overflow  -\n' "$file" >>"$obtained"
    rm -rf "$case_dir"
    continue
  fi
  if test "$status" -ne 0; then
    echo "ppl_lcdd failed for $file (exit $status)." >&2
    exit "$status"
  fi
  if test "$mode" = file; then
    payload="$case_dir/stdout"
  else
    if test -s "$case_dir/stdout"; then
      echo "ppl_lcdd unexpectedly wrote to stdout for $file." >&2
      exit 1
    fi
    payload="$case_dir/$file.out"
  fi
  if test ! -s "$payload"; then
    echo "ppl_lcdd produced no output for $file." >&2
    exit 1
  fi
  # Run each stage separately: a successful digest cannot mask a failed tool.
  tr -d '\015' <"$payload" >"$case_dir/normalized"
  "$@" <"$case_dir/normalized" >"$case_dir/digest"
  printf '%s  ' "$file" >>"$obtained"
  cat "$case_dir/digest" >>"$obtained"
  rm -rf "$case_dir"
done <"$workdir/selected names" 3<"$expected"
cmp "$obtained" "$expected"

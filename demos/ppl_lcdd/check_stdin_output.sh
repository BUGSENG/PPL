#!/bin/sh
# Check that stdin output uses stdout or the explicit destination.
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

set -eu
: "${GREP:=grep}"
: "${FGREP:=$GREP -F}"
LC_ALL=C
export LC_ALL

case $PPL_LCDD_MODE in file|directory) ;; *) exit 1 ;; esac
testdir=$(pwd)
workdir="$testdir/check stdin output.$$"
(umask 077 && mkdir "$workdir") || exit 1
# Solaris rm refuses to remove a directory containing the current directory.
trap 'cd "$testdir" && rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
mkdir "$workdir/named output" "$workdir/stdin output" "$workdir/default output"
input="$workdir/input file.ine"
cp "$PPL_LCDD_SRCDIR/examples/cube3.ine" "$input"
if test "$PPL_LCDD_MODE" = file; then
  reference="$workdir/named output/reference.out"
  "$PPL_LCDD" -o "$reference" "$input" >"$workdir/named stdout"
else
  reference="$workdir/named output/input file.ine.out"
  "$PPL_LCDD" -o "$workdir/named output" "$input" >"$workdir/named stdout"
fi
test ! -s "$workdir/named stdout"
test -s "$reference"
cd "$workdir/default output"
"$PPL_LCDD" <"$input" >"$workdir/default stdout"
cmp "$reference" "$workdir/default stdout"
test ! -e stdin.out
if test "$PPL_LCDD_MODE" = file; then
  output="$workdir/stdin output/stdin result.out"
  "$PPL_LCDD" -o "$output" <"$input" >"$workdir/explicit stdout"
else
  output="$workdir/stdin output/stdin.out"
  "$PPL_LCDD" -o "$workdir/stdin output" <"$input" >"$workdir/explicit stdout"
fi
test ! -s "$workdir/explicit stdout"
cmp "$reference" "$output"
cmp "$PPL_LCDD_SRCDIR/examples/cube3.ine" "$input"
echo 'Standard-input output routing passed.'

# @verifies PPL-SPEC-001734
"$PPL_LCDD" -h >"$workdir/help"
check_limit() {
  limit=$1
  option=$2
  value=$3
  diagnostic=$4
  if $FGREP -e "$limit" "$workdir/help" > /dev/null; then
    "$PPL_LCDD" "${option}${value}" <"$input" >"$workdir/limited stdout"
    cmp "$reference" "$workdir/limited stdout"
    return
  fi
  result=0
  "$PPL_LCDD" "${option}${value}" "$workdir/nonexistent input" \
    >"$workdir/unavailable stdout" 2>"$workdir/unavailable stderr" || result=$?
  test "$result" -eq 1
  test ! -s "$workdir/unavailable stdout"
  $FGREP -e "$diagnostic" "$workdir/unavailable stderr" > /dev/null
}

# The cube needs negligible CPU time. Zero avoids imposing an address-space
# limit on builds with instrumented allocators and the same conversion applies.
check_limit --max-cpu -C 60 'CPU time limits (-C, --max-cpu) are unavailable'
check_limit --max-memory -R 0 'address-space limits (-R, --max-memory) are unavailable'
if ! $FGREP -e 'does not support long options' "$workdir/help" > /dev/null; then
  check_limit --max-cpu --max-cpu= 0 'CPU time limits (-C, --max-cpu) are unavailable'
  check_limit --max-memory --max-memory= 0 'address-space limits (-R, --max-memory) are unavailable'
fi
echo 'Resource-limit option handling passed.'

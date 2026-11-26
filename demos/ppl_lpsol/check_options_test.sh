#!/bin/sh
# Regression tests for solver option validation and conversion errors.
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

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
: "${FGREP:=$GREP -F}"
export GREP FGREP

solver=./ppl_lpsol
test -x "$solver" || solver=./ppl_lpsol.exe
workdir=check-options-test.$$
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
LC_ALL=C
export LC_ALL

check () {
  expected_status=$1
  diagnostic=$2
  shift 2
  # Help exits during option parsing, before any limit is applied or any
  # solver input/output file is opened.
  if "$solver" "$@" -h >"$workdir/output" 2>"$workdir/error"; then
    status=0
  else
    status=$?
  fi
  if test "$status" != "$expected_status"; then
    echo "options $*: expected status $expected_status, got $status" >&2
    cat "$workdir/error" >&2
    exit 1
  fi
  if test "$expected_status" = 0; then
    test ! -s "$workdir/error" \
      && $GREP '^Usage:' "$workdir/output" >/dev/null || exit 1
  else
    $FGREP "$diagnostic" "$workdir/error" >/dev/null || exit 1
  fi
}

check 0 ''
cp "$workdir/output" "$workdir/help" || exit 1
check 0 '' -R 0
check 1 'a non-negative integer' -R ''
check 1 'a non-negative integer' -R not-a-number
check 1 'a non-negative integer' -R -1

# Exceeds LONG_MAX on both 32-bit and 64-bit hosts, and must saturate.
huge=9999999999999999999999999999999999999999
check 0 '' -R "$huge"

# Validate finite comparison tolerances in serial and worker builds.
if $FGREP '  -c,' "$workdir/help" >/dev/null; then
  check 0 '' -R "$huge" -c0
  check 0 '' -c0 -R "$huge"
  check 1 'non-negative floating point number' -c1e999999
  check 1 'non-negative floating point number' -c-1
  check 1 'non-negative floating point number' -cNaN
  check 1 'non-negative floating point number' -cinf
  check 1 'non-negative floating point number' --check=
fi

echo 'Solver option regressions passed.'

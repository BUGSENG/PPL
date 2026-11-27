#!/bin/sh
# Regression tests for the solver transcript and exit-status checks.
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

srcdir=`CDPATH= cd "\`dirname "$0"\`" && pwd` || exit 1
workdir=`pwd`/check-output-test.$$
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
cd "$workdir" || exit 1
LC_ALL=C
export LC_ALL

cat >expected <<'EOF'
*** ./ppl_lpsol -s success.mps
Optimum value: 1.234567891
Optimum location:
x1 = 1e+12
*** ./ppl_lpsol -s overflow.mps
PPL error code -6: Positive overflow.
*** ./ppl_lpsol -s feasible.mps
Feasible problem.
EOF
printf '0\n1\n0\n' >correct_statuses

reset_output () {
  cp expected obtained && cp correct_statuses statuses || exit 1
}

check () {
  expected_result=$1
  platform=$2
  description=$3
  if "${CONFIG_SHELL-/bin/sh}" "$srcdir/check_output.sh" \
       expected obtained statuses "$platform" >diagnostics 2>&1; then
    result=pass
  else
    result=fail
  fi
  if test "$result" != "$expected_result"; then
    echo "$description: expected $expected_result, got $result" >&2
    cat diagnostics >&2
    exit 1
  fi
}

for platform in linux-gnu darwin cygwin mingw32 solaris2.11; do
  reset_output
  check pass "$platform" 'valid success and overflow statuses'
  for invalid in 1 127 139; do
    printf '%s\n1\n0\n' "$invalid" >statuses
    check fail "$platform" 'unexpected failure after correct output'
  done
  printf '0\n0\n0\n' >statuses
  check fail "$platform" 'overflow incorrectly exits successfully'
  printf '0\n2\n0\n' >statuses
  check fail "$platform" 'overflow exits with the wrong failure status'
  printf '0\n1\n' >statuses
  check fail "$platform" 'missing status'
  printf '0\n1\n0\n0\n' >statuses
  check fail "$platform" 'extra status'
  printf '0\nerror\n0\n' >statuses
  check fail "$platform" 'malformed status'
  cp correct_statuses statuses || exit 1
  for change in \
    's/Feasible problem\./Unbounded problem./' \
    's/x1 = 1e+12/x1 = 2e+12/' \
    's/Positive overflow/Negative overflow/' \
    '/Feasible problem/d' \
    '/^\*\*\* .*feasible.mps/d'; do
    sed "$change" expected >obtained || exit 1
    check fail "$platform" 'non-optimum output differs'
  done
  cp expected obtained || exit 1
  echo 'Unexpected extra output.' >>obtained
  check fail "$platform" 'extra output'
done

# Normalize Windows line endings and the executable suffix only where needed.
sed 's/ppl_lpsol/ppl_lpsol.exe/' expected >windows || exit 1
awk '{ printf "%s\r\n", $0 }' windows >obtained || exit 1
check pass cygwin 'Cygwin executable suffix and CRLF'
check pass mingw32 'MinGW executable suffix and CRLF'
check fail darwin 'Darwin still requires exact output'
sed 's/1e+12/1e+012/' windows >obtained || exit 1
check pass mingw32 'MinGW exponent padding'
check fail cygwin 'exponent padding is a MinGW-only concession'

sed 's/1.234567891/1.234567899/' expected >obtained || exit 1
check pass solaris2.11 'historical Solaris optimum precision'
check fail linux-gnu 'other hosts require the complete optimum'
sed 's/1.234567891/1.234567799/' expected >obtained || exit 1
check fail solaris2.11 'Solaris retained optimum digits differ'
sed 's/x1 = 1e+12/x1 = 1e+13/' expected >obtained || exit 1
check fail solaris2.11 'Solaris coordinates are checked in full'

# A release archive leaves out declared checkout-only fixtures. The other
# transcript blocks and exit statuses still have to match in full.
mkdir examples || exit 1
printf '%s\n' overflow.mps >examples/checkout_only.txt
awk '/^\*\*\* / { omit = ($NF == "overflow.mps") } !omit' expected >obtained
printf '0\n0\n' >statuses
"${CONFIG_SHELL-/bin/sh}" "$srcdir/check_output.sh" \
  expected obtained statuses darwin examples || exit 1
touch examples/overflow.mps || exit 1
if "${CONFIG_SHELL-/bin/sh}" "$srcdir/check_output.sh" \
     expected obtained statuses darwin examples >diagnostics 2>&1; then
  echo 'A present checkout-only input must be checked.' >&2
  exit 1
fi
reset_output
"${CONFIG_SHELL-/bin/sh}" "$srcdir/check_output.sh" \
  expected obtained statuses darwin examples || exit 1

reset_output
: >expected
check fail linux-gnu 'empty expected fixture'
echo 'Solver output and exit-status regressions passed.'

#!/bin/sh
#/** @file
# @verifies PPL-SPEC-001705 Checks fractional objective constants in supported solving modes.
# */
# Regression tests for fractional MPS objective constants.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
# The PPL is free software; you can redistribute it and/or modify it under
# the terms of the GNU Affero General Public License as published by the Free
# Software Foundation; version 3 of the License only. The PPL is distributed
# WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
# or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
# for more details. See COPYING or <https://www.gnu.org/licenses/>.
#
# Verifies PPL-LLR-000220: constant terms survive objective denominator clearing.

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
: "${FGREP:=$GREP -F}"
export GREP FGREP

workdir=check-objective-test.$$
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
LC_ALL=C
export LC_ALL
. "${srcdir:-.}/lpsol_test_functions.sh"
lpsol_init || exit 1
checks=plain
if $FGREP '  -c,' "$workdir/help" >/dev/null; then
  checks='plain checked'
fi

for model in half negative_half eighth negative_eighth; do
  case "$model" in
    half) constant=.5; expected=0.5; tolerance=0 ;;
    negative_half) constant=-.5; expected=-0.5; tolerance=0 ;;
    eighth) constant=.125; expected=0.125; tolerance=0 ;;
    negative_eighth) constant=-.125; expected=-0.125; tolerance=0 ;;
  esac
  cat >"$workdir/$model.mps" <<EOF
NAME OBJECTIVE
ROWS
 N COST
 E FIX
COLUMNS
 X COST 1 FIX 1
RHS
 RHS1 FIX 0 COST $constant
ENDATA
EOF
  for mode in -m -M; do
    for schedule in batch incremental; do
      for check in $checks; do
        set -- "$mode"
        if test "$schedule" = incremental; then set -- "$@" -i; fi
        if test "$check" = checked; then set -- "$@" "-c$tolerance"; fi
        result="$workdir/result"
        if ! lpsol_run "$result" -s -r -v2 "$@" \
             "$workdir/$model.mps" >"$workdir/stdout" 2>"$workdir/stderr"; then
          echo "$model $mode $schedule $check: solver failed" >&2
          cat "$workdir/stderr" >&2
          exit 1
        fi
        if ! $FGREP -x "Optimum value: $expected" "$result" >/dev/null; then
          echo "$model $mode $schedule $check: wrong objective constant" >&2
          cat "$result" >&2
          exit 1
        fi
      done
    done
  done
done

if test "$checks" = 'plain checked' &&
   test "${COEFFICIENT_MNEMONIC:-}" = mpz; then
  # With X fixed to 3, GLPK's rounded double objective differs from PPL's
  # exact product. The difference exceeds the same absolute tolerance.
  cat >"$workdir/scaled.mps" <<'EOF'
NAME SCALED
ROWS
 N COST
 E FIX
COLUMNS
 MARK0 'MARKER' 'INTORG'
 X COST 1000000000.1 FIX 1
 MARK1 'MARKER' 'INTEND'
RHS
 RHS1 FIX 3
BOUNDS
 UP UB X 5
ENDATA
EOF
  if ! lpsol_run "$workdir/result" -s -m --check "$workdir/scaled.mps" \
       >"$workdir/stdout" 2>"$workdir/stderr"; then
    cat "$workdir/stderr" >&2
    exit 1
  fi
  if lpsol_run "$workdir/result" -s -m --check=1e-9 "$workdir/scaled.mps" \
       >"$workdir/stdout" 2>"$workdir/stderr" ||
     ! $FGREP "check failed: for GLPK the problem's optimum" \
       "$workdir/stderr" >/dev/null ||
     ! $FGREP "exceeds tolerance" "$workdir/stderr" >/dev/null; then
    echo 'The explicit absolute GLPK check should detect the rounding difference.' >&2
    exit 1
  fi
fi

echo 'Fractional objective constants passed.'

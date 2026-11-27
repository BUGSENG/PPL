#!/bin/sh
#/** @file
# @verifies PPL-SPEC-001705 Checks literal optima, infeasibility and decisive column bounds.
# */
# Test ordinary rows together with decisive MPS variable bounds.
# Requirement: PPL-LLR-000220.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com).
# This file is part of the Parma Polyhedra Library, distributed under
# the GNU Affero General Public License, version 3 only. There is NO WARRANTY.
# See COPYING for the license terms.

workdir=check-bounds-test.$$
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
LC_ALL=C
export LC_ALL
. "${srcdir:-.}/lpsol_test_functions.sh"
lpsol_init || exit 1

cat >"$workdir/fixed.mps" <<'EOF'
NAME box_fixed_4
ROWS
 N COST
 G LO0
 L UP0
 G LO1
 L UP1
 G LO2
 L UP2
 G LO3
 L UP3
COLUMNS
 X0 COST 1
 X0 LO0 1
 X0 UP0 1
 X1 COST 1
 X1 LO1 1
 X1 UP1 1
 X2 COST 1
 X2 LO2 1
 X2 UP2 1
 X3 COST 1
 X3 LO3 1
 X3 UP3 1
RHS
 RHS1 LO0 -1
 RHS1 UP0 1
 RHS1 LO1 -1
 RHS1 UP1 1
 RHS1 LO2 -1
 RHS1 UP2 1
 RHS1 LO3 -1
 RHS1 UP3 1
BOUNDS
 FX BND X0 0
 FX BND X1 0
 FX BND X2 0
 FX BND X3 0
ENDATA
EOF

cat >"$workdir/empty.mps" <<'EOF'
NAME box_empty_4
ROWS
 N COST
 G LO0
 L UP0
 G LO1
 L UP1
 G LO2
 L UP2
 G LO3
 L UP3
COLUMNS
 X0 COST 1
 X0 LO0 1
 X0 UP0 1
 X1 COST 1
 X1 LO1 1
 X1 UP1 1
 X2 COST 1
 X2 LO2 1
 X2 UP2 1
 X3 COST 1
 X3 LO3 1
 X3 UP3 1
RHS
 RHS1 LO0 -1
 RHS1 UP0 1
 RHS1 LO1 -1
 RHS1 UP1 1
 RHS1 LO2 -1
 RHS1 UP2 1
 RHS1 LO3 -1
 RHS1 UP3 1
BOUNDS
 FX BND X0 2
 FX BND X1 0
 FX BND X2 0
 FX BND X3 0
ENDATA
EOF

cat >"$workdir/redundant.mps" <<'EOF'
NAME REDUNDANT
ROWS
 N COST
 L R0
 L R1
 L R2
COLUMNS
 X COST 2 R0 1
 X R1 1 R2 1
 Y COST 1 R0 1
 Y R1 2 R2 3
RHS
 RHS1 R0 1 R1 2
 RHS1 R2 3
ENDATA
EOF

cat >"$workdir/half.mps" <<'EOF'
NAME bound_essential_integer_half
ROWS
 N COST
 E HALF
COLUMNS
 X COST 1
 X HALF 2
RHS
 RHS1 HALF 1
BOUNDS
 LI BND X 0
 UI BND X 1
ENDATA
EOF

# No ordinary rows; column bounds alone define -2 <= x <= 3.
cat >"$workdir/columns.mps" <<'EOF'
NAME COLUMNS
ROWS
 N COST
COLUMNS
 X COST 1
BOUNDS
 LO BND X -2
 UP BND X 3
ENDATA
EOF

check () {
  name=$1
  outcome=$2
  optimum=$3
  model=$4
  shift 4
  prefix=$workdir/$name-$mode-$comparison
  method=-s
  if test "$mode" = enumeration; then method=-e; fi
  if test "$mode" = incremental; then set -- -i "$@"; fi
  if test "$comparison" = checked; then set -- -c0 "$@"; fi
  if ! lpsol_run "$prefix.output" "$method" -p1 -v2 "$@" \
       "$workdir/$model.mps" >"$prefix.screen" 2>"$prefix.error"; then
    cat "$prefix.error" >&2
    exit 1
  fi
  tr -d '\015' <"$prefix.output" >"$prefix.normalized" || exit 1
  if ! awk -v outcome="$outcome" -v optimum="$optimum" '
    /^(Feasible|Unfeasible|Unbounded) problem[.]$/ {
      ++results
      if ($0 != outcome " problem.") bad = 1
    }
    /^Optimum value: / {
      ++results
      if (NF != 3 || $3 !~ /^[-+]?([0-9]+([.][0-9]*)?|[.][0-9]+)([eE][-+]?[0-9]+)?$/)
        bad = 1
      if (outcome != "Optimized" || ($3 + 0) != (optimum + 0)) bad = 1
    }
    END { exit !(results == 1 && !bad) }
  ' "$prefix.normalized"; then
    echo "$name ($mode): unexpected result" >&2
    cat "$prefix.output" >&2
    exit 1
  fi
}

for mode in enumeration batch incremental; do
  for comparison in plain checked; do
    check fixed Optimized 0 fixed -r -M
    check empty Unfeasible 0 empty -r -M
    check redundant Optimized 2 redundant -r -M
    check column_max Optimized 3 columns -r -M
    check column_min Optimized -2 columns -r -m
    check half_relaxation Optimized 0.5 half -r -M
    if test "$mode" != enumeration; then
      check half_integer Unfeasible 0 half -M
    fi
  done
done

echo 'Ordinary-row and column-bound solver regressions passed (40 runs).'

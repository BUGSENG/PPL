#!/bin/sh
# Regression tests for incremental simplex and mixed-integer solving.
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
export GREP

workdir=check-incremental-test.$$
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
LC_ALL=C
export LC_ALL
. "${srcdir:-.}/lpsol_test_functions.sh"
lpsol_init || exit 1

# With x,y >= 0 and x+y <= 1, maximize 2x+y at (1,0), with value 2.
# The minimum is 0. Rational optima and integrality are checked below.
cat >"$workdir/bounded.mps" <<'EOF'
NAME BOUNDED
ROWS
 N COST
 L SUM
COLUMNS
 X COST 2 SUM 1
 Y COST 1 SUM 1
RHS
 RHS1 SUM 1
ENDATA
EOF

# The relaxation has maximum 3/2; the integer maximum is 1.
cat >"$workdir/integer.mps" <<'EOF'
NAME INTEGER
ROWS
 N COST
 L UPPER
COLUMNS
 X COST 1 UPPER 2
RHS
 RHS1 UPPER 3
BOUNDS
 UI BND X 2
ENDATA
EOF

cat >"$workdir/infeasible.mps" <<'EOF'
NAME EMPTY
ROWS
 N COST
 G LOWER
 L UPPER
COLUMNS
 X COST 1 LOWER 1
 X UPPER 1
RHS
 RHS1 LOWER 2 UPPER 1
ENDATA
EOF

cat >"$workdir/unbounded.mps" <<'EOF'
NAME UNBOUND
ROWS
 N COST
 G LOWER
COLUMNS
 X COST 1 LOWER 1
RHS
 RHS1 LOWER 1
ENDATA
EOF

# The equality admits x=1/2 in the relaxation and no integer solution.
cat >"$workdir/integer-infeasible.mps" <<'EOF'
NAME INTEMPTY
ROWS
 N COST
 E HALF
COLUMNS
 X COST 1 HALF 2
RHS
 RHS1 HALF 1
BOUNDS
 UI BND X 1
ENDATA
EOF

check () {
  name=$1
  outcome=$2
  optimum=$3
  model=$4
  shift 4
  prefix=$workdir/$name-$mode-$comparison
  if test "$mode" = incremental; then
    set -- -i "$@"
  fi
  if test "$comparison" = checked; then
    set -- -c0 "$@"
  fi
  if ! lpsol_run "$prefix.output" -s -p1 -v4 "$@" \
       "$workdir/$model.mps" >"$prefix.screen" 2>"$prefix.error"; then
    echo "$name ($mode): solver failed" >&2
    cat "$prefix.error" >&2
    exit 1
  fi
  tr -d '\015' <"$prefix.output" >"$prefix.normalized" || exit 1
  if ! awk -v outcome="$outcome" -v optimum="$optimum" '
    /^(Feasible|Unfeasible|Unbounded) problem\.$/ {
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
    echo "$name ($mode): unexpected result (wanted $outcome $optimum)" >&2
    cat "$prefix.output" >&2
    exit 1
  fi
  # At verbosity 4, incremental solving reports the constraint being added.
  # Require that trace so accidentally dropping -i cannot turn this into
  # another batch-only check.
  if test "$mode" = incremental \
       && ! $GREP '^Solving constraint [1-9][0-9]*$' "$prefix.normalized" >/dev/null; then
    echo "$name: incremental constraint trace missing" >&2
    exit 1
  fi
}

for mode in batch incremental; do
  for comparison in plain checked; do
    check relaxed_max Optimized 2 bounded -r -M
    check relaxed_min Optimized 0 bounded -r -m
    check integer_max Optimized 1 integer -M
    check relaxed_integer_max Optimized 1.5 integer -r -M
    check feasible Feasible 0 bounded -r -n
    check infeasible_opt Unfeasible 0 infeasible -M
    check infeasible_sat Unfeasible 0 infeasible -n
    check unbounded_opt Unbounded 0 unbounded -M
    check unbounded_sat Feasible 0 unbounded -n
    check integer_infeasible_opt Unfeasible 0 integer-infeasible -M
    check integer_infeasible_sat Unfeasible 0 integer-infeasible -n
    check relaxed_half Optimized 0.5 integer-infeasible -r -M
  done
done

echo 'Batch and incremental solver regressions passed (48 runs).'

#!/bin/sh
# Regression checks for generated Prolog test-body validation.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# The PPL is free software under the GNU Affero General Public License, version 3 only. See COPYING for details.

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu
awk_program=$1
checker=$2
workdir=check-test-bodies.$$
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15

cat >"$workdir/valid" <<'EOF'
  (ppl_example_3_test
      -> write_error(example)
      ; write_success(example)),
:- dynamic(ppl_example_3_test/0).
ppl_example_3_test :- fail.
ppl_example_3_test :- another_case.
(ppl_fact_1_test
 -> failed ; passed),
ppl_fact_1_test.
(ppl_example_BHZ03_H79_H79_widening_assign_2_test
 -> failed ; passed),
ppl_example_BHZ03_H79_H79_widening_assign_2_test :- fail.
(ppl_example_generalized_affine_image_lhs_rhs_4_test
 -> failed ; passed),
ppl_example_generalized_affine_image_lhs_rhs_4_test :- fail.
all_class_dependent_predicates(
 [ppl_example_BHZ03_H79_H79_widening_assign,
  ppl_example_generalized_affine_image_lhs_rhs,
  ppl_delete_example]
).
EOF
"$awk_program" -f "$checker" "$workdir/valid"

# A declaration with no clause and an obsolete, differently named body
# reproduce the false-success mechanism of the old generated tests.
cat >"$workdir/missing" <<'EOF'
(ppl_missing_3_test
 -> failed ; passed),
:- dynamic(ppl_missing_3_test/0).
ppl_missing_2_test :- fail.
EOF
if "$awk_program" -f "$checker" "$workdir/missing" >"$workdir/diagnostic"; then
  echo 'Missing generated Prolog test body was accepted' >&2
  exit 1
fi
$GREP 'Generated Prolog test has no body: ppl_missing_3_test' \
  "$workdir/diagnostic" >/dev/null

# A body alone cannot compensate for a test omitted from the driver.
cat >"$workdir/unscheduled" <<'EOF'
all_class_dependent_predicates(
 [ppl_example_BHZ03_H79_H79_widening_assign,
  ppl_example_generalized_affine_preimage_lhs_rhs]
).
ppl_example_BHZ03_H79_H79_widening_assign_2_test :- fail.
ppl_example_generalized_affine_preimage_lhs_rhs_4_test :- fail.
EOF
if "$awk_program" -f "$checker" "$workdir/unscheduled" >"$workdir/diagnostic"; then
  echo 'Unscheduled recovered Prolog tests were accepted' >&2
  exit 1
fi
for name in ppl_example_BHZ03_H79_H79_widening_assign_2_test \
            ppl_example_generalized_affine_preimage_lhs_rhs_4_test; do
  $GREP "Selected Prolog predicate has no scheduled test: $name" \
    "$workdir/diagnostic" >/dev/null
done

# The C and NNC tests call one shared comparison helper in the same file.
cat >"$workdir/helper" <<'EOF'
___BEGIN_OF_FILE___ example.pl << ___END_OF_FILE___
:- discontiguous(ppl_example_individually_and_compare_with_batch/3).
ppl_example_individually_and_compare_with_batch(X, Y, []) :- X = Y.
ppl_example_individually_and_compare_with_batch(X, Y, [R|RS]) :-
  add(X, R), ppl_example_individually_and_compare_with_batch(X, Y, RS).
ppl_example_c_test :- ppl_example_individually_and_compare_with_batch(X, Y, RS).
ppl_example_nnc_test :- ppl_example_individually_and_compare_with_batch(X, Y, RS).
___END_OF_FILE___
EOF
"$awk_program" -f "$checker" "$workdir/helper"
cat "$workdir/helper" "$workdir/helper" >"$workdir/duplicate-helper"
sed '/^ppl_example_individually_and_compare_with_batch(X, Y, \[\])/d' \
  "$workdir/helper" >"$workdir/missing-clause"
sed '/^:- discontiguous/d' "$workdir/helper" >"$workdir/missing-declaration"
sed 's/^ppl_example_c_test/___BEGIN_OF_FILE___ other.pl << ___END_OF_FILE___\
ppl_example_c_test/' "$workdir/helper" >"$workdir/misplaced-helper"
for fixture in duplicate-helper missing-clause missing-declaration misplaced-helper; do
  if "$awk_program" -f "$checker" "$workdir/$fixture" >"$workdir/diagnostic"; then
    echo "Invalid generated Prolog comparison helper was accepted: $fixture" >&2
    exit 1
  fi
  $GREP 'Generated Prolog comparison helper needs one declaration and two clauses:' \
    "$workdir/diagnostic" >/dev/null
done
echo 'Generated Prolog test-body checker regressions passed.'

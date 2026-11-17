/* Test Octagonal_Shape::is_empty() .
   Copyright (C) 2001-2010 Roberto Bagnara
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include "rationalreference.hh"

namespace {

/*!
    @verifies PPL-SPEC-001155
*/
bool
explicit_empty_and_universe_have_opposite_emptiness() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc1(2, EMPTY);

  bool empty1 = oc1.is_empty();

  nout << "*** oc1.is_empty() ***" << endl;
  nout << (empty1 ? "true" : "false ") << endl;

  TOctagonal_Shape oc2(2, UNIVERSE);

  bool empty2 = oc2.is_empty();

  nout << "*** oc2.is_empty() ***" << endl;
  nout << (empty2 ? "true" : "false") << endl;

  return empty1 && !empty2;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
compatible_unary_and_difference_bounds_are_nonempty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);

  oc.add_constraint(A == 0);
  oc.add_constraint(C >= 0);
  oc.add_constraint(B - C >= 1);

  print_constraints(oc, "*** oc ***");

  bool empty = oc.is_empty();

  nout << "*** oc.is_empty() ***" << endl;
  nout << (empty ? "true" : "false") << endl;

  return !empty;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
negative_difference_cycle_distinguishes_inconsistent_and_feasible_systems() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oc1(5);
  oc1.add_constraint(A <= 3);
  oc1.add_constraint(D <= 3);
  oc1.add_constraint(B - A <= 0);
  oc1.add_constraint(C - A <= -2);
  oc1.add_constraint(E - A <= 2);
  oc1.add_constraint(-B <= 0);
  oc1.add_constraint(C - B <= 5);
  oc1.add_constraint(D - C <= -6);
  oc1.add_constraint(A - D <= 5);
  oc1.add_constraint(E - D <= 2);
  oc1.add_constraint(-E <= -5);
  oc1.add_constraint(C - E <= 7);

  print_constraints(oc1, "*** oc1 ***");

  bool empty = oc1.is_empty();

  nout << "*** oc1.is_empty() ***" << endl;
  nout << (empty ? "true" : "false") << endl;

  TOctagonal_Shape oc2(5);
  oc2.add_constraint(A <= 3);
  oc2.add_constraint(D <= 3);
  oc2.add_constraint(B - A <= 0);
  oc2.add_constraint(C - A <= 2);
  oc2.add_constraint(E - A <= 2);
  oc2.add_constraint(-B <= 0);
  oc2.add_constraint(C - B <= 5);
  oc2.add_constraint(D - C <= 6);
  oc2.add_constraint(A - D <= 5);
  oc2.add_constraint(E - D <= 2);
  oc2.add_constraint(-E <= 5);
  oc2.add_constraint(C - E <= 7);

  print_constraints(oc2, "*** oc2 ***");

  bool empty1 = oc2.is_empty();

  nout << "*** oc2.is_empty() ***" << endl;
  nout << (empty1 ? "true" : "false") << endl;

  return empty && !empty1;
}

// Every direct bound in these systems is representable.  Their four bounds
// add up to last+1, even when rounded intermediate paths lose the unit.
/*!
  @verifies PPL-SPEC-001155
*/
mpz_class
cycle_scale() {
  using Coeff = TOctagonal_Shape::coefficient_type;
  mpz_class k = 1;
  const int exponent
    = !std::numeric_limits<Coeff>::is_exact
      ? std::numeric_limits<Coeff>::digits+1
      : (std::numeric_limits<Coeff>::is_bounded ? 2 : 25);
  k <<= exponent;
  return k;
}

/*!
  @verifies PPL-SPEC-001155
*/
Rational_Reference::Polyhedron
cycle_constraints(int last) {
  const Variable A(0), B(1), C(2), D(3);
  const mpz_class k = cycle_scale();
  Rational_Reference::Polyhedron cs(4);
  cs.add_bound(A-D, LESS_OR_EQUAL, k);
  cs.add_constraint(B-A <= 1);
  cs.add_bound(C-B, LESS_OR_EQUAL, -k);
  cs.add_constraint(D-C <= last);
  return cs;
}

/*!
  @verifies PPL-SPEC-001155
*/
bool
check_empty_set(TOctagonal_Shape& oct,
                const Rational_Reference::Polyhedron& expected,
                const char* label) {
  const bool empty = oct.is_empty();
  const bool expected_empty = expected.is_empty();
  const bool same_set = Rational_Reference::Polyhedron(oct) == expected;
  const bool repeated = oct.is_empty() == expected_empty;
  nout << label << ": empty=" << empty
       << ", expected=" << expected_empty
       << ", same set=" << same_set << endl;
  return empty == expected_empty && same_set && repeated;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
scaled_four_edge_cycles_match_exact_polyhedral_feasibility() {
  bool ok = true;
  for (int last = -2; last <= 0; ++last) {
    const auto cs = cycle_constraints(last);
    const Rational_Reference::Polyhedron expected(cs);
    auto oct = cs.octagonal_shape<TOctagonal_Shape::coefficient_type_base>(false);
    // last=-2 is inconsistent; -1 is its feasible boundary and 0 has slack.
    ok &= expected.is_empty() == (last == -2);
    ok &= check_empty_set(oct, expected, "four-edge cycle");
    TOctagonal_Shape copy(oct);
    ok &= check_empty_set(copy, expected, "copied cycle");
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
refining_a_cached_feasible_cycle_detects_inconsistency() {
  const Variable C(2), D(3);
  const auto feasible = cycle_constraints(-1);
  const Rational_Reference::Polyhedron feasible_exact(feasible);
  auto oct = feasible.octagonal_shape<TOctagonal_Shape::coefficient_type_base>(false);
  bool ok = check_empty_set(oct, feasible_exact, "cached feasible cycle");

  oct.add_constraint(D-C <= -2);
  const Rational_Reference::Polyhedron empty_exact(cycle_constraints(-2));
  ok &= check_empty_set(oct, empty_exact, "refined cached cycle");
  return ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
transforming_an_inconsistent_cycle_preserves_emptiness() {
  const Variable A(0);
  const auto cs = cycle_constraints(-2);
  bool ok = true;
  {
    auto oct = cs.octagonal_shape<TOctagonal_Shape::coefficient_type_base>(false);
    oct.unconstrain(A);
    const Rational_Reference::Polyhedron expected(4, EMPTY);
    ok &= check_empty_set(oct, expected, "unconstrained empty cycle");
  }
  {
    auto oct = cs.octagonal_shape<TOctagonal_Shape::coefficient_type_base>(false);
    oct.remove_higher_space_dimensions(2);
    const Rational_Reference::Polyhedron expected(2, EMPTY);
    ok &= check_empty_set(oct, expected, "projected empty cycle");
  }
  {
    auto oct = cs.octagonal_shape<TOctagonal_Shape::coefficient_type_base>(false);
    oct.add_space_dimensions_and_embed(2);
    const Rational_Reference::Polyhedron expected(6, EMPTY);
    ok &= check_empty_set(oct, expected, "embedded empty cycle");
  }
  {
    auto oct = cs.octagonal_shape<TOctagonal_Shape::coefficient_type_base>(false);
    oct.affine_image(A, A+1);
    const Rational_Reference::Polyhedron expected(4, EMPTY);
    ok &= check_empty_set(oct, expected, "translated empty cycle");
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
incremental_affine_closure_preserves_exact_cycle_feasibility() {
  const Variable C(2), D(3), E(4);
  bool ok = true;
  for (int last = -2; last <= -1; ++last) {
    auto cs = cycle_constraints(last);
    cs.add_space_dimensions_and_embed(1);
    cs.add_constraint(E == 0);
    auto oct = cs.octagonal_shape<TOctagonal_Shape::coefficient_type_base>(false);
    Rational_Reference::Polyhedron expected(cs);
    // Relations to a different coordinate force incremental closure after
    // both affine transformers without altering the cycle constraints.
    oct.affine_image(E, D+1);
    expected.affine_image(E, D+1);
    ok &= check_empty_set(oct, expected, "incremental affine closure");
    oct.generalized_affine_image(E, LESS_OR_EQUAL, C+1);
    expected.generalized_affine_image(E, LESS_OR_EQUAL, C+1);
    ok &= check_empty_set(oct, expected, "incremental generalized closure");
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
bounded_integer_overflow_does_not_hide_an_inconsistent_cycle() {
  using Coeff = TOctagonal_Shape::coefficient_type;
  if (!(std::numeric_limits<Coeff>::is_integer
        && std::numeric_limits<Coeff>::is_bounded))
    return true;

  const mpz_class q = mpz_class(1) << (std::numeric_limits<Coeff>::digits-1);
  bool ok = true;
  for (int slack = -1; slack <= 1; ++slack) {
    Rational_Reference::Polyhedron cs(12);
    // The twelve direct bounds are all finite in the selected type.
    // Positive and negative intermediate sums overflow, hiding sum=-1.
    for (dimension_type i = 0; i < 6; ++i)
      cs.add_bound(Variable(i)-Variable(i+1), LESS_OR_EQUAL, q);
    for (dimension_type i = 6; i < 11; ++i)
      cs.add_bound(Variable(i)-Variable(i+1), LESS_OR_EQUAL, -q);
    cs.add_bound(Variable(11)-Variable(0), LESS_OR_EQUAL, -q+slack);
    const Rational_Reference::Polyhedron expected(cs);
    auto oct = cs.octagonal_shape<TOctagonal_Shape::coefficient_type_base>(false);
    ok &= expected.is_empty() == (slack == -1);
    ok &= check_empty_set(oct, expected, "bounded overflow cycle");
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
serialized_cached_float_cycles_preserve_exact_feasibility() {
  using Coeff = TOctagonal_Shape::coefficient_type;
  if (std::numeric_limits<Coeff>::is_exact)
    return true;

  const mpz_class k = cycle_scale();
  // This is the coherent matrix emitted by the old floating closure for
  // the inconsistent four-edge cycle, including its cached +SC flag.
  // Construct it directly so that the test survives repairing that closure.
  std::stringstream legacy;
  legacy << "space_dim 4\n-ZE -EM +SC\n4\n"
         << "+inf +inf\n+inf +inf\n"
         << "-2 +inf +inf +inf\n+inf 1 +inf +inf\n"
         << k-2 << " +inf " << k << " +inf +inf +inf\n"
         << "+inf " << -k+2 << " +inf " << -k << " +inf +inf\n"
         << k << " +inf " << k+4
         << " +inf 2 +inf +inf +inf\n"
         << "+inf " << -k << " +inf " << -k
         << " +inf -2 +inf +inf\n";
  TOctagonal_Shape loaded;
  if (!loaded.ascii_load(legacy))
    return false;
  const Rational_Reference::Polyhedron empty_exact(cycle_constraints(-2));
  bool ok = check_empty_set(loaded, empty_exact, "legacy cached empty cycle");

  for (int last = -1; last <= 0; ++last) {
    const auto cs = cycle_constraints(last);
    auto oct = cs.octagonal_shape<TOctagonal_Shape::coefficient_type_base>(false);
    const Rational_Reference::Polyhedron expected(cs);
    ok &= check_empty_set(oct, expected, "serialized feasible cycle");
    std::stringstream data;
    oct.ascii_dump(data);
    TOctagonal_Shape roundtrip;
    if (!roundtrip.ascii_load(data))
      return false;
    ok &= check_empty_set(roundtrip, expected, "reloaded feasible cycle");
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(explicit_empty_and_universe_have_opposite_emptiness);
  DO_TEST(compatible_unary_and_difference_bounds_are_nonempty);
  DO_TEST(negative_difference_cycle_distinguishes_inconsistent_and_feasible_systems);
  DO_TEST(scaled_four_edge_cycles_match_exact_polyhedral_feasibility);
  DO_TEST(refining_a_cached_feasible_cycle_detects_inconsistency);
  DO_TEST(transforming_an_inconsistent_cycle_preserves_emptiness);
  DO_TEST(incremental_affine_closure_preserves_exact_cycle_feasibility);
  DO_TEST(bounded_integer_overflow_does_not_hide_an_inconsistent_cycle);
  DO_TEST(serialized_cached_float_cycles_preserve_exact_feasibility);
END_MAIN

/* Test BD_Shape::constraints().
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
#include <initializer_list>

namespace {

/*! @verifies PPL-SPEC-001064 */
bool
roundtrip_zero_dimensional_empty_constraints() {
  TBD_Shape bds1(0, EMPTY);

  BD_Shape<mpq_class> known_result(bds1);

  Constraint_System cs = bds1.constraints();
  TBD_Shape bds2(cs);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
roundtrip_zero_dimensional_universe_constraints() {
  TBD_Shape bds1(0, UNIVERSE);

  BD_Shape<mpq_class> known_result(bds1);

  Constraint_System cs = bds1.constraints();
  TBD_Shape bds2(cs);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
roundtrip_closed_difference_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(B >= 0);
  bds1.add_constraint(B - C >= 1);
  bds1.add_constraint(C - A <= 9);

  BD_Shape<mpq_class> known_result(bds1);

  bds1.contains(bds1);

  Constraint_System cs = bds1.constraints();
  TBD_Shape bds2(cs);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
roundtrip_difference_equality_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(B >= 0);
  bds1.add_constraint(B - C == 1);
  bds1.add_constraint(C - A <= 9);

  Constraint_System cs = bds1.constraints();
  TBD_Shape bds2(cs);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  BD_Shape<mpq_class> known_result(bds1);

  bool ok = check_result(bds2, known_result);

  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
inconsistent_constant_equality_is_empty() {

  TBD_Shape bds1(0);
  bds1.add_constraint(Linear_Expression(1) == 0);

  TBD_Shape bds2(0, EMPTY);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpq_class> known_result(bds2);

  bool ok = check_result(bds1, known_result);

  return ok;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001092 */
bool
refinement_closes_strict_difference_bounds_and_ignores_nonrepresentable_row() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBD_Shape bds(4);
  bds.refine_with_constraint(A > 0);
  bds.refine_with_constraint(B < 0);
  bds.refine_with_constraint(2*B - 2*C < 1);
  bds.refine_with_constraint(A - C > 2);
  bds.refine_with_constraint(A + 2*D >= 5);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(2*B - 2*C <= 1);
  known_result.add_constraint(A - C >= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds ***");

  return ok;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001092 */
bool
system_refinement_keeps_representable_difference_rows() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs(A > 0);
  cs.insert(2*B - 2*C <= 1);
  cs.insert(A - 5*C > 4);

  TBD_Shape bds(3);
  bds.refine_with_constraints(cs);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(2*B - 2*C <= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds ***");

  return ok;
}

} // namespace


namespace {

/*!
  @verifies PPL-SPEC-001064
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
*/
template <typename Domain>
bool
refinement_literal_matches(const Domain& actual, const C_Polyhedron& expected) {
  return actual.OK() && C_Polyhedron(actual) == expected;
}

/*!
  @verifies PPL-SPEC-001064
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
*/
template <typename Domain>
Domain
refinement_truth_base(dimension_type dim, Degenerate_Element kind) {
  Domain actual(dim, kind);
  if (dim != 0 && kind == UNIVERSE) {
    actual.add_constraint(Variable(1) == -3);
  }
  return actual;
}

/*!
  @verifies PPL-SPEC-001064
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
*/
C_Polyhedron
refinement_truth_literal(dimension_type dim, Degenerate_Element kind) {
  C_Polyhedron expected(dim, kind);
  if (dim != 0 && kind == UNIVERSE) {
    expected.add_constraint(Variable(1) == -3);
  }
  return expected;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001092 */
bool
constant_equality_refinement_obeys_zero_and_nonzero_truth() {
  for (dimension_type dim : {0U, 3U})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE})
      for (bool warm : {false, true})
        for (int term : {-7, 0, 7}) {
          TBD_Shape actual = refinement_truth_base<TBD_Shape>(dim, kind);
          if (warm) (void) actual.is_empty();
          actual.refine_with_constraint(Linear_Expression(term) == 0);
          const C_Polyhedron expected
            = refinement_truth_literal(dim, term == 0 ? kind : EMPTY);
          if (!refinement_literal_matches(actual, expected)) return false;
        }
  return true;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001092 */
bool
constant_nonstrict_refinement_obeys_negative_zero_and_positive_truth() {
  for (dimension_type dim : {0U, 3U})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE})
      for (bool warm : {false, true})
        for (int term : {-7, 0, 7}) {
          TBD_Shape actual = refinement_truth_base<TBD_Shape>(dim, kind);
          if (warm) (void) actual.is_empty();
          actual.refine_with_constraint(Linear_Expression(term) >= 0);
          const C_Polyhedron expected
            = refinement_truth_literal(dim, term >= 0 ? kind : EMPTY);
          if (!refinement_literal_matches(actual, expected)) return false;
        }
  return true;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001092 */
bool
constant_strict_refinement_obeys_negative_zero_and_positive_truth() {
  for (dimension_type dim : {0U, 3U})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE})
      for (bool warm : {false, true})
        for (int term : {-7, 0, 7}) {
          TBD_Shape actual = refinement_truth_base<TBD_Shape>(dim, kind);
          if (warm) (void) actual.is_empty();
          actual.refine_with_constraint(Linear_Expression(term) > 0);
          const C_Polyhedron expected
            = refinement_truth_literal(dim, term > 0 ? kind : EMPTY);
          if (!refinement_literal_matches(actual, expected)) return false;
        }
  return true;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001092 */
bool
scaled_difference_equalities_refine_both_orientations_after_closure() {
  const Variable A(0), B(2), untouched(1);
  for (int sign : {-1, 1})
    for (int scale : {1, 3})
      for (bool warm : {false, true})
        for (bool first_upper : {false, true}) {
          const Linear_Expression expression = sign*(A-B);
          TBD_Shape actual(3);
          actual.add_constraint(untouched == -3);
          actual.add_constraint(first_upper ? expression <= 3 : expression >= 3);
          if (warm) (void) actual.is_empty();
          C_Polyhedron expected(3);
          expected.add_constraint(untouched == -3);
          expected.add_constraint(expression == 3);
          for (unsigned repeat = 0; repeat != 3; ++repeat) {
            actual.refine_with_constraint(scale*expression == 3*scale);
            if (!refinement_literal_matches(actual, expected)) return false;
          }
        }
  return true;
}

} // namespace

namespace {

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001092 */
bool
unary_equality_refinement_completes_only_the_missing_orientation() {
  const Variable target(2), untouched(1);
  for (int sign : {-1, 1})
    for (int scale : {1, 3})
      for (bool warm : {false, true})
        for (bool first_upper : {false, true}) {
          const Linear_Expression expression = sign*target;
          TBD_Shape actual(3);
          actual.add_constraint(untouched == -3);
          actual.add_constraint(first_upper ? expression <= 3 : expression >= 3);
          if (warm) (void) actual.is_empty();
          C_Polyhedron expected(3);
          expected.add_constraint(untouched == -3);
          expected.add_constraint(expression == 3);
          for (unsigned repeat = 0; repeat != 3; ++repeat) {
            actual.refine_with_constraint(scale*expression == 3*scale);
            if (!refinement_literal_matches(actual, expected)) return false;
          }
        }
  return true;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001092 */
bool
incompatible_equality_refinements_preserve_bottom_and_dimension() {
  const Variable A(0), B(2), untouched(1);
  for (int sign : {-1, 1})
    for (bool warm : {false, true}) {
      TBD_Shape actual(3);
      actual.add_constraint(untouched == -3);
      actual.add_constraint(sign*(A-B) == 3);
      if (warm) (void) actual.is_empty();
      actual.refine_with_constraint(2*sign*(A-B) == 4);
      if (!refinement_literal_matches(actual, C_Polyhedron(3, EMPTY)))
        return false;
      actual.refine_with_constraint(A == 9);
      if (!refinement_literal_matches(actual, C_Polyhedron(3, EMPTY)))
        return false;
    }
  return true;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001092 */
bool
bulk_constraint_refinement_matches_closed_literals_and_owns_its_rows() {
  const Variable A(0), B(2), untouched(1);
  for (bool warm : {false, true})
    for (bool with_ignored : {false, true}) {
      TBD_Shape actual(3);
      actual.add_constraint(untouched == -3);
      if (warm) (void) actual.is_empty();
      Constraint_System source;
      source.insert(A > -2); source.insert(A < 4);
      source.insert(B >= -1); source.insert((A-B) <= 3);
      if (with_ignored) source.insert((A+B) == 11);
      source.insert(Linear_Expression(7) > 0);
      actual.refine_with_constraints(source);
      C_Polyhedron expected(3);
      expected.add_constraint(untouched == -3);
      expected.add_constraint(A >= -2); expected.add_constraint(A <= 4);
      expected.add_constraint(B >= -1); expected.add_constraint((A-B) <= 3);
      if (!refinement_literal_matches(actual, expected)) return false;
      source.insert(Linear_Expression(0) > 0);
      source.set_space_dimension(7);
      if (!refinement_literal_matches(actual, expected)) return false;
    }
  return true;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001093 */
bool
proper_congruence_refinement_ignores_periodicity_but_detects_false_constants() {
  const Variable A(0), B(2);
  for (dimension_type dim : {0U, 3U})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE})
      for (bool warm : {false, true}) {
        TBD_Shape actual = refinement_truth_base<TBD_Shape>(dim, kind);
        const C_Polyhedron expected = refinement_truth_literal(dim, kind);
        if (warm) (void) actual.is_empty();
        actual.refine_with_congruence((Linear_Expression(6) %= 0)/3);
        if (!refinement_literal_matches(actual, expected)) return false;
        if (dim != 0) {
          actual.refine_with_congruence((A %= 1)/3);
          actual.refine_with_congruence((A+2*B %= 2)/5);
          if (!refinement_literal_matches(actual, expected)) return false;
        }
        actual.refine_with_congruence((Linear_Expression(1) %= 0)/2);
        if (!refinement_literal_matches(actual, C_Polyhedron(dim, EMPTY)))
          return false;
      }
  return true;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001093 */
bool
zero_modulus_refinement_keeps_supported_equalities_and_ignores_other_forms() {
  const Variable A(0), B(2), untouched(1);
  for (int sign : {-1, 1})
    for (int scale : {1, 3})
      for (bool warm : {false, true}) {
        TBD_Shape actual(3);
        actual.add_constraint(untouched == -3);
        if (warm) (void) actual.is_empty();
        C_Polyhedron expected(3); expected.add_constraint(untouched == -3);
        actual.refine_with_congruence(((A+B) %= 11)/0);
        if (!refinement_literal_matches(actual, expected)) return false;
        actual.refine_with_congruence((scale*sign*(A-B) %= 3*scale)/0);
        expected.add_constraint(sign*(A-B) == 3);
        if (!refinement_literal_matches(actual, expected)) return false;
        actual.refine_with_congruence((2*scale*sign*(A-B) %= 6*scale)/0);
        if (!refinement_literal_matches(actual, expected)) return false;
      }
  return true;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001093 */
bool
bulk_congruence_refinement_retains_owned_equalities_and_stops_at_bottom() {
  const Variable A(0), B(2), untouched(1);
  for (bool warm : {false, true})
    for (bool contradictory : {false, true}) {
      TBD_Shape actual(3);
      actual.add_constraint(untouched == -3);
      if (warm) (void) actual.is_empty();
      Congruence_System source;
      source.insert((A %= 1)/3);
      source.insert(((A+B) %= 11)/0);
      source.insert(((A-B) %= 3)/0);
      source.insert((Linear_Expression(6) %= 0)/3);
      if (contradictory) source.insert((Linear_Expression(1) %= 0)/2);
      actual.refine_with_congruences(source);
      C_Polyhedron expected(3, contradictory ? EMPTY : UNIVERSE);
      expected.add_constraint(untouched == -3);
      expected.add_constraint((A-B) == 3);
      if (!refinement_literal_matches(actual, expected)) return false;
      source.insert((A %= 17)/0);
      if (!refinement_literal_matches(actual, expected)) return false;
      if (contradictory) {
        actual.refine_with_congruences(source);
        if (!refinement_literal_matches(actual, expected)) return false;
      }
    }
  return true;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001092
    @verifies PPL-SPEC-001093 */
bool
refinement_dimension_errors_precede_empty_shortcuts_and_allow_recovery() {
  for (dimension_type dim : {0U, 3U})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE})
      for (bool warm : {false, true}) {
        TBD_Shape actual = refinement_truth_base<TBD_Shape>(dim, kind);
        const C_Polyhedron before = refinement_truth_literal(dim, kind);
        if (warm) (void) actual.is_empty();
        Constraint row = Linear_Expression(0) >= 0;
        row.set_space_dimension(dim+1);
        Congruence congruence = (Linear_Expression(0) %= 0)/3;
        congruence.set_space_dimension(dim+1);
        Constraint_System rows(Variable(dim) >= 0);
        Congruence_System congruences((Variable(dim) %= 0)/3);
        for (unsigned entry = 0; entry != 4; ++entry) {
          bool caught = false;
          try {
            switch (entry) {
            case 0: actual.refine_with_constraint(row); break;
            case 1: actual.refine_with_constraints(rows); break;
            case 2: actual.refine_with_congruence(congruence); break;
            default: actual.refine_with_congruences(congruences); break;
            }
          }
          catch (const std::invalid_argument&) { caught = true; }
          if (!caught || !refinement_literal_matches(actual, before)) return false;
        }
        C_Polyhedron expected(before);
        if (dim != 0) {
          actual.refine_with_constraint(Variable(0) == 2);
          expected.add_constraint(Variable(0) == 2);
        }
        else actual.refine_with_constraint(Linear_Expression(0) == 0);
        if (!refinement_literal_matches(actual, expected)) return false;
      }
  return true;
}

/*! @verifies PPL-SPEC-001064
    @verifies PPL-SPEC-001092
    @verifies PPL-SPEC-001093 */
bool
empty_bulk_refinements_preserve_geometry_across_closure_and_copy_histories() {
  const Variable A(0), B(2), untouched(1);
  for (Degenerate_Element kind : {EMPTY, UNIVERSE})
    for (bool warm : {false, true}) {
      TBD_Shape source(3, kind);
      source.add_constraint(untouched == -3);
      source.add_constraint((A-B) <= 3);
      if (warm) (void) source.is_empty();
      TBD_Shape actual(source);
      C_Polyhedron expected(3, kind);
      expected.add_constraint(untouched == -3);
      expected.add_constraint((A-B) <= 3);
      Constraint_System rows; rows.set_space_dimension(3);
      Congruence_System congruences; congruences.set_space_dimension(3);
      actual.refine_with_constraints(rows);
      actual.refine_with_congruences(congruences);
      if (!refinement_literal_matches(actual, expected)) return false;
      source.refine_with_constraint(Linear_Expression(0) > 0);
      if (!refinement_literal_matches(actual, expected)) return false;
      actual.refine_with_constraint((A-B) <= 4);
      if (!refinement_literal_matches(actual, expected)) return false;
    }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(roundtrip_zero_dimensional_empty_constraints);
  DO_TEST(roundtrip_zero_dimensional_universe_constraints);
  DO_TEST(roundtrip_closed_difference_constraints);
  DO_TEST(roundtrip_difference_equality_constraints);
  DO_TEST(inconsistent_constant_equality_is_empty);
  DO_TEST(refinement_closes_strict_difference_bounds_and_ignores_nonrepresentable_row);
  DO_TEST(system_refinement_keeps_representable_difference_rows);
  DO_TEST(constant_equality_refinement_obeys_zero_and_nonzero_truth);
  DO_TEST(constant_nonstrict_refinement_obeys_negative_zero_and_positive_truth);
  DO_TEST(constant_strict_refinement_obeys_negative_zero_and_positive_truth);
  DO_TEST(scaled_difference_equalities_refine_both_orientations_after_closure);
  DO_TEST(unary_equality_refinement_completes_only_the_missing_orientation);
  DO_TEST(incompatible_equality_refinements_preserve_bottom_and_dimension);
  DO_TEST(bulk_constraint_refinement_matches_closed_literals_and_owns_its_rows);
  DO_TEST(proper_congruence_refinement_ignores_periodicity_but_detects_false_constants);
  DO_TEST(zero_modulus_refinement_keeps_supported_equalities_and_ignores_other_forms);
  DO_TEST(bulk_congruence_refinement_retains_owned_equalities_and_stops_at_bottom);
  DO_TEST(refinement_dimension_errors_precede_empty_shortcuts_and_allow_recovery);
  DO_TEST(empty_bulk_refinements_preserve_geometry_across_closure_and_copy_histories);
END_MAIN

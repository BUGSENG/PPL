/* Test exact rational-box bulk additions and independent swap histories.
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
#include <utility>

namespace {

/*!
  \brief Check rational box bulk updates and independent owned histories.
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-000955
*/
const Variable A(0);
/*!
  \brief Check rational box bulk updates and independent owned histories.
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-000955
*/
const Variable B(1);
/*!
  \brief Check rational box bulk updates and independent owned histories.
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-000955
*/
const Variable C(2);
/*!
  \brief Check rational box bulk updates and independent owned histories.
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-000955
*/
const Variable D(3);

/*!
  \brief Check rational box bulk updates and independent owned histories.
  \param actual Observed value to compare with the independent expectation.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-000955
*/
bool
same_geometry(const Rational_Box& actual, const NNC_Polyhedron& expected) {
  return actual.OK() &&
         actual.space_dimension() == expected.space_dimension() &&
         // Every oracle here is axis aligned. Compare its literal restrictions
         // in the exact box domain, avoiding unrelated polyhedral DD products.
         actual == Rational_Box(expected.constraints());
}

/*!
  \brief Check rational box bulk updates and independent owned histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-000955
*/
bool
recycled_rational_constraints_keep_open_fractional_faces_after_donor_destruction() {
  Rational_Box actual(3);
  actual.add_constraint(A >= -2);
  actual.add_constraint(B <= 2);
  // Exercise the same object after its boundedness and emptiness queries.
  if (actual.is_empty() || !actual.bounds_from_below(A) ||
      actual.bounds_from_above(A)) {
    return false;
  }
  const Rational_Box before(actual);
  {
    Constraint_System donor;
    donor.insert(3 * A > -2);
    donor.insert(7 * A <= 5);
    donor.insert(5 * B >= -7);
    donor.insert(13 * B < 11);
    actual.add_recycled_constraints(donor);
    // The recycled donor is only destroyed, as required by the contract.
  }
  NNC_Polyhedron expected(3);
  expected.add_constraint(3 * A > -2);
  expected.add_constraint(7 * A <= 5);
  expected.add_constraint(5 * B >= -7);
  expected.add_constraint(13 * B < 11);
  if (!same_geometry(actual, expected) ||
      !actual.relation_with(point(5 * A + 0 * B + 7 * C, 7))
         .implies(Poly_Gen_Relation::subsumes()) ||
      actual.relation_with(point(-2 * A, 3))
        .implies(Poly_Gen_Relation::subsumes()) ||
      actual.relation_with(point(11 * B, 13))
        .implies(Poly_Gen_Relation::subsumes())) {
    return false;
  }
  const Rational_Box open(actual);
  actual.topological_closure_assign();
  NNC_Polyhedron closed(3);
  closed.add_constraint(3 * A >= -2);
  closed.add_constraint(7 * A <= 5);
  closed.add_constraint(5 * B >= -7);
  closed.add_constraint(13 * B <= 11);
  NNC_Polyhedron original(3);
  original.add_constraint(A >= -2);
  original.add_constraint(B <= 2);
  return same_geometry(actual, closed) && same_geometry(open, expected) &&
         same_geometry(before, original) && !open.is_topologically_closed() &&
         actual.is_topologically_closed();
}

/*!
  \brief Check rational box bulk updates and independent owned histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-000955
*/
bool
recycled_equalities_then_bulk_refinement_keep_exact_rational_singletons() {
  Rational_Box actual(3);
  actual.add_constraint(A >= -1);
  actual.add_constraint(A <= 1);
  {
    Congruence_System donor;
    donor.insert((3 * A %= 1) / 0);
    donor.insert((5 * B %= -2) / 0);
    actual.add_recycled_congruences(donor);
  }
  NNC_Polyhedron cylinder(3);
  cylinder.add_constraint(3 * A == 1);
  cylinder.add_constraint(5 * B == -2);
  if (!same_geometry(actual, cylinder) || actual.bounds_from_above(C)) {
    return false;
  }
  const Rational_Box saved(actual);
  Congruence_System refinement;
  refinement.insert((7 * C %= 3) / 0);
  refinement.insert((6 * A %= 2) / 0);
  actual.refine_with_congruences(refinement);
  NNC_Polyhedron singleton(cylinder);
  singleton.add_constraint(7 * C == 3);
  // The unique point is (1/3, -2/5, 3/7), expressed with denominator105.
  const Poly_Gen_Relation included = Poly_Gen_Relation::subsumes();
  return same_geometry(actual, singleton) && same_geometry(saved, cylinder) &&
         actual.relation_with(point(35 * A - 42 * B + 45 * C, 105))
           .implies(included) &&
         !actual.relation_with(point(35 * A - 42 * B + 46 * C, 105))
            .implies(included) &&
         !saved.bounds_from_below(C);
}

/*!
  \brief Check rational box bulk updates and independent owned histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-000955
*/
bool
bulk_rational_operations_report_only_the_isolated_unsupported_inputs() {
  bool bad_constraint_dimension = false;
  {
    Rational_Box actual(1);
    Constraint_System donor;
    donor.insert(B >= 0);
    try {
      actual.add_recycled_constraints(donor);
    } catch (const std::invalid_argument&) {
      bad_constraint_dimension = true;
    }
  }
  bool unsupported_congruence = false;
  {
    Rational_Box actual(2);
    Congruence_System donor;
    donor.insert((A %= 0) / 2);
    try {
      actual.add_recycled_congruences(donor);
    } catch (const std::invalid_argument&) {
      unsupported_congruence = true;
    }
  }
  bool bad_refinement_dimension = false;
  {
    Rational_Box actual(3, EMPTY);
    Congruence_System oversized;
    oversized.insert((D %= 1) / 0);
    try {
      actual.refine_with_congruences(oversized);
    } catch (const std::invalid_argument&) {
      bad_refinement_dimension = true;
    }
  }
  // Exceptional receivers and recycled donors have only been destroyed.
  // A separate valid receiver checks the ordinary scalar contradiction.
  Rational_Box scalar(0);
  Congruence_System contradiction;
  contradiction.insert((Linear_Expression(0) %= 1) / 2);
  scalar.refine_with_congruences(contradiction);
  return bad_constraint_dimension && unsupported_congruence &&
         bad_refinement_dimension && scalar.OK() && scalar.is_empty() &&
         scalar.space_dimension() == 0;
}

/*!
  \brief Check rational box bulk updates and independent owned histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-000955
*/
bool
rational_box_adl_swaps_transfer_dimensions_and_independent_update_histories() {
  Rational_Box left(3);
  left.add_constraint(3 * A > -2);
  left.add_constraint(7 * A <= 5);
  left.add_constraint(5 * B == -2);
  left.add_constraint(C >= 4);
  if (left.is_empty() || left.affine_dimension() != 2 ||
      !left.bounds_from_above(A) || left.bounds_from_above(C)) {
    return false;
  }
  const Rational_Box saved(left);
  Rational_Box right(0, EMPTY);
  using std::swap;
  swap(left, right);
  if (left.space_dimension() != 0 || !left.is_empty() ||
      right.space_dimension() != 3 || right != saved) {
    return false;
  }
  right.affine_image(A, 2 * A + 1, 3);
  right.unconstrain(C);
  NNC_Polyhedron transformed(3);
  // ((-2/3,5/7]*2+1)/3 is (-1/9,17/21].
  transformed.add_constraint(9 * A > -1);
  transformed.add_constraint(21 * A <= 17);
  transformed.add_constraint(5 * B == -2);
  left = Rational_Box(1);
  left.add_constraint(11 * A == 7);
  swap(left, right);
  NNC_Polyhedron point_box(1);
  point_box.add_constraint(11 * A == 7);
  NNC_Polyhedron original(3);
  original.add_constraint(3 * A > -2);
  original.add_constraint(7 * A <= 5);
  original.add_constraint(5 * B == -2);
  original.add_constraint(C >= 4);
  swap(left, left);
  return same_geometry(left, transformed) &&
         same_geometry(right, point_box) && same_geometry(saved, original) &&
         left.relation_with(point(85 * A - 42 * B + 105 * C, 105))
           .implies(Poly_Gen_Relation::subsumes()) &&
         !left.relation_with(point(-5 * A - 18 * B, 45))
            .implies(Poly_Gen_Relation::subsumes());
}

} // namespace

BEGIN_MAIN
DO_TEST(
  recycled_rational_constraints_keep_open_fractional_faces_after_donor_destruction);
DO_TEST(
  recycled_equalities_then_bulk_refinement_keep_exact_rational_singletons);
DO_TEST(bulk_rational_operations_report_only_the_isolated_unsupported_inputs);
DO_TEST(
  rational_box_adl_swaps_transfer_dimensions_and_independent_update_histories);
END_MAIN

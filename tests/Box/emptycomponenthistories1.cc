/* Test empty Cartesian factors and Box interval replacement histories.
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
#include <stdexcept>

namespace {

/*!
  \brief Check empty-box coordinate access and restoration histories.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
*/
const Variable A(0);
/*!
  \brief Check empty-box coordinate access and restoration histories.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
*/
const Variable B(1);

/*!
  \brief Check empty-box coordinate access and restoration histories.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
*/
TBox
bounded_factor() {
  TBox donor(1);
  donor.add_constraint(A >= -2);
  donor.add_constraint(A <= 3);
  return donor;
}

/*!
  \brief Check empty-box coordinate access and restoration histories.
  \param box Box value compared with the independent geometric model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
*/
bool
all_empty_projections(const TBox& box) {
  if (!box.is_empty() || !box.OK()) {
    return false;
  }
  for (dimension_type i = 0; i < box.space_dimension(); ++i) {
    if (!box.get_interval(Variable(i)).is_empty()) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check empty-box coordinate access and restoration histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
*/
bool
explicit_empty_boxes_have_empty_coordinate_projections() {
  for (dimension_type dimension : {1U, 2U, 4U}) {
    const TBox box(dimension, EMPTY);
    if (!all_empty_projections(box)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check empty-box coordinate access and restoration histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
*/
bool
empty_interval_update_empties_all_coordinate_projections() {
  TBox box(3);
  box.add_constraint(A >= -2);
  box.add_constraint(B <= 3);
  const TBox::interval_type empty(EMPTY);
  box.set_interval(B, empty);
  return all_empty_projections(box) && empty.is_empty() &&
         box.space_dimension() == 3;
}

/*!
  \brief Check empty-box coordinate access and restoration histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
*/
bool
one_dimensional_replacement_restores_a_bounded_factor() {
  const TBox donor = bounded_factor();
  const TBox saved(donor);
  const TBox::interval_type replacement(donor.get_interval(A));
  TBox receiver(1, EMPTY);
  receiver.set_interval(A, replacement);
  // There is only one Cartesian factor, so replacing it determines the box.
  return receiver == saved && receiver.OK() && donor == saved &&
         replacement == donor.get_interval(A);
}

/*!
  \brief Check empty-box coordinate access and restoration histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
*/
bool
one_dimensional_replacement_restores_an_unbounded_factor() {
  TBox receiver(1, EMPTY);
  const TBox::interval_type replacement(UNIVERSE);
  receiver.set_interval(A, replacement);
  return receiver.is_universe() && receiver.OK() &&
         receiver.space_dimension() == 1 && replacement.is_universe();
}

/*!
  \brief Check empty-box coordinate access and restoration histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-000958
*/
bool
multidimensional_replacements_leave_an_empty_product() {
  const TBox donor = bounded_factor();
  const TBox saved(donor);
  const TBox::interval_type replacement(donor.get_interval(A));
  for (dimension_type dimension : {2U, 3U}) {
    TBox receiver(dimension, EMPTY);
    for (dimension_type i = 0; i < dimension; ++i) {
      receiver.set_interval(Variable(i), replacement);
      // Each coordinate projection of the empty product is empty. Replacing
      // one coordinate still leaves at least one other empty factor.
      if (!all_empty_projections(receiver) ||
          receiver.space_dimension() != dimension) {
        return false;
      }
    }
  }
  return donor == saved && replacement == donor.get_interval(A);
}

/*!
  \brief Check an empty replacement factor empties the box.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000958
*/
bool
replacing_one_nonempty_factor_by_empty_empties_the_product() {
  TBox receiver(2);
  receiver.add_constraint(A >= -2);
  receiver.add_constraint(A <= 3);
  receiver.add_constraint(B == 1);
  const TBox::interval_type replacement(EMPTY);
  receiver.set_interval(A, replacement);
  return all_empty_projections(receiver) && replacement.is_empty();
}

/*!
  \brief Check descriptor refinement preserves empty Cartesian products.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001019
*/
bool
constraint_system_refinement_absorbs_empty_boxes() {
  Constraint_System rows;
  rows.insert(A >= -2);
  rows.insert(B <= 3);
  const Constraint_System saved(rows);
  TBox receiver(2, EMPTY);
  receiver.refine_with_constraints(rows);
  return all_empty_projections(receiver) && rows == saved;
}

/*!
  \brief Check descriptor refinement preserves empty Cartesian products.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001019
*/
bool
equality_congruence_refinement_absorbs_empty_boxes() {
  const Congruence row((A %= 2) / 0);
  const Congruence saved(row);
  TBox receiver(2, EMPTY);
  receiver.refine_with_congruence(row);
  return all_empty_projections(receiver) && row == saved;
}

/*!
  \brief Check descriptor refinement preserves empty Cartesian products.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001019
*/
bool
proper_congruence_refinement_absorbs_empty_boxes() {
  const Congruence row((B %= 1) / 2);
  const Congruence saved(row);
  TBox receiver(2, EMPTY);
  receiver.refine_with_congruence(row);
  return all_empty_projections(receiver) && row == saved;
}

/*!
  \brief Check descriptor refinement preserves empty Cartesian products.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001019
*/
bool
congruence_system_refinement_absorbs_empty_boxes() {
  Congruence_System rows;
  rows.insert((A %= 2) / 0);
  rows.insert((B %= 1) / 2);
  const Congruence_System saved(rows);
  TBox receiver(2, EMPTY);
  receiver.refine_with_congruences(rows);
  return all_empty_projections(receiver) && rows == saved;
}

/*!
  \brief Check descriptor refinement preserves empty Cartesian products.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001019
*/
bool
zero_dimensional_empty_refinement_preserves_the_empty_tuple_set() {
  const Constraint row(Linear_Expression(0) >= 1);
  Constraint_System constraints;
  constraints.insert(row);
  const Congruence congruence((Linear_Expression(0) %= 1) / 0);
  Congruence_System congruences;
  congruences.insert(congruence);
  TBox receiver(0, EMPTY);
  receiver.refine_with_constraints(constraints);
  receiver.refine_with_congruence(congruence);
  receiver.refine_with_congruences(congruences);
  return receiver.space_dimension() == 0 && receiver.is_empty() &&
         !receiver.is_universe() && receiver.OK();
}

/*!
  \brief Check descriptor refinement preserves empty Cartesian products.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001019
*/
bool
restored_factor_can_be_emptied_again_by_refinement() {
  const TBox donor = bounded_factor();
  const TBox saved(donor);
  const TBox::interval_type replacement(donor.get_interval(A));
  TBox receiver(1, EMPTY);
  receiver.set_interval(A, replacement);
  Constraint_System rows;
  rows.insert(A >= 4);
  receiver.refine_with_constraints(rows);
  return all_empty_projections(receiver) && donor == saved &&
         replacement == donor.get_interval(A);
}

} // namespace

BEGIN_MAIN
DO_TEST(explicit_empty_boxes_have_empty_coordinate_projections);
DO_TEST(empty_interval_update_empties_all_coordinate_projections);
DO_TEST(one_dimensional_replacement_restores_a_bounded_factor);
DO_TEST(one_dimensional_replacement_restores_an_unbounded_factor);
DO_TEST(multidimensional_replacements_leave_an_empty_product);
DO_TEST(replacing_one_nonempty_factor_by_empty_empties_the_product);
DO_TEST(constraint_system_refinement_absorbs_empty_boxes);
DO_TEST(equality_congruence_refinement_absorbs_empty_boxes);
DO_TEST(proper_congruence_refinement_absorbs_empty_boxes);
DO_TEST(congruence_system_refinement_absorbs_empty_boxes);
DO_TEST(zero_dimensional_empty_refinement_preserves_the_empty_tuple_set);
DO_TEST(restored_factor_can_be_emptied_again_by_refinement);
END_MAIN

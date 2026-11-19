/* Test octagonal reflection with an independent interval offset.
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
  @verifies PPL-SPEC-001236
*/
template <typename Domain>
void
add_reflection_input(Domain& input, dimension_type target,
                     dimension_type old_target) {
  const Variable old(old_target);
  input.add_constraint(old >= -4);
  input.add_constraint(old <= 6);
  for (dimension_type i = 0; i != 4; ++i) {
    if (i == target) {
      continue;
    }
    const Variable other(i);
    const Coefficient index(i);
    input.add_constraint(other >= -5);
    input.add_constraint(other <= 5);
    input.add_constraint(old + other <= 7 + index);
    input.add_constraint(old + other >= -9);
    input.add_constraint(old - other <= 8);
    input.add_constraint(old - other >= index - 10);
  }
}

/*! @verifies PPL-SPEC-001236 */
bool
reflection(dimension_type target, bool close_first) {
  const Variable changed(target);
  FP_Octagonal_Shape result(4);
  add_reflection_input(result, target, target);
  if (close_first && result.is_empty()) {
    return false;
  }
  const FP_Octagonal_Shape untouched_copy(result);
  const Rational_Reference::Polyhedron before(untouched_copy);

  FP_Interval offset(-2);
  offset.join_assign(3);
  FP_Linear_Form expression(-changed);
  expression += offset;
  result.affine_form_image(changed, expression);

  // Substituting old = offset - changed reverses the old unary bounds.
  // The four signed pair bounds use the appropriate endpoint of [-2,3].
  Rational_Reference::Polyhedron literal(4);
  literal.add_constraint(changed >= -8);
  literal.add_constraint(changed <= 7);
  for (dimension_type i = 0; i != 4; ++i) {
    if (i == target) {
      continue;
    }
    const Variable other(i);
    const Coefficient index(i);
    literal.add_constraint(other >= -5);
    literal.add_constraint(other <= 5);
    literal.add_constraint(changed + other <= 13 - index);
    literal.add_constraint(changed + other >= -10);
    literal.add_constraint(changed - other <= 12);
    literal.add_constraint(changed - other >= -9 - index);
  }

  // An independent relational projection keeps the old target as coordinate
  // E. All remaining coordinates retain their original meaning.
  const Variable old(4);
  Rational_Reference::Polyhedron relation(5);
  add_reflection_input(relation, target, 4);
  relation.add_constraint(changed + old >= -2);
  relation.add_constraint(changed + old <= 3);
  relation.remove_higher_space_dimensions(4);

  Rational_Reference::Polyhedron original(4);
  add_reflection_input(original, target, target);
  print_constraints(result, "*** reflected interval affine image ***");
  return result.OK() && offset.lower() == -2 && offset.upper() == 3 &&
         before == original && relation == literal &&
         Rational_Reference::Polyhedron(result) == literal;
}

/*!
  \brief Check first unclosed.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001236
*/
bool
first_unclosed() {
  return reflection(0, false);
}

/*!
  \brief Check first closed.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001236
*/
bool
first_closed() {
  return reflection(0, true);
}

/*!
  \brief Check lower middle unclosed.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001236
*/
bool
lower_middle_unclosed() {
  return reflection(1, false);
}

/*!
  \brief Check lower middle closed.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001236
*/
bool
lower_middle_closed() {
  return reflection(1, true);
}

/*!
  \brief Check upper middle unclosed.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001236
*/
bool
upper_middle_unclosed() {
  return reflection(2, false);
}

/*!
  \brief Check upper middle closed.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001236
*/
bool
upper_middle_closed() {
  return reflection(2, true);
}

/*!
  \brief Check last unclosed.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001236
*/
bool
last_unclosed() {
  return reflection(3, false);
}

/*!
  \brief Check last closed.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001236
*/
bool
last_closed() {
  return reflection(3, true);
}

} // namespace

BEGIN_MAIN
DO_TEST(first_unclosed);
DO_TEST(first_closed);
DO_TEST(lower_middle_unclosed);
DO_TEST(lower_middle_closed);
DO_TEST(upper_middle_unclosed);
DO_TEST(upper_middle_closed);
DO_TEST(last_unclosed);
DO_TEST(last_closed);
END_MAIN

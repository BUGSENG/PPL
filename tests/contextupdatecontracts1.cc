/* Test core context and generalized-image argument contracts.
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

/* @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001344
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001350 */
const Variable A(0);
/* @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001344
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001350 */
const Variable B(1);

/* @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001344
   @verifies PPL-SPEC-001348
   @verifies PPL-SPEC-001350 */
template <typename Shape>
Shape
bounded_or_empty(bool empty) {
  Shape shape(2, empty ? EMPTY : UNIVERSE);
  if (!empty) {
    shape.add_constraint(A >= -2);
    shape.add_constraint(A <= 3);
    shape.add_constraint(B == 1);
  }
  return shape;
}

/* @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001344 */
template <typename Receiver, typename Context>
bool
reject_context(Receiver& receiver, const Context& context) {
  const Receiver saved(receiver);
  const Context saved_context(context);
  bool caught = false;
  try {
    receiver.simplify_using_context_assign(context);
  } catch (const std::invalid_argument&) {
    caught = true;
  } catch (...) {
    return false;
  }
  return caught && receiver == saved && context == saved_context &&
         receiver.OK() && context.OK();
}

/* @verifies PPL-SPEC-001344 */
template <typename Shape>
bool
reject_context_dimensions() {
  for (bool empty_receiver : {false, true}) {
    for (bool empty_context : {false, true}) {
      for (dimension_type dimension : {0U, 1U, 3U}) {
        Shape receiver = bounded_or_empty<Shape>(empty_receiver);
        const Shape context(dimension, empty_context ? EMPTY : UNIVERSE);
        if (!reject_context(receiver, context)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check context simplification rejects opposite polyhedron topology.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001344
*/
bool
context_simplification_rejects_opposite_polyhedron_topology() {
  for (bool empty_receiver : {false, true}) {
    for (bool empty_context : {false, true}) {
      C_Polyhedron closed = bounded_or_empty<C_Polyhedron>(empty_receiver);
      const NNC_Polyhedron nnc_context =
        bounded_or_empty<NNC_Polyhedron>(empty_context);
      NNC_Polyhedron nnc = bounded_or_empty<NNC_Polyhedron>(empty_receiver);
      const C_Polyhedron closed_context =
        bounded_or_empty<C_Polyhedron>(empty_context);
      if (!reject_context(closed, nnc_context) ||
          !reject_context(nnc, closed_context)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check context simplification rejects other vector lengths.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001344
*/
bool
context_simplification_rejects_other_vector_lengths() {
  return reject_context_dimensions<C_Polyhedron>() &&
         reject_context_dimensions<NNC_Polyhedron>();
}

/*!
  \brief Check grid context simplification rejects other vector lengths.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001285
*/
bool
grid_context_simplification_rejects_other_vector_lengths() {
  for (bool empty_receiver : {false, true}) {
    for (bool empty_context : {false, true}) {
      for (dimension_type dimension : {0U, 1U, 3U}) {
        Grid receiver(2, empty_receiver ? EMPTY : UNIVERSE);
        if (!empty_receiver) {
          receiver.add_congruence((A %= 1) / 2);
          receiver.add_congruence((B %= 3) / 0);
        }
        const Grid context(dimension, empty_context ? EMPTY : UNIVERSE);
        if (!reject_context(receiver, context)) {
          return false;
        }
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001348 */
template <typename Shape, typename Action>
bool
reject_relation(Relation_Symbol relation, Action action) {
  for (bool empty : {false, true}) {
    Shape receiver = bounded_or_empty<Shape>(empty);
    const Shape saved(receiver);
    bool caught = false;
    try {
      action(receiver, relation);
    } catch (const std::invalid_argument&) {
      caught = true;
    } catch (...) {
      return false;
    }
    if (!caught || receiver != saved || !receiver.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check variable generalized image rejects disequality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001348
*/
bool
variable_generalized_image_rejects_disequality() {
  for (int denominator : {-2, 2}) {
    const auto action = [denominator](auto& shape, Relation_Symbol relation) {
      shape.generalized_affine_image(A, relation, B + 1, denominator);
    };
    if (!reject_relation<C_Polyhedron>(NOT_EQUAL, action) ||
        !reject_relation<NNC_Polyhedron>(NOT_EQUAL, action)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check expression generalized image rejects disequality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001350
*/
bool
expression_generalized_image_rejects_disequality() {
  const auto action = [](auto& shape, Relation_Symbol relation) {
    shape.generalized_affine_image(A + B, relation, B + 1);
  };
  return reject_relation<C_Polyhedron>(NOT_EQUAL, action) &&
         reject_relation<NNC_Polyhedron>(NOT_EQUAL, action);
}

/*!
  \brief Check closed variable generalized image rejects strict relations.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001348
*/
bool
closed_variable_generalized_image_rejects_strict_relations() {
  const auto action = [](auto& shape, Relation_Symbol relation) {
    shape.generalized_affine_image(A, relation, B + 1, -2);
  };
  return reject_relation<C_Polyhedron>(LESS_THAN, action) &&
         reject_relation<C_Polyhedron>(GREATER_THAN, action);
}

/*!
  \brief Check closed expression generalized image rejects strict relations.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001350
*/
bool
closed_expression_generalized_image_rejects_strict_relations() {
  const auto action = [](auto& shape, Relation_Symbol relation) {
    shape.generalized_affine_image(A + B, relation, B + 1);
  };
  return reject_relation<C_Polyhedron>(LESS_THAN, action) &&
         reject_relation<C_Polyhedron>(GREATER_THAN, action);
}

} // namespace

BEGIN_MAIN
DO_TEST(context_simplification_rejects_opposite_polyhedron_topology);
DO_TEST(context_simplification_rejects_other_vector_lengths);
DO_TEST(grid_context_simplification_rejects_other_vector_lengths);
DO_TEST(variable_generalized_image_rejects_disequality);
DO_TEST(expression_generalized_image_rejects_disequality);
DO_TEST(closed_variable_generalized_image_rejects_strict_relations);
DO_TEST(closed_expression_generalized_image_rejects_strict_relations);
END_MAIN

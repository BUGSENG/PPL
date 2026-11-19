/* Test public BD reductions followed by affine images.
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

namespace {

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001119 */
enum Image_Route {
  CONSTANT_IMAGE,
  CONSTANT_INTERVAL_IMAGE,
  UNIT_DONOR_INTERVAL_IMAGE,
  TWO_DONOR_INTERVAL_IMAGE
};

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001119 */
Constraint_System
cartesian_frame(Variable target, bool omit_target) {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System frame;
  if (!omit_target || target.id() != A.id()) {
    frame.insert(A >= -2);
    frame.insert(A <= 3);
  }
  frame.insert(B >= 1);
  frame.insert(B <= 4);
  frame.insert(C == 5);
  if (!omit_target || target.id() != D.id()) {
    frame.insert(D >= -3);
    frame.insert(D <= 2);
  }
  return frame;
}

// Keep old and new targets separate.  Build the relation using only exact
// rational constraints, and project away the old target independently of
// both kinds of BD image transformer.
/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001119 */
C_Polyhedron
project_image(const Constraint_System& input, Variable target,
              Image_Route route) {
  const Variable B(1), C(2), old_target(4);
  C_Polyhedron relation(5);
  for (const Constraint& c : input) {
    Linear_Expression e(c.expression());
    const Coefficient a = c.coefficient(target);
    e -= a * target;
    e += a * old_target;
    relation.add_constraint(c.is_equality() ? e == 0 : e >= 0);
  }
  if (route == CONSTANT_IMAGE) {
    relation.add_constraint(target == 2);
  } else {
    Linear_Expression difference(target);
    if (route == UNIT_DONOR_INTERVAL_IMAGE ||
        route == TWO_DONOR_INTERVAL_IMAGE) {
      difference -= B;
    }
    if (route == TWO_DONOR_INTERVAL_IMAGE) {
      difference -= C;
    }
    relation.add_constraint(difference >= -2);
    relation.add_constraint(difference <= 3);
  }
  relation.remove_higher_space_dimensions(4);
  return relation;
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001119 */
bool
image_after_public_reduction(Variable target, Image_Route route) {
  const Variable B(1);
  const Constraint_System input = cartesian_frame(target, false);
  const Constraint_System frame = cartesian_frame(target, true);
  C_Polyhedron input_geometry(4);
  input_geometry.add_constraints(input);
  C_Polyhedron literal(4), envelope(4);
  literal.add_constraints(frame);
  envelope.add_constraints(frame);
  if (route == CONSTANT_IMAGE) {
    literal.add_constraint(target == 2);
    envelope.add_constraint(target == 2);
  } else if (route == CONSTANT_INTERVAL_IMAGE) {
    literal.add_constraint(target >= -2);
    literal.add_constraint(target <= 3);
    envelope.add_constraint(target >= -2);
    envelope.add_constraint(target <= 3);
  } else if (route == UNIT_DONOR_INTERVAL_IMAGE) {
    literal.add_constraint(target - B >= -2);
    literal.add_constraint(target - B <= 3);
    // B in [1,4] and the independent offset in [-2,3] imply [-1,7].
    envelope.add_constraint(target >= -1);
    envelope.add_constraint(target <= 7);
  } else {
    // C=5 translates the independent offset to [3,8].
    literal.add_constraint(target - B >= 3);
    literal.add_constraint(target - B <= 8);
    envelope.add_constraint(target >= 4);
    envelope.add_constraint(target <= 12);
  }
  const C_Polyhedron projected = project_image(input, target, route);
  FP_Interval offset(-2);
  offset.join_assign(3);
  FP_Linear_Form form(offset);
  if (route == UNIT_DONOR_INTERVAL_IMAGE ||
      route == TWO_DONOR_INTERVAL_IMAGE) {
    form += B;
  }
  if (route == TWO_DONOR_INTERVAL_IMAGE) {
    form += Variable(2);
  }
  const FP_Linear_Form saved_form(form);

  FP_BD_Shape actual(4);
  actual.add_constraints(input);
  // For this Cartesian box the public query legitimately installs the
  // rounded shortest-path reduction.  Check its returned value without
  // querying actual again before the image.
  const Constraint_System reduced_input = actual.minimized_constraints();
  C_Polyhedron reduced_input_geometry(4);
  reduced_input_geometry.add_constraints(reduced_input);
  if (reduced_input_geometry != input_geometry) {
    nout << "public reduced constraints changed the input geometry\n";
    return false;
  }
  if (route == CONSTANT_IMAGE) {
    actual.affine_image(target, Linear_Expression(2));
  } else {
    actual.affine_form_image(target, form);
  }
  const C_Polyhedron result(actual);
  const Constraint_System reduced_output = actual.minimized_constraints();
  C_Polyhedron reduced_output_geometry(4);
  reduced_output_geometry.add_constraints(reduced_output);
  const bool oracle = literal == projected;
  const bool sound = result.contains(literal);
  // The affine-form contract permits nonminimal overapproximation.  Check
  // a native interval/frame envelope, not optimal binary constraints.
  const bool retained = envelope.contains(result);
  const bool cache_semantics =
    result == reduced_output_geometry && C_Polyhedron(actual) == result;
  const bool preserved = form == saved_form;
  const bool invariants = actual.space_dimension() == 4 && actual.OK();
  nout << "reduced BD image: target=" << target.id() << " route=" << route
       << " oracle=" << oracle << " sound=" << sound
       << " frame/envelope=" << retained << " cache=" << cache_semantics
       << " preserved=" << preserved << " invariants=" << invariants << '\n';
  if (!oracle || !sound || !retained || !cache_semantics) {
    print_constraints(result, "*** computed image ***");
    print_constraints(literal, "*** literal image ***");
    print_constraints(envelope, "*** native outer envelope ***");
    print_constraints(reduced_output_geometry, "*** reduced output ***");
  }
  return oracle && sound && retained && cache_semantics && preserved &&
         invariants;
}

/*!
  \brief Check reduced first target constant image.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001111
*/
bool
reduced_first_target_constant_image() {
  return image_after_public_reduction(Variable(0), CONSTANT_IMAGE);
}

/*!
  \brief Check reduced last target constant image.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001111
*/
bool
reduced_last_target_constant_image() {
  return image_after_public_reduction(Variable(3), CONSTANT_IMAGE);
}

/*!
  \brief Check reduced first target interval image.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001119
*/
bool
reduced_first_target_interval_image() {
  return image_after_public_reduction(Variable(0), CONSTANT_INTERVAL_IMAGE);
}

/*!
  \brief Check reduced last target interval image.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001119
*/
bool
reduced_last_target_interval_image() {
  return image_after_public_reduction(Variable(3), CONSTANT_INTERVAL_IMAGE);
}

/*!
  \brief Check reduced first target unit donor image.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001119
*/
bool
reduced_first_target_unit_donor_image() {
  return image_after_public_reduction(Variable(0), UNIT_DONOR_INTERVAL_IMAGE);
}

/*!
  \brief Check reduced last target unit donor image.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001119
*/
bool
reduced_last_target_unit_donor_image() {
  return image_after_public_reduction(Variable(3), UNIT_DONOR_INTERVAL_IMAGE);
}

/*!
  \brief Check reduced first target two donor image.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001119
*/
bool
reduced_first_target_two_donor_image() {
  return image_after_public_reduction(Variable(0), TWO_DONOR_INTERVAL_IMAGE);
}

/*!
  \brief Check reduced last target two donor image.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001119
*/
bool
reduced_last_target_two_donor_image() {
  return image_after_public_reduction(Variable(3), TWO_DONOR_INTERVAL_IMAGE);
}

} // namespace

BEGIN_MAIN
DO_TEST(reduced_first_target_constant_image);
DO_TEST(reduced_last_target_constant_image);
DO_TEST(reduced_first_target_interval_image);
DO_TEST(reduced_last_target_interval_image);
DO_TEST(reduced_first_target_unit_donor_image);
DO_TEST(reduced_last_target_unit_donor_image);
DO_TEST(reduced_first_target_two_donor_image);
DO_TEST(reduced_last_target_two_donor_image);
END_MAIN

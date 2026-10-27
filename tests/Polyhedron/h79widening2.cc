/* Test Polyhedron::H79_widening_assign().
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

namespace {

// This is the example of Figure 3 in [BagnaraRZH02TR].
/*!
 * @verifies PPL-SPEC-001365
 */
bool
nnc_h79_equal_representations_remain_equal() {
  Variable A(0);

  NNC_Polyhedron ph1(1);
  ph1.add_constraint(A > 0);
  ph1.add_constraint(A < 2);

  NNC_Polyhedron ph4(1);
  ph4.add_constraint(4*A >= 1);
  ph4.add_constraint(4*A <= 3);

  NNC_Polyhedron ph = ph4;
  ph.intersection_assign(ph1);
  // At this point, ph and ph4 are two different representations
  // of the same NNC polyhedron.

  print_constraints(ph4, "*** ph4 ***");
  print_constraints(ph, "*** ph ***");

  NNC_Polyhedron known_result(ph4);

  ph.H79_widening_assign(ph4);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after H79_widening_assign ***");

  return ok;
}

// Section 7 of BagnaraHRZ05SCP: delaying a widening consumes a token
// only when it avoids precision loss.  When the last token has been
// spent, widening the upper endpoint must preserve the strict lower
// boundary, rather than introducing zero into the result.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
nnc_h79_tokens_preserve_strict_lower_boundary() {
  Variable A(0);

  NNC_Polyhedron previous(1);
  previous.add_constraint(A > 0);
  previous.add_constraint(A <= 1);
  NNC_Polyhedron current(1);
  current.add_constraint(A > 0);
  current.add_constraint(A <= 2);
  const NNC_Polyhedron first_expected(current);

  unsigned tokens = 1;
  current.H79_widening_assign(previous, &tokens);
  bool ok = current == first_expected && tokens == 0;

  previous = current;
  current = NNC_Polyhedron(1);
  current.add_constraint(A > 0);
  current.add_constraint(A <= 3);
  current.H79_widening_assign(previous, &tokens);

  NNC_Polyhedron known_result(1);
  known_result.add_constraint(A > 0);
  ok = ok && current == known_result && tokens == 0;
  print_constraints(current, "*** NNC widening after the last token ***");
  nout << "*** remaining tokens: " << tokens << " ***" << endl;
  return ok;
}

/*!
 * @verifies PPL-SPEC-001365
 */
bool
strict_triangle_h79_widening_preserves_open_facets() {
  const Variable x(0), y(1);
  Generator_System generators;
  generators.insert(closure_point(0*x + 0*y));
  generators.insert(closure_point(2*x));
  generators.insert(closure_point(2*y));
  generators.insert(point(x + y, 2));
  generators.insert(point(x + y, 3));
  NNC_Polyhedron previous_from_generators(generators);
  NNC_Polyhedron previous_from_constraints(2);
  previous_from_constraints.add_constraint(x > 0);
  previous_from_constraints.add_constraint(y > 0);
  previous_from_constraints.add_constraint(x + y < 2);
  // Redundant strict inequalities must not affect the widening result.
  previous_from_constraints.add_constraint(x + y > 0);
  previous_from_constraints.add_constraint(2*x + y > 0);
  if (previous_from_generators != previous_from_constraints) {
    return false;
  }

  NNC_Polyhedron expected(2);
  expected.add_constraint(x > 0);
  expected.add_constraint(y > 0);
  for (unsigned form = 0; form != 2; ++form) {
    NNC_Polyhedron previous(form == 0 ? previous_from_constraints
                                     : previous_from_generators);
    NNC_Polyhedron current(2);
    current.add_constraint(x > 0);
    current.add_constraint(y > 0);
    current.add_constraint(x + y < 3);
    const NNC_Polyhedron before_widening(current);
    current.H79_widening_assign(previous);
    if (!current.OK() || current != expected
        || !current.contains(previous) || !current.contains(before_widening)
        || current.relation_with(point()).implies(Poly_Gen_Relation::subsumes())) {
      return false;
    }
    NNC_Polyhedron stable(current);
    stable.H79_widening_assign(current);
    if (stable != expected) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001365
 */
bool
redundant_strict_guards_do_not_restrict_closed_triangle_widening() {
  const Variable x(0), y(1);
  Generator_System generators;
  generators.insert(point(x + y, 4));
  generators.insert(point(7*x + y, 4));
  generators.insert(point(x + 7*y, 4));
  NNC_Polyhedron previous_from_generators(generators);
  NNC_Polyhedron previous_from_constraints(2);
  previous_from_constraints.add_constraint(4*x >= 1);
  previous_from_constraints.add_constraint(4*y >= 1);
  previous_from_constraints.add_constraint(x + y <= 2);
  // These strict guards hold throughout the closed triangle but restrict
  // its homogenized cone (for example, x > 0 restricts epsilon at x = 1/4).
  previous_from_constraints.add_constraint(x > 0);
  previous_from_constraints.add_constraint(y > 0);
  previous_from_constraints.add_constraint(x + y < 3);
  // Compare copies so the operands retain their distinct representations.
  if (NNC_Polyhedron(previous_from_generators)
      != NNC_Polyhedron(previous_from_constraints)) {
    return false;
  }

  const NNC_Polyhedron expected(2);
  for (unsigned form = 0; form != 2; ++form) {
    NNC_Polyhedron previous(form == 0 ? previous_from_constraints
                                     : previous_from_generators);
    NNC_Polyhedron current(2);
    current.add_constraint(x > 0);
    current.add_constraint(y > 0);
    current.add_constraint(x + y < 3);
    // Every geometric facet moved.  Epsilon-redundant guards in the old
    // representation must not be mistaken for unchanged facets.
    current.H79_widening_assign(previous);
    if (!current.OK() || current != expected
        || !current.relation_with(point())
                   .implies(Poly_Gen_Relation::subsumes())) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(nnc_h79_equal_representations_remain_equal);
  DO_TEST(nnc_h79_tokens_preserve_strict_lower_boundary);
  DO_TEST(strict_triangle_h79_widening_preserves_open_facets);
  DO_TEST(redundant_strict_guards_do_not_restrict_closed_triangle_widening);
END_MAIN

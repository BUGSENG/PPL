/* Test BD_Shape::contains().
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

/*! @verifies PPL-SPEC-001066 */
bool
nonempty_shape_contains_negative_cycle_empty_shape() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(x - y <= 1);

  // The BD_Shape is empty, because it has got a negative cycle.
  TBD_Shape bds2(3);
  bds2.add_constraint(x - y <= 2);
  bds2.add_constraint(y - z <= 2);
  bds2.add_constraint(z - x <= -5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bool ok = bds1.contains(bds2);

  nout << "*** bds1.contains(bds2) ***"
       << endl
       << (ok ? "true" : "false")
       << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001066 */
bool
zero_dimensional_universe_contains_empty_shape() {
  TBD_Shape bds1;
  TBD_Shape bds2(0, EMPTY);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bool ok = bds1.contains(bds2);

  nout << "*** bds1.contains(bds2) ***"
       << endl
       << (ok ? "true" : "false")
       << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001066 */
bool
empty_shape_contains_empty_shape() {
  TBD_Shape bds1(0, EMPTY);
  TBD_Shape bds2(0, EMPTY);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bool ok = bds1.contains(bds2);

  nout << "*** bds1.contains(bds2) ***"
       << endl
       << (ok ? "true" : "false")
       << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001066 */
bool
reject_containment_between_different_dimensions() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(3);
  bds1.add_constraint(x - y >= 0);

  TBD_Shape bds2(2);
  bds2.add_constraint(x - y == 0);

  try {
    // This is an invalid use of Polyhedron::contains(): it is
    // illegal to apply this method to two polyhedra that are not
    // dimension-compatible.
    bds1.contains(bds2);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001066 */
bool
redundant_difference_preserves_containment() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(D >= 0);
  cs.insert(C >= 0);
  cs.insert(B <= 0);
  cs.insert(A >= 0);

  TBD_Shape bds1(cs);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(cs);
  bds2.add_constraint(A - B >= 0);

  print_constraints(bds2, "*** bds2 ***");

  bool contained = bds1.contains(bds2);

  nout << "*** bds1.contains(bds2) ***" << endl;
  nout << (contained ? "true" : "false") << endl;

  return contained;
}

/*! @verifies PPL-SPEC-001066 */
bool
looser_difference_bound_prevents_containment() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(C <= 0);
  bds1.add_constraint(B - C <= 1);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(3);
  bds2.add_constraint(A == 0);
  bds2.add_constraint(C <= 0);
  bds2.add_constraint(B - C <= 2);

  print_constraints(bds2, "*** bds2 ***");

  bool contained = bds1.contains(bds2);

  nout << "*** bds1.contains(bds2) ***" << endl;
  nout << (!contained ? "true" : "false") << endl;

  return !contained;
}

/*! @verifies PPL-SPEC-001066 */
bool
empty_shape_does_not_contain_universe() {
  TBD_Shape bds1(3, EMPTY);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(3, UNIVERSE);

  print_constraints(bds2, "*** bds2 ***");

  bool contained = bds1.contains(bds2);

  nout << "*** bds1.contains(bds2) ***" << endl;
  nout << (contained ? "true" : "false") << endl;

  return !contained;
}

/*! @verifies PPL-SPEC-001066 */
bool
strict_relational_segment() {
  Variable A(0);
  Variable B(1);
  TBD_Shape outer(2);
  outer.add_constraint(B - A == 2);
  outer.add_constraint(A >= 0);
  outer.add_constraint(A <= 4);
  TBD_Shape inner(outer);
  inner.add_constraint(A >= 1);
  inner.add_constraint(A <= 3);
  // (t, t+2), 1 <= t <= 3, is a proper subsegment of 0 <= t <= 4.
  return outer.strictly_contains(inner) && !inner.strictly_contains(outer)
    && outer.contains(inner) && !inner.contains(outer);
}

/*! @verifies PPL-SPEC-001066 */
bool
strict_equal_presentations() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBD_Shape chain(3);
  chain.add_constraint(A - B <= 1);
  chain.add_constraint(B - C <= 2);
  TBD_Shape redundant(chain);
  redundant.add_constraint(A - C <= 3);
  // The last inequality is the sum of the first two.
  return !chain.strictly_contains(redundant)
    && !redundant.strictly_contains(chain)
    && chain.contains(redundant) && redundant.contains(chain);
}

/*! @verifies PPL-SPEC-001066 */
bool
strict_incomparable_triangles() {
  Variable A(0);
  Variable B(1);
  TBD_Shape below(2);
  below.add_constraint(A >= 0);
  below.add_constraint(A <= 2);
  below.add_constraint(B >= 0);
  below.add_constraint(B <= 2);
  TBD_Shape above(below);
  below.add_constraint(A <= B);
  above.add_constraint(A >= B);
  // Both have coordinate ranges [0,2]; (0,2) and (2,0) separate them.
  return !below.strictly_contains(above) && !above.strictly_contains(below)
    && !below.contains(above) && !above.contains(below);
}

/*! @verifies PPL-SPEC-001066 */
bool
strict_disjoint_affine_lines() {
  Variable A(0);
  Variable B(1);
  TBD_Shape diagonal(2);
  diagonal.add_constraint(B - A == 0);
  TBD_Shape parallel(2);
  parallel.add_constraint(B - A == 1);
  // Both coordinates range over R, but these parallel lines are disjoint.
  return !diagonal.strictly_contains(parallel)
    && !parallel.strictly_contains(diagonal)
    && !diagonal.contains(parallel) && !parallel.contains(diagonal);
}

/*! @verifies PPL-SPEC-001066 */
bool
strict_triangle_and_face() {
  Variable A(0);
  Variable B(1);
  TBD_Shape triangle(2);
  triangle.add_constraint(A >= 0);
  triangle.add_constraint(A <= B);
  triangle.add_constraint(B <= 4);
  TBD_Shape face(triangle);
  face.add_constraint(A == B);
  // The diagonal face omits (0,4), but includes every (t,t), 0 <= t <= 4.
  return triangle.strictly_contains(face) && !face.strictly_contains(triangle)
    && triangle.contains(face) && !face.contains(triangle);
}

/*! @verifies PPL-SPEC-001066 */
bool
strict_closure_history() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBD_Shape outer(3);
  outer.add_constraint(A - B <= 1);
  outer.add_constraint(B - C <= 2);
  outer.add_constraint(C >= 0);
  outer.add_constraint(A <= 8);
  TBD_Shape inner(outer);
  inner.add_constraint(B - C <= 1);
  // (3,2,0) belongs only to outer; (0,0,0) belongs to both.
  const bool pending = outer.strictly_contains(inner)
    && !inner.strictly_contains(outer);
  (void) outer.minimized_constraints();
  (void) inner.minimized_constraints();
  return pending && outer.strictly_contains(inner)
    && !inner.strictly_contains(outer);
}

/*! @verifies PPL-SPEC-001066 */
bool
strict_pending_negative_cycle() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBD_Shape nonempty(3);
  nonempty.add_constraint(A - B <= 0);
  TBD_Shape latent(3);
  latent.add_constraint(A - B <= 1);
  latent.add_constraint(B - C <= 1);
  latent.add_constraint(C - A <= -3);
  TBD_Shape empty(3, EMPTY);
  // Adding the three cycle inequalities gives 0 <= -1.
  const bool pending = nonempty.strictly_contains(latent)
    && !latent.strictly_contains(nonempty)
    && !latent.strictly_contains(empty) && !empty.strictly_contains(latent);
  (void) latent.minimized_constraints();
  return pending && nonempty.strictly_contains(latent)
    && !latent.strictly_contains(nonempty);
}

/*! @verifies PPL-SPEC-001066 */
bool
strict_empty_and_self() {
  Variable A(0);
  Variable B(1);
  TBD_Shape line(2);
  line.add_constraint(A - B == 1);
  TBD_Shape empty(2, EMPTY);
  TBD_Shape universe(2);
  return line.strictly_contains(empty) && universe.strictly_contains(line)
    && !empty.strictly_contains(line) && !line.strictly_contains(universe)
    && !line.strictly_contains(line) && !empty.strictly_contains(empty)
    && !universe.strictly_contains(universe);
}

/*! @verifies PPL-SPEC-001066 */
bool
strict_zero_dimensional_sets() {
  TBD_Shape universe(0);
  TBD_Shape empty(0, EMPTY);
  // R^0 is the singleton consisting of the empty tuple.
  return universe.strictly_contains(empty) && !empty.strictly_contains(universe)
    && !universe.strictly_contains(universe) && !empty.strictly_contains(empty);
}

/*! @verifies PPL-SPEC-001066 */
bool
strict_dimension_exceptions() {
  Variable A(0);
  Variable B(1);
  TBD_Shape small(1);
  small.add_constraint(A == 1);
  TBD_Shape large(2);
  large.add_constraint(A - B == 0);
  const TBD_Shape saved_small(small);
  const TBD_Shape saved_large(large);
  TBD_Shape empty0(0, EMPTY);
  TBD_Shape empty1(1, EMPTY);
  bool caught_small = false;
  bool caught_large = false;
  bool caught_empty = false;
  try {
    small.strictly_contains(large);
  }
  catch (const std::invalid_argument&) {
    caught_small = true;
  }
  try {
    large.strictly_contains(small);
  }
  catch (const std::invalid_argument&) {
    caught_large = true;
  }
  try {
    empty0.strictly_contains(empty1);
  }
  catch (const std::invalid_argument&) {
    caught_empty = true;
  }
  return caught_small && caught_large && caught_empty
    && small == saved_small && large == saved_large
    && empty0.space_dimension() == 0 && empty1.space_dimension() == 1
    && empty0.is_empty() && empty1.is_empty();
}

} // namespace

BEGIN_MAIN
  DO_TEST(nonempty_shape_contains_negative_cycle_empty_shape);
  DO_TEST(zero_dimensional_universe_contains_empty_shape);
  DO_TEST(empty_shape_contains_empty_shape);
  DO_TEST(reject_containment_between_different_dimensions);
  DO_TEST(redundant_difference_preserves_containment);
  DO_TEST(looser_difference_bound_prevents_containment);
  DO_TEST(empty_shape_does_not_contain_universe);
  DO_TEST(strict_relational_segment);
  DO_TEST(strict_equal_presentations);
  DO_TEST(strict_incomparable_triangles);
  DO_TEST(strict_disjoint_affine_lines);
  DO_TEST(strict_triangle_and_face);
  DO_TEST(strict_closure_history);
  DO_TEST(strict_pending_negative_cycle);
  DO_TEST(strict_empty_and_self);
  DO_TEST(strict_zero_dimensional_sets);
  DO_TEST(strict_dimension_exceptions);
END_MAIN

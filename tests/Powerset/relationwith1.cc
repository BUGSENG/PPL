/* Test Pointset_Powerset<PH>::relation_with().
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

// Powerset of C polyhedra: relation_with().
/*!
 * @verifies PPL-SPEC-001406
 */
bool
singleton_saturates_equality_congruence() {
  Variable x(0);
  Constraint c = (x == 0);
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);
  ps.add_disjunct(C_Polyhedron(1));
  ps.add_constraint(c);
  Congruence cg((x %= 0) / 0);
  Poly_Con_Relation rel = ps.relation_with(cg);

  Poly_Con_Relation known_rel = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  bool ok = (rel == known_rel);

  return ok && ps.OK();
}

// Powerset of C polyhedra: relation_with().
/*!
 * @verifies PPL-SPEC-001406
 */
bool
one_singleton_matches_equality_congruence() {
  Variable x(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(x == 1);

  C_Polyhedron ph2(1);
  ph2.add_constraint(x == 2);

  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);
  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  Congruence cg((x %= 1) / 0);
  Poly_Con_Relation rel = ps.relation_with(cg);

  Poly_Con_Relation known_rel = Poly_Con_Relation::strictly_intersects();

  bool ok = (rel == known_rel);

  return ok && ps.OK();
}

// Powerset of C polyhedra: relation_with().
/*!
 * @verifies PPL-SPEC-001406
 */
bool
both_singletons_miss_equality_congruence() {
  Variable x(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(x == 1);

  C_Polyhedron ph2(1);
  ph2.add_constraint(x == 2);
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);

  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  Congruence cg((x %= 3) / 4);
  Poly_Con_Relation rel = ps.relation_with(cg);

  Poly_Con_Relation known_rel = Poly_Con_Relation::is_disjoint();

  bool ok = (rel == known_rel);

  return ok && ps.OK();
}

// Powerset of C polyhedra: relation_with().
/*!
 * @verifies PPL-SPEC-001406
 */
bool
unbounded_disjuncts_strictly_intersect_equality_congruence() {
  Variable x(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(x >= 1);

  C_Polyhedron ph2(1);
  ph2.add_constraint(x <= 2);
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);

  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  Congruence cg((x %= 3) / 4);
  Poly_Con_Relation rel = ps.relation_with(cg);

  Poly_Con_Relation known_rel = Poly_Con_Relation::strictly_intersects();

  bool ok = (rel == known_rel);

  return ok && ps.OK();
}

// Powerset of C polyhedra: relation_with().
/*!
 * @verifies PPL-SPEC-001406
 */
bool
singleton_saturates_equality_constraint() {
  Variable x(0);
  Constraint c = (x == 0);
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);
  ps.add_disjunct(C_Polyhedron(1));
  ps.add_constraint(c);
  Poly_Con_Relation rel = ps.relation_with(c);

  Poly_Con_Relation known_rel = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  bool ok = (rel == known_rel);

  return ok && ps.OK();
}

// Powerset of C polyhedra: relation_with().
/*!
 * @verifies PPL-SPEC-001406
 */
bool
one_singleton_matches_equality_constraint() {
  Variable x(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(x == 1);

  C_Polyhedron ph2(1);
  ph2.add_constraint(x == 2);

  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);
  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  Constraint c(x == 1);
  Poly_Con_Relation rel = ps.relation_with(c);

  Poly_Con_Relation known_rel = Poly_Con_Relation::strictly_intersects();

  bool ok = (rel == known_rel);

  return ok && ps.OK();
}

// Powerset of C polyhedra: relation_with().
/*!
 * @verifies PPL-SPEC-001406
 */
bool
both_singletons_miss_equality_constraint() {
  Variable x(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(x == 1);

  C_Polyhedron ph2(1);
  ph2.add_constraint(x == 2);
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);

  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  Constraint c(x >= 3);
  Poly_Con_Relation rel = ps.relation_with(c);

  Poly_Con_Relation known_rel = Poly_Con_Relation::is_disjoint();

  bool ok = (rel == known_rel);

  return ok && ps.OK();
}

// Powerset of C polyhedra: relation_with().
/*!
 * @verifies PPL-SPEC-001406
 */
bool
unbounded_disjuncts_strictly_intersect_equality_constraint() {
  Variable x(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(x >= 1);

  C_Polyhedron ph2(1);
  ph2.add_constraint(x <= 2);
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);

  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  Constraint c(x >= 3);
  Poly_Con_Relation rel = ps.relation_with(c);

  Poly_Con_Relation known_rel = Poly_Con_Relation::strictly_intersects();

  bool ok = (rel == known_rel);

  return ok && ps.OK();
}

// Powerset of C polyhedra: relation_with().
/*!
 * @verifies PPL-SPEC-001406
 */
bool
singleton_union_subsumes_matching_generator() {
  Variable x(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(x == 1);

  C_Polyhedron ph2(1);
  ph2.add_constraint(x == 2);
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);

  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  Generator g(point(x));
  Poly_Gen_Relation rel = ps.relation_with(g);

  Poly_Gen_Relation known_rel = Poly_Gen_Relation::subsumes();

  bool ok = (rel == known_rel);

  return ok && ps.OK();
}

// Powerset of C polyhedra: relation_with().
/*!
 * @verifies PPL-SPEC-001406
 */
bool
union_does_not_subsume_unmatched_generator() {
  Variable x(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(x == 1);

  C_Polyhedron ph2(1);
  ph2.add_constraint(x <= 2);
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);

  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  Generator g(line(3*x));
  Poly_Gen_Relation rel = ps.relation_with(g);

  Poly_Gen_Relation known_rel = Poly_Gen_Relation::nothing();

  bool ok = (rel == known_rel);

  return ok && ps.OK();
}

/*!
 * @verifies PPL-SPEC-001406
 */
bool
opposing_halfspaces_strictly_intersect_intermediate_equality() {
  Variable x(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(x <= 0);

  C_Polyhedron ph2(1);
  ph2.add_constraint(x >= 2);

  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);
  ps.add_disjunct(ph1);
  ps.add_disjunct(ph2);

  Constraint c(x >= 2);
  Poly_Con_Relation rel = ps.relation_with(c);

  Poly_Con_Relation known_rel = Poly_Con_Relation::strictly_intersects();

  bool ok = (rel == known_rel);

  return ok && ps.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(singleton_saturates_equality_congruence);
  DO_TEST(one_singleton_matches_equality_congruence);
  DO_TEST(both_singletons_miss_equality_congruence);
  DO_TEST(unbounded_disjuncts_strictly_intersect_equality_congruence);
  DO_TEST(singleton_saturates_equality_constraint);
  DO_TEST(one_singleton_matches_equality_constraint);
  DO_TEST(both_singletons_miss_equality_constraint);
  DO_TEST(unbounded_disjuncts_strictly_intersect_equality_constraint);
  DO_TEST(singleton_union_subsumes_matching_generator);
  DO_TEST(union_does_not_subsume_unmatched_generator);
  DO_TEST(opposing_halfspaces_strictly_intersect_intermediate_equality);
END_MAIN

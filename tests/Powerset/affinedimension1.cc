/* Test Pointset_Powerset<PH>::affine_dimension().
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

// Powerset of C polyhedra: affine_dimension().
/*!
 * @verifies PPL-SPEC-001400
 */
bool
closed_disjuncts_affine_hull_dimension_changes_after_restriction() {
  Variable x(0);
  Variable y(1);
  Variable z(1);
  Pointset_Powerset<C_Polyhedron> c_ps(3, EMPTY);
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 2);
  cs.insert(z <= 2);
  cs.insert(z >= 2);
  C_Polyhedron ph(3);
  ph.add_constraints(cs);
  c_ps.add_disjunct(ph);

  Constraint_System cs1;
  cs1.insert(y >= 3);
  cs1.insert(y <= 5);
  cs1.insert(x == 6);
  C_Polyhedron ph1(3);
  ph1.add_constraints(cs1);
  c_ps.add_disjunct(ph1);

  dimension_type d = c_ps.affine_dimension();

  bool ok = (d == 3);

  Pointset_Powerset<C_Polyhedron>::const_iterator i = c_ps.begin();
  C_Polyhedron phi = i->pointset();
  i++;
  C_Polyhedron phi1 = i->pointset();

  print_constraints(phi, "*** phi ***");
  print_constraints(phi1, "*** phi1 ***");

  c_ps.add_constraint(z == 2);

  dimension_type d1 = c_ps.affine_dimension();

  bool ok1 = (d1 == 2);

  Pointset_Powerset<C_Polyhedron>::const_iterator j = c_ps.begin();
  C_Polyhedron phj = j->pointset();
  j++;
  C_Polyhedron phj1 = j->pointset();

  print_constraints(phj, "*** phj ***");
  print_constraints(phj1, "*** phj1 ***");

  return ok && ok1;
}

// Powerset of NNC polyhedra: affine_dimension().
/*!
 * @verifies PPL-SPEC-001400
 */
bool
nnc_disjuncts_affine_hull_dimension_changes_after_restriction() {
  Variable x(0);
  Variable y(1);
  Variable z(1);
  Pointset_Powerset<NNC_Polyhedron> c_ps(3, EMPTY);
  Constraint_System cs;
  cs.insert(x > 0);
  cs.insert(x <= 2);
  cs.insert(z <= 2);
  cs.insert(z >= 2);
  NNC_Polyhedron ph(3);
  ph.add_constraints(cs);
  c_ps.add_disjunct(ph);

  Constraint_System cs1;
  cs1.insert(y >= 3);
  cs1.insert(y <= 5);
  cs1.insert(x == 6);
  NNC_Polyhedron ph1(3);
  ph1.add_constraints(cs1);
  c_ps.add_disjunct(ph1);

  dimension_type d = c_ps.affine_dimension();

  bool ok = (d == 3);

  Pointset_Powerset<NNC_Polyhedron>::const_iterator i = c_ps.begin();
  NNC_Polyhedron phi = i->pointset();
  i++;
  NNC_Polyhedron phi1 = i->pointset();

  print_constraints(phi, "*** phi ***");
  print_constraints(phi1, "*** phi1 ***");

  c_ps.add_constraint(z == 2);

  dimension_type d1 = c_ps.affine_dimension();

  bool ok1 = (d1 == 2);

  Pointset_Powerset<NNC_Polyhedron>::const_iterator j = c_ps.begin();
  NNC_Polyhedron phj = j->pointset();
  j++;
  NNC_Polyhedron phj1 = j->pointset();

  print_constraints(phj, "*** phj ***");
  print_constraints(phj1, "*** phj1 ***");

  return ok && ok1;
}

// A strongly reduced octagon can encode its affine hull entirely with
// inequalities. Also check affine offsets introduced by distinct disjuncts.
/*!
  @verifies PPL-SPEC-001400
*/
template <typename Base>
bool
disjunct_affine_hulls() {
  Variable x(0), y(1), z(2);
  Base first(3, UNIVERSE);
  first.add_constraint(x == 2);
  first.add_constraint(y == 4);
  first.add_constraint(z == 6);
  Base second(first);
  second.affine_image(x, x + 2);
  Base third(first);
  third.affine_image(y, y + 2);
  Pointset_Powerset<Base> empty(3, EMPTY);
  Pointset_Powerset<Base> universe(3, UNIVERSE);
  Pointset_Powerset<Base> point(3, EMPTY);
  point.add_disjunct(first);
  Pointset_Powerset<Base> line(point);
  line.add_disjunct(second);
  Pointset_Powerset<Base> triangle(line);
  triangle.add_disjunct(third);
  Base plane(3, UNIVERSE);
  plane.add_constraint(x == 2);
  Base parallel(3, UNIVERSE);
  parallel.add_constraint(x == 4);
  Pointset_Powerset<Base> planes(3, EMPTY);
  planes.add_disjunct(plane);
  planes.add_disjunct(parallel);
  return empty.affine_dimension() == 0
    && universe.affine_dimension() == 3
    && point.affine_dimension() == 0
    && line.affine_dimension() == 1
    && triangle.affine_dimension() == 2
    && planes.affine_dimension() == 3;
}

/*!
 * @verifies PPL-SPEC-001400
 */
bool
reduced_disjunct_constraints_preserve_affine_hulls() {
  return disjunct_affine_hulls<C_Polyhedron>()
    && disjunct_affine_hulls<Grid>()
    && disjunct_affine_hulls<Rational_Box>()
    && disjunct_affine_hulls<BD_Shape<mpq_class> >()
    && disjunct_affine_hulls<Octagonal_Shape<mpq_class> >()
    && disjunct_affine_hulls<Octagonal_Shape<double> >();
}

} // namespace

BEGIN_MAIN
  DO_TEST(reduced_disjunct_constraints_preserve_affine_hulls);
  DO_TEST(closed_disjuncts_affine_hull_dimension_changes_after_restriction);
  DO_TEST(nnc_disjuncts_affine_hull_dimension_changes_after_restriction);
END_MAIN

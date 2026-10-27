/* Test the function is_universe() for a NNC_polyhedron.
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

/*!
 * @verifies PPL-SPEC-001329
 */
bool
nnc_universe_and_scalar_truth_queries() {
  NNC_Polyhedron ph1(4);
  NNC_Polyhedron ph2(3);
  NNC_Polyhedron ph3(3);

  ph2.add_constraint(Linear_Expression(1) > 0);
  ph3.add_constraint(Linear_Expression(1) < 0);

  Constraint_System cs;
  NNC_Polyhedron ph4(cs);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");
  print_constraints(ph3, "*** ph3 ***");
  print_constraints(ph4, "*** ph4 ***");

  bool universe1 = ph1.is_universe();

  nout << "*** ph1.is_universe() ***"
       << endl
       << (universe1 ? "true" : "false")
       << endl;

  bool universe2 = ph2.is_universe();

  nout << "*** ph2.is_universe() ***"
       << endl
       << (universe2 ? "true" : "false")
       << endl;

  bool universe3 = ph3.is_universe();

  nout << "*** ph3.is_universe() ***"
       << endl
       << (universe3 ? "true" : "false")
       << endl;

  bool universe4 = ph4.is_universe();

  nout << "*** ph4.is_universe() ***"
       << endl
       << (universe4 ? "true" : "false")
       << endl;

  return universe1 && universe2 && !universe3 && universe4;
}

} // namespace


namespace {
/*!
 * @verifies PPL-SPEC-001329
 */
bool closure_only_box_faces_and_interior_points_keep_the_unbounded_axis_distinction() {
  const Variable A(0),B(1);Generator_System rows;
  rows.insert(point(A+B));rows.insert(closure_point());rows.insert(closure_point(2*A));
  rows.insert(closure_point(2*B));rows.insert(closure_point(2*A+2*B));
  const NNC_Polyhedron donor(rows);NNC_Polyhedron actual(rows);
  if (actual.is_universe())return false;
  NNC_Polyhedron box(2);box.add_constraint(A>0);box.add_constraint(A<2);
  box.add_constraint(B>0);box.add_constraint(B<2);
  if (actual!=box || donor!=box)return false;
  actual.add_generator(line(A));
  if (actual.is_universe())return false;
  NNC_Polyhedron strip(2);strip.add_constraint(B>0);strip.add_constraint(B<2);
  if (actual!=strip || donor!=box)return false;
  actual.add_generator(line(B));
  return actual.is_universe() && actual==NNC_Polyhedron(2) && donor==box && actual.OK();
}
/*!
 * @verifies PPL-SPEC-001329
 */
bool an_open_halfspace_becomes_universe_only_after_a_transverse_negative_ray() {
  const Variable A(0),B(1);Generator_System rows;
  rows.insert(point(A));rows.insert(closure_point());rows.insert(ray(A));rows.insert(line(B));
  NNC_Polyhedron actual(rows);
  if (actual.is_universe())return false;
  NNC_Polyhedron halfspace(2);halfspace.add_constraint(A>0);
  if (actual!=halfspace)return false;
  actual.add_generator(ray(-A));
  return actual.is_universe() && actual==NNC_Polyhedron(2) && actual.OK();
}
/*!
 * @verifies PPL-SPEC-001329
 */
bool zero_dimensional_lifts_distinguish_embedded_free_space_from_projected_origin() {
  const Variable A(0),B(1),C(2);
  for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    NNC_Polyhedron embedded(0,kind),projected(0,kind);
    embedded.add_space_dimensions_and_embed(3);projected.add_space_dimensions_and_project(3);
    const bool embedded_universe=embedded.is_universe();
    // Query before comparing the fresh minimized origin generator system.
    const bool projected_universe=projected.is_universe();
    NNC_Polyhedron origin(3,kind);
    if (kind==UNIVERSE)for (Variable v : {A,B,C})origin.add_constraint(v==0);
    if (embedded_universe!=(kind==UNIVERSE) || projected_universe
        || embedded!=NNC_Polyhedron(3,kind) || projected!=origin)return false;
    if (kind==UNIVERSE) {
      projected.add_generator(line(A+B));projected.add_generator(line(B+C));
      projected.add_generator(line(A+C));
      if (!projected.is_universe() || projected!=NNC_Polyhedron(3))return false;
    }
    if (!embedded.OK() || !projected.OK())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001329
 */
bool included_endpoint_and_opposite_ray_histories_change_an_open_interval_into_literal_space() {
  const Variable A(0);Generator_System rows;
  rows.insert(point(A));rows.insert(closure_point());NNC_Polyhedron actual(rows);
  if (actual.is_universe())return false;
  NNC_Polyhedron first(1);first.add_constraint(A>0);first.add_constraint(A<=1);
  if (actual!=first)return false;
  actual.add_generator(ray(A));
  if (actual.is_universe())return false;
  NNC_Polyhedron positive(1);positive.add_constraint(A>0);
  if (actual!=positive)return false;
  actual.add_generator(point());
  if (actual.is_universe())return false;
  NNC_Polyhedron nonnegative(1);nonnegative.add_constraint(A>=0);
  if (actual!=nonnegative)return false;
  actual.add_generator(ray(-A));
  return actual.is_universe() && actual==NNC_Polyhedron(1) && actual.OK();
}
} // namespace

BEGIN_MAIN
  DO_TEST(nnc_universe_and_scalar_truth_queries);
  DO_TEST(closure_only_box_faces_and_interior_points_keep_the_unbounded_axis_distinction);
  DO_TEST(an_open_halfspace_becomes_universe_only_after_a_transverse_negative_ray);
  DO_TEST(zero_dimensional_lifts_distinguish_embedded_free_space_from_projected_origin);
  DO_TEST(included_endpoint_and_opposite_ray_histories_change_an_open_interval_into_literal_space);
END_MAIN

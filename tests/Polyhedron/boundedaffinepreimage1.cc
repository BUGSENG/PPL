/* Test Polyhedron::bounded_affine_preimage().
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

bool
test01() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(B >= 0);
  ph.add_constraint(B <= 4);
  ph.add_constraint(A - B <= 2);
  ph.add_constraint(A - B >= -2);

  print_constraints(ph, "*** ph ***");

  // A longer way of computing the bounded affine preimage below.
  C_Polyhedron known_result(ph);
  known_result.add_space_dimensions_and_embed(1);
  known_result.add_constraint(7-A <= B);
  known_result.add_constraint(B <= A+3);
  Variables_Set var_set;
  var_set.insert(B);
  known_result.remove_space_dimensions(var_set);

  ph.bounded_affine_preimage(B, 7-A, A+3);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph.bounded_affine_preimage(B, 7-A, A+3) ***");

  return ok;
}

bool
test02() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(B >= 0);
  ph.add_constraint(B <= 4);
  ph.add_constraint(A - B <= 2);
  ph.add_constraint(A - B >= -2);

  print_constraints(ph, "*** ph ***");

  // A longer way of computing the bounded affine preimage below.
  C_Polyhedron known_result(ph);
  known_result.add_space_dimensions_and_embed(1);
  Variable C(2);
  known_result.add_constraint(7 - 3*A + 2*C <= B);
  known_result.add_constraint(B <= C + 5*A - 3);
  Variables_Set var_set;
  var_set.insert(B);
  known_result.remove_space_dimensions(var_set);

  ph.bounded_affine_preimage(B, 7-3*A+2*B, B+5*A-3);

  bool ok = (ph == known_result);

  print_generators(ph, "*** "
                   "ph.bounded_affine_preimage(B, 7-3*A+2*B, B+5*A-3) ***");

  return ok;
}

bool
test03() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(A == B);

  print_constraints(ph, "*** ph ***");

  ph.bounded_affine_preimage(A, B+5, A-3);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph.bounded_affine_preimage(A, B+5, A-3) ***");

  return ok;
}


// The postcondition is 0<=B<=2, B<=A'<=B+2.  Intersecting that
// interval with [(A+1)/2,(A+5)/2] gives -5<=A-2B<=3.
bool
test04() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(point());
  gs.insert(point(2*A));
  gs.insert(point(2*A + 2*B));
  gs.insert(point(4*A + 2*B));
  const C_Polyhedron post(gs);
  C_Polyhedron expected(2);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 2);
  expected.add_constraint(A - 2*B >= -5);
  expected.add_constraint(A - 2*B <= 3);
  bool ok = true;
  for (int denominator : {2, -2}) {
    C_Polyhedron actual(post);
    const Linear_Expression lower
      = denominator > 0 ? A + 1 : -A - 1;
    const Linear_Expression upper
      = denominator > 0 ? A + 5 : -A - 5;
    actual.bounded_affine_preimage(A, lower, upper, denominator);
    const bool case_ok = actual == expected && actual.OK();
    nout << "mixed bounded preimage, denominator " << denominator
         << ": " << case_ok << "\n";
    if (!case_ok) {
      print_constraints(actual, "*** actual mixed bounded preimage ***");
      print_constraints(expected, "*** expected mixed bounded preimage ***");
    }
    ok &= case_ok;
  }
  return ok;
}

// Bounds independent of the overwritten coordinate can overlap the
// post interval everywhere, or miss it everywhere.  The former leaves
// the old coordinate unrestricted; the latter has no preimage.
bool
test05() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(point());
  gs.insert(point(2*A));
  gs.insert(point(2*A + 2*B));
  gs.insert(point(4*A + 2*B));
  const C_Polyhedron post(gs);
  bool ok = true;
  for (bool disjoint : {false, true}) {
    for (int denominator : {1, -2}) {
      const int lower_offset = disjoint ? 3 : -1;
      const int upper_offset = disjoint ? 4 : 1;
      const Linear_Expression lower
        = denominator*(B + lower_offset);
      const Linear_Expression upper
        = denominator*(B + upper_offset);
      C_Polyhedron actual(post);
      actual.bounded_affine_preimage(A, lower, upper, denominator);
      C_Polyhedron expected(2, disjoint ? EMPTY : UNIVERSE);
      if (!disjoint) {
        expected.add_constraint(B >= 0);
        expected.add_constraint(B <= 2);
      }
      const bool case_ok = actual == expected && actual.OK();
      nout << "independent bounds, disjoint " << disjoint
           << ", denominator " << denominator << ": " << case_ok << "\n";
      if (!case_ok) {
        print_constraints(actual, "*** actual independent bounded preimage ***");
        print_constraints(expected, "*** expected independent bounded preimage ***");
      }
      ok &= case_ok;
    }
  }
  return ok;
}

// Open post endpoints remain open after existential projection:
// (B,B+2) intersects [A,A+1] iff -1<A-B<2.
bool
test06() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(closure_point());
  gs.insert(closure_point(2*A));
  gs.insert(closure_point(2*A + 2*B));
  gs.insert(closure_point(4*A + 2*B));
  gs.insert(point(A));
  gs.insert(point(3*A + 2*B));
  const NNC_Polyhedron post(gs);
  NNC_Polyhedron expected(2);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 2);
  expected.add_constraint(A - B > -1);
  expected.add_constraint(A - B < 2);
  bool ok = true;
  for (int denominator : {1, -1}) {
    NNC_Polyhedron actual(post);
    actual.bounded_affine_preimage(A, denominator*A,
                                  denominator*(A + 1), denominator);
    const bool case_ok = actual == expected && actual.OK();
    nout << "open bounded preimage, denominator " << denominator
         << ": " << case_ok << "\n";
    if (!case_ok) {
      print_constraints(actual, "*** actual open bounded preimage ***");
      print_constraints(expected, "*** expected open bounded preimage ***");
    }
    ok &= case_ok;
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST_F8(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
END_MAIN

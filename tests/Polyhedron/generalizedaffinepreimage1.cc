/* Test Polyhedron::generalized_affine_preimage().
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
  ph.add_constraint(B <= 5);
  ph.add_constraint(A <= B);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_preimage(B, GREATER_OR_EQUAL, A+2);

  C_Polyhedron known_result(2, UNIVERSE);
  known_result.add_constraint(0 <= A);
  known_result.add_constraint(A <= 3);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_preimage"
                   "(B, GREATER_OR_EQUAL, A+2) ***");

  return ok;
}

bool
test02() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(B <= 5);
  ph.add_constraint(A <= B);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_preimage(B, GREATER_OR_EQUAL, A+2, -2);

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point());
  known_result.add_generator(point(4*A));
  known_result.add_generator(line(B));

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_preimage"
                   "(B, GREATER_OR_EQUAL, A+2, -2) ***");

  return ok;
}

bool
test03() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(2*A <= 3);
  ph.add_constraint(7*A >= 2);
  ph.add_constraint(3*B >= 1);
  ph.add_constraint(2*A >= B);

  print_generators(ph, "*** ph ***");

  // A longer way of computing the generalized affine preimage below.
  C_Polyhedron known_result(ph);
  known_result.add_space_dimensions_and_embed(1);
  Variable C(2);
  known_result.add_constraint(-3*B >= A-C+2);
  Variables_Set vset;
  vset.insert(B);
  known_result.remove_space_dimensions(vset);

  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, A-B+2, -3);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_preimage"
                   "(B, LESS_OR_EQUAL, A-B+2, -3) ***");

  return ok;
}


// A' ranges over [1,3].  The strict relation has a solution precisely
// when its right-hand side lies beyond the corresponding endpoint.
bool
test04() {
  const Variable A(0), B(1);
  NNC_Polyhedron post(2);
  post.add_constraint(A >= 1);
  post.add_constraint(A <= 3);
  post.add_constraint(B == 2);
  bool ok = true;
  for (int denominator : {2, -2}) {
    for (Relation_Symbol symbol : {LESS_THAN, LESS_OR_EQUAL,
                                  GREATER_OR_EQUAL, GREATER_THAN}) {
      NNC_Polyhedron actual(post);
      actual.generalized_affine_preimage(A, symbol, A + 1, denominator);
      NNC_Polyhedron expected(2);
      expected.add_constraint(B == 2);
      if (denominator > 0) {
        switch (symbol) {
        case LESS_THAN: expected.add_constraint(A > 1); break;
        case LESS_OR_EQUAL: expected.add_constraint(A >= 1); break;
        case GREATER_OR_EQUAL: expected.add_constraint(A <= 5); break;
        case GREATER_THAN: expected.add_constraint(A < 5); break;
        default: return false;
        }
      }
      else {
        switch (symbol) {
        case LESS_THAN: expected.add_constraint(A < -3); break;
        case LESS_OR_EQUAL: expected.add_constraint(A <= -3); break;
        case GREATER_OR_EQUAL: expected.add_constraint(A >= -7); break;
        case GREATER_THAN: expected.add_constraint(A > -7); break;
        default: return false;
        }
      }
      const bool case_ok = actual == expected && actual.OK();
      nout << "inverse relation " << static_cast<int>(symbol)
           << ", denominator " << denominator << ": " << case_ok << "\n";
      if (!case_ok) {
        print_constraints(actual, "*** actual inverse preimage ***");
        print_constraints(expected, "*** expected inverse preimage ***");
      }
      ok &= case_ok;
    }
  }
  return ok;
}

// When A does not occur on the right, existence of A' is an endpoint
// condition on B, and the old value of A is unrestricted.
bool
test05() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(point(A - 6*B));
  gs.insert(point(3*A - 6*B));
  gs.insert(point(A + 8*B));
  gs.insert(point(3*A + 8*B));
  const NNC_Polyhedron post(gs);
  bool ok = true;
  for (int denominator : {2, -2}) {
    for (Relation_Symbol symbol : {LESS_THAN, LESS_OR_EQUAL,
                                  GREATER_OR_EQUAL, GREATER_THAN}) {
      NNC_Polyhedron actual(post);
      actual.generalized_affine_preimage(A, symbol, B, denominator);
      NNC_Polyhedron expected(2);
      expected.add_constraint(B >= -6);
      expected.add_constraint(B <= 8);
      if (denominator > 0) {
        switch (symbol) {
        case LESS_THAN: expected.add_constraint(B > 2); break;
        case LESS_OR_EQUAL: expected.add_constraint(B >= 2); break;
        case GREATER_OR_EQUAL: expected.add_constraint(B <= 6); break;
        case GREATER_THAN: expected.add_constraint(B < 6); break;
        default: return false;
        }
      }
      else {
        switch (symbol) {
        case LESS_THAN: expected.add_constraint(B < -2); break;
        case LESS_OR_EQUAL: expected.add_constraint(B <= -2); break;
        case GREATER_OR_EQUAL: expected.add_constraint(B >= -6); break;
        case GREATER_THAN: expected.add_constraint(B > -6); break;
        default: return false;
        }
      }
      const bool case_ok = actual == expected && actual.OK();
      nout << "noninvertible relation " << static_cast<int>(symbol)
           << ", denominator " << denominator << ": " << case_ok << "\n";
      if (!case_ok) {
        print_constraints(actual, "*** actual projected preimage ***");
        print_constraints(expected, "*** expected projected preimage ***");
      }
      ok &= case_ok;
    }
  }
  return ok;
}

// The postcondition A'=B+1 cancels the preserved coordinate B from
// A' rel (-A+B+1).  Both descriptions of that quotient have the same
// literal half-space preimage, including its open or closed boundary.
bool
test06() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(point(A));
  gs.insert(point(3*A + 2*B));
  const NNC_Polyhedron post(gs);
  bool ok = true;
  for (int denominator : {1, -1}) {
    const Linear_Expression expression
      = denominator > 0 ? -A + B + 1 : A - B - 1;
    for (Relation_Symbol symbol : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                  GREATER_OR_EQUAL, GREATER_THAN}) {
      NNC_Polyhedron actual(post);
      actual.generalized_affine_preimage(A, symbol, expression, denominator);
      NNC_Polyhedron expected(2);
      expected.add_constraint(B >= 0);
      expected.add_constraint(B <= 2);
      switch (symbol) {
      case LESS_THAN: expected.add_constraint(A < 0); break;
      case LESS_OR_EQUAL: expected.add_constraint(A <= 0); break;
      case EQUAL: expected.add_constraint(A == 0); break;
      case GREATER_OR_EQUAL: expected.add_constraint(A >= 0); break;
      case GREATER_THAN: expected.add_constraint(A > 0); break;
      default: return false;
      }
      const bool case_ok = actual == expected && actual.OK();
      nout << "coupled inverse relation " << static_cast<int>(symbol)
           << ", denominator " << denominator << ": " << case_ok << "\n";
      if (!case_ok) {
        print_constraints(actual, "*** actual coupled preimage ***");
        print_constraints(expected, "*** expected coupled preimage ***");
      }
      ok &= case_ok;
    }
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST_F8(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
END_MAIN

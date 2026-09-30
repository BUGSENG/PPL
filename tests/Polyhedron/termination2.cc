/* Test the termination analysis facilities of the PPL.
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

#include <array>

namespace {

bool
test01() {
  C_Polyhedron ph1(2);
  C_Polyhedron ph2(4);
  bool ok1 = !termination_test_MS(ph1) && !termination_test_PR(ph1);
  bool ok2 = !termination_test_MS_2(ph1, ph2)
    && !termination_test_PR_2(ph1, ph2);
  return ok1 && ok2;
}

bool
test02() {
  C_Polyhedron ph1(2, EMPTY);
  C_Polyhedron ph2(4, EMPTY);
  bool ok1 = termination_test_MS(ph1) && termination_test_PR(ph1);
  bool ok2 = termination_test_MS_2(ph1, ph2)
    && termination_test_PR_2(ph1, ph2);
  return ok1 && ok2;
}

bool
test03() {
  C_Polyhedron ph1(2);
  C_Polyhedron ph2(4, EMPTY);
  bool ok = termination_test_MS_2(ph1, ph2)
              && termination_test_PR_2(ph1, ph2);
  return ok;
}

bool
test04() {
  C_Polyhedron ph1(2, EMPTY);
  C_Polyhedron ph2(4);
  bool ok = termination_test_PR_2(ph1, ph2);
  ok = ok && termination_test_MS_2(ph1, ph2);
  return ok;
}

bool
test05() {
  C_Polyhedron ph1(2);
  C_Polyhedron ph2(4);
  Generator witness(point());
  bool ok = !one_affine_ranking_function_MS(ph1, witness);
  ok = ok && !one_affine_ranking_function_PR(ph1, witness);
  ok = ok && !one_affine_ranking_function_MS_2(ph1, ph2, witness);
  ok = ok && !one_affine_ranking_function_PR_2(ph1, ph2, witness);
  return ok;
}

bool
test06() {
  C_Polyhedron ph1(2, EMPTY);
  C_Polyhedron ph2(4, EMPTY);
  Generator witness(point());
  bool ok = one_affine_ranking_function_MS(ph1, witness);
  ok = ok && one_affine_ranking_function_PR(ph1, witness);
  ok = ok && one_affine_ranking_function_MS_2(ph1, ph2, witness);
  ok = ok && one_affine_ranking_function_PR_2(ph1, ph2, witness);
  return ok;
}

bool
test07() {
  C_Polyhedron ph1(2, EMPTY);
  C_Polyhedron ph2(4);
  Generator witness(point());
  bool ok = one_affine_ranking_function_PR_2(ph1, ph2, witness);
  ok = ok && one_affine_ranking_function_MS_2(ph1, ph2, witness);
  return ok;
}

bool
test08() {
  C_Polyhedron ph1(2);
  C_Polyhedron ph2(4, EMPTY);
  Generator witness(point());
  bool ok = one_affine_ranking_function_PR_2(ph1, ph2, witness);
  ok = ok && one_affine_ranking_function_MS_2(ph1, ph2, witness);
  return ok;
}

bool
test09() {
  C_Polyhedron ph1(2);
  C_Polyhedron ph2(4);
  C_Polyhedron c_mu_space;
  NNC_Polyhedron nnc_mu_space;
  all_affine_ranking_functions_MS(ph1, c_mu_space);
  all_affine_ranking_functions_MS_2(ph1, ph2, c_mu_space);
  all_affine_ranking_functions_PR(ph1, nnc_mu_space);
  all_affine_ranking_functions_PR_2(ph1, ph2, nnc_mu_space);

  C_Polyhedron c_known_result(3, EMPTY);
  NNC_Polyhedron nnc_known_result(3, EMPTY);

  print_constraints(ph1, "*** ph ***");
  print_constraints(c_mu_space, "*** c_mu_space ***");
  print_constraints(nnc_mu_space, "*** nnc_mu_space ***");
  return ph1.OK() && (nnc_mu_space == nnc_known_result);
}

bool
test10() {
  C_Polyhedron ph_before(2, EMPTY);
  C_Polyhedron ph_after(4, EMPTY);
  C_Polyhedron c_mu_space;
  NNC_Polyhedron nnc_mu_space;
  C_Polyhedron c_known_result(3, UNIVERSE);
  NNC_Polyhedron nnc_known_result(3, UNIVERSE);
  bool ok = true;

  all_affine_ranking_functions_MS(ph_after, c_mu_space);
  ok &= (c_mu_space == c_known_result);

  all_affine_ranking_functions_MS_2(ph_before, ph_after, c_mu_space);
  ok &= (c_mu_space == c_known_result);

//   all_affine_ranking_functions_PR(ph_after, nnc_mu_space);
//   ok &= (nnc_mu_space == nnc_known_result);

  all_affine_ranking_functions_PR_2(ph_before, ph_after, nnc_mu_space);
  ok &= (nnc_mu_space == nnc_known_result);

  print_constraints(ph_after, "*** ph_after ***");

  print_generators(c_known_result.minimized_generators(),
                   "*** c_known_result ***");
  print_generators(nnc_known_result.minimized_generators(),
                   "*** nnc_known_result ***");

  print_generators(c_mu_space.minimized_generators(), "*** c_mu_space ***");
  print_generators(nnc_mu_space.minimized_generators(), "*** nnc_mu_space ***");

  return ok;
}

// The expected space is derived from lower boundedness and a uniformly
// positive decrease, not the unit decrease used to normalize the MS result.
// Its last coordinate is the arbitrary additive constant of the ranking.
template <typename PH>
bool
check_pr_space(const PH& before, const PH& after,
               const NNC_Polyhedron& expected) {
  bool ok = true;
  for (unsigned form = 0; form != 2; ++form) {
    PH input_before(before);
    PH input_after(after);
    if (form != 0) {
      input_before = PH(before.minimized_generators());
      input_after = PH(after.minimized_generators());
    }

    NNC_Polyhedron result;
    all_affine_ranking_functions_PR_2(input_before, input_after, result);
    nout << "PR coefficient space, input form " << form << "\n";
    print_constraints(result, "*** computed coefficient space ***");
    print_constraints(expected, "*** expected coefficient space ***");
    ok &= result.OK() && result == expected;

    // Supplement the exact oracle with the single-input API.  That input
    // orders the new coordinates first, followed by the old coordinates.
    PH joint(before.space_dimension());
    joint.concatenate_assign(input_before);
    joint.intersection_assign(input_after);
    NNC_Polyhedron single_result;
    all_affine_ranking_functions_PR(joint, single_result);
    ok &= single_result == expected;

    Generator witness(point());
    const bool found
      = one_affine_ranking_function_PR_2(input_before, input_after, witness);
    ok &= termination_test_PR_2(input_before, input_after) && found;
    if (found) {
      ok &= expected.relation_with(witness)
        .implies(Poly_Gen_Relation::subsumes());
    }
  }
  return ok;
}

bool
test11() {
  const Variable x(0);
  const Variable old_x(1);

  // x > 1, x' = x - 1/2.  For a*x+c, the decrease is a/2,
  // so precisely a > 0 works; c has no effect on either requirement.
  NNC_Polyhedron before(1);
  before.add_constraint(x > 1);
  NNC_Polyhedron after(2);
  after.add_constraint(2*x == 2*old_x - 1);
  NNC_Polyhedron expected(2);
  expected.add_constraint(x > 0);
  return check_pr_space(before, after, expected);
}

bool
test12() {
  const Variable x(0);
  const Variable y(1);
  const Variable old_x(2);
  const Variable old_y(3);
  bool ok = true;

  // x,y >= 1, x' = x-1, y' = y+delta.  Lower boundedness of
  // a*x+b*y+c is equivalent to a,b >= 0, and its decrease is a-delta*b.
  const std::array<int, 3> deltas = {{-2, 0, 2}};
  for (const int delta : deltas) {
    C_Polyhedron before(2);
    before.add_constraint(x >= 1);
    before.add_constraint(y >= 1);
    C_Polyhedron after(4);
    after.add_constraint(x == old_x - 1);
    after.add_constraint(y == old_y + delta);
    NNC_Polyhedron expected(3);
    expected.add_constraint(x >= 0);
    expected.add_constraint(y >= 0);
    expected.add_constraint(x - delta*y > 0);
    nout << "second counter increment " << delta << "\n";
    ok &= check_pr_space(before, after, expected);
  }
  return ok;
}

bool
test13() {
  const Variable x(0);
  const Variable y(1);
  const Variable old_x(2);
  const Variable old_y(3);
  bool ok = true;

  // An unchanged coordinate contributes nothing to the decrease.  Its
  // coefficient must be zero if it is free, but is unrestricted if fixed.
  for (unsigned fixed = 0; fixed != 2; ++fixed) {
    C_Polyhedron before(2);
    before.add_constraint(x >= 1);
    if (fixed != 0) {
      before.add_constraint(y == 3);
    }
    C_Polyhedron after(4);
    after.add_constraint(x == old_x - 1);
    after.add_constraint(y == old_y);
    NNC_Polyhedron expected(3);
    expected.add_constraint(x > 0);
    if (fixed == 0) {
      expected.add_constraint(y == 0);
    }
    nout << "unchanged coordinate fixed " << fixed << "\n";
    ok &= check_pr_space(before, after, expected);
  }
  return ok;
}

bool
test14() {
  const Variable x(0);
  const Variable y(1);
  const Variable old_x(2);
  const Variable old_y(3);

  // On x >= 1, y = 2*x+3, a*x+b*y+c = (a+2*b)*x+3*b+c.
  // The update (x',y') = (x-1,y-2) decreases this by a+2*b.
  // Thus a+2*b > 0 is necessary and sufficient, even with negative a or b.
  C_Polyhedron before(2);
  before.add_constraint(x >= 1);
  before.add_constraint(y == 2*x + 3);
  C_Polyhedron after(4);
  after.add_constraint(x == old_x - 1);
  after.add_constraint(y == old_y - 2);
  NNC_Polyhedron expected(3);
  expected.add_constraint(x + 2*y > 0);
  return check_pr_space(before, after, expected);
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST(test10);
  DO_TEST(test11);
  DO_TEST(test12);
  DO_TEST(test13);
  DO_TEST(test14);
END_MAIN

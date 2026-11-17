/* Test Octagonal_Shape::upper_bound_assign_if_exact().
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
#include "octagonalshapevalueoracle.hh"
#include <cstdint>
#include <sstream>
#include <limits>
#include <type_traits>
#include <initializer_list>
#include <vector>

namespace {

/*!
    @verifies PPL-SPEC-001173
*/
bool
zero_dimensional_exact_hulls_handle_all_degenerate_pairs() {
  TOctagonal_Shape octs_empty(0, EMPTY);
  TOctagonal_Shape octs_universe(0, UNIVERSE);

  // Testing all combinations for 0-dim polyhedra.
  bool ok = true;
  TOctagonal_Shape octs;

  // empty, empty
  octs = octs_empty;
  ok &= octs.upper_bound_assign_if_exact(octs_empty);
  ok &= (octs == octs_empty);
  print_constraints(octs, "*** empty union empty ***");

  // empty, universe
  octs = octs_empty;
  ok &= octs.upper_bound_assign_if_exact(octs_universe);
  ok &= (octs == octs_universe);
  print_constraints(octs, "*** empty union universe ***");

  // universe, empty
  octs = octs_universe;
  ok &= octs.upper_bound_assign_if_exact(octs_empty);
  ok &= (octs == octs_universe);
  print_constraints(octs, "*** universe union empty ***");

  // universe, universe
  octs = octs_universe;
  ok &= octs.upper_bound_assign_if_exact(octs_universe);
  ok &= (octs == octs_universe);
  print_constraints(octs, "*** universe union universe ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
separated_rectangles_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct1(2, UNIVERSE);
  oct1.add_constraint(x >= -2);
  oct1.add_constraint(x <= -1);
  oct1.add_constraint(y >= 0);
  oct1.add_constraint(y <= 2);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 1);
  oct2.add_constraint(x <= 2);
  oct2.add_constraint(y >= 0);
  oct2.add_constraint(y <= 2);

  print_constraints(oct2, "*** oct2 ***");

  TOctagonal_Shape known_result(oct1);

  bool ok = !oct1.upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
touching_rectangles_have_exact_hull() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct1(2, UNIVERSE);
  oct1.add_constraint(x >= -2);
  oct1.add_constraint(x <= 0);
  oct1.add_constraint(y >= 0);
  oct1.add_constraint(y <= 2);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 0);
  oct2.add_constraint(x <= 2);
  oct2.add_constraint(y >= 0);
  oct2.add_constraint(y <= 2);

  print_constraints(oct2, "*** oct2 ***");

  TOctagonal_Shape known_result(2, UNIVERSE);
  known_result.add_constraint(x >= -2);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);

  bool ok = oct1.upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
contained_singleton_has_exact_hull() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct1(2, UNIVERSE);
  oct1.add_constraint(x == 0);
  oct1.add_constraint(y == 0);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 0);
  oct2.add_constraint(x <= 2);
  oct2.add_constraint(y >= -2);
  oct2.add_constraint(y <= 2);

  print_constraints(oct2, "*** oct2 ***");

  TOctagonal_Shape known_result(oct2);

  bool ok = oct1.upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
separated_horizontal_components_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct1(2, UNIVERSE);
  oct1.add_constraint(x >= 0);
  oct1.add_constraint(y == 0);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 0);
  oct2.add_constraint(y >= 2);
  oct2.add_constraint(y <= 4);

  print_constraints(oct2, "*** oct2 ***");

  TOctagonal_Shape known_result(oct1);

  bool ok = !oct1.upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
crossing_lines_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct1(2, UNIVERSE);
  oct1.add_constraint(x == y);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2, UNIVERSE);
  oct2.add_constraint(x == 0);

  print_constraints(oct2, "*** oct2 ***");

  TOctagonal_Shape known_result(oct1);

  bool ok = !oct1.upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
incomparable_halfspaces_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct1(2, UNIVERSE);
  oct1.add_constraint(x >= y);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 0);

  print_constraints(oct2, "*** oct2 ***");

  TOctagonal_Shape known_result(oct1);

  bool ok = !oct1.upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
opposite_difference_halfspaces_cover_universe() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct1(2, UNIVERSE);
  oct1.add_constraint(x >= y);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2, UNIVERSE);
  oct2.add_constraint(x <= y);

  print_constraints(oct2, "*** oct2 ***");

  TOctagonal_Shape known_result(2, UNIVERSE);

  bool ok = oct1.upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
complementary_difference_cuts_restore_exact_hull() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape octs(3, UNIVERSE);
  octs.add_constraint(x >= 0);
  octs.add_constraint(x <= 2);
  octs.add_constraint(y >= 0);
  octs.add_constraint(y <= 4);
  octs.add_constraint(z >= 0);
  octs.add_constraint(z <= 4);
  octs.add_constraint(x - y <= 2);
  octs.add_constraint(z - y <= 2);

  TOctagonal_Shape oct1(octs);
  oct1.add_constraint(z <= 3);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(octs);
  oct2.add_constraint(x - y <= 1);

  TOctagonal_Shape known_result(octs);

  C_Polyhedron ph1(oct1);
  C_Polyhedron ph2(oct2);

  bool exact = ph1.upper_bound_assign_if_exact(ph2);
  nout << "In the c polyhedra domain, upper_bound_assign_if_exact() returns: "
       << exact << std::endl;
  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  bool ok = oct1.upper_bound_assign_if_exact(oct2);

  ok &= (oct1 == octs);

  print_constraints(oct1, "*** oct1.upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
complementary_four_axis_cuts_restore_exact_hull() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  TOctagonal_Shape octs(4, UNIVERSE);
  octs.add_constraint(x - y <= 4);
  octs.add_constraint(z - w <= 4);
  octs.add_constraint(x - w <= 5);
  octs.add_constraint(z <= 0);
  octs.add_constraint(z - y <= 1);
  octs.add_constraint(y + w >= -1);

  TOctagonal_Shape oct1(octs);
  oct1.add_constraint(x - y <= 2);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(octs);
  oct2.add_constraint(z - w <= 2);

  TOctagonal_Shape known_result(octs);

  bool ok = oct1.upper_bound_assign_if_exact(oct2);
  ok &= (oct1 == octs);

  print_constraints(oct1, "*** oct1.upper_bound_assign_if_exact(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
high_dimensional_cubes_have_exact_overlap_hull() {
  //  const dimension_type dim = 200;
  const dimension_type dim = 50;
  Constraint_System cs;
  for (dimension_type i = 1; i < dim; ++i) {
    Variable x(i);
    cs.insert(x >= 0);
    cs.insert(x <= 4);
  }

  Variable x(0);

  TOctagonal_Shape hypercube1(cs);
  hypercube1.add_constraint(x >= 0);
  hypercube1.add_constraint(x <= 4);

  TOctagonal_Shape hypercube2(cs);
  hypercube2.add_constraint(x >= 2);
  hypercube2.add_constraint(x <= 6);

  TOctagonal_Shape known_result(cs);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 6);

  bool ok = hypercube1.upper_bound_assign_if_exact(hypercube2);

  ok &= (hypercube1 == known_result);

  print_constraints(hypercube1, "*** hyp1 ***");
  print_constraints(hypercube2, "*** hyp2 ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
adjacent_integer_pieces_fill_difference_cut() {
  Variable x(0);
  Variable y(1);

  Octagonal_Shape<mpz_class> oct1(2, UNIVERSE);
  oct1.add_constraint(x >= 0);
  oct1.add_constraint(x <= 3);
  oct1.add_constraint(y >= 0);
  oct1.add_constraint(y <= 2);
  oct1.add_constraint(x - y <= 2);

  Octagonal_Shape<mpz_class> oct2(2, UNIVERSE);
  oct2.add_constraint(x >= 3);
  oct2.add_constraint(x <= 6);
  oct2.add_constraint(y >= 0);
  oct2.add_constraint(y <= 2);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpz_class> known_result(2, UNIVERSE);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 6);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);

  bool ok = oct1.integer_upper_bound_assign_if_exact(oct2)
    && (oct1 == known_result);

  print_constraints(oct1,
                    "*** oct1.integer_upper_bound_assign_if_exact(oct2) ***");

  return ok;
}



// The reference union test uses ordinary polyhedra and complements of literal
// facets. It does not reconstruct the signed graph exact-join criterion.
/*!
  @verifies PPL-SPEC-001173
*/
bool
continuous_join_oracle(const Constraint_System& left_cs,
                       const Constraint_System& right_cs,
                       const Constraint_System& hull_cs, bool exact) {
  const C_Polyhedron left(left_cs), right(right_cs), hull(hull_cs);
  C_Polyhedron convex_union(left);
  convex_union.poly_hull_assign(right);
  if (left.is_empty() || right.is_empty() || convex_union != hull)
    return false;

  std::vector<Constraint> outside_left, outside_right;
  for (const Constraint& c : left_cs) {
    const Linear_Expression e(c.expression());
    outside_left.push_back(e < 0);
    if (c.is_equality())
      outside_left.push_back(e > 0);
  }
  for (const Constraint& c : right_cs) {
    const Linear_Expression e(c.expression());
    outside_right.push_back(e < 0);
    if (c.is_equality())
      outside_right.push_back(e > 0);
  }
  bool missing_point = false;
  for (const Constraint& a : outside_left) {
    for (const Constraint& b : outside_right) {
      NNC_Polyhedron missing(hull);
      missing.add_constraint(a);
      missing.add_constraint(b);
      missing_point = !missing.is_empty() || missing_point;
    }
  }
  return exact == !missing_point;
}

/*!
  @verifies PPL-SPEC-001173
*/
bool
check_continuous_join(const char* label, const Constraint_System& left_cs,
                      const Constraint_System& right_cs,
                      const Constraint_System& hull_cs, bool exact) {
  const C_Polyhedron left(left_cs), right(right_cs), hull(hull_cs);
  const bool oracle_ok = continuous_join_oracle(left_cs, right_cs, hull_cs,
                                               exact);
  TOctagonal_Shape forward(left_cs), right_donor(right_cs);
  TOctagonal_Shape reverse(right_cs), left_donor(left_cs);
  // Execute both normal joins before extracting or comparing their bounds.
  const bool forward_exact = forward.upper_bound_assign_if_exact(right_donor);
  const bool reverse_exact = reverse.upper_bound_assign_if_exact(left_donor);
  const bool geometry_ok
    = C_Polyhedron(forward.constraints()) == (exact ? hull : left)
      && C_Polyhedron(reverse.constraints()) == (exact ? hull : right)
      && C_Polyhedron(left_donor.constraints()) == left
      && C_Polyhedron(right_donor.constraints()) == right;
  nout << label << ": exact=" << forward_exact << '/' << reverse_exact
       << ", oracle_ok=" << oracle_ok << ", geometry_ok=" << geometry_ok
       << '\n';
  return oracle_ok && geometry_ok && forward_exact == exact
    && reverse_exact == exact && forward.OK() && reverse.OK()
    && left_donor.OK() && right_donor.OK();
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_diagonal_slabs() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (int sign : {-1, 1}) {
    const Linear_Expression x = sign*A, y = sign*B;
    Constraint_System hull_cs;
    hull_cs.insert(x+y >= -4);
    hull_cs.insert(x+y <= 4);
    hull_cs.insert(x-y >= -2);
    hull_cs.insert(x-y <= 2);
    hull_cs.insert(C >= -2);
    hull_cs.insert(C <= 2);
    Constraint_System left_cs(hull_cs), right_cs(hull_cs);
    left_cs.insert(x+y <= 0);
    right_cs.insert(x+y >= 0);
    // Two adjacent intervals of x+y tile the same diagonal prism.
    ok = check_continuous_join("diagonal slabs", left_cs, right_cs, hull_cs,
                               true) && ok;
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_affine_tied_halfspaces() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (int sign : {-1, 1}) {
    const Linear_Expression x = sign*A, y = sign*B;
    Constraint_System hull_cs;
    hull_cs.insert(x >= -2);
    hull_cs.insert(x <= 2);
    hull_cs.insert(y >= -2);
    hull_cs.insert(y <= 2);
    hull_cs.insert(C-A == 0);
    Constraint_System left_cs(hull_cs), right_cs(hull_cs);
    left_cs.insert(x+y <= 0);
    right_cs.insert(x+y >= 0);
    // The split covers the full frame while C remains tied to A.
    ok = check_continuous_join("affine tied split", left_cs, right_cs,
                               hull_cs, true) && ok;
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_parallel_sheets_leave_middle() {
  const Variable A(0), B(1), C(2);
  Constraint_System hull_cs;
  hull_cs.insert(A+B >= -2);
  hull_cs.insert(A+B <= 2);
  hull_cs.insert(A-B >= -2);
  hull_cs.insert(A-B <= 2);
  hull_cs.insert(C == 1);
  Constraint_System left_cs(hull_cs), right_cs(hull_cs);
  left_cs.insert(A+B == -2);
  right_cs.insert(A+B == 2);
  // (0,0,1) is the midpoint of (-1,-1,1) and (1,1,1), but
  // belongs to neither sheet. Their diagonal hull is not their union.
  return check_continuous_join("separated parallel sheets", left_cs,
                               right_cs, hull_cs, false);
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_corner_triangles_leave_middle() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System frame;
  frame.insert(A >= 0);
  frame.insert(A <= 2);
  frame.insert(B >= 0);
  frame.insert(B <= 2);
  frame.insert(C-A == 0);
  frame.insert(D+B == 2);
  Constraint_System left_cs(frame), right_cs(frame), hull_cs(frame);
  left_cs.insert(A+B <= 1);
  right_cs.insert(A+B >= 3);
  hull_cs.insert(A-B >= -1);
  hull_cs.insert(A-B <= 1);
  // The six corner vertices give this literal hexagonal hull. The
  // middle (1,1,1,1) belongs to it and is outside both triangles.
  return check_continuous_join("affine corner triangles", left_cs,
                               right_cs, hull_cs, false);
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_different_unary_cuts_cover_sum_frame() {
  const Variable A(0), B(1), C(2);
  bool ok = true;
  for (int sign : {-1, 1}) {
    const Linear_Expression x = sign*A, y = sign*B;
    Constraint_System hull_cs;
    hull_cs.insert(x >= -2);
    hull_cs.insert(x <= 2);
    hull_cs.insert(y >= -2);
    hull_cs.insert(y <= 2);
    hull_cs.insert(x+y <= 0);
    hull_cs.insert(C >= -2);
    hull_cs.insert(C <= 2);
    Constraint_System left_cs(hull_cs), right_cs(hull_cs);
    left_cs.insert(x <= 0);
    right_cs.insert(y <= 0);
    // If both omitted cuts were violated, x+y would be positive.
    ok = check_continuous_join("different cuts cover sum frame", left_cs,
                               right_cs, hull_cs, true) && ok;
  }
  return ok;
}


// These frames imply a weighted sum of the two cuts, without imposing a
// finite upper bound on their ordinary sum. Their two halves cover the frame.
/*!
    @verifies PPL-SPEC-001173
*/
bool
weighted_cover_lower_unary() {
  const Variable A(3), B(0), C(2), D(1);
  Constraint_System hull_cs;
  hull_cs.insert(A-D <= 0);
  hull_cs.insert(A+C <= 0);
  hull_cs.insert(B >= 0);
  Constraint_System left_cs(hull_cs), right_cs(hull_cs);
  left_cs.insert(A-B <= 0);
  right_cs.insert(C-D <= 0);
  // 2(A-B)+(C-D) = (A-D)+(A+C)-2B <= 0.
  return check_continuous_join("weighted cover, lower unary", left_cs,
                               right_cs, hull_cs, true);
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
weighted_cover_first_upper_unary() {
  const Variable A(3), B(0), C(2), D(1);
  Constraint_System hull_cs;
  hull_cs.insert(C-B <= 0);
  hull_cs.insert(-B-D <= 0);
  hull_cs.insert(A <= 0);
  Constraint_System left_cs(hull_cs), right_cs(hull_cs);
  left_cs.insert(A-B <= 0);
  right_cs.insert(C-D <= 0);
  // 2(A-B)+(C-D) = (C-B)+(-B-D)+2A <= 0.
  return check_continuous_join("weighted cover, first upper unary", left_cs,
                               right_cs, hull_cs, true);
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
weighted_cover_second_upper_unary() {
  const Variable A(3), B(0), C(2), D(1);
  Constraint_System hull_cs;
  hull_cs.insert(A-D <= 0);
  hull_cs.insert(-B-D <= 0);
  hull_cs.insert(C <= 0);
  Constraint_System left_cs(hull_cs), right_cs(hull_cs);
  left_cs.insert(A-B <= 0);
  right_cs.insert(C-D <= 0);
  // (A-B)+2(C-D) = (A-D)+(-B-D)+2C <= 0.
  return check_continuous_join("weighted cover, second upper unary", left_cs,
                               right_cs, hull_cs, true);
}

// Expected decisions come from the literal cover proofs and midpoint witnesses
// below. Compare the resulting sets independently of the graph representation,
// and check both operand orders without modifying either donor.
/*!
  @verifies PPL-SPEC-001173
*/
bool
check_literal_join(const char* label, const Constraint_System& left_cs,
                   const Constraint_System& right_cs,
                   const Constraint_System& hull_cs, bool exact) {
  const C_Polyhedron left(left_cs), right(right_cs), hull(hull_cs);
  TOctagonal_Shape forward(left_cs), right_donor(right_cs);
  TOctagonal_Shape reverse(right_cs), left_donor(left_cs);
  const bool forward_exact = forward.upper_bound_assign_if_exact(right_donor);
  const bool reverse_exact = reverse.upper_bound_assign_if_exact(left_donor);
  const bool input_ok = C_Polyhedron(left_donor.constraints()) == left
    && C_Polyhedron(right_donor.constraints()) == right;
  const bool geometry_ok
    = C_Polyhedron(forward.constraints()) == (exact ? hull : left)
      && C_Polyhedron(reverse.constraints()) == (exact ? hull : right);
  nout << label << ": exact=" << forward_exact << '/' << reverse_exact
       << ", input_ok=" << input_ok << ", geometry_ok=" << geometry_ok << '\n';
  return input_ok && geometry_ok && forward_exact == exact
    && reverse_exact == exact && forward.OK() && reverse.OK()
    && left_donor.OK() && right_donor.OK();
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_unbounded_sum_cover() {
  const Variable A(1), B(0);
  bool ok = true;
  for (int sign : {-1, 1}) {
    const Linear_Expression a = sign*A, b = sign*B;
    Constraint_System hull;
    hull.insert(a+b <= 3);
    Constraint_System left(hull), right(hull);
    left.insert(a <= 1);
    right.insert(b <= 2);
    // a>1 and b>2 cannot occur in this unbounded sum halfspace.
    ok = check_literal_join("unbounded sum cover", left, right, hull, true)
      && ok;
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_unbounded_sum_gap() {
  const Variable A(1), B(0);
  bool ok = true;
  for (int sign : {-1, 1}) {
    const Linear_Expression a = sign*A, b = sign*B;
    Constraint_System hull;
    hull.insert(a+b <= 4);
    Constraint_System left(hull), right(hull);
    left.insert(a <= 1);
    right.insert(b <= 2);
    // (a,b)=(1,3) and (2,2) are in different operands. Their
    // midpoint (3/2,5/2) violates both cuts.
    ok = check_literal_join("unbounded sum gap", left, right, hull, false)
      && ok;
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_affine_line_cover() {
  const Variable A(2), B(0), C(1);
  Constraint_System hull;
  hull.insert(A+B == 3);
  hull.insert(C-A == -2);
  Constraint_System left(hull), right(hull);
  left.insert(A <= 1);
  right.insert(A >= 1);
  // Opposite rays cover the line (A,B,C)=(t,3-t,t-2),
  // including their common endpoint t=1.
  return check_literal_join("affine line cover", left, right, hull, true);
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_affine_line_gap() {
  const Variable A(2), B(0), C(1);
  Constraint_System hull;
  hull.insert(A+B == 3);
  hull.insert(C-A == -2);
  Constraint_System left(hull), right(hull);
  left.insert(A <= 0);
  right.insert(A >= 2);
  // The line points at t=0 and t=2 have midpoint t=1, outside
  // both rays. The coherent zero cycles must not hide the gap.
  return check_literal_join("affine line gap", left, right, hull, false);
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_reflected_independent_halfspaces() {
  const Variable A(1), B(0);
  bool ok = true;
  for (int sign : {-1, 1}) {
    const Linear_Expression a = sign*A, b = -sign*B;
    Constraint_System hull, left, right;
    hull.set_space_dimension(2);
    left.insert(a <= 1);
    right.insert(b <= 1);
    right.set_space_dimension(2);
    // (a,b)=(1,2) and (2,1) have midpoint (3/2,3/2) outside
    // both halfspaces. Independent reflections permute coherent indices.
    ok = check_literal_join("reflected independent halfspaces", left, right,
                            hull, false) && ok;
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_affine_cycle_containment() {
  const Variable A(2), B(0), C(1);
  Constraint_System hull;
  hull.insert(A+B == 3);
  hull.insert(C-A == -2);
  hull.insert(A >= -2);
  hull.insert(A <= 4);
  Constraint_System left(hull), right(hull);
  left.insert(A >= 0);
  left.insert(A <= 1);
  // Both sets lie on the same affine line; [0,1] is contained
  // in [-2,4] in its independent parameter A.
  return check_literal_join("affine cycle containment", left, right, hull,
                            true);
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_translated_weighted_cover() {
  const Variable A(3), B(0), C(2), D(1);
  Constraint_System hull;
  hull.insert(A-D <= 1);
  hull.insert(A+C <= 3);
  hull.insert(B >= -1);
  Constraint_System left(hull), right(hull);
  left.insert(A-B <= 2);
  right.insert(C-D <= 2);
  // 2(A-B)+(C-D)=(A-D)+(A+C)-2B<=6. If both
  // cuts were violated, the left side would be strictly greater than 6.
  return check_literal_join("translated weighted cover", left, right, hull,
                            true);
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_translated_weighted_gap() {
  const Variable A(3), B(0), C(2), D(1);
  Constraint_System hull;
  hull.insert(A-D <= 1);
  hull.insert(A+C <= 4);
  hull.insert(B >= -1);
  Constraint_System left(hull), right(hull);
  left.insert(A-B <= 2);
  right.insert(C-D <= 2);
  // On (A,B,C,D)=(t,-1,4-t,t-1), left requires t<=1
  // and right t>=3/2. The midpoint of t=1/2 and t=2
  // is t=5/4, outside both operands and inside their convex hull.
  return check_literal_join("translated weighted gap", left, right, hull,
                            false);
}

// These boundary values can exceed the configured Coefficient range.
// Keep their literal halfspaces in the arbitrary-precision test model and
// load exactly representable matrix bounds through the public record format.
// No closure or exact-union algorithm is used to construct the expected set.
namespace Large_Join_Oracle = Octagonal_Shape_Value_Oracle;

/*!
  @verifies PPL-SPEC-001173
*/
template <typename T>
Octagonal_Shape<T>
load_large_join_shape(unsigned dimension,
                      const Large_Join_Oracle::Halfspaces& rows) {
  std::ostringstream record;
  record << "space_dim " << dimension << "\n+ZE -EM -SC\n"
         << dimension << '\n';
  for (unsigned i = 0; i < 2*dimension; ++i) {
    for (unsigned j = 0; j < i + 2 - i%2; ++j) {
      bool finite = false;
      mpq_class bound;
      if (i != j) {
        // Matrix entry (i,j) bounds sj*x[j/2] - si*x[i/2].
        // A unary literal therefore needs its doubled bound.
        std::vector<mpq_class> normal(dimension);
        normal[j/2] += j%2 ? -1 : 1;
        normal[i/2] -= i%2 ? -1 : 1;
        for (const auto& row : rows) {
          for (int scale : {1, 2}) {
            bool matches = true;
            for (unsigned v = 0; v < dimension; ++v) {
              matches = matches && normal[v] == scale*row.a[v];
            }
            const mpq_class candidate = scale*row.b;
            if (matches && (!finite || candidate < bound)) {
              bound = candidate;
              finite = true;
            }
          }
        }
      }
      if (finite) {
        record << bound << ' ';
      }
      else {
        record << "+inf ";
      }
    }
    record << '\n';
  }
  Octagonal_Shape<T> result(dimension);
  std::istringstream input(record.str());
  if (!result.ascii_load(input)) {
    throw std::logic_error(std::string("Unrepresentable large exact-union fixture: ")
                           + typeid(T).name());
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001173
*/
template <typename T>
bool
check_large_literal_join(const char* label, unsigned dimension,
                         const Large_Join_Oracle::Halfspaces& left,
                         const Large_Join_Oracle::Halfspaces& right,
                         const Large_Join_Oracle::Halfspaces& hull,
                         bool exact) {
  bool ok = true;
  for (bool reverse : {false, true}) {
    const auto& before_x = reverse ? right : left;
    const auto& before_y = reverse ? left : right;
    auto x = load_large_join_shape<T>(dimension, before_x);
    auto y = load_large_join_shape<T>(dimension, before_y);
    const bool exact_inputs = Large_Join_Oracle::matches(x, dimension, before_x)
      && Large_Join_Oracle::matches(y, dimension, before_y);
    const bool accepted = x.upper_bound_assign_if_exact(y);
    const bool preserved = Large_Join_Oracle::matches(y, dimension, before_y);
    const bool result_ok = Large_Join_Oracle::matches(x, dimension,
                                                    exact ? hull : before_x);
    nout << label << ", type=" << typeid(T).name() << ", reverse=" << reverse
         << ": exact=" << accepted << ", inputs_ok=" << exact_inputs
         << ", source_ok=" << preserved << ", result_ok=" << result_ok << '\n';
    ok = exact_inputs && accepted == exact && preserved && result_ok && ok;
  }
  return ok;
}

// Each literal is an exactly represented input bound. Opposite
// operand points have a midpoint outside both sets, so their union is
// nonconvex independently of the implementation's closure and join.
/*!
  @verifies PPL-SPEC-001173
*/
template <typename T>
bool
join_bound_overflow_for(bool capped) {
  unsigned exponent;
  if constexpr (std::numeric_limits<T>::is_bounded) {
    if constexpr (std::numeric_limits<T>::is_integer) {
      exponent = std::numeric_limits<T>::digits - 1;
    }
    else {
      exponent = std::numeric_limits<T>::max_exponent - 1;
    }
  }
  else {
    exponent = 1023;
  }
  --exponent;
  mpz_class h = 1;
  mpz_mul_2exp(h.get_mpz_t(), h.get_mpz_t(), exponent);
  const mpz_class low = 3*h/4, high = 3*h/2, middle = 9*h/8;
  const bool witness = low <= h && high > h && middle > h
    && 2*middle == low + high && middle <= high;
  bool ok = witness;
  for (int sign : {-1, 1}) {
    Large_Join_Oracle::Halfspaces left = {{{sign, 0}, mpq_class(h), false}};
    Large_Join_Oracle::Halfspaces right = {{{0, sign}, mpq_class(h), false}};
    if (capped) {
      left.push_back({{0, sign}, mpq_class(high), false});
      right.push_back({{sign, 0}, mpq_class(high), false});
    }
    const std::vector<mpq_class> first
      = {sign*mpq_class(low), sign*mpq_class(high)};
    const std::vector<mpq_class> second
      = {sign*mpq_class(high), sign*mpq_class(low)};
    const std::vector<mpq_class> midpoint
      = {sign*mpq_class(middle), sign*mpq_class(middle)};
    const bool midpoint_witness = Large_Join_Oracle::member(left, first)
      && Large_Join_Oracle::member(right, second)
      && !Large_Join_Oracle::member(left, midpoint)
      && !Large_Join_Oracle::member(right, midpoint);
    ok = check_large_literal_join<T>(capped ? "finite rhs overflow"
                                           : "unbounded rhs overflow",
                                     2, left, right, {}, false)
      && midpoint_witness && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001173
*/
bool
join_bound_overflow(bool capped) {
  bool ok = true;
  ok = join_bound_overflow_for<OCTAGONAL_SHAPE_INSTANCE>(capped) && ok;
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, mpq_class>::value) {
    ok = join_bound_overflow_for<mpq_class>(capped) && ok;
  }
#if PPL_SUPPORTED_FLOAT
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, float>::value) {
    ok = join_bound_overflow_for<float>(capped) && ok;
  }
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, double>::value) {
    ok = join_bound_overflow_for<double>(capped) && ok;
  }
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, long double>::value) {
    ok = join_bound_overflow_for<long double>(capped) && ok;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, int>::value) {
    ok = join_bound_overflow_for<int>(capped) && ok;
  }
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, long long>::value) {
    ok = join_bound_overflow_for<long long>(capped) && ok;
  }
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, std::int8_t>::value) {
    ok = join_bound_overflow_for<std::int8_t>(capped) && ok;
  }
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, mpz_class>::value) {
    ok = join_bound_overflow_for<mpz_class>(capped) && ok;
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_unbounded_rhs_overflow() {
  return join_bound_overflow(false);
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_finite_rhs_overflow() {
  return join_bound_overflow(true);
}

/*!
  @verifies PPL-SPEC-001173
*/
template <typename T>
bool
join_finite_rounding_gap_for() {
  if constexpr (std::numeric_limits<T>::is_integer) {
    return true;
  }
  const unsigned precision = std::numeric_limits<T>::is_bounded
    ? std::numeric_limits<T>::digits : 53;
  mpz_class c = 1, denominator = 1;
  mpz_mul_2exp(c.get_mpz_t(), c.get_mpz_t(), precision);
  mpz_mul_2exp(denominator.get_mpz_t(), denominator.get_mpz_t(), precision - 2);
  const mpz_class a = c - 1, b = 13*(denominator/4), d = b + 1;
  const bool witness = a < c && b < d;
  const mpq_class upper_b = mpq_class(b)/denominator;
  const mpq_class upper_d = mpq_class(d)/denominator;
  const Large_Join_Oracle::Halfspaces left = {
    {{1, 0}, mpq_class(a), false}, {{0, 1}, upper_d, false}
  };
  const Large_Join_Oracle::Halfspaces right = {
    {{1, 0}, mpq_class(c), false}, {{0, 1}, upper_b, false}
  };
  // The opposite rectangle corners belong to the respective operands;
  // their exact midpoint lies outside both, even across adjacent floats.
  const std::vector<mpq_class> first = {mpq_class(a), upper_d};
  const std::vector<mpq_class> second = {mpq_class(c), upper_b};
  const std::vector<mpq_class> midpoint
    = {(mpq_class(a)+c)/2, (upper_d+upper_b)/2};
  const bool midpoint_witness = Large_Join_Oracle::member(left, first)
    && Large_Join_Oracle::member(right, second)
    && !Large_Join_Oracle::member(left, midpoint)
    && !Large_Join_Oracle::member(right, midpoint);
  return check_large_literal_join<T>("finite rounding gap", 2, left, right,
                                     {}, false)
    && witness && midpoint_witness;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_finite_rounding_gap() {
  bool ok = true;
  if constexpr (!std::numeric_limits<OCTAGONAL_SHAPE_INSTANCE>::is_integer) {
    ok = join_finite_rounding_gap_for<OCTAGONAL_SHAPE_INSTANCE>() && ok;
  }
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, mpq_class>::value) {
    ok = join_finite_rounding_gap_for<mpq_class>() && ok;
  }
#if PPL_SUPPORTED_FLOAT
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, float>::value) {
    ok = join_finite_rounding_gap_for<float>() && ok;
  }
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, double>::value) {
    ok = join_finite_rounding_gap_for<double>() && ok;
  }
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, long double>::value) {
    ok = join_finite_rounding_gap_for<long double>() && ok;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  @verifies PPL-SPEC-001173
*/
template <typename T>
bool
join_large_difference_cover_for(bool overflow) {
  unsigned exponent;
  if constexpr (std::numeric_limits<T>::is_bounded) {
    if constexpr (std::numeric_limits<T>::is_integer) {
      exponent = std::numeric_limits<T>::digits - (overflow ? 1 : 2);
    }
    else {
      exponent = overflow ? std::numeric_limits<T>::max_exponent - 1
        : std::numeric_limits<T>::digits;
    }
  }
  else {
    exponent = overflow ? 1023 : 53;
  }
  if (overflow) {
    --exponent;
  }
  mpz_class c = 1;
  mpz_mul_2exp(c.get_mpz_t(), c.get_mpz_t(), exponent);
  const mpz_class a = overflow ? c : mpz_class(c - 1);
  const mpz_class b = overflow ? c : mpz_class(2);
  const mpz_class d = overflow ? c : mpz_class(1);
  const Large_Join_Oracle::Halfspaces hull = {
    {{0, 0, 1}, mpq_class(c), false}, {{1, -1, 0}, mpq_class(d), false}
  };
  auto left = hull, right = hull;
  left.push_back({{1, 0, 0}, mpq_class(a), false});
  right.push_back({{0, -1, 1}, mpq_class(b), false});
  // a+b=c+d. Violating both cuts would imply
  // C > B+b >= A-d+b > a-d+b = c, contradicting the hull.
  // Check this cover independently by rational elimination too.
  auto omitted = hull;
  omitted.push_back({{-1, 0, 0}, mpq_class(-a), true});
  omitted.push_back({{0, 1, -1}, mpq_class(-b), true});
  return check_large_literal_join<T>(overflow ? "large equal-sum cover"
                                            : "finite equal-sum cover",
                                     3, left, right, hull, true)
    && a+b == c+d && Large_Join_Oracle::empty(3, omitted);
}

/*!
  @verifies PPL-SPEC-001173
*/
bool
join_large_difference_cover(bool overflow) {
  bool ok = true;
  ok = join_large_difference_cover_for<OCTAGONAL_SHAPE_INSTANCE>(overflow) && ok;
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, mpq_class>::value) {
    ok = join_large_difference_cover_for<mpq_class>(overflow) && ok;
  }
#if PPL_SUPPORTED_FLOAT
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, float>::value) {
    ok = join_large_difference_cover_for<float>(overflow) && ok;
  }
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, double>::value) {
    ok = join_large_difference_cover_for<double>(overflow) && ok;
  }
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, long double>::value) {
    ok = join_large_difference_cover_for<long double>(overflow) && ok;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, int>::value) {
    ok = join_large_difference_cover_for<int>(overflow) && ok;
  }
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, long long>::value) {
    ok = join_large_difference_cover_for<long long>(overflow) && ok;
  }
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, std::int8_t>::value) {
    ok = join_large_difference_cover_for<std::int8_t>(overflow) && ok;
  }
  if constexpr (!std::is_same<OCTAGONAL_SHAPE_INSTANCE, mpz_class>::value) {
    ok = join_large_difference_cover_for<mpz_class>(overflow) && ok;
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_large_equal_sum_cover() {
  return join_large_difference_cover(true);
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_finite_equal_sum_cover() {
  return join_large_difference_cover(false);
}

// Dimension compatibility is checked even for zero-dimensional and empty sets.
/*!
    @verifies PPL-SPEC-001173
*/
bool
join_dimension_error_preserves_sets() {
  for (dimension_type left_dim : {0U, 1U, 3U}) {
    for (dimension_type right_dim : {0U, 1U, 3U}) {
      if (left_dim == right_dim) continue;
      for (Degenerate_Element left_kind : {EMPTY, UNIVERSE}) {
        for (Degenerate_Element right_kind : {EMPTY, UNIVERSE}) {
          TOctagonal_Shape left(left_dim, left_kind), right(right_dim, right_kind);
          const TOctagonal_Shape saved_left(left), saved_right(right);
          bool caught = false;
          try { (void)left.upper_bound_assign_if_exact(right); }
          catch (const std::invalid_argument&) { caught = true; }
          if (!caught || left.space_dimension() != left_dim
              || right.space_dimension() != right_dim
              || left != saved_left || right != saved_right
              || !left.OK() || !right.OK())
            return false;
        }
      }
    }
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_positive_dimensional_empty_identity() {
  const Variable A(0), B(1), C(2);
  Constraint_System frame;
  frame.insert(A >= 0); frame.insert(A <= 2);
  frame.insert(B >= 0); frame.insert(B <= 2);
  frame.insert(C+A == 1);
  const C_Polyhedron expected(frame);
  for (bool pending : {false, true}) {
    TOctagonal_Shape empty(3, pending ? UNIVERSE : EMPTY);
    if (pending) {
      // Summing the three constraints gives 0<=-1: an empty negative cycle.
      empty.add_constraint(A-B <= 0); empty.add_constraint(B-C <= 0);
      empty.add_constraint(C-A <= -1);
    }
    for (bool reverse : {false, true}) {
      const TOctagonal_Shape nonempty(frame);
      TOctagonal_Shape receiver(reverse ? nonempty : empty);
      const TOctagonal_Shape donor(reverse ? empty : nonempty), saved_donor(donor);
      if (!receiver.upper_bound_assign_if_exact(donor) || !receiver.OK()
          || receiver.space_dimension() != 3 || C_Polyhedron(receiver) != expected
          || donor != saved_donor || !donor.OK())
        return false;
    }
    TOctagonal_Shape both_empty(empty);
    if (!both_empty.upper_bound_assign_if_exact(empty) || !both_empty.OK()
        || both_empty.space_dimension() != 3 || !C_Polyhedron(both_empty).is_empty())
      return false;
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_self_alias_preserves_set() {
  const Variable A(0), B(1), C(2);
  for (unsigned kind = 0; kind != 4; ++kind) {
    TOctagonal_Shape shape(3, kind == 0 ? EMPTY : UNIVERSE);
    C_Polyhedron expected(3, kind == 0 ? EMPTY : UNIVERSE);
    Constraint_System cs;
    if (kind == 2) {
      cs.insert(A >= -1); cs.insert(A <= 2);
      cs.insert(B >= 0); cs.insert(B <= 1); cs.insert(C+A == 1);
    }
    else if (kind == 3) {
      cs.insert(A-B <= 0); cs.insert(B-C <= 0); cs.insert(C-A <= -1);
    }
    shape.add_constraints(cs); expected.add_constraints(cs);
    // Do not observe native closure before executing the aliased operation.
    if (!shape.upper_bound_assign_if_exact(shape) || !shape.OK()
        || shape.space_dimension() != 3 || C_Polyhedron(shape) != expected
        || !shape.upper_bound_assign_if_exact(shape))
      return false;
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001173
*/
bool
join_failed_gap_then_exact_recovery() {
  const Variable A(0), B(1), C(2);
  Constraint_System frame;
  frame.insert(B >= 0); frame.insert(B <= 2); frame.insert(C+A == 1);
  Constraint_System left_cs(frame), right_cs(frame), bridge_cs(frame), hull_cs(frame);
  left_cs.insert(A >= -2); left_cs.insert(A <= -1);
  right_cs.insert(A >= 1); right_cs.insert(A <= 2);
  bridge_cs.insert(A >= -1); bridge_cs.insert(A <= 1);
  hull_cs.insert(A >= -2); hull_cs.insert(A <= 2);
  TOctagonal_Shape left(left_cs);
  const TOctagonal_Shape right(right_cs), bridge(bridge_cs);
  const C_Polyhedron original(left_cs), right_expected(right_cs), hull(hull_cs);
  // A=0 lies between the two disjoint intervals, proving the first union
  // is not convex. The bridge then covers [-2,1], and right completes [-2,2].
  if (left.upper_bound_assign_if_exact(right) || C_Polyhedron(left) != original
      || C_Polyhedron(right) != right_expected || !left.OK() || !right.OK())
    return false;
  if (!left.upper_bound_assign_if_exact(bridge)
      || !left.upper_bound_assign_if_exact(right))
    return false;
  return left.OK() && C_Polyhedron(left) == hull
    && C_Polyhedron(right) == right_expected
    && C_Polyhedron(bridge) == C_Polyhedron(bridge_cs);
}


/*! @verifies PPL-SPEC-001173 Checks gaps and touching pieces whose
    distinguishing facets cross packed-word boundaries. */
bool
exact_join_checks_high_coordinate_facets_and_cycles() {
  for (dimension_type dim : {33U, 65U}) {
    const Variable last(dim - 1), previous(dim - 2);
    for (bool tied : {false, true}) {
      TOctagonal_Shape frame(dim, UNIVERSE);
      for (dimension_type i = 0; i < dim; ++i) {
        frame.add_constraint(Variable(i) >= 0);
        frame.add_constraint(Variable(i) <= 4);
      }
      if (tied) {
        frame.add_constraint(previous == last);
      }
      TOctagonal_Shape left(frame), right(frame);
      left.add_constraint(last <= 1);
      right.add_constraint(last >= 3);
      const TOctagonal_Shape saved_left(left), saved_right(right);
      if (left.upper_bound_assign_if_exact(right)
          || left != saved_left || right != saved_right) {
        return false;
      }
      left = frame;
      right = frame;
      left.add_constraint(last <= 2);
      right.add_constraint(last >= 2);
      const TOctagonal_Shape saved_touching_right(right);
      if (!left.upper_bound_assign_if_exact(right) || left != frame
          || right != saved_touching_right || !left.OK() || !right.OK()) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(exact_join_checks_high_coordinate_facets_and_cycles);
  DO_TEST(zero_dimensional_exact_hulls_handle_all_degenerate_pairs);
  DO_TEST(separated_rectangles_reject_exact_hull);
  DO_TEST(touching_rectangles_have_exact_hull);
  DO_TEST(contained_singleton_has_exact_hull);
  DO_TEST(separated_horizontal_components_reject_exact_hull);
  DO_TEST(crossing_lines_reject_exact_hull);
  DO_TEST(incomparable_halfspaces_reject_exact_hull);
  DO_TEST(opposite_difference_halfspaces_cover_universe);
  DO_TEST(complementary_difference_cuts_restore_exact_hull);
  DO_TEST(complementary_four_axis_cuts_restore_exact_hull);
  DO_TEST(high_dimensional_cubes_have_exact_overlap_hull);
  DO_TEST(adjacent_integer_pieces_fill_difference_cut);
  DO_TEST(join_diagonal_slabs);
  DO_TEST(join_affine_tied_halfspaces);
  DO_TEST(join_parallel_sheets_leave_middle);
  DO_TEST(join_corner_triangles_leave_middle);
  DO_TEST(join_different_unary_cuts_cover_sum_frame);
  DO_TEST(weighted_cover_lower_unary);
  DO_TEST(weighted_cover_first_upper_unary);
  DO_TEST(weighted_cover_second_upper_unary);
  DO_TEST(join_unbounded_sum_cover);
  DO_TEST(join_unbounded_sum_gap);
  DO_TEST(join_affine_line_cover);
  DO_TEST(join_affine_line_gap);
  DO_TEST(join_reflected_independent_halfspaces);
  DO_TEST(join_affine_cycle_containment);
  DO_TEST(join_translated_weighted_cover);
  DO_TEST(join_translated_weighted_gap);
  DO_TEST(join_unbounded_rhs_overflow);
  DO_TEST(join_finite_rhs_overflow);
  DO_TEST(join_finite_rounding_gap);
  DO_TEST(join_large_equal_sum_cover);
  DO_TEST(join_finite_equal_sum_cover);
  DO_TEST(join_dimension_error_preserves_sets);
  DO_TEST(join_positive_dimensional_empty_identity);
  DO_TEST(join_self_alias_preserves_set);
  DO_TEST(join_failed_gap_then_exact_recovery);
END_MAIN

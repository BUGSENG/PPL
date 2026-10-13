/* Test Octagonal_Shape::upper_bound_assign_if_exact().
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
#include <initializer_list>
#include <vector>

namespace {

bool
test01() {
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

bool
test02() {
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

bool
test03() {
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

bool
test04() {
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

bool
test05() {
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

bool
test06() {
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

bool
test07() {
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

bool
test08() {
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

bool
test09() {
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

bool
test10() {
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

bool
test11() {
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

bool
test12() {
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
END_MAIN

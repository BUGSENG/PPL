/* Test BD_Shape::upper_bound_assign_if_exact().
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
  TBD_Shape bds_empty(0, EMPTY);
  TBD_Shape bds_universe(0, UNIVERSE);

  // Testing all combinations for 0-dim polyhedra.
  bool ok = true;
  TBD_Shape bds;

  // empty, empty
  bds = bds_empty;
  ok &= bds.upper_bound_assign_if_exact(bds_empty);
  ok &= (bds == bds_empty);
  print_constraints(bds, "*** empty union empty ***");

  // empty, universe
  bds = bds_empty;
  ok &= bds.upper_bound_assign_if_exact(bds_universe);
  ok &= (bds == bds_universe);
  print_constraints(bds, "*** empty union universe ***");

  // universe, empty
  bds = bds_universe;
  ok &= bds.upper_bound_assign_if_exact(bds_empty);
  ok &= (bds == bds_universe);
  print_constraints(bds, "*** universe union empty ***");

  // universe, universe
  bds = bds_universe;
  ok &= bds.upper_bound_assign_if_exact(bds_universe);
  ok &= (bds == bds_universe);
  print_constraints(bds, "*** universe union universe ***");

  return ok;
}

bool
test02() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2, UNIVERSE);
  bds1.add_constraint(x >= -2);
  bds1.add_constraint(x <= -1);
  bds1.add_constraint(y >= 0);
  bds1.add_constraint(y <= 2);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(2, UNIVERSE);
  bds2.add_constraint(x >= 1);
  bds2.add_constraint(x <= 2);
  bds2.add_constraint(y >= 0);
  bds2.add_constraint(y <= 2);

  print_constraints(bds2, "*** bds2 ***");

  TBD_Shape known_result(bds1);

  bool ok = !bds1.upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1, "*** bds1.upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

bool
test03() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2, UNIVERSE);
  bds1.add_constraint(x >= -2);
  bds1.add_constraint(x <= 0);
  bds1.add_constraint(y >= 0);
  bds1.add_constraint(y <= 2);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(2, UNIVERSE);
  bds2.add_constraint(x >= 0);
  bds2.add_constraint(x <= 2);
  bds2.add_constraint(y >= 0);
  bds2.add_constraint(y <= 2);

  print_constraints(bds2, "*** bds2 ***");

  TBD_Shape known_result(2, UNIVERSE);
  known_result.add_constraint(x >= -2);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);

  bool ok = bds1.upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1, "*** bds1.upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

bool
test04() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2, UNIVERSE);
  bds1.add_constraint(x == 0);
  bds1.add_constraint(y == 0);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(2, UNIVERSE);
  bds2.add_constraint(x >= 0);
  bds2.add_constraint(x <= 2);
  bds2.add_constraint(y >= -2);
  bds2.add_constraint(y <= 2);

  print_constraints(bds2, "*** bds2 ***");

  TBD_Shape known_result(bds2);

  bool ok = bds1.upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1, "*** bds1.upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

bool
test05() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2, UNIVERSE);
  bds1.add_constraint(x >= 0);
  bds1.add_constraint(y == 0);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(2, UNIVERSE);
  bds2.add_constraint(x >= 0);
  bds2.add_constraint(y >= 2);
  bds2.add_constraint(y <= 4);

  print_constraints(bds2, "*** bds2 ***");

  TBD_Shape known_result(bds1);

  bool ok = !bds1.upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1, "*** bds1.upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

bool
test06() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2, UNIVERSE);
  bds1.add_constraint(x == y);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(2, UNIVERSE);
  bds2.add_constraint(x == 0);

  print_constraints(bds2, "*** bds2 ***");

  TBD_Shape known_result(bds1);

  bool ok = !bds1.upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1, "*** bds1.upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

bool
test07() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2, UNIVERSE);
  bds1.add_constraint(x >= y);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(2, UNIVERSE);
  bds2.add_constraint(x >= 0);

  print_constraints(bds2, "*** bds2 ***");

  TBD_Shape known_result(bds1);

  bool ok = !bds1.upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1, "*** bds1.upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

bool
test08() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2, UNIVERSE);
  bds1.add_constraint(x >= y);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(2, UNIVERSE);
  bds2.add_constraint(x <= y);

  print_constraints(bds2, "*** bds2 ***");

  TBD_Shape known_result(2, UNIVERSE);

  bool ok = bds1.upper_bound_assign_if_exact(bds2);
  ok &= (bds1 == known_result);

  print_constraints(bds1, "*** bds1.upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

bool
test09() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3, UNIVERSE);
  bds.add_constraint(x >= 0);
  bds.add_constraint(x <= 2);
  bds.add_constraint(y >= 0);
  bds.add_constraint(y <= 4);
  bds.add_constraint(z >= 0);
  bds.add_constraint(z <= 4);
  bds.add_constraint(x - y <= 2);
  bds.add_constraint(z - y <= 2);

  TBD_Shape bds1(bds);
  bds1.add_constraint(z <= 3);

  print_constraints(bds1, "*** bds1 ***");

  TBD_Shape bds2(bds);
  bds2.add_constraint(x - y <= 1);

  bool ok = bds1.upper_bound_assign_if_exact(bds2);

  ok &= (bds1 == bds);

  print_constraints(bds1, "*** bds1.upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

bool
test10() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2, UNIVERSE);
  bds1.add_constraint(x >= 0);
  bds1.add_constraint(x <= 3);
  bds1.add_constraint(y >= 0);
  bds1.add_constraint(y <= 2);
  bds1.add_constraint(x - y <= 2);

  TBD_Shape bds2(2, UNIVERSE);
  bds2.add_constraint(x >= 3);
  bds2.add_constraint(x <= 6);
  bds2.add_constraint(y >= 0);
  bds2.add_constraint(y <= 2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  TBD_Shape known_result(bds1);

  bool ok = !bds1.upper_bound_assign_if_exact(bds2);

  ok &= (bds1 == known_result);

  print_constraints(bds1, "*** bds1.upper_bound_assign_if_exact(bds2) ***");

  return ok;
}

bool
test11() {
  // const dimension_type dim = 500;
  const dimension_type dim = 50;
  Constraint_System cs;
  for (dimension_type i = 1; i < dim; ++i) {
    Variable x(i);
    cs.insert(x >= 0);
    cs.insert(x <= 4);
  }

  Variable x(0);

  TBD_Shape hypercube1(cs);
  hypercube1.add_constraint(x >= 0);
  hypercube1.add_constraint(x <= 4);

  TBD_Shape hypercube2(cs);
  hypercube2.add_constraint(x >= 2);
  hypercube2.add_constraint(x <= 6);

  TBD_Shape known_result(cs);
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
  typedef TBD_Shape::coefficient_type N;
  if (std::numeric_limits<N>::is_exact)
    return true;
  const Variable A(0), B(1), C(2), D(3);
  Coefficient denominator = 1;
  denominator <<= std::numeric_limits<N>::digits + 2;
  TBD_Shape empty(4);
  empty.add_constraint(B-A == 1);
  empty.add_constraint(C-A == 1);
  empty.add_constraint(D-A == 1);
  empty.add_constraint(denominator*(B-C) <= -1);
  empty.remove_space_dimensions(Variables_Set(A));
  if (!C_Polyhedron(empty).is_empty())
    return false;
  TBD_Shape nonempty(3);
  nonempty.add_constraint(Variable(0) >= 0);
  nonempty.add_constraint(Variable(0) <= 1);
  nonempty.add_constraint(Variable(1)-Variable(2) == 2);
  const C_Polyhedron expected(nonempty);
  // Exact reduction may discover emptiness only after the initial native
  // closure checks. Exercise each operand, and then both operands empty.
  for (bool reverse : {false, true}) {
    TBD_Shape x(reverse ? nonempty : empty);
    const TBD_Shape y(reverse ? empty : nonempty);
    if (!x.upper_bound_assign_if_exact(y) || !x.OK()
        || C_Polyhedron(x) != expected)
      return false;
  }
  TBD_Shape both(empty);
  return both.upper_bound_assign_if_exact(empty) && both.OK()
    && C_Polyhedron(both).is_empty();
}

// Expected decisions come from the literal cover proofs and midpoint witnesses
// below. Compare the resulting sets independently of the graph representation,
// and check both operand orders without modifying either donor.
bool
check_literal_join(const char* label, const Constraint_System& left_cs,
                   const Constraint_System& right_cs,
                   const Constraint_System& hull_cs, bool exact) {
  const C_Polyhedron left(left_cs), right(right_cs), hull(hull_cs);
  TBD_Shape forward(left_cs), right_donor(right_cs);
  TBD_Shape reverse(right_cs), left_donor(left_cs);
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
join_difference_cycle_cover() {
  const Variable A(2), B(0), C(1);
  Constraint_System hull;
  hull.insert(A-B >= -2);
  hull.insert(A-B <= 2);
  hull.insert(C-A == 3);
  Constraint_System left(hull), right(hull);
  left.insert(A-B <= 0);
  right.insert(A-B >= 0);
  // Every value of A-B is on one side of zero. The common translated
  // equality creates a zero cycle, while simultaneous translation stays free.
  return check_literal_join("difference cycle cover", left, right, hull, true);
}

bool
join_difference_cycle_gap() {
  const Variable A(2), B(0), C(1);
  Constraint_System hull;
  hull.insert(A-B >= -2);
  hull.insert(A-B <= 2);
  hull.insert(C-A == 3);
  Constraint_System left(hull), right(hull);
  left.insert(A-B == -2);
  right.insert(A-B == 2);
  // (A,B,C)=(-2,0,1) and (2,0,5) have midpoint (0,0,3),
  // which satisfies the shared equality but belongs to neither sheet.
  return check_literal_join("difference cycle gap", left, right, hull, false);
}

bool
join_chain_cover() {
  const Variable A(2), B(0), C(1);
  bool ok = true;
  for (int sign : {-1, 1}) {
    const Linear_Expression a = sign*A, b = sign*B, c = sign*C;
    Constraint_System hull;
    hull.insert(a-c <= 4);
    Constraint_System left(hull), right(hull);
    left.insert(a-b <= 1);
    right.insert(b-c <= 3);
    // Violating both cuts would give a-c=(a-b)+(b-c)>4.
    ok = check_literal_join("translated chain cover", left, right, hull, true)
      && ok;
  }
  return ok;
}

bool
join_chain_gap() {
  const Variable A(2), B(0), C(1);
  bool ok = true;
  for (int sign : {-1, 1}) {
    const Linear_Expression a = sign*A, b = sign*B, c = sign*C;
    Constraint_System hull;
    hull.insert(a-c <= 5);
    Constraint_System left(hull), right(hull);
    left.insert(a-b <= 1);
    right.insert(b-c <= 3);
    // In (a,b,c) coordinates, (5,4,0) is in left and (5,3,0)
    // in right. Their midpoint (5,7/2,0) violates both cuts.
    ok = check_literal_join("translated chain gap", left, right, hull, false)
      && ok;
  }
  return ok;
}

bool
join_unary_cover() {
  const Variable A(1), B(0);
  bool ok = true;
  for (int sign : {-1, 1}) {
    const Linear_Expression a = sign*A, b = sign*B;
    Constraint_System hull;
    hull.insert(a-b <= 2);
    Constraint_System left(hull), right(hull);
    left.insert(a <= 1);
    right.insert(b >= -1);
    // a>1 and b<-1 would contradict a-b<=2. This uses the
    // distinguished zero vertex in the two selected unary cuts.
    ok = check_literal_join("unary cover", left, right, hull, true) && ok;
  }
  return ok;
}

bool
join_unary_gap() {
  const Variable A(1), B(0);
  bool ok = true;
  for (int sign : {-1, 1}) {
    const Linear_Expression a = sign*A, b = sign*B;
    Constraint_System hull;
    hull.insert(a-b <= 3);
    Constraint_System left(hull), right(hull);
    left.insert(a <= 1);
    right.insert(b >= -1);
    // (a,b)=(1,-2) and (2,-1) are in different operands. Their
    // midpoint (3/2,-3/2) is in neither, despite satisfying a-b<=3.
    ok = check_literal_join("unary gap", left, right, hull, false) && ok;
  }
  return ok;
}

bool
join_independent_halfspaces() {
  const Variable A(0), B(1);
  bool ok = true;
  for (int sign : {-1, 1}) {
    const Linear_Expression a = sign*A, b = sign*B;
    Constraint_System hull, left, right;
    hull.set_space_dimension(2);
    left.insert(a <= 1);
    left.set_space_dimension(2);
    right.insert(b <= 1);
    // (a,b)=(1,2) and (2,1) have midpoint (3/2,3/2) outside
    // both halfspaces. Their domain join is the universe, not their union.
    ok = check_literal_join("independent halfspaces", left, right, hull, false)
      && ok;
  }
  return ok;
}

bool
join_containment_with_shared_cycle() {
  const Variable A(2), B(0), C(1);
  Constraint_System hull;
  hull.insert(A-B >= -3);
  hull.insert(A-B <= 5);
  hull.insert(C-A == 2);
  Constraint_System left(hull), right(hull);
  left.insert(A-B >= -1);
  left.insert(A-B <= 2);
  // Containment holds on the quotient by the common zero cycle.
  return check_literal_join("contained cycle interval", left, right, hull,
                            true);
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
  DO_TEST(join_difference_cycle_cover);
  DO_TEST(join_difference_cycle_gap);
  DO_TEST(join_chain_cover);
  DO_TEST(join_chain_gap);
  DO_TEST(join_unary_cover);
  DO_TEST(join_unary_gap);
  DO_TEST(join_independent_halfspaces);
  DO_TEST(join_containment_with_shared_cycle);
END_MAIN

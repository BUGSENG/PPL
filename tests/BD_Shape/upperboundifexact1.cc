/* Test BD_Shape::upper_bound_assign_if_exact().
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
#include <algorithm>
#include <array>
#include <limits>
#include <type_traits>
#include <initializer_list>

namespace {

// Bounded global coefficients use representable controls, with headroom for
// the exact-polyhedron oracle. Keep combined scales small in wider bounded
// builds too; GMP retains the native precision/overflow cases.
/*!
  @verifies PPL-SPEC-001098
*/
int
fixture_exponent(int exponent, int spare_bits = 5) {
  if (std::numeric_limits<Coefficient>::is_bounded)
    return std::min(exponent,
                    std::min(3, std::numeric_limits<Coefficient>::digits
                                - spare_bits));
  return exponent;
}

/*! @verifies PPL-SPEC-001098 */
bool
zero_dimensional_exact_hulls_handle_all_degenerate_pairs() {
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

/*! @verifies PPL-SPEC-001098 */
bool
separated_rectangles_reject_exact_hull() {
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

/*! @verifies PPL-SPEC-001098 */
bool
touching_rectangles_have_exact_hull() {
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

/*! @verifies PPL-SPEC-001098 */
bool
contained_singleton_has_exact_hull() {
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

/*! @verifies PPL-SPEC-001098 */
bool
separated_horizontal_components_reject_exact_hull() {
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

/*! @verifies PPL-SPEC-001098 */
bool
crossing_lines_reject_exact_hull() {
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

/*! @verifies PPL-SPEC-001098 */
bool
incomparable_halfspaces_reject_exact_hull() {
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

/*! @verifies PPL-SPEC-001098 */
bool
opposite_difference_halfspaces_cover_universe() {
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

/*! @verifies PPL-SPEC-001098 */
bool
complementary_difference_cuts_restore_exact_hull() {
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

/*! @verifies PPL-SPEC-001098 */
bool
adjacent_real_pieces_leave_difference_gap() {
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

/*! @verifies PPL-SPEC-001098 */
bool
high_dimensional_cubes_have_exact_overlap_hull() {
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


/*! @verifies PPL-SPEC-001098 */
bool
exact_hull_discovers_projected_rounded_emptiness() {
  typedef TBD_Shape::coefficient_type N;
  if (std::numeric_limits<N>::is_exact)
    return true;
  const Variable A(0), B(1), C(2), D(3);
  Coefficient denominator = 1;
  mul_2exp_assign(denominator, denominator,
                  fixture_exponent(std::numeric_limits<N>::digits + 2));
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
/*! @verifies PPL-SPEC-001098 */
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

/*!
  @verifies PPL-SPEC-001098
*/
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

/*!
  @verifies PPL-SPEC-001098
*/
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

/*!
  @verifies PPL-SPEC-001098
*/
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

/*!
  @verifies PPL-SPEC-001098
*/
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

/*!
  @verifies PPL-SPEC-001098
*/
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

/*!
  @verifies PPL-SPEC-001098
*/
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

/*!
  @verifies PPL-SPEC-001098
*/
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

/*!
  @verifies PPL-SPEC-001098
*/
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

// Each coefficient is an exactly represented input bound.  Opposite
// operand points have a midpoint outside both sets, so their union is
// nonconvex independently of the implementation's closure and join.
/*! @verifies PPL-SPEC-001098 */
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

  Coefficient h = 1;
  mul_2exp_assign(h, h,
                  fixture_exponent(exponent, 4));
  const Coefficient low = 3*h/4, high = 3*h/2, middle = 9*h/8;
  const bool witness = low <= h && high > h && middle > h
    && 2*middle == low + high && middle <= high;
  const Variable A(0), B(1);
  bool ok = witness;
  for (int sign : {-1, 1}) {
    const Linear_Expression a = sign*A, b = sign*B;
    Constraint_System left, right;
    left.insert(a <= h);
    left.set_space_dimension(2);
    right.insert(b <= h);
    if (capped) {
      left.insert(b <= high);
      right.insert(a <= high);
    }
    const C_Polyhedron literal_left(left), literal_right(right);
    for (bool reverse : {false, true}) {
      BD_Shape<T> x(reverse ? right : left), y(reverse ? left : right);
      const C_Polyhedron before_x(reverse ? literal_right : literal_left);
      const C_Polyhedron before_y(reverse ? literal_left : literal_right);
      const bool exact_inputs = C_Polyhedron(x) == before_x
        && C_Polyhedron(y) == before_y;
      const bool accepted = x.upper_bound_assign_if_exact(y);
      ok = exact_inputs && !accepted && C_Polyhedron(x) == before_x
        && C_Polyhedron(y) == before_y && x.OK() && y.OK() && ok;
    }
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
join_bound_overflow(bool capped) {
  bool ok = true;
  ok = join_bound_overflow_for<BD_SHAPE_INSTANCE>(capped) && ok;
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, mpq_class>::value) {
    ok = join_bound_overflow_for<mpq_class>(capped) && ok;
  }
#if PPL_SUPPORTED_FLOAT
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, float>::value) {
    ok = join_bound_overflow_for<float>(capped) && ok;
  }
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, double>::value) {
    ok = join_bound_overflow_for<double>(capped) && ok;
  }
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, long double>::value) {
    ok = join_bound_overflow_for<long double>(capped) && ok;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, int>::value) {
    ok = join_bound_overflow_for<int>(capped) && ok;
  }
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, long long>::value) {
    ok = join_bound_overflow_for<long long>(capped) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
join_unbounded_rhs_overflow() {
  return join_bound_overflow(false);
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
join_finite_rhs_overflow() {
  return join_bound_overflow(true);
}

/*! @verifies PPL-SPEC-001098 */
template <typename T>
bool
join_finite_rounding_gap_for() {
  if constexpr (std::numeric_limits<T>::is_integer) {
    return true;
  }
  const unsigned precision = std::numeric_limits<T>::is_bounded
    ? std::numeric_limits<T>::digits : 53;
  Coefficient c = 1, denominator = 1;
  mul_2exp_assign(c, c,
                  fixture_exponent(precision));
  mul_2exp_assign(denominator, denominator,
                  fixture_exponent(precision - 2));
  const Coefficient a = c - 1, b = 13*(denominator/4), d = b + 1;
  const bool witness = a < c && b < d;
  const Variable A(0), B(1);
  Constraint_System left, right;
  left.insert(A <= a);
  left.insert(denominator*B <= d);
  right.insert(A <= c);
  right.insert(denominator*B <= b);
  const C_Polyhedron literal_left(left), literal_right(right);
  bool ok = witness;
  // (a,d/denominator) and (c,b/denominator) belong to opposite
  // operands. Their midpoint violates both excluded rectangle corners.
  for (bool reverse : {false, true}) {
    BD_Shape<T> x(reverse ? right : left), y(reverse ? left : right);
    const C_Polyhedron before_x(reverse ? literal_right : literal_left);
    const C_Polyhedron before_y(reverse ? literal_left : literal_right);
    const bool exact_inputs = C_Polyhedron(x) == before_x
      && C_Polyhedron(y) == before_y;
    const bool accepted = x.upper_bound_assign_if_exact(y);
    ok = exact_inputs && !accepted && C_Polyhedron(x) == before_x
      && C_Polyhedron(y) == before_y && x.OK() && y.OK() && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
join_finite_rounding_gap() {
  bool ok = true;
  if constexpr (!std::numeric_limits<BD_SHAPE_INSTANCE>::is_integer) {
    ok = join_finite_rounding_gap_for<BD_SHAPE_INSTANCE>() && ok;
  }
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, mpq_class>::value) {
    ok = join_finite_rounding_gap_for<mpq_class>() && ok;
  }
#if PPL_SUPPORTED_FLOAT
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, float>::value) {
    ok = join_finite_rounding_gap_for<float>() && ok;
  }
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, double>::value) {
    ok = join_finite_rounding_gap_for<double>() && ok;
  }
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, long double>::value) {
    ok = join_finite_rounding_gap_for<long double>() && ok;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*! @verifies PPL-SPEC-001098 */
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

  Coefficient c = 1;
  mul_2exp_assign(c, c,
                  fixture_exponent(exponent));
  const Coefficient a = overflow ? c : Coefficient(c - 1);
  const Coefficient b = overflow ? c : Coefficient(2);
  const Coefficient d = overflow ? c : Coefficient(1);
  const Variable A(0), B(1), C(2);
  Constraint_System hull, left, right;
  hull.insert(C <= c);
  hull.insert(A-B <= d);
  left = hull;
  left.insert(A <= a);
  right = hull;
  right.insert(C-B <= b);
  // a+b=c+d. Violating both owners would give
  // C > B+b >= A-d+b > a-d+b = c, contradicting the common hull.
  // Thus these two three-dimensional shapes cover the literal hull.
  const C_Polyhedron literal_hull(hull), literal_left(left), literal_right(right);
  bool ok = a+b == c+d;
  for (bool reverse : {false, true}) {
    BD_Shape<T> x(reverse ? right : left), y(reverse ? left : right);
    const C_Polyhedron before_x(reverse ? literal_right : literal_left);
    const C_Polyhedron before_y(reverse ? literal_left : literal_right);
    const bool exact_inputs = C_Polyhedron(x) == before_x
      && C_Polyhedron(y) == before_y;
    ok = x.upper_bound_assign_if_exact(y) && C_Polyhedron(x) == literal_hull
      && C_Polyhedron(y) == before_y && exact_inputs && x.OK() && y.OK() && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
join_large_difference_cover(bool overflow) {
  bool ok = true;
  ok = join_large_difference_cover_for<BD_SHAPE_INSTANCE>(overflow) && ok;
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, mpq_class>::value) {
    ok = join_large_difference_cover_for<mpq_class>(overflow) && ok;
  }
#if PPL_SUPPORTED_FLOAT
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, float>::value) {
    ok = join_large_difference_cover_for<float>(overflow) && ok;
  }
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, double>::value) {
    ok = join_large_difference_cover_for<double>(overflow) && ok;
  }
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, long double>::value) {
    ok = join_large_difference_cover_for<long double>(overflow) && ok;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, int>::value) {
    ok = join_large_difference_cover_for<int>(overflow) && ok;
  }
  if constexpr (!std::is_same<BD_SHAPE_INSTANCE, long long>::value) {
    ok = join_large_difference_cover_for<long long>(overflow) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
join_large_equal_sum_cover() {
  return join_large_difference_cover(true);
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
join_finite_equal_sum_cover() {
  return join_large_difference_cover(false);
}

// Dimension compatibility is checked even for zero-dimensional and empty sets.
/*! @verifies PPL-SPEC-001098 */
bool
join_dimension_error_preserves_sets() {
  for (dimension_type left_dim : {0U, 1U, 3U}) {
    for (dimension_type right_dim : {0U, 1U, 3U}) {
      if (left_dim == right_dim) continue;
      for (Degenerate_Element left_kind : {EMPTY, UNIVERSE}) {
        for (Degenerate_Element right_kind : {EMPTY, UNIVERSE}) {
          TBD_Shape left(left_dim, left_kind), right(right_dim, right_kind);
          const TBD_Shape saved_left(left), saved_right(right);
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

/*! @verifies PPL-SPEC-001098 */
bool
join_positive_dimensional_empty_identity() {
  const Variable A(0), B(1), C(2);
  Constraint_System frame;
  frame.insert(A >= 0); frame.insert(A <= 2);
  frame.insert(B >= 0); frame.insert(B <= 2);
  frame.insert(C-A == 1);
  const C_Polyhedron expected(frame);
  for (bool pending : {false, true}) {
    TBD_Shape empty(3, pending ? UNIVERSE : EMPTY);
    if (pending) {
      // Summing the three constraints gives 0<=-1: an empty negative cycle.
      empty.add_constraint(A-B <= 0); empty.add_constraint(B-C <= 0);
      empty.add_constraint(C-A <= -1);
    }
    for (bool reverse : {false, true}) {
      const TBD_Shape nonempty(frame);
      TBD_Shape receiver(reverse ? nonempty : empty);
      const TBD_Shape donor(reverse ? empty : nonempty), saved_donor(donor);
      if (!receiver.upper_bound_assign_if_exact(donor) || !receiver.OK()
          || receiver.space_dimension() != 3 || C_Polyhedron(receiver) != expected
          || donor != saved_donor || !donor.OK())
        return false;
    }
    TBD_Shape both_empty(empty);
    if (!both_empty.upper_bound_assign_if_exact(empty) || !both_empty.OK()
        || both_empty.space_dimension() != 3 || !C_Polyhedron(both_empty).is_empty())
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001098 */
bool
join_self_alias_preserves_set() {
  const Variable A(0), B(1), C(2);
  for (unsigned kind = 0; kind != 4; ++kind) {
    TBD_Shape shape(3, kind == 0 ? EMPTY : UNIVERSE);
    C_Polyhedron expected(3, kind == 0 ? EMPTY : UNIVERSE);
    Constraint_System cs;
    if (kind == 2) {
      cs.insert(A >= -1); cs.insert(A <= 2);
      cs.insert(B >= 0); cs.insert(B <= 1); cs.insert(C-A == 1);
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

/*! @verifies PPL-SPEC-001098 */
bool
join_failed_gap_then_exact_recovery() {
  const Variable A(0), B(1), C(2);
  Constraint_System frame;
  frame.insert(B >= 0); frame.insert(B <= 2); frame.insert(C-A == 1);
  Constraint_System left_cs(frame), right_cs(frame), bridge_cs(frame), hull_cs(frame);
  left_cs.insert(A >= -2); left_cs.insert(A <= -1);
  right_cs.insert(A >= 1); right_cs.insert(A <= 2);
  bridge_cs.insert(A >= -1); bridge_cs.insert(A <= 1);
  hull_cs.insert(A >= -2); hull_cs.insert(A <= 2);
  TBD_Shape left(left_cs);
  const TBD_Shape right(right_cs), bridge(bridge_cs);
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


// Independently solve the two equal-slack equations for rational intervals.
// These exact LP controls do not call the disabled private BFT algorithm.
/*! @verifies PPL-SPEC-001098 */
template <typename T>
bool
interval_join_with_equal_slack_lp(int left_upper_n, int left_upper_d,
                                int right_lower_n, int right_lower_d,
                                int right_upper_n, int right_upper_d,
                                int expected_x_n, int expected_x_d,
                                int expected_epsilon_n, int expected_epsilon_d,
                                bool exact_union) {
  const Variable A(0), epsilon(1);
  Constraint_System left_cs, right_cs, envelope_cs;
  left_cs.insert(A >= 0);
  left_cs.insert(left_upper_d*A <= left_upper_n);
  right_cs.insert(right_lower_d*A >= right_lower_n);
  right_cs.insert(right_upper_d*A <= right_upper_n);
  envelope_cs.insert(A >= 0);
  envelope_cs.insert(right_upper_d*A <= right_upper_n);
  const Linear_Expression f = left_upper_n-left_upper_d*A;
  const Linear_Expression g = right_lower_d*A-right_lower_n;

  // Epsilon is initially free. Equalities fix its value at the crossing
  // of the two affine slacks; no nonpositive-epsilon constraint is assumed.
  MIP_Problem lp(2, envelope_cs, epsilon, MAXIMIZATION);
  if (lp.solve() != UNBOUNDED_MIP_PROBLEM)
    return false;
  lp.add_constraint(f+epsilon == 0);
  if (lp.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;
  lp.add_constraint(g+epsilon == 0);
  if (lp.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;
  Coefficient numerator, denominator;
  lp.optimal_value(numerator, denominator);
  const Generator& witness = lp.optimizing_point();
  if (numerator*expected_epsilon_d != denominator*expected_epsilon_n
      || witness.coefficient(A)*expected_x_d
           != witness.divisor()*expected_x_n
      || witness.coefficient(epsilon)*expected_epsilon_d
           != witness.divisor()*expected_epsilon_n
      || !lp.OK())
    return false;
  if (expected_epsilon_n > 0) {
    MIP_Problem nonpositive(lp);
    nonpositive.add_constraint(epsilon <= 0);
    if (nonpositive.solve() != UNFEASIBLE_MIP_PROBLEM)
      return false;
  }

  const BD_Shape<T> left(left_cs), right(right_cs);
  const BD_Shape<T> expected(envelope_cs);
  for (bool reverse : {false, true}) {
    BD_Shape<T> receiver(reverse ? right : left);
    const BD_Shape<T> donor(reverse ? left : right), saved_donor(donor);
    const BD_Shape<T> saved_receiver(receiver);
    if (receiver.upper_bound_assign_if_exact(donor) != exact_union
        || receiver != (exact_union ? expected : saved_receiver)
        || donor != saved_donor || !receiver.OK() || !donor.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
join_gap_has_positive_equal_slack() {
  // [0,1] and [2,3]: 1-A = A-2 at A=3/2, epsilon=1/2.
  return interval_join_with_equal_slack_lp<BD_SHAPE_INSTANCE>(
    1, 1, 2, 1, 3, 1, 3, 2, 1, 2, false);
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
join_touching_intervals_has_zero_equal_slack() {
  // [0,1] union [1,2] = [0,2]; both slacks vanish at A=1.
  return interval_join_with_equal_slack_lp<BD_SHAPE_INSTANCE>(
    1, 1, 1, 1, 2, 1, 1, 1, 0, 1, true);
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
join_overlapping_intervals_has_negative_equal_slack() {
  // [0,2] union [1,3] = [0,3]; at A=3/2 both slacks equal 1/2.
  return interval_join_with_equal_slack_lp<BD_SHAPE_INSTANCE>(
    2, 1, 1, 1, 3, 1, 3, 2, -1, 2, true);
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
join_scaled_rational_slacks_preserve_gap_sign() {
  // [0,1/2] and [1,3/2]: 1-2*A = A-1 at A=2/3.
  // Epsilon=1/3 is positive although the two rows use different scales.
  // This mathematical oracle uses rational shapes explicitly: an integral
  // or floating coefficient instance need not preserve fractional bounds.
  return interval_join_with_equal_slack_lp<mpq_class>(
    1, 2, 1, 1, 3, 2, 2, 3, 1, 3, false);
}

// For U = X union Y, H = cl(conv(U)) and exact DBM join J, we have
// U subseteq H subseteq J. Thus J = U iff H = U and J = H. The public
// C_Polyhedron exact-hull test uses the active BFT algorithm; the ordinary
// rational BD operation uses BHZ09. Build their inputs independently from
// the original constraints, and also check literal hulls and decisions below.
/*! @verifies PPL-SPEC-001098 */
bool
check_exact_polyhedral_reference(const char* label, dimension_type dimension,
                                const Constraint_System& left_cs,
                                const Constraint_System& right_cs,
                                const Constraint_System& literal_join_cs,
                                bool literal_exact) {
  C_Polyhedron left_model(dimension), right_model(dimension);
  C_Polyhedron literal_join(dimension);
  left_model.add_constraints(left_cs);
  right_model.add_constraints(right_cs);
  literal_join.add_constraints(literal_join_cs);

  // Keep these independent of the receivers used for the public exact joins:
  // reading the oracle or J must not warm those receivers' DBM caches.
  BD_Shape<mpq_class> join(dimension), join_donor(dimension);
  join.add_constraints(left_cs);
  join_donor.add_constraints(right_cs);
  join.upper_bound_assign(join_donor);
  if (C_Polyhedron(join) != literal_join || !join.OK())
    return false;

  for (bool reverse : {false, true}) {
    const Constraint_System& receiver_cs = reverse ? right_cs : left_cs;
    const Constraint_System& donor_cs = reverse ? left_cs : right_cs;
    const C_Polyhedron& receiver_model = reverse ? right_model : left_model;
    const C_Polyhedron& donor_model = reverse ? left_model : right_model;
    C_Polyhedron exact_hull(receiver_model);
    const bool convex_union = exact_hull.poly_hull_assign_if_exact(donor_model);
    const bool expected = convex_union && exact_hull == C_Polyhedron(join);
    if (expected != literal_exact || !exact_hull.OK())
      return false;

    for (unsigned history = 0; history != 3; ++history) {
      BD_Shape<mpq_class> receiver(dimension), donor(dimension);
      receiver.add_constraints(receiver_cs);
      donor.add_constraints(donor_cs);
      if (history == 1) {
        (void) receiver.constraints();
        (void) donor.is_empty();
      }
      else if (history == 2) {
        (void) receiver.minimized_constraints();
        (void) donor.minimized_constraints();
      }
      const bool accepted = receiver.upper_bound_assign_if_exact(donor);
      if (accepted != expected
          || C_Polyhedron(receiver) != (expected ? literal_join : receiver_model)
          || C_Polyhedron(donor) != donor_model
          || receiver.space_dimension() != dimension
          || donor.space_dimension() != dimension
          || !receiver.OK() || !donor.OK()) {
        nout << label << ": reverse=" << reverse << ", history=" << history
             << ", expected=" << expected << ", accepted=" << accepted << '\n';
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
exact_polyhedral_reference_handles_empty_and_zero_dimensional_sets() {
  Constraint_System empty, universe;
  empty.insert(Linear_Expression(0) == 1);
  // There are exactly two zero-dimensional sets: empty and the singleton ().
  bool ok = check_exact_polyhedral_reference("empty zero-dimensional pair", 0,
                                             empty, empty, empty, true);
  ok &= check_exact_polyhedral_reference("left zero-dimensional identity", 0,
                                        empty, universe, universe, true);
  ok &= check_exact_polyhedral_reference("right zero-dimensional identity", 0,
                                        universe, empty, universe, true);
  ok &= check_exact_polyhedral_reference("zero-dimensional singleton pair", 0,
                                        universe, universe, universe, true);
  const Variable A(0), B(1), C(2);
  Constraint_System ray;
  ray.insert(A-B == 1);
  ray.insert(C >= 0);
  // The nonempty operand is an affine plane with one independent half-axis.
  ok &= check_exact_polyhedral_reference("left positive-dimensional identity", 3,
                                        empty, ray, ray, true);
  ok &= check_exact_polyhedral_reference("right positive-dimensional identity", 3,
                                        ray, empty, ray, true);
  ok &= check_exact_polyhedral_reference("empty positive-dimensional pair", 3,
                                        empty, empty, empty, true);
  return ok;
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
exact_polyhedral_reference_certifies_interval_contacts_and_gaps() {
  const Variable A(0);
  struct Interval_Pair {
    int left_lower, left_upper, right_lower, right_upper;
    bool exact;
  };
  // Endpoints are divided by two. Containment, overlap, contact and equality
  // cover the full interval hull; the fourth pair omits A=0 from its hull.
  const std::array<Interval_Pair, 5> cases = {{
    {-4, 4, -1, 1, true},
    {-3, 1, -1, 3, true},
    {-3, 0, 0, 3, true},
    {-3, -1, 1, 3, false},
    {-1, 1, -1, 1, true}
  }};
  bool ok = true;
  for (const auto& item : cases) {
    Constraint_System left, right, hull;
    left.insert(2*A >= item.left_lower);
    left.insert(2*A <= item.left_upper);
    right.insert(2*A >= item.right_lower);
    right.insert(2*A <= item.right_upper);
    hull.insert(2*A >= std::min(item.left_lower, item.right_lower));
    hull.insert(2*A <= std::max(item.left_upper, item.right_upper));
    ok &= check_exact_polyhedral_reference("dyadic interval pair", 1,
                                          left, right, hull, item.exact);
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
exact_polyhedral_reference_checks_relational_facets() {
  const Variable A(0), B(1);
  Constraint_System frame;
  frame.insert(A-B >= -2);
  frame.insert(A-B <= 2);
  // Simultaneous translation of A and B is free; only q=A-B matters.
  Constraint_System left(frame), right(frame);
  left.insert(A-B <= 0);
  right.insert(A-B >= 0);
  bool ok = check_exact_polyhedral_reference("relational facet contact", 2,
                                             left, right, frame, true);
  left = frame;
  right = frame;
  left.insert(A-B <= 1);
  right.insert(A-B >= -1);
  ok &= check_exact_polyhedral_reference("relational facet overlap", 2,
                                        left, right, frame, true);
  left = frame;
  right = frame;
  left.insert(A-B <= -1);
  right.insert(A-B >= 1);
  // q=0 is the midpoint of q=-1 and q=1 and belongs to neither input.
  ok &= check_exact_polyhedral_reference("relational facet gap", 2,
                                        left, right, frame, false);
  return ok;
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
exact_polyhedral_reference_checks_unbounded_shared_axes() {
  const Variable A(0), B(1), C(2);
  Constraint_System frame;
  frame.insert(C-B == 1);
  Constraint_System left(frame), right(frame);
  left.insert(A <= 0);
  right.insert(A >= 0);
  // The two closed halfspaces cover their common unbounded affine plane.
  bool ok = check_exact_polyhedral_reference("unbounded halfspace cover", 3,
                                             left, right, frame, true);
  left = frame;
  right = frame;
  left.insert(A <= -1);
  right.insert(A >= 1);
  // Fixing B=0,C=1 leaves the same literal one-dimensional gap in A.
  ok &= check_exact_polyhedral_reference("unbounded halfspace gap", 3,
                                        left, right, frame, false);
  Constraint_System x_halfspace, y_halfspace, universe;
  x_halfspace.insert(A <= 0);
  y_halfspace.insert(B <= 0);
  // (-1,2) and (2,-1) belong to the respective inputs. Their midpoint
  // (1/2,1/2) lies outside both; the DBM hull is the whole plane.
  ok &= check_exact_polyhedral_reference("independent halfspace gap", 2,
                                        x_halfspace, y_halfspace, universe, false);
  return ok;
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
exact_polyhedral_reference_checks_lower_dimensional_models() {
  const Variable A(0), B(1), C(2);
  Constraint_System frame;
  frame.insert(A-B == 1);
  frame.insert(B-C == 2);
  frame.insert(C >= -2);
  frame.insert(C <= 2);
  Constraint_System left(frame), right(frame);
  left.insert(C <= 0);
  right.insert(C >= 0);
  // Along (A,B,C)=(t+3,t+2,t), the two segments meet exactly at t=0.
  bool ok = check_exact_polyhedral_reference("rank-one affine contact", 3,
                                             left, right, frame, true);
  left = frame;
  right = frame;
  left.insert(C <= -1);
  right.insert(C >= 1);
  // The point (3,2,0) is the omitted midpoint along that same line.
  ok &= check_exact_polyhedral_reference("rank-one affine gap", 3,
                                        left, right, frame, false);
  Constraint_System first_line, second_line, strip;
  first_line.insert(A-B == 0);
  second_line.insert(A-B == 1);
  strip.insert(A-B >= 0);
  strip.insert(A-B <= 1);
  // (0,0) and (1,0) are on the two parallel lines, but (1/2,0) is not.
  ok &= check_exact_polyhedral_reference("parallel affine lines", 2,
                                        first_line, second_line, strip, false);
  return ok;
}

/*!
  @verifies PPL-SPEC-001098
*/
bool
exact_polyhedral_reference_separates_closed_hull_from_dbm_hull() {
  const Variable A(0), B(1);
  Constraint_System left, right, dbm_hull;
  left.insert(A == 0);
  left.insert(B == 0);
  right.insert(A == 1);
  right.insert(B == 2);
  // The independent DB coordinates are A and B-A, both ranging over [0,1].
  dbm_hull.insert(A >= 0);
  dbm_hull.insert(A <= 1);
  dbm_hull.insert(B-A >= 0);
  dbm_hull.insert(B-A <= 1);
  Generator_System segment_generators;
  segment_generators.insert(point(0*A+0*B));
  segment_generators.insert(point(A+2*B));
  const C_Polyhedron literal_segment(segment_generators);
  C_Polyhedron literal_dbm_hull(2);
  literal_dbm_hull.add_constraints(dbm_hull);
  C_Polyhedron off_segment(2, EMPTY);
  off_segment.add_generator(point(B));
  // (0,1) belongs to the DBM parallelogram but not to the segment B=2*A.
  // Thus convex hull and DBM hull differ even though both contain the inputs.
  bool ok = literal_dbm_hull.contains(off_segment)
    && literal_segment.is_disjoint_from(off_segment)
    && literal_dbm_hull != literal_segment;
  ok &= check_exact_polyhedral_reference("singleton hull distinction", 2,
                                        left, right, dbm_hull, false);
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_exact_hulls_handle_all_degenerate_pairs);
  DO_TEST(separated_rectangles_reject_exact_hull);
  DO_TEST(touching_rectangles_have_exact_hull);
  DO_TEST(contained_singleton_has_exact_hull);
  DO_TEST(separated_horizontal_components_reject_exact_hull);
  DO_TEST(crossing_lines_reject_exact_hull);
  DO_TEST(incomparable_halfspaces_reject_exact_hull);
  DO_TEST(opposite_difference_halfspaces_cover_universe);
  DO_TEST(complementary_difference_cuts_restore_exact_hull);
  DO_TEST(adjacent_real_pieces_leave_difference_gap);
  DO_TEST(high_dimensional_cubes_have_exact_overlap_hull);
  DO_TEST(exact_hull_discovers_projected_rounded_emptiness);
  DO_TEST(join_difference_cycle_cover);
  DO_TEST(join_difference_cycle_gap);
  DO_TEST(join_chain_cover);
  DO_TEST(join_chain_gap);
  DO_TEST(join_unary_cover);
  DO_TEST(join_unary_gap);
  DO_TEST(join_independent_halfspaces);
  DO_TEST(join_containment_with_shared_cycle);
  DO_TEST(join_unbounded_rhs_overflow);
  DO_TEST(join_finite_rhs_overflow);
  DO_TEST(join_finite_rounding_gap);
  DO_TEST(join_large_equal_sum_cover);
  DO_TEST(join_finite_equal_sum_cover);
  DO_TEST(join_dimension_error_preserves_sets);
  DO_TEST(join_positive_dimensional_empty_identity);
  DO_TEST(join_self_alias_preserves_set);
  DO_TEST(join_failed_gap_then_exact_recovery);
  DO_TEST(join_gap_has_positive_equal_slack);
  DO_TEST(join_touching_intervals_has_zero_equal_slack);
  DO_TEST(join_overlapping_intervals_has_negative_equal_slack);
  DO_TEST(join_scaled_rational_slacks_preserve_gap_sign);
  DO_TEST(exact_polyhedral_reference_handles_empty_and_zero_dimensional_sets);
  DO_TEST(exact_polyhedral_reference_certifies_interval_contacts_and_gaps);
  DO_TEST(exact_polyhedral_reference_checks_relational_facets);
  DO_TEST(exact_polyhedral_reference_checks_unbounded_shared_axes);
  DO_TEST(exact_polyhedral_reference_checks_lower_dimensional_models);
  DO_TEST(exact_polyhedral_reference_separates_closed_hull_from_dbm_hull);
END_MAIN

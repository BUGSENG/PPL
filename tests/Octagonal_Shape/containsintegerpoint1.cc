/* Test Octagonal_Shape::contains_integer_point().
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

namespace {

/*!
    @verifies PPL-SPEC-001155
*/
bool
integral_coefficients_approximate_a_fractional_interval_with_integer_points() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  Octagonal_Shape<mpz_class> oct(2);
  oct.add_constraints(cs);

  print_constraints(oct, "*** oct ***");

  bool contains = oct.contains_integer_point();

  nout << "oct.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
rational_fractional_interval_contains_no_integer_point() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  Octagonal_Shape<mpq_class> oct(2);
  oct.add_constraints(cs);

  print_constraints(oct, "*** oct ***");

  bool contains = oct.contains_integer_point();

  nout << "oct.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
integer_feasibility_reflects_the_selected_coefficient_approximation() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  TOctagonal_Shape oct(3);
  oct.add_constraints(cs);

  print_constraints(oct, "*** oct ***");

  bool contains = oct.contains_integer_point();

  nout << "oct.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  // NOTE: results depends on whether or not the rational constraints
  // on y have been approximated as integral constraints.
  typedef TOctagonal_Shape::coefficient_type_base T;
  return std::numeric_limits<T>::is_integer ? contains : !contains;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
unbounded_rational_difference_strip_contains_integer_points() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y - 3*z <= 2);
  cs.insert(8*z - 8*y >= 7);

  Octagonal_Shape<mpq_class> oct(3);
  oct.add_constraints(cs);

  print_constraints(oct, "*** oct ***");

  bool contains = oct.contains_integer_point();

  nout << "oct.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
inconsistent_integral_bounds_contain_no_integer_point() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 1);
  cs.insert(3*y - 3*x <= 2);
  cs.insert(8*x - 8*y >= 7);

  Octagonal_Shape<mpz_class> oct(2);
  oct.add_constraints(cs);

  print_constraints(oct, "*** oct ***");

  oct.add_constraint(x <= 0);

  print_constraints(oct, "*** oct ***");

  bool contains = oct.contains_integer_point();

  nout << "oct.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
projecting_a_nonempty_octagon_to_zero_dimensions_keeps_an_integer_point() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  TOctagonal_Shape oct(3);
  oct.add_constraints(cs);

  print_constraints(oct, "*** oct ***");

  // This is the set of the variables that we want to remove.
  Variables_Set to_be_removed;
  to_be_removed.insert(x);
  to_be_removed.insert(y);
  to_be_removed.insert(z);
  oct.remove_space_dimensions(to_be_removed);

  print_constraints(oct, "*** oct ***");

  bool contains = oct.contains_integer_point();

  nout << "oct.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

/*!
    @verifies PPL-SPEC-001155
*/
template <typename T>
bool
sum_and_difference_equalities_require_matching_parity() {
  // Bagnara, Hill and Zaffanella, "An Improved Tight Closure Algorithm
  // for Integer Octagonal Constraints", VMCAI 2008, Theorem 3:
  // rational consistency does not suffice when tight coherence fails.
  // Here 2*x = sum + difference and 2*y = sum - difference, so the
  // unique rational solution is integral exactly when the parities agree.
  const std::array<int, 2> sums_and_differences[] = {
    {-3, -2}, {-3, -1}, {-1, 0}, {0, 0},
    {1, 0}, {1, 1}, {3, 2}, {3, 3}
  };
  // Leave the first dimension unbounded, so the consistency check must
  // also pass over infinite bounds before reaching the decisive pair.
  const Variable x(1);
  const Variable y(2);
  for (const auto& pair : sums_and_differences) {
    const int sum = pair[0];
    const int difference = pair[1];
    Octagonal_Shape<T> oct(3);
    oct.add_constraint(x + y == sum);
    oct.add_constraint(x - y == difference);
    const bool expected = ((sum + difference) % 2 == 0);
    if (oct.is_empty() || oct.contains_integer_point() != expected
        // An integer-feasibility query must not remove rational points.
        || oct.is_empty() || oct.contains_integer_point() != expected) {
      nout << "Wrong parity result: sum=" << sum
           << ", difference=" << difference << endl;
      return false;
    }
    // Invalidate the cached closure with a genuinely inconsistent bound.
    oct.add_constraint(2*x <= sum + difference - 1);
    if (oct.contains_integer_point() || !oct.is_empty())
      return false;
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
bounded_strip_integer_feasibility_matches_exhaustive_enumeration() {
  const Variable x(0);
  const Variable y(1);
  // Each row bounds d*(x+y) and d*(x-y), respectively.  The boxes make
  // the 25 integer points below an exhaustive oracle, not a sample.
  // Include integral and fractional bounds, feasible strips, rational
  // singleton parity conflicts and contradictions exposed by rounding.
  const std::array<int, 5> bounds[] = {
    {-3, 3, -3, 3, 1}, {1, 1, 0, 0, 1}, {1, 1, 1, 1, 1},
    {-3, -3, -1, -1, 1}, {-3, -3, 0, 0, 1},
    {1, 2, 0, 0, 3}, {1, 7, 0, 0, 3},
    {-7, -1, 0, 0, 3}, {-4, -1, -4, 1, 3},
    {0, 0, 1, 2, 3}, {0, 0, 1, 7, 3}
  };
  unsigned row = 0;
  for (const auto& b : bounds) {
    Octagonal_Shape<mpq_class> oct(2);
    oct.add_constraint(x >= -2);
    oct.add_constraint(x <= 2);
    oct.add_constraint(y >= -2);
    oct.add_constraint(y <= 2);
    oct.add_constraint(b[4]*(x + y) >= b[0]);
    oct.add_constraint(b[4]*(x + y) <= b[1]);
    oct.add_constraint(b[4]*(x - y) >= b[2]);
    oct.add_constraint(b[4]*(x - y) <= b[3]);
    bool expected = false;
    for (int vx = -2; vx <= 2; ++vx)
      for (int vy = -2; vy <= 2; ++vy)
        if (b[0] <= b[4]*(vx + vy) && b[4]*(vx + vy) <= b[1]
            && b[2] <= b[4]*(vx - vy) && b[4]*(vx - vy) <= b[3])
          expected = true;

    const Octagonal_Shape<mpq_class> original(oct);
    if (oct.contains_integer_point() != expected || oct != original) {
      nout << "Wrong enumerated feasibility for bounds row " << row << endl;
      return false;
    }
    ++row;
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001155
*/
template <typename T>
bool
universe_empty_and_odd_unary_bounds_have_expected_integer_feasibility() {
  if (!Octagonal_Shape<T>(0).contains_integer_point()
      || Octagonal_Shape<T>(0, EMPTY).contains_integer_point()
      || !Octagonal_Shape<T>(3).contains_integer_point()
      || Octagonal_Shape<T>(3, EMPTY).contains_integer_point())
    return false;

  const Variable x(1);
  Octagonal_Shape<T> upper(3);
  upper.add_constraint(2*x <= 1);
  Octagonal_Shape<T> lower(3);
  lower.add_constraint(2*x >= -1);
  Octagonal_Shape<T> bounded(3);
  bounded.add_constraint(2*x >= 1);
  bounded.add_constraint(2*x <= 3);
  // Odd unary bounds do not alone imply inconsistency: the opposite
  // bound can be infinite or leave space for the integer point x = 1.
  return upper.contains_integer_point() && lower.contains_integer_point()
    && bounded.contains_integer_point();
}


// Three pair-sum equations determine a unique rational point.  Solving
// those equations and enumerating the small integer cube are independent
// oracles for tight coherence, including signed coordinate permutations.
/*!
  @verifies PPL-SPEC-001155
*/
template <typename T>
bool
check_three_pair_sum_cycle(const std::array<dimension_type, 3>& dimensions,
                            const std::array<int, 3>& signs,
                            const std::array<int, 3>& rhs,
                            bool pending_cut = false) {
  const dimension_type space_dim
    = 1 + *std::max_element(dimensions.begin(), dimensions.end());
  const Variable A(dimensions[0]), B(dimensions[1]), C(dimensions[2]);
  Octagonal_Shape<T> oct(space_dim);
  for (const Variable& v : {A, B, C}) {
    oct.add_constraint(v >= -3);
    oct.add_constraint(v <= 3);
  }
  oct.add_constraint(signs[0]*A + signs[1]*B == rhs[0]);
  oct.add_constraint(signs[1]*B + signs[2]*C == rhs[1]);
  oct.add_constraint(signs[2]*C + signs[0]*A == rhs[2]);
  // Twice the unique coordinates, obtained by adding and subtracting rows.
  const std::array<int, 3> twice = {{
    signs[0]*(rhs[0] - rhs[1] + rhs[2]),
    signs[1]*(rhs[0] + rhs[1] - rhs[2]),
    signs[2]*(-rhs[0] + rhs[1] + rhs[2])
  }};
  unsigned integer_count = 0;
  for (int a = -3; a <= 3; ++a)
    for (int b = -3; b <= 3; ++b)
      for (int c = -3; c <= 3; ++c)
        if (signs[0]*a + signs[1]*b == rhs[0]
            && signs[1]*b + signs[2]*c == rhs[1]
            && signs[2]*c + signs[0]*a == rhs[2])
          ++integer_count;
  const bool expected = (rhs[0] + rhs[1] + rhs[2]) % 2 == 0;
  // The selected rhs values keep the rational witness within the cube.
  if (integer_count != (expected ? 1U : 0U))
    return false;
  const Octagonal_Shape<T> saved(oct);
  const bool observed = oct.contains_integer_point();
  const Generator rational = point(twice[0]*A + twice[1]*B + twice[2]*C, 2);
  if (observed != expected || oct.contains_integer_point() != expected
      || oct != saved || oct.is_empty() || !oct.OK()
      || !oct.relation_with(rational)
            .implies(Poly_Gen_Relation::subsumes())) {
    nout << "three-pair cycle: rhs=" << rhs[0] << ',' << rhs[1] << ','
         << rhs[2] << ", signs=" << signs[0] << ',' << signs[1] << ','
         << signs[2] << ", enumerated=" << integer_count
         << ", contains_integer_point=" << observed << endl;
    print_constraints(oct, "*** three-pair cycle ***");
    return false;
  }
  if (pending_cut) {
    // Even when the integer subset was empty, the rational singleton is
    // retained until this genuinely inconsistent pending bound is added.
    oct.add_constraint(2*A <= twice[0] - 1);
    if (oct.contains_integer_point() || !oct.is_empty() || !oct.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001155
*/
template <typename T>
bool
three_pair_sum_cycles_for_type(unsigned mode) {
  const std::array<dimension_type, 3> compact = {{0, 1, 2}};
  const std::array<dimension_type, 3> gapped = {{3, 0, 2}};
  const std::array<dimension_type, 3> order = mode == 3 ? gapped : compact;
  for (unsigned reflection = 0; reflection != 8; ++reflection) {
    const std::array<int, 3> signs = {{
      (reflection & 1U) ? -1 : 1,
      (reflection & 2U) ? -1 : 1,
      (reflection & 4U) ? -1 : 1
    }};
    if (mode == 0 || mode == 1) {
      for (int a = -1; a <= 2; ++a)
        for (int b = -1; b <= 2; ++b)
          for (int c = -1; c <= 2; ++c) {
            const bool even = (a+b+c) % 2 == 0;
            if (even == (mode == 0)
                && !check_three_pair_sum_cycle<T>(order, signs, {{a,b,c}}))
              return false;
          }
    }
    else {
      for (const std::array<int, 3>& rhs : {
             std::array<int, 3>{{1, 1, 1}},
             std::array<int, 3>{{-1, -1, -1}},
             std::array<int, 3>{{2, 1, -1}},
             std::array<int, 3>{{0, 0, 0}}})
        if (!check_three_pair_sum_cycle<T>(order, signs, rhs, mode == 2))
          return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001155
*/
bool
three_pair_sum_cycles(unsigned mode) {
  // Small integers and half integers are represented exactly by every
  // supported native type.  Explicit dispatch also covers these paths in
  // an ordinary default-coefficient test run.
  bool ok = three_pair_sum_cycles_for_type<mpz_class>(mode)
    && three_pair_sum_cycles_for_type<mpq_class>(mode)
    && three_pair_sum_cycles_for_type<int>(mode);
#if PPL_SUPPORTED_FLOAT
  ok &= three_pair_sum_cycles_for_type<float>(mode);
#endif
#if PPL_SUPPORTED_DOUBLE
  ok &= three_pair_sum_cycles_for_type<double>(mode);
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok &= three_pair_sum_cycles_for_type<long double>(mode);
#endif
  return ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool three_cycle_integral_singletons() {
  return three_pair_sum_cycles(0);
}

/*!
    @verifies PPL-SPEC-001155
*/
bool three_cycle_half_integral_obstructions() {
  return three_pair_sum_cycles(1);
}

/*!
    @verifies PPL-SPEC-001155
*/
bool three_cycle_pending_inconsistent_cut() {
  return three_pair_sum_cycles(2);
}

/*!
    @verifies PPL-SPEC-001155
*/
bool three_cycle_nonadjacent_coordinate_order() {
  return three_pair_sum_cycles(3);
}

} // namespace

BEGIN_MAIN
  DO_TEST(integral_coefficients_approximate_a_fractional_interval_with_integer_points);
  DO_TEST(rational_fractional_interval_contains_no_integer_point);
  DO_TEST(integer_feasibility_reflects_the_selected_coefficient_approximation);
  DO_TEST(unbounded_rational_difference_strip_contains_integer_points);
  DO_TEST(inconsistent_integral_bounds_contain_no_integer_point);
  DO_TEST(projecting_a_nonempty_octagon_to_zero_dimensions_keeps_an_integer_point);
  DO_TEST(sum_and_difference_equalities_require_matching_parity<mpz_class>);
  DO_TEST(sum_and_difference_equalities_require_matching_parity<mpq_class>);
  DO_TEST(bounded_strip_integer_feasibility_matches_exhaustive_enumeration);
  DO_TEST(universe_empty_and_odd_unary_bounds_have_expected_integer_feasibility<mpz_class>);
  DO_TEST(universe_empty_and_odd_unary_bounds_have_expected_integer_feasibility<mpq_class>);
  DO_TEST(three_cycle_integral_singletons);
  DO_TEST(three_cycle_half_integral_obstructions);
  DO_TEST(three_cycle_pending_inconsistent_cut);
  DO_TEST(three_cycle_nonadjacent_coordinate_order);
END_MAIN

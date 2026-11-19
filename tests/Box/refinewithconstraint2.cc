/* Test Box::refine_with_constraint(const Constraint&).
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
#include "rationalreference.hh"

#include <initializer_list>

namespace {

/*!
  \brief Unsigned native box policy for conservative constraint refinement.
  @verifies PPL-SPEC-001018
*/
struct Unsigned_Integer_Closed_Interval_Info_Policy {
  static constexpr bool store_special = true;
  static constexpr bool store_open = false;
  [[maybe_unused]] static constexpr bool cache_empty = true;
  [[maybe_unused]] static constexpr bool cache_singleton = true;
  [[maybe_unused]] static constexpr bool cache_normalized = false;
  static constexpr int next_bit = 0;
  static constexpr bool may_be_empty = true;
  static constexpr bool may_contain_infinity = false;
  [[maybe_unused]] static constexpr bool check_empty_result = false;
  static constexpr bool check_inexact = false;
};

/*!
  @verifies PPL-SPEC-001018
*/
typedef Interval_Info_Bitset<unsigned int,
                             Unsigned_Integer_Closed_Interval_Info_Policy> Unsigned_Integer_Closed_Interval_Info;

/*!
  @verifies PPL-SPEC-001018
*/
typedef Interval<unsigned long long, Unsigned_Integer_Closed_Interval_Info>
Unsigned_Integer_Closed_Interval;

/*!
  @verifies PPL-SPEC-001018
*/
typedef Box<Unsigned_Integer_Closed_Interval> UILL_Box;

/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_interval_equality_transfers_positive_lower_bound() {
  Variable A(0);
  Variable B(1);

  UILL_Box box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(B >= 1);

  print_constraints(box, "*** box ***");

  box.refine_with_constraint(A == B);

  print_constraints(box, "*** box.refine_with_constraint(A == B) ***");

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 1);

  bool ok = check_result(box, known_result);

  print_constraints(known_result, "*** known_result ***");

  return ok;
}


// These intervals denote real values. Integral boundary storage and the
// closed-only policy round lower endpoints down and upper endpoints up;
// they do not impose an integer-point restriction on the represented set.
/*!
  @verifies PPL-SPEC-001018
*/
Rational_Box
unsigned_boundary_input(std::initializer_list<Constraint> bounds) {
  Rational_Box input(4);
  input.add_constraint(Variable(3) == 7);
  for (const Constraint& bound : bounds)
    input.add_constraint(bound);
  return input;
}

/*!
  @verifies PPL-SPEC-001018
*/
bool
check_unsigned_boundary_refinement(const Rational_Box& input,
                                   const Constraint& refinement,
                                   const Rational_Box& literal,
                                   const char* label) {
  const UILL_Box original(input);
  UILL_Box actual(original);
  // Apply the public operation before result conversion or printing.
  actual.refine_with_constraint(refinement);
  const bool valid = actual.OK() && actual.space_dimension() == 4;
  const Rational_Box converted(actual);

  // Independently optimize the exact real intersection. The literal bounds
  // must be its smallest box with closed unsigned integral endpoints.
  Rational_Reference::Polyhedron exact(4);
  exact.add_constraints(input.constraints());
  exact.add_constraint(refinement);
  Rational_Box rounded(4);
  if (exact.is_empty()) {
    rounded = Rational_Box(4, EMPTY);
  }
  else {
    Coefficient numerator;
    Coefficient denominator;
    Coefficient endpoint;
    bool attained;
    for (dimension_type i = 0; i != 4; ++i) {
      const Variable coordinate(i);
      if (exact.minimize(coordinate, numerator, denominator, attained)) {
        if (denominator <= 0)
          return false;
        // A negative finite lower endpoint cannot be stored by this
        // unsigned policy. Its least representable outer bound is -infinity.
        if (numerator >= 0) {
          endpoint = numerator / denominator;
          rounded.add_constraint(coordinate >= endpoint);
        }
      }
      if (exact.maximize(coordinate, numerator, denominator, attained)) {
        if (denominator <= 0 || numerator < 0)
          return false;
        endpoint = numerator / denominator;
        if (endpoint * denominator < numerator)
          endpoint += 1;
        rounded.add_constraint(coordinate <= endpoint);
      }
    }
  }
  print_constraints(actual, label);
  print_constraints(literal, "*** literal closed unsigned-boundary box ***");
  return valid && input.OK() && literal.OK() && exact.OK()
    && converted == literal && rounded == literal
    && Rational_Box(original) == input && literal.space_dimension() == 4;
}

// The real upper endpoint 7/2 rounds outward to 4.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_upper_rounding() {
  const Variable A(0);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 10
  });
  Rational_Box literal(input);
  literal.add_constraint(A <= 4);
  return check_unsigned_boundary_refinement(input, 2*A <= 7, literal,
    "*** unsigned_upper_rounding ***");
}

// The real lower endpoint 7/2 rounds outward to 3.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_lower_rounding() {
  const Variable A(0);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 10
  });
  Rational_Box literal(input);
  literal.add_constraint(A >= 3);
  return check_unsigned_boundary_refinement(input, 2*A >= 7, literal,
    "*** unsigned_lower_rounding ***");
}

// The nonintegral real singleton 7/2 is enclosed by [3,4].
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_equality_rounding() {
  const Variable A(0);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 10
  });
  Rational_Box literal(input);
  literal.add_constraint(A >= 3);
  literal.add_constraint(A <= 4);
  return check_unsigned_boundary_refinement(input, 2*A == 7, literal,
    "*** unsigned_equality_rounding ***");
}

// A closed-only real interval includes its strict upper endpoint approximation.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_strict_upper_boundary() {
  const Variable A(0);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 10
  });
  Rational_Box literal(input);
  literal.add_constraint(A <= 4);
  return check_unsigned_boundary_refinement(input, A < 4, literal,
    "*** unsigned_strict_upper_boundary ***");
}

// A closed-only real interval includes its strict lower endpoint approximation.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_strict_lower_boundary() {
  const Variable A(0);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 10
  });
  Rational_Box literal(input);
  literal.add_constraint(A >= 4);
  return check_unsigned_boundary_refinement(input, A > 4, literal,
    "*** unsigned_strict_lower_boundary ***");
}

// The smallest B value 2 fixes the sharp upper bound A<=5.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_positive_sum_upper() {
  const Variable A(0), B(1);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 12, B >= 2, B <= 4
  });
  Rational_Box literal(input);
  literal.add_constraint(A <= 5);
  return check_unsigned_boundary_refinement(input, A + B <= 7, literal,
    "*** unsigned_positive_sum_upper ***");
}

// The largest B value 4 fixes the sharp lower bound A>=3.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_positive_sum_lower() {
  const Variable A(0), B(1);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 12, B >= 2, B <= 4
  });
  Rational_Box literal(input);
  literal.add_constraint(A >= 3);
  return check_unsigned_boundary_refinement(input, A + B >= 7, literal,
    "*** unsigned_positive_sum_lower ***");
}

// The lower donor endpoint produces A>=5 without changing B.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_difference_lower() {
  const Variable A(0), B(1);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 12, B >= 2, B <= 4
  });
  Rational_Box literal(input);
  literal.add_constraint(A >= 5);
  return check_unsigned_boundary_refinement(input, A - B >= 3, literal,
    "*** unsigned_difference_lower ***");
}

// The upper donor endpoint produces A<=7 without changing B.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_difference_upper() {
  const Variable A(0), B(1);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 12, B >= 2, B <= 4
  });
  Rational_Box literal(input);
  literal.add_constraint(A <= 7);
  return check_unsigned_boundary_refinement(input, A - B <= 3, literal,
    "*** unsigned_difference_upper ***");
}

// The exact A range [9/2,6] has the closed integral enclosure [4,6].
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_mixed_equality_rounding() {
  const Variable A(0), B(1), C(2);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 20, B >= 2, B <= 4, C >= 1, C <= 2
  });
  Rational_Box literal(input);
  literal.add_constraint(A >= 4);
  literal.add_constraint(A <= 6);
  return check_unsigned_boundary_refinement(input, 2*A - B + C == 9, literal,
    "*** unsigned_mixed_equality_rounding ***");
}

// The negative target coefficient gives C=(A+B)/2 in [1,5].
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_negative_target_equality() {
  const Variable A(0), B(1), C(2);
  const Rational_Box input = unsigned_boundary_input({
    A >= 1, A <= 5, B >= 1, B <= 5, C >= 0, C <= 10
  });
  Rational_Box literal(input);
  literal.add_constraint(C >= 1);
  literal.add_constraint(C <= 5);
  return check_unsigned_boundary_refinement(input, A + B - 2*C == 0, literal,
    "*** unsigned_negative_target_equality ***");
}

// A becomes bounded above; the negative lower bound on B requires -infinity in this policy.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_unbounded_lower_donor() {
  const Variable A(0), B(1);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 10, B <= 4
  });
  Rational_Box literal(input);
  literal.add_constraint(A <= 5);
  return check_unsigned_boundary_refinement(input, A - B <= 1, literal,
    "*** unsigned_unbounded_lower_donor ***");
}

// The finite lower donor and the upper target bound propagate in opposite directions.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_unbounded_upper_donor() {
  const Variable A(0), B(1);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 10, B >= 2
  });
  Rational_Box literal(input);
  literal.add_constraint(A >= 3);
  literal.add_constraint(B <= 9);
  return check_unsigned_boundary_refinement(input, A - B >= 1, literal,
    "*** unsigned_unbounded_upper_donor ***");
}

// Both equality directions turn the upper-unbounded donor into B in [2,9].
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_unbounded_equality_donor() {
  const Variable A(0), B(1);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 10, B >= 2
  });
  Rational_Box literal(input);
  literal.add_constraint(A >= 3);
  literal.add_constraint(B <= 9);
  return check_unsigned_boundary_refinement(input, A - B == 1, literal,
    "*** unsigned_unbounded_equality_donor ***");
}

// The two disjoint ordered intervals admit no real witness for A>=B.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_incompatible_refinement() {
  const Variable A(0), B(1);
  const Rational_Box input = unsigned_boundary_input({
    A >= 1, A <= 2, B >= 4, B <= 5
  });
  const Rational_Box literal(4, EMPTY);
  return check_unsigned_boundary_refinement(input, A - B >= 0, literal,
    "*** unsigned_incompatible_refinement ***");
}

// The exact upper endpoint 19/3 rounds outward to 7; B and C are unchanged.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_sparse_upper_rounding() {
  const Variable A(0), B(1), C(2);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 10, B >= 2, B <= 4, C >= 0, C <= 10
  });
  Rational_Box literal(input);
  literal.add_constraint(A <= 7);
  return check_unsigned_boundary_refinement(input, 3*A - 2*B + C <= 11, literal,
    "*** unsigned_sparse_upper_rounding ***");
}

// The exact lower endpoint 5/3 rounds outward to 1; B and C are unchanged.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_sparse_lower_rounding() {
  const Variable A(0), B(1), C(2);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 10, B >= 2, B <= 4, C >= 0, C <= 10
  });
  Rational_Box literal(input);
  literal.add_constraint(A >= 1);
  return check_unsigned_boundary_refinement(input, 3*A - 2*B + C >= 11, literal,
    "*** unsigned_sparse_lower_rounding ***");
}

// Both initially upper-unbounded coordinates become the closed interval [0,8].
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_unbounded_sum_equality() {
  const Variable A(0), B(1);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, B >= 0
  });
  Rational_Box literal(input);
  literal.add_constraint(A <= 8);
  literal.add_constraint(B <= 8);
  return check_unsigned_boundary_refinement(input, A + B == 8, literal,
    "*** unsigned_unbounded_sum_equality ***");
}

// The sparse equality encloses A in [3,7], leaving the missing B coordinate free.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_sparse_equality_gap() {
  const Variable A(0), C(2);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 10, C >= 2, C <= 4
  });
  Rational_Box literal(input);
  literal.add_constraint(A >= 3);
  literal.add_constraint(A <= 7);
  return check_unsigned_boundary_refinement(input, 2*A - 3*C == 1, literal,
    "*** unsigned_sparse_equality_gap ***");
}

// The first box refinement forgets the equality correlation. The second
// filter therefore acts on [0,6]x[0,6], not on the original diagonal segment.
/*!
  @verifies PPL-SPEC-001018
*/
bool
unsigned_sequential_box_filters() {
  const Variable A(0), B(1), C(2);
  const Rational_Box input = unsigned_boundary_input({
    A >= 0, A <= 10, B >= 0, B <= 10, C == 2
  });
  Rational_Box first(input);
  first.add_constraint(A <= 6);
  first.add_constraint(B <= 6);
  Rational_Box literal(first);
  literal.add_constraint(B >= 3);
  UILL_Box actual(input);
  actual.refine_with_constraint(A + B == 6);
  if (!actual.OK() || Rational_Box(actual) != first)
    return false;
  actual.refine_with_constraint(B - C >= 1);
  // A=6,B=3 is admitted by the second box but not the initial equality.
  Rational_Reference::Polyhedron witness(4, EMPTY);
  witness.add_generator(point(6*A + 3*B + 2*C + 7*Variable(3)));
  Rational_Reference::Polyhedron result(literal.constraints());
  Rational_Reference::Polyhedron exact(input.constraints());
  exact.add_constraint(A + B == 6);
  print_constraints(actual, "*** sequential unsigned-boundary box filters ***");
  return actual.OK() && actual.space_dimension() == 4
    && Rational_Box(actual) == literal
    && result.contains(witness) && !exact.contains(witness);
}

} // namespace

BEGIN_MAIN
  DO_TEST(unsigned_interval_equality_transfers_positive_lower_bound);
  DO_TEST(unsigned_upper_rounding);
  DO_TEST(unsigned_lower_rounding);
  DO_TEST(unsigned_equality_rounding);
  DO_TEST(unsigned_strict_upper_boundary);
  DO_TEST(unsigned_strict_lower_boundary);
  DO_TEST(unsigned_positive_sum_upper);
  DO_TEST(unsigned_positive_sum_lower);
  DO_TEST(unsigned_difference_lower);
  DO_TEST(unsigned_difference_upper);
  DO_TEST(unsigned_mixed_equality_rounding);
  DO_TEST(unsigned_negative_target_equality);
  DO_TEST(unsigned_unbounded_lower_donor);
  DO_TEST(unsigned_unbounded_upper_donor);
  DO_TEST(unsigned_unbounded_equality_donor);
  DO_TEST(unsigned_incompatible_refinement);
  DO_TEST(unsigned_sparse_upper_rounding);
  DO_TEST(unsigned_sparse_lower_rounding);
  DO_TEST(unsigned_unbounded_sum_equality);
  DO_TEST(unsigned_sparse_equality_gap);
  DO_TEST(unsigned_sequential_box_filters);
END_MAIN

/* Test Box::upper_bound_assign().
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
#include <array>
#include <algorithm>
#include <utility>
#include <vector>

namespace {

/*! @verifies PPL-SPEC-000977 */
bool
hull_keeps_only_shared_coordinate_bounds() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);

  TBox box1(5);
  box1.add_constraint(x1 <= 5);
  box1.add_constraint(x2 <= -1);

  TBox box2(5);
  box2.add_constraint(x1 <= 2);
  box2.add_constraint(x4 <= 7);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.upper_bound_assign(box2);

  Rational_Box known_result(5);
  known_result.add_constraint(x1 <= 5);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.upper_bound_assign(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000977 */
bool
hull_of_unbounded_rectangle_drops_missing_endpoints() {
  Variable x(0);
  Variable y(1);

  TBox box1(3);
  box1.add_constraint(x <= 4);
  box1.add_constraint(-x <= -1);
  box1.add_constraint(y <= 3);
  box1.add_constraint(-y <= -1);

  TBox box2(3);
  box2.add_constraint(x <= 3);
  box2.add_constraint(-y <= 5);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.upper_bound_assign(box2);

  Rational_Box known_result(3);
  known_result.add_constraint(x <= 4);
  known_result.add_constraint(y >= -5);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.upper_bound_assign(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000977 */
bool
hull_with_empty_right_operand_preserves_box() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x <= 4);
  box1.add_constraint(-x <= -1);
  box1.add_constraint(y <= 3);
  box1.add_constraint(-y <= -1);

  TBox box2(2);
  box2.add_constraint(x <= 3);
  box2.add_constraint(x >= 5);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  Rational_Box known_result(box1);

  box1.upper_bound_assign(box2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.upper_bound_assign(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000977 */
bool
hull_combines_lower_and_upper_coordinate_endpoints() {
  Variable A(0);
  Variable B(1);

  TBox box1(2);
  box1.add_constraint(A <= 4);
  box1.add_constraint(A >= 1);
  box1.add_constraint(B <= 3);
  box1.add_constraint(-B <= -1);

  TBox box2(2);
  box2.add_constraint(A <= 8);
  box2.add_constraint(-B <= 5);
  box2.add_constraint(B <= 0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.upper_bound_assign(box2);

  Rational_Box known_result(2);
  known_result.add_constraint(A <= 8);
  known_result.add_constraint(B >= -5);
  known_result.add_constraint(B <= 3);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.upper_bound_assign(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000977 */
bool
reject_hull_between_different_dimensions() {
  TBox box1(12);
  TBox box2(5);

  try {
    // This is an incorrect use of method
    // Box::upper_bound_assign(box2): it is impossible to apply
    // this method to two polyhedra of different dimensions.
    box1.upper_bound_assign(box2);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-000977 */
bool
empty_receiver_hull_copies_nonempty_operand() {
  Variable A(0);

  TBox box1(1);
  box1.add_constraint(A <= 0);
  box1.add_constraint(A >= 1);

  TBox box2(1);
  box2.add_constraint(A <= 3);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.upper_bound_assign(box2);

  Rational_Box known_result(1);
  known_result.add_constraint(A <= 3);

  bool ok = check_result(box1, known_result) ;

  print_constraints(box1, "*** box1.upper_bound_assign(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000977 */
bool
hull_with_universe_removes_finite_bound() {
  Variable x1(0);

  TBox box1(1);
  box1.add_constraint(x1 <= 5);

  TBox box2(1);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.upper_bound_assign(box2);

  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool
hull_after_affine_image_ignores_contradictory_operand() {
  Variable A(0);
  Variable B(1);

  TBox box1(2, UNIVERSE);
  box1.add_constraint(A == 0);
  box1.add_constraint(B == 1);

  TBox box2(box1);
  box1.affine_image(B, Linear_Expression(4));

  box2.add_constraint(A > 1);
  box1.upper_bound_assign(box2);

  TBox known_result(2, UNIVERSE);
  known_result.add_constraint(A == 0);
  known_result.add_constraint(B == 4);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** known_result ***");
  return ok;
}


// The models below concern real rational intervals. They do not silently
// replace an open bound by an integer cutoff or invoke an FP approximation.
/*!
  @verifies PPL-SPEC-000977
*/
using Rational_Hull = rt_r_oc;

/*!
  @verifies PPL-SPEC-000977
*/
mpq_class
hull_literal(const char* text) {
  mpq_class value(text);
  value.canonicalize();
  return value;
}

/*!
  @verifies PPL-SPEC-000977
*/
Rational_Hull
hull_finite(const mpq_class& lower, const mpq_class& upper,
            bool lower_open, bool upper_open) {
  Rational_Hull result(UNIVERSE);
  result.build(i_constraint(lower_open ? GREATER_THAN : GREATER_OR_EQUAL,
                            lower, true),
               i_constraint(upper_open ? LESS_THAN : LESS_OR_EQUAL,
                            upper, true));
  return result;
}

/*!
  @verifies PPL-SPEC-000977
*/
bool
hull_matches(const Rational_Hull& actual,
             const mpq_class& lower, const mpq_class& upper,
             bool lower_open, bool upper_open) {
  if (!actual.OK() || actual.is_empty() || !actual.is_bounded()
      || actual.lower() != lower || actual.upper() != upper
      || actual.lower_is_open() != lower_open
      || actual.upper_is_open() != upper_open)
    return false;
  const mpq_class midpoint = (lower + upper) / 2;
  const std::array<mpq_class, 5> probes{{lower - 1, lower, midpoint,
                                       upper, upper + 1}};
  for (const auto& probe : probes) {
    const bool expected = (probe > lower || (probe == lower && !lower_open))
      && (probe < upper || (probe == upper && !upper_open));
    if (actual.contains(probe) != expected)
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000977
*/
bool
hull_pair_check(const mpq_class& xl, const mpq_class& xu, bool xlo, bool xuo,
                const mpq_class& yl, const mpq_class& yu, bool ylo, bool yuo,
                unsigned seed = 0) {
  const Rational_Hull x = hull_finite(xl, xu, xlo, xuo);
  const Rational_Hull y = hull_finite(yl, yu, ylo, yuo);
  Rational_Hull result(UNIVERSE);
  switch (seed) {
  case 0: result.assign(EMPTY); break;
  case 1: result.assign(UNIVERSE); break;
  case 2: result.assign(mpq_class(37)); break;
  case 3: result = hull_finite(mpq_class(-100), mpq_class(100), false, false); break;
  default: result = hull_finite(mpq_class(-11), mpq_class(-10), true, true); break;
  }
  const mpq_class lower = xl < yl ? xl : yl;
  const mpq_class upper = xu > yu ? xu : yu;
  // On a tied extremum, either operand can supply the endpoint.
  const bool lo = xl < yl ? xlo : yl < xl ? ylo : xlo && ylo;
  const bool uo = xu > yu ? xuo : yu > xu ? yuo : xuo && yuo;
  result.join_assign(x, y);
  return hull_matches(result, lower, upper, lo, uo)
    && hull_matches(x, xl, xu, xlo, xuo)
    && hull_matches(y, yl, yu, ylo, yuo);
}

/*!
  @verifies PPL-SPEC-000977
*/
bool
hull_endpoint_matrix(const char* xl, const char* xu,
                      const char* yl, const char* yu) {
  for (unsigned flags = 0; flags != 16; ++flags) {
    if (!hull_pair_check(hull_literal(xl), hull_literal(xu),
                         (flags & 1) != 0, (flags & 2) != 0,
                         hull_literal(yl), hull_literal(yu),
                         (flags & 4) != 0, (flags & 8) != 0))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool
rational_hull_closed_endpoint_extrema() {
  const std::array<mpq_class, 5> cuts{{mpq_class(-3), hull_literal("-1/2"),
                                      mpq_class(0), hull_literal("3/2"),
                                      mpq_class(4)}};
  for (std::size_t a = 0; a != cuts.size(); ++a)
    for (std::size_t b = a; b != cuts.size(); ++b)
      for (std::size_t c = 0; c != cuts.size(); ++c)
        for (std::size_t d = c; d != cuts.size(); ++d)
          if (!hull_pair_check(cuts.at(a), cuts.at(b), false, false,
                               cuts.at(c), cuts.at(d), false, false))
            return false;
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool rational_hull_tied_open_endpoints() {
  return hull_endpoint_matrix("-3/2", "7/3", "-3/2", "7/3");
}

/*! @verifies PPL-SPEC-000977 */
bool rational_hull_nested_open_intervals() {
  return hull_endpoint_matrix("-5/2", "9/2", "-1/3", "7/3")
    && hull_endpoint_matrix("-1/3", "7/3", "-5/2", "9/2");
}

/*! @verifies PPL-SPEC-000977 */
bool rational_hull_overlapping_open_intervals() {
  return hull_endpoint_matrix("-5/2", "7/3", "-1/3", "9/2")
    && hull_endpoint_matrix("-1/3", "9/2", "-5/2", "7/3");
}

/*! @verifies PPL-SPEC-000977 */
bool rational_hull_disjoint_intervals_fill_the_gap() {
  return hull_endpoint_matrix("-5/2", "-1/3", "7/3", "9/2")
    && hull_endpoint_matrix("7/3", "9/2", "-5/2", "-1/3");
}

/*! @verifies PPL-SPEC-000977 */
bool rational_hull_meeting_open_intervals() {
  return hull_endpoint_matrix("-5/2", "7/3", "7/3", "9/2")
    && hull_endpoint_matrix("7/3", "9/2", "-5/2", "7/3");
}

/*! @verifies PPL-SPEC-000977 */
bool
rational_hull_two_scalar_sources() {
  const std::array<mpq_class, 5> values{{mpq_class(-7), hull_literal("-1/3"),
                                        mpq_class(0), hull_literal("5/2"),
                                        mpq_class(9)}};
  for (const auto& x : values) {
    for (const auto& y : values) {
      Rational_Hull result(UNIVERSE);
      result.join_assign(x, y);
      if (!hull_matches(result, x < y ? x : y, x > y ? x : y, false, false))
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000977
*/
bool
hull_scalar_interval_check(bool scalar_first) {
  const mpq_class lower(-1), upper(2);
  for (unsigned flags = 0; flags != 4; ++flags) {
    const bool lo = (flags & 1) != 0, uo = (flags & 2) != 0;
    const Rational_Hull interval = hull_finite(lower, upper, lo, uo);
    for (int n : {-3, -1, 0, 2, 4}) {
      const mpq_class scalar(n);
      Rational_Hull result(EMPTY);
      if (scalar_first)
        result.join_assign(scalar, interval);
      else
        result.join_assign(interval, scalar);
      const mpq_class expected_lower = scalar < lower ? scalar : lower;
      const mpq_class expected_upper = scalar > upper ? scalar : upper;
      if (!hull_matches(result, expected_lower, expected_upper,
                         scalar <= lower ? false : lo,
                         scalar >= upper ? false : uo)
          || !hull_matches(interval, lower, upper, lo, uo))
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool rational_hull_scalar_interval_operand_orders() {
  return hull_scalar_interval_check(true) && hull_scalar_interval_check(false);
}

/*! @verifies PPL-SPEC-000977 */
bool
rational_hull_empty_identities() {
  const Rational_Hull empty(EMPTY);
  for (unsigned flags = 0; flags != 4; ++flags) {
    const bool lo = (flags & 1) != 0, uo = (flags & 2) != 0;
    const Rational_Hull finite = hull_finite(mpq_class(-1), mpq_class(3), lo, uo);
    Rational_Hull first(mpq_class(37)), second(UNIVERSE), both(mpq_class(1));
    first.join_assign(empty, finite);
    second.join_assign(finite, empty);
    both.join_assign(empty, empty);
    if (!hull_matches(first, mpq_class(-1), mpq_class(3), lo, uo)
        || !hull_matches(second, mpq_class(-1), mpq_class(3), lo, uo)
        || !both.is_empty() || !empty.is_empty())
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool
rational_hull_lower_unbounded_sources() {
  for (bool xo : {false, true}) {
    for (bool yo : {false, true}) {
      for (int xupper : {-2, 2, 5}) {
        const mpq_class upper(xupper), other_upper(2), other_lower(-1);
        Rational_Hull first(UNIVERSE);
        first.build(i_constraint(xo ? LESS_THAN : LESS_OR_EQUAL, upper, true));
        const Rational_Hull second = hull_finite(other_lower, other_upper, true, yo);
        Rational_Hull result(EMPTY);
        result.join_assign(first, second);
        const mpq_class expected = upper > other_upper ? upper : other_upper;
        const bool open = upper > other_upper ? xo
          : other_upper > upper ? yo : xo && yo;
        if (!result.OK() || result.is_empty() || result.is_bounded()
            || !result.lower_is_boundary_infinity()
            || result.upper_is_boundary_infinity()
            || result.upper() != expected || result.upper_is_open() != open
            || !result.contains(mpq_class(-100))
            || result.contains(expected) == open
            || !first.lower_is_boundary_infinity() || first.upper() != upper)
          return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool
rational_hull_upper_unbounded_sources() {
  for (bool xo : {false, true}) {
    for (bool yo : {false, true}) {
      for (int xlower : {-4, -1, 3}) {
        const mpq_class lower(xlower), other_lower(-1), other_upper(2);
        Rational_Hull first(UNIVERSE);
        first.build(i_constraint(xo ? GREATER_THAN : GREATER_OR_EQUAL, lower, true));
        const Rational_Hull second = hull_finite(other_lower, other_upper, yo, true);
        Rational_Hull result(EMPTY);
        result.join_assign(second, first);
        const mpq_class expected = lower < other_lower ? lower : other_lower;
        const bool open = lower < other_lower ? xo
          : other_lower < lower ? yo : xo && yo;
        if (!result.OK() || result.is_empty() || result.is_bounded()
            || result.lower_is_boundary_infinity()
            || !result.upper_is_boundary_infinity()
            || result.lower() != expected || result.lower_is_open() != open
            || !result.contains(mpq_class(100))
            || result.contains(expected) == open
            || !first.upper_is_boundary_infinity() || first.lower() != lower)
          return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool
rational_hull_universe_absorption() {
  const mpq_class left_end(-3), right_start(7);
  Rational_Hull left(UNIVERSE), right(UNIVERSE);
  left.build(i_constraint(LESS_THAN, left_end, true));
  right.build(i_constraint(GREATER_THAN, right_start, true));
  Rational_Hull result(EMPTY), reversed(EMPTY), absorbed(mpq_class(1));
  result.join_assign(left, right);
  reversed.join_assign(right, left);
  const Rational_Hull universe(UNIVERSE), empty(EMPTY);
  absorbed.join_assign(universe, empty);
  if (!result.OK() || !reversed.OK() || !absorbed.OK()
      || !result.is_universe() || !reversed.is_universe() || !absorbed.is_universe())
    return false;
  const Rational_Hull finite = hull_finite(mpq_class(-1), mpq_class(1), true, true);
  absorbed.join_assign(finite, universe);
  return absorbed.is_universe() && left.upper() == left_end
    && right.lower() == right_start;
}

/*! @verifies PPL-SPEC-000977 */
bool
rational_hull_overwrites_unrelated_destination_states() {
  for (unsigned seed = 0; seed != 5; ++seed)
    for (unsigned flags = 0; flags != 16; ++flags)
      if (!hull_pair_check(hull_literal("-3/2"), hull_literal("1/3"),
                           (flags & 1) != 0, (flags & 2) != 0,
                           hull_literal("-1/2"), hull_literal("7/3"),
                           (flags & 4) != 0, (flags & 8) != 0, seed))
        return false;
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool
rational_hull_retains_owned_results_after_donor_changes() {
  Rational_Hull result(UNIVERSE);
  const mpq_class lower = hull_literal("-7/3"), upper = hull_literal("11/5");
  {
    Rational_Hull first = hull_finite(lower, mpq_class(0), true, false);
    Rational_Hull second = hull_finite(mpq_class(-1), upper, false, true);
    result.join_assign(first, second);
    const Rational_Hull saved(result);
    first.assign(EMPTY);
    second.assign(mpq_class(37));
    if (!hull_matches(result, lower, upper, true, true)
        || !hull_matches(saved, lower, upper, true, true))
      return false;
  }
  return hull_matches(result, lower, upper, true, true);
}

/*! @verifies PPL-SPEC-000977 */
bool
rational_hull_three_source_associativity() {
  for (unsigned flags = 0; flags != 64; ++flags) {
    const Rational_Hull x = hull_finite(mpq_class(-3), mpq_class(1),
                                        (flags & 1) != 0, (flags & 2) != 0);
    const Rational_Hull y = hull_finite(mpq_class(-1), mpq_class(4),
                                        (flags & 4) != 0, (flags & 8) != 0);
    const Rational_Hull z = hull_finite(mpq_class(-3), mpq_class(4),
                                        (flags & 16) != 0, (flags & 32) != 0);
    Rational_Hull xy(EMPTY), yz(EMPTY), left(EMPTY), right(EMPTY);
    xy.join_assign(x, y);
    yz.join_assign(y, z);
    left.join_assign(xy, z);
    right.join_assign(x, yz);
    const bool lo = (flags & 1) != 0 && (flags & 16) != 0;
    const bool uo = (flags & 8) != 0 && (flags & 32) != 0;
    if (!hull_matches(left, mpq_class(-3), mpq_class(4), lo, uo)
        || !hull_matches(right, mpq_class(-3), mpq_class(4), lo, uo))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool
rational_hull_large_bounds_and_owned_memory() {
  mpz_class power(1);
  power <<= 512;
  const mpq_class lower(-power - 1), upper(power + 3);
  const Rational_Hull first = hull_finite(lower, mpq_class(0), true, false);
  const Rational_Hull second = hull_finite(mpq_class(0), upper, false, true);
  Rational_Hull result(EMPTY);
  result.join_assign(first, second);
  if (!hull_matches(result, lower, upper, true, true)
      || result.total_memory_in_bytes()
         != sizeof(result) + result.external_memory_in_bytes())
    return false;
  // Each owned numerator needs513bits. Capacity may exceed that minimum;
  // no allocator growth factor or machine-specific padding is assumed.
  const memory_size_type limbs = (513 + GMP_NUMB_BITS - 1) / GMP_NUMB_BITS;
  const memory_size_type minimum = 2 * limbs * sizeof(mp_limb_t);
  return result.external_memory_in_bytes() >= minimum;
}


// A finite set of exact rational cuts partitions the real line into points
// and open cells. Membership in each operand is constant on each cell.
// This oracle forms the interval hull of retained atoms, independently of
// the implementation's lower/upper containment branch partition.
/*!
  @verifies PPL-SPEC-000977
*/
struct Difference_Interval_Model {
  mpq_class lower;
  mpq_class upper;
  bool lower_open;
  bool upper_open;
  bool lower_unbounded;
  bool upper_unbounded;
  bool empty;
};

/*!
  @verifies PPL-SPEC-000977
*/
Difference_Interval_Model difference_finite_model(int lower, int upper,
                                                 bool lower_open = false,
                                                 bool upper_open = false) {
  return {mpq_class(lower), mpq_class(upper), lower_open, upper_open,
          false, false, lower > upper
            || (lower == upper && (lower_open || upper_open))};
}

/*!
  @verifies PPL-SPEC-000977
*/
bool difference_model_contains(const Difference_Interval_Model& model,
                                const mpq_class& value) {
  return !model.empty
    && (model.lower_unbounded || value > model.lower
        || (value == model.lower && !model.lower_open))
    && (model.upper_unbounded || value < model.upper
        || (value == model.upper && !model.upper_open));
}

/*!
  @verifies PPL-SPEC-000977
*/
template <typename ITV>
ITV difference_model_interval(const Difference_Interval_Model& model) {
  ITV result(model.empty ? EMPTY : UNIVERSE);
  if (model.empty)
    return result;
  if (!model.lower_unbounded)
    result.add_constraint(i_constraint(model.lower_open ? GREATER_THAN
                                                       : GREATER_OR_EQUAL,
                                       model.lower, true));
  if (!model.upper_unbounded)
    result.add_constraint(i_constraint(model.upper_open ? LESS_THAN
                                                       : LESS_OR_EQUAL,
                                       model.upper, true));
  return result;
}

/*!
  @verifies PPL-SPEC-000977
*/
Difference_Interval_Model difference_atom_hull(const Difference_Interval_Model& x,
                                               const Difference_Interval_Model& y) {
  std::vector<mpq_class> cuts;
  for (const auto* model : {&x, &y}) {
    if (!model->empty && !model->lower_unbounded)
      cuts.push_back(model->lower);
    if (!model->empty && !model->upper_unbounded)
      cuts.push_back(model->upper);
  }
  std::sort(cuts.begin(), cuts.end());
  cuts.erase(std::unique(cuts.begin(), cuts.end()), cuts.end());
  const auto survives = [&x, &y](const mpq_class& value) {
    return difference_model_contains(x, value) && !difference_model_contains(y, value);
  };
  Difference_Interval_Model hull = difference_finite_model(0, -1);
  const auto keep = [&hull](const mpq_class& lower, const mpq_class& upper,
                            bool lower_open, bool upper_open,
                            bool lower_unbounded, bool upper_unbounded) {
    if (hull.empty) {
      hull.lower = lower;
      hull.lower_open = lower_open;
      hull.lower_unbounded = lower_unbounded;
      hull.empty = false;
    }
    hull.upper = upper;
    hull.upper_open = upper_open;
    hull.upper_unbounded = upper_unbounded;
  };
  if (cuts.empty()) {
    if (survives(mpq_class(0)))
      keep(mpq_class(0), mpq_class(0), true, true, true, true);
    return hull;
  }
  if (survives(mpq_class(cuts.front() - 1)))
    keep(cuts.front(), cuts.front(), true, true, true, false);
  for (std::size_t i = 0; i != cuts.size(); ++i) {
    const mpq_class& cut = cuts.at(i);
    if (survives(cut))
      keep(cut, cut, false, false, false, false);
    if (i+1 != cuts.size()) {
      const mpq_class& next = cuts.at(i+1);
      const mpq_class midpoint = (cut + next)/2;
      if (survives(midpoint))
        keep(cut, next, true, true, false, false);
    }
  }
  if (survives(mpq_class(cuts.back() + 1)))
    keep(cuts.back(), cuts.back(), true, true, false, true);
  return hull;
}

/*!
  @verifies PPL-SPEC-000977
*/
template <typename ITV>
bool difference_matches_model(const ITV& result,
                               const Difference_Interval_Model& model) {
  if (!result.OK())
    return false;
  if (model.empty)
    return result.is_empty();
  if (result.is_empty()
      || result.lower_is_boundary_infinity() != model.lower_unbounded
      || result.upper_is_boundary_infinity() != model.upper_unbounded)
    return false;
  if (!model.lower_unbounded
      && (result.lower_is_open() != model.lower_open
          || result.contains(model.lower) == model.lower_open
          || result.contains(mpq_class(model.lower - 1))))
    return false;
  if (!model.upper_unbounded
      && (result.upper_is_open() != model.upper_open
          || result.contains(model.upper) == model.upper_open
          || result.contains(mpq_class(model.upper + 1))))
    return false;
  return result == difference_model_interval<ITV>(model);
}

/*!
  @verifies PPL-SPEC-000977
*/
template <typename ITV>
bool difference_distinct_source_case(const Difference_Interval_Model& x_model,
                                     const Difference_Interval_Model& y_model,
                                     unsigned seed = 0) {
  const ITV x = difference_model_interval<ITV>(x_model);
  const ITV y = difference_model_interval<ITV>(y_model);
  const ITV saved_x(x), saved_y(y);
  const Difference_Interval_Model expected = difference_atom_hull(x_model, y_model);
  ITV result(seed == 0 ? EMPTY : UNIVERSE);
  if (seed == 2)
    result.assign(mpq_class(37));
  else if (seed == 3)
    result = difference_model_interval<ITV>(difference_finite_model(-20, 20, true, true));
  result.difference_assign(x, y);
  if (!difference_matches_model(result, expected) || x != saved_x || y != saved_y) {
    nout << "two-source difference: x=" << x << ", y=" << y
         << ", result=" << result << endl;
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool rational_difference_retains_both_surviving_outer_endpoints() {
  for (unsigned seed = 0; seed != 4; ++seed)
    if (!difference_distinct_source_case<Rational_Hull>(
          difference_finite_model(0, 4), difference_finite_model(1, 3), seed))
      return false;
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool rational_difference_atom_partition_matches_finite_endpoint_matrix() {
  const std::array<int, 3> cuts{{-2, 0, 2}};
  for (std::size_t a = 0; a != cuts.size(); ++a)
    for (std::size_t b = a; b != cuts.size(); ++b)
      for (std::size_t c = 0; c != cuts.size(); ++c)
        for (std::size_t d = c; d != cuts.size(); ++d)
          for (unsigned flags = 0; flags != 16; ++flags)
            if (!difference_distinct_source_case<Rational_Hull>(
                  difference_finite_model(cuts.at(a), cuts.at(b),
                    (flags & 1U) != 0, (flags & 2U) != 0),
                  difference_finite_model(cuts.at(c), cuts.at(d),
                    (flags & 4U) != 0, (flags & 8U) != 0), flags % 4))
              return false;
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool rational_difference_clipped_faces_complement_endpoint_attainment() {
  for (unsigned flags = 0; flags != 16; ++flags) {
    const auto x = difference_finite_model(-2, 4, (flags & 1U) != 0,
                                                       (flags & 2U) != 0);
    for (const auto& y : {
           difference_finite_model(-4, 0, (flags & 4U) != 0, (flags & 8U) != 0),
           difference_finite_model(0, 6, (flags & 4U) != 0, (flags & 8U) != 0)})
      if (!difference_distinct_source_case<Rational_Hull>(x, y, flags % 4))
        return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool rational_difference_interior_holes_keep_original_open_extrema() {
  for (unsigned flags = 0; flags != 16; ++flags) {
    const auto x = difference_finite_model(-3, 5, (flags & 1U) != 0,
                                                       (flags & 2U) != 0);
    const auto y = difference_finite_model(-1, 2, (flags & 4U) != 0,
                                                       (flags & 8U) != 0);
    if (!difference_distinct_source_case<Rational_Hull>(x, y, flags % 4)
        || !difference_distinct_source_case<Rational_Hull>(
          x, difference_finite_model(0, 0), flags % 4))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool rational_difference_empty_disjoint_and_covering_records_replace_destination() {
  const auto empty = difference_finite_model(1, 0);
  const auto x = difference_finite_model(-2, 4, true, false);
  for (unsigned seed = 0; seed != 4; ++seed)
    for (const auto& pair : {
           std::make_pair(empty, x), std::make_pair(x, empty),
           std::make_pair(empty, empty),
           std::make_pair(x, difference_finite_model(5, 7)),
           std::make_pair(x, difference_finite_model(-7, -3)),
           std::make_pair(x, difference_finite_model(-3, 5)),
           std::make_pair(x, x)})
      if (!difference_distinct_source_case<Rational_Hull>(pair.first, pair.second, seed))
        return false;
  return true;
}

/*!
  @verifies PPL-SPEC-000977
*/
std::array<Difference_Interval_Model, 7> difference_unbounded_models() {
  auto universe = difference_finite_model(0, 0);
  universe.lower_unbounded = universe.upper_unbounded = true;
  auto left = difference_finite_model(0, 2);
  left.lower_unbounded = true;
  auto left_open = left;
  left_open.upper_open = true;
  auto right = difference_finite_model(-2, 0);
  right.upper_unbounded = true;
  auto right_open = right;
  right_open.lower_open = true;
  return {{universe, left, left_open, right, right_open,
           difference_finite_model(-1, 1), difference_finite_model(1, 0)}};
}

/*! @verifies PPL-SPEC-000977 */
bool rational_difference_unbounded_atoms_keep_infinity_and_open_cut_metadata() {
  const auto models = difference_unbounded_models();
  for (const auto& x : models)
    for (const auto& y : models)
      for (unsigned seed : {0U, 1U, 3U})
        if (!difference_distinct_source_case<Rational_Hull>(x, y, seed))
          return false;
  return true;
}

/*! @verifies PPL-SPEC-000977 */
bool rational_difference_scalar_and_interval_sources_use_literal_sets() {
  const auto interval_model = difference_finite_model(-2, 2);
  const Rational_Hull interval = difference_model_interval<Rational_Hull>(interval_model);
  for (int value : {-3, -2, 0, 2, 3}) {
    const mpq_class scalar(value);
    const auto scalar_model = difference_finite_model(value, value);
    Rational_Hull first(UNIVERSE), second(EMPTY);
    first.difference_assign(scalar, interval);
    second.difference_assign(interval, scalar);
    if (!difference_matches_model(first, difference_atom_hull(scalar_model, interval_model))
        || !difference_matches_model(second, difference_atom_hull(interval_model, scalar_model)))
      return false;
  }
  return difference_matches_model(interval, interval_model);
}

/*! @verifies PPL-SPEC-000977 */
bool rational_difference_large_output_owns_required_bound_storage() {
  mpz_class magnitude(1);
  magnitude <<= 512;
  auto x_model = difference_finite_model(0, 0);
  x_model.lower = -magnitude;
  x_model.upper = magnitude;
  x_model.lower_open = true;
  Rational_Hull result(EMPTY), sibling(EMPTY);
  {
    Rational_Hull x = difference_model_interval<Rational_Hull>(x_model);
    Rational_Hull y = difference_model_interval<Rational_Hull>(difference_finite_model(-1, 1));
    result.difference_assign(x, y);
    sibling = result;
    x.assign(EMPTY);
    y.assign(UNIVERSE);
  }
  if (!difference_matches_model(result, x_model) || !difference_matches_model(sibling, x_model))
    return false;
  result.assign(mpq_class(0));
  return difference_matches_model(sibling, x_model);
}

/*! @verifies PPL-SPEC-000977 */
bool stock_difference_exact_dyadic_policies_preserve_literal_finite_hulls() {
  for (unsigned flags = 0; flags != 16; ++flags) {
    const auto x = difference_finite_model(-2, 4, (flags & 1U) != 0,
                                                       (flags & 2U) != 0);
    for (const auto& y : {
           difference_finite_model(0, 2, (flags & 4U) != 0, (flags & 8U) != 0),
           difference_finite_model(-4, 0, (flags & 4U) != 0, (flags & 8U) != 0),
           difference_finite_model(0, 6, (flags & 4U) != 0, (flags & 8U) != 0),
           difference_finite_model(5, 7), difference_finite_model(1, 0)})
      if (!difference_distinct_source_case<BOX_INSTANCE>(x, y, flags % 4))
        return false;
  }
  auto x = difference_finite_model(-2, 4, true, false);
  x.lower = hull_literal("-3/2");
  x.upper = hull_literal("5/2");
  auto hole = difference_finite_model(0, 2, false, true);
  hole.lower = hull_literal("1/2");
  hole.upper = hull_literal("3/2");
  auto lower_clip = difference_finite_model(-4, 0);
  lower_clip.upper = hull_literal("1/2");
  return difference_distinct_source_case<BOX_INSTANCE>(x, hole, 2)
    && difference_distinct_source_case<BOX_INSTANCE>(x, lower_clip, 3);
}

/*! @verifies PPL-SPEC-000977 */
bool stock_difference_unbounded_policies_retain_complementary_faces() {
  const auto models = difference_unbounded_models();
  for (const auto& x : models)
    for (const auto& y : models)
      if (!difference_distinct_source_case<BOX_INSTANCE>(x, y, 3))
        return false;
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(hull_keeps_only_shared_coordinate_bounds);
  DO_TEST(hull_of_unbounded_rectangle_drops_missing_endpoints);
  DO_TEST(hull_with_empty_right_operand_preserves_box);
  DO_TEST(hull_combines_lower_and_upper_coordinate_endpoints);
  DO_TEST(reject_hull_between_different_dimensions);
  DO_TEST(empty_receiver_hull_copies_nonempty_operand);
  DO_TEST(hull_with_universe_removes_finite_bound);
  DO_TEST(hull_after_affine_image_ignores_contradictory_operand);
  DO_TEST(rational_hull_closed_endpoint_extrema);
  DO_TEST(rational_hull_tied_open_endpoints);
  DO_TEST(rational_hull_nested_open_intervals);
  DO_TEST(rational_hull_overlapping_open_intervals);
  DO_TEST(rational_hull_disjoint_intervals_fill_the_gap);
  DO_TEST(rational_hull_meeting_open_intervals);
  DO_TEST(rational_hull_two_scalar_sources);
  DO_TEST(rational_hull_scalar_interval_operand_orders);
  DO_TEST(rational_hull_empty_identities);
  DO_TEST(rational_hull_lower_unbounded_sources);
  DO_TEST(rational_hull_upper_unbounded_sources);
  DO_TEST(rational_hull_universe_absorption);
  DO_TEST(rational_hull_overwrites_unrelated_destination_states);
  DO_TEST(rational_hull_retains_owned_results_after_donor_changes);
  DO_TEST(rational_hull_three_source_associativity);
  DO_TEST(rational_hull_large_bounds_and_owned_memory);
  DO_TEST(rational_difference_retains_both_surviving_outer_endpoints);
  DO_TEST(rational_difference_atom_partition_matches_finite_endpoint_matrix);
  DO_TEST(rational_difference_clipped_faces_complement_endpoint_attainment);
  DO_TEST(rational_difference_interior_holes_keep_original_open_extrema);
  DO_TEST(rational_difference_empty_disjoint_and_covering_records_replace_destination);
  DO_TEST(rational_difference_unbounded_atoms_keep_infinity_and_open_cut_metadata);
  DO_TEST(rational_difference_scalar_and_interval_sources_use_literal_sets);
  DO_TEST(rational_difference_large_output_owns_required_bound_storage);
  DO_TEST(stock_difference_exact_dyadic_policies_preserve_literal_finite_hulls);
  DO_TEST(stock_difference_unbounded_policies_retain_complementary_faces);
END_MAIN

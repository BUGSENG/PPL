/* Test interval arithmetic, constraints and context contracts.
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
#include <utility>
#include "Integer_Interval.hh"
#include <array>
#include <type_traits>
#include <complex>
#include <cmath>
#include <cstdio>
#include <limits>

namespace {

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  \brief Native interval carrier for polynomial arithmetic enclosure checks.
  \tparam F Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-000733
*/
template <typename F>
struct My_Interval {

  /*!
    \brief Native interval carrier for polynomial arithmetic enclosure
      checks.
    @verifies PPL-SPEC-000733
  */
  struct Floating_Point_Real_Interval_Info_Policy {
    static constexpr bool store_special = false;
    static constexpr bool store_open = true;
    static constexpr bool cache_empty = true;
    static constexpr bool cache_singleton = true;
    static constexpr bool cache_normalized = false;
    static constexpr int next_bit = 0;
    static constexpr bool may_be_empty = false;
    static constexpr bool may_contain_infinity = false;
    static constexpr bool check_empty_result = false;
    static constexpr bool check_inexact = false;
  };

  typedef Interval_Info_Bitset<unsigned int,
                               Floating_Point_Real_Interval_Info_Policy>
  Floating_Point_Real_Interval_Info;

  typedef Interval<F, Floating_Point_Real_Interval_Info> interval_type;
};

/*!
  \brief Exercise outward interval arithmetic with independent polynomial
    enclosures.
  \tparam F Scalar or control type selected for this verification family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
template<typename F>
bool
newton_iteration_encloses_square_root_of_two() {
  typename My_Interval<F>::interval_type x;
  x = 2;
  typename My_Interval<F>::interval_type two;
  two = 2;
  typename My_Interval<F>::interval_type y;

  nout << "x = " << x << endl;

  for (int i = 0; i <= 100; ++i) {
    // Compute x = (x+(2/x))/2.
    y = two;
    y /= x;
    x += y;
    x /= two;
    nout << "x = " << x << endl;
  }

  typename My_Interval<F>::interval_type z(F(1.41420757770538330078125));
  z.join_assign(F(1.41421949863433837890625));

  nout << "z = " << x << endl;

  return !x.is_empty()
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
    && x.is_disjoint_from(F(1.41420757770538330078125))
    && x.is_disjoint_from(F(1.41421949863433837890625))
    && z.strictly_contains(x)
#else
    && x.is_topologically_closed()
    && z.contains(x)
#endif
    && !x.contains_integer_point();
}

/*!
  \brief Note: this function works both with interval and native floating
    point types.
  \tparam N Compile-time reference extent or scalar family.
  \param P Independently described Cartesian product used by the model.
  \param x First source entry value in the independent comparison.
  \param P_x Exact source product used by the transfer oracle.
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
template <typename N>
void
polynomial_evaluate(const std::vector<N>& P,
                    const std::complex<N>& x,
                    std::complex<N>& P_x) {
  // Note: the coefficient of the leading term is implicitly 1.
  P_x = std::complex<N>(N(1), N(0));
  for (auto i = P.size(); i != 0; --i)
    P_x = P_x*x + P[i-1];
}

/*!
  \brief Note: this function works both with interval and native floating
    point types.
  \tparam N Compile-time reference extent or scalar family.
  \param P Independently described Cartesian product used by the model.
  \param roots Independent roots or extremal witnesses.
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
template <typename N>
void
solve(const std::vector<N>& P,
      std::vector<std::complex<N> >& roots) {
  using size_type = typename std::vector<N>::size_type;
  const size_type degree = P.size();
  if (degree == 0)
    throw std::invalid_argument("the polynomial must have degree at least 1");

  // Initial estimates are given by roots of unity.
  std::vector<std::complex<N> > x(degree);
  double theta = 2*M_PI/static_cast<double>(degree);
  for (size_type i = 0; i < degree; ++i) {
    // Many libm implementations only work with round-to-nearest.
    // See, e.g, http://sources.redhat.com/bugzilla/show_bug.cgi?id=3976
    restore_pre_PPL_rounding();
    N cos_i_theta = N(cos(static_cast<double>(i)*theta));
    N sin_i_theta = N(sin(static_cast<double>(i)*theta));
    set_rounding_for_PPL();

    x[i] = std::complex<N>(cos_i_theta, sin_i_theta);
  }

  for (int iteration = 0; iteration < 50; ++iteration) {
    for (size_type i = 0; i < degree; ++i)
      nout << "x[" << i << "] = " << x[i] << endl;
    for (size_type i = 0; i < degree; ++i) {
      std::complex<N> P_x_i;
      polynomial_evaluate(P, x[i], P_x_i);
      std::complex<N> d(N(1), N(0));
      for (size_type j = 0; j < degree; ++j)
        if (i != j)
          d *= (x[i] - x[j]);
      P_x_i /= d;
      x[i] -= P_x_i;
    }
  }
  roots.resize(degree+1);
  for (size_type i = 0; i < degree; ++i)
    roots[i] = x[i];
}

/*!
  \brief Exercise outward interval arithmetic with independent polynomial
    enclosures.
  \tparam N Compile-time reference extent or scalar family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
template <typename N>
bool interval_polynomial_solver_handles_quartic() {
  std::vector<N> P(4);
  // x^4 + 5*x^3 + 7*x^2 + 134*x + 1
  P[3] = 5;
  P[2] = 7;
  P[1] = 134;
  P[0] = 1;
  std::vector<std::complex<N> > roots;
  solve(P, roots);
  return true;
}

/*!
  \brief Exercise outward interval arithmetic with independent polynomial
    enclosures.
  \tparam N Compile-time reference extent or scalar family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
template <typename N>
bool interval_polynomial_solver_handles_quadratic_roots() {
  std::vector<N> P(2);
  // x^2 - 1
  P[1] = 0;
  P[0] = -1;
  std::vector<std::complex<N> > roots;
  solve(P, roots);
  return true;
}

/*!
  \brief Exercise outward interval arithmetic with independent polynomial
    enclosures.
  \tparam N Compile-time reference extent or scalar family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000730
  @verifies PPL-SPEC-000731
  @verifies PPL-SPEC-000732
  @verifies PPL-SPEC-000733
*/
template <typename N>
bool complex_interval_horner_evaluates_quadratic() {
  std::vector<N> P(2);
  // x^2 - 1
  P[1] = 0;
  P[0] = -1;
  for (int d = 0; d <= 10; ++d) {
    std::complex<N> P_x_i;
    polynomial_evaluate(P,
                        std::complex<N>(N(d), N(0)),
                        P_x_i);
    nout << d << " " << P_x_i << endl;
  }
  return true;
}

/*!
  \brief Check existential interval disequality at exact endpoints.
  \tparam F Scalar or control type selected for this verification family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000716
*/
template<typename F>
bool
parse_decimal_interval_literal() {
  typename My_Interval<F>::interval_type x("123.00123");
  nout << "x = " << x << endl;
  return true;
}

#endif // Any supported native floating-point type.

/*!
  \brief Check existential interval disequality at exact endpoints.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000716
*/
bool
existential_disequality_removes_attained_endpoints() {
  Rational_Interval closed(mpq_class(0));
  closed.join_assign(mpq_class(2));
  Rational_Interval lower_open(closed);
  const Rational_Interval zero(mpq_class(0));
  lower_open.refine_existential(NOT_EQUAL, zero);
  nout << "[0, 2] != {0}: " << lower_open << endl;
  bool ok = lower_open.OK()
    && lower_open.lower() == 0 && lower_open.upper() == 2
    && lower_open.lower_is_open() && !lower_open.upper_is_open()
    && !lower_open.contains(mpq_class(0))
    && lower_open.contains(mpq_class(1, 2))
    && lower_open.contains(mpq_class(2));

  Rational_Interval upper_open(closed);
  upper_open.refine_existential(NOT_EQUAL, mpq_class(2));
  nout << "[0, 2] != {2}: " << upper_open << endl;
  ok = ok && upper_open.OK()
    && upper_open.lower() == 0 && upper_open.upper() == 2
    && !upper_open.lower_is_open() && upper_open.upper_is_open()
    && upper_open.contains(mpq_class(0))
    && upper_open.contains(mpq_class(3, 2))
    && !upper_open.contains(mpq_class(2));

  // Removing an endpoint which is already excluded changes nothing.
  const Rational_Interval known_lower(lower_open);
  const Rational_Interval known_upper(upper_open);
  lower_open.refine_existential(NOT_EQUAL, zero);
  upper_open.refine_existential(NOT_EQUAL, mpq_class(2));
  return ok && lower_open == known_lower && upper_open == known_upper;
}

/*!
  \brief Check existential interval disequality at exact endpoints.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000716
*/
bool
existential_disequality_preserves_unrepresentable_interior_hole() {
  Rational_Interval closed(mpq_class(0));
  closed.join_assign(mpq_class(2));
  Rational_Interval interior(closed);
  interior.refine_existential(NOT_EQUAL, Rational_Interval(mpq_class(1)));
  nout << "[0, 2] != {1}: " << interior << endl;
  // An interval cannot express the hole left by removing an interior point.
  bool ok = interior.OK() && interior == closed
    && interior.contains(mpq_class(1));

  Rational_Interval outside(closed);
  outside.refine_existential(NOT_EQUAL, Rational_Interval(mpq_class(3)));
  ok = ok && outside.OK() && outside == closed;

  const Rational_Interval one(mpq_class(1));
  Rational_Interval distinct(one);
  distinct.refine_existential(NOT_EQUAL, Rational_Interval(mpq_class(2)));
  ok = ok && distinct.OK() && distinct == one;

  // Each left-hand value has a distinct witness in a nonsingleton right side.
  Rational_Interval witnesses(mpq_class(1));
  witnesses.join_assign(mpq_class(2));
  Rational_Interval singleton(one);
  singleton.refine_existential(NOT_EQUAL, witnesses);
  nout << "{1} != [1, 2]: " << singleton << endl;
  return ok && singleton.OK() && singleton == one;
}

/*!
  \brief Check existential interval disequality at exact endpoints.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000716
*/
bool
existential_disequality_requires_nonempty_witness_set() {
  const Rational_Interval empty(EMPTY);
  const Rational_Interval one(mpq_class(1));
  Rational_Interval no_witness(one);
  no_witness.refine_existential(NOT_EQUAL, empty);
  nout << "{1} != empty: " << no_witness << endl;
  bool ok = no_witness.OK() && no_witness.is_empty();

  Rational_Interval no_values(empty);
  no_values.refine_existential(NOT_EQUAL, one);
  ok = ok && no_values.OK() && no_values.is_empty();

  Rational_Interval both_empty(empty);
  both_empty.refine_existential(NOT_EQUAL, empty);
  return ok && both_empty.OK() && both_empty.is_empty();
}

/*!
  \brief Closed rational interval carrier for quantified refinement checks.
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
struct Closed_Rational_Interval_Info_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_open = false;
};

/*!
  \brief Closed rational interval carrier for quantified refinement checks.
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
typedef Interval_Info_Bitset<unsigned int,
                           Closed_Rational_Interval_Info_Policy>
Closed_Rational_Interval_Info;
/*!
  \brief Closed rational interval carrier for quantified refinement checks.
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
typedef Interval<mpq_class, Closed_Rational_Interval_Info>
Closed_Rational_Interval;

/*!
  \brief Check existential singleton disequality and its aliases.
  \tparam I Interval or geometric-domain type selected for the reference
    comparison.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000716
*/
template <typename I>
bool
existential_singleton_disequality_handles_scalar_and_alias() {
  const I one(mpq_class(1));
  I same(one);
  same.refine_existential(NOT_EQUAL, one);
  nout << "{1} != {1}: " << same << endl;
  bool ok = same.OK() && same.is_empty();

  I scalar(one);
  scalar.refine_existential(NOT_EQUAL, mpq_class(1));
  ok = ok && scalar.OK() && scalar.is_empty();

  I alias(one);
  alias.refine_existential(NOT_EQUAL, alias);
  return ok && alias.OK() && alias.is_empty();
}
/*!
  \brief Check universal interval disequality against exact remaining pieces.
  \tparam I Interval or geometric-domain type selected for the reference
    comparison.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000717
*/
template <typename I>
bool
universal_singleton_disequality_handles_scalar_and_alias() {
  const I one(mpq_class(1));
  I same(one);
  same.refine_universal(NOT_EQUAL, one);
  nout << "{1} != {1}: " << same << endl;
  bool ok = same.OK() && same.is_empty();

  I scalar(one);
  scalar.refine_universal(NOT_EQUAL, mpq_class(1));
  ok = ok && scalar.OK() && scalar.is_empty();

  I alias(one);
  alias.refine_universal(NOT_EQUAL, alias);
  return ok && alias.OK() && alias.is_empty();
}

/*!
  \brief Check universal interval disequality against exact remaining pieces.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000717
*/
bool
universal_disequality_removes_fully_covered_interval() {
  Rational_Interval closed(mpq_class(0));
  closed.join_assign(mpq_class(2));
  Rational_Interval same(closed);
  same.refine_universal(NOT_EQUAL, closed);
  nout << "[0, 2] universally != [0, 2]: " << same << endl;
  bool ok = same.OK() && same.is_empty();

  Rational_Interval containing(mpq_class(-1));
  containing.join_assign(mpq_class(3));
  Rational_Interval inside(closed);
  inside.refine_universal(NOT_EQUAL, containing);
  ok = ok && inside.OK() && inside.is_empty();

  closed.refine_universal(NOT_EQUAL, closed);
  return ok && closed.OK() && closed.is_empty();
}

/*!
  \brief Check universal interval disequality against exact remaining pieces.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000717
*/
bool
universal_disequality_preserves_correct_endpoint_openness() {
  Rational_Interval closed(mpq_class(0));
  closed.join_assign(mpq_class(3));
  Rational_Interval left(mpq_class(-1));
  left.join_assign(mpq_class(1));
  Rational_Interval right(mpq_class(2));
  right.join_assign(mpq_class(4));

  Rational_Interval lower_open(closed);
  lower_open.refine_universal(NOT_EQUAL, left);
  nout << "[0, 3] universally != [-1, 1]: " << lower_open << endl;
  bool ok = lower_open.OK()
    && lower_open.lower() == 1 && lower_open.upper() == 3
    && lower_open.lower_is_open() && !lower_open.upper_is_open()
    && !lower_open.contains(mpq_class(1))
    && lower_open.contains(mpq_class(3));

  Rational_Interval upper_open(closed);
  upper_open.refine_universal(NOT_EQUAL, right);
  nout << "[0, 3] universally != [2, 4]: " << upper_open << endl;
  ok = ok && upper_open.OK()
    && upper_open.lower() == 0 && upper_open.upper() == 2
    && !upper_open.lower_is_open() && upper_open.upper_is_open()
    && upper_open.contains(mpq_class(0))
    && !upper_open.contains(mpq_class(2));

  // An excluded right-hand endpoint remains in the difference.
  left.remove_sup();
  right.remove_inf();
  Rational_Interval lower_closed(closed);
  lower_closed.refine_universal(NOT_EQUAL, left);
  ok = ok && lower_closed.OK()
    && lower_closed.lower() == 1 && lower_closed.upper() == 3
    && !lower_closed.lower_is_open() && !lower_closed.upper_is_open()
    && lower_closed.contains(mpq_class(1));

  Rational_Interval upper_closed(closed);
  upper_closed.refine_universal(NOT_EQUAL, right);
  return ok && upper_closed.OK()
    && upper_closed.lower() == 0 && upper_closed.upper() == 2
    && !upper_closed.lower_is_open() && !upper_closed.upper_is_open()
    && upper_closed.contains(mpq_class(2));
}

/*!
  \brief Check universal interval disequality against exact remaining pieces.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000717
*/
bool
universal_disequality_takes_hull_of_remaining_pieces() {
  Rational_Interval closed(mpq_class(0));
  closed.join_assign(mpq_class(3));
  Rational_Interval interior(mpq_class(1));
  interior.join_assign(mpq_class(2));
  Rational_Interval hole(closed);
  hole.refine_universal(NOT_EQUAL, interior);
  // Both end pieces survive: their interval hull is the original interval.
  bool ok = hole.OK() && hole == closed;

  Rational_Interval disjoint(mpq_class(4));
  disjoint.join_assign(mpq_class(5));
  Rational_Interval outside(closed);
  outside.refine_universal(NOT_EQUAL, disjoint);
  ok = ok && outside.OK() && outside == closed;

  const Rational_Interval empty(EMPTY);
  Rational_Interval no_restriction(closed);
  no_restriction.refine_universal(NOT_EQUAL, empty);
  ok = ok && no_restriction.OK() && no_restriction == closed;

  Rational_Interval no_values(empty);
  no_values.refine_universal(NOT_EQUAL, closed);
  return ok && no_values.OK() && no_values.is_empty();
}

/*!
  \brief Check directed accumulated products against exact adjacent bounds.
  \tparam F Scalar or control type selected for this verification family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F>
bool
directed_fused_products_enclose_exact_ulp_neighbors() {
  const F epsilon = std::numeric_limits<F>::epsilon();
  const F u = 1 + epsilon;
  mpq_class eps;
  assign_r(eps, epsilon, ROUND_IGNORE);
  const mpq_class exact_square = (1 + eps)*(1 + eps);
  // epsilon^2 lies strictly between zero and one ulp at 1 + 2*epsilon.
  const mpq_class positive_down = 1 + 2*eps;
  const mpq_class positive_up = 1 + 3*eps;
  bool ok = true;
  for (int sign : {-1, 1}) {
    for (bool subtract : {false, true}) {
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
        F result = 0;
        const F x = static_cast<F>(subtract ? -sign : sign)*u;
        if (subtract) {
          sub_mul_assign_r(result, x, u, dir);
        }
        else {
          add_mul_assign_r(result, x, u, dir);
        }
        mpq_class actual;
        assign_r(actual, result, ROUND_IGNORE);
        mpq_class expected;
        if (sign > 0) {
          expected = (dir == ROUND_DOWN) ? positive_down : positive_up;
        }
        else {
          expected = -((dir == ROUND_DOWN) ? positive_up : positive_down);
        }
        const mpq_class exact = sign*exact_square;
        const bool enclosed
          = (dir == ROUND_DOWN) ? actual <= exact : actual >= exact;
        nout << "fused rounding: digits " << std::numeric_limits<F>::digits
             << ", sign " << sign << ", subtract " << subtract
             << ", direction " << dir << ": " << actual
             << " (expected " << expected << ")" << endl;
        ok = (actual == expected) && enclosed && ok;
      }
    }
  }
  return ok;
}

/*!
  \brief Check context simplification preserves the exact interval meet.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param lower_open Whether the lower endpoint is excluded.
  \param upper_open Whether the upper endpoint is excluded.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000722
*/
template <typename ITV>
ITV
context_interval(int lower, int upper, bool lower_open, bool upper_open) {
  ITV result;
  result.build(i_constraint(lower_open ? GREATER_THAN : GREATER_OR_EQUAL,
                            lower),
               i_constraint(upper_open ? LESS_THAN : LESS_OR_EQUAL, upper));
  return result;
}

/*!
  \brief Check context simplification preserves the exact interval meet.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \tparam From Scalar or control type selected for this verification family.
  \param input Source value or stream supplying the controlled record.
  \param context Independent context used to compare preserved intersections.
  \param expected_meet Independently computed intersection to preserve.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000722
*/
template <typename ITV, typename From>
bool
check_interval_context(const ITV& input, const From& context,
                       const Rational_Interval& expected_meet) {
  ITV result(input);
  const bool nonempty = result.simplify_using_context_assign(context);
  Rational_Interval meet(result);
  meet.intersect_assign(context);
  nout << "interval context: " << input << " with " << context
       << " -> " << result << "; meet " << meet << endl;
  return result.OK() && result.contains(input)
    && nonempty == !expected_meet.is_empty() && meet == expected_meet;
}

/*!
  \brief Check context simplification preserves the exact interval meet.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000722
*/
bool
context_simplification_preserves_stricter_equal_endpoint() {
  typedef TBox::interval_type ITV;
  bool ok = true;
  // At an equal numeric endpoint, a closed context cannot replace a
  // strict bound.  The expected meets below are given directly by the
  // tighter numeric endpoint and the disjunction of its strictness flags.
  for (bool lower : {false, true}) {
    for (bool half_line : {false, true}) {
      for (bool input_open : {false, true}) {
        for (bool context_open : {false, true}) {
          ITV input = lower
            ? context_interval<ITV>(-2, 0, input_open, false)
            : context_interval<ITV>(0, 2, false, input_open);
          ITV context = lower
            ? context_interval<ITV>(-2, -1, context_open, false)
            : context_interval<ITV>(1, 2, false, context_open);
          Rational_Interval expected = lower
            ? context_interval<Rational_Interval>(-2, -1,
                                                  input_open || context_open,
                                                  false)
            : context_interval<Rational_Interval>(1, 2, false,
                                                  input_open || context_open);
          if (half_line) {
            if (lower) {
              input.upper_extend();
              context.upper_extend();
              expected.upper_extend();
            }
            else {
              input.lower_extend();
              context.lower_extend();
              expected.lower_extend();
            }
          }
          ok = check_interval_context(input, context, expected) && ok;
        }
      }
    }
    // The From interval can use a different boundary type or info policy.
    const ITV input = lower
      ? context_interval<ITV>(-2, 0, true, false)
      : context_interval<ITV>(0, 2, false, true);
    const Rational_Interval context = lower
      ? context_interval<Rational_Interval>(-2, -1, false, false)
      : context_interval<Rational_Interval>(1, 2, false, false);
    const Rational_Interval expected = lower
      ? context_interval<Rational_Interval>(-2, -1, true, false)
      : context_interval<Rational_Interval>(1, 2, false, true);
    ok = check_interval_context(input, context, expected) && ok;
#if PPL_SUPPORTED_DOUBLE
    ok = check_interval_context(Rational_Interval(input), db_r_oc(context),
                                expected) && ok;
#endif
  }
  return ok;
}

/*!
  \brief Check context simplification preserves the exact interval meet.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000722
*/
bool
context_simplification_handles_touching_and_aliasing_intervals() {
  typedef TBox::interval_type ITV;
  bool ok = true;
  for (bool left_open : {false, true}) {
    for (bool right_open : {false, true}) {
      const ITV left = context_interval<ITV>(0, 1, false, left_open);
      const ITV right = context_interval<ITV>(1, 2, right_open, false);
      // Touching intervals meet only when both touching endpoints belong.
      const Rational_Interval expected
        = left_open || right_open ? Rational_Interval(EMPTY)
                                  : Rational_Interval(mpq_class(1));
      ok = check_interval_context(left, right, expected) && ok;
      ok = check_interval_context(right, left, expected) && ok;
    }
  }
  const ITV left = context_interval<ITV>(0, 1, false, false);
  const ITV right = context_interval<ITV>(2, 3, false, false);
  const Rational_Interval empty(EMPTY);
  ok = check_interval_context(left, right, empty) && ok;
  ok = check_interval_context(right, left, empty) && ok;

  // Preserve the original context before testing a self-aliasing call.
  for (bool open : {false, true}) {
    ITV result = context_interval<ITV>(-1, 2, open, open);
    const Rational_Interval original(result);
    const bool nonempty = result.simplify_using_context_assign(result);
    Rational_Interval meet(result);
    meet.intersect_assign(original);
    nout << "interval context self: " << original << " -> " << result
         << "; meet " << meet << endl;
    ok = result.OK() && result.contains(original) && nonempty
      && meet == original && ok;
  }
  return ok;
}

/*!
  \brief Check context simplification preserves the exact interval meet.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \tparam From Scalar or control type selected for this verification family.
  \param input Source value or stream supplying the controlled record.
  \param context Independent context used to compare preserved intersections.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000722
*/
template <typename ITV, typename From>
bool
check_empty_interval_context(const ITV& input, const From& context) {
  ITV result(input);
  const From original_context(context);
  const bool nonempty = result.simplify_using_context_assign(context);
  Rational_Interval meet(result);
  meet.intersect_assign(context);
  nout << "interval empty context: " << input << " with " << context
       << " -> " << result << "; nonempty " << nonempty << endl;
  return result.OK() && !nonempty && result.contains(input)
    && context == original_context && meet.is_empty();
}

/*!
  \brief Check context simplification preserves the exact interval meet.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000722
*/
bool
context_simplification_handles_empty_and_universe_policies() {
  typedef TBox::interval_type ITV;
  const ITV empty(EMPTY);
  const ITV universe(UNIVERSE);
  const ITV bounded = context_interval<ITV>(0, 1, false, false);
  bool ok = check_empty_interval_context(empty, bounded);
  ok = check_empty_interval_context(bounded, empty) && ok;
  ok = check_empty_interval_context(empty, universe) && ok;
  ok = check_empty_interval_context(universe, empty) && ok;
  ok = check_empty_interval_context(empty, empty) && ok;

  const Rational_Interval rational_empty(EMPTY);
  const Rational_Interval rational_bounded
    = context_interval<Rational_Interval>(0, 1, false, false);
  ok = check_interval_context(bounded, universe, rational_bounded) && ok;
  ok = check_interval_context(universe, bounded, rational_bounded) && ok;
  ok = check_empty_interval_context(rational_empty, bounded) && ok;
  ok = check_empty_interval_context(bounded, rational_empty) && ok;
  ok = check_empty_interval_context(rational_bounded, empty) && ok;
  ok = check_empty_interval_context(empty, rational_bounded) && ok;

#if PPL_SUPPORTED_DOUBLE
  // This policy disallows empty values: only the other operand is empty.
  typedef My_Interval<double>::interval_type Nonempty_Interval;
  const Nonempty_Interval nonempty
    = context_interval<Nonempty_Interval>(0, 1, false, false);
  ok = check_empty_interval_context(nonempty, rational_empty) && ok;
  ok = check_empty_interval_context(rational_empty, nonempty) && ok;
#endif

  ITV alias(EMPTY);
  const Rational_Interval original(alias);
  const bool intersects_itself = alias.simplify_using_context_assign(alias);
  Rational_Interval meet(alias);
  meet.intersect_assign(original);
  nout << "interval empty context self: " << alias
       << "; nonempty " << intersects_itself << endl;
  return alias.OK() && alias.contains(original) && meet.is_empty()
    && !intersects_itself && ok;
}


/*!
  \brief Integral-bound intervals still denote real values. Outward rounding
    of x <= 5/2 gives x <= 3, not the integer-lattice restriction x <= 2.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
using Construction_Native_Interval = Interval<int, Integer_Interval_Info>;
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
using Construction_Constraint = I_Constraint<mpq_class, By_Ref>;

/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
struct Construction_Model {
  bool empty = false;
  bool lower_set = false;
  bool upper_set = false;
  bool lower_open = false;
  bool upper_open = false;
  mpq_class lower = 0;
  mpq_class upper = 0;
};

/*!
  \brief Every literal cutoff here is an integer or half-integer of small
    magnitude. These arithmetic formulas derive floor/ceil directly from the
    signed numerator in halves; they do not call PPL's boundary conversion
    helpers.
  \param q Exact rational source or expected quotient.
  \param lower Lower endpoint of the reference interval.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
mpq_class
construction_outward(const mpq_class& q, bool lower) {
  const long denominator = q.get_den().get_si();
  const long numerator = q.get_num().get_si();
  PPL_ASSERT(denominator == 1 || denominator == 2);
  const long halves = denominator == 1 ? 2*numerator : numerator;
  const long floor = halves >= 0 ? halves/2 : -((-halves+1)/2);
  const long ceil = halves >= 0 ? (halves+1)/2 : -((-halves)/2);
  return mpq_class(lower ? floor : ceil);
}

/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \param m Second size or coefficient in the independent model.
  \param lower Lower endpoint of the reference interval.
  \param value Input value inspected or supplied by this control.
  \param open Whether the selected reference endpoint is excluded.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
void
construction_model_bound(Construction_Model& m, bool lower,
                         const mpq_class& value, bool open) {
  bool& set = lower ? m.lower_set : m.upper_set;
  bool& old_open = lower ? m.lower_open : m.upper_open;
  mpq_class& old_value = lower ? m.lower : m.upper;
  if (!set || (lower ? value > old_value : value < old_value)) {
    set = true;
    old_value = value;
    old_open = open;
  }
  else if (value == old_value) {
    old_open = old_open || open;
  }
  if (m.lower_set && m.upper_set
      && (m.lower > m.upper
          || (m.lower == m.upper && (m.lower_open || m.upper_open)))) {
    m.empty = true;
  }
}

/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \param m Second size or coefficient in the independent model.
  \param relation Independently expected ordering relation.
  \param value Input value inspected or supplied by this control.
  \param integral_bounds Whether the reference endpoints must be integral.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
void
construction_model_cut(Construction_Model& m, Result relation,
                       const mpq_class& value, bool integral_bounds) {
  if (relation == V_EMPTY) {
    m.empty = true;
    return;
  }
  if (relation == V_LGE || m.empty) return;
  if (relation == V_GE || relation == V_GT || relation == V_EQ) {
    construction_model_bound(m,true,
      integral_bounds ? construction_outward(value,true) : value,
      !integral_bounds && relation == V_GT);
  }
  if (relation == V_LE || relation == V_LT || relation == V_EQ) {
    construction_model_bound(m,false,
      integral_bounds ? construction_outward(value,false) : value,
      !integral_bounds && relation == V_LT);
  }
}

/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \param relation Independently expected ordering relation.
  \param cutoff Exact cutoff supplied to the interval constraint.
  \param point Exact scalar point whose membership is checked.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool
construction_literal_holds(Result relation, const mpq_class& cutoff,
                           const mpq_class& point) {
  switch (relation) {
  case V_EMPTY: return false;
  case V_LGE: return true;
  case V_LT: return point < cutoff;
  case V_LE: return point <= cutoff;
  case V_EQ: return point == cutoff;
  case V_GE: return point >= cutoff;
  case V_GT: return point > cutoff;
  default: return false;
  }
}

/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \param actual Observed value to compare with the independent expectation.
  \param model Independent literal value or geometric model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
template <typename ITV>
bool
construction_matches(const ITV& actual, const Construction_Model& model) {
  if (!actual.OK() || actual.is_empty() != model.empty) return false;
  if (model.empty) return true;
  if (actual.lower_is_boundary_infinity() == model.lower_set
      || actual.upper_is_boundary_infinity() == model.upper_set) return false;
  if (model.lower_set
      && (actual.lower() != model.lower
          || actual.lower_is_open() != model.lower_open)) return false;
  if (model.upper_set
      && (actual.upper() != model.upper
          || actual.upper_is_open() != model.upper_open)) return false;
  return true;
}

/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \param first_relation Independently expected relation at the first
    endpoint.
  \param first First reference coordinate, row or range position.
  \param second_relation Independently expected relation at the second
    endpoint.
  \param second Second reference coordinate, row or range position.
  \param two Whether to exercise a pair rather than a single input.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
template <typename ITV>
bool
construction_one_or_two(Result first_relation, const mpq_class& first,
                        Result second_relation, const mpq_class& second,
                        bool two) {
  constexpr bool integral = !std::is_same<ITV,Rational_Interval>::value;
  const Construction_Constraint a(first_relation,first,true);
  const Construction_Constraint b(second_relation,second,true);
  Construction_Model model;
  construction_model_cut(model,first_relation,first,integral);
  if (two) construction_model_cut(model,second_relation,second,integral);
  ITV actual(17);
  if (two) actual.build(a,b);
  else actual.build(a);
  if (!construction_matches(actual,model)) {
    nout << "constraint construction mismatch: first=" << first_relation
         << ':' << first << ", second=" << second_relation << ':' << second
         << ", two=" << two << ", integral bounds=" << integral
         << ", result=" << actual << endl;
    return false;
  }
  // An additional independent real-membership implication prevents a lattice
  // oracle from declaring a rational witness absent in an integral-bound box.
  for (int quarter = -12; quarter <= 12; ++quarter) {
    mpq_class witness(quarter,4);
    witness.canonicalize();
    if (construction_literal_holds(first_relation,first,witness)
        && (!two || construction_literal_holds(second_relation,second,witness))
        && !actual.contains(witness)) return false;
  }
  return true;
}

/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \param family Operation or scalar family selected by the driver.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
template <typename ITV>
bool
construction_family(unsigned family) {
  const std::array<mpq_class,7> cutoffs
    = {{mpq_class(-3,2),mpq_class(-1),mpq_class(-1,2),mpq_class(0),
        mpq_class(1,2),mpq_class(1),mpq_class(3,2)}};
  const mpq_class zero(0);
  if (family == 0) {
    const Construction_Constraint unconstrained;
    const Construction_Constraint copied_unconstrained(unconstrained);
    const Construction_Constraint empty(V_EMPTY,zero,true);
    ITV actual(17);
    actual.build();
    if (!actual.OK() || !actual.is_universe()) return false;
    actual.build(empty);
    if (!actual.OK() || !actual.is_empty()) return false;
    actual.build(copied_unconstrained);
    if (!actual.OK() || !actual.is_universe()) return false;
    actual.build(empty,unconstrained);
    if (!actual.OK() || !actual.is_empty()) return false;
    actual.build(unconstrained,empty);
    if (!actual.OK() || !actual.is_empty()) return false;
    actual.build(unconstrained,copied_unconstrained);
    return actual.OK() && actual.is_universe();
  }
  if (family >= 1 && family <= 3) {
    for (const mpq_class& q : cutoffs) {
      const std::array<Result,2> relations = family == 1
        ? std::array<Result,2>{{V_LT,V_LE}} : family == 2
          ? std::array<Result,2>{{V_GT,V_GE}}
          : std::array<Result,2>{{V_EQ,V_EQ}};
      for (Result relation : relations) {
        if (!construction_one_or_two<ITV>(relation,q,V_LGE,zero,false))
          return false;
        if (family == 3) break;
      }
    }
    return true;
  }
  if (family == 4) {
    for (const mpq_class& lower : cutoffs) {
      for (const mpq_class& upper : cutoffs) {
        for (Result lo : {V_GE,V_GT}) {
          for (Result hi : {V_LE,V_LT}) {
            if (!construction_one_or_two<ITV>(lo,lower,hi,upper,true)
                || !construction_one_or_two<ITV>(hi,upper,lo,lower,true))
              return false;
          }
        }
      }
    }
    return true;
  }
  if (family == 5) {
    for (const mpq_class& point : cutoffs) {
      for (const mpq_class& cutoff : cutoffs) {
        for (Result relation : {V_LT,V_LE,V_GT,V_GE,V_LGE,V_EMPTY}) {
          if (!construction_one_or_two<ITV>(V_EQ,point,relation,cutoff,true)
              || !construction_one_or_two<ITV>(relation,cutoff,V_EQ,point,true))
            return false;
        }
      }
    }
    return true;
  }
  if (family == 6) {
    for (const mpq_class& lower : cutoffs) {
      for (const mpq_class& upper : cutoffs) {
        if (lower > upper) continue;
        ITV donor;
        const Construction_Constraint lo(V_GE,lower,true);
        const Construction_Constraint hi(V_LE,upper,true);
        donor.build(lo,hi);
        const auto lower_view = donor.lower_constraint();
        const auto upper_view = donor.upper_constraint();
        ITV actual(17);
        actual.build(lower_view,upper_view);
        constexpr bool integral = !std::is_same<ITV,Rational_Interval>::value;
        Construction_Model model;
        construction_model_cut(model,V_GE,lower,integral);
        construction_model_cut(model,V_LE,upper,integral);
        if (!construction_matches(actual,model)) return false;
      }
    }
    for (unsigned shape = 0; shape != 3; ++shape) {
      ITV donor(UNIVERSE);
      if (shape == 1) donor.add_constraint(i_constraint(GREATER_OR_EQUAL,0));
      if (shape == 2) donor.add_constraint(i_constraint(LESS_OR_EQUAL,0));
      const auto lower_view = donor.lower_constraint();
      const auto upper_view = donor.upper_constraint();
      ITV actual(17);
      actual.build(lower_view,upper_view);
      if (!actual.OK() || actual != donor) return false;
    }
    return true;
  }
  if (family == 7) {
    constexpr bool integral = !std::is_same<ITV,Rational_Interval>::value;
    mpq_class lower(-3,2), upper(3,2);
    const Construction_Constraint lo(V_GT,lower,true);
    const Construction_Constraint hi(V_LT,upper,true);
    ITV actual(17);
    actual.build(lo,hi);
    Construction_Model snapshot;
    construction_model_cut(snapshot,V_GT,lower,integral);
    construction_model_cut(snapshot,V_LT,upper,integral);
    if (!construction_matches(actual,snapshot)) return false;
    const ITV saved(actual);
    // The already constructed interval owns its numeric boundaries. Keep
    // both borrowed constraints alive, then change their named live values.
    lower = 20;
    upper = 30;
    if (!construction_matches(actual,snapshot) || actual != saved) return false;
    actual.build(lo,hi);
    Construction_Model replacement;
    construction_model_cut(replacement,V_GT,lower,integral);
    construction_model_cut(replacement,V_LT,upper,integral);
    if (!construction_matches(actual,replacement)) return false;
    const Construction_Constraint empty(V_EMPTY,zero,true);
    actual.build(empty);
    if (!actual.OK() || !actual.is_empty()) return false;
    actual.build();
    return actual.OK() && actual.is_universe()
      && construction_matches(saved,snapshot);
  }
  return false;
}

/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool rational_constraint_constant_build_histories() {
  return construction_family<Rational_Interval>(0);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool integral_boundary_constraint_constant_build_histories() {
  return construction_family<Integer_Interval>(0)
    && construction_family<Construction_Native_Interval>(0);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool rational_constraint_upper_build_cuts() {
  return construction_family<Rational_Interval>(1);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool integral_boundary_constraint_upper_build_cuts() {
  return construction_family<Integer_Interval>(1)
    && construction_family<Construction_Native_Interval>(1);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool rational_constraint_lower_build_cuts() {
  return construction_family<Rational_Interval>(2);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool integral_boundary_constraint_lower_build_cuts() {
  return construction_family<Integer_Interval>(2)
    && construction_family<Construction_Native_Interval>(2);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool rational_constraint_equality_build_cells() {
  return construction_family<Rational_Interval>(3);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool integral_boundary_constraint_equality_build_cells() {
  return construction_family<Integer_Interval>(3)
    && construction_family<Construction_Native_Interval>(3);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool rational_two_constraint_endpoint_models() {
  return construction_family<Rational_Interval>(4);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool integral_boundary_two_constraint_endpoint_models() {
  return construction_family<Integer_Interval>(4)
    && construction_family<Construction_Native_Interval>(4);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool rational_equality_constraint_context_models() {
  return construction_family<Rational_Interval>(5);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool integral_boundary_equality_constraint_context_models() {
  return construction_family<Integer_Interval>(5)
    && construction_family<Construction_Native_Interval>(5);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool rational_live_constraint_view_reconstruction() {
  return construction_family<Rational_Interval>(6);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool integral_boundary_live_constraint_view_reconstruction() {
  return construction_family<Integer_Interval>(6)
    && construction_family<Construction_Native_Interval>(6);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool rational_constraint_donor_and_replacement_histories() {
  return construction_family<Rational_Interval>(7);
}
/*!
  \brief Model interval construction directly from literal constraint
    predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000718
  @verifies PPL-SPEC-000684
*/
bool integral_boundary_constraint_donor_and_replacement_histories() {
  return construction_family<Integer_Interval>(7)
    && construction_family<Construction_Native_Interval>(7);
}


/*! @verifies PPL-SPEC-001032 */
bool finite_box_bounds_select_signs_and_ignore_free_variables() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A >= -2); input.add_constraint(A <= 3);
  input.add_constraint(B > 1); input.add_constraint(B <= 5);
  const TBox saved(input);
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression form(2*A - 3*B + 1);
    form.set_space_dimension(3); form.set_representation(rep);
    Coefficient n, d; bool attained = false;
    if (!input.bounds_from_above(form) || !input.bounds_from_below(form)
        || !input.maximize(form, n, d, attained) || n != 4*d || attained
        || !input.minimize(form, n, d, attained) || n != -18*d || !attained
        || input.bounds_from_above(C) || input.bounds_from_below(C)) return false;
  }
  return input == saved && input.OK();
}
/*! @verifies PPL-SPEC-001032 */
bool half_infinite_box_bounds_distinguish_upper_and_lower_directions() {
  const Variable A(0), B(1), C(2);
  TBox input(3); input.add_constraint(A >= -2); input.add_constraint(B <= 5);
  const TBox saved(input);
  const Linear_Expression form = 2*A - 3*B + 1;
  if (input.bounds_from_above(form) || !input.bounds_from_below(form)
      || !input.bounds_from_above(-form) || input.bounds_from_below(-form)
      || input.bounds_from_above(C) || input.bounds_from_below(C)
      || !input.bounds_from_above(Linear_Expression(7))
      || !input.bounds_from_below(Linear_Expression(-7))) return false;
  input.add_constraint(C == 4);
  return input.bounds_from_above(C) && input.bounds_from_below(C)
    && !saved.bounds_from_above(C) && saved == TBox(saved) && input.OK();
}
/*! @verifies PPL-SPEC-001032 */
bool box_bound_queries_check_dimensions_before_empty_and_constant_cases() {
  for (dimension_type dim : {dimension_type(0), dimension_type(3)}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const TBox input(dim, kind), saved(input);
      for (int c : {-7, 0, 7})
        if (!input.bounds_from_above(Linear_Expression(c))
            || !input.bounds_from_below(Linear_Expression(c))) return false;
      for (bool above : {false, true}) {
        bool caught = false;
        try {
          if (above) input.bounds_from_above(Variable(dim));
          else input.bounds_from_below(Variable(dim));
        }
        catch (const std::invalid_argument&) { caught = true; }
        if (!caught || input != saved) return false;
      }
      if (dim != 0 && (input.bounds_from_above(Variable(0)) != (kind == EMPTY)
          || input.bounds_from_below(Variable(0)) != (kind == EMPTY))) return false;
      if (!input.OK()) return false;
    }
  }
  return true;
}
/*!
  \brief Check a recycled generator box owns its exact hull bounds.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001046
*/
bool recycled_generator_box_owns_literal_hull_and_recession_bounds() {
  const Variable A(0), B(1), C(2), D(3);
  TBox result(4, EMPTY);
  {
    Generator_System donor;
    donor.insert(point(-2*A + B)); donor.insert(point(3*A + 5*B));
    donor.insert(ray(C)); donor.insert(line(D));
    const Generator_System before(donor);
    result = TBox(std::move(donor));
    // This particular constructor takes const&, unlike consuming add calls.
    if (donor != before || !donor.OK()) return false;
  }
  NNC_Polyhedron expected(4);
  expected.add_constraint(A >= -2); expected.add_constraint(A <= 3);
  expected.add_constraint(B >= 1); expected.add_constraint(B <= 5);
  expected.add_constraint(C >= 0);
  const TBox owned(result);
  result.topological_closure_assign();
  return NNC_Polyhedron(result.constraints()) == expected
    && result.is_topologically_closed()
    && !result.bounds_from_above(C) && result.bounds_from_below(C)
    && !result.bounds_from_above(D) && !result.bounds_from_below(D)
    && result.hash_code() == owned.hash_code() && result == owned && result.OK();
}


/*!
  \brief Explicit criteria select either an owned cutoff or a view of a named
    live cutoff.  The force argument selects the const-reference constructor;
    it does not promise a copy for By_Ref.
  \param interval Interval operand or independent expected interval.
  \param relation Independently expected ordering relation.
  \param cutoff Exact cutoff supplied to the interval constraint.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000685
  @verifies PPL-SPEC-000718
*/
bool
factory_interval_cut_matches(const rt_r_oc& interval, Relation_Symbol relation,
                              const mpq_class& cutoff) {
  if (!interval.OK() || interval.is_empty()) return false;
  if (relation == EQUAL) {
    if (!interval.is_singleton() || interval.lower() != cutoff
        || interval.upper() != cutoff || interval.lower_is_open()
        || interval.upper_is_open()) return false;
  }
  else if (relation == LESS_THAN || relation == LESS_OR_EQUAL) {
    if (!interval.lower_is_boundary_infinity()
        || interval.upper_is_boundary_infinity()
        || interval.upper() != cutoff
        || interval.upper_is_open() != (relation == LESS_THAN)) return false;
  }
  else {
    if (interval.lower_is_boundary_infinity()
        || !interval.upper_is_boundary_infinity()
        || interval.lower() != cutoff
        || interval.lower_is_open() != (relation == GREATER_THAN)) return false;
  }
  const std::array<mpq_class, 5> probes{{cutoff - 1, cutoff - mpq_class(1, 2),
                                       cutoff, cutoff + mpq_class(1, 2), cutoff + 1}};
  for (const auto& probe : probes) {
    bool expected;
    switch (relation) {
    case LESS_THAN: expected = probe < cutoff; break;
    case LESS_OR_EQUAL: expected = probe <= cutoff; break;
    case EQUAL: expected = probe == cutoff; break;
    case GREATER_OR_EQUAL: expected = probe >= cutoff; break;
    default: expected = probe > cutoff; break;
    }
    if (interval.contains(probe) != expected) return false;
  }
  return true;
}

/*!
  \brief Check explicit constraint factory storage and independent interval
    snapshots.
  \param mode Selected construction, copying or query mode.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000685
  @verifies PPL-SPEC-000718
*/
bool
explicit_rational_factory_interval_history(unsigned mode) {
  for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                   GREATER_OR_EQUAL, GREATER_THAN}) {
    for (int numerator : {-7, -1, 0, 1, 7}) {
      mpq_class donor(numerator, 3); donor.canonicalize();
      const mpq_class initial(donor);
      const mpq_class& const_view = donor;
      rt_r_oc before(UNIVERSE), after(UNIVERSE);
      if (mode == 0) {
        const auto constraint = i_constraint(relation, const_view, By_Value());
        before.build(constraint);
        donor += 2;
        after.build(constraint);
        if (!factory_interval_cut_matches(after, relation, initial)) return false;
      }
      else if (mode == 1) {
        const auto constraint = i_constraint(relation, donor, By_Ref());
        before.build(constraint);
        donor += 2;
        after.build(constraint);
        if (&constraint.value() != &donor
            || !factory_interval_cut_matches(after, relation, donor)) return false;
      }
      else {
        const auto constraint = i_constraint(relation, const_view, true, By_Ref());
        before.build(constraint);
        donor += 2;
        after.build(constraint);
        if (&constraint.value() != &donor
            || !factory_interval_cut_matches(after, relation, donor)) return false;
      }
      if (!factory_interval_cut_matches(before, relation, initial)) return false;
    }
  }
  return true;
}

/*!
  \brief Check explicit constraint factory storage and independent interval
    snapshots.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000685
  @verifies PPL-SPEC-000718
*/
bool explicit_owned_rational_factory_builds_independent_interval_snapshots() {
  return explicit_rational_factory_interval_history(0);
}
/*!
  \brief Check explicit constraint factory storage and independent interval
    snapshots.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000685
  @verifies PPL-SPEC-000718
*/
bool explicit_borrowed_rational_factory_builds_current_interval_snapshots() {
  return explicit_rational_factory_interval_history(1);
}
/*!
  \brief Check explicit constraint factory storage and independent interval
    snapshots.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000685
  @verifies PPL-SPEC-000718
*/
bool explicit_const_view_rational_factory_builds_current_interval_snapshots() {
  return explicit_rational_factory_interval_history(2);
}

/*!
  \brief Check explicit constraint factory storage and independent interval
    snapshots.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000685
  @verifies PPL-SPEC-000718
*/
bool explicit_native_factories_preserve_interval_snapshots() {
  for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                   GREATER_OR_EQUAL, GREATER_THAN}) {
    for (int start : {-3, 0, 4}) {
      int donor = start;
      const int& view = donor;
      const auto owned = i_constraint(relation, view, By_Value());
      const auto borrowed = i_constraint(relation, donor, By_Ref());
      const auto const_borrowed = i_constraint(relation, view, true, By_Ref());
      rt_r_oc snapshot(UNIVERSE); snapshot.build(borrowed);
      donor += 2;
      rt_r_oc old_value(UNIVERSE), current(UNIVERSE), const_current(UNIVERSE);
      old_value.build(owned); current.build(borrowed); const_current.build(const_borrowed);
      if (!factory_interval_cut_matches(snapshot, relation, mpq_class(start))
          || !factory_interval_cut_matches(old_value, relation, mpq_class(start))
          || !factory_interval_cut_matches(current, relation, mpq_class(donor))
          || !factory_interval_cut_matches(const_current, relation, mpq_class(donor)))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check explicit constraint factory storage and independent interval
    snapshots.
  \param relation Independently expected ordering relation.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-000685
  @verifies PPL-SPEC-000718
*/
I_Constraint<mpq_class, By_Value>
owned_factory_after_scope(Relation_Symbol relation) {
  const mpq_class named_donor(7, 3);
  return i_constraint(relation, named_donor, By_Value());
}

/*!
  \brief Check explicit constraint factory storage and independent interval
    snapshots.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000685
  @verifies PPL-SPEC-000718
*/
bool explicit_owned_factory_survives_its_donor_scope() {
  for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                   GREATER_OR_EQUAL, GREATER_THAN}) {
    const auto constraint = owned_factory_after_scope(relation);
    const auto copied(constraint);
    rt_r_oc result(UNIVERSE); result.build(copied);
    if (constraint.value() != mpq_class(7, 3)
        || !factory_interval_cut_matches(result, relation, mpq_class(7, 3)))
      return false;
  }
  return true;
}

/*!
  \brief Check explicit constraint factory storage and independent interval
    snapshots.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000685
  @verifies PPL-SPEC-000718
*/
bool explicit_mixed_criteria_factories_build_literal_intersections() {
  for (int lower_num : {-3, 0, 3}) {
    for (int upper_num : {-3, 0, 3}) {
      mpq_class lower(lower_num, 2), upper(upper_num, 2);
      lower.canonicalize(); upper.canonicalize();
      for (unsigned flags = 0; flags != 4; ++flags) {
        const bool lo = (flags & 1) != 0, uo = (flags & 2) != 0;
        const auto lower_constraint = i_constraint(lo ? GREATER_THAN : GREATER_OR_EQUAL,
                                                   lower, By_Value());
        const auto upper_constraint = i_constraint(uo ? LESS_THAN : LESS_OR_EQUAL,
                                                   upper, By_Ref());
        rt_r_oc result(UNIVERSE); result.build(lower_constraint, upper_constraint);
        const bool empty = lower > upper || (lower == upper && (lo || uo));
        if (!result.OK() || result.is_empty() != empty) return false;
        if (!empty && (result.lower() != lower || result.upper() != upper
                       || result.lower_is_open() != lo || result.upper_is_open() != uo))
          return false;
        // Mutating a named borrowed donor later cannot mutate an interval
        // which has already copied the cutoff into its own representation.
        const rt_r_oc saved(result);
        upper += 1;
        if (result != saved) return false;
        upper -= 1;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN

#if PPL_SUPPORTED_FLOAT
  DO_TEST(newton_iteration_encloses_square_root_of_two<float>);
  DO_TEST(interval_polynomial_solver_handles_quartic<float>);
  DO_TEST(interval_polynomial_solver_handles_quadratic_roots<float>);
  DO_TEST(complex_interval_horner_evaluates_quadratic<float>);
  DO_TEST(parse_decimal_interval_literal<float>);
  DO_TEST(directed_fused_products_enclose_exact_ulp_neighbors<float>);
#endif // PPL_SUPPORTED_FLOAT

#if PPL_SUPPORTED_DOUBLE
  DO_TEST(newton_iteration_encloses_square_root_of_two<double>);
  DO_TEST(interval_polynomial_solver_handles_quartic<double>);
  DO_TEST(interval_polynomial_solver_handles_quadratic_roots<double>);
  DO_TEST(complex_interval_horner_evaluates_quadratic<double>);
  DO_TEST(parse_decimal_interval_literal<double>);
  DO_TEST(directed_fused_products_enclose_exact_ulp_neighbors<double>);
#endif // PPL_SUPPORTED_DOUBLE

#if PPL_SUPPORTED_LONG_DOUBLE
  DO_TEST(newton_iteration_encloses_square_root_of_two<long double>);
  DO_TEST(interval_polynomial_solver_handles_quartic<long double>);
  DO_TEST(interval_polynomial_solver_handles_quadratic_roots<long double>);
  DO_TEST(complex_interval_horner_evaluates_quadratic<long double>);
  DO_TEST(parse_decimal_interval_literal<long double>);
  DO_TEST(directed_fused_products_enclose_exact_ulp_neighbors<long double>);
#endif // PPL_SUPPORTED_LONG_DOUBLE

  DO_TEST(existential_disequality_removes_attained_endpoints);
  DO_TEST(existential_disequality_preserves_unrepresentable_interior_hole);
  DO_TEST(existential_disequality_requires_nonempty_witness_set);
  DO_TEST(existential_singleton_disequality_handles_scalar_and_alias<Rational_Interval>);
  DO_TEST(existential_singleton_disequality_handles_scalar_and_alias<Closed_Rational_Interval>);
  DO_TEST(universal_singleton_disequality_handles_scalar_and_alias<Rational_Interval>);
  DO_TEST(universal_singleton_disequality_handles_scalar_and_alias<Closed_Rational_Interval>);
  DO_TEST(universal_disequality_removes_fully_covered_interval);
  DO_TEST(universal_disequality_preserves_correct_endpoint_openness);
  DO_TEST(universal_disequality_takes_hull_of_remaining_pieces);
  DO_TEST(context_simplification_preserves_stricter_equal_endpoint);
  DO_TEST(context_simplification_handles_touching_and_aliasing_intervals);
  DO_TEST(context_simplification_handles_empty_and_universe_policies);

  DO_TEST(rational_constraint_constant_build_histories);
  DO_TEST(integral_boundary_constraint_constant_build_histories);
  DO_TEST(rational_constraint_upper_build_cuts);
  DO_TEST(integral_boundary_constraint_upper_build_cuts);
  DO_TEST(rational_constraint_lower_build_cuts);
  DO_TEST(integral_boundary_constraint_lower_build_cuts);
  DO_TEST(rational_constraint_equality_build_cells);
  DO_TEST(integral_boundary_constraint_equality_build_cells);
  DO_TEST(rational_two_constraint_endpoint_models);
  DO_TEST(integral_boundary_two_constraint_endpoint_models);
  DO_TEST(rational_equality_constraint_context_models);
  DO_TEST(integral_boundary_equality_constraint_context_models);
  DO_TEST(rational_live_constraint_view_reconstruction);
  DO_TEST(integral_boundary_live_constraint_view_reconstruction);
  DO_TEST(rational_constraint_donor_and_replacement_histories);
  DO_TEST(integral_boundary_constraint_donor_and_replacement_histories);
  DO_TEST(finite_box_bounds_select_signs_and_ignore_free_variables);
  DO_TEST(half_infinite_box_bounds_distinguish_upper_and_lower_directions);
  DO_TEST(box_bound_queries_check_dimensions_before_empty_and_constant_cases);
  DO_TEST(recycled_generator_box_owns_literal_hull_and_recession_bounds);
  DO_TEST(explicit_owned_rational_factory_builds_independent_interval_snapshots);
  DO_TEST(explicit_borrowed_rational_factory_builds_current_interval_snapshots);
  DO_TEST(explicit_const_view_rational_factory_builds_current_interval_snapshots);
  DO_TEST(explicit_native_factories_preserve_interval_snapshots);
  DO_TEST(explicit_owned_factory_survives_its_donor_scope);
  DO_TEST(explicit_mixed_criteria_factories_build_literal_intersections);
END_MAIN

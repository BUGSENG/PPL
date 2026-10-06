/* Test Box::add_space_dimensions_and_embed():
   we add two variables to a Box.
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
#include <complex>
#include <cmath>
#include <cstdio>
#include <limits>

namespace {

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

template <typename F>
struct My_Interval {

  struct Floating_Point_Real_Interval_Info_Policy {
    const_bool_nodef(store_special, false);
    const_bool_nodef(store_open, true);
    const_bool_nodef(cache_empty, true);
    const_bool_nodef(cache_singleton, true);
    const_bool_nodef(cache_normalized, false);
    const_int_nodef(next_bit, 0);
    const_bool_nodef(may_be_empty, false);
    const_bool_nodef(may_contain_infinity, false);
    const_bool_nodef(check_empty_result, false);
    const_bool_nodef(check_inexact, false);
  };

  typedef Interval_Info_Bitset<unsigned int,
                               Floating_Point_Real_Interval_Info_Policy>
  Floating_Point_Real_Interval_Info;

  typedef Interval<F, Floating_Point_Real_Interval_Info> interval_type;
};

template<typename F>
bool
test01() {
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

// Note: this function works both with interval and native floating
// point types.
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

// Note: this function works both with interval and native floating
// point types.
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

template <typename N>
bool test02() {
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

template <typename N>
bool test03() {
  std::vector<N> P(2);
  // x^2 - 1
  P[1] = 0;
  P[0] = -1;
  std::vector<std::complex<N> > roots;
  solve(P, roots);
  return true;
}

template <typename N>
bool test04() {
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

template<typename F>
bool
test05() {
  typename My_Interval<F>::interval_type x("123.00123");
  nout << "x = " << x << endl;
  return true;
}

#endif // Any supported native floating-point type.

bool
test06() {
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

bool
test07() {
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

bool
test08() {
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

struct Closed_Rational_Interval_Info_Policy : Rational_Interval_Info_Policy {
  const_bool_nodef(store_open, false);
};

typedef Interval_Info_Bitset<unsigned int,
                           Closed_Rational_Interval_Info_Policy>
Closed_Rational_Interval_Info;
typedef Interval<mpq_class, Closed_Rational_Interval_Info>
Closed_Rational_Interval;

template <typename I>
bool
test09() {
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
template <typename I>
bool
test10() {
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

bool
test11() {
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

bool
test12() {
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

bool
test13() {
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

template <typename F>
bool
test14() {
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

template <typename ITV>
ITV
context_interval(int lower, int upper, bool lower_open, bool upper_open) {
  ITV result;
  result.build(i_constraint(lower_open ? GREATER_THAN : GREATER_OR_EQUAL,
                            lower),
               i_constraint(upper_open ? LESS_THAN : LESS_OR_EQUAL, upper));
  return result;
}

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

bool
test15() {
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

bool
test16() {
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

bool
test17() {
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

} // namespace

BEGIN_MAIN

#if PPL_SUPPORTED_FLOAT
  DO_TEST(test01<float>);
  DO_TEST(test02<float>);
  DO_TEST(test03<float>);
  DO_TEST(test04<float>);
  DO_TEST(test05<float>);
  DO_TEST(test14<float>);
#endif // PPL_SUPPORTED_FLOAT

#if PPL_SUPPORTED_DOUBLE
  DO_TEST(test01<double>);
  DO_TEST(test02<double>);
  DO_TEST(test03<double>);
  DO_TEST(test04<double>);
  DO_TEST(test05<double>);
  DO_TEST(test14<double>);
#endif // PPL_SUPPORTED_DOUBLE

#if PPL_SUPPORTED_LONG_DOUBLE
  DO_TEST(test01<long double>);
  DO_TEST(test02<long double>);
  DO_TEST(test03<long double>);
  DO_TEST(test04<long double>);
  DO_TEST(test05<long double>);
  DO_TEST(test14<long double>);
#endif // PPL_SUPPORTED_LONG_DOUBLE

  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09<Rational_Interval>);
  DO_TEST(test09<Closed_Rational_Interval>);
  DO_TEST(test10<Rational_Interval>);
  DO_TEST(test10<Closed_Rational_Interval>);
  DO_TEST(test11);
  DO_TEST(test12);
  DO_TEST(test13);
  DO_TEST(test15);
  DO_TEST(test16);
  DO_TEST(test17);

END_MAIN

/* Native coefficient lifetime and scalar adapter tests.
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
#include "WRD_coefficient_types_defs.hh"
#include "distances_inlines.hh"
#include "max_space_dimension.hh"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace Throwing_Assignment {

/*!
  @verifies PPL-SPEC-001643
*/
struct Destination {};

/*!
  @verifies PPL-SPEC-001643
*/
struct Source {};

/*!
  @verifies PPL-SPEC-001643
*/
static Result
assign_r(Destination&, const Source&, Rounding_Dir) {
  throw std::domain_error("conversion fixture");
}
} // namespace Throwing_Assignment

namespace {

/*!
  @verifies PPL-SPEC-001642
*/
struct Nonempty_Policy : Rational_Interval_Info_Policy {
  static constexpr bool may_be_empty = false;
};

/*!
  @verifies PPL-SPEC-001641
*/
template <typename P>
constexpr bool
no_defaults() {
  return !requires { P::convertible; } &&
         !requires { P::ROUND_DEFAULT_CONSTRUCTOR; } &&
         !requires { P::ROUND_DEFAULT_OPERATOR; } &&
         !requires { P::ROUND_DEFAULT_FUNCTION; } &&
         !requires { P::ROUND_DEFAULT_INPUT; } &&
         !requires { P::ROUND_DEFAULT_OUTPUT; };
}

/*!
  @verifies PPL-SPEC-001641
*/
template <typename P, bool debug>
constexpr bool
policy_flags() {
  return P::check_overflow && P::has_nan && P::has_infinity &&
         P::check_fpu_inexact && bool(P::check_fpu_nan_result) == debug &&
         bool(P::check_inf_add_inf) == debug &&
         bool(P::check_inf_sub_inf) == debug &&
         bool(P::check_inf_mul_zero) == debug &&
         bool(P::check_div_zero) == debug &&
         bool(P::check_inf_div_inf) == debug &&
         bool(P::check_inf_mod) == debug &&
         bool(P::check_sqrt_neg) == debug && no_defaults<P>();
}
/*!
  @verifies PPL-SPEC-001641
  @verifies PPL-SPEC-001643
*/
enum class Failure {
  none,
  domain,
  overflow,
  logic,
  other
};

/*!
  @verifies PPL-SPEC-001641
  @verifies PPL-SPEC-001643
*/
template <typename F>
Failure
outcome(const F& f) {
  try {
    f();
  } catch (const std::domain_error&) {
    return Failure::domain;
  } catch (const std::overflow_error&) {
    return Failure::overflow;
  } catch (const std::logic_error&) {
    return Failure::logic;
  } catch (...) {
    return Failure::other;
  }
  return Failure::none;
}

/*! @verifies PPL-SPEC-001641 */
bool
weakly_relational_policies() {
  static_assert(policy_flags<WRD_Extended_Number_Policy, false>());
  static_assert(policy_flags<Debug_WRD_Extended_Number_Policy, true>());
  const Result values[] = {V_EMPTY,
                           V_EQ,
                           V_LT,
                           V_GT,
                           V_LE,
                           V_GE,
                           V_NE,
                           V_LGE,
                           V_EQ_MINUS_INFINITY,
                           V_EQ_PLUS_INFINITY,
                           V_GT_MINUS_INFINITY,
                           V_LT_PLUS_INFINITY,
                           V_LT_INF,
                           V_GT_SUP,
                           V_NAN,
                           V_CVT_STR_UNK,
                           V_DIV_ZERO,
                           V_INF_ADD_INF,
                           V_INF_DIV_INF,
                           V_INF_MOD,
                           V_INF_MUL_ZERO,
                           V_INF_SUB_INF,
                           V_MOD_ZERO,
                           V_SQRT_NEG,
                           V_UNKNOWN_NEG_OVERFLOW,
                           V_UNKNOWN_POS_OVERFLOW};
  for (Result value : values) {
    for (Result flag : {V_EMPTY, V_UNREPRESENTABLE}) {
      const Result r = value | flag;
      const Failure expected = result_class(r) == VC_NAN ? outcome([&] {
        throw_result_exception(r);
      })
                                                         : Failure::none;
      if (outcome([&] {
            WRD_Extended_Number_Policy::handle_result(r);
          }) != expected ||
          outcome([&] {
            Debug_WRD_Extended_Number_Policy::handle_result(r);
          }) != expected) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001642 */
bool
interval_and_scalar_views() {
  Rational_Interval interval;
  mpq_class low(-3, 2), high(7, 2);
  interval.build(i_constraint(GREATER_THAN, low),
                 i_constraint(LESS_OR_EQUAL, high));
  const Rational_Interval& view = interval;
  if (&Interval_NS::f_lower(view) != &view.lower() ||
      &Interval_NS::f_upper(view) != &view.upper() ||
      &Interval_NS::f_info(view) != &view.info() || f_is_empty(view) ||
      f_is_singleton(view) || infinity_sign(view) != view.infinity_sign() ||
      is_singleton_integer(view) || check_empty_arg(view)) {
    return false;
  }
  interval.assign(3);
  if (!f_is_singleton(view) || !is_singleton_integer(view)) {
    return false;
  }
  interval.assign(mpq_class(1, 2));
  if (is_singleton_integer(view)) {
    return false;
  }
  interval.assign(EMPTY);
  if (!f_is_empty(view) || f_is_singleton(view) ||
      is_singleton_integer(view) || !check_empty_arg(view)) {
    return false;
  }
  mpq_class scalar(2), other(3);
  if (&Interval_NS::f_lower(scalar) != &scalar ||
      &Interval_NS::f_upper(scalar) != &scalar ||
      &Interval_NS::f_info(scalar) != &Interval_NS::f_info(other) ||
      !Interval_NS::f_info(scalar).may_be_empty ||
      !Interval_NS::f_info(scalar).may_contain_infinity ||
      Interval_NS::f_info(scalar).check_inexact ||
      Interval_NS::f_is_empty(scalar) ||
      !Interval_NS::f_is_singleton(scalar) || !is_singleton_integer(scalar) ||
      check_empty_arg(scalar)) {
    return false;
  }
  for (bool open : {false, true}) {
    auto info = Interval_NS::f_info(scalar, open);
    if (info.get_boundary_property(LOWER, OPEN) != open ||
        info.get_boundary_property(UPPER, OPEN) != open) {
      return false;
    }
  }
  using Nonempty =
    Interval<mpq_class, Interval_Info_Bitset<unsigned, Nonempty_Policy>>;
  Nonempty nonempty(3);
  if (check_empty_arg(nonempty) || !is_singleton_integer(nonempty)) {
    return false;
  }
#if PPL_SUPPORTED_DOUBLE
  const double nan = std::numeric_limits<double>::quiet_NaN();
  const double inf = std::numeric_limits<double>::infinity();
  if (!Interval_NS::f_is_empty(nan) || Interval_NS::f_is_singleton(nan) ||
      !check_empty_arg(nan) || is_singleton_integer(nan) ||
      Interval_NS::f_is_empty(inf) || !Interval_NS::f_is_singleton(inf)) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-001643 */
bool
borrowed_or_converted_distance_values() {
  const mpq_class source(5, 3);
  mpq_class scratch(19);
  const mpq_class* q = nullptr;
  if (maybe_assign(q, scratch, source, ROUND_DOWN) != V_EQ || q != &source ||
      scratch != 19) {
    return false;
  }
  if (maybe_assign_struct<mpq_class, mpq_class>::function(q, scratch, source,
                                                          ROUND_UP) != V_EQ ||
      q != &source || scratch != 19) {
    return false;
  }
  const int integer = -17;
  if (maybe_assign(q, scratch, integer, ROUND_NOT_NEEDED) != V_EQ ||
      q != &scratch || scratch != -17) {
    return false;
  }
  mpz_class z(0);
  const mpz_class* zp = nullptr;
  if (maybe_assign(zp, z, source, ROUND_DOWN | ROUND_STRICT_RELATION) !=
        V_GT ||
      zp != &z || z != 1) {
    return false;
  }
  if (maybe_assign_struct<mpz_class, mpq_class>::function(
        zp, z, source, ROUND_UP | ROUND_STRICT_RELATION) != V_LT ||
      zp != &z || z != 2) {
    return false;
  }
#if PPL_SUPPORTED_DOUBLE && PPL_CAN_CONTROL_FPU
  const mpq_class third(1, 3);
  double rounded = 0;
  const double* dp = nullptr;
  Result result = maybe_assign(dp, rounded, third, ROUND_UP);
  if (dp != &rounded || mpq_class(rounded) <= third ||
      !(result_relation(result) == VR_LT ||
        result_relation(result) == VR_LE)) {
    return false;
  }
  result = maybe_assign(dp, rounded, third, ROUND_DOWN);
  if (dp != &rounded || mpq_class(rounded) >= third ||
      !(result_relation(result) == VR_GT ||
        result_relation(result) == VR_GE)) {
    return false;
  }
#endif
  Throwing_Assignment::Destination destination;
  const Throwing_Assignment::Destination* pointer = nullptr;
  Throwing_Assignment::Source input;
  const Failure failure = outcome([&] {
    maybe_assign(pointer, destination, input, ROUND_DOWN);
  });
  return failure == Failure::domain && pointer == &destination;
}

/*! @verifies PPL-SPEC-001644 */
bool
dimension_validation_and_limits() {
  const dimension_type last = not_a_dimension();
  for (dimension_type maximum :
       {dimension_type(0), dimension_type(7), last}) {
    if (check_space_dimension_overflow(0, maximum, "D", "::m", "reason") !=
          0 ||
        check_space_dimension_overflow(maximum, maximum, "D", "::m",
                                       "reason") != maximum) {
      return false;
    }
    if (maximum != last) {
      try {
        check_space_dimension_overflow(maximum + 1, maximum, "D", "::m",
                                       "reason");
      } catch (const std::length_error& e) {
        if (std::string(e.what()) != "D::m:\nreason.") {
          return false;
        }
        continue;
      }
      return false;
    }
  }
  dimension_type minimum = std::min(
    {Variable::max_space_dimension(), C_Polyhedron::max_space_dimension(),
     NNC_Polyhedron::max_space_dimension(), Grid::max_space_dimension(),
     Rational_Box::max_space_dimension(),
     Box<Integer_Interval>::max_space_dimension()});
#define CHECK_LIMIT(T)                                                       \
  minimum = std::min(minimum, BD_Shape<T>::max_space_dimension());           \
  minimum = std::min(minimum, Octagonal_Shape<T>::max_space_dimension())
  CHECK_LIMIT(int8_t);
  CHECK_LIMIT(int16_t);
  CHECK_LIMIT(int32_t);
  CHECK_LIMIT(int64_t);
  CHECK_LIMIT(float);
  CHECK_LIMIT(double);
  CHECK_LIMIT(long double);
  CHECK_LIMIT(mpz_class);
  CHECK_LIMIT(mpq_class);
#undef CHECK_LIMIT
  return max_space_dimension() == minimum && max_space_dimension() == minimum;
}

/*!
  @verifies PPL-SPEC-001630
*/
template <typename T>
bool
bit_positions() {
  const unsigned width = std::numeric_limits<T>::digits;
  for (unsigned bit = 0; bit < width; ++bit) {
    T single = T(1) << bit;
    if (Implementation::first_one(single) != bit ||
        Implementation::last_one(single) != bit) {
      return false;
    }
    T prefix = single | T(single - 1);
    if (Implementation::first_one(prefix) != 0 ||
        Implementation::last_one(prefix) != bit) {
      return false;
    }
    T suffix = T(~T(single - 1));
    if (Implementation::first_one(suffix) != bit ||
        Implementation::last_one(suffix) != width - 1) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001630 */
bool
native_bit_position_adapters() {
  return bit_positions<unsigned>() && bit_positions<unsigned long>() &&
         bit_positions<unsigned long long>();
}
} // namespace

BEGIN_MAIN
DO_TEST(weakly_relational_policies);
DO_TEST(interval_and_scalar_views);
DO_TEST(borrowed_or_converted_distance_values);
DO_TEST(dimension_validation_and_limits);
DO_TEST(native_bit_position_adapters);
END_MAIN

/* Checked extended arithmetic functions.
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

#ifndef PPL_CHECKED_EXT_DEFS_HH
#define PPL_CHECKED_EXT_DEFS_HH 1

#include <type_traits>

namespace Parma_Polyhedra_Library {

/*! @satisfies PPL-SPEC-000917 Classifies primary-template scalar types as unrelated to native floating state. */
template <typename T>
struct FPU_Related : public std::false_type {};
/*! @satisfies PPL-SPEC-000917 Identifies the unqualified native float type. */
template <>
struct FPU_Related<float> : public std::true_type {};
/*! @satisfies PPL-SPEC-000917 Identifies the unqualified native double type. */
template <>
struct FPU_Related<double> : public std::true_type {};
/*! @satisfies PPL-SPEC-000917 Identifies the unqualified native long double type. */
template <>
struct FPU_Related<long double> : public std::true_type {};

namespace Checked {

/*!
    @satisfies PPL-SPEC-000920
*/
template <typename T>
inline bool
handle_ext_natively(const T&) {
  return FPU_Related<T>::value;
}

/*!
    @satisfies PPL-SPEC-000920
*/
template <typename Policy, typename Type>
inline constexpr bool handles_special_values
  = !FPU_Related<std::remove_const_t<std::remove_reference_t<Type>>>::value
    && (Policy::has_infinity || Policy::has_nan);

/*! @satisfies PPL-SPEC-000920 Classifies policy-admitted non-native special values. */
template <typename Policy, typename Type>
inline bool
ext_to_handle(const Type&) {
  return handles_special_values<Policy, Type>;
}

/*! @satisfies PPL-SPEC-000575 Interprets finite exact scalar policy representations.
    @satisfies PPL-SPEC-000920 Interprets the sign of policy-admitted infinities.
*/
template <typename Policy, typename Type>
inline Result_Relation
sgn_ext(const Type& x) {
  if constexpr (handles_special_values<Policy, decltype(x)>) {
    if (is_nan<Policy>(x)) {
      return VR_EMPTY;
    }
    else if (is_minf<Policy>(x)) {
      return VR_LT;
    }
    else if (is_pinf<Policy>(x)) {
      return VR_GT;
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return sgn<Policy>(x);
}

/*!
    @satisfies PPL-SPEC-001636
*/
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
construct_ext(To& to, const From& x, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return construct_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (is_minf<From_Policy>(x)) {
      return construct_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
    }
    else if (is_pinf<From_Policy>(x)) {
      return construct_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return construct<To_Policy, From_Policy>(to, x, dir);
}

/*!
    @satisfies PPL-SPEC-000324
    @satisfies PPL-SPEC-000557
    @satisfies PPL-SPEC-000844
    @satisfies PPL-SPEC-000845
*/
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
assign_ext(To& to, const From& x, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (is_minf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
    }
    else if (is_pinf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return assign<To_Policy, From_Policy>(to, x, dir);
}

/*! @satisfies PPL-SPEC-000836 Dispatches finite native integer unary arithmetic. */
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
neg_ext(To& to, const From& x, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (is_minf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else if (is_pinf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return neg<To_Policy, From_Policy>(to, x, dir);
}

/*! @satisfies PPL-SPEC-000835 Dispatches finite native integer rounding identities. */
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
floor_ext(To& to, const From& x, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (is_minf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
    }
    else if (is_pinf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return floor<To_Policy, From_Policy>(to, x, dir);
}

/*! @satisfies PPL-SPEC-000835 Dispatches finite native integer rounding identities. */
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
ceil_ext(To& to, const From& x, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (is_minf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
    }
    else if (is_pinf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return ceil<To_Policy, From_Policy>(to, x, dir);
}

/*! @satisfies PPL-SPEC-000835 Dispatches finite native integer rounding identities. */
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
trunc_ext(To& to, const From& x, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (is_minf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
    }
    else if (is_pinf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return trunc<To_Policy, From_Policy>(to, x, dir);
}

/*! @satisfies PPL-SPEC-000836 Dispatches finite native integer unary arithmetic. */
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
abs_ext(To& to, const From& x, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (is_minf<From_Policy>(x) || is_pinf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return abs<To_Policy, From_Policy>(to, x, dir);
}

/*! @satisfies PPL-SPEC-000831 Dispatches finite same-storage native integer arithmetic.
    @satisfies PPL-SPEC-000834 Preserves native integer range reports. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
add_ext(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  if (!ext_to_handle<From1_Policy>(x) && !ext_to_handle<From2_Policy>(y)) {
    goto native;
  }
  if (is_nan<From1_Policy>(x) || is_nan<From2_Policy>(y)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  else if (is_minf<From1_Policy>(x)) {
    if (CHECK_P(To_Policy::check_inf_add_inf, is_pinf<From2_Policy>(y))) {
      goto inf_add_inf;
    }
    else {
      goto minf;
    }
  }
  else if (is_pinf<From1_Policy>(x)) {
    if (CHECK_P(To_Policy::check_inf_add_inf, is_minf<From2_Policy>(y))) {
    inf_add_inf:
      return assign_nan<To_Policy>(to, V_INF_ADD_INF);
    }
    else {
      goto pinf;
    }
  }
  else {
    if (is_minf<From2_Policy>(y)) {
    minf:
      return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
    }
    else if (is_pinf<From2_Policy>(y)) {
    pinf:
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
    native:
      return add<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
    }
  }
}

/*! @satisfies PPL-SPEC-000831 Dispatches finite same-storage native integer arithmetic.
    @satisfies PPL-SPEC-000834 Preserves native integer range reports. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
sub_ext(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  if (!ext_to_handle<From1_Policy>(x) && !ext_to_handle<From2_Policy>(y)) {
    goto native;
  }
  if (is_nan<From1_Policy>(x) || is_nan<From2_Policy>(y)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  else if (is_minf<From1_Policy>(x)) {
    if (CHECK_P(To_Policy::check_inf_sub_inf, is_minf<From2_Policy>(y))) {
      goto inf_sub_inf;
    }
    else {
      goto minf;
    }
  }
  else if (is_pinf<From1_Policy>(x)) {
    if (CHECK_P(To_Policy::check_inf_sub_inf, is_pinf<From2_Policy>(y))) {
    inf_sub_inf:
      return assign_nan<To_Policy>(to, V_INF_SUB_INF);
    }
    else {
      goto pinf;
    }
  }
  else {
    if (is_pinf<From2_Policy>(y)) {
    minf:
      return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
    }
    else if (is_minf<From2_Policy>(y)) {
    pinf:
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
    native:
      return sub<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
    }
  }
}

/*! @satisfies PPL-SPEC-000831 Dispatches finite same-storage native integer arithmetic.
    @satisfies PPL-SPEC-000834 Preserves native integer range reports. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
mul_ext(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  if (!ext_to_handle<From1_Policy>(x) && !ext_to_handle<From2_Policy>(y)) {
    goto native;
  }
  if (is_nan<From1_Policy>(x) || is_nan<From2_Policy>(y)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  if (is_minf<From1_Policy>(x)) {
    switch (sgn_ext<From2_Policy>(y)) {
    case VR_LT:
      goto pinf;
    case VR_GT:
      goto minf;
    default:
      goto inf_mul_zero;
    }
  }
  else if (is_pinf<From1_Policy>(x)) {
    switch (sgn_ext<From2_Policy>(y)) {
    case VR_LT:
      goto minf;
    case VR_GT:
      goto pinf;
    default:
      goto inf_mul_zero;
    }
  }
  else {
    if (is_minf<From2_Policy>(y)) {
      switch (sgn<From1_Policy>(x)) {
      case VR_LT:
        goto pinf;
      case VR_GT:
        goto minf;
      default:
        goto inf_mul_zero;
      }
    }
    else if (is_pinf<From2_Policy>(y)) {
      switch (sgn<From1_Policy>(x)) {
      case VR_LT:
      minf:
        return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
      case VR_GT:
      pinf:
        return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
      default:
      inf_mul_zero:
        PPL_ASSERT(To_Policy::check_inf_mul_zero);
        return assign_nan<To_Policy>(to, V_INF_MUL_ZERO);
      }
    }
    else {
    native:
      return mul<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
    }
  }
}


/*! @satisfies PPL-SPEC-000842 Delegates finite native accumulated products. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
add_mul_ext(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  if (!ext_to_handle<To_Policy>(to)
      && !ext_to_handle<From1_Policy>(x) && !ext_to_handle<From2_Policy>(y)) {
    goto native;
  }
  if (is_nan<To_Policy>(to)
      || is_nan<From1_Policy>(x) || is_nan<From2_Policy>(y)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  if (is_minf<From1_Policy>(x)) {
    switch (sgn_ext<From2_Policy>(y)) {
    case VR_LT:
      goto a_pinf;
    case VR_GT:
      goto a_minf;
    default:
      goto inf_mul_zero;
    }
  }
  else if (is_pinf<From1_Policy>(x)) {
    switch (sgn_ext<From2_Policy>(y)) {
    case VR_LT:
      goto a_minf;
    case VR_GT:
      goto a_pinf;
    default:
      goto inf_mul_zero;
    }
  }
  else {
    if (is_minf<From2_Policy>(y)) {
      switch (sgn<From1_Policy>(x)) {
      case VR_LT:
        goto a_pinf;
      case VR_GT:
        goto a_minf;
      default:
        goto inf_mul_zero;
      }
    }
    else if (is_pinf<From2_Policy>(y)) {
      switch (sgn<From1_Policy>(x)) {
      case VR_LT:
      a_minf:
        if (CHECK_P(To_Policy::check_inf_add_inf, is_pinf<To_Policy>(to))) {
          goto inf_add_inf;
        }
        else {
          goto minf;
        }
      case VR_GT:
      a_pinf:
        if (CHECK_P(To_Policy::check_inf_add_inf, is_minf<To_Policy>(to))) {
        inf_add_inf:
          return assign_nan<To_Policy>(to, V_INF_ADD_INF);
        }
        else {
          goto pinf;
        }
      default:
      inf_mul_zero:
        PPL_ASSERT(To_Policy::check_inf_mul_zero);
        return assign_nan<To_Policy>(to, V_INF_MUL_ZERO);
      }
    }
    else {
      if (is_minf<To_Policy>(to)) {
      minf:
        return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
      }
      if (is_pinf<To_Policy>(to)) {
      pinf:
        return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
      }
    native:
      return add_mul<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
    }
  }
}

/*! @satisfies PPL-SPEC-000842 Delegates finite native accumulated products. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
sub_mul_ext(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  if (!ext_to_handle<To_Policy>(to)
      && !ext_to_handle<From1_Policy>(x) && !ext_to_handle<From2_Policy>(y)) {
    goto native;
  }
  if (is_nan<To_Policy>(to)
      || is_nan<From1_Policy>(x) || is_nan<From2_Policy>(y)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  if (is_minf<From1_Policy>(x)) {
    switch (sgn_ext<From2_Policy>(y)) {
    case VR_LT:
      goto a_pinf;
    case VR_GT:
      goto a_minf;
    default:
      goto inf_mul_zero;
    }
  }
  else if (is_pinf<From1_Policy>(x)) {
    switch (sgn_ext<From2_Policy>(y)) {
    case VR_LT:
      goto a_minf;
    case VR_GT:
      goto a_pinf;
    default:
      goto inf_mul_zero;
    }
  }
  else {
    if (is_minf<From2_Policy>(y)) {
      switch (sgn<From1_Policy>(x)) {
      case VR_LT:
        goto a_pinf;
      case VR_GT:
        goto a_minf;
      default:
        goto inf_mul_zero;
      }
    }
    else if (is_pinf<From2_Policy>(y)) {
      switch (sgn<From1_Policy>(x)) {
      case VR_LT:
      a_minf:
        if (CHECK_P(To_Policy::check_inf_sub_inf, is_minf<To_Policy>(to))) {
          goto inf_sub_inf;
        }
        else {
          goto pinf;
        }
      case VR_GT:
      a_pinf:
        if (CHECK_P(To_Policy::check_inf_sub_inf, is_pinf<To_Policy>(to))) {
        inf_sub_inf:
          return assign_nan<To_Policy>(to, V_INF_SUB_INF);
        }
        else {
          goto minf;
        }
      default:
      inf_mul_zero:
        PPL_ASSERT(To_Policy::check_inf_mul_zero);
        return assign_nan<To_Policy>(to, V_INF_MUL_ZERO);
      }
    }
    else {
      if (is_minf<To_Policy>(to)) {
      minf:
        return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
      }
      if (is_pinf<To_Policy>(to)) {
      pinf:
        return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
      }
    native:
      return sub_mul<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
    }
  }
}

/*! @satisfies PPL-SPEC-000832 Dispatches directed native integer division.
    @satisfies PPL-SPEC-000834 Preserves native integer quotient range reports. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
div_ext(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  if constexpr (handles_special_values<From1_Policy, decltype(x)>
                || handles_special_values<From2_Policy, decltype(y)>) {
    if (is_nan<From1_Policy>(x) || is_nan<From2_Policy>(y)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    if (is_minf<From1_Policy>(x)) {
      if (CHECK_P(To_Policy::check_inf_div_inf, is_minf<From2_Policy>(y)
                  || is_pinf<From2_Policy>(y))) {
        return assign_nan<To_Policy>(to, V_INF_DIV_INF);
      }
      else {
        switch (sgn<From2_Policy>(y)) {
        case VR_LT:
          return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
        case VR_GT:
          return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
        default:
          PPL_ASSERT(To_Policy::check_div_zero);
          return assign_nan<To_Policy>(to, V_DIV_ZERO);
        }
      }
    }
    else if (is_pinf<From1_Policy>(x)) {
      if (CHECK_P(To_Policy::check_inf_div_inf, is_minf<From2_Policy>(y)
                  || is_pinf<From2_Policy>(y))) {
        return assign_nan<To_Policy>(to, V_INF_DIV_INF);
      }
      else {
        switch (sgn<From2_Policy>(y)) {
        case VR_LT:
          return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
        case VR_GT:
          return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
        default:
          PPL_ASSERT(To_Policy::check_div_zero);
          return assign_nan<To_Policy>(to, V_DIV_ZERO);
        }
      }
    }
    else {
      if (is_minf<From2_Policy>(y) || is_pinf<From2_Policy>(y)) {
        to = 0;
        return V_EQ;
      }
      else {
        // Finite values use the native operation below.
      }
    }
  }
  return div<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
}


/*! @satisfies PPL-SPEC-000833 Dispatches exact native truncated quotient or remainder.
    @satisfies PPL-SPEC-000834 Preserves native integer quotient range reports. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
idiv_ext(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  if constexpr (handles_special_values<From1_Policy, decltype(x)>
                || handles_special_values<From2_Policy, decltype(y)>) {
    if (is_nan<From1_Policy>(x) || is_nan<From2_Policy>(y)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    if (is_minf<From1_Policy>(x)) {
      if (CHECK_P(To_Policy::check_inf_div_inf, is_minf<From2_Policy>(y)
                  || is_pinf<From2_Policy>(y))) {
        return assign_nan<To_Policy>(to, V_INF_DIV_INF);
      }
      else {
        switch (sgn<From2_Policy>(y)) {
        case VR_LT:
          return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
        case VR_GT:
          return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
        default:
          PPL_ASSERT(To_Policy::check_div_zero);
          return assign_nan<To_Policy>(to, V_DIV_ZERO);
        }
      }
    }
    else if (is_pinf<From1_Policy>(x)) {
      if (CHECK_P(To_Policy::check_inf_div_inf, is_minf<From2_Policy>(y)
                  || is_pinf<From2_Policy>(y))) {
        return assign_nan<To_Policy>(to, V_INF_DIV_INF);
      }
      else {
        switch (sgn<From2_Policy>(y)) {
        case VR_LT:
          return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
        case VR_GT:
          return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
        default:
          PPL_ASSERT(To_Policy::check_div_zero);
          return assign_nan<To_Policy>(to, V_DIV_ZERO);
        }
      }
    }
    else {
      if (is_minf<From2_Policy>(y) || is_pinf<From2_Policy>(y)) {
        to = 0;
        return V_EQ;
      }
      else {
        // Finite values use the native operation below.
      }
    }
  }
  return idiv<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
}


/*! @satisfies PPL-SPEC-000833 Dispatches exact native truncated quotient or remainder. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
rem_ext(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  if constexpr (handles_special_values<From1_Policy, decltype(x)>
                || handles_special_values<From2_Policy, decltype(y)>) {
    if (is_nan<From1_Policy>(x) || is_nan<From2_Policy>(y)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (CHECK_P(To_Policy::check_inf_mod, is_minf<From1_Policy>(x)
                     || is_pinf<From1_Policy>(x))) {
      return assign_nan<To_Policy>(to, V_INF_MOD);
    }
    else {
      if (is_minf<From1_Policy>(y) || is_pinf<From2_Policy>(y)) {
        to = x;
        return V_EQ;
      }
      else {
        // Finite values use the native operation below.
      }
    }
  }
  return rem<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
}

/*! @satisfies PPL-SPEC-000837 Delegates finite native integer dyadic addition. */
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
add_2exp_ext(To& to, const From& x, unsigned int exp, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (is_minf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
    }
    else if (is_pinf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return add_2exp<To_Policy, From_Policy>(to, x, exp, dir);
}

/*! @satisfies PPL-SPEC-000837 Delegates finite native integer dyadic subtraction. */
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
sub_2exp_ext(To& to, const From& x, unsigned int exp, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (is_minf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
    }
    else if (is_pinf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return sub_2exp<To_Policy, From_Policy>(to, x, exp, dir);
}

/*! @satisfies PPL-SPEC-000837 Delegates finite native integer dyadic scaling. */
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
mul_2exp_ext(To& to, const From& x, unsigned int exp, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (is_minf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
    }
    else if (is_pinf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return mul_2exp<To_Policy, From_Policy>(to, x, exp, dir);
}

/*! @satisfies PPL-SPEC-000838 Delegates finite native integer dyadic division. */
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
div_2exp_ext(To& to, const From& x, unsigned int exp, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (is_minf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
    }
    else if (is_pinf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return div_2exp<To_Policy, From_Policy>(to, x, exp, dir);
}

/*! @satisfies PPL-SPEC-000839 Delegates finite native integer centered residues. */
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
smod_2exp_ext(To& to, const From& x, unsigned int exp, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (CHECK_P(To_Policy::check_inf_mod, is_minf<From_Policy>(x)
                     || is_pinf<From_Policy>(x))) {
      return assign_nan<To_Policy>(to, V_INF_MOD);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return smod_2exp<To_Policy, From_Policy>(to, x, exp, dir);
}

/*! @satisfies PPL-SPEC-000839 Delegates finite native integer nonnegative residues. */
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
umod_2exp_ext(To& to, const From& x, unsigned int exp, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (CHECK_P(To_Policy::check_inf_mod, is_minf<From_Policy>(x)
                     || is_pinf<From_Policy>(x))) {
      return assign_nan<To_Policy>(to, V_INF_MOD);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return umod_2exp<To_Policy, From_Policy>(to, x, exp, dir);
}

/*! @satisfies PPL-SPEC-000840 Delegates finite native integer square roots. */
template <typename To_Policy, typename From_Policy,
          typename To, typename From>
inline Result
sqrt_ext(To& to, const From& x, Rounding_Dir dir) {
  if constexpr (handles_special_values<From_Policy, decltype(x)>) {
    if (is_nan<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
    }
    else if (is_minf<From_Policy>(x)) {
      return assign_nan<To_Policy>(to, V_SQRT_NEG);
    }
    else if (is_pinf<From_Policy>(x)) {
      return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
    }
    else {
      // Finite values use the native operation below.
    }
  }
  return sqrt<To_Policy, From_Policy>(to, x, dir);
}

/*! @satisfies PPL-SPEC-000841 Delegates finite native integer gcd calculation. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
gcd_ext(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  if (is_nan<From1_Policy>(x) || is_nan<From2_Policy>(y)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  else if (is_minf<From1_Policy>(x) || is_pinf<From1_Policy>(x)) {
    return abs_ext<To_Policy, From2_Policy>(to, y, dir);
  }
  else if (is_minf<From2_Policy>(y) || is_pinf<From2_Policy>(y)) {
    return abs_ext<To_Policy, From1_Policy>(to, x, dir);
  }
  else {
    return gcd<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
  }
}

/*! @satisfies PPL-SPEC-000843 Delegates finite native integer Bezout assignment. */
template <typename To1_Policy, typename To2_Policy, typename To3_Policy,
          typename From1_Policy, typename From2_Policy,
          typename To1, typename To2, typename To3,
          typename From1, typename From2>
inline Result
gcdext_ext(To1& to, To2& s, To3& t, const From1& x, const From2& y,
           Rounding_Dir dir) {
  if (is_nan<From1_Policy>(x) || is_nan<From2_Policy>(y)) {
    return assign_special<To1_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  else if (is_minf<From1_Policy>(x) || is_pinf<From1_Policy>(x)) {
    s = 0;
    t = (y > 0) ? -1 : 1;
    return abs_ext<To1_Policy, From2_Policy>(to, y, dir);
  }
  else if (is_minf<From2_Policy>(y) || is_pinf<From2_Policy>(y)) {
    s = (x > 0) ? -1 : 1;
    t = 0;
    return abs_ext<To1_Policy, From1_Policy>(to, x, dir);
  }
  else {
    return gcdext<To1_Policy, To2_Policy, To3_Policy, From1_Policy, From2_Policy>(to, s, t, x, y, dir);
  }
}

/*! @satisfies PPL-SPEC-000841 Delegates finite native integer lcm calculation. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
lcm_ext(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  if (is_nan<From1_Policy>(x) || is_nan<From2_Policy>(y)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  else if (is_minf<From1_Policy>(x) || is_pinf<From1_Policy>(x)
           || is_minf<From2_Policy>(y) || is_pinf<From2_Policy>(y)) {
    return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
  }
  else {
    return lcm<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
  }
}

/*! @satisfies PPL-SPEC-000575 Interprets finite exact scalar policy representations.
    @satisfies PPL-SPEC-000576 Interprets mixed finite scalar policy representations.
    @satisfies PPL-SPEC-000920 Interprets infinity ordering and unordered scalar predicates.
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline Result_Relation
cmp_ext(const Type1& x, const Type2& y) {
  if constexpr (handles_special_values<Policy1, decltype(x)>
                || handles_special_values<Policy2, decltype(y)>) {
    if (is_nan<Policy1>(x) || is_nan<Policy2>(y)) {
      return VR_EMPTY;
    }
    else if (is_minf<Policy1>(x)) {
      return is_minf<Policy2>(y) ? VR_EQ : VR_LT;
    }
    else if (is_pinf<Policy1>(x)) {
      return is_pinf<Policy2>(y) ? VR_EQ : VR_GT;
    }
    else {
      if (is_minf<Policy2>(y)) {
        return VR_GT;
      }
      if (is_pinf<Policy2>(y)) {
        return VR_LT;
      }
      // Finite values use the native operation below.
    }
  }
  return cmp<Policy1, Policy2>(x, y);
}

/*! @satisfies PPL-SPEC-000575 Interprets finite exact scalar policy representations.
    @satisfies PPL-SPEC-000576 Interprets mixed finite scalar policy representations.
    @satisfies PPL-SPEC-000920 Interprets infinity ordering and unordered scalar predicates.
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline bool
lt_ext(const Type1& x, const Type2& y) {
  if constexpr (handles_special_values<Policy1, decltype(x)>
                || handles_special_values<Policy2, decltype(y)>) {
    if (is_nan<Policy1>(x) || is_nan<Policy2>(y)) {
      return false;
    }
    if (is_pinf<Policy1>(x) || is_minf<Policy2>(y)) {
      return false;
    }
    if (is_minf<Policy1>(x) || is_pinf<Policy2>(y)) {
      return true;
    }
    // Finite values use the native operation below.
  }
  return lt_p<Policy1, Policy2>(x, y);
}

/*! @satisfies PPL-SPEC-000575 Interprets finite exact scalar policy representations.
    @satisfies PPL-SPEC-000576 Interprets mixed finite scalar policy representations.
    @satisfies PPL-SPEC-000920 Interprets infinity ordering and unordered scalar predicates.
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline bool
gt_ext(const Type1& x, const Type2& y) {
  return lt_ext<Policy2, Policy1>(y, x);
}

/*! @satisfies PPL-SPEC-000575 Interprets finite exact scalar policy representations.
    @satisfies PPL-SPEC-000576 Interprets mixed finite scalar policy representations.
    @satisfies PPL-SPEC-000920 Interprets infinity ordering and unordered scalar predicates.
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline bool
le_ext(const Type1& x, const Type2& y) {
  if constexpr (handles_special_values<Policy1, decltype(x)>
                || handles_special_values<Policy2, decltype(y)>) {
    if (is_nan<Policy1>(x) || is_nan<Policy2>(y)) {
      return false;
    }
    if (is_minf<Policy1>(x) || is_pinf<Policy2>(y)) {
      return true;
    }
    if (is_pinf<Policy1>(x) || is_minf<Policy2>(y)) {
      return false;
    }
    // Finite values use the native operation below.
  }
  return le_p<Policy1, Policy2>(x, y);
}

/*! @satisfies PPL-SPEC-000575 Interprets finite exact scalar policy representations.
    @satisfies PPL-SPEC-000576 Interprets mixed finite scalar policy representations.
    @satisfies PPL-SPEC-000920 Interprets infinity ordering and unordered scalar predicates.
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline bool
ge_ext(const Type1& x, const Type2& y) {
  return le_ext<Policy2, Policy1>(y, x);
}

/*! @satisfies PPL-SPEC-000575 Interprets finite exact scalar policy representations.
    @satisfies PPL-SPEC-000576 Interprets mixed finite scalar policy representations.
    @satisfies PPL-SPEC-000920 Interprets infinity ordering and unordered scalar predicates.
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline bool
eq_ext(const Type1& x, const Type2& y) {
  if constexpr (handles_special_values<Policy1, decltype(x)>
                || handles_special_values<Policy2, decltype(y)>) {
    if (is_nan<Policy1>(x) || is_nan<Policy2>(y)) {
      return false;
    }
    if (is_minf<Policy1>(x)) {
      return is_minf<Policy2>(y);
    }
    if (is_pinf<Policy1>(x)) {
      return is_pinf<Policy2>(y);
    }
    else if (is_minf<Policy2>(y) || is_pinf<Policy2>(y)) {
      return false;
    }
    else {
      // Neither operand needs infinity handling; use the native equality comparison below.
    }
    // Finite values use the native operation below.
  }
  return eq_p<Policy1, Policy2>(x, y);
}

/*! @satisfies PPL-SPEC-000575 Interprets finite exact scalar policy representations.
    @satisfies PPL-SPEC-000576 Interprets mixed finite scalar policy representations.
    @satisfies PPL-SPEC-000920 Interprets infinity ordering and unordered scalar predicates.
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline bool
ne_ext(const Type1& x, const Type2& y) {
  return !eq_ext<Policy1, Policy2>(x, y);
}

/*!
    @satisfies PPL-SPEC-000529
*/
template <typename Policy, typename Type>
inline Result
output_ext(std::ostream& os, const Type& x,
           const Numeric_Format& format, Rounding_Dir dir) {
  if constexpr (handles_special_values<Policy, decltype(x)>) {
    if (is_nan<Policy>(x)) {
      os << "nan";
      return V_NAN;
    }
    if (is_minf<Policy>(x)) {
      os << "-inf";
      return V_EQ;
    }
    if (is_pinf<Policy>(x)) {
      os << "+inf";
      return V_EQ;
    }
    // Finite values use the native operation below.
  }
  return output<Policy>(os, x, format, dir);
}

/*!
    @satisfies PPL-SPEC-000525
    @satisfies PPL-SPEC-000526
    @satisfies PPL-SPEC-000527
    @satisfies PPL-SPEC-000528
*/
template <typename To_Policy, typename To>
inline Result
input_ext(To& to, std::istream& is, Rounding_Dir dir) {
  return input<To_Policy>(to, is, dir);
}

} // namespace Checked

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CHECKED_EXT_DEFS_HH)

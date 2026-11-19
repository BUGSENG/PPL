/* Checked extended arithmetic functions.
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

#ifndef PPL_CHECKED_EXT_DEFS_HH
#define PPL_CHECKED_EXT_DEFS_HH 1

#include <type_traits>

namespace Parma_Polyhedra_Library {

/*!
  @satisfies PPL-SPEC-000917 Classifies primary-template scalar types as unrelated to native floating state. */
template <typename T>
struct FPU_Related : public std::false_type {};
/*!
  @satisfies PPL-SPEC-000917 Identifies the unqualified native float type. */
template <>
struct FPU_Related<float> : public std::true_type {};
/*!
  @satisfies PPL-SPEC-000917 Identifies the unqualified native double type. */
template <>
struct FPU_Related<double> : public std::true_type {};
/*!
  @satisfies PPL-SPEC-000917 Identifies the unqualified native long double type. */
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

/*!
  @satisfies PPL-SPEC-000920 Classifies policy-admitted non-native special values. */
template <typename Policy, typename Type>
inline bool
ext_to_handle(const Type&) {
  return handles_special_values<Policy, Type>;
}

/*! \if Include_Implementation_Details
  \brief
  Returns the sign relation, interpreting policy-admitted specials.

  Non-native special handling returns VR_EMPTY for NaN and the corresponding
  strict sign for either infinity. Other values delegate to the selected
  scalar implementation.

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \return
  The sign relation, interpreting policy-admitted specials.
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

/*! \if Include_Implementation_Details
  \brief
  Constructs scalar storage, interpreting source-policy specials first.

  NaN and infinities use construct_special() under the destination policy;
  other values use construct(). The destination must meet that constructor's
  aligned unconstructed-storage and lifetime requirements. This wrapper does
  not invoke a result handler.

  @satisfies PPL-SPEC-001636

  @satisfies PPL-SPEC-001710

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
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

/*! \if Include_Implementation_Details
  \brief
  Assigns a scalar, interpreting source-policy specials first.

  NaN and infinities use assign_special() under the destination policy;
  other values delegate to assign(). The destination must be live and
  writable. This wrapper does not invoke a result handler.

  @satisfies PPL-SPEC-000324
  @satisfies PPL-SPEC-000557
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000845

  @satisfies PPL-SPEC-001710

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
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

/*! \if Include_Implementation_Details
  \brief
  Negates a scalar with policy-aware special-value handling.

  Propagate NaN and reverse the sign of an infinity using the destination
  policy. Delegate finite values, and native floating special handling, to
  the selected negation implementation.

  @satisfies PPL-SPEC-000836

  @satisfies PPL-SPEC-001711

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Computes a scalar floor, propagating policy-admitted specials.

  Non-native NaN and signed infinities are assigned through the destination
  policy. Delegate other values to floor(); its Result describes the floor
  function itself.

  @satisfies PPL-SPEC-000835

  @satisfies PPL-SPEC-001711

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Computes a scalar ceiling, propagating policy-admitted specials.

  Non-native NaN and signed infinities are assigned through the destination
  policy. Delegate other values to ceil(); its Result describes the ceiling
  function itself.

  @satisfies PPL-SPEC-000835

  @satisfies PPL-SPEC-001711

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Truncates a scalar toward zero, propagating admitted specials.

  Non-native NaN and signed infinities are assigned through the destination
  policy. Delegate other values to trunc(); its Result describes truncation
  itself.

  @satisfies PPL-SPEC-000835

  @satisfies PPL-SPEC-001711

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Computes a scalar absolute value with admitted special handling.

  Propagate NaN and map either infinity to positive infinity through the
  destination policy. Delegate other values to abs().

  @satisfies PPL-SPEC-000836

  @satisfies PPL-SPEC-001711

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Adds scalars while interpreting non-native special encodings.

  Propagate a source NaN. An infinity determines the result except for
  opposite infinities, which require the corresponding enabled diagnostic
  check. Assign the resulting infinity through the destination policy so
  representability and direction are respected. Finite arithmetic delegates
  to add().

  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834

  @satisfies PPL-SPEC-001712

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Subtracts scalars while interpreting non-native special encodings.

  Propagate a source NaN. Negate the second infinity's contribution;
  subtracting equal infinities requires the corresponding enabled diagnostic
  check. Assign the resulting infinity through the destination policy.
  Finite arithmetic delegates to sub().

  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834

  @satisfies PPL-SPEC-001712

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Multiplies scalars while interpreting non-native special encodings.

  Propagate NaN, determine an infinite product's sign from both operands and
  assign it through the destination policy. Infinity times zero requires its
  diagnostic policy capability. Finite arithmetic delegates to mul().

  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834

  @satisfies PPL-SPEC-001712

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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


/*! \if Include_Implementation_Details
  \brief
  Accumulates a product with non-native special-value handling.

  Propagate NaN from the entry accumulator or either factor. Determine an
  infinite product's sign, then combine it with the entry accumulator:
  opposing infinities and infinity times zero require their corresponding
  diagnostic capabilities. Assign a determined infinity through the
  destination policy; otherwise delegate to add_mul().

  @satisfies PPL-SPEC-000842

  @satisfies PPL-SPEC-001714

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Subtracts a product with non-native special-value handling.

  Propagate NaN from the entry accumulator or either factor. Determine the
  product's sign and reverse its contribution before combining it with the
  accumulator. Equal accumulator/product infinities and infinity times zero
  require their diagnostic capabilities. Otherwise delegate to sub_mul().

  @satisfies PPL-SPEC-000842

  @satisfies PPL-SPEC-001714

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Divides scalars with policy-aware non-native special handling.

  Propagate NaN. Finite input divided by an admitted infinity gives exact
  zero; an infinite numerator and nonzero finite divisor select a signed
  infinity. Infinity divided by infinity and division by zero require their
  corresponding diagnostic capabilities. Other values delegate to div().

  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834

  @satisfies PPL-SPEC-001712

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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


/*! \if Include_Implementation_Details
  \brief
  Computes an integer quotient with non-native special handling.

  Non-native NaN and infinity cases follow div_ext(). Delegate other values
  to idiv(), whose finite mathematical operation truncates the exact
  quotient toward zero before destination rounding.

  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834

  @satisfies PPL-SPEC-001712

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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


/*!
  @satisfies PPL-SPEC-000833 Dispatches exact native truncated quotient or remainder.
  @satisfies PPL-SPEC-001654 Classifies an infinite divisor by its own policy.
  @satisfies PPL-SPEC-001713
*/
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
      if (is_minf<From2_Policy>(y) || is_pinf<From2_Policy>(y)) {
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

/*! \if Include_Implementation_Details
  \brief
  Adds a power of two, propagating non-native specials.

  Non-native NaN and signed infinities are assigned through the destination
  policy. Other inputs delegate to add_2exp(); that implementation
  determines exponent admission, precision, domain and rounding
  requirements.

  @satisfies PPL-SPEC-000837

  @satisfies PPL-SPEC-001711

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Subtracts a power of two, propagating non-native specials.

  Non-native NaN and signed infinities are assigned through the destination
  policy. Other inputs delegate to sub_2exp(); that implementation
  determines exponent admission, precision, domain and rounding
  requirements.

  @satisfies PPL-SPEC-000837

  @satisfies PPL-SPEC-001711

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Multiplies by a power of two, propagating non-native specials.

  Non-native NaN and signed infinities are assigned through the destination
  policy. Other inputs delegate to mul_2exp(); that implementation
  determines exponent admission, precision, domain and rounding
  requirements.

  @satisfies PPL-SPEC-000837

  @satisfies PPL-SPEC-001711

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Divides by a power of two, propagating non-native specials.

  Non-native NaN and signed infinities are assigned through the destination
  policy. Other inputs delegate to div_2exp(); that implementation
  determines exponent admission, precision, domain and rounding
  requirements.

  @satisfies PPL-SPEC-000838

  @satisfies PPL-SPEC-001711

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Computes a centered residue with non-native special handling.

  Propagate NaN. An infinite source requires the infinity-modulus diagnostic
  capability and yields V_INF_MOD. Other inputs delegate to smod_2exp(),
  retaining its residue convention and exponent requirements.

  @satisfies PPL-SPEC-000839

  @satisfies PPL-SPEC-001713

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Computes a nonnegative residue with non-native special handling.

  Propagate NaN. An infinite source requires the infinity-modulus diagnostic
  capability and yields V_INF_MOD. Other inputs delegate to umod_2exp(),
  retaining its residue convention and exponent requirements.

  @satisfies PPL-SPEC-000839

  @satisfies PPL-SPEC-001713

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief
  Computes a square root with non-native special-value handling.

  Propagate NaN and positive infinity through the destination policy.
  Negative infinity yields V_SQRT_NEG. Other values delegate to the selected
  sqrt() implementation and its domain, precision and rounding requirements.

  @satisfies PPL-SPEC-000840

  @satisfies PPL-SPEC-001715

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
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

/*! \if Include_Implementation_Details
  \brief Applies the extended divisibility convention before finite gcd.

  Source policies distinguish admitted NaNs and signed infinities from
  ordinary values. Destination assignment retains its own policy and the
  requested rounding; the finite delegate retains its numerical domain.

  @satisfies PPL-SPEC-001660 Selects the NaN, infinity or finite gcd path.
  @satisfies PPL-SPEC-000841 Delegates finite native integer gcd calculation.

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
gcd_ext(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  // Infinity is the new greatest element for divisibility, above zero.
  // Meeting it with the other magnitude returns that magnitude.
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

/*! \if Include_Implementation_Details
  \brief Rejects nonfinite operands before finite Bezout assignment.

  A greatest divisibility element does not supply integer Bezout
  coefficients. Preserve both coefficient outputs on NaN or infinity and
  assign a NaN-class result to the gcd output through its own policy.
  Finite inputs retain the selected gcdext implementation's numerical
  domain, output separation and representability requirements.

  @satisfies PPL-SPEC-001662 Rejects specials before coefficient updates.
  @satisfies PPL-SPEC-000843 Delegates finite Bezout assignment.

  \endif

  \param to
  The destination value, updated by the operation.
  \param s
  Receives the Bezout coefficient of the first operand.
  \param t
  Receives the Bezout coefficient of the second operand.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To1_Policy, typename To2_Policy, typename To3_Policy,
          typename From1_Policy, typename From2_Policy,
          typename To1, typename To2, typename To3,
          typename From1, typename From2>
inline Result
gcdext_ext(To1& to, To2& s, To3& t, const From1& x, const From2& y,
           Rounding_Dir dir) {
  // Bezout coefficients require finite inputs. Reject specials before
  // touching s or t; only the gcd output receives the NaN-class result.
  if (is_nan<From1_Policy>(x) || is_nan<From2_Policy>(y)
      || is_minf<From1_Policy>(x) || is_pinf<From1_Policy>(x)
      || is_minf<From2_Policy>(y) || is_pinf<From2_Policy>(y)) {
    return assign_special<To1_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  return gcdext<To1_Policy, To2_Policy, To3_Policy,
                From1_Policy, From2_Policy>(to, s, t, x, y, dir);
}

/*! \if Include_Implementation_Details
  \brief Applies the extended divisibility convention before finite lcm.

  Propagate source-policy NaNs first. Either admitted infinity yields
  positive infinity through destination-policy assignment; finite values
  retain the selected lcm implementation's numerical requirements.

  @satisfies PPL-SPEC-001660 Selects the NaN, infinity or finite lcm path.
  @satisfies PPL-SPEC-000841 Delegates finite native integer lcm calculation.

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
lcm_ext(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  // The join with the added greatest element is infinity even for zero.
  // This convention does not interpret infinity as an ordinary integer.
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

/*! \if Include_Implementation_Details
  \brief
  Compares scalars in the extended ordering, retaining unordered NaN.

  Non-native infinities order below or above every finite value, with equal
  signs comparing equal. A NaN returns VR_EMPTY. Delegate other comparisons
  to cmp() and its exact mixed-type contract.

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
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

/*! \if Include_Implementation_Details
  \brief
  Tests strict ordering, with false for a NaN operand.

  Interpret admitted non-native infinities before the scalar comparison.
  Equal infinities are not strictly ordered; negative infinity precedes
  finite values, which precede positive infinity. Other values delegate to
  lt_p().

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the first operand is less than the second; \c false otherwise.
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

/*! \if Include_Implementation_Details
  \brief
  Tests greater-than by reversing the extended less-than comparison.

  Both operands keep their own policies when their order is reversed. A NaN
  operand yields false.

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the first operand is greater than the second; \c false
  otherwise.
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline bool
gt_ext(const Type1& x, const Type2& y) {
  return lt_ext<Policy2, Policy1>(y, x);
}

/*! \if Include_Implementation_Details
  \brief
  Tests non-strict ordering, with false for a NaN operand.

  Interpret admitted non-native infinities before the scalar comparison.
  Equal-sign infinities compare equal; negative infinity precedes finite
  values, which precede positive infinity. Other values delegate to le_p().

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the first operand is less than or equal to the second; \c false
  otherwise.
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

/*! \if Include_Implementation_Details
  \brief
  Tests greater-or-equal by reversing the extended comparison.

  Both operands keep their own policies when their order is reversed. A NaN
  operand yields false.

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the first operand is greater than or equal to the second; \c
  false otherwise.
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline bool
ge_ext(const Type1& x, const Type2& y) {
  return le_ext<Policy2, Policy1>(y, x);
}

/*! \if Include_Implementation_Details
  \brief
  Tests scalar equality, with false for a NaN operand.

  Equal-sign admitted infinities compare equal; no finite value equals
  infinity. Other values delegate to eq_p(), retaining exact mixed-storage
  comparisons.

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the first operand is equal to the second; \c false otherwise.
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

/*! \if Include_Implementation_Details
  \brief
  Negates policy-aware scalar equality, including unordered NaN.

  A NaN operand yields true, even when comparing a NaN object to itself.

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the first operand is different from the second; \c false
  otherwise.
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline bool
ne_ext(const Type1& x, const Type2& y) {
  return !eq_ext<Policy1, Policy2>(x, y);
}

/*! \if Include_Implementation_Details
  \brief
  Writes a scalar with explicit non-native special spellings.

  Write nan for NaN and -inf or +inf for signed infinities. Finite or
  natively handled values delegate to output() with the supplied format and
  direction. Special NaN output returns V_NAN; either written infinity
  returns V_EQ. Ordinary stream failures propagate.

  @satisfies PPL-SPEC-000529

  \endif

  \param os
  The stream to which the representation is written.
  \param x
  The first input value.
  \param format
  The numeric formatting policy used for output.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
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

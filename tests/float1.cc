/* Test floating-point format classification.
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
#include <cmath>
#include <cfenv>
#include <cstdint>
#include <cstring>
#include <limits>
#include <type_traits>
#include <vector>
#include <initializer_list>

// Keep optional native helpers available without warnings when no native
// floating-point type satisfies the configured support requirements.
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#define PPL_TEST_UNUSED_WITHOUT_NATIVE_FP
#else // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
      // PPL_SUPPORTED_LONG_DOUBLE)
#define PPL_TEST_UNUSED_WITHOUT_NATIVE_FP [[maybe_unused]]
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE

namespace {

/*!
  @verifies PPL-SPEC-001585
*/
struct Quad_Case {
  uint64_t high;
  uint64_t low;
  bool nan;
  int infinity;
  int zero;
};

// Positive encodings; each case also runs with the sign bit set.
/*!
  @verifies PPL-SPEC-001585
*/
const Quad_Case quad_cases[] = {
  {UINT64_C(0), UINT64_C(0), false, 0, 1},
  {UINT64_C(0x7fff000000000000), UINT64_C(0), false, 1, 0},
  {UINT64_C(0x3fff000000000000), UINT64_C(0), false, 0, 0},
  {UINT64_C(0), UINT64_C(1), false, 0, 0},
  {UINT64_C(0x7ffeffffffffffff), UINT64_C(0xffffffffffffffff), false, 0, 0},
  {UINT64_C(0x7fff000000000000), UINT64_C(1), true, 0, 0},
  {UINT64_C(0x7fff000000000001), UINT64_C(0), true, 0, 0},
  {UINT64_C(0x7fff800000000000), UINT64_C(0), true, 0, 0},
  {UINT64_C(0x7fff000000000001), UINT64_C(1), true, 0, 0},
  {UINT64_C(0x7fff800000000000), UINT64_C(1), true, 0, 0}};

/*!
  @verifies PPL-SPEC-001585
  @verifies PPL-SPEC-001586
  @verifies PPL-SPEC-001588
*/
float_ieee754_quad
quad_encoding(const Quad_Case& input, bool negative) {
  float_ieee754_quad value;
  value.msp =
    input.high | (negative ? float_ieee754_quad::MSP_SGN_MASK : UINT64_C(0));
  value.lsp = input.low;
  return value;
}

/*!
  @verifies PPL-SPEC-001585
*/
bool
check_quad(const float_ieee754_quad& value, bool nan, int infinity,
           int zero) {
  const bool ok = value.is_nan() == nan && value.inf_sign() == infinity &&
                  value.zero_sign() == zero;
  if (!ok) {
    nout << "quad classification: high=" << value.msp << ", low=" << value.lsp
         << ", expected NaN=" << nan << ", infinity=" << infinity
         << ", zero=" << zero << endl;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001585
 */
bool
binary128_classification_respects_sign_and_special_encodings() {
  bool ok = true;
  for (const Quad_Case& input : quad_cases) {
    for (bool negative : {false, true}) {
      const int sign = negative ? -1 : 1;
      ok = check_quad(quad_encoding(input, negative), input.nan,
                      sign * input.infinity, sign * input.zero) &&
           ok;
    }
  }
  return ok;
}

/*! @verifies PPL-SPEC-001585
 */
bool
every_binary128_fraction_bit_distinguishes_nan_from_infinity() {
  // Every fraction bit can distinguish a NaN from an infinity. This also
  // covers the quiet bit and signalling payloads in either fraction word.
  bool ok = true;
  for (unsigned bit = 0; bit < float_ieee754_quad::MANTISSA_BITS; ++bit) {
    Quad_Case input = {float_ieee754_quad::MSP_POS_INF, UINT64_C(0), true, 0,
                       0};
    if (bit < 64) {
      input.low = UINT64_C(1) << bit;
    } else {
      input.high |= UINT64_C(1) << (bit - 64);
    }
    for (bool negative : {false, true}) {
      ok = check_quad(quad_encoding(input, negative), true, 0, 0) && ok;
    }
  }
  return ok;
}

/*!
  \brief Check native scalar classification, output and exact rational
    transfer.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \param nan Whether NaN is expected or its classification is requested.
  \param classification Independently expected value class and sign
    information.
  \param text Independent expected or supplied scalar text.
  \param expected Independent expected value or diagnostic result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000529
  @verifies PPL-SPEC-000530
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000092
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_native_transfer(T value, bool nan, Result classification,
                      const char* text, const mpq_class& expected = 0) {
  // The old classifier must fail before either conversion path sees a NaN.
  if (nan && !Checked::is_nan_float<Extended_Number_Policy>(value)) {
    return false;
  }
  Checked_Number<T, Extended_Number_Policy> source;
  source.raw_value() = value;
  std::ostringstream direct, public_output;
  const Result written = Checked::output_float<Extended_Number_Policy>(
    direct, value, Numeric_Format(), ROUND_IGNORE);
  public_output << source;
  Checked_Number<mpq_class, Extended_Number_Policy> assigned;
  const Result result =
    Checked::assign_mpq_float<Extended_Number_Policy, Extended_Number_Policy>(
      assigned.raw_value(), value, ROUND_IGNORE);
  bool converted;
  if (nan) {
    converted = result == V_NAN && is_not_a_number(assigned) &&
                assigned.classify() == V_NAN;
  } else if (classification == V_EQ_MINUS_INFINITY ||
             classification == V_EQ_PLUS_INFINITY) {
    converted = result == classification &&
                assigned.classify() == classification &&
                !is_not_a_number(assigned);
  } else {
    converted = result == V_EQ && assigned.raw_value() == expected &&
                assigned.classify() == classification &&
                !is_not_a_number(assigned);
  }
  const bool ok = written == V_EQ && direct.str() == text &&
                  public_output.str() == text && converted;
  if (!ok) {
    nout << "native output or rational assignment: type=" << typeid(T).name()
         << ", expected output=" << text << ", result=" << result << endl;
  }
  return ok;
}

/*!
  \brief Check native floating classes and selective classification fields.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \param nan Whether NaN is expected or its classification is requested.
  \param classification Independently expected value class and sign
    information.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_native(T value, bool nan, Result classification) {
  const bool infinity = classification == V_EQ_MINUS_INFINITY ||
                        classification == V_EQ_PLUS_INFINITY;
  const Result nan_only = nan ? V_NAN : V_LGE;
  const Result infinity_only = infinity ? classification : V_LGE;
  const Result sign_only = nan                                     ? V_NAN
                           : classification == V_EQ_MINUS_INFINITY ? V_LT
                           : classification == V_EQ_PLUS_INFINITY
                             ? V_GT
                             : classification;
  // Initialize the stored representation directly: the ordinary checked
  // constructor intentionally rejects a NaN rather than storing it.
  Checked_Number<T, Extended_Number_Policy> checked;
  checked.raw_value() = value;
  const bool ok =
    std::isnan(value) == nan && std::isinf(value) == infinity &&
    Checked::is_nan_float<Extended_Number_Policy>(value) == nan &&
    Checked::classify_float<Extended_Number_Policy>(value, true, true,
                                                    true) == classification &&
    Checked::classify_float<Extended_Number_Policy>(value, true, false,
                                                    false) == nan_only &&
    Checked::classify_float<Extended_Number_Policy>(value, false, true,
                                                    false) == infinity_only &&
    Checked::classify_float<Extended_Number_Policy>(value, false, false,
                                                    true) == sign_only &&
    Checked::classify_float<Extended_Number_Policy>(value, false, false,
                                                    false) == V_LGE &&
    is_not_a_number(checked) == nan && checked.classify() == classification;
  if (!ok) {
    nout << "native classification: type=" << typeid(T).name()
         << ", expected NaN=" << nan << ", result=" << classification << endl;
    return false;
  }
  return !nan || check_native_transfer(value, true, V_NAN, "nan");
}

/*!
  \brief Check native floating classes and selective classification fields.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_native_limits() {
  bool ok = check_native(T(0), false, V_EQ);
  ok = check_native(-T(0), false, V_EQ) && ok;
  for (T positive :
       {T(1), std::numeric_limits<T>::min(), std::numeric_limits<T>::max()}) {
    ok = check_native(positive, false, V_GT) && ok;
    ok = check_native(-positive, false, V_LT) && ok;
  }
  if constexpr (std::numeric_limits<T>::has_denorm == std::denorm_present) {
    const T denormal = std::numeric_limits<T>::denorm_min();
    ok = check_native(denormal, false, V_GT) && ok;
    ok = check_native(-denormal, false, V_LT) && ok;
  }
  if constexpr (std::numeric_limits<T>::has_infinity) {
    const T infinity = std::numeric_limits<T>::infinity();
    ok = check_native(infinity, false, V_EQ_PLUS_INFINITY) && ok;
    ok = check_native(-infinity, false, V_EQ_MINUS_INFINITY) && ok;
    ok = check_native_transfer(infinity, false, V_EQ_PLUS_INFINITY, "+inf") &&
         ok;
    ok =
      check_native_transfer(-infinity, false, V_EQ_MINUS_INFINITY, "-inf") &&
      ok;
  }
  if constexpr (std::numeric_limits<T>::has_quiet_NaN) {
    const T nan = std::numeric_limits<T>::quiet_NaN();
    ok = check_native(nan, true, V_NAN) && ok;
    ok = check_native(-nan, true, V_NAN) && ok;
  }
  ok = check_native_transfer(T(0), false, V_EQ, "0") && ok;
  ok = check_native_transfer(-T(0), false, V_EQ, "0") && ok;
  ok =
    check_native_transfer(T(1.5), false, V_GT, "1.5", mpq_class(3, 2)) && ok;
  return check_native_transfer(T(-1.5), false, V_LT, "-1.5",
                               mpq_class(-3, 2)) &&
         ok;
}

/*!
  \brief Check native floating classes and selective classification fields.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000321
  @verifies PPL-SPEC-000322
*/
bool
native_format_limits_preserve_classification_and_rational_transfer() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = check_native_limits<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = check_native_limits<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = check_native_limits<long double>() && ok;
#endif
  return ok;
}

/*!
  \brief Compare native binary128 classification with its raw encoding model.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001585
  @verifies PPL-SPEC-000321
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_native_quad() {
  if constexpr (std::is_same<typename Float<T>::Binary,
                             float_ieee754_quad>::value &&
                sizeof(T) == sizeof(float_ieee754_quad)) {
    bool ok = true;
    for (const Quad_Case& input : quad_cases) {
      for (bool negative : {false, true}) {
        float_ieee754_quad encoding = quad_encoding(input, negative);
        // Keep native NaNs quiet: signalling encodings are classified
        // directly through unsigned POD fields in
        // binary128_classification_respects_sign_and_special_encodings and
        // every_binary128_fraction_bit_distinguishes_nan_from_infinity.
        if (input.nan) {
          encoding.msp |= UINT64_C(0x0000800000000000);
        }
        T value;
        // Use the configured endian-aware POD without reading a union's
        // inactive member.
        std::memcpy(&value, &encoding, sizeof(value));
        const Result classification =
          input.nan ? V_NAN
          : input.infinity != 0
            ? (negative ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY)
          : input.zero != 0 ? V_EQ
                            : (negative ? V_LT : V_GT);
        ok = check_native(value, input.nan, classification) && ok;
      }
    }
    return ok;
  }
  return true;
}

/*!
  \brief Compare native binary128 classification with its raw encoding model.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001585
  @verifies PPL-SPEC-000321
*/
bool
native_binary128_encodings_match_the_raw_format_model() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = check_native_quad<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = check_native_quad<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = check_native_quad<long double>() && ok;
#endif
  return ok;
}

#if PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE && PPL_CAN_CONTROL_FPU

/*!
  \brief Check native narrowing against independently known adjacent bounds.
  \param source Numerical input whose value and preservation are checked.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param exact Exact rational or integer reference value.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
bool
check_native_narrowing(double source, float lower, float upper,
                       bool exact = false) {
  bool ok = true;
  for (int sign : {-1, 1}) {
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
      for (bool strict : {false, true}) {
#if !PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
        if (strict) {
          continue;
        }
#endif
        const Rounding_Dir dir =
          strict ? direction | ROUND_STRICT_RELATION : direction;
        const float expected = sign > 0
                                 ? (direction == ROUND_DOWN ? lower : upper)
                                 : -(direction == ROUND_DOWN ? upper : lower);
        const Result_Class expected_class = !std::isinf(expected) ? VC_NORMAL
                                            : std::signbit(expected)
                                              ? VC_MINUS_INFINITY
                                              : VC_PLUS_INFINITY;
        const Result expected_result = static_cast<Result>(
          (strict ? (exact                   ? V_EQ
                     : direction == ROUND_UP ? V_LT
                                             : V_GT)
                  : (direction == ROUND_UP ? V_LE : V_GE)) |
          static_cast<Result>(expected_class));
        const auto saved = fpu_get_rounding_direction();
        float actual = 0;
        const Result result = assign_r(actual, sign * source, dir);
        const bool restored = fpu_get_rounding_direction() == saved;
        ok = equal(actual, expected) &&
             std::signbit(actual) == std::signbit(expected) &&
             result == expected_result && restored && ok;
        nout << "native narrowing: " << sign * source << ", direction " << dir
             << ", result " << actual << ", relation " << result
             << ", restored " << restored << endl;
      }
    }
  }
  return ok;
}

#endif

/*!
  \brief Check native narrowing against independently known adjacent bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
bool
native_narrowing_rounding() {
#if PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE && PPL_CAN_CONTROL_FPU
  if constexpr (std::numeric_limits<float>::radix == 2 &&
                std::numeric_limits<double>::radix == 2 &&
                std::numeric_limits<double>::digits >
                  std::numeric_limits<float>::digits) {
    const auto saved = fpu_get_rounding_direction();
    fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
    const float epsilon = std::numeric_limits<float>::epsilon();
    // These endpoints and their midpoint are exact in the source type.
    bool ok = check_native_narrowing(1 + static_cast<double>(epsilon) / 2,
                                     1.0f, 1.0f + epsilon);
    ok = check_native_narrowing(1.5, 1.5f, 1.5f, true) && ok;
    if constexpr (std::numeric_limits<float>::has_denorm ==
                    std::denorm_present &&
                  std::numeric_limits<double>::min_exponent <
                    std::numeric_limits<float>::min_exponent -
                      std::numeric_limits<float>::digits) {
      const float tiny = std::numeric_limits<float>::denorm_min();
      ok =
        check_native_narrowing(static_cast<double>(tiny) / 2, 0.0f, tiny) &&
        ok;
    }
    if constexpr (std::numeric_limits<float>::has_infinity &&
                  std::numeric_limits<double>::max_exponent >
                    std::numeric_limits<float>::max_exponent) {
      const float largest = std::numeric_limits<float>::max();
      ok = check_native_narrowing(2 * static_cast<double>(largest), largest,
                                  std::numeric_limits<float>::infinity()) &&
           ok;
    }
    double widened = 0;
    ok = assign_r(widened, 1.5f, ROUND_CHECK) == V_EQ &&
         equal(widened, 1.5) && ok;
    fpu_set_rounding_direction(saved);
    return fpu_get_rounding_direction() == saved && ok;
  }
#endif
  return true;
}

/*!
  \brief Check exact ordering across native floating formats.
  \tparam T1 Scalar or control type selected for this verification family.
  \tparam T2 Scalar or control type selected for this verification family.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \param relation Independently expected ordering relation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
template <typename T1, typename T2>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_mixed_float_comparison(T1 x, T2 y, int relation) {
  // Relation 2 denotes unordered operands.
  const bool ordered = relation != 2;
  return equal(x, y) == (relation == 0) && equal(y, x) == (relation == 0) &&
         less_than(x, y) == (ordered && relation < 0) &&
         less_than(y, x) == (ordered && relation > 0) &&
         less_or_equal(x, y) == (ordered && relation <= 0) &&
         less_or_equal(y, x) == (ordered && relation >= 0);
}

/*!
  \brief Check exact ordering across native floating formats.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
bool
mixed_native_float_comparisons() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE
  if constexpr (std::numeric_limits<double>::digits >
                std::numeric_limits<float>::digits) {
    const double halfway =
      1 + static_cast<double>(std::numeric_limits<float>::epsilon()) / 2;
    // Narrowing the double operand would incorrectly make these equal.
    ok = check_mixed_float_comparison(1.0f, halfway, -1) && ok;
    ok = check_mixed_float_comparison(-1.0f, -halfway, 1) && ok;
  }
  ok = check_mixed_float_comparison(1.5f, 1.5, 0) && ok;
  ok = check_mixed_float_comparison(-0.0f, 0.0, 0) && ok;
  if constexpr (std::numeric_limits<float>::has_infinity &&
                std::numeric_limits<double>::has_infinity) {
    const float f = std::numeric_limits<float>::infinity();
    const double d = std::numeric_limits<double>::infinity();
    ok = check_mixed_float_comparison(f, d, 0) && ok;
    ok = check_mixed_float_comparison(-f, d, -1) && ok;
  }
  if constexpr (std::numeric_limits<double>::has_quiet_NaN) {
    ok = check_mixed_float_comparison(
           1.0f, std::numeric_limits<double>::quiet_NaN(), 2) &&
         ok;
  }
#endif
#if PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_LONG_DOUBLE
  ok = check_mixed_float_comparison(1.5f, 1.25L, 1) && ok;
#endif
#if PPL_SUPPORTED_DOUBLE && PPL_SUPPORTED_LONG_DOUBLE
  ok = check_mixed_float_comparison(1.5, 1.25L, 1) && ok;
#endif
  return ok;
}

/*!
  \brief Format/error calculations use a zero-based bit position for nonzero
    inputs.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001630
*/
bool
most_significant_bit_positions() {
  const unsigned bits = std::numeric_limits<unsigned long long>::digits;
  for (unsigned bit = 0; bit < bits; ++bit) {
    const unsigned long long power = 1ULL << bit;
    if (msb_position(power) != bit ||
        (bit > 0 && msb_position(power - 1) != bit - 1) ||
        (bit > 0 && msb_position(power + 1) != bit)) {
      return false;
    }
  }
  return msb_position(std::numeric_limits<unsigned long long>::max()) ==
         bits - 1;
}

/*!
  \brief Record the result produced by real operations before the normal
    policy translates an invalid arithmetic cause into an exception.
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000128
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-001715
*/
struct Trapping_Arithmetic_Policy : Extended_Number_Policy {
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP static const bool check_inf_add_inf =
    true;
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP static const bool check_inf_sub_inf =
    true;
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP static const bool check_inf_mul_zero =
    true;
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP static const bool check_div_zero = true;
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP static const bool check_inf_div_inf =
    true;
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP static const bool check_inf_mod = true;
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP static const bool check_sqrt_neg = true;
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP static constexpr Rounding_Dir
    ROUND_DEFAULT_CONSTRUCTOR = ROUND_IGNORE;
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP static constexpr Rounding_Dir
    ROUND_DEFAULT_OPERATOR = ROUND_IGNORE;
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP static constexpr Rounding_Dir
    ROUND_DEFAULT_FUNCTION = ROUND_IGNORE;
  static Result last_result;

  /*!
    \brief Record enabled arithmetic causes and their policy exception
      routing.
    \param r Numerical result code being inspected.
    @verifies PPL-SPEC-000551
    @verifies PPL-SPEC-000128
    @verifies PPL-SPEC-001712
    @verifies PPL-SPEC-001713
    @verifies PPL-SPEC-001715
  */
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP static void
  handle_result(Result r) {
    last_result = r;
    Extended_Number_Policy::handle_result(r);
  }
};

Result Trapping_Arithmetic_Policy::last_result = V_EQ;

/*!
  \brief Record enabled arithmetic causes and their policy exception routing.
  \tparam Action Callable type applying the selected operation or independent
    check.
  \param action Callable whose result or exception is observed.
  \param cause Expected operation-specific diagnostic cause.
  \return Whether the action throws the expected domain error with the
    selected cause.
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000128
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-001715
*/
template <typename Action>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
has_domain_cause(Action action, Result cause) {
  Trapping_Arithmetic_Policy::last_result = V_EQ;
  try {
    action();
  } catch (const std::domain_error&) {
    return Trapping_Arithmetic_Policy::last_result == cause;
  } catch (...) {
  }
  return false;
}

/*!
  \brief Check invalid finite arithmetic causes reach the correct policy
    handler.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-001715
  @verifies PPL-SPEC-000128
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
finite_exception_causes_for_type() {
  using Number = Checked_Number<T, Trapping_Arithmetic_Policy>;
  const Number twelve(T(12)), thirteen(T(13)), three(T(3)), zero(T(0));
  const Number negative(T(-1)), four(T(4));
  Number root;
  sqrt_assign(root, four);
  if (!equal((twelve / three).raw_value(), T(4)) ||
      !equal((thirteen % three).raw_value(), T(1)) ||
      !equal(root.raw_value(), T(2))) {
    return false;
  }
  return has_domain_cause(
           [&]() {
             (void)(twelve / zero);
           },
           V_DIV_ZERO) &&
         has_domain_cause(
           [&]() {
             (void)(thirteen % zero);
           },
           V_MOD_ZERO) &&
         has_domain_cause(
           [&]() {
             Number to;
             sqrt_assign(to, negative);
           },
           V_SQRT_NEG);
}

/*!
  \brief Check invalid finite arithmetic causes reach the correct policy
    handler.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-001715
  @verifies PPL-SPEC-000128
*/
bool
finite_checked_exception_causes() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = finite_exception_causes_for_type<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = finite_exception_causes_for_type<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

/*!
  \brief Check enabled nonfinite arithmetic causes through checked operators.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-000128
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
nonfinite_exception_causes_for_type() {
  if constexpr (!std::numeric_limits<T>::has_infinity) {
    return true;
  }
  using Number = Checked_Number<T, Trapping_Arithmetic_Policy>;
  const Number positive(Plus_Infinity(), ROUND_IGNORE);
  const Number negative(Minus_Infinity(), ROUND_IGNORE);
  const Number zero(T(0)), three(T(3));
  if (!is_plus_infinity(positive + three)) {
    return false;
  }
  return has_domain_cause(
           [&]() {
             (void)(positive + negative);
           },
           V_INF_ADD_INF) &&
         has_domain_cause(
           [&]() {
             (void)(positive - positive);
           },
           V_INF_SUB_INF) &&
         has_domain_cause(
           [&]() {
             (void)(positive / positive);
           },
           V_INF_DIV_INF) &&
         has_domain_cause(
           [&]() {
             (void)(positive * zero);
           },
           V_INF_MUL_ZERO) &&
         has_domain_cause(
           [&]() {
             (void)(positive % three);
           },
           V_INF_MOD);
}

/*!
  \brief Check enabled nonfinite arithmetic causes through checked operators.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-000128
*/
bool
nonfinite_checked_exception_causes() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = nonfinite_exception_causes_for_type<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = nonfinite_exception_causes_for_type<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

/*!
  \brief Check invalid conversion causes and reusable checked destinations.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000528
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000128
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
invalid_conversion_causes_for_type() {
  using Number = Checked_Number<T, Trapping_Arithmetic_Policy>;
  const Number valid("12", ROUND_NOT_NEEDED);
  if (!equal(valid.raw_value(), T(12))) {
    return false;
  }
  if (!has_domain_cause(
        []() {
          (void)Number("bogus", ROUND_IGNORE);
        },
        V_CVT_STR_UNK)) {
    return false;
  }
  if constexpr (std::numeric_limits<T>::has_quiet_NaN) {
    Checked_Number<T, Extended_Number_Policy> source;
    assign_r(source, Not_A_Number(), ROUND_IGNORE);
    if (!has_domain_cause(
          [&]() {
            (void)Number(source, ROUND_IGNORE);
          },
          V_NAN)) {
      return false;
    }
    Number target(T(7));
    if (!has_domain_cause(
          [&]() {
            target = source;
          },
          V_NAN)) {
      return false;
    }
    target = T(7);
    if (!equal(target.raw_value(), T(7))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check invalid conversion causes and reusable checked destinations.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000528
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000128
*/
bool
invalid_checked_conversion_causes() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = invalid_conversion_causes_for_type<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = invalid_conversion_causes_for_type<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

#if PPL_CAN_CONTROL_FPU

/*!
  \brief Check native integer conversion against literal directed bounds.
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
*/
struct Integer_Conversion_FPU_Mode {
  decltype(fpu_get_rounding_direction()) saved;

  /*!
    \brief Check native integer conversion against literal directed bounds.
    @verifies PPL-SPEC-000264
    @verifies PPL-SPEC-000265
  */
  Integer_Conversion_FPU_Mode() : saved(fpu_get_rounding_direction()) {
    fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
  }

  /*!
    \brief Check native integer conversion against literal directed bounds.
    @verifies PPL-SPEC-000264
    @verifies PPL-SPEC-000265
  */
  ~Integer_Conversion_FPU_Mode() {
    fpu_set_rounding_direction(saved);
  }
};

/*!
  \brief Check native integer conversion against literal directed bounds.
  \tparam T Scalar or control type selected for this verification family.
  \param source Numerical input whose value and preservation are checked.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param truncated Independent exact quotient truncated toward zero.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
*/
template <typename T>
bool
check_integer_conversion_bounds(T source, const mpz_class& lower,
                                const mpz_class& upper,
                                const mpz_class& truncated) {
  const bool integral = lower == upper;
  Checked_Number<T, Extended_Number_Policy> checked_source;
  assign_r(checked_source, source, ROUND_NOT_NEEDED);
  for (Rounding_Dir dir :
       {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE, ROUND_NOT_NEEDED}) {
    if (dir == ROUND_NOT_NEEDED && !integral) {
      continue;
    }
    const mpz_class& expected = round_not_requested(dir) ? truncated
                                : round_up(dir)          ? upper
                                                         : lower;
    const Result_Relation truth = integral            ? VR_EQ
                                  : expected == lower ? VR_GT
                                                      : VR_LT;
    for (int dispatch = 0; dispatch != 3; ++dispatch) {
      const auto saved = fpu_get_rounding_direction();
      mpz_class actual(99);
      const Result r =
        dispatch == 0
          ? Checked::assign_mpz_float<Check_Overflow_Policy<mpz_class>,
                                      Extended_Number_Policy>(actual, source,
                                                              dir)
        : dispatch == 1 ? assign_r(actual, source, dir)
                        : assign_r(actual, checked_source, dir);
      if (actual != expected ||
          static_cast<unsigned>(r) > static_cast<unsigned>(V_LGE) ||
          (result_relation(r) & truth) == 0 ||
          (round_strict_relation(dir) && result_relation(r) != truth) ||
          fpu_get_rounding_direction() != saved) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check native integer conversion against literal directed bounds.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
*/
template <typename T>
bool
finite_integer_conversions_for_type() {
  if (!check_integer_conversion_bounds(T(0), 0, 0, 0) ||
      !check_integer_conversion_bounds(-T(0), 0, 0, 0) ||
      !check_integer_conversion_bounds(T(1.5), 1, 2, 1) ||
      !check_integer_conversion_bounds(T(-1.5), -2, -1, -1) ||
      !check_integer_conversion_bounds(T(2.75), 2, 3, 2) ||
      !check_integer_conversion_bounds(T(-2.75), -3, -2, -2)) {
    return false;
  }
  if constexpr (std::numeric_limits<T>::radix == 2) {
    const T below = std::nextafter(T(1), T(0));
    const T above = std::nextafter(T(1), T(2));
    const T normal = std::numeric_limits<T>::min();
    if (!check_integer_conversion_bounds(below, 0, 1, 0) ||
        !check_integer_conversion_bounds(above, 1, 2, 1) ||
        !check_integer_conversion_bounds(-below, -1, 0, 0) ||
        !check_integer_conversion_bounds(-above, -2, -1, -1) ||
        !check_integer_conversion_bounds(normal, 0, 1, 0) ||
        !check_integer_conversion_bounds(-normal, -1, 0, 0)) {
      return false;
    }
    if constexpr (std::numeric_limits<T>::has_denorm == std::denorm_present) {
      const T tiny = std::numeric_limits<T>::denorm_min();
      if (!check_integer_conversion_bounds(tiny, 0, 1, 0) ||
          !check_integer_conversion_bounds(-tiny, -1, 0, 0)) {
        return false;
      }
    }
    if constexpr (std::numeric_limits<T>::max_exponent >=
                  std::numeric_limits<T>::digits) {
      mpz_class largest =
        (mpz_class(1) << std::numeric_limits<T>::digits) - 1;
      largest <<= static_cast<unsigned>(std::numeric_limits<T>::max_exponent -
                                        std::numeric_limits<T>::digits);
      if (!check_integer_conversion_bounds(std::numeric_limits<T>::max(),
                                           largest, largest, largest) ||
          !check_integer_conversion_bounds(-std::numeric_limits<T>::max(),
                                           -largest, -largest, -largest)) {
        return false;
      }
    }
  }
  return true;
}

#endif // PPL_CAN_CONTROL_FPU

/*!
  \brief Check native integer conversion against literal directed bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
*/
bool
float_to_integer_literal_bounds() {
#if PPL_CAN_CONTROL_FPU
  const auto saved = fpu_get_rounding_direction();
  bool ok = true;
  {
    Integer_Conversion_FPU_Mode mode;
#if PPL_SUPPORTED_FLOAT
    ok = finite_integer_conversions_for_type<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
    ok = finite_integer_conversions_for_type<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
  }
  return fpu_get_rounding_direction() == saved && ok;
#else  // !PPL_CAN_CONTROL_FPU
  return true;
#endif // PPL_CAN_CONTROL_FPU
}

/*!
  \brief A nonrepresentable or invalid result does not supply an integer
    value. Check that the destination remains usable by assigning a fresh
    exact value.
  \param value Input value inspected or supplied by this control.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000261
*/
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
reuse_finite_integer(mpz_class& value) {
  const mpz_class seven(7);
  return assign_r(value, seven, ROUND_NOT_NEEDED) == V_EQ && value == seven;
}

/*!
  \brief Check special native conversion and subsequent finite GMP reuse.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000261
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
nonfinite_integer_conversions_for_type() {
  using Extended_Integer = Checked_Number<mpz_class, Extended_Number_Policy>;
  Checked_Number<T, Extended_Number_Policy> source;
  for (Rounding_Dir dir :
       {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE}) {
    if constexpr (std::numeric_limits<T>::has_infinity) {
      for (int sign : {-1, 1}) {
        const T infinity = T(sign) * std::numeric_limits<T>::infinity();
        source.raw_value() = infinity;
        const Result expected =
          sign < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY;
        Extended_Integer extended;
        if (Checked::assign_mpz_float<Extended_Number_Policy,
                                      Extended_Number_Policy>(
              extended.raw_value(), infinity, dir) != expected ||
            extended.classify() != expected) {
          return false;
        }
        Extended_Integer public_extended;
        if (assign_r(public_extended, source, dir) != expected ||
            public_extended.classify() != expected) {
          return false;
        }
        mpz_class finite(99);
        if (Checked::assign_mpz_float<Check_Overflow_Policy<mpz_class>,
                                      Extended_Number_Policy>(
              finite, infinity, dir) != (expected | V_UNREPRESENTABLE) ||
            !reuse_finite_integer(finite) ||
            assign_r(finite, source, dir) != (expected | V_UNREPRESENTABLE) ||
            !reuse_finite_integer(finite)) {
          return false;
        }
      }
    }
    if constexpr (std::numeric_limits<T>::has_quiet_NaN) {
      const T nan = std::numeric_limits<T>::quiet_NaN();
      source.raw_value() = nan;
      Extended_Integer extended;
      if (Checked::assign_mpz_float<Extended_Number_Policy,
                                    Extended_Number_Policy>(
            extended.raw_value(), nan, dir) != V_NAN ||
          !is_not_a_number(extended)) {
        return false;
      }
      Extended_Integer public_extended;
      mpz_class finite(99);
      if (assign_r(public_extended, source, dir) != V_NAN ||
          !is_not_a_number(public_extended) ||
          Checked::assign_mpz_float<Check_Overflow_Policy<mpz_class>,
                                    Extended_Number_Policy>(finite, nan,
                                                            dir) != V_NAN ||
          !reuse_finite_integer(finite) ||
          assign_r(finite, source, dir) != V_NAN ||
          !reuse_finite_integer(finite)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check special native conversion and subsequent finite GMP reuse.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000261
*/
bool
float_to_integer_special_policies() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = nonfinite_integer_conversions_for_type<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = nonfinite_integer_conversions_for_type<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

/*!
  \brief The oracle uses exact rational floor division, independently of fmod
    and of either checked remainder implementation. The signed cell is
    [-m/2,m/2).
  \param x First source entry value in the independent comparison.
  \param exp Power-of-two exponent of the reference operation.
  \param signed_cell Select the centered signed residue cell.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP mpq_class
dyadic_remainder_oracle(const mpq_class& x, unsigned exp, bool signed_cell) {
  mpz_class m(1);
  mpz_mul_2exp(m.get_mpz_t(), m.get_mpz_t(), exp);
  mpq_class shifted(x);
  if (signed_cell) {
    shifted += mpq_class(m) / 2;
  }
  const mpz_class denominator = shifted.get_den() * m;
  mpz_class periods;
  mpz_fdiv_q(periods.get_mpz_t(), shifted.get_num().get_mpz_t(),
             denominator.get_mpz_t());
  return x - mpq_class(periods * m);
}

/*!
  \brief Check native dyadic residues against independent exact period
    values.
  \tparam T Scalar or control type selected for this verification family.
  \param actual Observed value to compare with the independent expectation.
  \param result Numerical result code produced by the selected operation.
  \param expected Independent expected value or diagnostic result.
  \param direction Rounding request passed to the numerical operation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_dyadic_remainder_value(const T& actual, Result result,
                             const mpq_class& expected,
                             Rounding_Dir direction) {
  // Class and representability precede every payload comparison/conversion.
  if (!result_representable(result) || result_class(result) != VC_NORMAL ||
      (result_relation(result) & VR_EQ) == 0 || !std::isfinite(actual)) {
    return false;
  }
  if (PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG &&
      round_strict_relation(direction) && !round_not_requested(direction) &&
      result_relation(result) != VR_EQ) {
    return false;
  }
  mpq_class rational;
  const Result converted = assign_r(rational, actual, ROUND_NOT_NEEDED);
  return converted == V_EQ && rational == expected;
}

/*!
  \brief Check native dyadic residues against independent exact period
    values.
  \tparam T Scalar or control type selected for this verification family.
  \param x First source entry value in the independent comparison.
  \param exp Power-of-two exponent of the reference operation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_dyadic_remainder(const mpq_class& x, unsigned exp) {
  T source = 0;
  if (assign_r(source, x, ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  const mpq_class modulus = dyadic_remainder_oracle(x, exp, false);
  const mpq_class centered = dyadic_remainder_oracle(x, exp, true);
  const mpq_class m = mpq_class(mpz_class(1) << exp);
  if (!(0 <= modulus && modulus < m && -m / 2 <= centered &&
        centered < m / 2)) {
    return false;
  }
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
#if PPL_CAN_CONTROL_FPU
    if (direction != ROUND_IGNORE) {
      direction = direction | ROUND_STRICT_RELATION;
    }
#endif
    const auto saved_rounding = fpu_get_rounding_direction();
    for (bool signed_cell : {false, true}) {
      const mpq_class& expected = signed_cell ? centered : modulus;
      T direct = 0, alias = source;
      const Result direct_result =
        signed_cell ? smod_2exp_assign_r(direct, source, exp, direction)
                    : umod_2exp_assign_r(direct, source, exp, direction);
      const Result alias_result =
        signed_cell ? smod_2exp_assign_r(alias, alias, exp, direction)
                    : umod_2exp_assign_r(alias, alias, exp, direction);
      if (!check_dyadic_remainder_value(direct, direct_result, expected,
                                        direction) ||
          !check_dyadic_remainder_value(alias, alias_result, expected,
                                        direction) ||
          fpu_get_rounding_direction() != saved_rounding) {
        nout << "dyadic remainder: x=" << x << ", exponent=" << exp
             << ", signed=" << signed_cell << ", direction=" << direction
             << ", expected=" << expected << ", result=" << direct_result
             << ", alias result=" << alias_result << '\n';
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check native dyadic residues against independent exact period
    values.
  \tparam T Scalar or control type selected for this verification family.
  \param group Selected subgroup of independently modeled cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
dyadic_remainder_case(unsigned group) {
  if constexpr (std::numeric_limits<T>::radix != 2) {
    return true;
  }
  std::vector<mpq_class> inputs;
  unsigned exp = 2;
  switch (group) {
  case 0:
    inputs = {mpq_class(-3), mpq_class(-11, 4), mpq_class(-15, 4)};
    break;
  case 1:
    inputs = {mpq_class(3), mpq_class(11, 4), mpq_class(15, 4)};
    break;
  case 2:
    inputs = {mpq_class(-2), mpq_class(2), mpq_class(-6), mpq_class(6)};
    break;
  case 3:
    inputs = {mpq_class(0), mpq_class(-1, 4), mpq_class(1, 4),
              mpq_class(-7, 4), mpq_class(7, 4)};
    break;
  case 4:
    exp = 0;
    inputs = {mpq_class(-3, 4), mpq_class(3, 4),  mpq_class(-1, 4),
              mpq_class(1, 4),  mpq_class(-1, 2), mpq_class(1, 2)};
    break;
  case 5:
    exp = 5;
    inputs = {mpq_class(-63), mpq_class(-49), mpq_class(-35),
              mpq_class(35),  mpq_class(49),  mpq_class(63)};
    break;
  case 6: {
    exp = static_cast<unsigned>(
      std::numeric_limits<unsigned long long>::digits - 1);
    const mpz_class m = mpz_class(1) << exp;
    const mpz_class three_m = 3 * m;
    const mpq_class half = mpq_class(m) / 2;
    const mpq_class quarter = mpq_class(m) / 4;
    const mpq_class three_quarters = mpq_class(three_m) / 4;
    inputs = {-three_quarters, -half, -quarter,
              quarter,         half,  three_quarters};
    break;
  }
  case 7: {
    const mpq_class original(-19, 4);
    T value = 0;
    if (assign_r(value, original, ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    const mpq_class first = dyadic_remainder_oracle(original, 3, true);
    const Result first_result =
      smod_2exp_assign_r(value, value, 3, ROUND_IGNORE);
    if (!check_dyadic_remainder_value(value, first_result, first,
                                      ROUND_IGNORE)) {
      return false;
    }
    const mpq_class second = dyadic_remainder_oracle(first, 1, true);
    if (second != dyadic_remainder_oracle(original, 1, true)) {
      return false;
    }
    const Result result = smod_2exp_assign_r(value, value, 1, ROUND_IGNORE);
    return check_dyadic_remainder_value(value, result, second,
                                        ROUND_IGNORE) &&
           check_dyadic_remainder<T>(first, 1);
  }
  default:
    return false;
  }
  for (const mpq_class& x : inputs) {
    if (!check_dyadic_remainder<T>(x, exp)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check native dyadic residues against independent exact period
    values.
  \param group Selected subgroup of independently modeled cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
supported_dyadic_remainder_case(
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP unsigned group) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = dyadic_remainder_case<float>(group) && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = dyadic_remainder_case<double>(group) && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = dyadic_remainder_case<long double>(group) && ok;
#endif
  return ok;
}

/*!
  \brief Check native dyadic residues against independent exact period
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
signed_dyadic_negative_centering() {
  return supported_dyadic_remainder_case(0);
}

/*!
  \brief Check native dyadic residues against independent exact period
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
signed_dyadic_positive_centering() {
  return supported_dyadic_remainder_case(1);
}

/*!
  \brief Check native dyadic residues against independent exact period
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
signed_dyadic_half_open_cutoffs() {
  return supported_dyadic_remainder_case(2);
}

/*!
  \brief Check native dyadic residues against independent exact period
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
signed_dyadic_centered_values() {
  return supported_dyadic_remainder_case(3);
}

/*!
  \brief Check native dyadic residues against independent exact period
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
signed_dyadic_unit_modulus() {
  return supported_dyadic_remainder_case(4);
}

/*!
  \brief Check native dyadic residues against independent exact period
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
signed_dyadic_translated_periods() {
  return supported_dyadic_remainder_case(5);
}

/*!
  \brief Check native dyadic residues against independent exact period
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
signed_dyadic_full_native_exponent() {
  return supported_dyadic_remainder_case(6);
}

/*!
  \brief Check native dyadic residues against independent exact period
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
signed_dyadic_nested_history() {
  return supported_dyadic_remainder_case(7);
}

// These structures expose unsigned representation fields.  Inspecting them
// neither requires a native arithmetic type in the format nor reads an
// inactive union member.
/*! @verifies PPL-SPEC-001585
 */
bool
raw_half_classification() {
  struct Case {
    uint16_t word;
    bool nan;
    int infinity;
    int zero;
  };

  const std::array<Case, 8> cases = {{{UINT16_C(0x0000), false, 0, 1},
                                      {UINT16_C(0x0001), false, 0, 0},
                                      {UINT16_C(0x03ff), false, 0, 0},
                                      {UINT16_C(0x0400), false, 0, 0},
                                      {UINT16_C(0x3c00), false, 0, 0},
                                      {UINT16_C(0x7bff), false, 0, 0},
                                      {UINT16_C(0x7c00), false, 1, 0},
                                      {UINT16_C(0x7e00), true, 0, 0}}};
  for (const Case& c : cases) {
    for (const bool negative : {false, true}) {
      float_ieee754_half value;
      value.word = static_cast<uint16_t>(
        c.word | (negative ? UINT16_C(0x8000) : UINT16_C(0)));
      const int sign = negative ? -1 : 1;
      if (value.is_nan() != c.nan || value.inf_sign() != sign * c.infinity ||
          value.zero_sign() != sign * c.zero ||
          value.sign_bit() != negative) {
        return false;
      }
    }
  }
  // Every payload bit distinguishes a NaN from infinity, including the
  // quiet bit; the sign has no bearing on the classification.
  for (unsigned bit = 0; bit != 10; ++bit) {
    for (const bool negative : {false, true}) {
      float_ieee754_half value;
      value.word =
        static_cast<uint16_t>(UINT16_C(0x7c00) | (UINT16_C(1) << bit) |
                              (negative ? UINT16_C(0x8000) : 0));
      if (!value.is_nan() || value.inf_sign() != 0 ||
          value.zero_sign() != 0) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001589
 */
bool
raw_half_build() {
  struct Case {
    unsigned long mantissa;
    int exponent;
    uint16_t word;
  };

  // For normal binary16 numbers the leading bit is implicit; at exponent
  // representation zero the stored ten fraction bits encode subnormals.
  const std::array<Case, 8> cases = {{{0, -15, UINT16_C(0x0000)},
                                      {1, -15, UINT16_C(0x0001)},
                                      {1023, -15, UINT16_C(0x03ff)},
                                      {1024, -14, UINT16_C(0x0400)},
                                      {1024, 0, UINT16_C(0x3c00)},
                                      {1536, 0, UINT16_C(0x3e00)},
                                      {2047, 15, UINT16_C(0x7bff)},
                                      {1024, 16, UINT16_C(0x7c00)}}};
  for (const Case& c : cases) {
    for (const bool negative : {false, true}) {
      mpz_class mantissa(c.mantissa);
      float_ieee754_half value;
      value.word = UINT16_C(0xffff);
      value.build(negative, mantissa.get_mpz_t(), c.exponent);
      const uint16_t expected =
        static_cast<uint16_t>(c.word | (negative ? UINT16_C(0x8000) : 0));
      if (value.word != expected) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001587
 */
bool
raw_half_magnitude_neighbors() {
  struct Pair {
    uint16_t lower;
    uint16_t upper;
  };

  const std::array<Pair, 5> pairs = {{{UINT16_C(0x0000), UINT16_C(0x0001)},
                                      {UINT16_C(0x03ff), UINT16_C(0x0400)},
                                      {UINT16_C(0x3bff), UINT16_C(0x3c00)},
                                      {UINT16_C(0x3c00), UINT16_C(0x3c01)},
                                      {UINT16_C(0x7bff), UINT16_C(0x7c00)}}};
  for (const Pair& pair : pairs) {
    for (const bool negative : {false, true}) {
      const uint16_t sign = negative ? UINT16_C(0x8000) : UINT16_C(0);
      float_ieee754_half value;
      value.word = static_cast<uint16_t>(pair.lower | sign);
      value.inc();
      if (value.word != static_cast<uint16_t>(pair.upper | sign)) {
        return false;
      }
      value.dec();
      if (value.word != static_cast<uint16_t>(pair.lower | sign)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001586
    @verifies PPL-SPEC-001588
*/
bool
raw_half_negation_and_limits() {
  const std::array<uint16_t, 6> words = {
    {UINT16_C(0), UINT16_C(1), UINT16_C(0x3c00), UINT16_C(0x7bff),
     UINT16_C(0x7c00), UINT16_C(0x7e01)}};
  for (const uint16_t word : words) {
    float_ieee754_half value;
    value.word = word;
    value.negate();
    if (value.word != static_cast<uint16_t>(word | UINT16_C(0x8000)) ||
        !value.sign_bit()) {
      return false;
    }
    value.negate();
    if (value.word != word || value.sign_bit()) {
      return false;
    }
  }
  for (const bool negative : {false, true}) {
    float_ieee754_half value;
    value.set_max(negative);
    if (value.word != (negative ? UINT16_C(0xfbff) : UINT16_C(0x7bff)) ||
        value.is_nan() || value.inf_sign() != 0) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001585
 */
bool
raw_extended_classification() {
  struct Case {
    uint32_t high;
    uint64_t low;
    bool nan;
    int infinity;
    int zero;
  };

  const std::array<Case, 8> cases = {
    {{UINT32_C(0), UINT64_C(0), false, 0, 1},
     {UINT32_C(0), UINT64_C(1), false, 0, 0},
     {UINT32_C(0), UINT64_C(0x7fffffffffffffff), false, 0, 0},
     {UINT32_C(1), UINT64_C(0x8000000000000000), false, 0, 0},
     {UINT32_C(0x3fff), UINT64_C(0x8000000000000000), false, 0, 0},
     {UINT32_C(0x7ffe), UINT64_C(0xffffffffffffffff), false, 0, 0},
     {UINT32_C(0x7fff), UINT64_C(0x8000000000000000), false, 1, 0},
     {UINT32_C(0x7fff), UINT64_C(0xc000000000000000), true, 0, 0}}};
  for (const Case& c : cases) {
    for (const bool negative : {false, true}) {
      float_intel_double_extended value;
      value.msp = c.high | (negative ? UINT32_C(0x8000) : UINT32_C(0));
      value.lsp = c.low;
      const int sign = negative ? -1 : 1;
      if (value.is_nan() != c.nan || value.inf_sign() != sign * c.infinity ||
          value.zero_sign() != sign * c.zero ||
          value.sign_bit() != negative) {
        return false;
      }
    }
  }
  // The explicit integer bit stays set in canonical x87 NaNs.  Every
  // fraction bit, including its quiet bit, distinguishes them from infinity.
  for (unsigned bit = 0; bit != 63; ++bit) {
    for (const bool negative : {false, true}) {
      float_intel_double_extended value;
      value.msp = negative ? UINT32_C(0xffff) : UINT32_C(0x7fff);
      value.lsp = UINT64_C(0x8000000000000000) | (UINT64_C(1) << bit);
      if (!value.is_nan() || value.inf_sign() != 0 ||
          value.zero_sign() != 0) {
        return false;
      }
    }
  }
  // An unnormal encoding is not a canonical x87 value.  Inspect only the
  // raw zero predicate, without loading these bits into native arithmetic.
  for (const uint32_t high :
       {UINT32_C(1), UINT32_C(0x4001), UINT32_C(0x7fff), UINT32_C(0xffff)}) {
    float_intel_double_extended value;
    value.msp = high;
    value.lsp = 0;
    if (value.zero_sign() != 0) {
      return false;
    }
  }

  return true;
}

/*! @verifies PPL-SPEC-001589
 */
bool
raw_extended_build() {
  struct Case {
    uint64_t mantissa;
    int exponent;
    uint32_t high;
  };

  const std::array<Case, 7> cases = {
    {{UINT64_C(0), -16383, UINT32_C(0)},
     {UINT64_C(1), -16383, UINT32_C(0)},
     {UINT64_C(0x7fffffffffffffff), -16383, UINT32_C(0)},
     {UINT64_C(0x8000000000000000), -16382, UINT32_C(1)},
     {UINT64_C(0x8000000000000001), 0, UINT32_C(0x3fff)},
     {UINT64_C(0xffffffffffffffff), 16383, UINT32_C(0x7ffe)},
     {UINT64_C(0x8000000000000000), 16384, UINT32_C(0x7fff)}}};
  for (const Case& c : cases) {
    for (const bool negative : {false, true}) {
      mpz_class mantissa;
      mpz_import(mantissa.get_mpz_t(), 1, 1, sizeof(c.mantissa), 0, 0,
                 &c.mantissa);
      float_intel_double_extended value;
      value.msp = UINT32_C(0xffffffff);
      value.lsp = UINT64_C(0x123456789abcdef0);
      value.build(negative, mantissa.get_mpz_t(), c.exponent);
      const uint32_t expected_high =
        c.high | (negative ? UINT32_C(0x8000) : UINT32_C(0));
      if (value.msp != expected_high || value.lsp != c.mantissa) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001587
 */
bool
raw_extended_nonunderflow_neighbors() {
  struct Pair {
    uint32_t low_high;
    uint64_t low_low;
    uint32_t high_high;
    uint64_t high_low;
  };

  const std::array<Pair, 4> pairs = {
    {{0, 0, 0, 1},
     {UINT32_C(0x3fff), UINT64_C(0x8000000000000000), UINT32_C(0x3fff),
      UINT64_C(0x8000000000000001)},
     {UINT32_C(0x3fff), UINT64_C(0xffffffffffffffff), UINT32_C(0x4000),
      UINT64_C(0x8000000000000000)},
     {UINT32_C(0x7ffe), UINT64_C(0xffffffffffffffff), UINT32_C(0x7fff),
      UINT64_C(0x8000000000000000)}}};
  for (const Pair& pair : pairs) {
    for (const bool negative : {false, true}) {
      const uint32_t sign = negative ? UINT32_C(0x8000) : UINT32_C(0);
      float_intel_double_extended value;
      value.msp = pair.low_high | sign;
      value.lsp = pair.low_low;
      value.inc();
      if (value.msp != (pair.high_high | sign) ||
          value.lsp != pair.high_low) {
        return false;
      }
      value.dec();
      if (value.msp != (pair.low_high | sign) || value.lsp != pair.low_low) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001586
    @verifies PPL-SPEC-001588
*/
bool
raw_extended_negation_and_limits() {
  for (const uint64_t payload :
       {UINT64_C(0), UINT64_C(1), UINT64_C(0x8000000000000000),
        UINT64_C(0xffffffffffffffff)}) {
    float_intel_double_extended value;
    value.msp = payload == 0 || payload == 1 ? 0 : UINT32_C(0x3fff);
    value.lsp = payload;
    const uint32_t original_high = value.msp;
    value.negate();
    if (value.msp != (original_high | UINT32_C(0x8000)) ||
        value.lsp != payload || !value.sign_bit()) {
      return false;
    }
    value.negate();
    if (value.msp != original_high || value.lsp != payload ||
        value.sign_bit()) {
      return false;
    }
  }
  for (const bool negative : {false, true}) {
    float_intel_double_extended value;
    value.set_max(negative);
    if (value.msp != (negative ? UINT32_C(0xfffe) : UINT32_C(0x7ffe)) ||
        value.lsp != UINT64_C(0xffffffffffffffff) || value.is_nan() ||
        value.inf_sign() != 0) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001587
 */
bool
raw_quad_magnitude_neighbors() {
  struct Pair {
    uint64_t low_high;
    uint64_t low_low;
    uint64_t high_high;
    uint64_t high_low;
  };

  const std::array<Pair, 5> pairs = {
    {{0, 0, 0, 1},
     {UINT64_C(0x0000ffffffffffff), UINT64_C(0xffffffffffffffff),
      UINT64_C(0x0001000000000000), 0},
     {UINT64_C(0x3fff000000000000), 0, UINT64_C(0x3fff000000000000), 1},
     {UINT64_C(0x3fff000000000000), UINT64_C(0xffffffffffffffff),
      UINT64_C(0x3fff000000000001), 0},
     {UINT64_C(0x7ffeffffffffffff), UINT64_C(0xffffffffffffffff),
      UINT64_C(0x7fff000000000000), 0}}};
  for (const Pair& pair : pairs) {
    for (const bool negative : {false, true}) {
      const uint64_t sign = negative ? UINT64_C(0x8000000000000000) : 0;
      float_ieee754_quad value;
      value.msp = pair.low_high | sign;
      value.lsp = pair.low_low;
      value.inc();
      if (value.msp != (pair.high_high | sign) ||
          value.lsp != pair.high_low) {
        return false;
      }
      value.dec();
      if (value.msp != (pair.low_high | sign) || value.lsp != pair.low_low) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001586
    @verifies PPL-SPEC-001588
*/
bool
raw_quad_negation_and_limits() {
  const std::array<Quad_Case, 3> cases = {
    {{0, 0, false, 0, 1},
     {UINT64_C(0x3fff000000000000), UINT64_C(1), false, 0, 0},
     {UINT64_C(0x7fff000000000000), UINT64_C(0), false, 1, 0}}};
  for (const Quad_Case& c : cases) {
    auto value = quad_encoding(c, false);
    value.negate();
    if (value.msp != (c.high | UINT64_C(0x8000000000000000)) ||
        value.lsp != c.low || !value.sign_bit()) {
      return false;
    }
    value.negate();
    if (value.msp != c.high || value.lsp != c.low || value.sign_bit()) {
      return false;
    }
  }
  for (const bool negative : {false, true}) {
    float_ieee754_quad value;
    value.set_max(negative);
    if (value.msp != (negative ? UINT64_C(0xfffeffffffffffff)
                               : UINT64_C(0x7ffeffffffffffff)) ||
        value.lsp != UINT64_C(0xffffffffffffffff) || value.is_nan() ||
        value.inf_sign() != 0) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001587
 */
bool
raw_single_double_magnitude_neighbors() {
  for (const bool negative : {false, true}) {
    const uint32_t sign = negative ? UINT32_C(0x80000000) : 0;
    float_ieee754_single single;
    single.word = UINT32_C(0x3f800000) | sign;
    single.dec();
    if (single.word != (UINT32_C(0x3f7fffff) | sign)) {
      return false;
    }
    float_ieee754_double value;
    value.msp = UINT32_C(0x3ff00000) | sign;
    value.lsp = 0;
    value.dec();
    if (value.msp != (UINT32_C(0x3fefffff) | sign) ||
        value.lsp != UINT32_C(0xffffffff)) {
      return false;
    }
    value.dec();
    if (value.msp != (UINT32_C(0x3fefffff) | sign) ||
        value.lsp != UINT32_C(0xfffffffe)) {
      return false;
    }
    value.negate();
    if (value.msp != (UINT32_C(0x3fefffff) | (sign ^ UINT32_C(0x80000000))) ||
        value.lsp != UINT32_C(0xfffffffe)) {
      return false;
    }
    value.negate();
    if (value.msp != (UINT32_C(0x3fefffff) | sign)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001587
 */
bool
raw_extended_normal_subnormal_boundary() {
  // The least normal magnitude is 2^-16382.  Its predecessor has the
  // subnormal significand 2^63-1 at scale 2^-16445, for either sign.
  for (const bool negative : {false, true}) {
    const uint32_t sign = negative ? UINT32_C(0x8000) : UINT32_C(0);
    float_intel_double_extended value;
    value.msp = sign | UINT32_C(1);
    value.lsp = UINT64_C(0x8000000000000000);
    value.dec();
    if (value.msp != sign || value.lsp != UINT64_C(0x7fffffffffffffff) ||
        value.sign_bit() != negative || value.is_nan() ||
        value.zero_sign() != 0 || value.inf_sign() != 0) {
      return false;
    }
    value.inc();
    if (value.msp != (sign | UINT32_C(1)) ||
        value.lsp != UINT64_C(0x8000000000000000)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001585
 */
bool
raw_ieee_signed_zero_and_nonzero_classification() {
  for (bool negative : {false, true}) {
    const uint32_t sign = negative ? UINT32_C(0x80000000) : 0;
    float_ieee754_single single;
    single.word = sign;
    float_ieee754_double wide;
    wide.msp = sign;
    wide.lsp = 0;
    if (single.zero_sign() != (negative ? -1 : 1) ||
        wide.zero_sign() != (negative ? -1 : 1) || single.is_nan() ||
        wide.is_nan() || single.inf_sign() != 0 || wide.inf_sign() != 0) {
      return false;
    }
    single.word = sign | 1U;
    wide.lsp = 1;
    if (single.zero_sign() != 0 || wide.zero_sign() != 0) {
      return false;
    }
    single.word = sign | UINT32_C(0x3f800000);
    wide.msp = sign | UINT32_C(0x3ff00000);
    wide.lsp = 0;
    if (single.zero_sign() != 0 || wide.zero_sign() != 0) {
      return false;
    }
  }
  return true;
}

#if PPL_CAN_CONTROL_FPU
/*!
  \brief Preserve caller floating state for native unary controls.
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
*/
struct Scoped_Arithmetic_FPU_Mode {
  std::fenv_t saved;

  /*!
    \brief Preserve caller floating state for native unary controls.
    @verifies PPL-SPEC-000325
    @verifies PPL-SPEC-000326
  */
  Scoped_Arithmetic_FPU_Mode() {
    (void)std::fegetenv(&saved);
    fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
  }

  /*!
    \brief Preserve caller floating state for native unary controls.
    @verifies PPL-SPEC-000325
    @verifies PPL-SPEC-000326
  */
  ~Scoped_Arithmetic_FPU_Mode() {
    (void)std::fesetenv(&saved);
  }
};
#endif // PPL_CAN_CONTROL_FPU

/*!
  \brief Check native integral rounding against literal finite results.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000325
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_integral_rounding_literals() {
  struct Cell {
    T input;
    int floor;
    int ceiling;
    int truncated;
  };

  const std::array<Cell, 6> cells = {{{T(-13) / T(4), -4, -3, -3},
                                      {T(-1) / T(2), -1, 0, 0},
                                      {T(0), 0, 0, 0},
                                      {T(1) / T(2), 0, 1, 0},
                                      {T(13) / T(4), 3, 4, 3},
                                      {T(3), 3, 3, 3}}};
  for (const Cell& c : cells) {
    T output = T(99);
    if (floor_assign_r(output, c.input, ROUND_IGNORE) != V_EQ ||
        output != T(c.floor) ||
        ceil_assign_r(output, c.input, ROUND_IGNORE) != V_EQ ||
        output != T(c.ceiling) ||
        trunc_assign_r(output, c.input, ROUND_IGNORE) != V_EQ ||
        output != T(c.truncated)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check native integral rounding against literal finite results.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000325
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_integral_rounding_signed_zeroes() {
  for (bool negative : {false, true}) {
    const T source = std::copysign(T(0), negative ? T(-1) : T(1));
    T output = T(99);
    for (unsigned operation = 0; operation != 3; ++operation) {
      const Result r =
        operation == 0   ? floor_assign_r(output, source, ROUND_IGNORE)
        : operation == 1 ? ceil_assign_r(output, source, ROUND_IGNORE)
                         : trunc_assign_r(output, source, ROUND_IGNORE);
      if (r != V_EQ || output != T(0) || std::signbit(output) != negative ||
          std::signbit(source) != negative) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check native unary and binary-scale NaN propagation.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001711
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_unary_nan_branches() {
  using Number = Checked_Number<T, Trapping_Arithmetic_Policy>;
  Number source, result;
  if (assign_r(source, NOT_A_NUMBER, ROUND_IGNORE) != V_NAN) {
    return false;
  }
  for (unsigned operation = 0; operation != 6; ++operation) {
    Result r = V_EQ;
    switch (operation) {
    case 0:
      r = floor_assign_r(result, source, ROUND_IGNORE);
      break;
    case 1:
      r = ceil_assign_r(result, source, ROUND_IGNORE);
      break;
    case 2:
      r = trunc_assign_r(result, source, ROUND_IGNORE);
      break;
    case 3:
      r = neg_assign_r(result, source, ROUND_IGNORE);
      break;
    case 4:
      r = abs_assign_r(result, source, ROUND_IGNORE);
      break;
    case 5:
      r = sqrt_assign_r(result, source, ROUND_IGNORE);
      break;
    }
    if (r != V_NAN || !is_not_a_number(result) || !is_not_a_number(source)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check native unary and binary-scale NaN propagation.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001711
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_binary_scale_nan_branches() {
  using Number = Checked_Number<T, Trapping_Arithmetic_Policy>;
  Number source, result;
  if (assign_r(source, NOT_A_NUMBER, ROUND_IGNORE) != V_NAN) {
    return false;
  }
  for (unsigned operation = 0; operation != 4; ++operation) {
    Result r = V_EQ;
    switch (operation) {
    case 0:
      r = add_2exp_assign_r(result, source, 3, ROUND_IGNORE);
      break;
    case 1:
      r = sub_2exp_assign_r(result, source, 3, ROUND_IGNORE);
      break;
    case 2:
      r = mul_2exp_assign_r(result, source, 3, ROUND_IGNORE);
      break;
    case 3:
      r = div_2exp_assign_r(result, source, 3, ROUND_IGNORE);
      break;
    }
    if (r != V_NAN || !is_not_a_number(result) || !is_not_a_number(source)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check enabled nonfinite native dyadic modulus causes.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_dyadic_modulus_special_branches() {
  using Number = Checked_Number<T, Trapping_Arithmetic_Policy>;
  for (int sign : {-1, 0, 1}) {
    Number source, result;
    const Result expected = sign == 0 ? V_NAN : V_INF_MOD;
    const Result assigned =
      sign < 0   ? assign_r(source, MINUS_INFINITY, ROUND_IGNORE)
      : sign > 0 ? assign_r(source, PLUS_INFINITY, ROUND_IGNORE)
                 : assign_r(source, NOT_A_NUMBER, ROUND_IGNORE);
    if (result_class(assigned) != (sign == 0  ? VC_NAN
                                   : sign < 0 ? VC_MINUS_INFINITY
                                              : VC_PLUS_INFINITY)) {
      return false;
    }
    for (bool centered : {false, true}) {
      const Result r =
        centered ? smod_2exp_assign_r(result, source, 3, ROUND_IGNORE)
                 : umod_2exp_assign_r(result, source, 3, ROUND_IGNORE);
      if (r != expected || !is_not_a_number(result)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check exact rational conversion at native range and underflow seams.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000205
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_rational_overflow_branches() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  for (unsigned excess : {0U, 2U}) {
    mpz_class power = 1;
    power <<=
      static_cast<unsigned>(std::numeric_limits<T>::max_exponent) + excess;
    // A denominator of three forces rational conversion. The numerator is
    // coprime to three and the exact magnitude is above2^max_exponent.
    for (int sign : {-1, 1}) {
      const mpq_class source(sign * (3 * power + 1), mpz_class(3));
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
        Number result;
        const Result r = assign_r(result, source, dir);
        const bool finite = sign > 0 ? round_down(dir) : round_up(dir);
        const Result expected = sign > 0
                                  ? finite ? V_GT_SUP : V_LT_PLUS_INFINITY
                                : finite ? V_LT_INF
                                         : V_GT_MINUS_INFINITY;
        if (r != expected || is_not_a_number(result)) {
          return false;
        }
        if (finite) {
          const T bound = sign > 0 ? std::numeric_limits<T>::max()
                                   : -std::numeric_limits<T>::max();
          if (result.raw_value() != bound || infinity_sign(result) != 0) {
            return false;
          }
        } else if (infinity_sign(result) != sign) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check exact rational conversion at native range and underflow seams.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000205
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_half_subnormal_rational_branches() {
  if constexpr (std::numeric_limits<T>::has_denorm != std::denorm_present) {
    return true;
  }
  using Number = Checked_Number<T, Extended_Number_Policy>;
  mpz_class denominator = 1;
  denominator <<=
    static_cast<unsigned>(std::numeric_limits<T>::digits -
                          std::numeric_limits<T>::min_exponent + 1);
  for (int sign : {-1, 1}) {
    const mpq_class source(mpz_class(sign), denominator);
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
      Number result;
      const Result r = assign_r(result, source, dir);
      const bool away = sign > 0 ? round_up(dir) : round_down(dir);
      const T magnitude = std::numeric_limits<T>::denorm_min();
      const T expected = away ? (sign < 0 ? -magnitude : magnitude) : T(0);
      if (result.raw_value() != expected || is_not_a_number(result) ||
          infinity_sign(result) != 0 ||
          r != (away       ? sign > 0 ? V_LT : V_GT
                : sign > 0 ? V_GT
                           : V_LT)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Run native unary and conversion-boundary controls for supported
    formats.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-001711
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000205
*/
bool
supported_native_new_branch_family(unsigned family) {
#if PPL_CAN_CONTROL_FPU
  Scoped_Arithmetic_FPU_Mode guard;
#endif // PPL_CAN_CONTROL_FPU
  const auto check = [family](auto exemplar) {
    using T = decltype(exemplar);
    switch (family) {
    case 0:
      return native_integral_rounding_literals<T>();
    case 1:
      return native_integral_rounding_signed_zeroes<T>();
    case 2:
      return native_unary_nan_branches<T>();
    case 3:
      return native_binary_scale_nan_branches<T>();
    case 4:
      return native_dyadic_modulus_special_branches<T>();
    case 5:
      return native_rational_overflow_branches<T>();
    case 6:
      return native_half_subnormal_rational_branches<T>();
    }
    return false;
  };
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = check(float(0)) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = check(double(0)) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = check(static_cast<long double>(0)) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  (void)check;
  return ok;
}

/*!
  \brief Check finite native integral rounding and signed zero.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000325
*/
bool
native_floor_ceiling_truncation_literals() {
  return supported_native_new_branch_family(0);
}

/*!
  \brief Check finite native integral rounding and signed zero.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000325
*/
bool
native_integral_rounding_preserves_signed_zeroes() {
  return supported_native_new_branch_family(1);
}

/*!
  \brief Check native special unary and binary-scale results.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001711
*/
bool
native_unary_nan_causes_and_payload_classes() {
  return supported_native_new_branch_family(2);
}

/*!
  \brief Check native special unary and binary-scale results.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001711
*/
bool
native_binary_scaling_nan_causes() {
  return supported_native_new_branch_family(3);
}

/*!
  \brief Check diagnosed nonfinite native modulus results.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
native_dyadic_modulus_nonfinite_causes() {
  return supported_native_new_branch_family(4);
}

/*!
  \brief Check rational conversion at native underflow and overflow
    boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000205
*/
bool
native_rational_directed_overflow_bounds() {
  return supported_native_new_branch_family(5);
}

/*!
  \brief Check rational conversion at native underflow and overflow
    boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000205
*/
bool
native_half_subnormal_rational_bounds() {
  return supported_native_new_branch_family(6);
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Check checked NaN assignment across native floating formats.
  \tparam To Scalar or control type selected for this verification family.
  \tparam From Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
*/
template <typename To, typename From>
bool
native_nan_assignment_pair() {
  using Destination = Checked_Number<To, Trapping_Arithmetic_Policy>;
  using Source = Checked_Number<From, Trapping_Arithmetic_Policy>;
  Source source;
  Destination result;
  if (assign_r(source, NOT_A_NUMBER, ROUND_IGNORE) != V_NAN) {
    return false;
  }
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
    if (assign_r(result, source, dir) != V_NAN || !is_not_a_number(result) ||
        !is_not_a_number(source)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check exact finite assignment across native floating formats.
  \tparam To Scalar or control type selected for this verification family.
  \tparam From Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000343
*/
template <typename To, typename From>
bool
native_finite_assignment_pair() {
  using Destination = Checked_Number<To, Trapping_Arithmetic_Policy>;
  using Source = Checked_Number<From, Trapping_Arithmetic_Policy>;
  for (int sign : {-1, 1}) {
    Source source;
    Destination result;
    const From input = sign < 0 ? From(-1.5) : From(1.5);
    if (assign_r(source, input, ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      const Result r = assign_r(result, source, dir);
      if (result_class(r) != VC_NORMAL || (result_relation(r) & VR_EQ) == 0 ||
          result.raw_value() != (sign < 0 ? To(-1.5) : To(1.5)) ||
          source.raw_value() != input) {
        return false;
      }
    }
  }
  return true;
}

#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
/*!
  \brief PPL_SUPPORTED_LONG_DOUBLE
  \param nan Whether NaN is expected or its classification is requested.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000343
*/
bool
native_assignment_type_matrix(bool nan) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#if PPL_CAN_CONTROL_FPU
  Scoped_Arithmetic_FPU_Mode guard;
#endif // PPL_CAN_CONTROL_FPU
  const auto check = [nan](auto destination, auto source) {
    using To = decltype(destination);
    using From = decltype(source);
    return nan ? native_nan_assignment_pair<To, From>()
               : native_finite_assignment_pair<To, From>();
  };
#if PPL_SUPPORTED_FLOAT
  ok = check(float(0), float(0)) && ok;
#if PPL_SUPPORTED_DOUBLE
  ok = check(float(0), double(0)) && ok;
  ok = check(double(0), float(0)) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = check(float(0), static_cast<long double>(0)) && ok;
  ok = check(static_cast<long double>(0), float(0)) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = check(double(0), double(0)) && ok;
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = check(double(0), static_cast<long double>(0)) && ok;
  ok = check(static_cast<long double>(0), double(0)) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = check(static_cast<long double>(0), static_cast<long double>(0)) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  (void)check;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
  (void)nan;
  return ok;
}

/*!
  \brief Check checked NaN transfer across native formats.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
*/
bool
native_checked_nan_assignment_matrix() {
  return native_assignment_type_matrix(true);
}

/*!
  \brief Check exact finite transfer across native formats.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000343
*/
bool
native_exact_finite_assignment_matrix() {
  return native_assignment_type_matrix(false);
}

/*!
  \brief Check native binary power offsets against literal exact answers.
  \tparam T Scalar or control type selected for this verification family.
  \param subtract Select subtraction rather than addition.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000504
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_finite_binary_offsets(bool subtract) {
  using Number = Checked_Number<T, Trapping_Arithmetic_Policy>;

  struct Cell {
    int input;
    unsigned exponent;
    int added;
    int subtracted;
  };

  const std::array<Cell, 6> cells = {{{-13, 0, -12, -14},
                                      {-13, 3, -5, -21},
                                      {-1, 0, 0, -2},
                                      {0, 3, 8, -8},
                                      {3, 0, 4, 2},
                                      {13, 3, 21, 5}}};
  for (const Cell& c : cells) {
    Number source, result;
    if (assign_r(source, T(c.input), ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION}) {
      const Result r = subtract
                         ? sub_2exp_assign_r(result, source, c.exponent, dir)
                         : add_2exp_assign_r(result, source, c.exponent, dir);
      if (result_class(r) != VC_NORMAL || (result_relation(r) & VR_EQ) == 0 ||
          result.raw_value() != T(subtract ? c.subtracted : c.added) ||
          source.raw_value() != T(c.input)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check native binary arithmetic propagates each NaN operand.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_binary_nan_result_causes() {
  using Number = Checked_Number<T, Trapping_Arithmetic_Policy>;
  Number nan, finite, result;
  if (assign_r(nan, NOT_A_NUMBER, ROUND_IGNORE) != V_NAN ||
      assign_r(finite, T(3), ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  for (unsigned operation = 0; operation != 4; ++operation) {
    for (bool left_nan : {false, true}) {
      const Number& x = left_nan ? nan : finite;
      const Number& y = left_nan ? finite : nan;
      Result r = V_EQ;
      switch (operation) {
      case 0:
        r = add_assign_r(result, x, y, ROUND_UP);
        break;
      case 1:
        r = sub_assign_r(result, x, y, ROUND_DOWN);
        break;
      case 2:
        r = mul_assign_r(result, x, y, ROUND_UP);
        break;
      case 3:
        r = div_assign_r(result, x, y, ROUND_DOWN);
        break;
      }
      if (r != V_NAN || !is_not_a_number(result) || !is_not_a_number(nan) ||
          finite.raw_value() != T(3)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check native remainder propagates either NaN operand.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_remainder_nan_causes() {
  using Number = Checked_Number<T, Trapping_Arithmetic_Policy>;
  Number nan, finite, result;
  if (assign_r(nan, NOT_A_NUMBER, ROUND_IGNORE) != V_NAN ||
      assign_r(finite, T(7), ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  for (bool left_nan : {false, true}) {
    const Number& x = left_nan ? nan : finite;
    const Number& y = left_nan ? finite : nan;
    if (rem_assign_r(result, x, y, ROUND_IGNORE) != V_NAN ||
        !is_not_a_number(result) || !is_not_a_number(nan) ||
        finite.raw_value() != T(7)) {
      return false;
    }
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Check finite native classification without special-value
    capabilities.
  @verifies PPL-SPEC-000322
*/
struct Finite_Classification_Policy : Trapping_Arithmetic_Policy {
  static constexpr bool has_infinity = false;
  static constexpr bool has_nan = false;
};

/*!
  \brief Check finite native classification without special-value
    capabilities.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000322
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_finite_classification_requests() {
  using Number = Checked_Number<T, Finite_Classification_Policy>;
  for (int literal : {-3, 0, 3}) {
    Number source;
    if (assign_r(source, T(literal), ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    for (bool nan : {false, true}) {
      for (bool infinity : {false, true}) {
        for (bool sign : {false, true}) {
          const Result expected = !sign         ? V_LGE
                                  : literal < 0 ? V_LT
                                  : literal > 0 ? V_GT
                                                : V_EQ;
          if (source.classify(nan, infinity, sign) != expected ||
              source.raw_value() != T(literal)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE

/*!
  \brief Reconstruct a finite radix-two value one bit at a time. This
    independent oracle neither calls PPL/GMP native conversion nor extracts
    machine words.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000506
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP mpq_class
native_rational_bit_oracle(T value) {
  if (value == T(0)) {
    return 0;
  }
  const bool negative = value < T(0);
  int exponent = 0;
  T fraction = std::frexp(negative ? -value : value, &exponent);
  mpz_class significand = 0;
  const int precision = std::numeric_limits<T>::digits;
  for (int bit = 0; bit != precision; ++bit) {
    fraction *= T(2);
    significand *= 2;
    if (fraction >= T(1)) {
      ++significand;
      fraction -= T(1);
    }
  }
  mpq_class exact(significand);
  if (exponent >= precision) {
    exact *= mpz_class(1) << (exponent - precision);
  } else {
    exact /= mpz_class(1) << (precision - exponent);
  }
  return negative ? -exact : exact;
}

/*!
  \brief Check full-significand native integer quotients with an exact bit
    oracle.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000506
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_integral_quotient_significand_chunks() {
  using Number = Checked_Number<T, Trapping_Arithmetic_Policy>;
  const int precision = std::numeric_limits<T>::digits;
  for (int delta : {2, 4}) {
    const mpz_class magnitude = (mpz_class(1) << precision) + delta;
    for (int sign : {-1, 1}) {
      const T native_magnitude = std::ldexp(T(1), precision) + T(delta);
      const T input = sign < 0 ? -native_magnitude : native_magnitude;
      const mpz_class exact_input = sign < 0 ? -magnitude : magnitude;
      if (native_rational_bit_oracle(input) != mpq_class(exact_input)) {
        return false;
      }
      const mpz_class numerator = 4 * exact_input;
      mpz_class integer;
      mpz_tdiv_q_ui(integer.get_mpz_t(), numerator.get_mpz_t(), 3);
      Number x, y, output;
      if (assign_r(x, input, ROUND_NOT_NEEDED) != V_EQ ||
          assign_r(y, T(0.75), ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
      for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                               ROUND_UP | ROUND_STRICT_RELATION}) {
        // All resulting magnitudes lie in [2^p,2^(p+1)), where native
        // spacing is two. Round the exact truncated integer to that grid.
        mpz_class expected;
        if (round_down(dir)) {
          mpz_fdiv_q_2exp(expected.get_mpz_t(), integer.get_mpz_t(), 1);
        } else {
          mpz_cdiv_q_2exp(expected.get_mpz_t(), integer.get_mpz_t(), 1);
        }
        expected *= 2;
        const Result_Relation relation = integer == expected  ? VR_EQ
                                         : integer > expected ? VR_GT
                                                              : VR_LT;
        const Result r = idiv_assign_r(output, x, y, dir);
        if (result_class(r) != VC_NORMAL ||
            (result_relation(r) & relation) == 0 ||
            native_rational_bit_oracle(output.raw_value()) !=
              mpq_class(expected) ||
            x.raw_value() != input || y.raw_value() != T(0.75)) {
          nout << "integral quotient: precision=" << precision
               << ", input=" << exact_input << ", expected=" << expected
               << ", result=" << r << endl;
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Run native arithmetic extension controls across supported formats.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-000322
  @verifies PPL-SPEC-000506
*/
bool
supported_native_extension_family(unsigned family) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#if PPL_CAN_CONTROL_FPU
  Scoped_Arithmetic_FPU_Mode guard;
#endif // PPL_CAN_CONTROL_FPU
  const auto check = [family](auto exemplar) {
    using T = decltype(exemplar);
    switch (family) {
    case 0:
      return native_finite_binary_offsets<T>(false);
    case 1:
      return native_finite_binary_offsets<T>(true);
    case 2:
      return native_binary_nan_result_causes<T>();
    case 3:
      return native_remainder_nan_causes<T>();
    case 4:
      return native_finite_classification_requests<T>();
    case 5:
      return native_integral_quotient_significand_chunks<T>();
    }
    return false;
  };
#if PPL_SUPPORTED_FLOAT
  ok = check(float(0)) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = check(double(0)) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = check(static_cast<long double>(0)) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  (void)check;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
  (void)family;
  return ok;
}

/*!
  \brief Check exact native binary power offsets.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000504
*/
bool
native_finite_binary_add_offsets() {
  return supported_native_extension_family(0);
}

/*!
  \brief Check exact native binary power offsets.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000504
*/
bool
native_finite_binary_subtract_offsets() {
  return supported_native_extension_family(1);
}

/*!
  \brief Check native binary NaN result propagation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
*/
bool
native_binary_nan_result_propagation() {
  return supported_native_extension_family(2);
}

/*!
  \brief Check native remainder NaN result propagation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
native_remainder_nan_result_propagation() {
  return supported_native_extension_family(3);
}

/*!
  \brief Check selective native classification under a finite policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000322
*/
bool
native_finite_policy_classification_options() {
  return supported_native_extension_family(4);
}

/*!
  \brief Check native truncated quotients preserve their full significands.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000506
*/
bool
native_integral_quotient_full_significands() {
  return supported_native_extension_family(5);
}

// Finite mathematical-value inclusion accounts for significand precision,
// exponent ranges and normalized hexadecimal representations.
/*! @verifies PPL-SPEC-001014 Checks the complete named finite-value relation
 * against independently justified literal outcomes. */
bool
format_finite_representability_pairs(bool binary_only) {
  const Floating_Point_Format formats[] = {
    IEEE754_HALF,          IEEE754_SINGLE, IEEE754_DOUBLE, IEEE754_QUAD,
    INTEL_DOUBLE_EXTENDED, IBM_SINGLE,     IBM_DOUBLE};
  const bool expected[7][7] = {
    {false, true, true, true, true, true, true},
    {false, false, true, true, true, true, true},
    {false, false, false, true, true, false, true},
    {false, false, false, false, false, false, false},
    {false, false, false, true, false, false, false},
    {false, true, true, true, true, false, true},
    {false, false, true, true, true, false, false}};
  bool ok = true;
  for (unsigned i = 0; i != 7; ++i) {
    for (unsigned j = 0; j != 7; ++j) {
      if ((i < 5 && j < 5) != binary_only) {
        continue;
      }
      const bool actual = is_less_precise_than(formats[i], formats[j]);
      if (actual != expected[i][j]) {
        nout << "finite format pair " << i << ',' << j
             << ": actual=" << actual << ", expected=" << expected[i][j]
             << endl;
        ok = false;
      }
    }
  }
  return ok;
}

/*!
  \brief Check finite floating format inclusion against its explicit
    parameters.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001014
*/
bool
format_finite_binary_comparison_contract() {
  return format_finite_representability_pairs(true);
}

/*!
  \brief Check finite floating format inclusion against its explicit
    parameters.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001014
*/
bool
format_finite_hexadecimal_comparison_contract() {
  return format_finite_representability_pairs(false);
}

// Binary64 has an 11-bit exponent and 52-bit trailing significand split
// across msp/lsp. All-ones exponent is infinite iff all52 payload bits are0;
// every other payload is NaN, independently of its sign and quiet bit.
/*! @verifies PPL-SPEC-001585
 */
bool
binary64_low_word_nan_payloads_are_distinct_from_signed_infinities() {
  for (bool negative : {false, true}) {
    for (unsigned bit = 0; bit != 32; ++bit) {
      float_ieee754_double value;
      value.msp = UINT32_C(0x7ff00000) |
                  (negative ? UINT32_C(0x80000000) : UINT32_C(0));
      value.lsp = UINT32_C(1) << bit;
      if (!value.is_nan() || value.inf_sign() != 0 ||
          value.zero_sign() != 0 || value.sign_bit() != negative) {
        return false;
      }
      value.negate();
      if (!value.is_nan() || value.inf_sign() != 0 ||
          value.sign_bit() == negative) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001585
 */
bool
binary64_high_word_nan_payloads_preserve_quiet_and_signaling_classes() {
  for (bool negative : {false, true}) {
    for (unsigned bit = 0; bit != 20; ++bit) {
      float_ieee754_double value;
      value.msp = UINT32_C(0x7ff00000) | (UINT32_C(1) << bit) |
                  (negative ? UINT32_C(0x80000000) : UINT32_C(0));
      value.lsp = UINT32_C(0);
      if (!value.is_nan() || value.inf_sign() != 0 ||
          value.zero_sign() != 0 || value.sign_bit() != negative) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001585
 */
bool
binary64_all_ones_exponents_distinguish_zero_and_nonzero_payloads() {
  for (bool negative : {false, true}) {
    for (uint32_t high : {UINT32_C(0), UINT32_C(1), UINT32_C(0x00080000),
                          UINT32_C(0x000fffff)}) {
      for (uint32_t low : {UINT32_C(0), UINT32_C(1), UINT32_C(0xffffffff)}) {
        float_ieee754_double value;
        value.msp = UINT32_C(0x7ff00000) | high |
                    (negative ? UINT32_C(0x80000000) : UINT32_C(0));
        value.lsp = low;
        const bool nan = high != 0 || low != 0;
        const int infinity = nan ? 0 : negative ? -1 : 1;
        if (value.is_nan() != nan || value.inf_sign() != infinity ||
            value.zero_sign() != 0 || value.sign_bit() != negative) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001585
 */
bool
binary64_finite_exponents_ignore_significand_payload_for_nan_classification() {
  for (bool negative : {false, true}) {
    for (uint32_t exponent :
         {UINT32_C(0), UINT32_C(1), UINT32_C(0x3ff), UINT32_C(0x7fe)}) {
      for (uint32_t high :
           {UINT32_C(0), UINT32_C(0x00080000), UINT32_C(0x000fffff)}) {
        for (uint32_t low :
             {UINT32_C(0), UINT32_C(1), UINT32_C(0xffffffff)}) {
          float_ieee754_double value;
          value.msp = (exponent << 20) | high |
                      (negative ? UINT32_C(0x80000000) : UINT32_C(0));
          value.lsp = low;
          const int zero =
            exponent == 0 && high == 0 && low == 0 ? (negative ? -1 : 1) : 0;
          if (value.is_nan() || value.inf_sign() != 0 ||
              value.zero_sign() != zero || value.sign_bit() != negative) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief A NaN-only call does not exercise the finite continuation of the
    same checked native instantiation.  Use exact quarter integers on both
    sides of each modulus seam, then reuse the actual destination after a
    fault.
  \tparam T Scalar or control type selected for this verification family.
  \param operation Operation index selected by the independent model.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000505
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
  @verifies PPL-SPEC-001711
  @verifies PPL-SPEC-001713
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_binary_scale_finite_recovery(unsigned operation) {
  using Number = Checked_Number<T, Trapping_Arithmetic_Policy>;
  for (unsigned exponent : {0U, 1U, 3U, 7U}) {
    const int modulus = 1 << exponent;
    for (int numerator :
         {-67, -33, -17, -16, -15, -1, 0, 1, 15, 16, 17, 33, 67}) {
      const T raw = T(numerator) / T(4);
      mpq_class exact(numerator, 4);
      exact.canonicalize();
      if (operation == 0) {
        exact *= modulus;
      } else if (operation == 1) {
        exact /= modulus;
      } else {
        mpz_class remainder;
        const mpz_class integer_modulus(4 * modulus);
        const mpz_class integer_numerator(numerator);
        mpz_fdiv_r(remainder.get_mpz_t(), integer_numerator.get_mpz_t(),
                   integer_modulus.get_mpz_t());
        if (operation == 2 && 2 * remainder >= integer_modulus) {
          remainder -= integer_modulus;
        }
        exact = mpq_class(remainder, mpz_class(4));
        exact.canonicalize();
      }
      for (Rounding_Dir direction : {ROUND_DOWN | ROUND_STRICT_RELATION,
                                     ROUND_UP | ROUND_STRICT_RELATION}) {
        for (bool alias : {false, true}) {
          Number source, separate;
          if (assign_r(source, raw, ROUND_NOT_NEEDED) != V_EQ) {
            return false;
          }
          Number& output = alias ? source : separate;
          const Result result =
            operation == 0
              ? mul_2exp_assign_r(output, source, exponent, direction)
            : operation == 1
              ? div_2exp_assign_r(output, source, exponent, direction)
            : operation == 2
              ? smod_2exp_assign_r(output, source, exponent, direction)
              : umod_2exp_assign_r(output, source, exponent, direction);
          if (result_class(result) != VC_NORMAL ||
              (result_relation(result) & VR_EQ) == 0 ||
              native_rational_bit_oracle(output.raw_value()) != exact ||
              (!alias && source.raw_value() != raw)) {
            nout << "binary scale finite: bytes=" << sizeof(T)
                 << ", operation=" << operation << ", numerator=" << numerator
                 << ", exponent=" << exponent << ", direction=" << direction
                 << ", alias=" << alias << ", result=" << result
                 << ", actual="
                 << native_rational_bit_oracle(output.raw_value())
                 << ", expected=" << exact << '\n';
            return false;
          }

          // The operand is a representable quiet NaN; the checked policy
          // diagnoses it before numerical scaling or modulus is attempted.
          if (assign_r(output, NOT_A_NUMBER, ROUND_IGNORE) != V_NAN) {
            return false;
          }
          const Result nan_result =
            operation == 0
              ? mul_2exp_assign_r(output, output, exponent, direction)
            : operation == 1
              ? div_2exp_assign_r(output, output, exponent, direction)
            : operation == 2
              ? smod_2exp_assign_r(output, output, exponent, direction)
              : umod_2exp_assign_r(output, output, exponent, direction);
          if (nan_result != V_NAN || !is_not_a_number(output)) {
            nout << "binary scale NaN: operation=" << operation
                 << ", result=" << nan_result << '\n';
            return false;
          }
          // Restore independently before inspecting or using a finite value.
          if (assign_r(output, T(5), ROUND_NOT_NEEDED) != V_EQ ||
              output.raw_value() != T(5)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Run native binary-scale and residue recovery controls.
  \param operation Operation index selected by the independent model.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000505
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
  @verifies PPL-SPEC-001711
  @verifies PPL-SPEC-001713
*/
bool
supported_binary_scale_recovery(unsigned operation) {
  bool good = true;
#if PPL_SUPPORTED_FLOAT
  good = native_binary_scale_finite_recovery<float>(operation) && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = native_binary_scale_finite_recovery<double>(operation) && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good = native_binary_scale_finite_recovery<long double>(operation) && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  PPL_USED(operation);
  return good;
}

/*!
  \brief Check native binary scaling aliases and recovery after NaN.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000505
  @verifies PPL-SPEC-001711
*/
bool
checked_native_binary_multiplication_handles_finite_aliases_and_nan_recovery() {
  return supported_binary_scale_recovery(0);
}

/*!
  \brief Check native binary scaling aliases and recovery after NaN.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000505
  @verifies PPL-SPEC-001711
*/
bool
checked_native_binary_division_handles_finite_aliases_and_nan_recovery() {
  return supported_binary_scale_recovery(1);
}

/*!
  \brief Check native dyadic residue seams and reusable output aliases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
  @verifies PPL-SPEC-001713
*/
bool
checked_native_centered_modulus_handles_both_seams_aliases_and_nan_recovery() {
  return supported_binary_scale_recovery(2);
}

/*!
  \brief Check native dyadic residue seams and reusable output aliases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
  @verifies PPL-SPEC-001713
*/
bool
checked_native_unsigned_modulus_handles_negative_inputs_aliases_and_nan_recovery() {
  return supported_binary_scale_recovery(3);
}

/*!
  \brief Check_Overflow_Policy deliberately leaves check_div_zero disabled.
    For IEC559 native arithmetic, nonzero finite / signed zero is a signed
    infinity. Debug_WRD instead requests a checked fault. Neither path
    divides integers.
  @verifies PPL-SPEC-001712
*/
class Scoped_Nonstop_Quotient_Environment {
public:
  /*!
    \brief Preserve the nontrapping environment for signed-zero quotient
      checks.
    @verifies PPL-SPEC-001712
  */
  Scoped_Nonstop_Quotient_Environment()
    : saved(std::fegetenv(&original) == 0), held(false) {
    if (saved) {
      std::fenv_t ignored;
      held = std::feholdexcept(&ignored) == 0;
      if (held) {
        set_rounding_for_PPL();
      }
    }
  }

  /*!
    \brief Preserve the nontrapping environment for signed-zero quotient
      checks.
    @verifies PPL-SPEC-001712
  */
  ~Scoped_Nonstop_Quotient_Environment() {
    if (saved) {
      (void)std::fesetenv(&original);
    }
  }

  /*!
    \brief Preserve the nontrapping environment for signed-zero quotient
      checks.
    \return Whether a nontrapping floating environment was established.
    @verifies PPL-SPEC-001712
  */
  bool
  ready() const {
    return held;
  }

private:
  std::fenv_t original;
  bool saved;
  bool held;
};

/*!
  \brief Check native signed-zero quotient policy choices and finite
    recovery.
  \tparam T Scalar or control type selected for this verification family.
  \param negative_numerator Whether the finite quotient numerator is
    negative.
  \param checked Select enabled diagnostic checks rather than transparent
    arithmetic.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
native_zero_quotient_policy_cells(bool negative_numerator, bool checked) {
  if (!std::numeric_limits<T>::is_iec559 ||
      !std::numeric_limits<T>::has_infinity) {
    return true;
  }
  Scoped_Nonstop_Quotient_Environment environment;
  if (!environment.ready()) {
    nout << "cannot establish a nontrapping native floating environment"
         << endl;
    return true;
  }
  using Native = Checked_Number<T, Check_Overflow_Policy<T>>;
  using Guarded = Checked_Number<T, Debug_WRD_Extended_Number_Policy>;
  for (T magnitude : {T(1), T(3), T(17)}) {
    for (bool negative_zero : {false, true}) {
      for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        const T numerator = negative_numerator ? -magnitude : magnitude;
        const T denominator =
          std::copysign(T(0), negative_zero ? T(-1) : T(1));
        const T saved_numerator = numerator;
        const bool saved_zero_sign = std::signbit(denominator);
        if (checked) {
          Guarded output;
          if (assign_r(output, T(13), ROUND_NOT_NEEDED) != V_EQ) {
            return false;
          }
          const Result status =
            idiv_assign_r(output, numerator, denominator, direction);
          if (status != V_DIV_ZERO || !is_not_a_number(output)) {
            return false;
          }
          if (idiv_assign_r(output, T(-7), T(2), direction) != V_EQ ||
              output.raw_value() != T(-3)) {
            return false;
          }
        } else {
          Native output;
          if (assign_r(output, T(13), ROUND_NOT_NEEDED) != V_EQ) {
            return false;
          }
          const Result status =
            idiv_assign_r(output, numerator, denominator, direction);
          // The delegated quotient retains its directed relation; its
          // infinity sign is the xor of the two finite/zero operand signs.
          if (!result_representable(status) ||
              (result_relation(status) & VR_EQ) == 0 ||
              !std::isinf(output.raw_value()) ||
              std::signbit(output.raw_value()) !=
                (negative_numerator != negative_zero)) {
            return false;
          }
          if (idiv_assign_r(output, T(7), T(-2), direction) != V_EQ ||
              output.raw_value() != T(-3)) {
            return false;
          }
        }
        if (numerator != saved_numerator || denominator != T(0) ||
            std::signbit(denominator) != saved_zero_sign) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check native signed-zero quotient policy choices and finite
    recovery.
  \param negative Select the negative input/sign case.
  \param checked Select enabled diagnostic checks rather than transparent
    arithmetic.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
*/
bool
native_zero_quotient_supported_types([[maybe_unused]] bool negative,
                                     [[maybe_unused]] bool checked) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_zero_quotient_policy_cells<float>(negative, checked) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_zero_quotient_policy_cells<double>(negative, checked) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok =
    native_zero_quotient_policy_cells<long double>(negative, checked) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check native signed-zero quotient policy choices and finite
    recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
*/
bool
native_integral_quotient_of_positive_values_respects_both_zero_signs() {
  return native_zero_quotient_supported_types(false, false);
}

/*!
  \brief Check native signed-zero quotient policy choices and finite
    recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
*/
bool
native_integral_quotient_of_negative_values_respects_both_zero_signs() {
  return native_zero_quotient_supported_types(true, false);
}

/*!
  \brief Check native signed-zero quotient policy choices and finite
    recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
*/
bool
checked_integral_quotient_faults_on_each_signed_zero_then_recovers() {
  return native_zero_quotient_supported_types(false, true) &&
         native_zero_quotient_supported_types(true, true);
}

/*!
  \brief Check exact native integral quotients against literal divisibility.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000506
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
finite_integral_quotient_matrix_for() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  for (int numerator = -32; numerator <= 32; ++numerator) {
    for (int denominator = -8; denominator <= 8; ++denominator) {
      if (denominator == 0 || numerator % denominator != 0) {
        continue;
      }
      // Small, exactly divisible integers have no rounding error. Unlike
      // fractional quotients these reach the finite integral-result filter.
      const int expected = numerator / denominator;
      for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        Number output;
        if (idiv_assign_r(output, T(numerator), T(denominator), direction) !=
              V_EQ ||
            result_class(output.classify()) != VC_NORMAL ||
            output.raw_value() != T(expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check exact native integral quotients against literal divisibility.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000506
*/
bool
finite_integral_quotients_match_literal_divisibility_in_every_sign() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = finite_integral_quotient_matrix_for<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = finite_integral_quotient_matrix_for<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = finite_integral_quotient_matrix_for<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

} // namespace

#undef PPL_TEST_UNUSED_WITHOUT_NATIVE_FP

BEGIN_MAIN
DO_TEST(binary128_classification_respects_sign_and_special_encodings);
DO_TEST(every_binary128_fraction_bit_distinguishes_nan_from_infinity);
DO_TEST(native_format_limits_preserve_classification_and_rational_transfer);
DO_TEST(native_binary128_encodings_match_the_raw_format_model);
DO_TEST(native_narrowing_rounding);
DO_TEST(mixed_native_float_comparisons);
DO_TEST(most_significant_bit_positions);
DO_TEST(finite_checked_exception_causes);
DO_TEST(nonfinite_checked_exception_causes);
DO_TEST(invalid_checked_conversion_causes);
DO_TEST(float_to_integer_literal_bounds);
DO_TEST(float_to_integer_special_policies);
DO_TEST(signed_dyadic_negative_centering);
DO_TEST(signed_dyadic_positive_centering);
DO_TEST(signed_dyadic_half_open_cutoffs);
DO_TEST(signed_dyadic_centered_values);
DO_TEST(signed_dyadic_unit_modulus);
DO_TEST(signed_dyadic_translated_periods);
DO_TEST(signed_dyadic_full_native_exponent);
DO_TEST(signed_dyadic_nested_history);
DO_TEST(raw_half_classification);
DO_TEST(raw_half_build);
DO_TEST(raw_half_magnitude_neighbors);
DO_TEST(raw_half_negation_and_limits);
DO_TEST(raw_extended_classification);
DO_TEST(raw_extended_build);
DO_TEST(raw_extended_nonunderflow_neighbors);
DO_TEST(raw_extended_negation_and_limits);
DO_TEST(raw_quad_magnitude_neighbors);
DO_TEST(raw_quad_negation_and_limits);
DO_TEST(raw_single_double_magnitude_neighbors);
DO_TEST(raw_extended_normal_subnormal_boundary);
DO_TEST(raw_ieee_signed_zero_and_nonzero_classification);
DO_TEST(native_floor_ceiling_truncation_literals);
DO_TEST(native_integral_rounding_preserves_signed_zeroes);
DO_TEST(native_unary_nan_causes_and_payload_classes);
DO_TEST(native_binary_scaling_nan_causes);
DO_TEST(native_dyadic_modulus_nonfinite_causes);
DO_TEST(native_rational_directed_overflow_bounds);
DO_TEST(native_half_subnormal_rational_bounds);
DO_TEST(native_checked_nan_assignment_matrix);
DO_TEST(native_exact_finite_assignment_matrix);
DO_TEST(native_finite_binary_add_offsets);
DO_TEST(native_finite_binary_subtract_offsets);
DO_TEST(native_binary_nan_result_propagation);
DO_TEST(native_remainder_nan_result_propagation);
DO_TEST(native_finite_policy_classification_options);
DO_TEST(native_integral_quotient_full_significands);
DO_TEST(format_finite_binary_comparison_contract);
DO_TEST(format_finite_hexadecimal_comparison_contract);
DO_TEST(binary64_low_word_nan_payloads_are_distinct_from_signed_infinities);
DO_TEST(binary64_high_word_nan_payloads_preserve_quiet_and_signaling_classes);
DO_TEST(binary64_all_ones_exponents_distinguish_zero_and_nonzero_payloads);
DO_TEST(
  binary64_finite_exponents_ignore_significand_payload_for_nan_classification);
DO_TEST(
  checked_native_binary_multiplication_handles_finite_aliases_and_nan_recovery);
DO_TEST(
  checked_native_binary_division_handles_finite_aliases_and_nan_recovery);
DO_TEST(
  checked_native_centered_modulus_handles_both_seams_aliases_and_nan_recovery);
DO_TEST(
  checked_native_unsigned_modulus_handles_negative_inputs_aliases_and_nan_recovery);
DO_TEST(native_integral_quotient_of_positive_values_respects_both_zero_signs);
DO_TEST(native_integral_quotient_of_negative_values_respects_both_zero_signs);
DO_TEST(checked_integral_quotient_faults_on_each_signed_zero_then_recovers);
DO_TEST(finite_integral_quotients_match_literal_divisibility_in_every_sign);
END_MAIN

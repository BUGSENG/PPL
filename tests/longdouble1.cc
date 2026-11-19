/* Test exact long-double to integer conversion and result relations.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include <cmath>
#include <limits>
#include <stdexcept>
#include <array>
#include <sstream>
#include <string>

namespace {

#if PPL_SUPPORTED_LONG_DOUBLE

/*!
  \brief Check long-double integer conversion against exact rational bounds.
  \param exponent Exponent of the exact power of two.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
*/
mpq_class
power_of_two(int exponent) {
  mpq_class result(1);
  if (exponent >= 0) {
    result.get_num() <<= static_cast<unsigned>(exponent);
  } else {
    result.get_den() <<= static_cast<unsigned>(-exponent);
  }
  return result;
}

/*!
  \brief Check long-double integer conversion against exact rational bounds.
  \param source Numerical input whose value and preservation are checked.
  \param exact Exact rational or integer reference value.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
*/
bool
check_conversion(long double source, const mpq_class& exact) {
  const bool integer = exact.get_den() == 1;
  for (Rounding_Dir dir :
       {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE, ROUND_NOT_NEEDED}) {
    // ROUND_NOT_NEEDED requires an integer source.
    if (dir == ROUND_NOT_NEEDED && !integer) {
      continue;
    }
    mpz_class expected;
    Result relation;
    if (dir == ROUND_IGNORE || dir == ROUND_NOT_NEEDED) {
      mpz_tdiv_q(expected.get_mpz_t(), exact.get_num().get_mpz_t(),
                 exact.get_den().get_mpz_t());
      relation = V_LGE;
    } else {
      const bool up = (dir & ROUND_DIR_MASK) == ROUND_UP;
      if (up) {
        mpz_cdiv_q(expected.get_mpz_t(), exact.get_num().get_mpz_t(),
                   exact.get_den().get_mpz_t());
      } else {
        mpz_fdiv_q(expected.get_mpz_t(), exact.get_num().get_mpz_t(),
                   exact.get_den().get_mpz_t());
      }
      relation = (dir & ROUND_STRICT_RELATION) != 0 ? (integer ? V_EQ
                                                       : up    ? V_LT
                                                               : V_GT)
                 : up                               ? V_LE
                                                    : V_GE;
    }
    mpz_class actual(99);
#if PPL_CAN_CONTROL_FPU
    const auto saved = fpu_get_rounding_direction();
#endif
    const Result result = Checked::assign_mpz_long_double<
      Checked_Number_Transparent_Policy<mpz_class>,
      Checked_Number_Transparent_Policy<long double>>(actual, source, dir);
    if (actual != expected || result != relation) {
      nout << "long double integer conversion: " << source << ", direction "
           << dir << ", actual " << actual << "/" << result << ", expected "
           << expected << "/" << relation << endl;
      return false;
    }
#if PPL_CAN_CONTROL_FPU
    if (fpu_get_rounding_direction() != saved) {
      return false;
    }
#endif
    actual = 99;
    Result public_relation = relation;
#ifdef DEBUG_ROUND_NOT_NEEDED
    // The public debug wrapper verifies ROUND_NOT_NEEDED with ROUND_CHECK.
    if (dir == ROUND_NOT_NEEDED) {
      public_relation = V_EQ;
    }
#endif
    const Result public_result = assign_r(actual, source, dir);
    if (public_result != public_relation || actual != expected) {
      nout << "public long double integer conversion: direction " << dir
           << ", relation " << public_result << ", expected "
           << public_relation << endl;
      return false;
    }
  }
  return true;
}

#endif

/*!
  \brief Check long-double integer conversion against exact rational bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
*/
bool
finite_conversions() {
#if PPL_SUPPORTED_LONG_DOUBLE
  for (const auto& item : {std::pair<long double, mpq_class>(0.0L, 0),
                           {-0.0L, 0},
                           {1.0L, 1},
                           {-1.0L, -1},
                           {1.5L, mpq_class(3, 2)},
                           {-1.5L, mpq_class(-3, 2)},
                           {2.75L, mpq_class(11, 4)},
                           {-2.75L, mpq_class(-11, 4)}}) {
    if (!check_conversion(item.first, item.second)) {
      return false;
    }
  }
  if (std::numeric_limits<long double>::radix == 2) {
    const int digits = std::numeric_limits<long double>::digits;
    const int max_exp = std::numeric_limits<long double>::max_exponent;
    const int min_exp = std::numeric_limits<long double>::min_exponent;
    mpq_class largest((mpz_class(1) << digits) - 1);
    largest *= power_of_two(max_exp - digits);
    for (int sign : {-1, 1}) {
      if (!check_conversion(sign * std::nextafter(1.0L, 2.0L),
                            sign * (1 + power_of_two(1 - digits))) ||
          !check_conversion(sign * std::nextafter(1.0L, 0.0L),
                            sign * (1 - power_of_two(-digits))) ||
          !check_conversion(sign * std::numeric_limits<long double>::max(),
                            sign * largest) ||
          !check_conversion(sign * std::numeric_limits<long double>::min(),
                            sign * power_of_two(min_exp - 1))) {
        return false;
      }
      if (std::numeric_limits<long double>::has_denorm ==
            std::denorm_present &&
          !check_conversion(sign *
                              std::numeric_limits<long double>::denorm_min(),
                            sign * power_of_two(min_exp - digits))) {
        return false;
      }
    }
  }
#endif
  return true;
}

/*!
  \brief Check long-double special conversion and destination
    representability.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
*/
bool
special_conversions() {
#if PPL_SUPPORTED_LONG_DOUBLE
  typedef Checked_Number<mpz_class, Extended_Number_Policy> Extended_Integer;
  for (Rounding_Dir dir :
       {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE, ROUND_NOT_NEEDED}) {
    if (std::numeric_limits<long double>::has_infinity) {
      for (int sign : {-1, 1}) {
        const long double source =
          sign * std::numeric_limits<long double>::infinity();
        const Result expected =
          sign < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY;
        Extended_Integer stored;
        const Result result =
          Checked::assign_mpz_long_double<Extended_Number_Policy,
                                          Extended_Number_Policy>(
            stored.raw_value(), source, dir);
        if (result != expected || stored.classify() != expected) {
          return false;
        }
        mpz_class finite;
        if (Checked::assign_mpz_long_double<
              Checked_Number_Transparent_Policy<mpz_class>,
              Extended_Number_Policy>(finite, source, dir) !=
            (expected | V_UNREPRESENTABLE)) {
          return false;
        }
      }
    }
    if (std::numeric_limits<long double>::has_quiet_NaN) {
      const long double source =
        std::numeric_limits<long double>::quiet_NaN();
      Extended_Integer stored;
      if (Checked::assign_mpz_long_double<Extended_Number_Policy,
                                          Extended_Number_Policy>(
            stored.raw_value(), source, dir) != V_NAN ||
          !is_not_a_number(stored)) {
        return false;
      }
      mpz_class finite;
      if (Checked::assign_mpz_long_double<
            Checked_Number_Transparent_Policy<mpz_class>,
            Extended_Number_Policy>(finite, source, dir) != V_NAN) {
        return false;
      }
    }
  }
#endif
  return true;
}

/*!
  \brief Check exact long-double ordering at native integer limits.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
template <typename T>
bool
check_limit_comparisons() {
  const T low = std::numeric_limits<T>::min();
  const T high = std::numeric_limits<T>::max();
  const T zero = 0;
  return !PPL_LT_SILENT(zero, low) && !PPL_GT_SILENT(zero, high) &&
         PPL_LT_SILENT(low, high) && PPL_GT_SILENT(high, low) &&
         !PPL_LT_SILENT(low, low) && !PPL_GT_SILENT(high, high);
}

/*!
  \brief Check exact long-double ordering at native integer limits.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
bool
integer_limit_comparisons() {
  int left = 0, right = 1;
  if (!PPL_LT_SILENT(++left, ++right) || left != 1 || right != 2) {
    return false;
  }
  return check_limit_comparisons<int8_t>() &&
         check_limit_comparisons<uint8_t>() &&
         check_limit_comparisons<int16_t>() &&
         check_limit_comparisons<uint16_t>() &&
         check_limit_comparisons<int32_t>() &&
         check_limit_comparisons<uint32_t>() &&
         check_limit_comparisons<int64_t>() &&
         check_limit_comparisons<uint64_t>();
}

#if PPL_SUPPORTED_LONG_DOUBLE

/*!
  \brief Check full long-double significands in checked integer conversion.
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
*/
using Checked_Long_Double =
  Checked_Number<long double, Extended_Number_Policy>;
/*!
  \brief Check full long-double significands in checked integer conversion.
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
*/
using Finite_Checked_Integer =
  Checked_Number<mpz_class, Check_Overflow_Policy<mpz_class>>;
/*!
  \brief Check full long-double significands in checked integer conversion.
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
*/
using Extended_Checked_Integer =
  Checked_Number<mpz_class, Extended_Number_Policy>;

#endif // PPL_SUPPORTED_LONG_DOUBLE

/*!
  \brief Check full long-double significands in checked integer conversion.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
*/
bool
checked_long_double_precision() {
#if PPL_SUPPORTED_LONG_DOUBLE
  if (std::numeric_limits<long double>::radix != 2) {
    return true;
  }
  const long double adjacent = std::nextafter(1.0L, 2.0L);
  const Checked_Long_Double source(adjacent, ROUND_NOT_NEEDED);
  const mpq_class exact =
    1 + power_of_two(1 - std::numeric_limits<long double>::digits);
  Finite_Checked_Integer finite;
  Extended_Checked_Integer extended;
  if (!(exact > 1 && exact < 2) ||
      assign_r(finite, source, ROUND_DOWN | ROUND_STRICT_RELATION) != V_GT ||
      finite.raw_value() != 1 ||
      assign_r(extended, source, ROUND_UP | ROUND_STRICT_RELATION) != V_LT ||
      extended.raw_value() != 2) {
    return false;
  }
  // Reuse both destinations with a checked source of the opposite sign;
  // the source retains the long-double value, including bits beyond double.
  const Checked_Long_Double negative(-adjacent, ROUND_NOT_NEEDED);
  if (assign_r(finite, negative, ROUND_UP | ROUND_STRICT_RELATION) != V_LT ||
      finite.raw_value() != -1 ||
      assign_r(extended, negative, ROUND_DOWN | ROUND_STRICT_RELATION) !=
        V_GT ||
      extended.raw_value() != -2) {
    return false;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

/*!
  \brief Check long-double special conversions across destination policies.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
*/
bool
checked_long_double_special_destination_policies() {
#if PPL_SUPPORTED_LONG_DOUBLE
  Checked_Long_Double source;
  Finite_Checked_Integer finite;
  Extended_Checked_Integer extended;
  if (std::numeric_limits<long double>::has_infinity) {
    for (int sign : {-1, 1}) {
      const Result expected =
        sign < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY;
      const Result source_result =
        sign < 0 ? assign_r(source, Minus_Infinity(), ROUND_IGNORE)
                 : assign_r(source, Plus_Infinity(), ROUND_IGNORE);
      if (source_result != expected ||
          assign_r(extended, source, ROUND_IGNORE) != expected ||
          extended.classify() != expected ||
          assign_r(finite, source, ROUND_IGNORE) !=
            (expected | V_UNREPRESENTABLE)) {
        return false;
      }
      // A reported unrepresentable result is not read as a numerical value.
      // Explicitly assign a fresh finite source before inspecting the
      // payload.
      if (assign_r(source, 23.0L, ROUND_NOT_NEEDED) != V_EQ ||
          assign_r(finite, source, ROUND_DOWN | ROUND_STRICT_RELATION) !=
            V_EQ ||
          finite.raw_value() != 23 ||
          assign_r(extended, source, ROUND_DOWN | ROUND_STRICT_RELATION) !=
            V_EQ ||
          extended.raw_value() != 23) {
        return false;
      }
    }
  }
  if (std::numeric_limits<long double>::has_quiet_NaN) {
    if (assign_r(source, Not_A_Number(), ROUND_IGNORE) != V_NAN ||
        assign_r(extended, source, ROUND_IGNORE) != V_NAN ||
        !is_not_a_number(extended) ||
        assign_r(finite, source, ROUND_IGNORE) != V_NAN) {
      return false;
    }
    if (assign_r(source, -19.0L, ROUND_NOT_NEEDED) != V_EQ ||
        assign_r(finite, source, ROUND_DOWN | ROUND_STRICT_RELATION) !=
          V_EQ ||
        finite.raw_value() != -19 ||
        assign_r(extended, source, ROUND_DOWN | ROUND_STRICT_RELATION) !=
          V_EQ ||
        extended.raw_value() != -19) {
      return false;
    }
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

#if PPL_SUPPORTED_LONG_DOUBLE

/*!
  \brief Observe special conversion causes passed to numerical policy
    handlers.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000128
  @verifies PPL-SPEC-000551
*/
struct Long_Double_Exception_Policy : Extended_Number_Policy {
  static const bool check_div_zero = true;
  static const bool check_inf_div_inf = true;
  static const bool check_inf_mul_zero = true;
  static const bool check_sqrt_neg = true;
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = ROUND_IGNORE;
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_IGNORE;
  static constexpr Rounding_Dir ROUND_DEFAULT_FUNCTION = ROUND_IGNORE;
  static Result last_result;

  /*!
    \brief Observe special conversion causes passed to numerical policy
      handlers.
    \param result Numerical result code produced by the selected operation.
    @verifies PPL-SPEC-001710
    @verifies PPL-SPEC-000128
    @verifies PPL-SPEC-000551
  */
  static void
  handle_result(Result result) {
    last_result = result;
    Extended_Number_Policy::handle_result(result);
  }
};

Result Long_Double_Exception_Policy::last_result = V_EQ;

/*!
  \brief Observe special conversion causes passed to numerical policy
    handlers.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000128
  @verifies PPL-SPEC-000551
*/
struct Finite_Integer_Exception_Policy : Check_Overflow_Policy<mpz_class> {
  static Result last_result;

  /*!
    \brief Observe special conversion causes passed to numerical policy
      handlers.
    \param result Numerical result code produced by the selected operation.
    @verifies PPL-SPEC-001710
    @verifies PPL-SPEC-000128
    @verifies PPL-SPEC-000551
  */
  static void
  handle_result(Result result) {
    last_result = result;
    if (!result_representable(result) || result_class(result) == VC_NAN) {
      throw_result_exception(result);
    }
  }
};

Result Finite_Integer_Exception_Policy::last_result = V_EQ;

/*!
  \brief Observe special conversion causes passed to numerical policy
    handlers.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \tparam Exception Expected exception type for the policy-cause control.
  \tparam Action Callable type applying the selected operation or independent
    check.
  \param action Callable whose result or exception is observed.
  \param expected Independent expected value or diagnostic result.
  \return Whether the action produces the expected conversion exception and
    cause.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000128
  @verifies PPL-SPEC-000551
*/
template <typename Policy, typename Exception, typename Action>
bool
has_long_double_policy_cause(Action action, Result expected) {
  Policy::last_result = V_EQ;
  try {
    action();
  } catch (const Exception&) {
    return Policy::last_result == expected;
  } catch (...) {
  }
  return false;
}

#endif // PPL_SUPPORTED_LONG_DOUBLE

/*!
  \brief Observe special conversion causes passed to numerical policy
    handlers.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000128
  @verifies PPL-SPEC-000551
*/
bool
checked_long_double_exception_routing() {
#if PPL_SUPPORTED_LONG_DOUBLE
  using Number = Checked_Number<long double, Long_Double_Exception_Policy>;
  using Finite = Checked_Number<mpz_class, Finite_Integer_Exception_Policy>;
  const Number twelve(12.0L), zero(0.0L), negative(-1.0L);
  if (!has_long_double_policy_cause<Long_Double_Exception_Policy,
                                    std::domain_error>(
        [&]() {
          (void)(twelve / zero);
        },
        V_DIV_ZERO) ||
      !has_long_double_policy_cause<Long_Double_Exception_Policy,
                                    std::domain_error>(
        [&]() {
          Number root;
          sqrt_assign(root, negative);
        },
        V_SQRT_NEG)) {
    return false;
  }
  Checked_Long_Double source;
  if (std::numeric_limits<long double>::has_infinity) {
    const Number infinity(Plus_Infinity(), ROUND_IGNORE);
    if (!has_long_double_policy_cause<Long_Double_Exception_Policy,
                                      std::domain_error>(
          [&]() {
            (void)(infinity / infinity);
          },
          V_INF_DIV_INF) ||
        !has_long_double_policy_cause<Long_Double_Exception_Policy,
                                      std::domain_error>(
          [&]() {
            (void)(infinity * zero);
          },
          V_INF_MUL_ZERO)) {
      return false;
    }
    for (int sign : {-1, 1}) {
      const Result expected =
        sign < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY;
      const Result created =
        sign < 0 ? assign_r(source, Minus_Infinity(), ROUND_IGNORE)
                 : assign_r(source, Plus_Infinity(), ROUND_IGNORE);
      if (created != expected ||
          !has_long_double_policy_cause<Finite_Integer_Exception_Policy,
                                        std::overflow_error>(
            [&]() {
              (void)Finite(source, ROUND_IGNORE);
            },
            expected | V_UNREPRESENTABLE)) {
        return false;
      }
    }
  }
  if (std::numeric_limits<long double>::has_quiet_NaN &&
      (assign_r(source, Not_A_Number(), ROUND_IGNORE) != V_NAN ||
       !has_long_double_policy_cause<Finite_Integer_Exception_Policy,
                                     std::domain_error>(
         [&]() {
           (void)Finite(source, ROUND_IGNORE);
         },
         V_NAN))) {
    return false;
  }
  // A later successful construction is a fresh object; this makes no
  // promise about reading the payload of a failed conversion.
  if (assign_r(source, 29.0L, ROUND_NOT_NEEDED) != V_EQ ||
      Finite(source, ROUND_DOWN | ROUND_STRICT_RELATION).raw_value() != 29) {
    return false;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

/*!
  \brief Check exact long-double rational conversion beyond double precision.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
checked_long_double_rational_precision() {
#if PPL_SUPPORTED_LONG_DOUBLE
  if (std::numeric_limits<long double>::radix != 2) {
    return true;
  }
  using Rational = Checked_Number<mpq_class, Extended_Number_Policy>;
  const int digits = std::numeric_limits<long double>::digits;
  const long double lower = std::nextafter(1.0L, 2.0L);
  const long double upper = std::nextafter(lower, 2.0L);
  const mpq_class exact_lower = 1 + power_of_two(1 - digits);
  const mpq_class exact_upper = 1 + power_of_two(2 - digits);
  const mpq_class midpoint = (exact_lower + exact_upper) / 2;
  for (int sign : {-1, 1}) {
    const Checked_Long_Double native(sign * lower, ROUND_NOT_NEEDED);
    Rational exact;
#if PPL_CAN_CONTROL_FPU
    const auto saved = fpu_get_rounding_direction();
#endif // PPL_CAN_CONTROL_FPU
    if (assign_r(exact, native, ROUND_NOT_NEEDED) != V_EQ ||
        exact.raw_value() != sign * exact_lower) {
      return false;
    }
    // The midpoint is not representable in this native format.  Construct
    // it exactly in GMP, then require the two adjacent directed results.
    const mpq_class signed_midpoint = sign * midpoint;
    const Rational between(signed_midpoint, ROUND_NOT_NEEDED);
    Checked_Long_Double down, up;
    const long double expected_down = sign < 0 ? -upper : lower;
    const long double expected_up = sign < 0 ? -lower : upper;
    if (assign_r(down, between, ROUND_DOWN | ROUND_STRICT_RELATION) != V_GT ||
        down.raw_value() != expected_down ||
        assign_r(up, between, ROUND_UP | ROUND_STRICT_RELATION) != V_LT ||
        up.raw_value() != expected_up) {
      return false;
    }
    const mpq_class expected_lower_exact =
      sign < 0 ? mpq_class(-exact_upper) : exact_lower;
    const mpq_class expected_upper_exact =
      sign < 0 ? mpq_class(-exact_lower) : exact_upper;
    Rational lower_exact, upper_exact;
    if (assign_r(lower_exact, down, ROUND_NOT_NEEDED) != V_EQ ||
        assign_r(upper_exact, up, ROUND_NOT_NEEDED) != V_EQ ||
        lower_exact.raw_value() != expected_lower_exact ||
        upper_exact.raw_value() != expected_upper_exact ||
        !(lower_exact.raw_value() < signed_midpoint &&
          signed_midpoint < upper_exact.raw_value())) {
      return false;
    }
#if PPL_CAN_CONTROL_FPU
    if (fpu_get_rounding_direction() != saved) {
      return false;
    }
#endif // PPL_CAN_CONTROL_FPU
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

// Native floating serialization is an ABI-specific machine record, not the
// mathematical input() grammar. Its readable annotation is not the payload.
// All source values below come from legitimate native arithmetic/constants;
// neither representation padding nor the payload after a failed load is read.
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  \brief Check finite native scalar machine records and fresh parse recovery.
  \tparam T Scalar or control type selected for this verification family.
  \param actual Observed value to compare with the independent expectation.
  \param expected Independent expected value or diagnostic result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
*/
template <typename T>
bool
same_native_codec_value(const T actual, const T expected) {
  if (std::isnan(expected)) {
    return std::isnan(actual);
  }
  if (actual != expected) {
    return false;
  }
  return actual != T(0) || std::signbit(actual) == std::signbit(expected);
}

/*!
  \brief Check finite native scalar machine records and fresh parse recovery.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \return Complete controlled scalar record or representation.
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
*/
template <typename T>
std::string
native_machine_record(const T& value) {
  std::ostringstream out;
  ascii_dump(out, value);
  return out.str();
}

/*!
  \brief Check finite native scalar machine records and fresh parse recovery.
  \tparam T Scalar or control type selected for this verification family.
  \param record Literal machine or metadata record supplied to the parser.
  \param expected Independent expected value or diagnostic result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
*/
template <typename T>
bool
load_native_machine_record(const std::string& record, const T expected) {
  std::istringstream stream(record);
  T actual = T(17);
  return ascii_load(stream, actual) &&
         same_native_codec_value(actual, expected);
}

/*!
  \brief Check finite native scalar machine records and fresh parse recovery.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \return Complete controlled scalar record or representation.
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
*/
template <typename T>
std::string
native_machine_payload(const T& value) {
  std::istringstream stream(native_machine_record(value));
  std::string payload;
  stream >> payload;
  return payload;
}

/*!
  \brief Check finite native scalar machine records and fresh parse recovery.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
*/
template <typename T>
bool
native_machine_codec_finite_payloads() {
  const std::array<T, 10> values = {{T(-63) / T(8), T(-7) / T(4), T(-1), T(0),
                                     T(1) / T(8), T(3) / T(2), T(23) / T(8),
                                     T(0x123456), T(0x9abcde), T(0xfedcba)}};
  for (const T expected : values) {
    const T donor = expected;
    const std::string record = native_machine_record(donor);
    if (!load_native_machine_record<T>(record, expected) ||
        !same_native_codec_value(donor, expected)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check finite native scalar machine records and fresh parse recovery.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
*/
template <typename T>
bool
native_machine_codec_letter_cases() {
  for (const T expected :
       {T(0x123456), T(0x9abcde), T(0xfedcba), T(-0xabcdef), T(0x765432)}) {
    const std::string payload = native_machine_payload(expected);
    if (payload.size() != 2 * sizeof(T)) {
      return false;
    }
    std::string upper = payload;
    std::string lower = payload;
    for (char& c : upper) {
      if (c >= 'a' && c <= 'f') {
        c = static_cast<char>(c - 'a' + 'A');
      }
    }
    for (char& c : lower) {
      if (c >= 'A' && c <= 'F') {
        c = static_cast<char>(c - 'A' + 'a');
      }
    }
    if (!load_native_machine_record<T>(upper + " (same)", expected) ||
        !load_native_machine_record<T>(lower + " (same)", expected)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check finite native scalar machine records and fresh parse recovery.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
*/
template <typename T>
bool
native_machine_codec_annotation_independence() {
  for (const T expected : {T(-19) / T(8), T(0), T(37) / T(4)}) {
    const std::string payload = native_machine_payload(expected);
    for (const std::string& annotation : std::array<std::string, 4>{
           {"(0)", "(-999)", "(nan)", "(ignored)"}}) {
      if (!load_native_machine_record<T>(payload + " " + annotation,
                                         expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check finite native scalar machine records and fresh parse recovery.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
*/
template <typename T>
bool
native_machine_codec_rejection_and_fresh_recovery() {
  const T expected = T(37) / T(8);
  const std::string payload = native_machine_payload(expected);
  if (payload.empty()) {
    return false;
  }
  std::string invalid_digit = payload;
  invalid_digit.front() = 'g';
  const std::array<std::string, 9> invalid = {
    {"", payload.substr(1) + " (ok)", payload + "0 (ok)",
     invalid_digit + " (ok)", payload, payload + " ()", payload + " value",
     payload + " (missing", payload + " missing)"}};
  for (const std::string& text : invalid) {
    T actual = T(17);
    std::istringstream bad(text);
    if (ascii_load(bad, actual)) {
      return false;
    }
    // The failed destination is unspecified. Replace it before observing it,
    // then use a fresh stream independently of the failed stream's state.
    actual = T(-11);
    std::istringstream good(payload + " (recovered)");
    if (!ascii_load(good, actual) ||
        !same_native_codec_value(actual, expected)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check finite native scalar machine records and fresh parse recovery.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
*/
template <typename T>
bool
native_machine_codec_record_boundaries() {
  const T first = T(-29) / T(8);
  const T second = T(53) / T(4);
  const std::string first_record = native_machine_record(first);
  const std::string second_record = native_machine_record(second);
  for (const std::string& space :
       std::array<std::string, 3>{{" ", "\n", "\t\r\n"}}) {
    std::istringstream stream(space + first_record + space + second_record +
                              space + "tail");
    T actual_first = T(0);
    T actual_second = T(0);
    std::string tail;
    if (!ascii_load(stream, actual_first) ||
        !ascii_load(stream, actual_second) || !(stream >> tail) ||
        !same_native_codec_value(actual_first, first) ||
        !same_native_codec_value(actual_second, second) || tail != "tail") {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check finite native scalar machine records and fresh parse recovery.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
*/
template <typename T>
bool
native_machine_codec_numeric_boundaries() {
  const std::array<T, 9> finite = {
    {T(0), -T(0), std::numeric_limits<T>::min(),
     -std::numeric_limits<T>::min(), std::numeric_limits<T>::max(),
     std::numeric_limits<T>::lowest(), std::nextafter(T(1), T(2)),
     std::nextafter(T(1), T(0)), -std::nextafter(T(1), T(2))}};
  for (const T expected : finite) {
    if (!load_native_machine_record<T>(native_machine_record(expected),
                                       expected)) {
      return false;
    }
  }
  if (std::numeric_limits<T>::has_denorm == std::denorm_present) {
    for (const T expected : {std::numeric_limits<T>::denorm_min(),
                             -std::numeric_limits<T>::denorm_min()}) {
      if (!load_native_machine_record<T>(native_machine_record(expected),
                                         expected)) {
        return false;
      }
    }
  }
  if (std::numeric_limits<T>::has_infinity) {
    for (const T expected : {std::numeric_limits<T>::infinity(),
                             -std::numeric_limits<T>::infinity()}) {
      if (!load_native_machine_record<T>(native_machine_record(expected),
                                         expected)) {
        return false;
      }
    }
  }
  if (std::numeric_limits<T>::has_quiet_NaN) {
    const T expected = std::numeric_limits<T>::quiet_NaN();
    if (!load_native_machine_record<T>(native_machine_record(expected),
                                       expected)) {
      return false;
    }
  }
  return true;
}

#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
/*!
  \brief PPL_SUPPORTED_LONG_DOUBLE
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000571
  @verifies PPL-SPEC-000574
*/
bool
gmp_integer_machine_codec_literal_histories() {
  const std::array<std::string, 6> literals = {
    {"0", "1", "-1", "18446744073709551617", "-18446744073709551617",
     "123456789012345678901234567890"}};
  for (const std::string& literal : literals) {
    const mpz_class donor(literal, 10);
    std::ostringstream out;
    ascii_dump(out, donor);
    if (out.str() != literal) {
      return false;
    }
    std::istringstream stream(" \t" + literal + " tail");
    mpz_class loaded(-17);
    std::string tail;
    if (!ascii_load(stream, loaded) || loaded != donor || !(stream >> tail) ||
        tail != "tail" || donor.get_str() != literal) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check exact GMP scalar machine-codec histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000571
  @verifies PPL-SPEC-000574
*/
bool
gmp_rational_machine_codec_literal_histories() {
  const std::array<std::string, 7> literals = {
    {"0", "1", "-1", "-21/8", "37/16", "1/18446744073709551617",
     "-123456789012345678901234567890/11"}};
  for (const std::string& literal : literals) {
    mpq_class donor(literal, 10);
    donor.canonicalize();
    std::ostringstream out;
    ascii_dump(out, donor);
    if (out.str() != literal) {
      return false;
    }
    std::istringstream stream(" \n" + literal + " tail");
    mpq_class loaded(-17);
    std::string tail;
    if (!ascii_load(stream, loaded) || loaded != donor || !(stream >> tail) ||
        tail != "tail" || donor.get_str() != literal) {
      return false;
    }
    // The exact path delegates failure to formatted extraction. A fresh
    // object and stream avoid asserting a failed stream/payload contract.
    std::istringstream invalid("not-a-rational");
    mpq_class failed(17);
    if (ascii_load(invalid, failed)) {
      return false;
    }
    failed = 0;
    std::istringstream recovery(literal);
    if (!ascii_load(recovery, failed) || failed != donor) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(finite_conversions);
DO_TEST(special_conversions);
DO_TEST(integer_limit_comparisons);
DO_TEST(checked_long_double_precision);
DO_TEST(checked_long_double_special_destination_policies);
DO_TEST(checked_long_double_exception_routing);
DO_TEST(checked_long_double_rational_precision);

#if PPL_SUPPORTED_FLOAT
DO_TEST(native_machine_codec_finite_payloads<float>);
DO_TEST(native_machine_codec_letter_cases<float>);
DO_TEST(native_machine_codec_annotation_independence<float>);
DO_TEST(native_machine_codec_rejection_and_fresh_recovery<float>);
DO_TEST(native_machine_codec_record_boundaries<float>);
DO_TEST(native_machine_codec_numeric_boundaries<float>);
#endif // PPL_SUPPORTED_FLOAT

#if PPL_SUPPORTED_DOUBLE
DO_TEST(native_machine_codec_finite_payloads<double>);
DO_TEST(native_machine_codec_letter_cases<double>);
DO_TEST(native_machine_codec_annotation_independence<double>);
DO_TEST(native_machine_codec_rejection_and_fresh_recovery<double>);
DO_TEST(native_machine_codec_record_boundaries<double>);
DO_TEST(native_machine_codec_numeric_boundaries<double>);
#endif // PPL_SUPPORTED_DOUBLE

#if PPL_SUPPORTED_LONG_DOUBLE
DO_TEST(native_machine_codec_finite_payloads<long double>);
DO_TEST(native_machine_codec_letter_cases<long double>);
DO_TEST(native_machine_codec_annotation_independence<long double>);
DO_TEST(native_machine_codec_rejection_and_fresh_recovery<long double>);
DO_TEST(native_machine_codec_record_boundaries<long double>);
DO_TEST(native_machine_codec_numeric_boundaries<long double>);
#endif // PPL_SUPPORTED_LONG_DOUBLE

DO_TEST(gmp_integer_machine_codec_literal_histories);
DO_TEST(gmp_rational_machine_codec_literal_histories);
END_MAIN

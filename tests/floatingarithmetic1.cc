/* Test floating multiply-accumulate and integer division contracts.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <limits>
#include <initializer_list>
#include <utility>
#include <vector>
#include <stdexcept>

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
  @verifies PPL-SPEC-000506
*/
template <typename T, bool Add, bool Sub, bool Mul_Zero = true>
struct Arithmetic_Policy : public Check_Overflow_Policy<T> {
  static const bool check_inf_add_inf = Add;
  static const bool check_inf_sub_inf = Sub;
  static const bool check_inf_mul_zero = Mul_Zero;
  static const bool check_inf_div_inf = true;
  static const bool check_div_zero = true;
};

/*!
  @verifies PPL-SPEC-000506
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP mpq_class
exact_value(T value) {
  if (value == 0) {
    return 0;
  }
  const bool negative = value < 0;
  int exponent;
  T fraction = std::frexp(negative ? -value : value, &exponent);
  mpz_class bits(0);
  const int digits = std::numeric_limits<T>::digits;
  // An independent bit-at-a-time oracle, including native long double.
  for (int i = 0; i != digits; ++i) {
    bits <<= 1;
    fraction *= 2;
    if (fraction >= 1) {
      ++bits;
      fraction -= 1;
    }
  }
  mpq_class result(negative ? -bits : bits);
  if (exponent >= digits) {
    result.get_num() <<= static_cast<unsigned>(exponent - digits);
  } else {
    result.get_den() <<= static_cast<unsigned>(digits - exponent);
  }
  result.canonicalize();
  return result;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename T, bool Add, bool Sub, bool Mul_Zero>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_accumulations() {
  typedef Arithmetic_Policy<T, Add, Sub, Mul_Zero> Policy;
  const T infinity = std::numeric_limits<T>::infinity();
  const T nan = std::numeric_limits<T>::quiet_NaN();
  const T operands[] = {T(0), -T(0), T(2), T(-2), infinity, -infinity, nan};
  for (bool subtract : {false, true}) {
    for (Rounding_Dir dir :
         {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
          ROUND_DOWN | ROUND_STRICT_RELATION,
          ROUND_UP | ROUND_STRICT_RELATION}) {
      for (T accumulator : operands) {
        for (T x : operands) {
          for (T y : operands) {
            Result cause = V_EQ;
            if (Mul_Zero &&
                ((x == 0 && std::isinf(y)) || (y == 0 && std::isinf(x)))) {
              cause = V_INF_MUL_ZERO;
            } else if (std::isinf(accumulator) &&
                       ((std::isinf(x) && y != 0 && !std::isnan(y)) ||
                        (std::isinf(y) && x != 0 && !std::isnan(x)))) {
              const bool product_negative =
                std::signbit(x) != std::signbit(y);
              const bool accumulator_negative = std::signbit(accumulator);
              if (!subtract && Add &&
                  product_negative != accumulator_negative) {
                cause = V_INF_ADD_INF;
              }
              if (subtract && Sub &&
                  product_negative == accumulator_negative) {
                cause = V_INF_SUB_INF;
              }
            }
            const bool expected_nan =
              cause != V_EQ || std::isnan(accumulator) || std::isnan(x) ||
              std::isnan(y) ||
              ((x == 0 && std::isinf(y)) || (y == 0 && std::isinf(x))) ||
              (std::isinf(accumulator) &&
               ((std::isinf(x) && y != 0) || (std::isinf(y) && x != 0)) &&
               ((std::signbit(x) != std::signbit(y)) ==
                (subtract ? std::signbit(accumulator)
                          : !std::signbit(accumulator))));
            for (bool extended : {false, true}) {
              T output = accumulator;
              const Result result =
                subtract
                  ? (extended
                       ? Checked::sub_mul_ext<Policy, Policy, Policy>(
                           output, x, y, dir)
                       : Checked::sub_mul_float<Policy, Policy, Policy>(
                           output, x, y, dir))
                  : (extended
                       ? Checked::add_mul_ext<Policy, Policy, Policy>(
                           output, x, y, dir)
                       : Checked::add_mul_float<Policy, Policy, Policy>(
                           output, x, y, dir));
              if (std::isnan(output) != expected_nan ||
                  (expected_nan &&
                   result != (cause == V_EQ ? V_NAN : cause))) {
                nout << "accumulation cause mismatch: subtract=" << subtract
                     << ", extended=" << extended << ", dir=" << dir
                     << ", result=" << result << ", cause=" << cause << endl;
                return false;
              }
              if (!expected_nan) {
                const T expected = accumulator + (subtract ? -x * y : x * y);
                const Result expected_class =
                  !std::isinf(expected) ? V_EMPTY
                  : std::signbit(expected)
                    ? static_cast<Result>(VC_MINUS_INFINITY)
                    : static_cast<Result>(VC_PLUS_INFINITY);
                const Result expected_relation =
                  round_not_requested(dir)     ? V_LGE
                  : round_strict_relation(dir) ? V_EQ
                  : round_up(dir)              ? V_LE
                                               : V_GE;
                if (result != (expected_class | expected_relation) ||
                    output != expected) {
                  return false;
                }
              }
            }
          }
        }
      }
    }
  }
  // Both multiplicands can alias the accumulator: the native helper takes
  // copies before assigning its result, including before classifying causes.
  for (bool subtract : {false, true}) {
    Checked_Number<T, Policy> value;
    value.raw_value() = 3;
    const Result result =
      subtract ? sub_mul_assign_r(value, value, value, ROUND_CHECK)
               : add_mul_assign_r(value, value, value, ROUND_CHECK);
    if (result != V_EQ || value.raw_value() != (subtract ? -6 : 12)) {
      return false;
    }
    value.raw_value() = infinity;
    const T factor = subtract ? T(1) : T(-1);
    const Result alias_result =
      subtract ? Checked::sub_mul_ext<Policy, Policy, Policy>(
                   value.raw_value(), value.raw_value(), factor, ROUND_UP)
               : Checked::add_mul_ext<Policy, Policy, Policy>(
                   value.raw_value(), value.raw_value(), factor, ROUND_UP);
    const bool enabled = subtract ? Sub : Add;
    if (!std::isnan(value.raw_value()) ||
        alias_result !=
          (enabled ? subtract ? V_INF_SUB_INF : V_INF_ADD_INF : V_NAN)) {
      return false;
    }
  }
  // A finite product can overflow before addition on a nonfused build.
  // It must never be diagnosed as an incompatible *infinite operand*.
  const T largest = std::numeric_limits<T>::max();
  T output = -infinity;
  const Result overflow = Checked::add_mul_float<Policy, Policy, Policy>(
    output, largest, T(2), ROUND_UP);
  if (overflow == V_INF_ADD_INF || overflow == V_INF_SUB_INF) {
    return false;
  }
  output = -largest;
  const Result cancellation = Checked::add_mul_float<Policy, Policy, Policy>(
    output, largest, T(2), ROUND_UP);
#if PPL_HAVE_DECL_FMAF && defined(FP_FAST_FMAF) && !defined(__FreeBSD__)
  if (std::is_same<T, float>::value && output != largest) {
    return false;
  }
#endif // PPL_HAVE_DECL_FMAF && defined(FP_FAST_FMAF) && !defined(__FreeBSD__)
#if PPL_HAVE_DECL_FMA && defined(FP_FAST_FMA) && !defined(__FreeBSD__)
  if (std::is_same<T, double>::value && output != largest) {
    return false;
  }
#endif // PPL_HAVE_DECL_FMA && defined(FP_FAST_FMA) && !defined(__FreeBSD__)
#if PPL_HAVE_DECL_FMAL && defined(FP_FAST_FMAL) && !defined(__FreeBSD__)
  if (std::is_same<T, long double>::value && output != largest) {
    return false;
  }
#endif // PPL_HAVE_DECL_FMAL && defined(FP_FAST_FMAL) && !defined(__FreeBSD__)
  return cancellation != V_INF_ADD_INF && cancellation != V_INF_SUB_INF;
}

/*!
  @verifies PPL-SPEC-000506
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
integer_is_representable(const mpz_class& integer) {
  const mpz_class absolute = abs(integer);
  if (mpq_class(absolute) > exact_value(std::numeric_limits<T>::max())) {
    return false;
  }
  const unsigned bits =
    static_cast<unsigned>(mpz_sizeinbase(absolute.get_mpz_t(), 2));
  const unsigned digits =
    static_cast<unsigned>(std::numeric_limits<T>::digits);
  return bits <= digits ||
         mpz_divisible_2exp_p(absolute.get_mpz_t(), bits - digits) != 0;
}

/*!
  @verifies PPL-SPEC-000506
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_integer_division(T x, T y) {
  typedef Arithmetic_Policy<T, true, true> Policy;
  const mpq_class quotient = exact_value(x) / exact_value(y);
  mpz_class integer;
  mpz_tdiv_q(integer.get_mpz_t(), quotient.get_num().get_mpz_t(),
             quotient.get_den().get_mpz_t());
  for (Rounding_Dir dir :
       {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
        ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
        ROUND_NOT_NEEDED}) {
    if (dir == ROUND_NOT_NEEDED && !integer_is_representable<T>(integer)) {
      continue;
    }
    for (bool public_call : {false, true}) {
      for (int alias : {0, 1, 2}) {
        T output = alias == 2 ? y : x;
        const auto saved = fpu_get_rounding_direction();
        Result result;
        if (public_call) {
          Checked_Number<T, Policy> value;
          value.raw_value() = alias == 2 ? y : x;
          if (alias == 1) {
            result = idiv_assign_r(value, value, y, dir);
          } else if (alias == 2) {
            result = idiv_assign_r(value, x, value, dir);
          } else {
            result = idiv_assign_r(value, x, y, dir);
          }
          output = value.raw_value();
        } else {
          result = Checked::idiv_float<Policy, Policy, Policy>(
            output, alias == 1 ? output : x, alias == 2 ? output : y, dir);
        }
        const int comparison =
          std::isinf(output) ? output < 0 ? -1 : 1
                             : cmp(exact_value(output), mpq_class(integer));
        const Result_Relation truth = comparison < 0   ? VR_GT
                                      : comparison > 0 ? VR_LT
                                                       : VR_EQ;
        if ((result_relation(result) & truth) != truth ||
            (round_down(dir) && comparison > 0) ||
            (round_up(dir) && comparison < 0) ||
            (integer == 0 &&
             (output != 0 || std::signbit(output) !=
                               (std::signbit(x) != std::signbit(y)))) ||
            (dir == ROUND_NOT_NEEDED &&
             (comparison != 0 || result != V_EQ)) ||
            fpu_get_rounding_direction() != saved) {
          nout << "integer division relation mismatch: dir=" << dir
               << ", public=" << public_call << ", result=" << result << endl;
          return false;
        }
        // Directed rounding must return the nearest representable bound on
        // the exact integer quotient, not a bound on the untruncated ratio.
        if (std::isfinite(output) && comparison != 0) {
          const T largest = std::numeric_limits<T>::max();
          const T infinity = std::numeric_limits<T>::infinity();
          // The outward neighbors of the finite extrema are known. Some
          // libm implementations overflow using the active rounding mode
          // and return the input again instead of the adjacent infinity.
          const T above =
            output == largest ? infinity : std::nextafter(output, infinity);
          const T below = output == -largest
                            ? -infinity
                            : std::nextafter(output, -infinity);
          if ((round_down(dir) && std::isfinite(above) &&
               exact_value(above) <= integer) ||
              (round_up(dir) && std::isfinite(below) &&
               exact_value(below) >= integer)) {
            nout << "integer division nearest-bound mismatch: digits="
                 << std::numeric_limits<T>::digits << ", dir=" << dir
                 << ", public=" << public_call << ", alias=" << alias
                 << std::hexfloat << ", x=" << x << ", y=" << y
                 << ", output=" << output << std::defaultfloat << endl;
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000506
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_divisions() {
  const T near_three = std::nextafter(T(3), T(4));
  const T near_one = std::nextafter(T(1), T(2));
  const T largest = std::numeric_limits<T>::max();
  const T smallest = std::numeric_limits<T>::min();
  const T denormal = std::numeric_limits<T>::denorm_min();
  const T integer_spacing = std::ldexp(T(1), std::numeric_limits<T>::digits);
  const T below_spacing = std::nextafter(integer_spacing, T(0));
  const T above_spacing =
    std::nextafter(integer_spacing, std::numeric_limits<T>::infinity());
  const T below_one = std::nextafter(T(1), T(0));
  for (int sign : {-1, 1}) {
    for (const auto& pair : {std::pair<T, T>(T(6), T(3)),
                             {T(7), T(3)},
                             {T(1), T(3)},
                             {T(0), T(3)},
                             {-T(0), T(3)},
                             {near_three, near_one},
                             {integer_spacing, T(1)},
                             {largest, T(1)},
                             {below_spacing, T(1)},
                             {above_spacing, T(1)},
                             {below_spacing, near_one},
                             {integer_spacing, near_one},
                             {integer_spacing, below_one},
                             {above_spacing, near_one},
                             {largest, T(3)},
                             {largest, smallest},
                             {smallest, largest}}) {
      if (!check_integer_division(T(sign) * pair.first, pair.second) ||
          !check_integer_division(T(sign) * pair.first, -pair.second)) {
        return false;
      }
    }
    if (denormal != 0 &&
        (!check_integer_division(T(sign) * denormal, T(3)) ||
         !check_integer_division(T(sign) * T(6) * denormal,
                                 T(3) * denormal) ||
         !check_integer_division(T(sign) * T(7) * denormal,
                                 T(3) * denormal) ||
         !check_integer_division(T(sign) * smallest, denormal) ||
         !check_integer_division(T(sign) * largest, denormal))) {
      return false;
    }
  }
  typedef Arithmetic_Policy<T, true, true> Policy;
  const T infinity = std::numeric_limits<T>::infinity();
  for (Rounding_Dir dir :
       {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
        ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION}) {
    T output;
    if (Checked::idiv_float<Policy, Policy, Policy>(output, T(1), T(0),
                                                    dir) != V_DIV_ZERO ||
        !std::isnan(output) ||
        Checked::idiv_float<Policy, Policy, Policy>(
          output, infinity, -infinity, dir) != V_INF_DIV_INF ||
        !std::isnan(output) ||
        Checked::idiv_float<Policy, Policy, Policy>(
          output, std::numeric_limits<T>::quiet_NaN(), T(1), dir) != V_NAN ||
        !std::isnan(output)) {
      return false;
    }
    const Result nonfinite_relation = round_not_requested(dir) ? V_LGE
                                      : round_up(dir)          ? V_LE
                                                               : V_GE;
    if (Checked::idiv_float<Policy, Policy, Policy>(
          output, T(1), infinity, dir) != nonfinite_relation ||
        output != 0) {
      return false;
    }
    for (int sign : {-1, 1}) {
      const Result expected_class =
        static_cast<Result>(sign < 0 ? VC_MINUS_INFINITY : VC_PLUS_INFINITY);
      if (Checked::idiv_float<Policy, Policy, Policy>(
            output, T(sign) * infinity, T(1), dir) !=
            (expected_class | nonfinite_relation) ||
          !std::isinf(output) || std::signbit(output) != (sign < 0)) {
        return false;
      }
      // A policy without division-by-zero checking retains the real
      // division's nonstrict infinity status; the finite-quotient refinement
      // excludes it.
      using Unchecked = Checked_Number_Transparent_Policy<T>;
      if (Checked::idiv_float<Unchecked, Unchecked, Unchecked>(
            output, T(sign), T(0), dir) !=
            (expected_class | nonfinite_relation) ||
          !std::isinf(output) || std::signbit(output) != (sign < 0)) {
        return false;
      }
    }
  }
  T alias = 6;
  if (idiv_assign_r(alias, alias, alias, ROUND_NOT_NEEDED) != V_EQ ||
      alias != 1) {
    return false;
  }
  // Native public dispatch must instantiate, as well as the checked wrapper.
  return idiv_assign_r(alias, T(6), T(3), ROUND_NOT_NEEDED) == V_EQ &&
         alias == 2;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
accumulations_for_type() {
  // Exercise the two cause flags independently, as well as together and
  // disabled; subtraction uses check_inf_sub_inf and V_INF_SUB_INF.
  return check_accumulations<T, true, true, true>() &&
         check_accumulations<T, true, false, true>() &&
         check_accumulations<T, false, true, true>() &&
         check_accumulations<T, false, false, false>();
}

/*! @verifies PPL-SPEC-000521
    @verifies PPL-SPEC-000522
    @verifies PPL-SPEC-000523 */
bool
floating_accumulations() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT
  result = result && accumulations_for_type<float>();
#endif
#if PPL_SUPPORTED_DOUBLE
  result = result && accumulations_for_type<double>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = result && accumulations_for_type<long double>();
#endif
  return result;
}

/*! @verifies PPL-SPEC-000506 */
bool
integer_divisions() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT
  result = result && check_divisions<float>();
#endif
#if PPL_SUPPORTED_DOUBLE
  result = result && check_divisions<double>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = result && check_divisions<long double>();
#endif
  return result;
}

// GMP-backed checked numbers handle infinities outside native FP arithmetic.
// Every finite oracle below is a literal rational; error results are checked
// without inspecting the payload of a failed operation.
/*!
  @verifies PPL-SPEC-000502
*/
struct Extended_Arithmetic_Policy : Extended_Number_Policy {
  static constexpr bool check_inf_add_inf = true;
  static constexpr bool check_inf_sub_inf = true;
  [[maybe_unused]] static constexpr bool check_inf_mul_zero = true;
  static constexpr bool check_div_zero = true;
  static constexpr bool check_inf_div_inf = true;
  static constexpr bool check_sqrt_neg = true;
};

/*!
  @verifies PPL-SPEC-000502
*/
using Extended_Rational =
  Checked_Number<mpq_class, Extended_Arithmetic_Policy>;

/*!
  @verifies PPL-SPEC-000502
*/
Extended_Rational
extended_rational(int numerator, unsigned denominator = 1) {
  return Extended_Rational(mpq_class(numerator, denominator),
                           ROUND_NOT_NEEDED);
}

/*!
  \brief Build explicit rational special operands for arithmetic controls.
  \param sign Selected mathematical sign of the input or expected result.
  \return Reference value or control result for the selected verification
    case.
  @verifies PPL-SPEC-001710
*/
Extended_Rational
extended_infinity(int sign) {
  Extended_Rational result;
  if (sign < 0) {
    assign_r(result, MINUS_INFINITY, ROUND_NOT_NEEDED);
  } else {
    assign_r(result, PLUS_INFINITY, ROUND_NOT_NEEDED);
  }
  return result;
}

/*!
  \brief Build explicit rational special operands for arithmetic controls.
  \return Reference value or control result for the selected verification
    case.
  @verifies PPL-SPEC-001710
*/
Extended_Rational
extended_nan() {
  Extended_Rational result;
  assign_r(result, NOT_A_NUMBER, ROUND_IGNORE);
  return result;
}

/*!
  \brief Compare unary and binary extended arithmetic with literal expected
    classes.
  \param actual Observed value to compare with the independent expectation.
  \param result Numerical result code produced by the selected operation.
  \param expected Independent expected value or diagnostic result.
  \param cause Expected operation-specific diagnostic cause.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001711
  @verifies PPL-SPEC-001712
*/
bool
extended_result(const Extended_Rational& actual, Result result,
                const Extended_Rational& expected, Result cause = V_EQ) {
  if (result_class(cause) == VC_NAN) {
    const bool ok = (result - V_UNREPRESENTABLE) == cause;
    if (!ok) {
      nout << "extended error: result=" << result
           << " expected cause=" << cause << '\n';
    }
    return ok;
  }
  // Only inspect a payload after a successful representable result.
  const Result_Class expected_class = result_class(expected.classify());
  const bool ok = result_class(result) == expected_class &&
                  (result & V_UNREPRESENTABLE) == 0 &&
                  result_relation(result) == VR_EQ &&
                  (expected_class == VC_NORMAL
                     ? actual.raw_value() == expected.raw_value()
                     : infinity_sign(actual) == infinity_sign(expected));
  if (!ok) {
    nout << "extended exact result: result=" << result
         << " expected class=" << expected_class << '\n';
  }
  return ok;
}

/*!
  \brief Compare unary and binary extended arithmetic with literal expected
    classes.
  \tparam Operation Callable type applying the selected operation or
    independent check.
  \param operation Operation index selected by the independent model.
  \param a First exact input of the independent arithmetic model.
  \param b Second exact input of the independent arithmetic model.
  \param expected Independent expected value or diagnostic result.
  \param cause Expected operation-specific diagnostic cause.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001711
  @verifies PPL-SPEC-001712
*/
template <typename Operation>
bool
extended_binary(Operation operation, const Extended_Rational& a,
                const Extended_Rational& b, const Extended_Rational& expected,
                Result cause = V_EQ) {
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
    Extended_Rational output = extended_rational(17, 5);
    const Result result = operation(output, a, b, dir);
    if (!extended_result(output, result, expected, cause)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Compare unary and binary extended arithmetic with literal expected
    classes.
  \tparam Operation Callable type applying the selected operation or
    independent check.
  \param operation Operation index selected by the independent model.
  \param value Input value inspected or supplied by this control.
  \param expected Independent expected value or diagnostic result.
  \param cause Expected operation-specific diagnostic cause.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001711
  @verifies PPL-SPEC-001712
*/
template <typename Operation>
bool
extended_unary(Operation operation, const Extended_Rational& value,
               const Extended_Rational& expected, Result cause = V_EQ) {
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
    Extended_Rational output = extended_rational(17, 5);
    const Result result = operation(output, value, dir);
    if (!extended_result(output, result, expected, cause)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check rational extended ordering and unordered NaN operands.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
rational_extended_order() {
  const auto negative = extended_rational(-7, 3);
  const auto positive = extended_rational(7, 3);
  const auto zero = extended_rational(0);
  const auto minus = extended_infinity(-1), plus = extended_infinity(1);
  const auto nan = extended_nan();
  const std::vector<std::pair<Extended_Rational, int>> ordered{
    {minus, -2}, {negative, -1}, {zero, 0}, {positive, 1}, {plus, 2}};
  for (const auto& [a, left] : ordered) {
    if (sgn(a) != (left > 0) - (left < 0)) {
      return false;
    }
    Extended_Rational copy;
    if (!extended_result(copy, assign_r(copy, a, ROUND_NOT_NEEDED), a)) {
      return false;
    }
    for (const auto& [b, right] : ordered) {
      if ((a < b) != (left < right) || (a <= b) != (left <= right) ||
          (a > b) != (left > right) || (a >= b) != (left >= right) ||
          (a == b) != (left == right) || (a != b) != (left != right)) {
        return false;
      }
    }
    if (a < nan || a <= nan || a > nan || a >= nan || a == nan || nan < a ||
        nan <= a || nan > a || nan >= a || nan == a || !(a != nan) ||
        !(nan != a)) {
      return false;
    }
  }
  Extended_Rational copy;
  if (!extended_result(copy, assign_r(copy, nan, ROUND_IGNORE), nan, V_NAN)) {
    return false;
  }
  return is_not_a_number(nan) && is_minus_infinity(minus) &&
         is_plus_infinity(plus) && infinity_sign(zero) == 0;
}

/*!
  \brief Check rational special reflection and absolute-value results.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001711
*/
bool
rational_extended_reflections() {
  const auto negate = [](auto& out, const auto& x, Rounding_Dir dir) {
    return neg_assign_r(out, x, dir);
  };
  const auto absolute = [](auto& out, const auto& x, Rounding_Dir dir) {
    return abs_assign_r(out, x, dir);
  };
  for (int sign : {-1, 1}) {
    const auto infinity = extended_infinity(sign);
    if (!extended_unary(negate, infinity, extended_infinity(-sign)) ||
        !extended_unary(absolute, infinity, extended_infinity(1)) ||
        !extended_unary(negate, extended_rational(sign * 7, 3),
                        extended_rational(-sign * 7, 3)) ||
        !extended_unary(absolute, extended_rational(sign * 7, 3),
                        extended_rational(7, 3))) {
      return false;
    }
  }
  return extended_unary(negate, extended_nan(), extended_nan(), V_NAN) &&
         extended_unary(absolute, extended_nan(), extended_nan(), V_NAN);
}

/*!
  \brief Check rational integral rounding and admitted special propagation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001711
  @verifies PPL-SPEC-000094
*/
bool
rational_extended_integral_rounding() {
  const auto floor_op = [](auto& out, const auto& x, Rounding_Dir dir) {
    return floor_assign_r(out, x, dir);
  };
  const auto ceil_op = [](auto& out, const auto& x, Rounding_Dir dir) {
    return ceil_assign_r(out, x, dir);
  };
  const auto trunc_op = [](auto& out, const auto& x, Rounding_Dir dir) {
    return trunc_assign_r(out, x, dir);
  };
  if (!extended_unary(floor_op, extended_rational(7, 3),
                      extended_rational(2)) ||
      !extended_unary(floor_op, extended_rational(-7, 3),
                      extended_rational(-3)) ||
      !extended_unary(ceil_op, extended_rational(7, 3),
                      extended_rational(3)) ||
      !extended_unary(ceil_op, extended_rational(-7, 3),
                      extended_rational(-2)) ||
      !extended_unary(trunc_op, extended_rational(7, 3),
                      extended_rational(2)) ||
      !extended_unary(trunc_op, extended_rational(-7, 3),
                      extended_rational(-2))) {
    return false;
  }
  for (int sign : {-1, 1}) {
    const auto infinity = extended_infinity(sign);
    if (!extended_unary(floor_op, infinity, infinity) ||
        !extended_unary(ceil_op, infinity, infinity) ||
        !extended_unary(trunc_op, infinity, infinity)) {
      return false;
    }
  }
  return extended_unary(floor_op, extended_nan(), extended_nan(), V_NAN) &&
         extended_unary(ceil_op, extended_nan(), extended_nan(), V_NAN) &&
         extended_unary(trunc_op, extended_nan(), extended_nan(), V_NAN);
}

/*!
  \brief Check extended rational addition and subtraction class tables.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
*/
bool
rational_extended_addition() {
  const auto add = [](auto& out, const auto& x, const auto& y,
                      Rounding_Dir dir) {
    return add_assign_r(out, x, y, dir);
  };
  const auto finite = extended_rational(-5, 7);
  for (int sign : {-1, 1}) {
    const auto infinity = extended_infinity(sign);
    if (!extended_binary(add, infinity, finite, infinity) ||
        !extended_binary(add, finite, infinity, infinity) ||
        !extended_binary(add, infinity, infinity, infinity) ||
        !extended_binary(add, infinity, extended_infinity(-sign),
                         extended_nan(), V_INF_ADD_INF)) {
      return false;
    }
  }
  return extended_binary(add, finite, extended_rational(3, 7),
                         extended_rational(-2, 7)) &&
         extended_binary(add, extended_nan(), finite, extended_nan(),
                         V_NAN) &&
         extended_binary(add, finite, extended_nan(), extended_nan(), V_NAN);
}

/*!
  \brief Check extended rational addition and subtraction class tables.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
*/
bool
rational_extended_subtraction() {
  const auto subtract = [](auto& out, const auto& x, const auto& y,
                           Rounding_Dir dir) {
    return sub_assign_r(out, x, y, dir);
  };
  const auto finite = extended_rational(-5, 7);
  for (int sign : {-1, 1}) {
    const auto infinity = extended_infinity(sign);
    if (!extended_binary(subtract, infinity, finite, infinity) ||
        !extended_binary(subtract, finite, infinity,
                         extended_infinity(-sign)) ||
        !extended_binary(subtract, infinity, extended_infinity(-sign),
                         infinity) ||
        !extended_binary(subtract, infinity, infinity, extended_nan(),
                         V_INF_SUB_INF)) {
      return false;
    }
  }
  return extended_binary(subtract, finite, extended_rational(3, 7),
                         extended_rational(-8, 7)) &&
         extended_binary(subtract, extended_nan(), finite, extended_nan(),
                         V_NAN) &&
         extended_binary(subtract, finite, extended_nan(), extended_nan(),
                         V_NAN);
}

/*!
  \brief Check extended rational products and quotient class/value tables.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000095
*/
bool
rational_extended_products() {
  const auto multiply = [](auto& out, const auto& x, const auto& y,
                           Rounding_Dir dir) {
    return mul_assign_r(out, x, y, dir);
  };
  for (int left_sign : {-1, 1}) {
    const auto infinity = extended_infinity(left_sign);
    for (int right_sign : {-1, 1}) {
      const auto finite = extended_rational(right_sign * 3, 7);
      const auto product = extended_infinity(left_sign * right_sign);
      if (!extended_binary(multiply, infinity, finite, product) ||
          !extended_binary(multiply, finite, infinity, product) ||
          !extended_binary(multiply, infinity, extended_infinity(right_sign),
                           product)) {
        return false;
      }
    }
    if (!extended_binary(multiply, infinity, extended_rational(0),
                         extended_nan(), V_INF_MUL_ZERO) ||
        !extended_binary(multiply, extended_rational(0), infinity,
                         extended_nan(), V_INF_MUL_ZERO)) {
      return false;
    }
  }
  return extended_binary(multiply, extended_rational(-5, 7),
                         extended_rational(3, 2),
                         extended_rational(-15, 14)) &&
         extended_binary(multiply, extended_nan(), extended_rational(2),
                         extended_nan(), V_NAN) &&
         extended_binary(multiply, extended_rational(2), extended_nan(),
                         extended_nan(), V_NAN);
}

/*!
  \brief Check extended rational products and quotient class/value tables.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000095
*/
bool
rational_extended_quotients() {
  const auto divide = [](auto& out, const auto& x, const auto& y,
                         Rounding_Dir dir) {
    return div_assign_r(out, x, y, dir);
  };
  for (int left_sign : {-1, 1}) {
    for (int right_sign : {-1, 1}) {
      const auto infinity = extended_infinity(left_sign);
      const auto finite = extended_rational(right_sign * 3, 7);
      if (!extended_binary(divide, infinity, finite,
                           extended_infinity(left_sign * right_sign)) ||
          !extended_binary(divide, finite, infinity, extended_rational(0))) {
        return false;
      }
    }
  }
  return extended_binary(divide, extended_rational(-5, 7),
                         extended_rational(3, 2), extended_rational(-10, 21));
}

/*!
  \brief Check extended rational products and quotient class/value tables.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000095
*/
bool
rational_extended_quotient_causes() {
  const auto divide = [](auto& out, const auto& x, const auto& y,
                         Rounding_Dir dir) {
    return div_assign_r(out, x, y, dir);
  };
  for (int sign : {-1, 1}) {
    const auto infinity = extended_infinity(sign);
    for (int other_sign : {-1, 1}) {
      if (!extended_binary(divide, infinity, extended_infinity(other_sign),
                           extended_nan(), V_INF_DIV_INF)) {
        return false;
      }
    }
    if (!extended_binary(divide, infinity, extended_rational(0),
                         extended_nan(), V_DIV_ZERO)) {
      return false;
    }
  }
  return extended_binary(divide, extended_rational(3), extended_rational(0),
                         extended_nan(), V_DIV_ZERO) &&
         extended_binary(divide, extended_nan(), extended_rational(2),
                         extended_nan(), V_NAN) &&
         extended_binary(divide, extended_rational(2), extended_nan(),
                         extended_nan(), V_NAN);
}

/*!
  \brief Check extended rational products and quotient class/value tables.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000095
*/
bool
rational_extended_integer_quotients() {
  const auto divide = [](auto& out, const auto& x, const auto& y,
                         Rounding_Dir dir) {
    return idiv_assign_r(out, x, y, dir);
  };
  for (int left_sign : {-1, 1}) {
    for (int right_sign : {-1, 1}) {
      const int product_sign = left_sign * right_sign;
      if (!extended_binary(divide, extended_rational(left_sign * 7, 3),
                           extended_rational(right_sign * 2, 3),
                           extended_rational(product_sign * 3)) ||
          !extended_binary(divide, extended_infinity(left_sign),
                           extended_rational(right_sign * 2, 3),
                           extended_infinity(product_sign)) ||
          !extended_binary(divide, extended_rational(left_sign * 7, 3),
                           extended_infinity(right_sign),
                           extended_rational(0)) ||
          !extended_binary(divide, extended_infinity(left_sign),
                           extended_infinity(right_sign), extended_nan(),
                           V_INF_DIV_INF)) {
        return false;
      }
    }
    if (!extended_binary(divide, extended_infinity(left_sign),
                         extended_rational(0), extended_nan(), V_DIV_ZERO)) {
      return false;
    }
  }
  return extended_binary(divide, extended_nan(), extended_rational(2),
                         extended_nan(), V_NAN) &&
         extended_binary(divide, extended_rational(2), extended_nan(),
                         extended_nan(), V_NAN);
}

/*!
  \brief Check rational accumulated products and nonfinite fault causes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
*/
bool
rational_extended_accumulations() {
  for (bool subtract : {false, true}) {
    const auto operation = [subtract](auto& out, const auto& x, const auto& y,
                                      Rounding_Dir dir) {
      return subtract ? sub_mul_assign_r(out, x, y, dir)
                      : add_mul_assign_r(out, x, y, dir);
    };
    const std::pair<int, int> sign_choices[] = {
      {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
    for (const auto& [sign, factor_sign] : sign_choices) {
      const auto infinity = extended_infinity(sign);
      const auto term =
        extended_infinity((subtract ? -sign : sign) * factor_sign);
      const auto opposite =
        extended_infinity((subtract ? sign : -sign) * factor_sign);
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        for (bool swap_operands : {false, true}) {
          Extended_Rational output = extended_rational(5, 7);
          const auto finite = extended_rational(2 * factor_sign);
          const auto& left = swap_operands ? finite : infinity;
          const auto& right = swap_operands ? infinity : finite;
          if (!extended_result(output, operation(output, left, right, dir),
                               term)) {
            return false;
          }
          output = term;
          if (!extended_result(output, operation(output, left, right, dir),
                               term)) {
            return false;
          }
          output = opposite;
          const Result cause = subtract ? V_INF_SUB_INF : V_INF_ADD_INF;
          if (!extended_result(output, operation(output, left, right, dir),
                               extended_nan(), cause)) {
            return false;
          }
          output = extended_rational(5, 7);
          if (!extended_result(
                output,
                operation(output, infinity, extended_rational(0), dir),
                extended_nan(), V_INF_MUL_ZERO)) {
            return false;
          }
        }
        Extended_Rational output = infinity;
        if (!extended_result(output,
                             operation(output, extended_rational(2),
                                       extended_rational(-3), dir),
                             infinity)) {
          return false;
        }
        output = extended_rational(5, 7);
        if (!extended_result(output,
                             operation(output, extended_rational(2),
                                       extended_rational(-3), dir),
                             extended_rational(subtract ? 47 : -37, 7))) {
          return false;
        }
        for (int location : {0, 1, 2}) {
          output = location == 0 ? extended_nan() : extended_rational(1);
          const auto left =
            location == 1 ? extended_nan() : extended_rational(2);
          const auto right =
            location == 2 ? extended_nan() : extended_rational(3);
          if (!extended_result(output, operation(output, left, right, dir),
                               extended_nan(), V_NAN)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check exact rational binary scales and admitted special propagation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001711
  @verifies PPL-SPEC-000096
*/
bool
rational_extended_binary_scaling() {
  for (unsigned power : {0U, 3U, 65U}) {
    mpz_class scale(1);
    mpz_mul_2exp(scale.get_mpz_t(), scale.get_mpz_t(), power);
    const auto finite = extended_rational(-5, 7);
    const mpq_class add_expected = mpq_class(-5, 7) + mpq_class(scale);
    const mpq_class sub_expected = mpq_class(-5, 7) - mpq_class(scale);
    const mpq_class mul_expected = mpq_class(-5, 7) * mpq_class(scale);
    const mpq_class div_expected = mpq_class(-5, 7) / mpq_class(scale);
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      Extended_Rational out;
      if (!extended_result(
            out, add_2exp_assign_r(out, finite, power, dir),
            Extended_Rational(add_expected, ROUND_NOT_NEEDED)) ||
          !extended_result(
            out, sub_2exp_assign_r(out, finite, power, dir),
            Extended_Rational(sub_expected, ROUND_NOT_NEEDED)) ||
          !extended_result(
            out, mul_2exp_assign_r(out, finite, power, dir),
            Extended_Rational(mul_expected, ROUND_NOT_NEEDED)) ||
          !extended_result(
            out, div_2exp_assign_r(out, finite, power, dir),
            Extended_Rational(div_expected, ROUND_NOT_NEEDED))) {
        return false;
      }
      for (int sign : {-1, 1}) {
        const auto infinity = extended_infinity(sign);
        if (!extended_result(
              out, add_2exp_assign_r(out, infinity, power, dir), infinity) ||
            !extended_result(
              out, sub_2exp_assign_r(out, infinity, power, dir), infinity) ||
            !extended_result(
              out, mul_2exp_assign_r(out, infinity, power, dir), infinity) ||
            !extended_result(
              out, div_2exp_assign_r(out, infinity, power, dir), infinity)) {
          return false;
        }
      }
      const auto nan = extended_nan();
      if (!extended_result(out, add_2exp_assign_r(out, nan, power, dir), nan,
                           V_NAN) ||
          !extended_result(out, sub_2exp_assign_r(out, nan, power, dir), nan,
                           V_NAN) ||
          !extended_result(out, mul_2exp_assign_r(out, nan, power, dir), nan,
                           V_NAN) ||
          !extended_result(out, div_2exp_assign_r(out, nan, power, dir), nan,
                           V_NAN)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check rational square-root special classes and negative-input
    causes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001715
  @verifies PPL-SPEC-000502
*/
bool
rational_extended_square_roots() {
  // Requested strict directions determine the relation exactly; ROUND_IGNORE
  // permits a lazy relation containing equality.  The dyadic payload is still
  // checked against the literal 3/2 in every case.
  for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE}) {
    auto output = extended_rational(17, 5);
    const Result result = sqrt_assign_r(output, extended_rational(9, 4), dir);
    const Result_Relation relation = result_relation(result);
    const bool successful =
      result_class(result) == VC_NORMAL &&
      (result & V_UNREPRESENTABLE) == 0 &&
      (dir == ROUND_IGNORE ? (relation & VR_EQ) != 0 : relation == VR_EQ);
    if (!successful || output.raw_value() != mpq_class(3, 2)) {
      return false;
    }
  }
  const auto square_root = [](auto& out, const auto& x, Rounding_Dir dir) {
    return sqrt_assign_r(out, x, dir);
  };
  return extended_unary(square_root, extended_rational(0),
                        extended_rational(0)) &&
         extended_unary(square_root, extended_infinity(1),
                        extended_infinity(1)) &&
         extended_unary(square_root, extended_infinity(-1), extended_nan(),
                        V_SQRT_NEG) &&
         extended_unary(square_root, extended_rational(-1), extended_nan(),
                        V_SQRT_NEG) &&
         extended_unary(square_root, extended_nan(), extended_nan(), V_NAN);
}

/*!
  \brief These are IEEE binary128 fields, checked independently of native
    long double support and of mpq/native conversion in the BD-shape
    consumers.
  \param mantissa Exact integer significand supplied to the binary-field
    assembler.
  \param exponent Exponent of the exact power of two.
  \param expected_lower Independent exact lower bound.
  \param expected_upper Independent exact upper bound.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001589
*/
bool
check_quad_mantissa(const mpz_class& mantissa, int exponent,
                    uint64_t expected_lower, uint64_t expected_upper) {
  for (bool negative : {false, true}) {
    mpz_class input = mantissa;
    float_ieee754_quad bits;
    bits.lsp = std::numeric_limits<uint64_t>::max();
    bits.msp = std::numeric_limits<uint64_t>::max();
    bits.build(negative, input.get_mpz_t(), exponent);
    const uint64_t sign = negative ? UINT64_C(1) << 63 : 0;
    if (bits.lsp != expected_lower || bits.msp != (expected_upper | sign) ||
        input != mantissa) {
      nout << "quad mantissa words: exponent=" << exponent
           << ", negative=" << negative << ", low=" << std::hex << bits.lsp
           << ", high=" << bits.msp << std::dec << '\n';
      return false;
    }
  }
  return true;
}

/*!
  \brief Check binary floating field assembly against independent integer
    words.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001589
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_smallest_native_dyadics() {
  if constexpr (std::numeric_limits<T>::radix == 2 &&
                std::numeric_limits<T>::has_denorm == std::denorm_present) {
    mpz_class denominator(1);
    denominator <<=
      std::numeric_limits<T>::digits - std::numeric_limits<T>::min_exponent;
    const mpq_class unit(mpz_class(1), denominator);
    bool ok = true;
    for (int multiple : {1, 2, 3}) {
      for (int sign : {-1, 1}) {
        const mpq_class expected = sign * multiple * unit;
        Checked_Number<T, Check_Overflow_Policy<T>> value;
        const Result result = assign_r(value, expected, ROUND_NOT_NEEDED);
        // The exact dyadic is representable; only inspect a successful
        // payload, and recover its value with the existing bitwise oracle.
        const bool successful = result == V_EQ;
        const bool matches =
          successful && std::isfinite(value.raw_value()) &&
          exact_value(value.raw_value()) == expected &&
          value.raw_value() ==
            T(sign * multiple) * std::numeric_limits<T>::denorm_min();
        if (!matches) {
          nout << "smallest native dyadic: digits="
               << std::numeric_limits<T>::digits << ", multiple=" << multiple
               << ", sign=" << sign << ", result=" << result << '\n';
        }
        ok = matches && ok;
      }
    }
    return ok;
  } else {
    return true;
  }
}

/*!
  \brief Check binary floating field assembly against independent integer
    words.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001589
*/
bool
quad_short_mantissas() {
  const uint64_t lower_max = std::numeric_limits<uint64_t>::max();
  const uint64_t upper_fraction_max = (UINT64_C(1) << 48) - 1;
  const mpz_class one(1);
  const mpz_class lower_max_z = (one << 64) - 1;
  const mpz_class two_words = (one << 64) + 3;
  const mpz_class largest_subnormal = (one << 112) - 1;
  const mpz_class normal_leading = one << 112;
  const mpz_class normal_fraction = normal_leading + two_words;
  // A subnormal has biased exponent zero; a normal has an implicit leading
  // bit at position 112 which is not stored in the fraction fields.
  bool ok = check_quad_mantissa(mpz_class(0), -16383, 0, 0);
  ok = check_quad_mantissa(one, -16383, 1, 0) && ok;
  ok = check_quad_mantissa(lower_max_z, -16383, lower_max, 0) && ok;
  ok = check_quad_mantissa(two_words, -16383, 3, 1) && ok;
  ok = check_quad_mantissa(largest_subnormal, -16383, lower_max,
                           upper_fraction_max) &&
       ok;
  ok = check_quad_mantissa(normal_leading, -16382, 0,
                           UINT64_C(0x0001000000000000)) &&
       ok;
  ok = check_quad_mantissa(normal_fraction, 0, 3,
                           UINT64_C(0x3fff000000000001)) &&
       ok;
  ok = check_quad_mantissa(normal_fraction, 16383, 3,
                           UINT64_C(0x7ffe000000000001)) &&
       ok;
#if PPL_SUPPORTED_FLOAT
  ok = check_smallest_native_dyadics<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = check_smallest_native_dyadics<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = check_smallest_native_dyadics<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Undefined remainder operations are requested only with their checks
    active. In particular, Extended_Number_Policy alone does not check
    infinite modulus.
  @verifies PPL-SPEC-001713
*/
struct Extended_Modulo_Policy : Extended_Arithmetic_Policy {
  static constexpr bool check_inf_mod = true;
};

/*!
  \brief Scalar carriers for special conversion and arithmetic-cause
    controls.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
using Modulo_Rational = Checked_Number<mpq_class, Extended_Modulo_Policy>;
/*!
  \brief Scalar carriers for special conversion and arithmetic-cause
    controls.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
using Extended_Integer = Checked_Number<mpz_class, Extended_Modulo_Policy>;
/*!
  \brief Scalar carriers for special conversion and arithmetic-cause
    controls.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
using Finite_Integer =
  Checked_Number<mpz_class, Check_Overflow_Policy<mpz_class>>;
/*!
  \brief Scalar carriers for special conversion and arithmetic-cause
    controls.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
using Bounded_Integer = Checked_Number<int, Check_Overflow_Policy<int>>;

/*!
  \brief Check numerical result classes against independently expected
    causes.
  \param result Numerical result code produced by the selected operation.
  \param expected Independent expected value or diagnostic result.
  \return Whether the result has the expected cause and NaN class.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-001715
  @verifies PPL-SPEC-000121
*/
bool
special_cause(Result result, Result expected) {
  // Backends may additionally mark a NaN as unrepresentable. Neither case
  // licenses reading the numerical payload of the failed operation.
  const bool ok = result_class(result) == VC_NAN &&
                  (result - V_UNREPRESENTABLE) == expected;
  if (!ok) {
    nout << "special cause: " << result << " expected " << expected << '\n';
  }
  return ok;
}

/*!
  \brief Check numerical result classes against independently expected
    causes.
  \param result Numerical result code produced by the selected operation.
  \param strict Whether an exact relation classification is required.
  \return Whether the result admits the required exact finite payload.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-001715
  @verifies PPL-SPEC-000121
*/
bool
finite_exact_payload_result(Result result, bool strict = false) {
  // ROUND_IGNORE may report a conservative relation even when the payload
  // is an exact GMP value. A strict request must identify equality exactly.
  return result_class(result) == VC_NORMAL &&
         (result & (V_UNREPRESENTABLE | V_OVERFLOW)) == 0 &&
         (strict ? result_relation(result) == VR_EQ
                 : (result_relation(result) & VR_EQ) != 0);
}

/*!
  \brief Check numerical result classes against independently expected
    causes.
  \param actual Observed value to compare with the independent expectation.
  \param result Numerical result code produced by the selected operation.
  \param expected Independent expected value or diagnostic result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-001715
  @verifies PPL-SPEC-000121
*/
bool
modulo_result(const Modulo_Rational& actual, Result result,
              const mpq_class& expected) {
  const bool ok = finite_exact_payload_result(result) &&
                  result_class(actual.classify()) == VC_NORMAL &&
                  actual.raw_value() == expected;
  if (!ok) {
    nout << "rational modulus result: " << result << " expected " << expected
         << '\n';
  }
  return ok;
}

/*!
  \brief Check numerical result classes against independently expected
    causes.
  \param actual Observed value to compare with the independent expectation.
  \param result Numerical result code produced by the selected operation.
  \param expected Independent expected value or diagnostic result.
  \param strict Whether an exact relation classification is required.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-001715
  @verifies PPL-SPEC-000121
*/
bool
integer_result(const Extended_Integer& actual, Result result,
               const mpz_class& expected, bool strict = false) {
  const bool ok = finite_exact_payload_result(result, strict) &&
                  result_class(actual.classify()) == VC_NORMAL &&
                  actual.raw_value() == expected;
  if (!ok) {
    nout << "extended integer result: " << result << " expected " << expected
         << '\n';
  }
  return ok;
}

/*!
  \brief Check numerical result classes against independently expected
    causes.
  \tparam Number Scalar or control type selected for this verification
    family.
  \param actual Observed value to compare with the independent expectation.
  \param result Numerical result code produced by the selected operation.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-001715
  @verifies PPL-SPEC-000121
*/
template <typename Number>
bool
special_infinity_result(const Number& actual, Result result, int sign) {
  const Result expected = sign < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY;
  return result == expected && infinity_sign(actual) == sign;
}

/*!
  \brief Check exact rational remainders and source/output aliases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000095
*/
bool
rational_checked_remainder_signs() {
  // x - trunc(x/y)*y: changing the divisor's sign leaves the remainder alone.
  for (int sx : {-1, 1}) {
    for (int sy : {-1, 1}) {
      const auto x = extended_rational(sx * 13, 3);
      const auto y = extended_rational(sy * 3, 2);
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        Modulo_Rational out;
        if (!modulo_result(out, rem_assign_r(out, x, y, dir),
                           mpq_class(sx * 4, 3))) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check exact rational remainders and source/output aliases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000095
*/
bool
rational_checked_remainder_aliases() {
  for (int sign : {-1, 1}) {
    const Modulo_Rational divisor(mpq_class(3, 2), ROUND_NOT_NEEDED);
    for (const mpq_class& value :
         {mpq_class(sign * 2, 3), mpq_class(sign * 6)}) {
      const mpq_class expected = value == sign * 6 ? mpq_class(0) : value;
      Modulo_Rational dividend(value, ROUND_NOT_NEEDED);
      if (!modulo_result(
            dividend, rem_assign_r(dividend, dividend, divisor, ROUND_IGNORE),
            expected)) {
        return false;
      }
      Modulo_Rational aliased_divisor(divisor);
      const Modulo_Rational source(value, ROUND_NOT_NEEDED);
      if (!modulo_result(aliased_divisor,
                         rem_assign_r(aliased_divisor, source,
                                      aliased_divisor, ROUND_IGNORE),
                         expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check finite rational remainder by admitted infinite divisors.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001654
*/
bool
rational_checked_remainder_infinite_divisors() {
  for (int sx : {-1, 1}) {
    const auto value = extended_rational(sx * 7, 3);
    for (int sy : {-1, 1}) {
      const auto divisor = extended_infinity(sy);
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        Modulo_Rational out;
        if (!modulo_result(out, rem_assign_r(out, value, divisor, dir),
                           mpq_class(sx * 7, 3))) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check diagnosed rational remainder special and zero-divisor cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
rational_checked_remainder_infinite_dividends() {
  for (int sign : {-1, 1}) {
    const auto infinity = extended_infinity(sign);
    for (const auto& divisor :
         {extended_rational(-3), extended_rational(0), extended_rational(3),
          extended_infinity(-1), extended_infinity(1)}) {
      Modulo_Rational out;
      if (!special_cause(rem_assign_r(out, infinity, divisor, ROUND_IGNORE),
                         V_INF_MOD)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check diagnosed rational remainder special and zero-divisor cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
rational_checked_remainder_nan_operands() {
  const auto nan = extended_nan();
  for (const auto& other :
       {extended_rational(0), extended_rational(7, 3), extended_infinity(-1),
        extended_infinity(1), nan}) {
    Modulo_Rational out;
    if (!special_cause(rem_assign_r(out, nan, other, ROUND_IGNORE), V_NAN) ||
        !special_cause(rem_assign_r(out, other, nan, ROUND_IGNORE), V_NAN)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check diagnosed rational remainder special and zero-divisor cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
rational_checked_remainder_zero_divisors() {
  for (const auto& value : {extended_rational(-7, 3), extended_rational(0),
                            extended_rational(7, 3)}) {
    Modulo_Rational out;
    if (!special_cause(
          rem_assign_r(out, value, extended_rational(0), ROUND_IGNORE),
          V_MOD_ZERO)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check exact fractional residues in centered and nonnegative binary
    cells.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000096
*/
bool
rational_signed_modulus_cells() {
  // The signed period-four cell is [-2,2), including fractional residues.
  for (int sign : {-1, 1}) {
    const mpq_class value(sign * 13, 3), expected(sign, 3);
    Modulo_Rational source(value, ROUND_NOT_NEEDED), out;
    if (!modulo_result(out, smod_2exp_assign_r(out, source, 2, ROUND_IGNORE),
                       expected) ||
        !modulo_result(source,
                       smod_2exp_assign_r(source, source, 2, ROUND_IGNORE),
                       expected)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check exact fractional residues in centered and nonnegative binary
    cells.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000096
*/
bool
rational_unsigned_modulus_cells() {
  // The unsigned period-four cell is [0,4); negative fractions wrap upward.
  for (const mpq_class& value : {mpq_class(13, 3), mpq_class(-13, 3)}) {
    const mpq_class expected = value > 0 ? mpq_class(1, 3) : mpq_class(11, 3);
    Modulo_Rational source(value, ROUND_NOT_NEEDED), out;
    if (!modulo_result(out, umod_2exp_assign_r(out, source, 2, ROUND_IGNORE),
                       expected) ||
        !modulo_result(source,
                       umod_2exp_assign_r(source, source, 2, ROUND_IGNORE),
                       expected)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check exact fractional residues in centered and nonnegative binary
    cells.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000096
*/
bool
rational_signed_modulus_boundaries() {
  for (int value : {-6, -2, 2, 6}) {
    const auto source = extended_rational(value);
    Modulo_Rational out;
    if (!modulo_result(out, smod_2exp_assign_r(out, source, 2, ROUND_IGNORE),
                       mpq_class(-2))) {
      return false;
    }
  }
  // Period one has the asymmetric signed endpoints [-1/2,1/2).
  for (int numerator : {-3, -1, 1, 3}) {
    Modulo_Rational out;
    if (!modulo_result(out,
                       smod_2exp_assign_r(out,
                                          extended_rational(numerator, 2), 0,
                                          ROUND_IGNORE),
                       mpq_class(-1, 2))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check diagnosed rational dyadic modulus special values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
rational_signed_modulus_specials() {
  Modulo_Rational out;
  for (int sign : {-1, 1}) {
    if (!special_cause(
          smod_2exp_assign_r(out, extended_infinity(sign), 2, ROUND_IGNORE),
          V_INF_MOD)) {
      return false;
    }
  }
  return special_cause(
    smod_2exp_assign_r(out, extended_nan(), 0, ROUND_IGNORE), V_NAN);
}

/*!
  \brief Check diagnosed rational dyadic modulus special values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
rational_unsigned_modulus_specials() {
  Modulo_Rational out;
  for (int sign : {-1, 1}) {
    if (!special_cause(
          umod_2exp_assign_r(out, extended_infinity(sign), 0, ROUND_IGNORE),
          V_INF_MOD)) {
      return false;
    }
  }
  return special_cause(
    umod_2exp_assign_r(out, extended_nan(), 2, ROUND_IGNORE), V_NAN);
}

/*!
  \brief Check GMP special conversion across integer and rational storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
*/
bool
extended_gmp_assignment_specials() {
  for (int sign : {-1, 1}) {
    const auto source = extended_infinity(sign);
    Extended_Integer integer;
    const Result to_integer = assign_r(integer, source, ROUND_IGNORE);
    if (!special_infinity_result(integer, to_integer, sign)) {
      return false;
    }
    Extended_Rational rational;
    if (!special_infinity_result(
          rational, assign_r(rational, integer, ROUND_IGNORE), sign)) {
      return false;
    }
  }
  Extended_Integer integer;
  if (!special_cause(assign_r(integer, extended_nan(), ROUND_IGNORE),
                     V_NAN)) {
    return false;
  }
  Extended_Rational rational;
  return special_cause(assign_r(rational, integer, ROUND_IGNORE), V_NAN);
}

/*!
  \brief Check directed rational conversion against literal integer bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000262
  @verifies PPL-SPEC-000263
*/
bool
extended_gmp_assignment_rounding() {
  // Only strict directed requests promise the exact relation flag.
  for (int sign : {-1, 1}) {
    const auto source = extended_rational(sign * 7, 3);
    Extended_Integer lower, upper;
    const Result down =
      assign_r(lower, source, ROUND_DOWN | ROUND_STRICT_RELATION);
    const Result up =
      assign_r(upper, source, ROUND_UP | ROUND_STRICT_RELATION);
    if (down != V_GT || up != V_LT ||
        lower.raw_value() != (sign < 0 ? -3 : 2) ||
        upper.raw_value() != (sign < 0 ? -2 : 3)) {
      return false;
    }
    const auto integral = extended_rational(sign * 6);
    if (!integer_result(
          lower,
          assign_r(lower, integral, ROUND_DOWN | ROUND_STRICT_RELATION),
          mpz_class(sign * 6), true) ||
        !integer_result(
          upper, assign_r(upper, integral, ROUND_UP | ROUND_STRICT_RELATION),
          mpz_class(sign * 6), true)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check finite and special GMP construction roundtrips.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000091
  @verifies PPL-SPEC-000261
*/
bool
extended_gmp_construction_roundtrips() {
  const mpz_class magnitude = (mpz_class(1) << 257) + 19;
  for (int sign : {-1, 1}) {
    const mpz_class literal = sign * magnitude;
    const Extended_Integer original(literal, ROUND_NOT_NEEDED);
    const Extended_Rational rational(original, ROUND_NOT_NEEDED);
    const Extended_Integer restored(rational,
                                    ROUND_DOWN | ROUND_STRICT_RELATION);
    if (result_class(rational.classify()) != VC_NORMAL ||
        result_class(restored.classify()) != VC_NORMAL ||
        rational.raw_value() != mpq_class(literal) ||
        restored.raw_value() != literal) {
      return false;
    }
    const Extended_Integer infinity(extended_infinity(sign), ROUND_IGNORE);
    const Extended_Rational copied(infinity, ROUND_IGNORE);
    if (infinity_sign(infinity) != sign || infinity_sign(copied) != sign) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check special conversion and destination-policy representability.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
  @verifies PPL-SPEC-000324
*/
bool
extended_bounded_integer_saturation() {
  Bounded_Integer lower, upper;
  const Result positive = assign_r(lower, extended_infinity(1), ROUND_DOWN);
  const Result negative = assign_r(upper, extended_infinity(-1), ROUND_UP);
  return positive == V_GT_SUP && negative == V_LT_INF &&
         lower.raw_value() == std::numeric_limits<int>::max() &&
         upper.raw_value() == std::numeric_limits<int>::min();
}

/*!
  \brief Check special conversion and destination-policy representability.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
  @verifies PPL-SPEC-000324
*/
bool
extended_bounded_integer_unrepresentable() {
  for (int sign : {-1, 1}) {
    const auto source = extended_infinity(sign);
    const Result exact = sign < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY;
    Bounded_Integer bounded;
    const Rounding_Dir outward = sign < 0 ? ROUND_DOWN : ROUND_UP;
    if (assign_r(bounded, source, outward) != (exact | V_UNREPRESENTABLE) ||
        assign_r(bounded, source, ROUND_IGNORE) !=
          (exact | V_UNREPRESENTABLE)) {
      return false;
    }
    // An unbounded finite integer has no finite saturation endpoint.
    Finite_Integer unbounded;
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      if (assign_r(unbounded, source, dir) != (exact | V_UNREPRESENTABLE)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check special conversion and destination-policy representability.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
  @verifies PPL-SPEC-000324
*/
bool
extended_finite_destinations_nan() {
  Bounded_Integer bounded;
  Finite_Integer unbounded;
  const auto source = extended_nan();
  return special_cause(assign_r(bounded, source, ROUND_IGNORE), V_NAN) &&
         special_cause(assign_r(unbounded, source, ROUND_IGNORE), V_NAN);
}

/*!
  \brief Check special conversion and destination-policy representability.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
  @verifies PPL-SPEC-000845
  @verifies PPL-SPEC-000324
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_extended_native_fp_assignments() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  for (int sign : {-1, 1}) {
    Number out;
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      if (!special_infinity_result(
            out, assign_r(out, extended_infinity(sign), dir), sign)) {
        return false;
      }
    }
    const Result exact =
      assign_r(out, extended_rational(sign, 2), ROUND_NOT_NEEDED);
    if (!finite_exact_payload_result(exact) ||
        out.raw_value() != T(sign) / T(2)) {
      return false;
    }
  }
  Number out;
  return special_cause(assign_r(out, extended_nan(), ROUND_IGNORE), V_NAN);
}

/*!
  \brief Build and check admitted integer and native floating special values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000845
  @verifies PPL-SPEC-000324
*/
bool
extended_native_fp_assignments() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = check_extended_native_fp_assignments<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = check_extended_native_fp_assignments<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = check_extended_native_fp_assignments<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Build and check admitted integer and native floating special values.
  \param value Input value inspected or supplied by this control.
  \return Reference value or control result for the selected verification
    case.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000845
  @verifies PPL-SPEC-000324
*/
Extended_Integer
extended_integer(int value) {
  return Extended_Integer(mpz_class(value), ROUND_NOT_NEEDED);
}

/*!
  \brief Build and check admitted integer and native floating special values.
  \return Reference value or control result for the selected verification
    case.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000845
  @verifies PPL-SPEC-000324
*/
Extended_Integer
extended_integer_nan() {
  Extended_Integer result;
  assign_r(result, NOT_A_NUMBER, ROUND_IGNORE);
  return result;
}

/*!
  \brief Check GMP divisor values, zero conventions and nonfinite source
    precedence.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001660
  @verifies PPL-SPEC-000517
*/
bool
extended_integer_gcd_signs_and_zero() {
  for (int sx : {-1, 1}) {
    for (int sy : {-1, 1}) {
      auto x = extended_integer(sx * 84), y = extended_integer(sy * 30);
      Extended_Integer out;
      if (!integer_result(out, gcd_assign_r(out, x, y, ROUND_IGNORE),
                          mpz_class(6)) ||
          !integer_result(x, gcd_assign_r(x, x, y, ROUND_IGNORE),
                          mpz_class(6))) {
        return false;
      }
    }
    Extended_Integer out;
    const auto value = extended_integer(sx * 84), zero = extended_integer(0);
    if (!integer_result(out, gcd_assign_r(out, value, zero, ROUND_IGNORE),
                        mpz_class(84)) ||
        !integer_result(out, gcd_assign_r(out, zero, value, ROUND_IGNORE),
                        mpz_class(84))) {
      return false;
    }
  }
  Extended_Integer out;
  const auto zero = extended_integer(0);
  return integer_result(out, gcd_assign_r(out, zero, zero, ROUND_IGNORE),
                        mpz_class(0));
}

/*!
  \brief Check GMP divisor values, zero conventions and nonfinite source
    precedence.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001660
  @verifies PPL-SPEC-000517
*/
bool
extended_integer_gcd_nan_operands() {
  const auto nan = extended_integer_nan();
  for (const auto& other : {extended_integer(-30), extended_integer(0),
                            extended_integer(30), nan}) {
    Extended_Integer out;
    if (!special_cause(gcd_assign_r(out, nan, other, ROUND_IGNORE), V_NAN) ||
        !special_cause(gcd_assign_r(out, other, nan, ROUND_IGNORE), V_NAN)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check GMP divisor values, zero conventions and nonfinite source
    precedence.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001660
  @verifies PPL-SPEC-000517
*/
bool
extended_integer_lcm_signs_and_zero() {
  for (int sx : {-1, 1}) {
    for (int sy : {-1, 1}) {
      auto x = extended_integer(sx * 84), y = extended_integer(sy * 30);
      Extended_Integer out;
      if (!integer_result(out, lcm_assign_r(out, x, y, ROUND_IGNORE),
                          mpz_class(420)) ||
          !integer_result(y, lcm_assign_r(y, x, y, ROUND_IGNORE),
                          mpz_class(420))) {
        return false;
      }
    }
    Extended_Integer out;
    const auto value = extended_integer(sx * 84), zero = extended_integer(0);
    if (!integer_result(out, lcm_assign_r(out, value, zero, ROUND_IGNORE),
                        mpz_class(0)) ||
        !integer_result(out, lcm_assign_r(out, zero, value, ROUND_IGNORE),
                        mpz_class(0))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check GMP divisor values, zero conventions and nonfinite source
    precedence.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001660
  @verifies PPL-SPEC-000517
*/
bool
extended_integer_lcm_nan_operands() {
  const auto nan = extended_integer_nan();
  for (const auto& other : {extended_integer(-30), extended_integer(0),
                            extended_integer(30), nan}) {
    Extended_Integer out;
    if (!special_cause(lcm_assign_r(out, nan, other, ROUND_IGNORE), V_NAN) ||
        !special_cause(lcm_assign_r(out, other, nan, ROUND_IGNORE), V_NAN)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check GMP Bezout identities and nonfinite input rejection.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000518
  @verifies PPL-SPEC-001662
*/
bool
extended_integer_bezout_identities() {
  // Coefficients are deliberately not compared: Bezout representations
  // are nonunique. The independent oracle is the gcd and the exact identity.
  for (const auto& [a, b] : {std::pair<int, int>{84, 30},
                             {-84, 30},
                             {84, -30},
                             {-84, -30},
                             {35, 64},
                             {0, -30},
                             {-84, 0},
                             {0, 0}}) {
    const auto x = extended_integer(a), y = extended_integer(b);
    const int expected = a == 0
                           ? (b < 0 ? -b : b)
                           : (b == 0 ? (a < 0 ? -a : a) : (a == 35 ? 1 : 6));
    Extended_Integer gcd, s, t;
    const Result result = gcdext_assign_r(gcd, s, t, x, y, ROUND_IGNORE);
    if (!finite_exact_payload_result(result) ||
        result_class(gcd.classify()) != VC_NORMAL ||
        result_class(s.classify()) != VC_NORMAL ||
        result_class(t.classify()) != VC_NORMAL ||
        gcd.raw_value() != expected ||
        s.raw_value() * a + t.raw_value() * b != expected) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check GMP Bezout identities and nonfinite input rejection.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000518
  @verifies PPL-SPEC-001662
*/
bool
extended_integer_bezout_nan_operands() {
  const auto nan = extended_integer_nan();
  for (const auto& other : {extended_integer(-30), extended_integer(0),
                            extended_integer(30), nan}) {
    Extended_Integer gcd, s, t;
    if (!special_cause(gcdext_assign_r(gcd, s, t, nan, other, ROUND_IGNORE),
                       V_NAN) ||
        !special_cause(gcdext_assign_r(gcd, s, t, other, nan, ROUND_IGNORE),
                       V_NAN)) {
      return false;
    }
    // No gcd or coefficient payload is read after either failed operation.
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000502
*/
class Scoped_Irrational_Precision {
public:
  /*!
    @verifies PPL-SPEC-000502
  */
  explicit Scoped_Irrational_Precision(unsigned precision)
    : saved(irrational_precision()) {
    set_irrational_precision(precision);
  }

  /*! \brief
    Restore the irrational precision saved before this test scope.

    @verifies PPL-SPEC-000502
  */
  ~Scoped_Irrational_Precision() {
    set_irrational_precision(saved);
  }

private:
  const unsigned saved;
};

/*!
  \brief For nonnegative outputs, comparing squares determines the exact
    relation with sqrt(q). No native floating-point approximation is used as
    an oracle.
  \param q Exact rational source or expected quotient.
  \param check_relation Whether to compare the returned relation with the
    independent truth.
  \param exact_root Optional independently known exact square root.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
  @verifies PPL-SPEC-000503
*/
bool
check_rational_sqrt_bounds(const mpq_class& q, bool check_relation,
                           const mpq_class* exact_root = nullptr) {
  const Extended_Rational input(q, ROUND_NOT_NEEDED);
  for (Rounding_Dir dir :
       {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION}) {
    Extended_Rational output = extended_rational(17, 5);
    const Result status = sqrt_assign_r(output, input, dir);
    if (result_class(status) != VC_NORMAL ||
        (status & (V_OVERFLOW | V_UNREPRESENTABLE)) != 0) {
      return false;
    }
    const mpq_class value = output.raw_value();
    const mpq_class square = value * value;
    const bool down =
      dir == ROUND_DOWN || dir == (ROUND_DOWN | ROUND_STRICT_RELATION);
    const Result_Relation required = square < q   ? VR_GT
                                     : square > q ? VR_LT
                                                  : VR_EQ;
    const bool bound = value >= 0 && (down ? square <= q : square >= q);
    const bool strict = dir == (ROUND_DOWN | ROUND_STRICT_RELATION) ||
                        dir == (ROUND_UP | ROUND_STRICT_RELATION);
    const bool relation =
      !check_relation || (strict ? result_relation(status) == required
                                 : (result_relation(status) & required) != 0);
    if (!bound || !relation ||
        (exact_root != nullptr && value != *exact_root) ||
        input.raw_value() != q) {
      nout << "rational sqrt bounds: q=" << q << " output=" << value
           << " direction=" << dir << " status=" << status
           << " expected relation=" << required
           << " relation checked=" << check_relation << std::endl;
      return false;
    }
  }
  return true;
}

/*!
  \brief Check rational square-root enclosures with independent squared
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
  @verifies PPL-SPEC-000503
*/
bool
rational_sqrt_exact_reciprocal_roots() {
  const unsigned saved = irrational_precision();
  for (unsigned precision : {1U, 4U, 12U, 31U}) {
    const Scoped_Irrational_Precision scope(precision);
    for (const auto& pair :
         {std::pair<mpq_class, mpq_class>{mpq_class(1, 4), mpq_class(1, 2)},
          {mpq_class(1, 9), mpq_class(1, 3)},
          {mpq_class(4, 9), mpq_class(2, 3)}}) {
      if (!check_rational_sqrt_bounds(pair.first, true, &pair.second)) {
        return false;
      }
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Check rational square-root enclosures with independent squared
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
  @verifies PPL-SPEC-000503
*/
bool
rational_sqrt_reciprocal_irrational_bounds() {
  const unsigned saved = irrational_precision();
  for (unsigned precision : {0U, 1U, 4U, 12U, 31U}) {
    const Scoped_Irrational_Precision scope(precision);
    for (const mpq_class& q : {mpq_class(1, 2), mpq_class(2, 3),
                               mpq_class(3, 5), mpq_class(1, 17)}) {
      // Bounds-only check: the separate held reciprocal-sqrt reproducer
      // checks the suspected reversed public Result relation independently.
      if (!check_rational_sqrt_bounds(q, false)) {
        return false;
      }
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Check rational square-root enclosures with independent squared
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
  @verifies PPL-SPEC-000503
*/
bool
rational_sqrt_direct_irrational_bounds_and_relations() {
  const unsigned saved = irrational_precision();
  for (unsigned precision : {0U, 1U, 4U, 12U, 31U}) {
    const Scoped_Irrational_Precision scope(precision);
    for (const mpq_class& q : {mpq_class(2), mpq_class(17, 16),
                               mpq_class(7, 3), mpq_class(19, 5)}) {
      if (!check_rational_sqrt_bounds(q, true)) {
        return false;
      }
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Check rational square-root enclosures with independent squared
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
  @verifies PPL-SPEC-000503
*/
bool
rational_sqrt_precision_refines_enclosures() {
  const unsigned saved = irrational_precision();
  for (const mpq_class& q :
       {mpq_class(1, 2), mpq_class(3, 5), mpq_class(17, 16), mpq_class(2)}) {
    mpq_class previous_lower(0), previous_upper(0);
    bool first = true;
    for (unsigned precision : {0U, 1U, 4U, 12U, 31U}) {
      const Scoped_Irrational_Precision scope(precision);
      const Extended_Rational input(q, ROUND_NOT_NEEDED);
      Extended_Rational lower, upper;
      const Result low_status = sqrt_assign_r(lower, input, ROUND_DOWN);
      const Result high_status = sqrt_assign_r(upper, input, ROUND_UP);
      if (result_class(low_status) != VC_NORMAL ||
          result_class(high_status) != VC_NORMAL ||
          ((low_status | high_status) & (V_OVERFLOW | V_UNREPRESENTABLE)) !=
            0) {
        return false;
      }
      const mpq_class low = lower.raw_value(), high = upper.raw_value();
      // The reciprocal Result relation is held separately. Both bound
      // payloads, their squared certificates, and their nesting are checked.
      if (low < 0 || high < low || low * low > q || high * high < q ||
          (!first && (low < previous_lower || high > previous_upper)) ||
          input.raw_value() != q) {
        return false;
      }
      previous_lower = low;
      previous_upper = high;
      first = false;
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Check rational square-root enclosures with independent squared
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
  @verifies PPL-SPEC-000503
*/
bool
rational_sqrt_zero_and_unit_precisions() {
  const unsigned saved = irrational_precision();
  for (unsigned precision : {0U, 1U, 5U, 31U}) {
    const Scoped_Irrational_Precision scope(precision);
    for (const mpq_class& q : {mpq_class(0), mpq_class(1)}) {
      if (!check_rational_sqrt_bounds(q, true, &q)) {
        return false;
      }
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Check rational square-root enclosures with independent squared
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
  @verifies PPL-SPEC-000503
*/
bool
rational_sqrt_large_exact_scaling() {
  mpz_class large(1);
  large <<= 120;
  const mpq_class large_root(large), small_root(mpz_class(1), large);
  const mpq_class large_square = large_root * large_root;
  const mpq_class small_square = small_root * small_root;
  const unsigned saved = irrational_precision();
  for (unsigned precision : {0U, 4U, 31U}) {
    const Scoped_Irrational_Precision scope(precision);
    if (!check_rational_sqrt_bounds(large_square, true, &large_root) ||
        !check_rational_sqrt_bounds(small_square, true, &small_root)) {
      return false;
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief The supplied floor/ceiling are literal integers. Exact rational
    comparison independently checks each quotient and the public rounding
    relation.
  \param numerator Exact source numerator or dividend.
  \param denominator Source divisor in the independent quotient comparison.
  \param floor_value Independent literal floor of the exact quotient.
  \param ceiling_value Independent literal ceiling of the exact quotient.
  \param exercise_aliases Whether to check distinct output and each supported
    operand alias.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000513
*/
bool
check_directed_gmp_quotients(const mpz_class& numerator,
                             const mpz_class& denominator,
                             const mpz_class& floor_value,
                             const mpz_class& ceiling_value,
                             bool exercise_aliases = false) {
  mpq_class quotient(numerator, denominator);
  quotient.canonicalize();
  if (!(floor_value <= quotient && quotient < floor_value + 1 &&
        ceiling_value - 1 < quotient && quotient <= ceiling_value)) {
    return false;
  }
  for (Rounding_Dir dir :
       {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE, ROUND_NOT_NEEDED}) {
    const bool exact = floor_value == ceiling_value;
    if (!exact && (dir == ROUND_IGNORE || dir == ROUND_NOT_NEEDED)) {
      continue;
    }
    const bool down =
      dir == ROUND_DOWN || dir == (ROUND_DOWN | ROUND_STRICT_RELATION);
    const mpz_class& expected = down ? floor_value : ceiling_value;
    const Result_Relation required = quotient < expected   ? VR_LT
                                     : quotient > expected ? VR_GT
                                                           : VR_EQ;
    const bool strict = dir == (ROUND_DOWN | ROUND_STRICT_RELATION) ||
                        dir == (ROUND_UP | ROUND_STRICT_RELATION);
    for (unsigned alias = 0; alias <= (exercise_aliases ? 2U : 0U); ++alias) {
      Extended_Integer x(numerator, ROUND_NOT_NEEDED);
      Extended_Integer y(denominator, ROUND_NOT_NEEDED);
      Extended_Integer separate = extended_integer(19);
      Extended_Integer& output = alias == 1 ? x : alias == 2 ? y : separate;
      // checked_mpz's directed division explicitly supports destination
      // aliasing either input. The untouched operand must still be preserved.
      const Result status = div_assign_r(output, x, y, dir);
      if (result_class(status) != VC_NORMAL ||
          (status & (V_OVERFLOW | V_UNREPRESENTABLE)) != 0) {
        return false;
      }
      const bool relation = strict
                              ? result_relation(status) == required
                              : (result_relation(status) & required) != 0;
      if (!relation || output.raw_value() != expected ||
          (alias != 1 && x.raw_value() != numerator) ||
          (alias != 2 && y.raw_value() != denominator)) {
        nout << "directed GMP quotient: n=" << numerator
             << " d=" << denominator << " alias=" << alias
             << " direction=" << dir << " result=" << output.raw_value()
             << " expected=" << expected << " status=" << status << std::endl;
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check directed GMP quotients against independently proved integer
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000513
*/
bool
extended_integer_exact_directed_quotients() {
  for (int numerator_sign : {-1, 1}) {
    for (int denominator_sign : {-1, 1}) {
      const int sign = numerator_sign * denominator_sign;
      if (!check_directed_gmp_quotients(
            mpz_class(numerator_sign * 84), mpz_class(denominator_sign * 7),
            mpz_class(sign * 12), mpz_class(sign * 12)) ||
          !check_directed_gmp_quotients(
            mpz_class(numerator_sign * 30), mpz_class(denominator_sign * 6),
            mpz_class(sign * 5), mpz_class(sign * 5))) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check directed GMP quotients against independently proved integer
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000513
*/
bool
extended_integer_inexact_directed_quotients() {
  struct Case {
    int numerator, denominator, floor_value, ceiling_value;
  };

  for (const Case& c : {Case{7, 3, 2, 3}, {1, 7, 0, 1}, {13, 6, 2, 3}}) {
    for (int numerator_sign : {-1, 1}) {
      for (int denominator_sign : {-1, 1}) {
        const bool negative = numerator_sign != denominator_sign;
        if (!check_directed_gmp_quotients(
              mpz_class(numerator_sign * c.numerator),
              mpz_class(denominator_sign * c.denominator),
              mpz_class(negative ? -c.ceiling_value : c.floor_value),
              mpz_class(negative ? -c.floor_value : c.ceiling_value))) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check GMP quotient zero values and diagnosed nonfinite causes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-001712
*/
bool
extended_integer_zero_dividends_and_zero_divisors() {
  for (int denominator : {-7, 7}) {
    if (!check_directed_gmp_quotients(mpz_class(0), mpz_class(denominator),
                                      mpz_class(0), mpz_class(0))) {
      return false;
    }
  }
  const Extended_Integer zero = extended_integer(0);
  for (int numerator : {-7, 0, 7}) {
    const Extended_Integer input = extended_integer(numerator);
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                             ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION}) {
      Extended_Integer output;
      if (!special_cause(div_assign_r(output, input, zero, dir),
                         V_DIV_ZERO) ||
          input.raw_value() != numerator || zero.raw_value() != 0) {
        return false;
      }
      // A failed result's payload is deliberately not inspected.
    }
  }
  return true;
}

/*!
  \brief Check GMP quotient zero values and diagnosed nonfinite causes.
  \param sign Selected mathematical sign of the input or expected result.
  \return Reference value or control result for the selected verification
    case.
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-001712
*/
Extended_Integer
selective_integer_infinity(int sign) {
  Extended_Integer result;
  if (sign < 0) {
    assign_r(result, MINUS_INFINITY, ROUND_IGNORE);
  } else {
    assign_r(result, PLUS_INFINITY, ROUND_IGNORE);
  }
  return result;
}

/*!
  \brief Check GMP quotient zero values and diagnosed nonfinite causes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000513
  @verifies PPL-SPEC-001712
*/
bool
extended_integer_division_special_operands() {
  const Extended_Integer nan = extended_integer_nan();
  const Extended_Integer zero = extended_integer(0);
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
    for (int sign : {-1, 1}) {
      const Extended_Integer infinity = selective_integer_infinity(sign);
      for (int finite_sign : {-1, 1}) {
        const Extended_Integer finite = extended_integer(finite_sign * 7);
        Extended_Integer output;
        if (!special_infinity_result(
              output, div_assign_r(output, infinity, finite, dir),
              sign * finite_sign) ||
            !integer_result(output,
                            div_assign_r(output, finite, infinity, dir),
                            mpz_class(0))) {
          return false;
        }
        for (int other_sign : {-1, 1}) {
          const Extended_Integer other =
            selective_integer_infinity(other_sign);
          if (!special_cause(div_assign_r(output, infinity, other, dir),
                             V_INF_DIV_INF)) {
            return false;
          }
        }
      }
      Extended_Integer output;
      if (!special_cause(div_assign_r(output, infinity, zero, dir),
                         V_DIV_ZERO) ||
          !special_cause(div_assign_r(output, nan, infinity, dir), V_NAN) ||
          !special_cause(div_assign_r(output, infinity, nan, dir), V_NAN)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check directed GMP quotient aliases and large exact input values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000513
*/
bool
extended_integer_directed_quotient_aliases() {
  for (int numerator_sign : {-1, 1}) {
    for (int denominator_sign : {-1, 1}) {
      const bool negative = numerator_sign != denominator_sign;
      if (!check_directed_gmp_quotients(mpz_class(numerator_sign * 8),
                                        mpz_class(denominator_sign * 3),
                                        mpz_class(negative ? -3 : 2),
                                        mpz_class(negative ? -2 : 3), true) ||
          !check_directed_gmp_quotients(mpz_class(numerator_sign * 6),
                                        mpz_class(denominator_sign * 3),
                                        mpz_class(negative ? -2 : 2),
                                        mpz_class(negative ? -2 : 2), true)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check directed GMP quotient aliases and large exact input values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000513
*/
bool
extended_integer_large_directed_quotients() {
  mpz_class scale(1);
  scale <<= 127;
  const mpz_class positive = 3 * scale + 5;
  const mpz_class lower = scale + 1, upper = scale + 2;
  for (int numerator_sign : {-1, 1}) {
    for (int denominator_sign : {-1, 1}) {
      const bool negative = numerator_sign != denominator_sign;
      const mpz_class signed_numerator = numerator_sign * positive;
      mpz_class signed_lower(lower), signed_upper(upper);
      if (negative) {
        signed_lower = -upper;
        signed_upper = -lower;
      }
      if (!check_directed_gmp_quotients(signed_numerator,
                                        mpz_class(denominator_sign * 3),
                                        signed_lower, signed_upper)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Only requested classification fields are tested. Unrequested sign
    bits are not constrained; classification must leave the input unchanged.
  \tparam Number Scalar or control type selected for this verification
    family.
  \param value Input value inspected or supplied by this control.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
template <typename Number>
bool
check_selective_finite_classification(const Number& value, int sign) {
  const auto saved = value.raw_value();
  for (bool nan : {false, true}) {
    for (bool inf : {false, true}) {
      for (bool request_sign : {false, true}) {
        const Result result = value.classify(nan, inf, request_sign);
        if ((nan || inf) && result_class(result) != VC_NORMAL) {
          return false;
        }
        if (request_sign && result_relation(result) != (sign < 0   ? VR_LT
                                                        : sign > 0 ? VR_GT
                                                                   : VR_EQ)) {
          return false;
        }
      }
    }
  }
  return value.raw_value() == saved;
}

/*!
  \brief Check selective GMP finite and special classification requests.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
rational_selective_finite_classification() {
  return check_selective_finite_classification(extended_rational(-7, 3),
                                               -1) &&
         check_selective_finite_classification(extended_rational(0), 0) &&
         check_selective_finite_classification(extended_rational(7, 3), 1);
}

/*!
  \brief Check selective GMP finite and special classification requests.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
integer_selective_finite_classification() {
  return check_selective_finite_classification(extended_integer(-7), -1) &&
         check_selective_finite_classification(extended_integer(0), 0) &&
         check_selective_finite_classification(extended_integer(7), 1);
}

/*!
  \brief Check selective GMP finite and special classification requests.
  \tparam Number Scalar or control type selected for this verification
    family.
  \param infinity Independent infinity classification or sign.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
template <typename Number>
bool
check_selective_infinity_classification(const Number& infinity, int sign) {
  const Result saved = infinity.classify();
  for (bool nan : {false, true}) {
    for (bool inf : {false, true}) {
      for (bool request_sign : {false, true}) {
        const Result result = infinity.classify(nan, inf, request_sign);
        if (inf && result_class(result) !=
                     (sign < 0 ? VC_MINUS_INFINITY : VC_PLUS_INFINITY)) {
          return false;
        }
        if (!inf && request_sign &&
            result_relation(result) != (sign < 0 ? VR_LT : VR_GT)) {
          return false;
        }
        if (nan && result_class(result) == VC_NAN) {
          return false;
        }
      }
    }
  }
  return infinity.classify() == saved;
}

/*!
  \brief Check selective GMP finite and special classification requests.
  \tparam Number Scalar or control type selected for this verification
    family.
  \param nan Whether NaN is expected or its classification is requested.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
template <typename Number>
bool
check_selective_nan_classification(const Number& nan) {
  const Result saved = nan.classify();
  for (bool inf : {false, true}) {
    for (bool request_sign : {false, true}) {
      if (result_class(nan.classify(true, inf, request_sign)) != VC_NAN) {
        return false;
      }
    }
  }
  return result_class(saved) == VC_NAN && nan.classify() == saved;
}

/*!
  \brief Check selective GMP finite and special classification requests.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
rational_selective_special_classification() {
  return check_selective_infinity_classification(extended_infinity(-1), -1) &&
         check_selective_infinity_classification(extended_infinity(1), 1) &&
         check_selective_nan_classification(extended_nan());
}

/*!
  \brief Check selective GMP finite and special classification requests.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
integer_selective_special_classification() {
  return check_selective_infinity_classification(
           selective_integer_infinity(-1), -1) &&
         check_selective_infinity_classification(
           selective_integer_infinity(1), 1) &&
         check_selective_nan_classification(extended_integer_nan());
}

/*!
  \brief Zero is deliberately the left factor. Infinity*zero in the existing
    accumulation cases takes a different extended-arithmetic sign dispatch.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
*/
bool
rational_zero_left_add_accumulation_causes() {
  static_assert(Extended_Arithmetic_Policy::check_inf_mul_zero,
                "undefined zero/infinity products require checked policy");
  const Extended_Rational zero = extended_rational(0);
  for (int accumulator : {-3, 0, 3}) {
    for (int sign : {-1, 1}) {
      const Extended_Rational infinity = extended_infinity(sign);
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        Extended_Rational output = extended_rational(accumulator);
        const Result result = add_mul_assign_r(output, zero, infinity, dir);
        // The operation is undefined for both infinity signs. Inspect its
        // checked cause only; no failed-result payload is read or classified.
        if (result != V_INF_MUL_ZERO) {
          nout << "zero-left add accumulation: accumulator=" << accumulator
               << " infinity sign=" << sign << " direction=" << dir
               << " result=" << result << '\n';
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Zero is deliberately the left factor. Infinity*zero in the existing
    accumulation cases takes a different extended-arithmetic sign dispatch.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
*/
bool
rational_zero_left_sub_accumulation_causes() {
  static_assert(Extended_Arithmetic_Policy::check_inf_mul_zero,
                "undefined zero/infinity products require checked policy");
  const Extended_Rational zero = extended_rational(0);
  for (int accumulator : {-3, 0, 3}) {
    for (int sign : {-1, 1}) {
      const Extended_Rational infinity = extended_infinity(sign);
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        Extended_Rational output = extended_rational(accumulator);
        const Result result = sub_mul_assign_r(output, zero, infinity, dir);
        // The operation is undefined for both infinity signs. Inspect its
        // checked cause only; no failed-result payload is read or classified.
        if (result != V_INF_MUL_ZERO) {
          nout << "zero-left sub accumulation: accumulator=" << accumulator
               << " infinity sign=" << sign << " direction=" << dir
               << " result=" << result << '\n';
          return false;
        }
      }
    }
  }
  return true;
}

// The exact relation to sqrt(q) follows from nonnegative rational squares.
// Literal payloads also protect the two reported reciprocal bounds and the
// numerical behavior of the modes unaffected by the relation repair.
/*!
  @verifies PPL-SPEC-000502
*/
bool
check_rational_sqrt_literal_relation(const mpq_class& q, Rounding_Dir dir,
                                     const mpq_class& expected,
                                     Result expected_status) {
  const Extended_Rational input(q, ROUND_NOT_NEEDED);
  Extended_Rational output = extended_rational(17, 5);
  const Result status = sqrt_assign_r(output, input, dir);
  if (result_class(status) != VC_NORMAL ||
      (status & (V_OVERFLOW | V_UNREPRESENTABLE)) != 0) {
    return false;
  }
  const mpq_class value = output.raw_value();
  const mpq_class square = value * value;
  // Result relates the exact root to the computed value, not conversely.
  const Result_Relation required = square < q   ? VR_GT
                                   : square > q ? VR_LT
                                                : VR_EQ;
  const bool directed_bound = (!round_down(dir) && !round_up(dir)) ||
                              (round_down(dir) ? square <= q : square >= q);
  if (status != expected_status || value != expected || value < 0 ||
      (result_relation(status) & required) == 0 || !directed_bound ||
      input.raw_value() != q) {
    nout << "rational sqrt relation: q=" << q << " output=" << value
         << " expected=" << expected << " direction=" << dir
         << " status=" << status << " expected status=" << expected_status
         << " square relation=" << required << std::endl;
    return false;
  }
  return true;
}

/*!
  \brief Check rational root bounds and truthful strict relation outcomes.
  @verifies PPL-SPEC-000502
*/
struct Rational_Sqrt_Literal_Bounds {
  mpq_class input;
  mpq_class lower;
  mpq_class upper;
};

/*!
  \brief Check rational root bounds and truthful strict relation outcomes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
*/
bool
rational_sqrt_reciprocal_strict_exact_division() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(4);
    // 256/q is an integer, but these roots are irrational. The division
    // relation is equality, so the integer-root relation must be reversed.
    const Rational_Sqrt_Literal_Bounds cases[] = {
      {mpq_class(1, 2), mpq_class(16, 23), mpq_class(8, 11)},
      {mpq_class(1, 8), mpq_class(8, 23), mpq_class(16, 45)}};
    for (const auto& c : cases) {
      if (!check_rational_sqrt_literal_relation(
            c.input, ROUND_DOWN | ROUND_STRICT_RELATION, c.lower, V_GT) ||
          !check_rational_sqrt_literal_relation(
            c.input, ROUND_UP | ROUND_STRICT_RELATION, c.upper, V_LT)) {
        return false;
      }
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Check rational root bounds and truthful strict relation outcomes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
*/
bool
rational_sqrt_reciprocal_strict_inexact_division() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(4);
    // 256/q is not an integer. Its strict division result has precedence;
    // composing same-direction rounding preserves strictness before
    // inversion.
    const Rational_Sqrt_Literal_Bounds cases[] = {
      {mpq_class(3, 5), mpq_class(16, 21), mpq_class(4, 5)},
      {mpq_class(5, 7), mpq_class(16, 19), mpq_class(8, 9)}};
    for (const auto& c : cases) {
      if (!check_rational_sqrt_literal_relation(
            c.input, ROUND_DOWN | ROUND_STRICT_RELATION, c.lower, V_GT) ||
          !check_rational_sqrt_literal_relation(
            c.input, ROUND_UP | ROUND_STRICT_RELATION, c.upper, V_LT)) {
        return false;
      }
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Check rational root bounds and truthful strict relation outcomes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
*/
bool
rational_sqrt_reciprocal_nonstrict_exact_division() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(4);
    const Rational_Sqrt_Literal_Bounds cases[] = {
      {mpq_class(1, 2), mpq_class(16, 23), mpq_class(8, 11)},
      {mpq_class(1, 8), mpq_class(8, 23), mpq_class(16, 45)}};
    for (const auto& c : cases) {
      if (!check_rational_sqrt_literal_relation(c.input, ROUND_DOWN, c.lower,
                                                V_GE) ||
          !check_rational_sqrt_literal_relation(c.input, ROUND_UP, c.upper,
                                                V_LE)) {
        return false;
      }
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Check rational root bounds and truthful strict relation outcomes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
*/
bool
rational_sqrt_reciprocal_nonstrict_inexact_division() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(4);
    const Rational_Sqrt_Literal_Bounds cases[] = {
      {mpq_class(3, 5), mpq_class(16, 21), mpq_class(4, 5)},
      {mpq_class(5, 7), mpq_class(16, 19), mpq_class(8, 9)}};
    for (const auto& c : cases) {
      if (!check_rational_sqrt_literal_relation(c.input, ROUND_DOWN, c.lower,
                                                V_GE) ||
          !check_rational_sqrt_literal_relation(c.input, ROUND_UP, c.upper,
                                                V_LE)) {
        return false;
      }
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Check rational root bounds and truthful strict relation outcomes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
*/
bool
rational_sqrt_reciprocal_exact_relation_controls() {
  const unsigned saved = irrational_precision();
  for (unsigned precision : {1U, 4U, 12U}) {
    const Scoped_Irrational_Precision scope(precision);
    // For each row, 2^precision divided by its exact root is an integer.
    // No zero-precision or inexact ROUND_NOT_NEEDED request is made.
    const std::pair<mpq_class, mpq_class> cases[] = {
      {mpq_class(1, 4), mpq_class(1, 2)},
      {mpq_class(1, 9), mpq_class(1, 3)},
      {mpq_class(4, 9), mpq_class(2, 3)},
      {mpq_class(1), mpq_class(1)}};
    for (const auto& c : cases) {
      for (Rounding_Dir dir :
           {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
            ROUND_UP | ROUND_STRICT_RELATION}) {
        const Result expected = round_strict_relation(dir) ? V_EQ
                                : round_down(dir)          ? V_GE
                                                           : V_LE;
        if (!check_rational_sqrt_literal_relation(c.first, dir, c.second,
                                                  expected)) {
          return false;
        }
      }
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Check rational root bounds and truthful strict relation outcomes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
*/
bool
rational_sqrt_zero_relation_controls() {
  const unsigned saved = irrational_precision();
  for (unsigned precision : {1U, 4U, 12U}) {
    const Scoped_Irrational_Precision scope(precision);
    for (Rounding_Dir dir :
         {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
          ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE}) {
      if (!check_rational_sqrt_literal_relation(mpq_class(0), dir,
                                                mpq_class(0), V_EQ)) {
        return false;
      }
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Check rational root bounds and truthful strict relation outcomes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000502
*/
bool
rational_sqrt_direct_relation_controls() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(4);
    const Rational_Sqrt_Literal_Bounds cases[] = {
      {mpq_class(2), mpq_class(11, 8), mpq_class(23, 16)},
      {mpq_class(7, 3), mpq_class(3, 2), mpq_class(25, 16)},
      {mpq_class(17, 16), mpq_class(1), mpq_class(17, 16)},
      {mpq_class(9, 4), mpq_class(3, 2), mpq_class(3, 2)}};
    for (const auto& c : cases) {
      for (Rounding_Dir dir :
           {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
            ROUND_UP | ROUND_STRICT_RELATION}) {
        const bool down = round_down(dir);
        const mpq_class& value = down ? c.lower : c.upper;
        const bool exact = value * value == c.input;
        const Result expected = !round_strict_relation(dir)
                                  ? (down ? V_GE : V_LE)
                                : exact ? V_EQ
                                        : (down ? V_GT : V_LT);
        if (!check_rational_sqrt_literal_relation(c.input, dir, value,
                                                  expected)) {
          return false;
        }
      }
    }
  }
  return irrational_precision() == saved;
}

/*! @verifies PPL-SPEC-000502 */
bool
rational_sqrt_ignore_relation_controls() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(4);
    // ROUND_IGNORE combines upward integer division with downward integer
    // square root. The nonstrict ignored-direction contract returns V_LGE;
    // the literal payloads remain independently checked.
    const std::pair<mpq_class, mpq_class> cases[] = {
      {mpq_class(1, 2), mpq_class(8, 11)},
      {mpq_class(3, 5), mpq_class(4, 5)},
      {mpq_class(1, 4), mpq_class(1, 2)},
      {mpq_class(1), mpq_class(1)},
      {mpq_class(9, 4), mpq_class(3, 2)}};
    for (const auto& c : cases) {
      if (!check_rational_sqrt_literal_relation(c.first, ROUND_IGNORE,
                                                c.second, V_LGE)) {
        return false;
      }
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Restore both the caller's rounding mode and exception flags after
    each lane.
  @verifies PPL-SPEC-000484
  @verifies PPL-SPEC-000501
  @verifies PPL-SPEC-000505
  @verifies PPL-SPEC-001712
*/
struct Scalar_Environment {
  std::fenv_t saved;
  const bool valid;

  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP
  /*!
    \brief Preserve caller floating state and build exact native arithmetic
      controls.
    @verifies PPL-SPEC-000484
    @verifies PPL-SPEC-000501
    @verifies PPL-SPEC-000505
    @verifies PPL-SPEC-001712
  */
  Scalar_Environment()
    : valid(std::fegetenv(&saved) == 0) {
  }

  /*!
    \brief Preserve caller floating state and build exact native arithmetic
      controls.
    @verifies PPL-SPEC-000484
    @verifies PPL-SPEC-000501
    @verifies PPL-SPEC-000505
    @verifies PPL-SPEC-001712
  */
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP ~Scalar_Environment() {
    if (valid) {
      std::fesetenv(&saved);
    }
  }
};

/*!
  \brief Preserve caller floating state and build exact native arithmetic
    controls.
  \param exponent Exponent of the exact power of two.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000484
  @verifies PPL-SPEC-000501
  @verifies PPL-SPEC-000505
  @verifies PPL-SPEC-001712
*/
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP mpq_class
scalar_dyadic(int exponent) {
  mpq_class value(1);
  if (exponent >= 0) {
    value.get_num() <<= static_cast<unsigned>(exponent);
  } else {
    value.get_den() <<= static_cast<unsigned>(-exponent);
  }
  value.canonicalize();
  return value;
}

/*!
  \brief Preserve caller floating state and build exact native arithmetic
    controls.
  \return Reference value or control result for the selected verification
    case.
  @verifies PPL-SPEC-000484
  @verifies PPL-SPEC-000501
  @verifies PPL-SPEC-000505
  @verifies PPL-SPEC-001712
*/
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP std::vector<Rounding_Dir>
scalar_directions() {
  return {
    ROUND_IGNORE,
#if PPL_CAN_CONTROL_FPU
    ROUND_DOWN,
    ROUND_UP,
    ROUND_DOWN | ROUND_STRICT_RELATION,
    ROUND_UP | ROUND_STRICT_RELATION,
#endif // PPL_CAN_CONTROL_FPU
  };
}

/*!
  \brief Compare finite native numerical results with exact rational
    expectations.
  \tparam T Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \param value Input value inspected or supplied by this control.
  \param status Observed numerical result/status code.
  \param exact Exact rational or integer reference value.
  \param dir Rounding request passed to the numerical operation.
  \param literal Exact literal value used to construct this control.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000484
  @verifies PPL-SPEC-000501
  @verifies PPL-SPEC-000505
*/
template <typename T, typename Policy>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
scalar_finite_result(const Checked_Number<T, Policy>& value, Result status,
                     const mpq_class& exact, Rounding_Dir dir,
                     const mpq_class* literal = nullptr) {
  if (result_class(status) != VC_NORMAL ||
      (status & (V_UNREPRESENTABLE | V_OVERFLOW)) != 0) {
    return false;
  }
  const T payload = value.raw_value();
  if (!std::isfinite(payload)) {
    return false;
  }
  const mpq_class actual = exact_value(payload);
  const int comparison = cmp(exact, actual);
  const Result_Relation truth = comparison < 0   ? VR_LT
                                : comparison > 0 ? VR_GT
                                                 : VR_EQ;
  bool ok = (result_relation(status) & truth) == truth &&
            (!round_down(dir) || actual <= exact) &&
            (!round_up(dir) || actual >= exact) &&
            (!literal || actual == *literal);
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
  if (round_strict_relation(dir)) {
    ok &= result_relation(status) == truth;
  }
#endif // PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
  if (!ok) {
    nout << "scalar result " << status << " actual " << actual << " exact "
         << exact << " direction " << dir << '\n';
  }
  return ok;
}

/*!
  \brief Policy enabling explicit native arithmetic fault-cause checks.
  \tparam T Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-001712
*/
template <typename T>
struct Scalar_Special_Policy : Arithmetic_Policy<T, true, true> {
  static constexpr bool check_inf_mod = true;
};

/*!
  \brief Check native arithmetic against exact finite models and explicit
    special causes.
  \tparam T Scalar or control type selected for this verification family.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
  @verifies PPL-SPEC-000501
  @verifies PPL-SPEC-000505
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-001712
*/
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
scalar_arithmetic_family(unsigned family) {
  using Number = Checked_Number<T, Arithmetic_Policy<T, true, true>>;
  if (std::numeric_limits<T>::radix != 2) {
    return true;
  }
  Scalar_Environment environment;
  if (!environment.valid) {
    return false;
  }
  const int digits = std::numeric_limits<T>::digits;
  const auto directions = scalar_directions();
  Number out;
  if (family == 0 || family == 1) {
    const int exponent = family == 0 ? -digits : 1 - digits;
    const T step = std::ldexp(T(1), exponent);
    const mpq_class rational_step = scalar_dyadic(exponent);
    if (exact_value(step) != rational_step) {
      return false;
    }
    for (int sign : {-1, 1}) {
      const T left = family == 0 ? T(sign) : T(sign) * (T(1) + step);
      const T right = family == 0 ? step : T(1) + step;
      mpq_class exact = mpq_class(sign) * (1 + rational_step);
      if (family == 1) {
        exact *= 1 + rational_step;
      }
      mpq_class low(1), high = 1 + 2 * rational_step;
      if (family == 1) {
        low += 2 * rational_step;
        high += rational_step;
      }
      for (Rounding_Dir dir : directions) {
#if PPL_CAN_CONTROL_FPU
        const auto saved = fpu_get_rounding_direction();
#endif // PPL_CAN_CONTROL_FPU
        const Result status =
          family == 0 ? add_assign_r(out, left, T(sign) * right, dir)
                      : mul_assign_r(out, left, right, dir);
#if PPL_CAN_CONTROL_FPU
        if (fpu_get_rounding_direction() != saved) {
          return false;
        }
#endif // PPL_CAN_CONTROL_FPU
        mpq_class bound;
        const mpq_class* required = nullptr;
        if (round_down(dir) || round_up(dir)) {
          bound = round_down(dir) ? low : high;
          if (sign < 0) {
            bound = -(round_down(dir) ? high : low);
          }
          required = &bound;
        }
        if (!scalar_finite_result(out, status, exact, dir, required)) {
          return false;
        }
        if (family == 0) {
          // Subtraction exercises the same tie with a distinct public
          // dispatch.
          const Result difference =
            sub_assign_r(out, left, -T(sign) * right, dir);
          if (!scalar_finite_result(out, difference, exact, dir, required)) {
            return false;
          }
        }
      }
    }
    if (family == 0) {
      const mpq_class zero(0), two(2);
      if (!scalar_finite_result(
            out, sub_assign_r(out, T(1.5), T(1.5), ROUND_NOT_NEEDED), zero,
            ROUND_NOT_NEEDED, &zero) ||
          !scalar_finite_result(
            out, add_assign_r(out, T(1), T(1), ROUND_NOT_NEEDED), two,
            ROUND_NOT_NEEDED, &two)) {
        return false;
      }
    }
  } else if (family == 2) {
    if (std::numeric_limits<T>::has_denorm != std::denorm_present) {
      return true;
    }
    const T minimum = std::numeric_limits<T>::denorm_min();
    const mpq_class m =
      scalar_dyadic(std::numeric_limits<T>::min_exponent - digits);
    const T three = std::ldexp(minimum, 1) + minimum;
    if (exact_value(minimum) != m || exact_value(three) != 3 * m) {
      return false;
    }
    for (int sign : {-1, 1}) {
      const mpq_class exact = mpq_class(sign) * 3 * m / 2;
      for (Rounding_Dir dir : directions) {
#if PPL_CAN_CONTROL_FPU
        const auto saved = fpu_get_rounding_direction();
#endif // PPL_CAN_CONTROL_FPU
        const Result status = div_assign_r(out, T(sign) * three, T(2), dir);
#if PPL_CAN_CONTROL_FPU
        if (fpu_get_rounding_direction() != saved) {
          return false;
        }
#endif // PPL_CAN_CONTROL_FPU
        mpq_class bound;
        const mpq_class* required = nullptr;
        if (round_down(dir) || round_up(dir)) {
          bound = m;
          if ((sign > 0 && round_up(dir)) || (sign < 0 && round_down(dir))) {
            bound *= 2;
          }
          if (sign < 0) {
            bound = -bound;
          }
          required = &bound;
        }
        if (!scalar_finite_result(out, status, exact, dir, required)) {
          return false;
        }
      }
    }
  } else if (family == 3) {
    for (int q : {1, 2, 4, 9}) {
      for (Rounding_Dir dir : directions) {
#if PPL_CAN_CONTROL_FPU
        const auto saved = fpu_get_rounding_direction();
#endif // PPL_CAN_CONTROL_FPU
        const Result status = sqrt_assign_r(out, T(q), dir);
#if PPL_CAN_CONTROL_FPU
        if (fpu_get_rounding_direction() != saved) {
          return false;
        }
#endif // PPL_CAN_CONTROL_FPU
        if (result_class(status) != VC_NORMAL ||
            (status & (V_UNREPRESENTABLE | V_OVERFLOW)) != 0) {
          return false;
        }
        const T payload = out.raw_value();
        if (!std::isfinite(payload) || payload <= 0) {
          return false;
        }
        const mpq_class root = exact_value(payload);
        const int comparison = cmp(mpq_class(q), mpq_class(root * root));
        const Result_Relation truth = comparison < 0   ? VR_LT
                                      : comparison > 0 ? VR_GT
                                                       : VR_EQ;
        if ((result_relation(status) & truth) != truth ||
            (round_down(dir) && comparison < 0) ||
            (round_up(dir) && comparison > 0)) {
          return false;
        }
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
        if (round_strict_relation(dir) && result_relation(status) != truth) {
          return false;
        }
#endif // PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
        if (q != 2 && root != (q == 1 ? 1 : q == 4 ? 2 : 3)) {
          return false;
        }
      }
      if (q != 2) {
        const mpq_class root(q == 1 ? 1 : q == 4 ? 2 : 3);
        if (!scalar_finite_result(out,
                                  sqrt_assign_r(out, T(q), ROUND_NOT_NEEDED),
                                  root, ROUND_NOT_NEEDED, &root)) {
          return false;
        }
      }
    }
  } else if (family == 4) {
    // These powers remain finite in every supported binary native format.
    for (unsigned exponent : {0U, 1U, 7U, 20U}) {
      const mpq_class factor = scalar_dyadic(static_cast<int>(exponent));
      for (int sign : {-1, 1}) {
        const T input = T(sign) * T(1.25);
        const mpq_class product = mpq_class(sign) * mpq_class(5, 4) * factor;
        const mpq_class quotient = mpq_class(sign) * mpq_class(5, 4) / factor;
        for (Rounding_Dir dir : directions) {
          if (!scalar_finite_result(
                out, mul_2exp_assign_r(out, input, exponent, dir), product,
                dir, &product) ||
              !scalar_finite_result(
                out, div_2exp_assign_r(out, input, exponent, dir), quotient,
                dir, &quotient)) {
            return false;
          }
          Number history;
          const Result first =
            mul_2exp_assign_r(history, input, exponent, dir);
          if (!scalar_finite_result(history, first, product, dir, &product)) {
            return false;
          }
          const mpq_class original = mpq_class(sign) * mpq_class(5, 4);
          if (!scalar_finite_result(
                history, div_2exp_assign_r(history, history, exponent, dir),
                original, dir, &original)) {
            return false;
          }
        }
      }
    }
  } else if (family == 6) {
    using Special = Checked_Number<T, Scalar_Special_Policy<T>>;
    Special x, y, result;
    const T infinity = std::numeric_limits<T>::infinity();
    for (Rounding_Dir dir : directions) {
      for (int sign : {-1, 1}) {
        x.raw_value() = T(sign) * infinity;
        y.raw_value() = -T(sign) * infinity;
        if (!special_cause(add_assign_r(result, x, y, dir), V_INF_ADD_INF) ||
            !special_cause(sub_assign_r(result, x, x, dir), V_INF_SUB_INF) ||
            !special_cause(mul_assign_r(result, T(0), x, dir),
                           V_INF_MUL_ZERO) ||
            !special_cause(div_assign_r(result, x, y, dir), V_INF_DIV_INF) ||
            !special_cause(div_assign_r(result, T(sign), T(0), dir),
                           V_DIV_ZERO) ||
            !special_cause(rem_assign_r(result, x, T(2), dir), V_INF_MOD)) {
          return false;
        }
        const Result sum = add_assign_r(result, x, x, dir);
        const Result_Class expected =
          sign > 0 ? VC_PLUS_INFINITY : VC_MINUS_INFINITY;
        // Native floating arithmetic may return lazy class information.
        // Its successful payload must still be the literal signed infinity.
        if ((result_class(sum) != VC_NORMAL &&
             result_class(sum) != expected) ||
            (sum & (V_UNREPRESENTABLE | V_OVERFLOW)) != 0 ||
            result_class(result.classify(true, true, true)) != expected ||
            !std::isinf(result.raw_value()) ||
            std::signbit(result.raw_value()) != (sign < 0)) {
          nout << "same-sign infinity sum: digits=" << digits
               << " sign=" << sign << " direction=" << dir
               << " result=" << sum << " expected class=" << expected << '\n';
          return false;
        }
        const mpq_class one(sign), finite(sign * 3);
        if (!scalar_finite_result(
              result, div_assign_r(result, T(sign * 3), T(3), dir), one, dir,
              &one) ||
            !scalar_finite_result(result,
                                  rem_assign_r(result, T(sign * 3), x, dir),
                                  finite, dir, &finite)) {
          return false;
        }
      }
      x.raw_value() = std::numeric_limits<T>::quiet_NaN();
      if (!special_cause(add_assign_r(result, x, T(1), dir), V_NAN)) {
        return false;
      }
    }
  } else if (family == 7) {
    for (T input : {T(0), -T(0), T(1.5), T(-1.5)}) {
      const mpq_class exact = exact_value(input);
      mpz_class floor_value, ceil_value, trunc_value;
      mpz_fdiv_q(floor_value.get_mpz_t(), exact.get_num().get_mpz_t(),
                 exact.get_den().get_mpz_t());
      mpz_cdiv_q(ceil_value.get_mpz_t(), exact.get_num().get_mpz_t(),
                 exact.get_den().get_mpz_t());
      mpz_tdiv_q(trunc_value.get_mpz_t(), exact.get_num().get_mpz_t(),
                 exact.get_den().get_mpz_t());
      for (Rounding_Dir dir : directions) {
        const mpq_class floor_q(floor_value), ceil_q(ceil_value),
          trunc_q(trunc_value);
        const mpq_class negative(-exact);
        mpq_class absolute(exact);
        if (absolute < 0) {
          absolute = -absolute;
        }
        if (!scalar_finite_result(out, floor_assign_r(out, input, dir),
                                  floor_q, dir, &floor_q) ||
            !scalar_finite_result(out, ceil_assign_r(out, input, dir), ceil_q,
                                  dir, &ceil_q) ||
            !scalar_finite_result(out, trunc_assign_r(out, input, dir),
                                  trunc_q, dir, &trunc_q) ||
            !scalar_finite_result(out, neg_assign_r(out, input, dir),
                                  negative, dir, &negative) ||
            (input == 0 &&
             std::signbit(out.raw_value()) == std::signbit(input)) ||
            !scalar_finite_result(out, abs_assign_r(out, input, dir),
                                  absolute, dir, &absolute) ||
            (input == 0 && std::signbit(out.raw_value()))) {
          return false;
        }
        Number history;
        const Result first = neg_assign_r(history, input, dir);
        if (!scalar_finite_result(history, first, negative, dir, &negative) ||
            !scalar_finite_result(history,
                                  neg_assign_r(history, history, dir), exact,
                                  dir, &exact)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check native floating narrowing at independently known precision
    seams.
  \tparam Source Scalar or control type selected for this verification
    family.
  \tparam Destination Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename Source, typename Destination>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
scalar_narrowing_pair() {
  if (std::numeric_limits<Source>::radix != 2 ||
      std::numeric_limits<Destination>::radix != 2 ||
      std::numeric_limits<Source>::digits <=
        std::numeric_limits<Destination>::digits) {
    return true;
  }
  Scalar_Environment environment;
  if (!environment.valid) {
    return false;
  }
  using Input = Checked_Number<Source, Arithmetic_Policy<Source, true, true>>;
  using Output =
    Checked_Number<Destination, Arithmetic_Policy<Destination, true, true>>;
  const int precision = std::numeric_limits<Destination>::digits;
  const mpq_class half_step = scalar_dyadic(-precision);
  const Source half = std::ldexp(Source(1), -precision);
  for (int sign : {-1, 1}) {
    for (bool halfway : {false, true}) {
      Input input;
      input.raw_value() =
        Source(sign) * (Source(1) + (halfway ? half : Source(0)));
      const mpq_class exact =
        mpq_class(sign) * (1 + (halfway ? half_step : mpq_class(0)));
      if (exact_value(input.raw_value()) != exact) {
        return false;
      }
      for (Rounding_Dir dir : scalar_directions()) {
        Output out;
#if PPL_CAN_CONTROL_FPU
        const auto saved = fpu_get_rounding_direction();
#endif // PPL_CAN_CONTROL_FPU
        const Result status = assign_r(out, input, dir);
#if PPL_CAN_CONTROL_FPU
        if (fpu_get_rounding_direction() != saved) {
          return false;
        }
#endif // PPL_CAN_CONTROL_FPU
        mpq_class bound;
        const mpq_class* required = nullptr;
        if (!halfway || round_down(dir) || round_up(dir)) {
          const mpq_class low(1), high(1 + 2 * half_step);
          bound = mpq_class(sign);
          if (halfway) {
            bound = round_down(dir) ? low : high;
            if (sign < 0) {
              bound = -(round_down(dir) ? high : low);
            }
          }
          required = &bound;
        }
        if (!scalar_finite_result(out, status, exact, dir, required)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Run independent native arithmetic families for configured formats.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
  @verifies PPL-SPEC-000501
  @verifies PPL-SPEC-000505
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
  @verifies PPL-SPEC-001712
*/
bool
scalar_supported_family(PPL_TEST_UNUSED_WITHOUT_NATIVE_FP unsigned family) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok &= scalar_arithmetic_family<float>(family);
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok &= scalar_arithmetic_family<double>(family);
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok &= scalar_arithmetic_family<long double>(family);
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check native addition and subtraction at exact cancellation and tie
    cells.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000484
*/
bool
direct_scalar_add_sub_tie_and_cancellation() {
  return scalar_supported_family(0);
}

/*!
  \brief Check native products near one against exact rational values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000484
*/
bool
direct_scalar_product_near_one() {
  return scalar_supported_family(1);
}

/*!
  \brief Check native division at the subnormal half-way cell.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
bool
division_at_subnormal_halfway() {
  return scalar_supported_family(2);
}

/*!
  \brief Check native root brackets against exact squared inequalities.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000501
*/
bool
direct_native_square_root_brackets() {
  return scalar_supported_family(3);
}

/*!
  \brief Check finite native binary scaling at exact boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000505
*/
bool
finite_power_of_two_scaling_boundaries() {
  return scalar_supported_family(4);
}

/*!
  \brief Check native narrowing at exact half-way precision cells.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
bool
supported_native_narrowing_halfway() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE
  ok &= scalar_narrowing_pair<double, float>();
#endif // PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_LONG_DOUBLE
  ok &= scalar_narrowing_pair<long double, float>();
#endif // PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_LONG_DOUBLE
#if PPL_SUPPORTED_DOUBLE && PPL_SUPPORTED_LONG_DOUBLE
  ok &= scalar_narrowing_pair<long double, double>();
#endif // PPL_SUPPORTED_DOUBLE && PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check enabled native arithmetic causes and defined infinity results.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
bool
direct_scalar_nonfinite_causes() {
  return scalar_supported_family(6);
}

/*!
  \brief Check native unary signed-zero and rounding histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000325
  @verifies PPL-SPEC-000326
*/
bool
signed_zero_rounding_and_unary_histories() {
  return scalar_supported_family(7);
}

/*!
  \brief Check exact finite integrality across native and GMP integer
    carriers.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
template <typename T>
bool
finite_native_integer_integrality() {
  using Number = Checked_Number<T, Debug_WRD_Extended_Number_Policy>;
  for (int literal : {-3, 0, 5}) {
    const Number value(literal, ROUND_NOT_NEEDED);
    if (!is_integer(value) || is_not_a_number(value) ||
        infinity_sign(value) != 0 || value.raw_value() != literal) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check exact finite integrality across native and GMP integer
    carriers.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
bool
checked_native_finite_integer_classification() {
  return finite_native_integer_integrality<signed char>() &&
         finite_native_integer_integrality<short>() &&
         finite_native_integer_integrality<int>() &&
         finite_native_integer_integrality<long long>();
}

/*!
  \brief Check exact finite integrality across native and GMP integer
    carriers.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
bool
checked_gmp_finite_integer_classification() {
  using Number = Checked_Number<mpz_class, Debug_WRD_Extended_Number_Policy>;
  mpz_class magnitude = 1;
  magnitude <<= 4096;
  magnitude += 3;
  for (int sign : {-1, 0, 1}) {
    const mpz_class literal = sign * magnitude;
    const Number value(literal, ROUND_NOT_NEEDED);
    if (!is_integer(value) || is_not_a_number(value) ||
        infinity_sign(value) != 0 || value.raw_value() != literal) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check NaN integrality rejection and finite classification recovery.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
template <typename T>
bool
policy_nan_is_not_integer() {
  using Number = Checked_Number<T, Debug_WRD_Extended_Number_Policy>;
  Number value(0, ROUND_NOT_NEEDED);
  // Use the policy-aware assignment and inspect only the resulting class:
  // a NaN's payload is never passed to native or GMP numerical operations.
  if (result_class(assign_r(value, NOT_A_NUMBER, ROUND_IGNORE)) != VC_NAN ||
      !is_not_a_number(value) || is_integer(value)) {
    return false;
  }
  // Restoring a finite value must restore the ordinary integrality query.
  const Result restored = assign_r(value, -3, ROUND_NOT_NEEDED);
  return finite_exact_payload_result(restored) && is_integer(value) &&
         !is_not_a_number(value) && value.raw_value() == -3;
}

/*!
  \brief Check NaN integrality rejection and finite classification recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
bool
checked_integer_nan_classification_and_restore() {
  return policy_nan_is_not_integer<signed char>() &&
         policy_nan_is_not_integer<short>() &&
         policy_nan_is_not_integer<int>() &&
         policy_nan_is_not_integer<long long>() &&
         policy_nan_is_not_integer<mpz_class>();
}

/*!
  \brief Check exact GMP absolute values for zero, signs and large
    magnitudes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000511
*/
bool
extended_integer_absolute_zero_and_signs() {
  for (int literal : {-7, 0, 7}) {
    const Extended_Integer source(literal, ROUND_NOT_NEEDED);
    const mpz_class expected(literal < 0 ? -literal : literal);
    for (Rounding_Dir dir :
         {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED}) {
      Extended_Integer out(-19, ROUND_NOT_NEEDED);
      if (!integer_result(out, abs_assign_r(out, source, dir), expected) ||
          source.raw_value() != literal) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check exact GMP absolute values for zero, signs and large
    magnitudes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000511
*/
bool
extended_integer_absolute_multiple_limbs() {
  mpz_class magnitude = 1;
  magnitude <<= 4096;
  magnitude += 3;
  for (int sign : {-1, 1}) {
    const mpz_class literal = sign * magnitude;
    const Extended_Integer source(literal, ROUND_NOT_NEEDED);
    Extended_Integer out(0, ROUND_NOT_NEEDED);
    if (!integer_result(out, abs_assign_r(out, source, ROUND_NOT_NEEDED),
                        magnitude) ||
        source.raw_value() != literal) {
      return false;
    }
    // Distinct destination storage can be changed without touching its donor.
    if (!integer_result(out, assign_r(out, 17, ROUND_NOT_NEEDED),
                        mpz_class(17)) ||
        source.raw_value() != literal) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Exercise constructor result handling through real number objects.
    These policies deliberately require callers to supply a rounding
    direction.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-000551
*/
template <typename Raw, typename Policy>
bool
policy_literal_rounding_contracts() {
  using Number = Checked_Number<Raw, Policy>;
  for (int numerator : {-7, 0, 7}) {
    for (unsigned denominator : {2U, 3U, 5U}) {
      mpq_class expected(numerator, denominator);
      expected.canonicalize();
      const std::string literal =
        std::to_string(numerator) + "/" + std::to_string(denominator);
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
        Number actual(literal.c_str(), dir);
        if constexpr (std::is_same<Raw, mpq_class>::value) {
          if (actual.raw_value() != expected) {
            return false;
          }
        } else {
          mpz_class rounded;
          if (dir == ROUND_DOWN) {
            mpz_fdiv_q(rounded.get_mpz_t(), expected.get_num_mpz_t(),
                       expected.get_den_mpz_t());
          } else {
            mpz_cdiv_q(rounded.get_mpz_t(), expected.get_num_mpz_t(),
                       expected.get_den_mpz_t());
          }
          if (actual.raw_value() != rounded) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check special scalar construction and destination result handlers.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000551
*/
template <typename Raw, typename Policy>
bool
policy_nonfinite_constructor_contracts() {
  using Number = Checked_Number<Raw, Policy>;
  const Number positive(PLUS_INFINITY, ROUND_IGNORE);
  const Number negative(MINUS_INFINITY, ROUND_IGNORE);
  if (!is_plus_infinity(positive) || !is_minus_infinity(negative) ||
      is_not_a_number(positive) || is_not_a_number(negative)) {
    return false;
  }
  bool rejected_nan = false;
  try {
    const Number invalid(NOT_A_NUMBER, ROUND_IGNORE);
    (void)invalid;
  } catch (const std::domain_error&) {
    rejected_nan = true;
  }
  if (!rejected_nan) {
    return false;
  }
  for (const char* literal :
       {"not_numeric", "+", ".", "1/", "0x", "1/0", "0/0", "NaN"}) {
    bool rejected = false;
    try {
      const Number invalid(literal, ROUND_UP);
      (void)invalid;
    } catch (const std::domain_error&) {
      rejected = true;
    }
    if (!rejected) {
      return false;
    }
  }
  return is_plus_infinity(positive) && is_minus_infinity(negative);
}

/*!
  \brief Check cross-policy finite and special construction histories.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000551
*/
template <typename Raw, typename Policy>
bool
policy_cross_constructor_histories() {
  using Number = Checked_Number<Raw, Policy>;
  using Donor = Checked_Number<Raw, Extended_Number_Policy>;
  Donor donor(Raw(-17), ROUND_NOT_NEEDED);
  Number snapshot(donor, ROUND_NOT_NEEDED);
  if (snapshot.raw_value() != -17) {
    return false;
  }
  if (assign_r(donor, Raw(23), ROUND_NOT_NEEDED) != V_EQ ||
      donor.raw_value() != 23 || snapshot.raw_value() != -17) {
    return false;
  }
  if (result_class(assign_r(donor, PLUS_INFINITY, ROUND_IGNORE)) !=
      VC_PLUS_INFINITY) {
    return false;
  }
  const Number infinity(donor, ROUND_IGNORE);
  if (!is_plus_infinity(infinity) || !is_plus_infinity(donor)) {
    return false;
  }
  const Result special = assign_r(donor, NOT_A_NUMBER, ROUND_IGNORE);
  if (result_class(special) != VC_NAN || !is_not_a_number(donor)) {
    return false;
  }
  bool rejected = false;
  try {
    const Number invalid(donor, ROUND_IGNORE);
    (void)invalid;
  } catch (const std::domain_error&) {
    rejected = true;
  }
  return rejected && is_not_a_number(donor) && is_plus_infinity(infinity) &&
         snapshot.raw_value() == -17;
}

/*!
  \brief Check explicit result handling and finite destination restoration.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000554
*/
template <typename Raw, typename Policy>
bool
policy_explicit_result_restoration() {
  using Number = Checked_Number<Raw, Policy>;
  Number actual(Raw(17), ROUND_NOT_NEEDED);
  // Result-returning assignment reports the cause to its caller instead of
  // invoking the constructor's policy handler.
  const Result result = assign_r(actual, NOT_A_NUMBER, ROUND_IGNORE);
  if (result_class(result) != VC_NAN || !is_not_a_number(actual)) {
    return false;
  }
  if (assign_r(actual, Raw(-19), ROUND_NOT_NEEDED) != V_EQ ||
      actual.raw_value() != -19 || is_not_a_number(actual)) {
    return false;
  }
  const Result infinity = assign_r(actual, MINUS_INFINITY, ROUND_IGNORE);
  if (result_class(infinity) != VC_MINUS_INFINITY ||
      !is_minus_infinity(actual)) {
    return false;
  }
  return assign_r(actual, Raw(23), ROUND_NOT_NEEDED) == V_EQ &&
         actual.raw_value() == 23 && !is_minus_infinity(actual);
}

/*!
  \brief Check production finite literal construction and policy defaults.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-000551
*/
bool
production_rational_literal_construction() {
  return policy_literal_rounding_contracts<mpq_class,
                                           WRD_Extended_Number_Policy>();
}

/*!
  \brief Check production finite literal construction and policy defaults.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-000551
*/
bool
production_integer_literal_construction() {
  return policy_literal_rounding_contracts<mpz_class,
                                           WRD_Extended_Number_Policy>();
}

/*!
  \brief Check production special construction and result handling.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000551
*/
bool
production_rational_nonfinite_construction() {
  return policy_nonfinite_constructor_contracts<mpq_class,
                                                WRD_Extended_Number_Policy>();
}

/*!
  \brief Check production special construction and result handling.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000551
*/
bool
production_integer_nonfinite_construction() {
  return policy_nonfinite_constructor_contracts<mpz_class,
                                                WRD_Extended_Number_Policy>();
}

/*!
  \brief Check production cross-policy construction histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000551
*/
bool
production_rational_cross_policy_construction() {
  return policy_cross_constructor_histories<mpq_class,
                                            WRD_Extended_Number_Policy>();
}

/*!
  \brief Check production cross-policy construction histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000551
*/
bool
production_integer_cross_policy_construction() {
  return policy_cross_constructor_histories<mpz_class,
                                            WRD_Extended_Number_Policy>();
}

/*!
  \brief Check production result handling and finite restoration.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000554
*/
bool
production_explicit_result_restoration() {
  return policy_explicit_result_restoration<mpq_class,
                                            WRD_Extended_Number_Policy>() &&
         policy_explicit_result_restoration<mpz_class,
                                            WRD_Extended_Number_Policy>();
}

/*!
  \brief Check debug finite literal construction and policy defaults.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-000551
*/
bool
debug_rational_literal_construction() {
  return policy_literal_rounding_contracts<
    mpq_class, Debug_WRD_Extended_Number_Policy>();
}

/*!
  \brief Check debug finite literal construction and policy defaults.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-000551
*/
bool
debug_integer_literal_construction() {
  return policy_literal_rounding_contracts<
    mpz_class, Debug_WRD_Extended_Number_Policy>();
}

/*!
  \brief Check debug special construction and result handling.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000551
*/
bool
debug_rational_nonfinite_construction() {
  return policy_nonfinite_constructor_contracts<
    mpq_class, Debug_WRD_Extended_Number_Policy>();
}

/*!
  \brief Check debug special construction and result handling.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000551
*/
bool
debug_integer_nonfinite_construction() {
  return policy_nonfinite_constructor_contracts<
    mpz_class, Debug_WRD_Extended_Number_Policy>();
}

/*!
  \brief Check debug cross-policy construction histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000551
*/
bool
debug_rational_cross_policy_construction() {
  return policy_cross_constructor_histories<
    mpq_class, Debug_WRD_Extended_Number_Policy>();
}

/*!
  \brief Check debug cross-policy construction histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000551
*/
bool
debug_integer_cross_policy_construction() {
  return policy_cross_constructor_histories<
    mpz_class, Debug_WRD_Extended_Number_Policy>();
}

/*!
  \brief Check debug result handling and finite restoration.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000554
*/
bool
debug_explicit_result_restoration() {
  return policy_explicit_result_restoration<
           mpq_class, Debug_WRD_Extended_Number_Policy>() &&
         policy_explicit_result_restoration<
           mpz_class, Debug_WRD_Extended_Number_Policy>();
}

/*!
  \brief Check extended scalar order with independently arranged value
    classes.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \param values Independent ordered collection of reference values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
template <typename Raw, typename Policy>
bool
ordered_policy_values(std::array<Checked_Number<Raw, Policy>, 5>& values) {
  using Number = Checked_Number<Raw, Policy>;
  Number minus, plus;
  if (assign_r(minus, MINUS_INFINITY, ROUND_IGNORE) != V_EQ_MINUS_INFINITY ||
      assign_r(plus, PLUS_INFINITY, ROUND_IGNORE) != V_EQ_PLUS_INFINITY ||
      !is_minus_infinity(minus) || !is_plus_infinity(plus)) {
    return false;
  }
  values.at(0) = minus;
  std::size_t index = 1;
  // The descriptor order is mathematical, independent of sentinel payloads.
  if constexpr (std::is_integral<Raw>::value &&
                std::is_unsigned<Raw>::value) {
    for (int literal : {0, 2, 5}) {
      Number value;
      if (!finite_exact_payload_result(
            assign_r(value, literal, ROUND_NOT_NEEDED)) ||
          value.raw_value() != Raw(literal)) {
        return false;
      }
      values.at(index++) = value;
    }
  } else {
    for (int literal : {-3, 0, 5}) {
      Number value;
      if (!finite_exact_payload_result(
            assign_r(value, literal, ROUND_NOT_NEEDED)) ||
          value.raw_value() != Raw(literal)) {
        return false;
      }
      values.at(index++) = value;
    }
  }
  values.at(4) = plus;
  return true;
}

/*!
  \brief Check extended scalar order with independently arranged value
    classes.
  \tparam X Scalar or control type selected for this verification family.
  \tparam Y Scalar or control type selected for this verification family.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \param expected Independent expected value or diagnostic result.
  \param check_greater_predicates Also check the reversed greater-than
    predicates.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
template <typename X, typename Y>
bool
extended_comparison_matches(const X& x, const Y& y, int expected,
                            bool check_greater_predicates = true) {
  const int actual = Parma_Polyhedra_Library::cmp(x, y);
  return (actual < 0) == (expected < 0) && (actual == 0) == (expected == 0) &&
         (actual > 0) == (expected > 0) && (x < y) == (expected < 0) &&
         (x <= y) == (expected <= 0) && (x == y) == (expected == 0) &&
         (x != y) == (expected != 0) && less_than(x, y) == (expected < 0) &&
         less_or_equal(x, y) == (expected <= 0) &&
         equal(x, y) == (expected == 0) &&
         not_equal(x, y) == (expected != 0) &&
         (!check_greater_predicates ||
          ((x > y) == (expected > 0) && (x >= y) == (expected >= 0) &&
           greater_than(x, y) == (expected > 0) &&
           greater_or_equal(x, y) == (expected >= 0)));
}

/*!
  \brief Check extended scalar order with independently arranged value
    classes.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
template <typename Raw, typename Policy>
bool
extended_total_order_for_type() {
  std::array<Checked_Number<Raw, Policy>, 5> values;
  if (!ordered_policy_values(values)) {
    return false;
  }
  for (std::size_t i = 0; i != values.size(); ++i) {
    const std::size_t zero_index =
      std::is_integral<Raw>::value && std::is_unsigned<Raw>::value ? 1 : 2;
    const int expected_sign = i < zero_index ? -1 : i > zero_index ? 1 : 0;
    if (Parma_Polyhedra_Library::sgn(values.at(i)) != expected_sign) {
      return false;
    }
    for (std::size_t j = 0; j != values.size(); ++j) {
      const int expected = i < j ? -1 : i > j ? 1 : 0;
      if (!extended_comparison_matches(values.at(i), values.at(j),
                                       expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check extended scalar order with independently arranged value
    classes.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
template <typename Raw>
bool
plain_native_sentinel_order() {
  using Number = Checked_Number<Raw, Extended_Number_Policy>;
  for (int sign : {-1, 1}) {
    Number infinity;
    if (sign < 0) {
      assign_r(infinity, MINUS_INFINITY, ROUND_IGNORE);
    } else {
      assign_r(infinity, PLUS_INFINITY, ROUND_IGNORE);
    }
    // In a plain integer this same representation is an ordinary finite
    // value. The comparison must use each operand's own policy.
    const Raw plain = infinity.raw_value();
    if (infinity_sign(plain) != 0 || is_not_a_number(plain) ||
        !extended_comparison_matches(infinity, plain, sign, false) ||
        !extended_comparison_matches(plain, infinity, -sign, false)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check extended scalar order with independently arranged value
    classes.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
template <typename Raw>
bool
plain_native_nan_payload_unordered() {
  using Number = Checked_Number<Raw, Extended_Number_Policy>;
  Number nan;
  if (result_class(assign_r(nan, NOT_A_NUMBER, ROUND_IGNORE)) != VC_NAN ||
      !is_not_a_number(nan)) {
    return false;
  }
  const Raw plain = nan.raw_value();
  return !is_not_a_number(plain) && infinity_sign(plain) == 0 &&
         !(nan == plain) && !(plain == nan) && nan != plain && plain != nan &&
         !(nan < plain) && !(plain < nan) && !(nan <= plain) &&
         !(plain <= nan) && !(nan > plain) && !(plain > nan) &&
         !(nan >= plain) && !(plain >= nan) && !equal(nan, plain) &&
         !equal(plain, nan) && not_equal(nan, plain) && not_equal(plain, nan);
}

/*!
  \brief Check extended scalar order with independently arranged value
    classes.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
template <typename Raw>
bool
production_debug_extended_order() {
  std::array<Checked_Number<Raw, WRD_Extended_Number_Policy>, 5> production;
  std::array<Checked_Number<Raw, Debug_WRD_Extended_Number_Policy>, 5> debug;
  if (!ordered_policy_values(production) || !ordered_policy_values(debug)) {
    return false;
  }
  for (std::size_t i = 0; i != production.size(); ++i) {
    for (std::size_t j = 0; j != debug.size(); ++j) {
      const int expected = i < j ? -1 : i > j ? 1 : 0;
      if (!extended_comparison_matches(production.at(i), debug.at(j),
                                       expected) ||
          !extended_comparison_matches(debug.at(j), production.at(i),
                                       -expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check owned checked scalar swap across finite and special values.
  \tparam Number Scalar or control type selected for this verification
    family.
  \param x First source entry value in the independent comparison.
  \param expected Independent expected value or diagnostic result.
  \return Whether the values have the same admitted finite or special
    meaning.
  @verifies PPL-SPEC-000559
*/
template <typename Number>
bool
same_extended_value(const Number& x, const Number& expected) {
  if (is_not_a_number(expected)) {
    return is_not_a_number(x);
  }
  return !is_not_a_number(x) && x == expected;
}

/*!
  \brief Check owned checked scalar swap across finite and special values.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000559
*/
template <typename Raw>
bool
checked_extended_owned_swap_for_type() {
  using Number = Checked_Number<Raw, Extended_Number_Policy>;
  std::array<Number, 5> values;
  if (!ordered_policy_values(values)) {
    return false;
  }
  Number first(values.at(0)), second(values.at(3)), nan;
  const Number first_snapshot(first), second_snapshot(second);
  if (result_class(assign_r(nan, NOT_A_NUMBER, ROUND_IGNORE)) != VC_NAN) {
    return false;
  }
  const Number nan_snapshot(nan);
  swap(first, second);
  if (!same_extended_value(first, second_snapshot) ||
      !same_extended_value(second, first_snapshot)) {
    return false;
  }
  swap(first, nan);
  if (!same_extended_value(first, nan_snapshot) ||
      !same_extended_value(nan, second_snapshot) ||
      !same_extended_value(second, first_snapshot)) {
    return false;
  }
  if (!finite_exact_payload_result(assign_r(first, 2, ROUND_NOT_NEEDED)) ||
      !is_not_a_number(nan_snapshot) ||
      !same_extended_value(values.at(0), first_snapshot) ||
      !same_extended_value(values.at(3), second_snapshot)) {
    return false;
  }
  return first.raw_value() == Raw(2);
}

/*!
  \brief Run independent extended-order and owned-swap controls.
  \tparam T Scalar or control type selected for this verification family.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
  @verifies PPL-SPEC-000559
*/
template <typename T>
bool
native_extended_order_family(unsigned family) {
  switch (family) {
  case 0:
    return extended_total_order_for_type<T, Extended_Number_Policy>();
  case 1:
    return plain_native_sentinel_order<T>();
  case 2:
    return plain_native_nan_payload_unordered<T>();
  case 3:
    return checked_extended_owned_swap_for_type<T>();
  }
  return false;
}

/*!
  \brief Run independent extended-order and owned-swap controls.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
  @verifies PPL-SPEC-000559
*/
bool
signed_native_extended_order_family(unsigned family) {
  return native_extended_order_family<signed char>(family) &&
         native_extended_order_family<short>(family) &&
         native_extended_order_family<int>(family) &&
         native_extended_order_family<long>(family) &&
         native_extended_order_family<long long>(family);
}

/*!
  \brief Run independent extended-order and owned-swap controls.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
  @verifies PPL-SPEC-000559
*/
bool
unsigned_native_extended_order_family(unsigned family) {
  return native_extended_order_family<unsigned char>(family) &&
         native_extended_order_family<unsigned short>(family) &&
         native_extended_order_family<unsigned int>(family) &&
         native_extended_order_family<unsigned long>(family) &&
         native_extended_order_family<unsigned long long>(family);
}

/*!
  \brief Check extended scalar ordering and unordered NaN policy cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
signed_checked_extended_total_order() {
  return signed_native_extended_order_family(0);
}

/*!
  \brief Check extended scalar ordering and unordered NaN policy cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
unsigned_checked_extended_total_order() {
  return unsigned_native_extended_order_family(0);
}

/*!
  \brief Check extended scalar ordering and unordered NaN policy cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
gmp_integer_checked_extended_total_order() {
  return extended_total_order_for_type<mpz_class, Extended_Number_Policy>();
}

/*!
  \brief Check extended scalar ordering and unordered NaN policy cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
gmp_rational_checked_extended_total_order() {
  return extended_total_order_for_type<mpq_class, Extended_Number_Policy>();
}

/*!
  \brief Check extended scalar ordering and unordered NaN policy cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
signed_native_sentinel_less_equal_and_cmp() {
  return signed_native_extended_order_family(1);
}

/*!
  \brief Check extended scalar ordering and unordered NaN policy cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
unsigned_native_sentinel_less_equal_and_cmp() {
  return unsigned_native_extended_order_family(1);
}

/*!
  \brief Check extended scalar ordering and unordered NaN policy cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
signed_nan_payload_is_unordered() {
  return signed_native_extended_order_family(2);
}

/*!
  \brief Check extended scalar ordering and unordered NaN policy cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
unsigned_nan_payload_is_unordered() {
  return unsigned_native_extended_order_family(2);
}

/*!
  \brief Check extended scalar ordering and unordered NaN policy cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
production_debug_integer_order_consistency() {
  return production_debug_extended_order<mpz_class>();
}

/*!
  \brief Check extended scalar ordering and unordered NaN policy cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
production_debug_rational_order_consistency() {
  return production_debug_extended_order<mpq_class>();
}

/*!
  \brief Check owned native and GMP scalar swaps.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000559
*/
bool
signed_native_owned_extended_swaps() {
  return signed_native_extended_order_family(3);
}

/*!
  \brief Check owned native and GMP scalar swaps.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000559
*/
bool
unsigned_native_owned_extended_swaps() {
  return unsigned_native_extended_order_family(3);
}

/*!
  \brief Check owned native and GMP scalar swaps.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000559
*/
bool
gmp_integer_owned_extended_swaps() {
  return checked_extended_owned_swap_for_type<mpz_class>();
}

/*!
  \brief Check owned native and GMP scalar swaps.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000559
*/
bool
gmp_rational_owned_extended_swaps() {
  return checked_extended_owned_swap_for_type<mpq_class>();
}

/*!
  \brief Run native floating extended-order and owned-swap controls.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
  @verifies PPL-SPEC-000559
*/
bool
supported_fp_extended_observers(unsigned family) {
  (void)family;
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = (family == 0
          ? extended_total_order_for_type<float, Extended_Number_Policy>()
          : checked_extended_owned_swap_for_type<float>()) &&
       ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = (family == 0
          ? extended_total_order_for_type<double, Extended_Number_Policy>()
          : checked_extended_owned_swap_for_type<double>()) &&
       ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok =
    (family == 0
       ? extended_total_order_for_type<long double, Extended_Number_Policy>()
       : checked_extended_owned_swap_for_type<long double>()) &&
    ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check native floating extended scalar order.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
supported_fp_checked_extended_total_order() {
  return supported_fp_extended_observers(0);
}

/*!
  \brief Check native floating owned scalar swaps.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000559
*/
bool
supported_fp_owned_extended_swaps() {
  return supported_fp_extended_observers(1);
}

/*!
  \brief Squared inequalities certify each square-root bound without using
    GMP sqrt as the oracle. Literal square neighbors supply the expected
    integer root.
  \param n Independent integer input or reference-case size.
  \param floor_root Independent greatest integer whose square does not exceed
    the input.
  \param dir Rounding request passed to the numerical operation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000519
*/
bool
gmp_root_cell(const mpz_class& n, const mpz_class& floor_root,
              Rounding_Dir dir) {
  const mpz_class square = floor_root * floor_root;
  const mpz_class next = floor_root + 1;
  if (n < 0 || floor_root < 0 || square > n || next * next <= n) {
    return false;
  }
  const bool exact = square == n;
  const bool down =
    round_down(dir) || dir == ROUND_IGNORE || dir == ROUND_NOT_NEEDED;
  const mpz_class expected = down || exact ? floor_root : floor_root + 1;
  const Extended_Integer input(n, ROUND_NOT_NEEDED);
  Extended_Integer output = extended_integer(17);
  const Result r = sqrt_assign_r(output, input, dir);
  if (result_class(r) != VC_NORMAL ||
      (r & (V_UNREPRESENTABLE | V_OVERFLOW)) != 0) {
    return false;
  }
  const mpz_class actual = output.raw_value();
  const mpz_class actual_square = actual * actual;
  const Result_Relation relation = actual_square < n   ? VR_GT
                                   : actual_square > n ? VR_LT
                                                       : VR_EQ;
  if (actual != expected || actual < 0 ||
      (result_relation(r) & relation) == 0 || input.raw_value() != n) {
    nout << "integer root: n=" << n << ", dir=" << dir
         << ", actual=" << actual << ", expected=" << expected
         << ", result=" << r << endl;
    return false;
  }
  return true;
}

/*!
  \brief Check unbounded integer roots against exact squared inequalities.
  \param root Independent exact or floor square-root value.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000519
*/
bool
gmp_square_neighbors(const mpz_class& root) {
  const mpz_class square = root * root;
  for (Rounding_Dir dir :
       {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION}) {
    if (!gmp_root_cell(square, root, dir)) {
      return false;
    }
    if (root >= 2 &&
        (!gmp_root_cell(mpz_class(square - 1), mpz_class(root - 1), dir) ||
         !gmp_root_cell(mpz_class(square + 1), root, dir))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check unbounded integer roots against exact squared inequalities.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000519
*/
bool
integer_sqrt_literal_square_neighbors() {
  for (int root : {0, 1, 2, 3, 7, 17, 255}) {
    if (!gmp_square_neighbors(mpz_class(root))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check unbounded integer roots against exact squared inequalities.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000519
*/
bool
integer_sqrt_large_square_neighbors() {
  const mpz_class root = (mpz_class(1) << 129) + 37;
  return gmp_square_neighbors(root) &&
         gmp_square_neighbors(mpz_class(root + 1));
}

/*!
  \brief Check unbounded integer roots against exact squared inequalities.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000519
*/
bool
integer_sqrt_ignored_floor_brackets() {
  for (int root : {0, 1, 2, 7, 31}) {
    const mpz_class r(root), square = r * r;
    if (!gmp_root_cell(square, r, ROUND_IGNORE) ||
        (root >= 2 &&
         !gmp_root_cell(mpz_class(square + 1), r, ROUND_IGNORE))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check unbounded integer roots against exact squared inequalities.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000519
*/
bool
integer_sqrt_exact_unneeded_cells() {
  const mpz_class large = (mpz_class(1) << 131) + 19;
  for (const mpz_class& root :
       {mpz_class(0), mpz_class(1), mpz_class(17), large}) {
    if (!gmp_root_cell(mpz_class(root * root), root, ROUND_NOT_NEEDED)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check GMP root faults, special classes and subsequent finite
    recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001715
  @verifies PPL-SPEC-000519
*/
bool
integer_sqrt_negative_nan_recovery() {
  for (const mpz_class& literal :
       {mpz_class(-1), mpz_class(-17), mpz_class(-(mpz_class(1) << 190))}) {
    const Extended_Integer input(literal, ROUND_NOT_NEEDED);
    Extended_Integer output = extended_integer(17);
    if (!special_cause(sqrt_assign_r(output, input, ROUND_DOWN),
                       V_SQRT_NEG) ||
        input.raw_value() != literal) {
      return false;
    }
    const Extended_Integer square(mpz_class(289), ROUND_NOT_NEEDED);
    if (!integer_result(output, sqrt_assign_r(output, square, ROUND_UP),
                        mpz_class(17))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check GMP root faults, special classes and subsequent finite
    recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001715
  @verifies PPL-SPEC-000519
*/
bool
integer_sqrt_infinite_nan_operands() {
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
    Extended_Integer positive, negative, output = extended_integer(17);
    if (assign_r(positive, PLUS_INFINITY, ROUND_NOT_NEEDED) !=
          V_EQ_PLUS_INFINITY ||
        assign_r(negative, MINUS_INFINITY, ROUND_NOT_NEEDED) !=
          V_EQ_MINUS_INFINITY ||
        !special_infinity_result(output, sqrt_assign_r(output, positive, dir),
                                 1) ||
        !special_cause(sqrt_assign_r(output, negative, dir), V_SQRT_NEG) ||
        !special_cause(sqrt_assign_r(output, extended_integer_nan(), dir),
                       V_NAN)) {
      return false;
    }
    const Extended_Integer square(mpz_class(49), ROUND_NOT_NEEDED);
    if (!integer_result(output, sqrt_assign_r(output, square, ROUND_UP),
                        mpz_class(7))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check unbounded integer floor, ceiling and truncation identities.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000511
*/
bool
integer_integral_rounding_large_identities() {
  const mpz_class huge = (mpz_class(1) << 257) + 31;
  for (const mpz_class& literal :
       {mpz_class(0), mpz_class(1), mpz_class(-1), huge, mpz_class(-huge)}) {
    const Extended_Integer input(literal, ROUND_NOT_NEEDED);
    for (Rounding_Dir dir :
         {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED}) {
      Extended_Integer output = extended_integer(17);
      if (!integer_result(output, floor_assign_r(output, input, dir),
                          literal) ||
          !integer_result(output, ceil_assign_r(output, input, dir),
                          literal) ||
          !integer_result(output, trunc_assign_r(output, input, dir),
                          literal) ||
          input.raw_value() != literal) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check unbounded integer special integral-rounding results.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001711
*/
bool
integer_integral_rounding_specials() {
  for (int sign : {-1, 1}) {
    Extended_Integer input, output;
    const Result r = sign < 0
                       ? assign_r(input, MINUS_INFINITY, ROUND_NOT_NEEDED)
                       : assign_r(input, PLUS_INFINITY, ROUND_NOT_NEEDED);
    if (!special_infinity_result(input, r, sign)) {
      return false;
    }
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      if (!special_infinity_result(output, floor_assign_r(output, input, dir),
                                   sign) ||
          !special_infinity_result(output, ceil_assign_r(output, input, dir),
                                   sign) ||
          !special_infinity_result(output, trunc_assign_r(output, input, dir),
                                   sign)) {
        return false;
      }
    }
  }
  const auto nan = extended_integer_nan();
  Extended_Integer output;
  return special_cause(floor_assign_r(output, nan, ROUND_IGNORE), V_NAN) &&
         special_cause(ceil_assign_r(output, nan, ROUND_IGNORE), V_NAN) &&
         special_cause(trunc_assign_r(output, nan, ROUND_IGNORE), V_NAN);
}

/*!
  \brief q=k+r/d, 0<=r<d: floor(q)=k, ceil(q)=k+[r!=0], truncation chooses
    the integer toward zero. The expected answers are literal cells.
  \param k Selected exact reference-case index.
  \param remainder Independent exact truncating or modular residue.
  \param d Denominator or exponent selected for this exact reference value.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000094
*/
bool
gmp_rational_integral_cell(const mpz_class& k, unsigned remainder,
                           unsigned d) {
  if (d == 0 || remainder >= d) {
    return false;
  }
  mpq_class literal(k * d + remainder, mpz_class(d));
  literal.canonicalize();
  const mpz_class upper = k + (remainder == 0 ? 0 : 1);
  const mpz_class truncated = k < 0 ? upper : k;
  const Extended_Rational input(literal, ROUND_NOT_NEEDED);
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                           ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION}) {
    Extended_Rational output = extended_rational(17, 5);
    if (!finite_exact_payload_result(floor_assign_r(output, input, dir)) ||
        output.raw_value() != mpq_class(k) ||
        !finite_exact_payload_result(ceil_assign_r(output, input, dir)) ||
        output.raw_value() != mpq_class(upper) ||
        !finite_exact_payload_result(trunc_assign_r(output, input, dir)) ||
        output.raw_value() != mpq_class(truncated) ||
        input.raw_value() != literal) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check rational integral rounding against independent literal bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000094
*/
bool
rational_integral_rounding_literal_cells() {
  for (int k = -4; k <= 4; ++k) {
    for (unsigned d : {2U, 3U, 5U}) {
      for (unsigned r = 0; r < d; ++r) {
        if (!gmp_rational_integral_cell(mpz_class(k), r, d)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check rational integral rounding against independent literal bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000094
*/
bool
rational_integral_rounding_large_cells() {
  const mpz_class huge = (mpz_class(1) << 233) + 19;
  for (const mpz_class& k : {huge, mpz_class(-huge)}) {
    for (unsigned r : {0U, 1U, 3U}) {
      if (!gmp_rational_integral_cell(k, r, 5)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check rational integral rounding against independent literal bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000094
*/
bool
rational_truncation_near_zero_histories() {
  Extended_Rational output = extended_nan();
  for (int n : {-4, -1, 0, 1, 4}) {
    mpq_class literal(n, 5);
    literal.canonicalize();
    const Extended_Rational input(literal, ROUND_NOT_NEEDED);
    if (!finite_exact_payload_result(
          trunc_assign_r(output, input, ROUND_UP)) ||
        output.raw_value() != 0 || input.raw_value() != literal) {
      return false;
    }
    if (assign_r(output, extended_infinity(1), ROUND_NOT_NEEDED) !=
        V_EQ_PLUS_INFINITY) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check large rational integer quotients against exact truncation
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000095
*/
bool
rational_integer_quotients_large_scales() {
  const mpz_class quotient = (mpz_class(1) << 151) + 23;
  for (int sn : {-1, 1}) {
    for (int sd : {-1, 1}) {
      mpq_class a(mpz_class(sn) * (quotient * 7 + 3), mpz_class(11));
      mpq_class b(mpz_class(sd) * 7, mpz_class(11));
      a.canonicalize();
      b.canonicalize();
      const Extended_Rational left(a, ROUND_NOT_NEEDED),
        right(b, ROUND_NOT_NEEDED);
      const mpq_class expected(mpz_class(sn * sd) * quotient);
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        Extended_Rational output = extended_rational(17, 5);
        if (!finite_exact_payload_result(
              idiv_assign_r(output, left, right, dir)) ||
            output.raw_value() != expected || left.raw_value() != a ||
            right.raw_value() != b) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check rational integer quotient faults and finite recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000095
*/
bool
rational_integer_quotient_zero_recovery() {
  const Extended_Rational zero = extended_rational(0);
  Extended_Rational output = extended_rational(17, 5);
  if (!special_cause(
        idiv_assign_r(output, extended_rational(7, 3), zero, ROUND_UP),
        V_DIV_ZERO)) {
    return false;
  }
  const Extended_Rational left = extended_rational(-7, 3);
  const Extended_Rational right = extended_rational(2, 3);
  return finite_exact_payload_result(
           idiv_assign_r(output, left, right, ROUND_DOWN)) &&
         output.raw_value() == -3 && left.raw_value() == mpq_class(-7, 3) &&
         right.raw_value() == mpq_class(2, 3);
}

/*!
  \brief Check exact large GMP integer quotient values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000514
*/
bool
integer_exact_large_factor_quotients() {
  const mpz_class q = (mpz_class(1) << 149) + 27;
  const mpz_class factor = (mpz_class(1) << 71) + 5;
  for (int sn : {-1, 1}) {
    for (int sd : {-1, 1}) {
      const mpz_class numerator = sn * q * factor, denominator = sd * factor;
      const mpz_class expected = (sn * sd) * q;
      const Extended_Integer left(numerator, ROUND_NOT_NEEDED);
      const Extended_Integer right(denominator, ROUND_NOT_NEEDED);
      Extended_Integer output = extended_integer(17);
      if (!integer_result(output,
                          div_assign_r(output, left, right, ROUND_NOT_NEEDED),
                          expected) ||
          left.raw_value() != numerator || right.raw_value() != denominator) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check irrational precision ownership and rejected-setting recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000503
*/
bool
irrational_precision_api_extrema() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(0);
    if (irrational_precision() != 0) {
      return false;
    }
  }
  {
    const unsigned maximum =
      static_cast<unsigned>(std::numeric_limits<int>::max());
    const Scoped_Irrational_Precision scope(maximum);
    // No irrational arithmetic runs with this large configured precision.
    if (irrational_precision() != maximum) {
      return false;
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Check irrational precision ownership and rejected-setting recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000503
*/
bool
irrational_precision_rejection_and_scope_histories() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision outer(7);
    for (unsigned invalid :
         {static_cast<unsigned>(std::numeric_limits<int>::max()) + 1U,
          std::numeric_limits<unsigned>::max()}) {
      bool rejected = false;
      try {
        set_irrational_precision(invalid);
      } catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (!rejected || irrational_precision() != 7) {
        return false;
      }
    }
    {
      const Scoped_Irrational_Precision inner(3);
      if (irrational_precision() != 3) {
        return false;
      }
    }
    if (irrational_precision() != 7) {
      return false;
    }
    const Extended_Rational square(mpq_class(9, 4), ROUND_NOT_NEEDED);
    Extended_Rational output;
    if (!finite_exact_payload_result(
          sqrt_assign_r(output, square, ROUND_UP)) ||
        output.raw_value() != mpq_class(3, 2)) {
      return false;
    }
  }
  return irrational_precision() == saved;
}

/*!
  \brief Compute independent exact interval models for owned arithmetic
    results.
  @verifies PPL-SPEC-000733
*/
enum class Owned_Interval_Operation {
  ADD,
  SUBTRACT,
  MULTIPLY,
  DIVIDE
};

/*!
  \brief Compute independent exact interval models for owned arithmetic
    results.
  \param text Independent expected or supplied scalar text.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000733
*/
mpq_class
owned_interval_literal(const char* text) {
  mpq_class result(text);
  result.canonicalize();
  return result;
}

/*!
  \brief Compute independent exact interval models for owned arithmetic
    results.
  \param actual Observed value to compare with the independent expectation.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param lower_open Whether the lower endpoint is excluded.
  \param upper_open Whether the upper endpoint is excluded.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
owned_interval_matches(const rt_r_oc& actual, const mpq_class& lower,
                       const mpq_class& upper, bool lower_open,
                       bool upper_open) {
  return actual.OK() && !actual.is_empty() && actual.is_bounded() &&
         actual.lower() == lower && actual.upper() == upper &&
         actual.lower_is_open() == lower_open &&
         actual.upper_is_open() == upper_open;
}

/*!
  \brief Compute independent exact interval models for owned arithmetic
    results.
  \param value Input value inspected or supplied by this control.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param lower_open Whether the lower endpoint is excluded.
  \param upper_open Whether the upper endpoint is excluded.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
owned_interval_from_literal(rt_r_oc& value, const mpq_class& lower,
                            const mpq_class& upper, bool lower_open,
                            bool upper_open) {
  value.assign(UNIVERSE);
  value.add_constraint(i_constraint(lower_open ? V_GT : V_GE, lower, true));
  value.add_constraint(i_constraint(upper_open ? V_LT : V_LE, upper, true));
  return owned_interval_matches(value, lower, upper, lower_open, upper_open);
}

/*!
  \brief Compute independent exact interval models for owned arithmetic
    results.
  \tparam Check Callable type applying the selected operation or independent
    check.
  \param check Callable implementing the selected independent check.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
template <typename Check>
bool
owned_interval_cases(Check check) {
  const std::array<std::pair<const char*, const char*>, 8> ranges = {
    {{"-5/2", "-1/3"},
     {"1/4", "7/3"},
     {"-5/2", "7/3"},
     {"-3/2", "0"},
     {"0", "5/3"},
     {"0", "0"},
     {"2/3", "2/3"},
     {"-7/4", "-7/4"}}};
  for (const auto& range : ranges) {
    const mpq_class lower = owned_interval_literal(range.first);
    const mpq_class upper = owned_interval_literal(range.second);
    for (unsigned flags = 0; flags != 4; ++flags) {
      if (lower == upper && flags != 0) {
        continue;
      }
      if (!check(lower, upper, (flags & 1U) != 0, (flags & 2U) != 0)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Compute independent exact interval models for owned arithmetic
    results.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \param operation Operation index selected by the independent model.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000733
*/
mpq_class
owned_interval_evaluate(const mpq_class& x, const mpq_class& y,
                        Owned_Interval_Operation operation) {
  switch (operation) {
  case Owned_Interval_Operation::ADD:
    return x + y;
  case Owned_Interval_Operation::SUBTRACT:
    return x - y;
  case Owned_Interval_Operation::MULTIPLY:
    return x * y;
  case Owned_Interval_Operation::DIVIDE:
    return x / y;
  }
  return 0;
}

/*!
  \brief Compute independent exact interval models for owned arithmetic
    results.
  \param actual Observed value to compare with the independent expectation.
  \param xl First interval lower endpoint.
  \param xu First interval upper endpoint.
  \param xlo Whether the first lower endpoint is open.
  \param xuo Whether the first upper endpoint is open.
  \param yl Second interval lower endpoint.
  \param yu Second interval upper endpoint.
  \param ylo Whether the second lower endpoint is open.
  \param yuo Whether the second upper endpoint is open.
  \param operation Operation index selected by the independent model.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
owned_interval_corner_model(const rt_r_oc& actual, const mpq_class& xl,
                            const mpq_class& xu, bool xlo, bool xuo,
                            const mpq_class& yl, const mpq_class& yu,
                            bool ylo, bool yuo,
                            Owned_Interval_Operation operation) {
  // Closure extrema occur at corners for these operations when every divisor
  // is bounded away from zero. Midpoints also witness attained constant-zero
  // extrema, whose attainment need not require closed corner endpoints.
  const std::array<mpq_class, 3> xs = {{xl, xu, (xl + xu) / 2}};
  const std::array<mpq_class, 3> ys = {{yl, yu, (yl + yu) / 2}};
  const std::array<bool, 3> xp = {{!xlo, !xuo, true}};
  const std::array<bool, 3> yp = {{!ylo, !yuo, true}};
  mpq_class lower = owned_interval_evaluate(xs[0], ys[0], operation);
  mpq_class upper = lower;
  bool lower_attained = false, upper_attained = false;
  for (unsigned i = 0; i != xs.size(); ++i) {
    for (unsigned j = 0; j != ys.size(); ++j) {
      const mpq_class point =
        owned_interval_evaluate(xs[i], ys[j], operation);
      const bool present = xp[i] && yp[j];
      if (point < lower) {
        lower = point;
        lower_attained = present;
      } else if (point == lower) {
        lower_attained |= present;
      }
      if (point > upper) {
        upper = point;
        upper_attained = present;
      } else if (point == upper) {
        upper_attained |= present;
      }
    }
  }
  return owned_interval_matches(actual, lower, upper, !lower_attained,
                                !upper_attained);
}

/*!
  \brief Compute independent exact interval models for owned arithmetic
    results.
  \tparam Evaluate Callable type applying the selected operation or
    independent check.
  \param operation Operation index selected by the independent model.
  \param scalar_first Place the scalar in the left operand position.
  \param evaluate Callable applying the selected operation under test.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
template <typename Evaluate>
bool
owned_interval_scalar_model(Owned_Interval_Operation operation,
                            bool scalar_first, Evaluate evaluate) {
  return owned_interval_cases([&](const mpq_class& lower,
                                  const mpq_class& upper, bool lo, bool uo) {
    for (const char* text : {"-7/3", "-1", "0", "2/5", "3"}) {
      const mpq_class scalar = owned_interval_literal(text);
      if (operation == Owned_Interval_Operation::DIVIDE &&
          (scalar_first ? !(lower > 0 || upper < 0) : scalar == 0)) {
        continue;
      }
      rt_r_oc source;
      if (!owned_interval_from_literal(source, lower, upper, lo, uo)) {
        return false;
      }
      const rt_r_oc result = evaluate(source, scalar);
      const bool matched =
        scalar_first
          ? owned_interval_corner_model(result, scalar, scalar, false, false,
                                        lower, upper, lo, uo, operation)
          : owned_interval_corner_model(result, lower, upper, lo, uo, scalar,
                                        scalar, false, false, operation);
      if (!matched || !owned_interval_matches(source, lower, upper, lo, uo)) {
        return false;
      }
    }
    return true;
  });
}

/*!
  \brief Compute independent exact interval models for owned arithmetic
    results.
  \tparam Evaluate Callable type applying the selected operation or
    independent check.
  \param operation Operation index selected by the independent model.
  \param evaluate Callable applying the selected operation under test.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
template <typename Evaluate>
bool
owned_interval_binary_model(Owned_Interval_Operation operation,
                            Evaluate evaluate) {
  return owned_interval_cases(
    [&](const mpq_class& xl, const mpq_class& xu, bool xlo, bool xuo) {
      return owned_interval_cases(
        [&](const mpq_class& yl, const mpq_class& yu, bool ylo, bool yuo) {
          if (operation == Owned_Interval_Operation::DIVIDE &&
              !(yl > 0 || yu < 0)) {
            return true;
          }
          rt_r_oc left, right;
          if (!owned_interval_from_literal(left, xl, xu, xlo, xuo) ||
              !owned_interval_from_literal(right, yl, yu, ylo, yuo)) {
            return false;
          }
          const rt_r_oc result = evaluate(left, right);
          return owned_interval_corner_model(result, xl, xu, xlo, xuo, yl, yu,
                                             ylo, yuo, operation) &&
                 owned_interval_matches(left, xl, xu, xlo, xuo) &&
                 owned_interval_matches(right, yl, yu, ylo, yuo);
        });
    });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_interval_plus_scalar_owned_result() {
  return owned_interval_scalar_model(
    Owned_Interval_Operation::ADD, false,
    [](const rt_r_oc& x, const mpq_class& y) {
      return x + y;
    });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_scalar_plus_interval_owned_result() {
  return owned_interval_scalar_model(
    Owned_Interval_Operation::ADD, true,
    [](const rt_r_oc& x, const mpq_class& y) {
      return y + x;
    });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_interval_plus_interval_owned_result() {
  return owned_interval_binary_model(Owned_Interval_Operation::ADD,
                                     [](const rt_r_oc& x, const rt_r_oc& y) {
                                       return x + y;
                                     });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_interval_minus_scalar_owned_result() {
  return owned_interval_scalar_model(
    Owned_Interval_Operation::SUBTRACT, false,
    [](const rt_r_oc& x, const mpq_class& y) {
      return x - y;
    });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_scalar_minus_interval_owned_result() {
  return owned_interval_scalar_model(
    Owned_Interval_Operation::SUBTRACT, true,
    [](const rt_r_oc& x, const mpq_class& y) {
      return y - x;
    });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_interval_minus_interval_owned_result() {
  return owned_interval_binary_model(Owned_Interval_Operation::SUBTRACT,
                                     [](const rt_r_oc& x, const rt_r_oc& y) {
                                       return x - y;
                                     });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_interval_times_scalar_owned_result() {
  return owned_interval_scalar_model(
    Owned_Interval_Operation::MULTIPLY, false,
    [](const rt_r_oc& x, const mpq_class& y) {
      return x * y;
    });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_scalar_times_interval_owned_result() {
  return owned_interval_scalar_model(
    Owned_Interval_Operation::MULTIPLY, true,
    [](const rt_r_oc& x, const mpq_class& y) {
      return y * x;
    });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_interval_times_interval_owned_result() {
  return owned_interval_binary_model(Owned_Interval_Operation::MULTIPLY,
                                     [](const rt_r_oc& x, const rt_r_oc& y) {
                                       return x * y;
                                     });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_interval_over_scalar_owned_result() {
  return owned_interval_scalar_model(
    Owned_Interval_Operation::DIVIDE, false,
    [](const rt_r_oc& x, const mpq_class& y) {
      return x / y;
    });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_scalar_over_interval_owned_result() {
  return owned_interval_scalar_model(
    Owned_Interval_Operation::DIVIDE, true,
    [](const rt_r_oc& x, const mpq_class& y) {
      return y / x;
    });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_interval_over_interval_owned_result() {
  return owned_interval_binary_model(Owned_Interval_Operation::DIVIDE,
                                     [](const rt_r_oc& x, const rt_r_oc& y) {
                                       return x / y;
                                     });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_interval_compound_result_identity() {
  return owned_interval_cases([&](const mpq_class& lower,
                                  const mpq_class& upper, bool lo, bool uo) {
    for (const char* text : {"-7/3", "0", "2/5"}) {
      const mpq_class scalar = owned_interval_literal(text);
      for (Owned_Interval_Operation operation :
           {Owned_Interval_Operation::ADD, Owned_Interval_Operation::SUBTRACT,
            Owned_Interval_Operation::MULTIPLY,
            Owned_Interval_Operation::DIVIDE}) {
        if (operation == Owned_Interval_Operation::DIVIDE && scalar == 0) {
          continue;
        }
        rt_r_oc result;
        if (!owned_interval_from_literal(result, lower, upper, lo, uo)) {
          return false;
        }
        rt_r_oc* returned = nullptr;
        switch (operation) {
        case Owned_Interval_Operation::ADD:
          returned = &(result += scalar);
          break;
        case Owned_Interval_Operation::SUBTRACT:
          returned = &(result -= scalar);
          break;
        case Owned_Interval_Operation::MULTIPLY:
          returned = &(result *= scalar);
          break;
        case Owned_Interval_Operation::DIVIDE:
          returned = &(result /= scalar);
          break;
        }
        if (returned != &result ||
            !owned_interval_corner_model(result, lower, upper, lo, uo, scalar,
                                         scalar, false, false, operation)) {
          return false;
        }
      }
    }
    return true;
  });
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_interval_owned_results_survive_source_mutation() {
  const mpq_class lower(1, 2), upper(7, 3);
  const std::array<Owned_Interval_Operation, 4> operations = {
    {Owned_Interval_Operation::ADD, Owned_Interval_Operation::SUBTRACT,
     Owned_Interval_Operation::MULTIPLY, Owned_Interval_Operation::DIVIDE}};
  for (unsigned flags = 0; flags != 4; ++flags) {
    const bool lo = (flags & 1U) != 0, uo = (flags & 2U) != 0;
    rt_r_oc source;
    if (!owned_interval_from_literal(source, lower, upper, lo, uo)) {
      return false;
    }
    const mpq_class& borrowed = source.lower();
    const mpq_class saved = borrowed;
    const std::array<rt_r_oc, 8> results = {
      {source + borrowed, borrowed + source, source - borrowed,
       borrowed - source, source * borrowed, borrowed * source,
       source / borrowed, borrowed / source}};
    // Read the borrowed bound only while its source is unchanged and live.
    if (borrowed != saved ||
        !owned_interval_matches(source, lower, upper, lo, uo)) {
      return false;
    }
    source.assign(mpq_class(-11));
    for (unsigned i = 0; i != results.size(); ++i) {
      const Owned_Interval_Operation operation = operations[i / 2];
      if ((i % 2) != 0
            ? !owned_interval_corner_model(results[i], saved, saved, false,
                                           false, lower, upper, lo, uo,
                                           operation)
            : !owned_interval_corner_model(results[i], lower, upper, lo, uo,
                                           saved, saved, false, false,
                                           operation)) {
        return false;
      }
    }
    if (!source.is_singleton() || source.lower() != -11) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_interval_empty_return_value_propagation() {
  const rt_r_oc empty(EMPTY);
  rt_r_oc nonempty;
  if (!owned_interval_from_literal(nonempty, mpq_class(1, 2), mpq_class(7, 3),
                                   false, true)) {
    return false;
  }
  const mpq_class scalar(5, 3);
  const std::array<rt_r_oc, 16> results = {
    {empty + scalar, scalar + empty, empty + nonempty, nonempty + empty,
     empty - scalar, scalar - empty, empty - nonempty, nonempty - empty,
     empty * scalar, scalar * empty, empty * nonempty, nonempty * empty,
     empty / scalar, empty / nonempty, empty + empty, empty * empty}};
  for (const rt_r_oc& result : results) {
    if (!result.is_empty() || !result.OK()) {
      return false;
    }
  }
  return empty.is_empty() &&
         owned_interval_matches(nonempty, mpq_class(1, 2), mpq_class(7, 3),
                                false, true);
}

/*!
  \brief Check owned interval arithmetic values and independent source
    histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000733
*/
bool
rational_interval_return_value_translation_histories() {
  return owned_interval_cases(
    [&](const mpq_class& lower, const mpq_class& upper, bool lo, bool uo) {
      rt_r_oc source;
      if (!owned_interval_from_literal(source, lower, upper, lo, uo)) {
        return false;
      }
      for (const char* text : {"-7/3", "-1", "2/5", "3"}) {
        const mpq_class scalar = owned_interval_literal(text);
        const rt_r_oc translated = (source + scalar) - scalar;
        const rt_r_oc reflected = scalar - (scalar - source);
        const rt_r_oc scaled = (source * scalar) / scalar;
        if (!owned_interval_matches(translated, lower, upper, lo, uo) ||
            !owned_interval_matches(reflected, lower, upper, lo, uo) ||
            !owned_interval_matches(scaled, lower, upper, lo, uo) ||
            !owned_interval_matches(source, lower, upper, lo, uo)) {
          return false;
        }
      }
      return true;
    });
}

/*!
  \brief Public void functions obtain their rounding direction from the
    client policy. Retain Extended_Number_Policy's NaN-throwing result
    handler and enable the checks used by the explicit error/recovery
    histories below.
  \tparam Direction Compile-time rounding direction selected by the control.
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000907
  @verifies PPL-SPEC-000910
  @verifies PPL-SPEC-000911
*/
template <Rounding_Dir Direction>
struct Default_Function_Policy : Extended_Number_Policy {
  static constexpr Rounding_Dir ROUND_DEFAULT_FUNCTION = Direction;
  static const bool check_div_zero = true;
  static const bool check_sqrt_neg = true;
  static const bool check_inf_mod = true;
};

/*!
  \brief Check named unary functions against exact finite literal models.
  \param numerator Exact source numerator or dividend.
  \param denominator Source divisor in the independent quotient comparison.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000907
*/
mpq_class
default_function_literal(int numerator, unsigned denominator) {
  mpq_class result(numerator, denominator);
  result.canonicalize();
  return result;
}

/*!
  \brief Check named unary functions against exact finite literal models.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Direction Compile-time rounding direction selected by the control.
  \tparam Operation Callable type applying the selected operation or
    independent check.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000907
*/
template <typename Raw, Rounding_Dir Direction, unsigned Operation>
bool
default_unary_function_models() {
  using Number = Checked_Number<Raw, Default_Function_Policy<Direction>>;
  const mpz_class scale = (mpz_class(1) << 257) + 37;
  for (int n : {-7, -1, 0, 1, 7}) {
    for (unsigned denominator : {1U, 3U, 8U}) {
      if constexpr (std::is_same<Raw, mpz_class>::value) {
        if (denominator != 1) {
          continue;
        }
      }
      mpq_class exact(n * scale, denominator);
      exact.canonicalize();
      Raw raw;
      if constexpr (std::is_same<Raw, mpq_class>::value) {
        raw = exact;
      } else {
        raw = exact.get_num();
      }
      mpq_class expected;
      if constexpr (Operation <= 2) {
        mpz_class integral;
        if constexpr (Operation == 0) {
          mpz_fdiv_q(integral.get_mpz_t(), exact.get_num_mpz_t(),
                     exact.get_den_mpz_t());
        } else if constexpr (Operation == 1) {
          mpz_cdiv_q(integral.get_mpz_t(), exact.get_num_mpz_t(),
                     exact.get_den_mpz_t());
        } else {
          mpz_tdiv_q(integral.get_mpz_t(), exact.get_num_mpz_t(),
                     exact.get_den_mpz_t());
        }
        expected = integral;
      } else if constexpr (Operation == 3) {
        expected = abs(exact);
      } else {
        expected = -exact;
      }
      Number in_place(raw, ROUND_NOT_NEEDED),
        result(Raw(19), ROUND_NOT_NEEDED);
      const Number donor(raw, ROUND_NOT_NEEDED);
      if constexpr (Operation == 0) {
        floor_assign(in_place);
        floor_assign(result, donor);
      } else if constexpr (Operation == 1) {
        ceil_assign(in_place);
        ceil_assign(result, donor);
      } else if constexpr (Operation == 2) {
        trunc_assign(in_place);
        trunc_assign(result, donor);
      } else if constexpr (Operation == 3) {
        abs_assign(in_place);
        abs_assign(result, donor);
      } else {
        neg_assign(in_place);
        neg_assign(result, donor);
      }
      if (mpq_class(in_place.raw_value()) != expected ||
          mpq_class(result.raw_value()) != expected ||
          donor.raw_value() != raw) {
        return false;
      }
      if (assign_r(result, Raw(23), ROUND_NOT_NEEDED) != V_EQ ||
          mpq_class(in_place.raw_value()) != expected ||
          donor.raw_value() != raw) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check named finite unary functions under each function default.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Operation Callable type applying the selected operation or
    independent check.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000907
*/
template <typename Raw, unsigned Operation>
bool
default_unary_function_both_directions() {
  return default_unary_function_models<Raw, ROUND_DOWN, Operation>() &&
         default_unary_function_models<Raw, ROUND_UP, Operation>();
}

/*!
  \brief Check named finite unary functions under each function default.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000907
*/
bool
default_rational_floor_assignment_histories() {
  return default_unary_function_both_directions<mpq_class, 0>();
}

/*!
  \brief Check named finite unary functions under each function default.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000907
*/
bool
default_rational_ceiling_assignment_histories() {
  return default_unary_function_both_directions<mpq_class, 1>();
}

/*!
  \brief Check named finite unary functions under each function default.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000907
*/
bool
default_rational_truncation_assignment_histories() {
  return default_unary_function_both_directions<mpq_class, 2>();
}

/*!
  \brief Check named finite unary functions under each function default.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000907
*/
bool
default_integer_absolute_assignment_owns_values() {
  return default_unary_function_both_directions<mpz_class, 3>();
}

/*!
  \brief Check named finite unary functions under each function default.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000907
*/
bool
default_rational_absolute_assignment_owns_values() {
  return default_unary_function_both_directions<mpq_class, 3>();
}

/*!
  \brief Check named finite unary functions under each function default.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000907
*/
bool
default_integer_negation_assignment_histories() {
  return default_unary_function_both_directions<mpz_class, 4>();
}

/*!
  \brief Check named finite unary functions under each function default.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000907
*/
bool
default_rational_negation_assignment_histories() {
  return default_unary_function_both_directions<mpq_class, 4>();
}

/*!
  \brief Check named rational accumulation against literal exact products.
  \tparam Direction Compile-time rounding direction selected by the control.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000910
*/
template <Rounding_Dir Direction>
bool
default_rational_accumulation_models() {
  using Number =
    Checked_Number<mpq_class, Default_Function_Policy<Direction>>;
  for (int a : {-13, 0, 17}) {
    for (int b : {-7, 0, 11}) {
      for (int c : {-5, 0, 19}) {
        const mpq_class initial = default_function_literal(a, 3);
        const mpq_class left = default_function_literal(b, 5);
        const mpq_class right = default_function_literal(c, 8);
        const Number y(left, ROUND_NOT_NEEDED), z(right, ROUND_NOT_NEEDED);
        Number accumulator(initial, ROUND_NOT_NEEDED);
        const mpq_class sum = initial + left * right;
        const mpq_class difference = initial - left * right;
        add_mul_assign(accumulator, y, z);
        if (accumulator.raw_value() != sum || y.raw_value() != left ||
            z.raw_value() != right) {
          return false;
        }
        sub_mul_assign(accumulator, y, z);
        if (accumulator.raw_value() != initial) {
          return false;
        }
        sub_mul_assign(accumulator, y, z);
        if (accumulator.raw_value() != difference || y.raw_value() != left ||
            z.raw_value() != right) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check named rational accumulation against literal exact products.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000910
*/
bool
default_rational_accumulation_assignment_histories() {
  return default_rational_accumulation_models<ROUND_DOWN>() &&
         default_rational_accumulation_models<ROUND_UP>();
}

/*!
  \brief Check named finite remainders against literal truncation values.
  \tparam Direction Compile-time rounding direction selected by the control.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000908
*/
template <Rounding_Dir Direction>
bool
default_integer_remainder_models() {
  using Number =
    Checked_Number<mpz_class, Default_Function_Policy<Direction>>;
  const mpz_class scale = (mpz_class(1) << 257) + 9;
  for (int n : {-31, -7, -1, 0, 1, 7, 31}) {
    for (int d : {-11, -3, -1, 1, 3, 11}) {
      const mpz_class numerator = n * scale;
      const mpz_class denominator = d;
      mpz_class q, r;
      mpz_tdiv_qr(q.get_mpz_t(), r.get_mpz_t(), numerator.get_mpz_t(),
                  denominator.get_mpz_t());
      if (numerator != q * denominator + r || abs(r) >= abs(denominator) ||
          (r != 0 && sgn(r) != sgn(numerator))) {
        return false;
      }
      const Number donor(numerator, ROUND_NOT_NEEDED),
        divisor(denominator, ROUND_NOT_NEEDED);
      Number result(mpz_class(41), ROUND_NOT_NEEDED);
      rem_assign(result, donor, divisor);
      if (result.raw_value() != r || donor.raw_value() != numerator ||
          divisor.raw_value() != denominator) {
        return false;
      }
      if (assign_r(result, mpz_class(43), ROUND_NOT_NEEDED) != V_EQ ||
          donor.raw_value() != numerator ||
          divisor.raw_value() != denominator) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check named finite remainders against literal truncation values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000908
*/
bool
default_integer_remainder_assignment_models() {
  return default_integer_remainder_models<ROUND_DOWN>() &&
         default_integer_remainder_models<ROUND_UP>();
}

/*!
  \brief Check named divisor functions against exact finite identities.
  \tparam Direction Compile-time rounding direction selected by the control.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000909
*/
template <Rounding_Dir Direction>
bool
default_integer_gcd_lcm_bezout_models() {
  using Number =
    Checked_Number<mpz_class, Default_Function_Policy<Direction>>;
  const mpz_class scale = (mpz_class(1) << 131) + 7;
  for (int a : {1, 6, 35, 144}) {
    for (int b : {1, 10, 49, 233}) {
      const mpz_class left = a * scale, right = b * scale;
      mpz_class expected_gcd;
      mpz_gcd(expected_gcd.get_mpz_t(), left.get_mpz_t(), right.get_mpz_t());
      const mpz_class expected_lcm = left / expected_gcd * right;
      const Number y(left, ROUND_NOT_NEEDED), z(right, ROUND_NOT_NEEDED);
      Number g(mpz_class(0), ROUND_NOT_NEEDED),
        l(mpz_class(0), ROUND_NOT_NEEDED);
      Number s(mpz_class(0), ROUND_NOT_NEEDED),
        t(mpz_class(0), ROUND_NOT_NEEDED);
      gcd_assign(g, y, z);
      lcm_assign(l, y, z);
      if (g.raw_value() != expected_gcd || l.raw_value() != expected_lcm) {
        return false;
      }
      gcdext_assign(g, s, t, y, z);
      if (g.raw_value() != expected_gcd ||
          s.raw_value() * left + t.raw_value() * right != expected_gcd ||
          y.raw_value() != left || z.raw_value() != right) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check named divisor functions against exact finite identities.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000909
*/
bool
default_integer_gcd_lcm_bezout_assignment_models() {
  return default_integer_gcd_lcm_bezout_models<ROUND_DOWN>() &&
         default_integer_gcd_lcm_bezout_models<ROUND_UP>();
}

/*!
  \brief Check named binary-scale functions against exact rational values.
  \tparam Direction Compile-time rounding direction selected by the control.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000911
*/
template <Rounding_Dir Direction>
bool
default_rational_binary_scaling_models() {
  using Number =
    Checked_Number<mpq_class, Default_Function_Policy<Direction>>;
  for (int n : {-19, 0, 23}) {
    for (unsigned exponent : {0U, 1U, 17U, 257U}) {
      const mpq_class exact = default_function_literal(n, 7);
      const mpz_class factor = mpz_class(1) << exponent;
      const mpq_class product = exact * factor, quotient = exact / factor;
      const Number source(exact, ROUND_NOT_NEEDED);
      Number enlarged(mpq_class(0), ROUND_NOT_NEEDED),
        reduced(mpq_class(0), ROUND_NOT_NEEDED);
      mul_2exp_assign(enlarged, source, exponent);
      div_2exp_assign(reduced, source, exponent);
      if (enlarged.raw_value() != product ||
          reduced.raw_value() != quotient || source.raw_value() != exact) {
        return false;
      }
      Number restored(mpq_class(0), ROUND_NOT_NEEDED);
      div_2exp_assign(restored, enlarged, exponent);
      if (restored.raw_value() != exact || enlarged.raw_value() != product) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check named binary-scale functions against exact rational values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000911
*/
bool
default_rational_power_of_two_assignment_histories() {
  return default_rational_binary_scaling_models<ROUND_DOWN>() &&
         default_rational_binary_scaling_models<ROUND_UP>();
}

/*!
  \brief Check named numerical function faults and reusable destination
    state.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-001715
*/
bool
default_checked_function_errors_and_recovery() {
  using Number =
    Checked_Number<mpz_class, Default_Function_Policy<ROUND_DOWN>>;
  const Number seven(mpz_class(7), ROUND_NOT_NEEDED),
    zero(mpz_class(0), ROUND_NOT_NEEDED);
  const Number negative(mpz_class(-1), ROUND_NOT_NEEDED);
  Number nan(mpz_class(0), ROUND_NOT_NEEDED);
  if (result_class(assign_r(nan, NOT_A_NUMBER, ROUND_IGNORE)) != VC_NAN ||
      !is_not_a_number(nan)) {
    return false;
  }
  for (unsigned operation = 0; operation != 3; ++operation) {
    Number result(mpz_class(29), ROUND_NOT_NEEDED);
    bool rejected = false;
    try {
      if (operation == 0) {
        rem_assign(result, seven, zero);
      } else if (operation == 1) {
        sqrt_assign(result, negative);
      } else {
        abs_assign(result, nan);
      }
    } catch (const std::domain_error&) {
      rejected = true;
    }
    // Inspect only the specified NaN class after failure, then restore the
    // object before reading its ordinary payload.
    if (!rejected || !is_not_a_number(result) ||
        assign_r(result, mpz_class(31), ROUND_NOT_NEEDED) != V_EQ ||
        result.raw_value() != 31 || seven.raw_value() != 7 ||
        zero.raw_value() != 0 || negative.raw_value() != -1 ||
        !is_not_a_number(nan)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief This policy retains the same finite rounding semantics while
    declining the optional hardware-inexact observation used to sharpen
    Result relations.
  \tparam T Scalar or control type selected for this verification family.
  \tparam Observe_Inexact Whether the selected policy observes native inexact
    status.
  @verifies PPL-SPEC-000484
  @verifies PPL-SPEC-000523
*/
template <typename T, bool Observe_Inexact>
struct Relation_Observation_Policy : Arithmetic_Policy<T, true, true> {
  static constexpr bool check_fpu_inexact = Observe_Inexact;
};

#if PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE)

/*!
  \brief Compare native payloads and result relations with exact finite
    bounds.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \param exact Exact rational or integer reference value.
  \param dir Rounding request passed to the numerical operation.
  \param result Numerical result code produced by the selected operation.
  \param nearest Independent nearest native representable value.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000484
  @verifies PPL-SPEC-000523
*/
template <typename T>
bool
finite_policy_bound(T value, const mpq_class& exact, Rounding_Dir dir,
                    Result result, bool nearest) {
  if (!std::isfinite(value) || result_class(result) != VC_NORMAL) {
    return false;
  }
  const mpq_class actual = exact_value(value);
  const Result_Relation truth = exact < actual   ? VR_LT
                                : exact > actual ? VR_GT
                                                 : VR_EQ;
  if ((result_relation(result) & truth) != truth ||
      (round_down(dir) && actual > exact) ||
      (round_up(dir) && actual < exact)) {
    return false;
  }
  if (nearest && actual != exact) {
    const T toward = round_down(dir) ? std::numeric_limits<T>::infinity()
                                     : -std::numeric_limits<T>::infinity();
    const T neighbor = std::nextafter(value, toward);
    if (!std::isfinite(neighbor) ||
        (round_down(dir) && exact >= exact_value(neighbor)) ||
        (round_up(dir) && exact <= exact_value(neighbor))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Compare native payloads and result relations with exact finite
    bounds.
  \tparam T Scalar or control type selected for this verification family.
  \tparam Observe_Inexact Whether the selected policy observes native inexact
    status.
  \param operation Operation index selected by the independent model.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \param exact Exact rational or integer reference value.
  \param aliases Whether to exercise the supported output/source aliases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000484
  @verifies PPL-SPEC-000523
*/
template <typename T, bool Observe_Inexact>
bool
finite_policy_binary_cell(unsigned operation, T x, T y,
                          const mpq_class& exact, bool aliases = false) {
  using Number =
    Checked_Number<T, Relation_Observation_Policy<T, Observe_Inexact>>;
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    for (bool strict : {false, true}) {
      const Rounding_Dir dir =
        strict ? direction | ROUND_STRICT_RELATION : direction;
      for (unsigned alias = 0; alias != (aliases ? 3U : 1U); ++alias) {
        Number left, right, output;
        left.raw_value() = x;
        right.raw_value() = y;
        output.raw_value() = T(19);
        Number& result_value = alias == 1   ? left
                               : alias == 2 ? right
                                            : output;
        const auto saved = fpu_get_rounding_direction();
        const Result result =
          operation == 0   ? add_assign_r(result_value, left, right, dir)
          : operation == 1 ? sub_assign_r(result_value, left, right, dir)
          : operation == 2 ? mul_assign_r(result_value, left, right, dir)
                           : div_assign_r(result_value, left, right, dir);
        if (fpu_get_rounding_direction() != saved ||
            !finite_policy_bound(result_value.raw_value(), exact, dir, result,
                                 true) ||
            (alias != 1 && left.raw_value() != x) ||
            (alias != 2 && right.raw_value() != y)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check finite native binary bounds under each inexact-observation
    policy.
  \tparam T Scalar or control type selected for this verification family.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename T>
bool
finite_policy_binary_family(unsigned family) {
  if constexpr (std::numeric_limits<T>::radix != 2) {
    return true;
  }
  const T e = std::numeric_limits<T>::epsilon();
  const T half = e / T(2);
  const T power = std::ldexp(T(1), std::numeric_limits<T>::digits);

  struct Cell {
    T x;
    T y;
    unsigned operation;
  };

  std::vector<Cell> cells;
  switch (family) {
  case 0:
    cells.push_back({T(1), half, 0});
    cells.push_back({T(-1), -half, 0});
    break;
  case 1:
    cells.push_back({power, T(1), 0});
    cells.push_back({-power, T(-1), 0});
    cells.push_back({power, T(-1), 0});
    break;
  case 2:
    cells.push_back({T(1) + e, T(1), 1});
    cells.push_back({T(-1), -(T(1) + e), 1});
    break;
  case 3:
    cells.push_back({T(1), -half, 1});
    cells.push_back({T(-1), half, 1});
    cells.push_back({half, T(1), 1});
    break;
  case 4:
    cells.push_back({T(1) + e, T(1) - e, 2});
    cells.push_back({-(T(1) + e), T(1) - e, 2});
    break;
  case 5:
    cells.push_back({T(1), T(3), 3});
    cells.push_back({T(-1), T(3), 3});
    cells.push_back({T(1), T(-3), 3});
    cells.push_back({T(3), T(1), 3});
    break;
  default:
    // Every operation also exercises left- and right-destination aliases.
    for (unsigned operation = 0; operation != 4; ++operation) {
      cells.push_back({T(7) / T(4), T(-5) / T(8), operation});
    }
    break;
  }
  for (const Cell& c : cells) {
    const mpq_class x = exact_value(c.x), y = exact_value(c.y);
    mpq_class exact;
    switch (c.operation) {
    case 0:
      exact = x + y;
      break;
    case 1:
      exact = x - y;
      break;
    case 2:
      exact = x * y;
      break;
    default:
      exact = x / y;
      break;
    }
    if (!finite_policy_binary_cell<T, false>(c.operation, c.x, c.y, exact,
                                             family == 6) ||
        !finite_policy_binary_cell<T, true>(c.operation, c.x, c.y, exact,
                                            family == 6)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check finite native root bounds and observation-dependent relations.
  \tparam T Scalar or control type selected for this verification family.
  \tparam Observe_Inexact Whether the selected policy observes native inexact
    status.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000501
*/
template <typename T, bool Observe_Inexact>
bool
finite_policy_sqrt_family() {
  using Number =
    Checked_Number<T, Relation_Observation_Policy<T, Observe_Inexact>>;
  const T e = std::numeric_limits<T>::epsilon();
  for (T x : {T(2), T(9), T(1) - e / T(2)}) {
    Number input, output;
    input.raw_value() = x;
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
      const Rounding_Dir dir = direction | ROUND_STRICT_RELATION;
      const auto saved = fpu_get_rounding_direction();
      const Result r = sqrt_assign_r(output, input, dir);
      const T value = output.raw_value();
      if (fpu_get_rounding_direction() != saved || value < 0 ||
          !std::isfinite(value) || result_class(r) != VC_NORMAL) {
        return false;
      }
      const mpq_class actual = exact_value(value), exact = exact_value(x);
      const mpq_class square = actual * actual;
      const Result_Relation truth = square < exact   ? VR_GT
                                    : square > exact ? VR_LT
                                                     : VR_EQ;
      if ((result_relation(r) & truth) != truth ||
          (round_down(dir) && square > exact) ||
          (round_up(dir) && square < exact) || input.raw_value() != x) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check native finite accumulation with exact rational product models.
  \tparam T Scalar or control type selected for this verification family.
  \tparam Observe_Inexact Whether the selected policy observes native inexact
    status.
  \param subtract Select subtraction rather than addition.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename T, bool Observe_Inexact>
bool
finite_policy_accumulation_family(bool subtract) {
  using Number =
    Checked_Number<T, Relation_Observation_Policy<T, Observe_Inexact>>;
  const T e = std::numeric_limits<T>::epsilon();
  for (T accumulator : {T(1), T(-1), e}) {
    const T x = T(1) + e, y = T(1) - e;
    const mpq_class product = exact_value(x) * exact_value(y);
    mpq_class exact = exact_value(accumulator);
    if (subtract) {
      exact -= product;
    } else {
      exact += product;
    }
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
      Number left, right, output;
      left.raw_value() = x;
      right.raw_value() = y;
      output.raw_value() = accumulator;
      const Rounding_Dir dir = direction | ROUND_STRICT_RELATION;
      const auto saved = fpu_get_rounding_direction();
      const Result r = subtract ? sub_mul_assign_r(output, left, right, dir)
                                : add_mul_assign_r(output, left, right, dir);
      if (fpu_get_rounding_direction() != saved ||
          !finite_policy_bound(output.raw_value(), exact, dir, r, false) ||
          left.raw_value() != x || right.raw_value() != y) {
        return false;
      }
    }
  }
  return true;
}

#endif // PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE)

/*!
  \brief Run finite numerical families under each inexact-observation policy.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
  @verifies PPL-SPEC-000501
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
bool
finite_observation_policy_family(unsigned family) {
  (void)family;
  bool result = true;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  if (family < 7) {
    result = finite_policy_binary_family<float>(family) && result;
  } else if (family == 7) {
    result = finite_policy_sqrt_family<float, false>() &&
             finite_policy_sqrt_family<float, true>() && result;
  } else {
    result = finite_policy_accumulation_family<float, false>(family == 9) &&
             finite_policy_accumulation_family<float, true>(family == 9) &&
             result;
  }
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  if (family < 7) {
    result = finite_policy_binary_family<double>(family) && result;
  } else if (family == 7) {
    result = finite_policy_sqrt_family<double, false>() &&
             finite_policy_sqrt_family<double, true>() && result;
  } else {
    result = finite_policy_accumulation_family<double, false>(family == 9) &&
             finite_policy_accumulation_family<double, true>(family == 9) &&
             result;
  }
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  return result;
}

/*!
  \brief Check native sum and difference bounds at exact rounding seams.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000484
*/
bool
inexact_observation_policy_addition_halfway() {
  return finite_observation_policy_family(0);
}

/*!
  \brief Check native sum and difference bounds at exact rounding seams.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000484
*/
bool
inexact_observation_policy_addition_integer_seams() {
  return finite_observation_policy_family(1);
}

/*!
  \brief Check native sum and difference bounds at exact rounding seams.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000484
*/
bool
inexact_observation_policy_subtraction_cancellation() {
  return finite_observation_policy_family(2);
}

/*!
  \brief Check native sum and difference bounds at exact rounding seams.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000484
*/
bool
inexact_observation_policy_subtraction_binade_edges() {
  return finite_observation_policy_family(3);
}

/*!
  \brief Check native products against exact quadratic residuals.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000484
*/
bool
inexact_observation_policy_multiplication_quadratic_residuals() {
  return finite_observation_policy_family(4);
}

/*!
  \brief Check native division against exact nondyadic rational values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
bool
inexact_observation_policy_division_nondyadic_bounds() {
  return finite_observation_policy_family(5);
}

/*!
  \brief Check finite native binary operations at supported output aliases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
bool
inexact_observation_policy_binary_destination_aliases() {
  return finite_observation_policy_family(6);
}

/*!
  \brief Check native root bounds using independent squared values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000501
*/
bool
inexact_observation_policy_square_root_squared_oracles() {
  return finite_observation_policy_family(7);
}

/*!
  \brief Check native finite accumulated products and result relations.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
bool
inexact_observation_policy_accumulated_finite_products() {
  return finite_observation_policy_family(8);
}

/*!
  \brief Check native finite accumulated products and result relations.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
bool
inexact_observation_policy_subtracted_finite_products() {
  return finite_observation_policy_family(9);
}

} // namespace

#undef PPL_TEST_UNUSED_WITHOUT_NATIVE_FP

BEGIN_MAIN
DO_TEST(floating_accumulations);
DO_TEST(integer_divisions);
DO_TEST(rational_extended_order);
DO_TEST(rational_extended_reflections);
DO_TEST(rational_extended_integral_rounding);
DO_TEST(rational_extended_addition);
DO_TEST(rational_extended_subtraction);
DO_TEST(rational_extended_products);
DO_TEST(rational_extended_quotients);
DO_TEST(rational_extended_quotient_causes);
DO_TEST(rational_extended_integer_quotients);
DO_TEST(rational_extended_accumulations);
DO_TEST(rational_extended_binary_scaling);
DO_TEST(rational_extended_square_roots);
DO_TEST(quad_short_mantissas);
DO_TEST(rational_checked_remainder_signs);
DO_TEST(rational_checked_remainder_aliases);
DO_TEST(rational_checked_remainder_infinite_divisors);
DO_TEST(rational_checked_remainder_infinite_dividends);
DO_TEST(rational_checked_remainder_nan_operands);
DO_TEST(rational_checked_remainder_zero_divisors);
DO_TEST(rational_signed_modulus_cells);
DO_TEST(rational_unsigned_modulus_cells);
DO_TEST(rational_signed_modulus_boundaries);
DO_TEST(rational_signed_modulus_specials);
DO_TEST(rational_unsigned_modulus_specials);
DO_TEST(extended_gmp_assignment_specials);
DO_TEST(extended_gmp_assignment_rounding);
DO_TEST(extended_gmp_construction_roundtrips);
DO_TEST(extended_bounded_integer_saturation);
DO_TEST(extended_bounded_integer_unrepresentable);
DO_TEST(extended_finite_destinations_nan);
DO_TEST(extended_native_fp_assignments);
DO_TEST(extended_integer_gcd_signs_and_zero);
DO_TEST(extended_integer_gcd_nan_operands);
DO_TEST(extended_integer_lcm_signs_and_zero);
DO_TEST(extended_integer_lcm_nan_operands);
DO_TEST(extended_integer_bezout_identities);
DO_TEST(extended_integer_bezout_nan_operands);
DO_TEST(rational_sqrt_exact_reciprocal_roots);
DO_TEST(rational_sqrt_reciprocal_irrational_bounds);
DO_TEST(rational_sqrt_direct_irrational_bounds_and_relations);
DO_TEST(rational_sqrt_precision_refines_enclosures);
DO_TEST(rational_sqrt_zero_and_unit_precisions);
DO_TEST(rational_sqrt_large_exact_scaling);
DO_TEST(extended_integer_exact_directed_quotients);
DO_TEST(extended_integer_inexact_directed_quotients);
DO_TEST(extended_integer_zero_dividends_and_zero_divisors);
DO_TEST(extended_integer_division_special_operands);
DO_TEST(extended_integer_directed_quotient_aliases);
DO_TEST(extended_integer_large_directed_quotients);
DO_TEST(rational_selective_finite_classification);
DO_TEST(integer_selective_finite_classification);
DO_TEST(rational_selective_special_classification);
DO_TEST(integer_selective_special_classification);
DO_TEST(rational_zero_left_add_accumulation_causes);
DO_TEST(rational_zero_left_sub_accumulation_causes);
DO_TEST(rational_sqrt_reciprocal_strict_exact_division);
DO_TEST(rational_sqrt_reciprocal_strict_inexact_division);
DO_TEST(rational_sqrt_reciprocal_nonstrict_exact_division);
DO_TEST(rational_sqrt_reciprocal_nonstrict_inexact_division);
DO_TEST(rational_sqrt_reciprocal_exact_relation_controls);
DO_TEST(rational_sqrt_zero_relation_controls);
DO_TEST(rational_sqrt_direct_relation_controls);
DO_TEST(rational_sqrt_ignore_relation_controls);
DO_TEST(direct_scalar_add_sub_tie_and_cancellation);
DO_TEST(direct_scalar_product_near_one);
DO_TEST(division_at_subnormal_halfway);
DO_TEST(direct_native_square_root_brackets);
DO_TEST(finite_power_of_two_scaling_boundaries);
DO_TEST(supported_native_narrowing_halfway);
DO_TEST(direct_scalar_nonfinite_causes);
DO_TEST(signed_zero_rounding_and_unary_histories);
DO_TEST(checked_native_finite_integer_classification);
DO_TEST(checked_gmp_finite_integer_classification);
DO_TEST(checked_integer_nan_classification_and_restore);
DO_TEST(extended_integer_absolute_zero_and_signs);
DO_TEST(extended_integer_absolute_multiple_limbs);
DO_TEST(production_rational_literal_construction);
DO_TEST(production_integer_literal_construction);
DO_TEST(production_rational_nonfinite_construction);
DO_TEST(production_integer_nonfinite_construction);
DO_TEST(production_rational_cross_policy_construction);
DO_TEST(production_integer_cross_policy_construction);
DO_TEST(production_explicit_result_restoration);
DO_TEST(debug_rational_literal_construction);
DO_TEST(debug_integer_literal_construction);
DO_TEST(debug_rational_nonfinite_construction);
DO_TEST(debug_integer_nonfinite_construction);
DO_TEST(debug_rational_cross_policy_construction);
DO_TEST(debug_integer_cross_policy_construction);
DO_TEST(debug_explicit_result_restoration);
DO_TEST(signed_checked_extended_total_order);
DO_TEST(unsigned_checked_extended_total_order);
DO_TEST(gmp_integer_checked_extended_total_order);
DO_TEST(gmp_rational_checked_extended_total_order);
DO_TEST(signed_native_sentinel_less_equal_and_cmp);
DO_TEST(unsigned_native_sentinel_less_equal_and_cmp);
DO_TEST(signed_nan_payload_is_unordered);
DO_TEST(unsigned_nan_payload_is_unordered);
DO_TEST(production_debug_integer_order_consistency);
DO_TEST(production_debug_rational_order_consistency);
DO_TEST(signed_native_owned_extended_swaps);
DO_TEST(unsigned_native_owned_extended_swaps);
DO_TEST(gmp_integer_owned_extended_swaps);
DO_TEST(gmp_rational_owned_extended_swaps);
DO_TEST(supported_fp_checked_extended_total_order);
DO_TEST(supported_fp_owned_extended_swaps);
DO_TEST(integer_sqrt_literal_square_neighbors);
DO_TEST(integer_sqrt_large_square_neighbors);
DO_TEST(integer_sqrt_ignored_floor_brackets);
DO_TEST(integer_sqrt_exact_unneeded_cells);
DO_TEST(integer_sqrt_negative_nan_recovery);
DO_TEST(integer_sqrt_infinite_nan_operands);
DO_TEST(integer_integral_rounding_large_identities);
DO_TEST(integer_integral_rounding_specials);
DO_TEST(rational_integral_rounding_literal_cells);
DO_TEST(rational_integral_rounding_large_cells);
DO_TEST(rational_truncation_near_zero_histories);
DO_TEST(rational_integer_quotients_large_scales);
DO_TEST(rational_integer_quotient_zero_recovery);
DO_TEST(integer_exact_large_factor_quotients);
DO_TEST(irrational_precision_api_extrema);
DO_TEST(irrational_precision_rejection_and_scope_histories);
DO_TEST(rational_interval_plus_scalar_owned_result);
DO_TEST(rational_scalar_plus_interval_owned_result);
DO_TEST(rational_interval_plus_interval_owned_result);
DO_TEST(rational_interval_minus_scalar_owned_result);
DO_TEST(rational_scalar_minus_interval_owned_result);
DO_TEST(rational_interval_minus_interval_owned_result);
DO_TEST(rational_interval_times_scalar_owned_result);
DO_TEST(rational_scalar_times_interval_owned_result);
DO_TEST(rational_interval_times_interval_owned_result);
DO_TEST(rational_interval_over_scalar_owned_result);
DO_TEST(rational_scalar_over_interval_owned_result);
DO_TEST(rational_interval_over_interval_owned_result);
DO_TEST(rational_interval_compound_result_identity);
DO_TEST(rational_interval_owned_results_survive_source_mutation);
DO_TEST(rational_interval_empty_return_value_propagation);
DO_TEST(rational_interval_return_value_translation_histories);
DO_TEST(default_rational_floor_assignment_histories);
DO_TEST(default_rational_ceiling_assignment_histories);
DO_TEST(default_rational_truncation_assignment_histories);
DO_TEST(default_integer_absolute_assignment_owns_values);
DO_TEST(default_rational_absolute_assignment_owns_values);
DO_TEST(default_integer_negation_assignment_histories);
DO_TEST(default_rational_negation_assignment_histories);
DO_TEST(default_rational_accumulation_assignment_histories);
DO_TEST(default_integer_remainder_assignment_models);
DO_TEST(default_integer_gcd_lcm_bezout_assignment_models);
DO_TEST(default_rational_power_of_two_assignment_histories);
DO_TEST(default_checked_function_errors_and_recovery);
DO_TEST(inexact_observation_policy_addition_halfway);
DO_TEST(inexact_observation_policy_addition_integer_seams);
DO_TEST(inexact_observation_policy_subtraction_cancellation);
DO_TEST(inexact_observation_policy_subtraction_binade_edges);
DO_TEST(inexact_observation_policy_multiplication_quadratic_residuals);
DO_TEST(inexact_observation_policy_division_nondyadic_bounds);
DO_TEST(inexact_observation_policy_binary_destination_aliases);
DO_TEST(inexact_observation_policy_square_root_squared_oracles);
DO_TEST(inexact_observation_policy_accumulated_finite_products);
DO_TEST(inexact_observation_policy_subtracted_finite_products);
END_MAIN

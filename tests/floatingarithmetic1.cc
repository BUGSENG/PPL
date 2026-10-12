/* Test floating multiply-accumulate and integer division contracts.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include <cfenv>
#include <cmath>
#include <limits>
#include <initializer_list>
#include <utility>
#include <vector>

// Keep optional native helpers available without warnings when no native
// floating-point type satisfies the configured support requirements.
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#define PPL_TEST_UNUSED_WITHOUT_NATIVE_FP
#else // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
#define PPL_TEST_UNUSED_WITHOUT_NATIVE_FP [[maybe_unused]]
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

namespace {

template <typename T, bool Add, bool Sub, bool Mul_Zero = true>
struct Arithmetic_Policy : public Check_Overflow_Policy<T> {
  static const bool check_inf_add_inf = Add;
  static const bool check_inf_sub_inf = Sub;
  static const bool check_inf_mul_zero = Mul_Zero;
  static const bool check_inf_div_inf = true;
  static const bool check_div_zero = true;
};

template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP mpq_class exact_value(T value) {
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
  }
  else {
    result.get_den() <<= static_cast<unsigned>(digits - exponent);
  }
  result.canonicalize();
  return result;
}

template <typename T, bool Add, bool Sub, bool Mul_Zero>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool check_accumulations() {
  typedef Arithmetic_Policy<T, Add, Sub, Mul_Zero> Policy;
  const T infinity = std::numeric_limits<T>::infinity();
  const T nan = std::numeric_limits<T>::quiet_NaN();
  const T operands[] = {T(0), -T(0), T(2), T(-2), infinity, -infinity, nan};
  for (bool subtract : {false, true}) {
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                             ROUND_NOT_NEEDED,
                             ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION}) {
      for (T accumulator : operands) {
        for (T x : operands) {
          for (T y : operands) {
            Result cause = V_EQ;
            if (Mul_Zero && ((x == 0 && std::isinf(y))
                            || (y == 0 && std::isinf(x)))) {
              cause = V_INF_MUL_ZERO;
            }
            else if (std::isinf(accumulator)
                     && ((std::isinf(x) && y != 0 && !std::isnan(y))
                         || (std::isinf(y) && x != 0 && !std::isnan(x)))) {
              const bool product_negative = std::signbit(x) != std::signbit(y);
              const bool accumulator_negative = std::signbit(accumulator);
              if (!subtract && Add
                  && product_negative != accumulator_negative) {
                cause = V_INF_ADD_INF;
              }
              if (subtract && Sub
                  && product_negative == accumulator_negative) {
                cause = V_INF_SUB_INF;
              }
            }
            const bool expected_nan = cause != V_EQ
              || std::isnan(accumulator) || std::isnan(x) || std::isnan(y)
              || ((x == 0 && std::isinf(y)) || (y == 0 && std::isinf(x)))
              || (std::isinf(accumulator)
                  && ((std::isinf(x) && y != 0) || (std::isinf(y) && x != 0))
                  && ((std::signbit(x) != std::signbit(y))
                      == (subtract ? std::signbit(accumulator)
                                   : !std::signbit(accumulator))));
            for (bool extended : {false, true}) {
              T output = accumulator;
              const Result result = subtract
                ? (extended ? Checked::sub_mul_ext<Policy, Policy, Policy>
                                (output, x, y, dir)
                            : Checked::sub_mul_float<Policy, Policy, Policy>
                                (output, x, y, dir))
                : (extended ? Checked::add_mul_ext<Policy, Policy, Policy>
                                (output, x, y, dir)
                            : Checked::add_mul_float<Policy, Policy, Policy>
                                (output, x, y, dir));
              if (std::isnan(output) != expected_nan
                  || (expected_nan && result != (cause == V_EQ ? V_NAN : cause))) {
                nout << "accumulation cause mismatch: subtract=" << subtract
                     << ", extended=" << extended << ", dir=" << dir
                     << ", result=" << result << ", cause=" << cause << endl;
                return false;
              }
              if (!expected_nan) {
                const Result expected_relation = round_not_requested(dir)
                  ? V_LGE : round_strict_relation(dir) ? V_EQ
                    : round_up(dir) ? V_LE : V_GE;
                if (result != expected_relation) {
                  return false;
                }
                if (!std::isinf(accumulator) && !std::isinf(x) && !std::isinf(y)
                    && output != accumulator + (subtract ? -x*y : x*y)) {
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
    const Result result = subtract
      ? sub_mul_assign_r(value, value, value, ROUND_CHECK)
      : add_mul_assign_r(value, value, value, ROUND_CHECK);
    if (result != V_EQ || value.raw_value() != (subtract ? -6 : 12)) {
      return false;
    }
    value.raw_value() = infinity;
    const T factor = subtract ? T(1) : T(-1);
    const Result alias_result = subtract
      ? Checked::sub_mul_ext<Policy, Policy, Policy>
          (value.raw_value(), value.raw_value(), factor, ROUND_UP)
      : Checked::add_mul_ext<Policy, Policy, Policy>
          (value.raw_value(), value.raw_value(), factor, ROUND_UP);
    const bool enabled = subtract ? Sub : Add;
    if (!std::isnan(value.raw_value())
        || alias_result != (enabled ? subtract ? V_INF_SUB_INF : V_INF_ADD_INF
                                    : V_NAN)) {
      return false;
    }
  }
  // A finite product can overflow before addition on a nonfused build.
  // It must never be diagnosed as an incompatible *infinite operand*.
  const T largest = std::numeric_limits<T>::max();
  T output = -infinity;
  const Result overflow = Checked::add_mul_float<Policy, Policy, Policy>
    (output, largest, T(2), ROUND_UP);
  if (overflow == V_INF_ADD_INF || overflow == V_INF_SUB_INF) {
    return false;
  }
  output = -largest;
  const Result cancellation = Checked::add_mul_float<Policy, Policy, Policy>
    (output, largest, T(2), ROUND_UP);
#if PPL_HAVE_DECL_FMAF && defined(FP_FAST_FMAF) \
  && !defined(__alpha) && !defined(__FreeBSD__)
  if (std::is_same<T, float>::value && output != largest) {
    return false;
  }
#endif // PPL_HAVE_DECL_FMAF && defined(FP_FAST_FMAF) && !defined(__alpha) && !defined(__FreeBSD__)
#if PPL_HAVE_DECL_FMA && defined(FP_FAST_FMA) \
  && !defined(__alpha) && !defined(__FreeBSD__)
  if (std::is_same<T, double>::value && output != largest) {
    return false;
  }
#endif // PPL_HAVE_DECL_FMA && defined(FP_FAST_FMA) && !defined(__alpha) && !defined(__FreeBSD__)
#if PPL_HAVE_DECL_FMAL && defined(FP_FAST_FMAL) \
  && !defined(__alpha) && !defined(__FreeBSD__)
  if (std::is_same<T, long double>::value && output != largest) {
    return false;
  }
#endif // PPL_HAVE_DECL_FMAL && defined(FP_FAST_FMAL) && !defined(__alpha) && !defined(__FreeBSD__)
  return cancellation != V_INF_ADD_INF && cancellation != V_INF_SUB_INF;
}

template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool integer_is_representable(const mpz_class& integer) {
  const mpz_class absolute = abs(integer);
  if (mpq_class(absolute) > exact_value(std::numeric_limits<T>::max())) {
    return false;
  }
  const unsigned bits = static_cast<unsigned>(mpz_sizeinbase(absolute.get_mpz_t(), 2));
  const unsigned digits = static_cast<unsigned>(std::numeric_limits<T>::digits);
  return bits <= digits
    || mpz_divisible_2exp_p(absolute.get_mpz_t(), bits - digits) != 0;
}

template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool check_integer_division(T x, T y) {
  typedef Arithmetic_Policy<T, true, true> Policy;
  const mpq_class quotient = exact_value(x) / exact_value(y);
  mpz_class integer;
  mpz_tdiv_q(integer.get_mpz_t(), quotient.get_num().get_mpz_t(),
              quotient.get_den().get_mpz_t());
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                           ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION,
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
          if (alias == 1) result = idiv_assign_r(value, value, y, dir);
          else if (alias == 2) result = idiv_assign_r(value, x, value, dir);
          else result = idiv_assign_r(value, x, y, dir);
          output = value.raw_value();
        }
        else {
          result = Checked::idiv_float<Policy, Policy, Policy>
            (output, alias == 1 ? output : x, alias == 2 ? output : y, dir);
        }
        const int comparison = std::isinf(output) ? output < 0 ? -1 : 1
          : cmp(exact_value(output), mpq_class(integer));
        const Result_Relation truth = comparison < 0 ? VR_GT
          : comparison > 0 ? VR_LT : VR_EQ;
        if ((result_relation(result) & truth) != truth
            || (round_down(dir) && comparison > 0)
            || (round_up(dir) && comparison < 0)
            || (integer == 0 && (output != 0
               || std::signbit(output) != (std::signbit(x) != std::signbit(y))))
          || (dir == ROUND_NOT_NEEDED && (comparison != 0 || result != V_EQ))
            || fpu_get_rounding_direction() != saved) {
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
          const T above = output == largest ? infinity
            : std::nextafter(output, infinity);
          const T below = output == -largest ? -infinity
            : std::nextafter(output, -infinity);
          if ((round_down(dir) && std::isfinite(above)
               && exact_value(above) <= integer)
              || (round_up(dir) && std::isfinite(below)
                  && exact_value(below) >= integer)) {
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

template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool check_divisions() {
  const T near_three = std::nextafter(T(3), T(4));
  const T near_one = std::nextafter(T(1), T(2));
  const T largest = std::numeric_limits<T>::max();
  const T smallest = std::numeric_limits<T>::min();
  const T denormal = std::numeric_limits<T>::denorm_min();
  const T integer_spacing = std::ldexp(T(1), std::numeric_limits<T>::digits);
  const T below_spacing = std::nextafter(integer_spacing, T(0));
  const T above_spacing = std::nextafter(integer_spacing,
                                       std::numeric_limits<T>::infinity());
  const T below_one = std::nextafter(T(1), T(0));
  for (int sign : {-1, 1}) {
    for (const auto& pair : {std::pair<T, T>(T(6), T(3)), {T(7), T(3)},
                             {T(1), T(3)}, {T(0), T(3)}, {-T(0), T(3)},
                             {near_three, near_one},
                             {integer_spacing, T(1)}, {largest, T(1)},
                             {below_spacing, T(1)}, {above_spacing, T(1)},
                             {below_spacing, near_one},
                             {integer_spacing, near_one},
                             {integer_spacing, below_one},
                             {above_spacing, near_one},
                             {largest, T(3)}, {largest, smallest},
                             {smallest, largest}}) {
      if (!check_integer_division(T(sign)*pair.first, pair.second)
          || !check_integer_division(T(sign)*pair.first, -pair.second)) {
        return false;
      }
    }
    if (denormal != 0
        && (!check_integer_division(T(sign)*denormal, T(3))
            || !check_integer_division(T(sign)*T(6)*denormal, T(3)*denormal)
            || !check_integer_division(T(sign)*T(7)*denormal, T(3)*denormal)
            || !check_integer_division(T(sign)*smallest, denormal)
            || !check_integer_division(T(sign)*largest, denormal))) {
      return false;
    }
  }
  typedef Arithmetic_Policy<T, true, true> Policy;
  const T infinity = std::numeric_limits<T>::infinity();
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
                           ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION}) {
    T output;
    if (Checked::idiv_float<Policy, Policy, Policy>(output, T(1), T(0), dir)
          != V_DIV_ZERO
        || !std::isnan(output)
        || Checked::idiv_float<Policy, Policy, Policy>
             (output, infinity, -infinity, dir) != V_INF_DIV_INF
        || !std::isnan(output)
        || Checked::idiv_float<Policy, Policy, Policy>
             (output, std::numeric_limits<T>::quiet_NaN(), T(1), dir) != V_NAN
        || !std::isnan(output)) {
      return false;
    }
    const Result nonfinite_relation = round_not_requested(dir) ? V_LGE
      : round_up(dir) ? V_LE : V_GE;
    if (Checked::idiv_float<Policy, Policy, Policy>
          (output, T(1), infinity, dir) != nonfinite_relation || output != 0) {
      return false;
    }
    for (int sign : {-1, 1}) {
      if (Checked::idiv_float<Policy, Policy, Policy>
            (output, T(sign)*infinity, T(1), dir) != nonfinite_relation
          || !std::isinf(output) || std::signbit(output) != (sign < 0)) {
        return false;
      }
    }
  }
  T alias = 6;
  if (idiv_assign_r(alias, alias, alias, ROUND_NOT_NEEDED) != V_EQ || alias != 1) {
    return false;
  }
  // Native public dispatch must instantiate, as well as the checked wrapper.
  return idiv_assign_r(alias, T(6), T(3), ROUND_NOT_NEEDED) == V_EQ && alias == 2;
}

template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool accumulations_for_type() {
  // Exercise the two cause flags independently, as well as together and
  // disabled; subtraction uses check_inf_sub_inf and V_INF_SUB_INF.
  return check_accumulations<T, true, true, true>()
    && check_accumulations<T, true, false, true>()
    && check_accumulations<T, false, true, true>()
    && check_accumulations<T, false, false, false>();
}

bool floating_accumulations() {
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

bool integer_divisions() {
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

void* (*original_allocate)(size_t);
void* (*original_reallocate)(void*, size_t, size_t);
void (*original_free)(void*, size_t);
unsigned long allocation_calls;

void* counted_allocate(size_t bytes) {
  ++allocation_calls;
  return original_allocate(bytes);
}

void* counted_reallocate(void* address, size_t old_bytes, size_t new_bytes) {
  ++allocation_calls;
  return original_reallocate(address, old_bytes, new_bytes);
}

class Count_GMP_Allocations {
public:
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP Count_GMP_Allocations() {
    mp_get_memory_functions(&original_allocate, &original_reallocate,
                           &original_free);
    // Delegate to the existing allocator family, including for objects that
    // outlive this scope. Restore all callbacks before test stream teardown.
    mp_set_memory_functions(counted_allocate, counted_reallocate, original_free);
  }
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP ~Count_GMP_Allocations() {
    mp_set_memory_functions(original_allocate, original_reallocate, original_free);
  }
};

template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool check_integer_division_allocations() {
  typedef Arithmetic_Policy<T, true, true> Policy;
  Count_GMP_Allocations count;
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
                           ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION}) {
    for (bool checked : {false, true}) {
      for (T numerator : {T(6), T(-6), T(0), -T(0)}) {
        volatile T dividend = numerator;
        volatile T divisor = 3;
        T output;
        Result result;
        const auto call = [&]() {
          if (checked) {
            Checked_Number<T, Policy> value;
            result = idiv_assign_r(value, T(dividend), T(divisor), dir);
            output = value.raw_value();
          }
          else {
            result = idiv_assign_r(output, T(dividend), T(divisor), dir);
          }
        };
        call();
        allocation_calls = 0;
        for (unsigned i = 0; i != 100; ++i) {
          call();
        }
        if (output != numerator / T(3)
            || std::signbit(output) != std::signbit(numerator)) {
          nout << "integer division allocation check value mismatch: dir="
               << dir << ", checked=" << checked << endl;
          return false;
        }
        if (allocation_calls != 0 || result != V_EQ) {
          nout << "integer division allocated: " << allocation_calls << endl;
          return false;
        }
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
        if (checked && numerator != 0 && round_strict_relation(dir)) {
          std::feraiseexcept(FE_INEXACT);
          call();
          if (result != V_EQ) {
            nout << "integer division inexact flag mismatch: dir=" << dir
                 << ", result=" << result << endl;
            return false;
          }
        }
#endif // PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
      }
    }
  }
  return true;
}

bool integer_division_allocations() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT
  result = result && check_integer_division_allocations<float>();
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  result = result && check_integer_division_allocations<double>();
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  result = result && check_integer_division_allocations<long double>();
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return result;
}


// GMP-backed checked numbers handle infinities outside native FP arithmetic.
// Every finite oracle below is a literal rational; error results are checked
// without inspecting the payload of a failed operation.
struct Extended_Arithmetic_Policy : Extended_Number_Policy {
  static constexpr bool check_inf_add_inf = true;
  static constexpr bool check_inf_sub_inf = true;
  [[maybe_unused]] static constexpr bool check_inf_mul_zero = true;
  static constexpr bool check_div_zero = true;
  static constexpr bool check_inf_div_inf = true;
  static constexpr bool check_sqrt_neg = true;
};
using Extended_Rational = Checked_Number<mpq_class, Extended_Arithmetic_Policy>;

Extended_Rational extended_rational(int numerator, unsigned denominator = 1) {
  return Extended_Rational(mpq_class(numerator, denominator), ROUND_NOT_NEEDED);
}

Extended_Rational extended_infinity(int sign) {
  Extended_Rational result;
  if (sign < 0)
    assign_r(result, MINUS_INFINITY, ROUND_NOT_NEEDED);
  else
    assign_r(result, PLUS_INFINITY, ROUND_NOT_NEEDED);
  return result;
}

Extended_Rational extended_nan() {
  Extended_Rational result;
  assign_r(result, NOT_A_NUMBER, ROUND_IGNORE);
  return result;
}

bool extended_result(const Extended_Rational& actual, Result result,
                     const Extended_Rational& expected, Result cause = V_EQ) {
  if (result_class(cause) == VC_NAN) {
    const bool ok = (result - V_UNREPRESENTABLE) == cause;
    if (!ok) nout << "extended error: result=" << result
                  << " expected cause=" << cause << '\n';
    return ok;
  }
  // Only inspect a payload after a successful representable result.
  const Result_Class expected_class = result_class(expected.classify());
  const bool ok = result_class(result) == expected_class
    && (result & V_UNREPRESENTABLE) == 0
    && result_relation(result) == VR_EQ
    && (expected_class == VC_NORMAL
        ? actual.raw_value() == expected.raw_value()
        : infinity_sign(actual) == infinity_sign(expected));
  if (!ok) nout << "extended exact result: result=" << result
                << " expected class=" << expected_class << '\n';
  return ok;
}

template <typename Operation>
bool extended_binary(Operation operation, const Extended_Rational& a,
                     const Extended_Rational& b,
                     const Extended_Rational& expected, Result cause = V_EQ) {
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
    Extended_Rational output = extended_rational(17, 5);
    const Result result = operation(output, a, b, dir);
    if (!extended_result(output, result, expected, cause)) return false;
  }
  return true;
}

template <typename Operation>
bool extended_unary(Operation operation, const Extended_Rational& value,
                    const Extended_Rational& expected, Result cause = V_EQ) {
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
    Extended_Rational output = extended_rational(17, 5);
    const Result result = operation(output, value, dir);
    if (!extended_result(output, result, expected, cause)) return false;
  }
  return true;
}

bool rational_extended_order() {
  const auto negative = extended_rational(-7, 3);
  const auto positive = extended_rational(7, 3);
  const auto zero = extended_rational(0);
  const auto minus = extended_infinity(-1), plus = extended_infinity(1);
  const auto nan = extended_nan();
  const std::vector<std::pair<Extended_Rational, int>> ordered{
    {minus, -2}, {negative, -1}, {zero, 0}, {positive, 1}, {plus, 2}};
  for (const auto& [a, left] : ordered) {
    if (sgn(a) != (left > 0) - (left < 0)) return false;
    Extended_Rational copy;
    if (!extended_result(copy, assign_r(copy, a, ROUND_NOT_NEEDED), a)) return false;
    for (const auto& [b, right] : ordered) {
      if ((a < b) != (left < right) || (a <= b) != (left <= right)
          || (a > b) != (left > right) || (a >= b) != (left >= right)
          || (a == b) != (left == right) || (a != b) != (left != right))
        return false;
    }
    if (a < nan || a <= nan || a > nan || a >= nan || a == nan
        || nan < a || nan <= a || nan > a || nan >= a || nan == a
        || !(a != nan) || !(nan != a)) return false;
  }
  Extended_Rational copy;
  if (!extended_result(copy, assign_r(copy, nan, ROUND_IGNORE), nan, V_NAN)) return false;
  return is_not_a_number(nan) && is_minus_infinity(minus)
    && is_plus_infinity(plus) && infinity_sign(zero) == 0;
}

bool rational_extended_reflections() {
  const auto negate = [](auto& out, const auto& x, Rounding_Dir dir) {
    return neg_assign_r(out, x, dir);
  };
  const auto absolute = [](auto& out, const auto& x, Rounding_Dir dir) {
    return abs_assign_r(out, x, dir);
  };
  for (int sign : {-1, 1}) {
    const auto infinity = extended_infinity(sign);
    if (!extended_unary(negate, infinity, extended_infinity(-sign))
        || !extended_unary(absolute, infinity, extended_infinity(1))
        || !extended_unary(negate, extended_rational(sign*7, 3),
                           extended_rational(-sign*7, 3))
        || !extended_unary(absolute, extended_rational(sign*7, 3),
                           extended_rational(7, 3))) return false;
  }
  return extended_unary(negate, extended_nan(), extended_nan(), V_NAN)
    && extended_unary(absolute, extended_nan(), extended_nan(), V_NAN);
}

bool rational_extended_integral_rounding() {
  const auto floor_op = [](auto& out, const auto& x, Rounding_Dir dir) {
    return floor_assign_r(out, x, dir);
  };
  const auto ceil_op = [](auto& out, const auto& x, Rounding_Dir dir) {
    return ceil_assign_r(out, x, dir);
  };
  const auto trunc_op = [](auto& out, const auto& x, Rounding_Dir dir) {
    return trunc_assign_r(out, x, dir);
  };
  if (!extended_unary(floor_op, extended_rational(7, 3), extended_rational(2))
      || !extended_unary(floor_op, extended_rational(-7, 3), extended_rational(-3))
      || !extended_unary(ceil_op, extended_rational(7, 3), extended_rational(3))
      || !extended_unary(ceil_op, extended_rational(-7, 3), extended_rational(-2))
      || !extended_unary(trunc_op, extended_rational(7, 3), extended_rational(2))
      || !extended_unary(trunc_op, extended_rational(-7, 3), extended_rational(-2)))
    return false;
  for (int sign : {-1, 1}) {
    const auto infinity = extended_infinity(sign);
    if (!extended_unary(floor_op, infinity, infinity)
        || !extended_unary(ceil_op, infinity, infinity)
        || !extended_unary(trunc_op, infinity, infinity)) return false;
  }
  return extended_unary(floor_op, extended_nan(), extended_nan(), V_NAN)
    && extended_unary(ceil_op, extended_nan(), extended_nan(), V_NAN)
    && extended_unary(trunc_op, extended_nan(), extended_nan(), V_NAN);
}

bool rational_extended_addition() {
  const auto add = [](auto& out, const auto& x, const auto& y, Rounding_Dir dir) {
    return add_assign_r(out, x, y, dir);
  };
  const auto finite = extended_rational(-5, 7);
  for (int sign : {-1, 1}) {
    const auto infinity = extended_infinity(sign);
    if (!extended_binary(add, infinity, finite, infinity)
        || !extended_binary(add, finite, infinity, infinity)
        || !extended_binary(add, infinity, infinity, infinity)
        || !extended_binary(add, infinity, extended_infinity(-sign),
                            extended_nan(), V_INF_ADD_INF)) return false;
  }
  return extended_binary(add, finite, extended_rational(3, 7), extended_rational(-2, 7))
    && extended_binary(add, extended_nan(), finite, extended_nan(), V_NAN)
    && extended_binary(add, finite, extended_nan(), extended_nan(), V_NAN);
}

bool rational_extended_subtraction() {
  const auto subtract = [](auto& out, const auto& x, const auto& y, Rounding_Dir dir) {
    return sub_assign_r(out, x, y, dir);
  };
  const auto finite = extended_rational(-5, 7);
  for (int sign : {-1, 1}) {
    const auto infinity = extended_infinity(sign);
    if (!extended_binary(subtract, infinity, finite, infinity)
        || !extended_binary(subtract, finite, infinity, extended_infinity(-sign))
        || !extended_binary(subtract, infinity, extended_infinity(-sign), infinity)
        || !extended_binary(subtract, infinity, infinity, extended_nan(),
                            V_INF_SUB_INF)) return false;
  }
  return extended_binary(subtract, finite, extended_rational(3, 7), extended_rational(-8, 7))
    && extended_binary(subtract, extended_nan(), finite, extended_nan(), V_NAN)
    && extended_binary(subtract, finite, extended_nan(), extended_nan(), V_NAN);
}

bool rational_extended_products() {
  const auto multiply = [](auto& out, const auto& x, const auto& y, Rounding_Dir dir) {
    return mul_assign_r(out, x, y, dir);
  };
  for (int left_sign : {-1, 1}) {
    const auto infinity = extended_infinity(left_sign);
    for (int right_sign : {-1, 1}) {
      const auto finite = extended_rational(right_sign*3, 7);
      const auto product = extended_infinity(left_sign*right_sign);
      if (!extended_binary(multiply, infinity, finite, product)
          || !extended_binary(multiply, finite, infinity, product)
          || !extended_binary(multiply, infinity, extended_infinity(right_sign), product))
        return false;
    }
    if (!extended_binary(multiply, infinity, extended_rational(0),
                         extended_nan(), V_INF_MUL_ZERO)
        || !extended_binary(multiply, extended_rational(0), infinity,
                            extended_nan(), V_INF_MUL_ZERO)) return false;
  }
  return extended_binary(multiply, extended_rational(-5, 7), extended_rational(3, 2),
                         extended_rational(-15, 14))
    && extended_binary(multiply, extended_nan(), extended_rational(2), extended_nan(), V_NAN)
    && extended_binary(multiply, extended_rational(2), extended_nan(), extended_nan(), V_NAN);
}

bool rational_extended_quotients() {
  const auto divide = [](auto& out, const auto& x, const auto& y, Rounding_Dir dir) {
    return div_assign_r(out, x, y, dir);
  };
  for (int left_sign : {-1, 1}) {
    for (int right_sign : {-1, 1}) {
      const auto infinity = extended_infinity(left_sign);
      const auto finite = extended_rational(right_sign*3, 7);
      if (!extended_binary(divide, infinity, finite,
                           extended_infinity(left_sign*right_sign))
          || !extended_binary(divide, finite, infinity, extended_rational(0))) return false;
    }
  }
  return extended_binary(divide, extended_rational(-5, 7), extended_rational(3, 2),
                         extended_rational(-10, 21));
}

bool rational_extended_quotient_causes() {
  const auto divide = [](auto& out, const auto& x, const auto& y, Rounding_Dir dir) {
    return div_assign_r(out, x, y, dir);
  };
  for (int sign : {-1, 1}) {
    const auto infinity = extended_infinity(sign);
    for (int other_sign : {-1, 1})
      if (!extended_binary(divide, infinity, extended_infinity(other_sign),
                           extended_nan(), V_INF_DIV_INF)) return false;
    if (!extended_binary(divide, infinity, extended_rational(0),
                         extended_nan(), V_DIV_ZERO)) return false;
  }
  return extended_binary(divide, extended_rational(3), extended_rational(0),
                         extended_nan(), V_DIV_ZERO)
    && extended_binary(divide, extended_nan(), extended_rational(2), extended_nan(), V_NAN)
    && extended_binary(divide, extended_rational(2), extended_nan(), extended_nan(), V_NAN);
}

bool rational_extended_integer_quotients() {
  const auto divide = [](auto& out, const auto& x, const auto& y, Rounding_Dir dir) {
    return idiv_assign_r(out, x, y, dir);
  };
  for (int left_sign : {-1, 1}) {
    for (int right_sign : {-1, 1}) {
      const int product_sign = left_sign*right_sign;
      if (!extended_binary(divide, extended_rational(left_sign*7, 3),
                           extended_rational(right_sign*2, 3), extended_rational(product_sign*3))
          || !extended_binary(divide, extended_infinity(left_sign),
                              extended_rational(right_sign*2, 3), extended_infinity(product_sign))
          || !extended_binary(divide, extended_rational(left_sign*7, 3),
                              extended_infinity(right_sign), extended_rational(0))
          || !extended_binary(divide, extended_infinity(left_sign),
                              extended_infinity(right_sign), extended_nan(), V_INF_DIV_INF))
        return false;
    }
    if (!extended_binary(divide, extended_infinity(left_sign), extended_rational(0),
                         extended_nan(), V_DIV_ZERO)) return false;
  }
  return extended_binary(divide, extended_nan(), extended_rational(2), extended_nan(), V_NAN)
    && extended_binary(divide, extended_rational(2), extended_nan(), extended_nan(), V_NAN);
}

bool rational_extended_accumulations() {
  for (bool subtract : {false, true}) {
    const auto operation = [subtract](auto& out, const auto& x,
                                     const auto& y, Rounding_Dir dir) {
      return subtract ? sub_mul_assign_r(out, x, y, dir)
                      : add_mul_assign_r(out, x, y, dir);
    };
    const std::pair<int, int> sign_choices[] = {
      {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
    for (const auto& [sign, factor_sign] : sign_choices) {
      const auto infinity = extended_infinity(sign);
      const auto term = extended_infinity((subtract ? -sign : sign)*factor_sign);
      const auto opposite = extended_infinity((subtract ? sign : -sign)*factor_sign);
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        for (bool swap_operands : {false, true}) {
          Extended_Rational output = extended_rational(5, 7);
          const auto finite = extended_rational(2*factor_sign);
          const auto& left = swap_operands ? finite : infinity;
          const auto& right = swap_operands ? infinity : finite;
          if (!extended_result(output, operation(output, left, right, dir), term)) return false;
          output = term;
          if (!extended_result(output, operation(output, left, right, dir), term)) return false;
          output = opposite;
          const Result cause = subtract ? V_INF_SUB_INF : V_INF_ADD_INF;
          if (!extended_result(output, operation(output, left, right, dir), extended_nan(), cause))
            return false;
          output = extended_rational(5, 7);
          if (!extended_result(output, operation(output, infinity, extended_rational(0), dir),
                               extended_nan(), V_INF_MUL_ZERO)) return false;
        }
        Extended_Rational output = infinity;
        if (!extended_result(output, operation(output, extended_rational(2),
                                              extended_rational(-3), dir), infinity)) return false;
        output = extended_rational(5, 7);
        if (!extended_result(output, operation(output, extended_rational(2),
                                              extended_rational(-3), dir),
                             extended_rational(subtract ? 47 : -37, 7))) return false;
        for (int location : {0, 1, 2}) {
          output = location == 0 ? extended_nan() : extended_rational(1);
          const auto left = location == 1 ? extended_nan() : extended_rational(2);
          const auto right = location == 2 ? extended_nan() : extended_rational(3);
          if (!extended_result(output, operation(output, left, right, dir), extended_nan(), V_NAN))
            return false;
        }
      }
    }
  }
  return true;
}

bool rational_extended_binary_scaling() {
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
      if (!extended_result(out, add_2exp_assign_r(out, finite, power, dir),
                           Extended_Rational(add_expected, ROUND_NOT_NEEDED))
          || !extended_result(out, sub_2exp_assign_r(out, finite, power, dir),
                              Extended_Rational(sub_expected, ROUND_NOT_NEEDED))
          || !extended_result(out, mul_2exp_assign_r(out, finite, power, dir),
                              Extended_Rational(mul_expected, ROUND_NOT_NEEDED))
          || !extended_result(out, div_2exp_assign_r(out, finite, power, dir),
                              Extended_Rational(div_expected, ROUND_NOT_NEEDED))) return false;
      for (int sign : {-1, 1}) {
        const auto infinity = extended_infinity(sign);
        if (!extended_result(out, add_2exp_assign_r(out, infinity, power, dir), infinity)
            || !extended_result(out, sub_2exp_assign_r(out, infinity, power, dir), infinity)
            || !extended_result(out, mul_2exp_assign_r(out, infinity, power, dir), infinity)
            || !extended_result(out, div_2exp_assign_r(out, infinity, power, dir), infinity)) return false;
      }
      const auto nan = extended_nan();
      if (!extended_result(out, add_2exp_assign_r(out, nan, power, dir), nan, V_NAN)
          || !extended_result(out, sub_2exp_assign_r(out, nan, power, dir), nan, V_NAN)
          || !extended_result(out, mul_2exp_assign_r(out, nan, power, dir), nan, V_NAN)
          || !extended_result(out, div_2exp_assign_r(out, nan, power, dir), nan, V_NAN)) return false;
    }
  }
  return true;
}

bool rational_extended_square_roots() {
  // Requested strict directions determine the relation exactly; ROUND_IGNORE
  // permits a lazy relation containing equality.  The dyadic payload is still
  // checked against the literal 3/2 in every case.
  for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE}) {
    auto output = extended_rational(17, 5);
    const Result result = sqrt_assign_r(output, extended_rational(9, 4), dir);
    const Result_Relation relation = result_relation(result);
    const bool successful = result_class(result) == VC_NORMAL
      && (result & V_UNREPRESENTABLE) == 0
      && (dir == ROUND_IGNORE ? (relation & VR_EQ) != 0 : relation == VR_EQ);
    if (!successful || output.raw_value() != mpq_class(3, 2)) return false;
  }
  const auto square_root = [](auto& out, const auto& x, Rounding_Dir dir) {
    return sqrt_assign_r(out, x, dir);
  };
  return extended_unary(square_root, extended_rational(0), extended_rational(0))
    && extended_unary(square_root, extended_infinity(1), extended_infinity(1))
    && extended_unary(square_root, extended_infinity(-1), extended_nan(), V_SQRT_NEG)
    && extended_unary(square_root, extended_rational(-1), extended_nan(), V_SQRT_NEG)
    && extended_unary(square_root, extended_nan(), extended_nan(), V_NAN);
}


// These are IEEE binary128 fields, checked independently of native long
// double support and of mpq/native conversion in the BD-shape consumers.
bool check_quad_mantissa(const mpz_class& mantissa, int exponent,
                         uint64_t expected_lower, uint64_t expected_upper) {
  for (bool negative : {false, true}) {
    mpz_class input = mantissa;
    float_ieee754_quad bits;
    bits.lsp = std::numeric_limits<uint64_t>::max();
    bits.msp = std::numeric_limits<uint64_t>::max();
    bits.build(negative, input.get_mpz_t(), exponent);
    const uint64_t sign = negative ? UINT64_C(1) << 63 : 0;
    if (bits.lsp != expected_lower || bits.msp != (expected_upper | sign)
        || input != mantissa) {
      nout << "quad mantissa words: exponent=" << exponent
           << ", negative=" << negative << ", low=" << std::hex << bits.lsp
           << ", high=" << bits.msp << std::dec << '\n';
      return false;
    }
  }
  return true;
}

template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool check_smallest_native_dyadics() {
  if constexpr (std::numeric_limits<T>::radix == 2
                && std::numeric_limits<T>::has_denorm == std::denorm_present) {
    mpz_class denominator(1);
    denominator <<= std::numeric_limits<T>::digits
      - std::numeric_limits<T>::min_exponent;
    const mpq_class unit(mpz_class(1), denominator);
    bool ok = true;
    for (int multiple : {1, 2, 3}) {
      for (int sign : {-1, 1}) {
        const mpq_class expected = sign*multiple*unit;
        Checked_Number<T, Check_Overflow_Policy<T>> value;
        const Result result = assign_r(value, expected, ROUND_NOT_NEEDED);
        // The exact dyadic is representable; only inspect a successful
        // payload, and recover its value with the existing bitwise oracle.
        const bool successful = result == V_EQ;
        const bool matches = successful && std::isfinite(value.raw_value())
          && exact_value(value.raw_value()) == expected
          && value.raw_value() == T(sign*multiple)
              * std::numeric_limits<T>::denorm_min();
        if (!matches) {
          nout << "smallest native dyadic: digits="
               << std::numeric_limits<T>::digits << ", multiple=" << multiple
               << ", sign=" << sign << ", result=" << result << '\n';
        }
        ok = matches && ok;
      }
    }
    return ok;
  }
  else {
    return true;
  }
}

bool quad_short_mantissas() {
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
  ok = check_quad_mantissa(largest_subnormal, -16383,
                           lower_max, upper_fraction_max) && ok;
  ok = check_quad_mantissa(normal_leading, -16382,
                           0, UINT64_C(0x0001000000000000)) && ok;
  ok = check_quad_mantissa(normal_fraction, 0,
                           3, UINT64_C(0x3fff000000000001)) && ok;
  ok = check_quad_mantissa(normal_fraction, 16383,
                           3, UINT64_C(0x7ffe000000000001)) && ok;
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

// Undefined remainder operations are requested only with their checks active.
// In particular, Extended_Number_Policy alone does not check infinite modulus.
struct Extended_Modulo_Policy : Extended_Arithmetic_Policy {
  static constexpr bool check_inf_mod = true;
};
using Modulo_Rational = Checked_Number<mpq_class, Extended_Modulo_Policy>;
using Extended_Integer = Checked_Number<mpz_class, Extended_Modulo_Policy>;
using Finite_Integer = Checked_Number<mpz_class, Check_Overflow_Policy<mpz_class>>;
using Bounded_Integer = Checked_Number<int, Check_Overflow_Policy<int>>;

bool special_cause(Result result, Result expected) {
  // Backends may additionally mark a NaN as unrepresentable. Neither case
  // licenses reading the numerical payload of the failed operation.
  const bool ok = result_class(result) == VC_NAN
    && (result - V_UNREPRESENTABLE) == expected;
  if (!ok) nout << "special cause: " << result << " expected " << expected << '\n';
  return ok;
}

bool finite_exact_payload_result(Result result, bool strict = false) {
  // ROUND_IGNORE may report a conservative relation even when the payload
  // is an exact GMP value. A strict request must identify equality exactly.
  return result_class(result) == VC_NORMAL
    && (result & (V_UNREPRESENTABLE | V_OVERFLOW)) == 0
    && (strict ? result_relation(result) == VR_EQ
               : (result_relation(result) & VR_EQ) != 0);
}

bool modulo_result(const Modulo_Rational& actual, Result result,
                   const mpq_class& expected) {
  const bool ok = finite_exact_payload_result(result)
    && result_class(actual.classify()) == VC_NORMAL
    && actual.raw_value() == expected;
  if (!ok) nout << "rational modulus result: " << result
                << " expected " << expected << '\n';
  return ok;
}

bool integer_result(const Extended_Integer& actual, Result result,
                    const mpz_class& expected, bool strict = false) {
  const bool ok = finite_exact_payload_result(result, strict)
    && result_class(actual.classify()) == VC_NORMAL
    && actual.raw_value() == expected;
  if (!ok) nout << "extended integer result: " << result
                << " expected " << expected << '\n';
  return ok;
}

template <typename Number>
bool special_infinity_result(const Number& actual, Result result, int sign) {
  const Result expected = sign < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY;
  return result == expected && infinity_sign(actual) == sign;
}

bool rational_checked_remainder_signs() {
  // x - trunc(x/y)*y: changing the divisor's sign leaves the remainder alone.
  for (int sx : {-1, 1}) {
    for (int sy : {-1, 1}) {
      const auto x = extended_rational(sx*13, 3);
      const auto y = extended_rational(sy*3, 2);
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        Modulo_Rational out;
        if (!modulo_result(out, rem_assign_r(out, x, y, dir),
                           mpq_class(sx*4, 3))) return false;
      }
    }
  }
  return true;
}

bool rational_checked_remainder_aliases() {
  for (int sign : {-1, 1}) {
    const Modulo_Rational divisor(mpq_class(3, 2), ROUND_NOT_NEEDED);
    for (const mpq_class& value : {mpq_class(sign*2, 3), mpq_class(sign*6)}) {
      const mpq_class expected = value == sign*6 ? mpq_class(0) : value;
      Modulo_Rational dividend(value, ROUND_NOT_NEEDED);
      if (!modulo_result(dividend,
                         rem_assign_r(dividend, dividend, divisor, ROUND_IGNORE),
                         expected)) return false;
      Modulo_Rational aliased_divisor(divisor);
      const Modulo_Rational source(value, ROUND_NOT_NEEDED);
      if (!modulo_result(aliased_divisor,
                         rem_assign_r(aliased_divisor, source, aliased_divisor,
                                      ROUND_IGNORE), expected)) return false;
    }
  }
  return true;
}

bool rational_checked_remainder_infinite_divisors() {
  for (int sx : {-1, 1}) {
    const auto value = extended_rational(sx*7, 3);
    for (int sy : {-1, 1}) {
      const auto divisor = extended_infinity(sy);
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        Modulo_Rational out;
        if (!modulo_result(out, rem_assign_r(out, value, divisor, dir),
                           mpq_class(sx*7, 3))) return false;
      }
    }
  }
  return true;
}

bool rational_checked_remainder_infinite_dividends() {
  for (int sign : {-1, 1}) {
    const auto infinity = extended_infinity(sign);
    for (const auto& divisor : {extended_rational(-3), extended_rational(0),
                                extended_rational(3), extended_infinity(-1),
                                extended_infinity(1)}) {
      Modulo_Rational out;
      if (!special_cause(rem_assign_r(out, infinity, divisor, ROUND_IGNORE),
                         V_INF_MOD)) return false;
    }
  }
  return true;
}

bool rational_checked_remainder_nan_operands() {
  const auto nan = extended_nan();
  for (const auto& other : {extended_rational(0), extended_rational(7, 3),
                            extended_infinity(-1), extended_infinity(1), nan}) {
    Modulo_Rational out;
    if (!special_cause(rem_assign_r(out, nan, other, ROUND_IGNORE), V_NAN)
        || !special_cause(rem_assign_r(out, other, nan, ROUND_IGNORE), V_NAN))
      return false;
  }
  return true;
}

bool rational_checked_remainder_zero_divisors() {
  for (const auto& value : {extended_rational(-7, 3), extended_rational(0),
                            extended_rational(7, 3)}) {
    Modulo_Rational out;
    if (!special_cause(rem_assign_r(out, value, extended_rational(0),
                                    ROUND_IGNORE), V_MOD_ZERO)) return false;
  }
  return true;
}

bool rational_signed_modulus_cells() {
  // The signed period-four cell is [-2,2), including fractional residues.
  for (int sign : {-1, 1}) {
    const mpq_class value(sign*13, 3), expected(sign, 3);
    Modulo_Rational source(value, ROUND_NOT_NEEDED), out;
    if (!modulo_result(out, smod_2exp_assign_r(out, source, 2, ROUND_IGNORE),
                       expected)
        || !modulo_result(source,
                          smod_2exp_assign_r(source, source, 2, ROUND_IGNORE),
                          expected)) return false;
  }
  return true;
}

bool rational_unsigned_modulus_cells() {
  // The unsigned period-four cell is [0,4); negative fractions wrap upward.
  for (const mpq_class& value : {mpq_class(13, 3), mpq_class(-13, 3)}) {
    const mpq_class expected = value > 0 ? mpq_class(1, 3) : mpq_class(11, 3);
    Modulo_Rational source(value, ROUND_NOT_NEEDED), out;
    if (!modulo_result(out, umod_2exp_assign_r(out, source, 2, ROUND_IGNORE),
                       expected)
        || !modulo_result(source,
                          umod_2exp_assign_r(source, source, 2, ROUND_IGNORE),
                          expected)) return false;
  }
  return true;
}

bool rational_signed_modulus_boundaries() {
  for (int value : {-6, -2, 2, 6}) {
    const auto source = extended_rational(value);
    Modulo_Rational out;
    if (!modulo_result(out, smod_2exp_assign_r(out, source, 2, ROUND_IGNORE),
                       mpq_class(-2))) return false;
  }
  // Period one has the asymmetric signed endpoints [-1/2,1/2).
  for (int numerator : {-3, -1, 1, 3}) {
    Modulo_Rational out;
    if (!modulo_result(out,
                       smod_2exp_assign_r(out, extended_rational(numerator, 2),
                                          0, ROUND_IGNORE),
                       mpq_class(-1, 2))) return false;
  }
  return true;
}

bool rational_signed_modulus_specials() {
  Modulo_Rational out;
  for (int sign : {-1, 1}) {
    if (!special_cause(smod_2exp_assign_r(out, extended_infinity(sign), 2,
                                         ROUND_IGNORE), V_INF_MOD)) return false;
  }
  return special_cause(smod_2exp_assign_r(out, extended_nan(), 0,
                                         ROUND_IGNORE), V_NAN);
}

bool rational_unsigned_modulus_specials() {
  Modulo_Rational out;
  for (int sign : {-1, 1}) {
    if (!special_cause(umod_2exp_assign_r(out, extended_infinity(sign), 0,
                                         ROUND_IGNORE), V_INF_MOD)) return false;
  }
  return special_cause(umod_2exp_assign_r(out, extended_nan(), 2,
                                         ROUND_IGNORE), V_NAN);
}

bool extended_gmp_assignment_specials() {
  for (int sign : {-1, 1}) {
    const auto source = extended_infinity(sign);
    Extended_Integer integer;
    const Result to_integer = assign_r(integer, source, ROUND_IGNORE);
    if (!special_infinity_result(integer, to_integer, sign)) return false;
    Extended_Rational rational;
    if (!special_infinity_result(rational,
                                 assign_r(rational, integer, ROUND_IGNORE),
                                 sign)) return false;
  }
  Extended_Integer integer;
  if (!special_cause(assign_r(integer, extended_nan(), ROUND_IGNORE), V_NAN))
    return false;
  Extended_Rational rational;
  return special_cause(assign_r(rational, integer, ROUND_IGNORE), V_NAN);
}

bool extended_gmp_assignment_rounding() {
  // Only strict directed requests promise the exact relation flag.
  for (int sign : {-1, 1}) {
    const auto source = extended_rational(sign*7, 3);
    Extended_Integer lower, upper;
    const Result down = assign_r(lower, source, ROUND_DOWN | ROUND_STRICT_RELATION);
    const Result up = assign_r(upper, source, ROUND_UP | ROUND_STRICT_RELATION);
    if (down != V_GT || up != V_LT
        || lower.raw_value() != (sign < 0 ? -3 : 2)
        || upper.raw_value() != (sign < 0 ? -2 : 3)) return false;
    const auto integral = extended_rational(sign*6);
    if (!integer_result(lower,
                        assign_r(lower, integral, ROUND_DOWN | ROUND_STRICT_RELATION),
                        mpz_class(sign*6), true)
        || !integer_result(upper,
                           assign_r(upper, integral, ROUND_UP | ROUND_STRICT_RELATION),
                           mpz_class(sign*6), true)) return false;
  }
  return true;
}

bool extended_gmp_construction_roundtrips() {
  const mpz_class magnitude = (mpz_class(1) << 257) + 19;
  for (int sign : {-1, 1}) {
    const mpz_class literal = sign*magnitude;
    const Extended_Integer original(literal, ROUND_NOT_NEEDED);
    const Extended_Rational rational(original, ROUND_NOT_NEEDED);
    const Extended_Integer restored(rational, ROUND_DOWN | ROUND_STRICT_RELATION);
    if (result_class(rational.classify()) != VC_NORMAL
        || result_class(restored.classify()) != VC_NORMAL
        || rational.raw_value() != mpq_class(literal)
        || restored.raw_value() != literal) return false;
    const Extended_Integer infinity(extended_infinity(sign), ROUND_IGNORE);
    const Extended_Rational copied(infinity, ROUND_IGNORE);
    if (infinity_sign(infinity) != sign || infinity_sign(copied) != sign)
      return false;
  }
  return true;
}

bool extended_bounded_integer_saturation() {
  Bounded_Integer lower, upper;
  const Result positive = assign_r(lower, extended_infinity(1), ROUND_DOWN);
  const Result negative = assign_r(upper, extended_infinity(-1), ROUND_UP);
  return positive == V_GT_SUP && negative == V_LT_INF
    && lower.raw_value() == std::numeric_limits<int>::max()
    && upper.raw_value() == std::numeric_limits<int>::min();
}

bool extended_bounded_integer_unrepresentable() {
  for (int sign : {-1, 1}) {
    const auto source = extended_infinity(sign);
    const Result exact = sign < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY;
    Bounded_Integer bounded;
    const Rounding_Dir outward = sign < 0 ? ROUND_DOWN : ROUND_UP;
    if (assign_r(bounded, source, outward) != (exact | V_UNREPRESENTABLE)
        || assign_r(bounded, source, ROUND_IGNORE)
             != (exact | V_UNREPRESENTABLE)) return false;
    // An unbounded finite integer has no finite saturation endpoint.
    Finite_Integer unbounded;
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      if (assign_r(unbounded, source, dir) != (exact | V_UNREPRESENTABLE))
        return false;
    }
  }
  return true;
}

bool extended_finite_destinations_nan() {
  Bounded_Integer bounded;
  Finite_Integer unbounded;
  const auto source = extended_nan();
  return special_cause(assign_r(bounded, source, ROUND_IGNORE), V_NAN)
    && special_cause(assign_r(unbounded, source, ROUND_IGNORE), V_NAN);
}

template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool check_extended_native_fp_assignments() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  for (int sign : {-1, 1}) {
    Number out;
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      if (!special_infinity_result(out,
                                   assign_r(out, extended_infinity(sign), dir),
                                   sign)) return false;
    }
    const Result exact = assign_r(out, extended_rational(sign, 2), ROUND_NOT_NEEDED);
    if (!finite_exact_payload_result(exact)
        || out.raw_value() != T(sign)/T(2)) return false;
  }
  Number out;
  return special_cause(assign_r(out, extended_nan(), ROUND_IGNORE), V_NAN);
}

bool extended_native_fp_assignments() {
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

Extended_Integer extended_integer(int value) {
  return Extended_Integer(mpz_class(value), ROUND_NOT_NEEDED);
}

Extended_Integer extended_integer_nan() {
  Extended_Integer result;
  assign_r(result, NOT_A_NUMBER, ROUND_IGNORE);
  return result;
}

bool extended_integer_gcd_signs_and_zero() {
  for (int sx : {-1, 1}) {
    for (int sy : {-1, 1}) {
      auto x = extended_integer(sx*84), y = extended_integer(sy*30);
      Extended_Integer out;
      if (!integer_result(out, gcd_assign_r(out, x, y, ROUND_IGNORE), mpz_class(6))
          || !integer_result(x, gcd_assign_r(x, x, y, ROUND_IGNORE), mpz_class(6)))
        return false;
    }
    Extended_Integer out;
    const auto value = extended_integer(sx*84), zero = extended_integer(0);
    if (!integer_result(out, gcd_assign_r(out, value, zero, ROUND_IGNORE), mpz_class(84))
        || !integer_result(out, gcd_assign_r(out, zero, value, ROUND_IGNORE), mpz_class(84)))
      return false;
  }
  Extended_Integer out;
  const auto zero = extended_integer(0);
  return integer_result(out, gcd_assign_r(out, zero, zero, ROUND_IGNORE), mpz_class(0));
}

bool extended_integer_gcd_nan_operands() {
  const auto nan = extended_integer_nan();
  for (const auto& other : {extended_integer(-30), extended_integer(0),
                            extended_integer(30), nan}) {
    Extended_Integer out;
    if (!special_cause(gcd_assign_r(out, nan, other, ROUND_IGNORE), V_NAN)
        || !special_cause(gcd_assign_r(out, other, nan, ROUND_IGNORE), V_NAN))
      return false;
  }
  return true;
}

bool extended_integer_lcm_signs_and_zero() {
  for (int sx : {-1, 1}) {
    for (int sy : {-1, 1}) {
      auto x = extended_integer(sx*84), y = extended_integer(sy*30);
      Extended_Integer out;
      if (!integer_result(out, lcm_assign_r(out, x, y, ROUND_IGNORE), mpz_class(420))
          || !integer_result(y, lcm_assign_r(y, x, y, ROUND_IGNORE), mpz_class(420)))
        return false;
    }
    Extended_Integer out;
    const auto value = extended_integer(sx*84), zero = extended_integer(0);
    if (!integer_result(out, lcm_assign_r(out, value, zero, ROUND_IGNORE), mpz_class(0))
        || !integer_result(out, lcm_assign_r(out, zero, value, ROUND_IGNORE), mpz_class(0)))
      return false;
  }
  return true;
}

bool extended_integer_lcm_nan_operands() {
  const auto nan = extended_integer_nan();
  for (const auto& other : {extended_integer(-30), extended_integer(0),
                            extended_integer(30), nan}) {
    Extended_Integer out;
    if (!special_cause(lcm_assign_r(out, nan, other, ROUND_IGNORE), V_NAN)
        || !special_cause(lcm_assign_r(out, other, nan, ROUND_IGNORE), V_NAN))
      return false;
  }
  return true;
}

bool extended_integer_bezout_identities() {
  // Coefficients are deliberately not compared: Bezout representations
  // are nonunique. The independent oracle is the gcd and the exact identity.
  for (const auto& [a, b] : {std::pair<int, int>{84, 30}, {-84, 30},
                            {84, -30}, {-84, -30}, {35, 64}, {0, -30},
                            {-84, 0}, {0, 0}}) {
    const auto x = extended_integer(a), y = extended_integer(b);
    const int expected = a == 0 ? (b < 0 ? -b : b)
      : (b == 0 ? (a < 0 ? -a : a) : (a == 35 ? 1 : 6));
    Extended_Integer gcd, s, t;
    const Result result = gcdext_assign_r(gcd, s, t, x, y, ROUND_IGNORE);
    if (!finite_exact_payload_result(result)
        || result_class(gcd.classify()) != VC_NORMAL
        || result_class(s.classify()) != VC_NORMAL
        || result_class(t.classify()) != VC_NORMAL
        || gcd.raw_value() != expected
        || s.raw_value()*a + t.raw_value()*b != expected) return false;
  }
  return true;
}

bool extended_integer_bezout_nan_operands() {
  const auto nan = extended_integer_nan();
  for (const auto& other : {extended_integer(-30), extended_integer(0),
                            extended_integer(30), nan}) {
    Extended_Integer gcd, s, t;
    if (!special_cause(gcdext_assign_r(gcd, s, t, nan, other, ROUND_IGNORE), V_NAN)
        || !special_cause(gcdext_assign_r(gcd, s, t, other, nan, ROUND_IGNORE), V_NAN))
      return false;
    // No gcd or coefficient payload is read after either failed operation.
  }
  return true;
}



class Scoped_Irrational_Precision {
public:
  explicit Scoped_Irrational_Precision(unsigned precision)
    : saved(irrational_precision()) {
    set_irrational_precision(precision);
  }
  ~Scoped_Irrational_Precision() {
    set_irrational_precision(saved);
  }
private:
  const unsigned saved;
};

// For nonnegative outputs, comparing squares determines the exact relation
// with sqrt(q). No native floating-point approximation is used as an oracle.
bool
check_rational_sqrt_bounds(const mpq_class& q, bool check_relation,
                           const mpq_class* exact_root = nullptr) {
  const Extended_Rational input(q, ROUND_NOT_NEEDED);
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP,
                           ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION}) {
    Extended_Rational output = extended_rational(17, 5);
    const Result status = sqrt_assign_r(output, input, dir);
    if (result_class(status) != VC_NORMAL
        || (status & (V_OVERFLOW | V_UNREPRESENTABLE)) != 0)
      return false;
    const mpq_class value = output.raw_value();
    const mpq_class square = value*value;
    const bool down = dir == ROUND_DOWN
      || dir == (ROUND_DOWN | ROUND_STRICT_RELATION);
    const Result_Relation required = square < q ? VR_GT
      : square > q ? VR_LT : VR_EQ;
    const bool bound = value >= 0 && (down ? square <= q : square >= q);
    const bool strict = dir == (ROUND_DOWN | ROUND_STRICT_RELATION)
      || dir == (ROUND_UP | ROUND_STRICT_RELATION);
    const bool relation = !check_relation
      || (strict ? result_relation(status) == required
                 : (result_relation(status) & required) != 0);
    if (!bound || !relation || (exact_root != nullptr && value != *exact_root)
        || input.raw_value() != q) {
      nout << "rational sqrt bounds: q=" << q << " output=" << value
           << " direction=" << dir << " status=" << status
           << " expected relation=" << required
           << " relation checked=" << check_relation << std::endl;
      return false;
    }
  }
  return true;
}

bool
rational_sqrt_exact_reciprocal_roots() {
  const unsigned saved = irrational_precision();
  for (unsigned precision : {1U, 4U, 12U, 31U}) {
    const Scoped_Irrational_Precision scope(precision);
    for (const auto& pair : {
           std::pair<mpq_class, mpq_class>{mpq_class(1, 4), mpq_class(1, 2)},
           {mpq_class(1, 9), mpq_class(1, 3)},
           {mpq_class(4, 9), mpq_class(2, 3)}}) {
      if (!check_rational_sqrt_bounds(pair.first, true, &pair.second))
        return false;
    }
  }
  return irrational_precision() == saved;
}

bool
rational_sqrt_reciprocal_irrational_bounds() {
  const unsigned saved = irrational_precision();
  for (unsigned precision : {0U, 1U, 4U, 12U, 31U}) {
    const Scoped_Irrational_Precision scope(precision);
    for (const mpq_class& q : {mpq_class(1, 2), mpq_class(2, 3),
                               mpq_class(3, 5), mpq_class(1, 17)}) {
      // Bounds-only check: the separate held reciprocal-sqrt reproducer
      // checks the suspected reversed public Result relation independently.
      if (!check_rational_sqrt_bounds(q, false))
        return false;
    }
  }
  return irrational_precision() == saved;
}

bool
rational_sqrt_direct_irrational_bounds_and_relations() {
  const unsigned saved = irrational_precision();
  for (unsigned precision : {0U, 1U, 4U, 12U, 31U}) {
    const Scoped_Irrational_Precision scope(precision);
    for (const mpq_class& q : {mpq_class(2), mpq_class(17, 16),
                               mpq_class(7, 3), mpq_class(19, 5)}) {
      if (!check_rational_sqrt_bounds(q, true))
        return false;
    }
  }
  return irrational_precision() == saved;
}

bool
rational_sqrt_precision_refines_enclosures() {
  const unsigned saved = irrational_precision();
  for (const mpq_class& q : {mpq_class(1, 2), mpq_class(3, 5),
                             mpq_class(17, 16), mpq_class(2)}) {
    mpq_class previous_lower(0), previous_upper(0);
    bool first = true;
    for (unsigned precision : {0U, 1U, 4U, 12U, 31U}) {
      const Scoped_Irrational_Precision scope(precision);
      const Extended_Rational input(q, ROUND_NOT_NEEDED);
      Extended_Rational lower, upper;
      const Result low_status = sqrt_assign_r(lower, input, ROUND_DOWN);
      const Result high_status = sqrt_assign_r(upper, input, ROUND_UP);
      if (result_class(low_status) != VC_NORMAL
          || result_class(high_status) != VC_NORMAL
          || ((low_status | high_status) & (V_OVERFLOW | V_UNREPRESENTABLE)) != 0)
        return false;
      const mpq_class low = lower.raw_value(), high = upper.raw_value();
      // The reciprocal Result relation is held separately. Both bound
      // payloads, their squared certificates, and their nesting are checked.
      if (low < 0 || high < low || low*low > q || high*high < q
          || (!first && (low < previous_lower || high > previous_upper))
          || input.raw_value() != q)
        return false;
      previous_lower = low;
      previous_upper = high;
      first = false;
    }
  }
  return irrational_precision() == saved;
}

bool
rational_sqrt_zero_and_unit_precisions() {
  const unsigned saved = irrational_precision();
  for (unsigned precision : {0U, 1U, 5U, 31U}) {
    const Scoped_Irrational_Precision scope(precision);
    for (const mpq_class& q : {mpq_class(0), mpq_class(1)}) {
      if (!check_rational_sqrt_bounds(q, true, &q))
        return false;
    }
  }
  return irrational_precision() == saved;
}

bool
rational_sqrt_large_exact_scaling() {
  mpz_class large(1);
  large <<= 120;
  const mpq_class large_root(large), small_root(mpz_class(1), large);
  const mpq_class large_square = large_root*large_root;
  const mpq_class small_square = small_root*small_root;
  const unsigned saved = irrational_precision();
  for (unsigned precision : {0U, 4U, 31U}) {
    const Scoped_Irrational_Precision scope(precision);
    if (!check_rational_sqrt_bounds(large_square, true, &large_root)
        || !check_rational_sqrt_bounds(small_square, true, &small_root))
      return false;
  }
  return irrational_precision() == saved;
}

// The supplied floor/ceiling are literal integers. Exact rational comparison
// independently checks each quotient and the public rounding relation.
bool
check_directed_gmp_quotients(const mpz_class& numerator,
                             const mpz_class& denominator,
                             const mpz_class& floor_value,
                             const mpz_class& ceiling_value,
                             bool exercise_aliases = false) {
  mpq_class quotient(numerator, denominator);
  quotient.canonicalize();
  if (!(floor_value <= quotient && quotient < floor_value + 1
        && ceiling_value - 1 < quotient && quotient <= ceiling_value))
    return false;
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP,
                           ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION,
                           ROUND_IGNORE, ROUND_NOT_NEEDED}) {
    const bool exact = floor_value == ceiling_value;
    if (!exact && (dir == ROUND_IGNORE || dir == ROUND_NOT_NEEDED))
      continue;
    const bool down = dir == ROUND_DOWN
      || dir == (ROUND_DOWN | ROUND_STRICT_RELATION);
    const mpz_class& expected = down ? floor_value : ceiling_value;
    const Result_Relation required = quotient < expected ? VR_LT
      : quotient > expected ? VR_GT : VR_EQ;
    const bool strict = dir == (ROUND_DOWN | ROUND_STRICT_RELATION)
      || dir == (ROUND_UP | ROUND_STRICT_RELATION);
    for (unsigned alias = 0; alias <= (exercise_aliases ? 2U : 0U); ++alias) {
      Extended_Integer x(numerator, ROUND_NOT_NEEDED);
      Extended_Integer y(denominator, ROUND_NOT_NEEDED);
      Extended_Integer separate = extended_integer(19);
      Extended_Integer& output = alias == 1 ? x : alias == 2 ? y : separate;
      // checked_mpz's directed division explicitly supports destination
      // aliasing either input. The untouched operand must still be preserved.
      const Result status = div_assign_r(output, x, y, dir);
      if (result_class(status) != VC_NORMAL
          || (status & (V_OVERFLOW | V_UNREPRESENTABLE)) != 0)
        return false;
      const bool relation = strict ? result_relation(status) == required
        : (result_relation(status) & required) != 0;
      if (!relation || output.raw_value() != expected
          || (alias != 1 && x.raw_value() != numerator)
          || (alias != 2 && y.raw_value() != denominator)) {
        nout << "directed GMP quotient: n=" << numerator << " d=" << denominator
             << " alias=" << alias << " direction=" << dir
             << " result=" << output.raw_value() << " expected=" << expected
             << " status=" << status << std::endl;
        return false;
      }
    }
  }
  return true;
}

bool
extended_integer_exact_directed_quotients() {
  for (int numerator_sign : {-1, 1}) {
    for (int denominator_sign : {-1, 1}) {
      const int sign = numerator_sign*denominator_sign;
      if (!check_directed_gmp_quotients(mpz_class(numerator_sign*84),
                                      mpz_class(denominator_sign*7),
                                      mpz_class(sign*12), mpz_class(sign*12))
          || !check_directed_gmp_quotients(mpz_class(numerator_sign*30),
                                         mpz_class(denominator_sign*6),
                                         mpz_class(sign*5), mpz_class(sign*5)))
        return false;
    }
  }
  return true;
}

bool
extended_integer_inexact_directed_quotients() {
  struct Case { int numerator, denominator, floor_value, ceiling_value; };
  for (const Case& c : {Case{7, 3, 2, 3}, {1, 7, 0, 1}, {13, 6, 2, 3}}) {
    for (int numerator_sign : {-1, 1}) {
      for (int denominator_sign : {-1, 1}) {
        const bool negative = numerator_sign != denominator_sign;
        if (!check_directed_gmp_quotients(mpz_class(numerator_sign*c.numerator),
             mpz_class(denominator_sign*c.denominator),
             mpz_class(negative ? -c.ceiling_value : c.floor_value),
             mpz_class(negative ? -c.floor_value : c.ceiling_value)))
          return false;
      }
    }
  }
  return true;
}

bool
extended_integer_zero_dividends_and_zero_divisors() {
  for (int denominator : {-7, 7}) {
    if (!check_directed_gmp_quotients(mpz_class(0), mpz_class(denominator),
                                    mpz_class(0), mpz_class(0)))
      return false;
  }
  const Extended_Integer zero = extended_integer(0);
  for (int numerator : {-7, 0, 7}) {
    const Extended_Integer input = extended_integer(numerator);
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                             ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION}) {
      Extended_Integer output;
      if (!special_cause(div_assign_r(output, input, zero, dir), V_DIV_ZERO)
          || input.raw_value() != numerator || zero.raw_value() != 0)
        return false;
      // A failed result's payload is deliberately not inspected.
    }
  }
  return true;
}

Extended_Integer
selective_integer_infinity(int sign) {
  Extended_Integer result;
  if (sign < 0)
    assign_r(result, MINUS_INFINITY, ROUND_IGNORE);
  else
    assign_r(result, PLUS_INFINITY, ROUND_IGNORE);
  return result;
}

bool
extended_integer_division_special_operands() {
  const Extended_Integer nan = extended_integer_nan();
  const Extended_Integer zero = extended_integer(0);
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
    for (int sign : {-1, 1}) {
      const Extended_Integer infinity = selective_integer_infinity(sign);
      for (int finite_sign : {-1, 1}) {
        const Extended_Integer finite = extended_integer(finite_sign*7);
        Extended_Integer output;
        if (!special_infinity_result(output,
             div_assign_r(output, infinity, finite, dir), sign*finite_sign)
            || !integer_result(output,
                 div_assign_r(output, finite, infinity, dir), mpz_class(0)))
          return false;
        for (int other_sign : {-1, 1}) {
          const Extended_Integer other = selective_integer_infinity(other_sign);
          if (!special_cause(div_assign_r(output, infinity, other, dir),
                             V_INF_DIV_INF))
            return false;
        }
      }
      Extended_Integer output;
      if (!special_cause(div_assign_r(output, infinity, zero, dir), V_DIV_ZERO)
          || !special_cause(div_assign_r(output, nan, infinity, dir), V_NAN)
          || !special_cause(div_assign_r(output, infinity, nan, dir), V_NAN))
        return false;
    }
  }
  return true;
}

bool
extended_integer_directed_quotient_aliases() {
  for (int numerator_sign : {-1, 1}) {
    for (int denominator_sign : {-1, 1}) {
      const bool negative = numerator_sign != denominator_sign;
      if (!check_directed_gmp_quotients(mpz_class(numerator_sign*8),
           mpz_class(denominator_sign*3), mpz_class(negative ? -3 : 2),
           mpz_class(negative ? -2 : 3), true)
          || !check_directed_gmp_quotients(mpz_class(numerator_sign*6),
               mpz_class(denominator_sign*3), mpz_class(negative ? -2 : 2),
               mpz_class(negative ? -2 : 2), true))
        return false;
    }
  }
  return true;
}

bool
extended_integer_large_directed_quotients() {
  mpz_class scale(1);
  scale <<= 127;
  const mpz_class positive = 3*scale + 5;
  const mpz_class lower = scale + 1, upper = scale + 2;
  for (int numerator_sign : {-1, 1}) {
    for (int denominator_sign : {-1, 1}) {
      const bool negative = numerator_sign != denominator_sign;
      const mpz_class signed_numerator = numerator_sign*positive;
      mpz_class signed_lower(lower), signed_upper(upper);
      if (negative) {
        signed_lower = -upper;
        signed_upper = -lower;
      }
      if (!check_directed_gmp_quotients(signed_numerator,
           mpz_class(denominator_sign*3), signed_lower, signed_upper))
        return false;
    }
  }
  return true;
}

// Only requested classification fields are tested. Unrequested sign bits
// are not constrained; classification must leave the input unchanged.
template <typename Number>
bool
check_selective_finite_classification(const Number& value, int sign) {
  const auto saved = value.raw_value();
  for (bool nan : {false, true}) {
    for (bool inf : {false, true}) {
      for (bool request_sign : {false, true}) {
        const Result result = value.classify(nan, inf, request_sign);
        if ((nan || inf) && result_class(result) != VC_NORMAL)
          return false;
        if (request_sign && result_relation(result)
              != (sign < 0 ? VR_LT : sign > 0 ? VR_GT : VR_EQ))
          return false;
      }
    }
  }
  return value.raw_value() == saved;
}

bool
rational_selective_finite_classification() {
  return check_selective_finite_classification(extended_rational(-7, 3), -1)
    && check_selective_finite_classification(extended_rational(0), 0)
    && check_selective_finite_classification(extended_rational(7, 3), 1);
}

bool
integer_selective_finite_classification() {
  return check_selective_finite_classification(extended_integer(-7), -1)
    && check_selective_finite_classification(extended_integer(0), 0)
    && check_selective_finite_classification(extended_integer(7), 1);
}

template <typename Number>
bool
check_selective_infinity_classification(const Number& infinity, int sign) {
  const Result saved = infinity.classify();
  for (bool nan : {false, true}) {
    for (bool inf : {false, true}) {
      for (bool request_sign : {false, true}) {
        const Result result = infinity.classify(nan, inf, request_sign);
        if (inf && result_class(result)
              != (sign < 0 ? VC_MINUS_INFINITY : VC_PLUS_INFINITY))
          return false;
        if (!inf && request_sign
            && result_relation(result) != (sign < 0 ? VR_LT : VR_GT))
          return false;
        if (nan && result_class(result) == VC_NAN)
          return false;
      }
    }
  }
  return infinity.classify() == saved;
}

template <typename Number>
bool
check_selective_nan_classification(const Number& nan) {
  const Result saved = nan.classify();
  for (bool inf : {false, true}) {
    for (bool request_sign : {false, true}) {
      if (result_class(nan.classify(true, inf, request_sign)) != VC_NAN)
        return false;
    }
  }
  return result_class(saved) == VC_NAN && nan.classify() == saved;
}

bool
rational_selective_special_classification() {
  return check_selective_infinity_classification(extended_infinity(-1), -1)
    && check_selective_infinity_classification(extended_infinity(1), 1)
    && check_selective_nan_classification(extended_nan());
}

bool
integer_selective_special_classification() {
  return check_selective_infinity_classification(selective_integer_infinity(-1), -1)
    && check_selective_infinity_classification(selective_integer_infinity(1), 1)
    && check_selective_nan_classification(extended_integer_nan());
}


// Zero is deliberately the left factor. Infinity*zero in the existing
// accumulation cases takes a different extended-arithmetic sign dispatch.
bool rational_zero_left_add_accumulation_causes() {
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

// Zero is deliberately the left factor. Infinity*zero in the existing
// accumulation cases takes a different extended-arithmetic sign dispatch.
bool rational_zero_left_sub_accumulation_causes() {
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
bool
check_rational_sqrt_literal_relation(const mpq_class& q,
                                     Rounding_Dir dir,
                                     const mpq_class& expected,
                                     Result expected_status) {
  const Extended_Rational input(q, ROUND_NOT_NEEDED);
  Extended_Rational output = extended_rational(17, 5);
  const Result status = sqrt_assign_r(output, input, dir);
  if (result_class(status) != VC_NORMAL
      || (status & (V_OVERFLOW | V_UNREPRESENTABLE)) != 0)
    return false;
  const mpq_class value = output.raw_value();
  const mpq_class square = value*value;
  // Result relates the exact root to the computed value, not conversely.
  const Result_Relation required = square < q ? VR_GT
    : square > q ? VR_LT : VR_EQ;
  const bool directed_bound = (!round_down(dir) && !round_up(dir))
    || (round_down(dir) ? square <= q : square >= q);
  if (status != expected_status || value != expected || value < 0
      || (result_relation(status) & required) == 0 || !directed_bound
      || input.raw_value() != q) {
    nout << "rational sqrt relation: q=" << q << " output=" << value
         << " expected=" << expected << " direction=" << dir
         << " status=" << status << " expected status=" << expected_status
         << " square relation=" << required << std::endl;
    return false;
  }
  return true;
}

struct Rational_Sqrt_Literal_Bounds {
  mpq_class input;
  mpq_class lower;
  mpq_class upper;
};

bool
rational_sqrt_reciprocal_strict_exact_division() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(4);
    // 256/q is an integer, but these roots are irrational. The division
    // relation is equality, so the integer-root relation must be reversed.
    const Rational_Sqrt_Literal_Bounds cases[] = {
      {mpq_class(1, 2), mpq_class(16, 23), mpq_class(8, 11)},
      {mpq_class(1, 8), mpq_class(8, 23), mpq_class(16, 45)}
    };
    for (const auto& c : cases) {
      if (!check_rational_sqrt_literal_relation(c.input,
            ROUND_DOWN | ROUND_STRICT_RELATION, c.lower, V_GT)
          || !check_rational_sqrt_literal_relation(c.input,
            ROUND_UP | ROUND_STRICT_RELATION, c.upper, V_LT))
        return false;
    }
  }
  return irrational_precision() == saved;
}

bool
rational_sqrt_reciprocal_strict_inexact_division() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(4);
    // 256/q is not an integer. Its strict division result has precedence;
    // composing same-direction rounding preserves strictness before inversion.
    const Rational_Sqrt_Literal_Bounds cases[] = {
      {mpq_class(3, 5), mpq_class(16, 21), mpq_class(4, 5)},
      {mpq_class(5, 7), mpq_class(16, 19), mpq_class(8, 9)}
    };
    for (const auto& c : cases) {
      if (!check_rational_sqrt_literal_relation(c.input,
            ROUND_DOWN | ROUND_STRICT_RELATION, c.lower, V_GT)
          || !check_rational_sqrt_literal_relation(c.input,
            ROUND_UP | ROUND_STRICT_RELATION, c.upper, V_LT))
        return false;
    }
  }
  return irrational_precision() == saved;
}

bool
rational_sqrt_reciprocal_nonstrict_exact_division() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(4);
    const Rational_Sqrt_Literal_Bounds cases[] = {
      {mpq_class(1, 2), mpq_class(16, 23), mpq_class(8, 11)},
      {mpq_class(1, 8), mpq_class(8, 23), mpq_class(16, 45)}
    };
    for (const auto& c : cases) {
      if (!check_rational_sqrt_literal_relation(c.input,
            ROUND_DOWN, c.lower, V_GE)
          || !check_rational_sqrt_literal_relation(c.input,
            ROUND_UP, c.upper, V_LE))
        return false;
    }
  }
  return irrational_precision() == saved;
}

bool
rational_sqrt_reciprocal_nonstrict_inexact_division() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(4);
    const Rational_Sqrt_Literal_Bounds cases[] = {
      {mpq_class(3, 5), mpq_class(16, 21), mpq_class(4, 5)},
      {mpq_class(5, 7), mpq_class(16, 19), mpq_class(8, 9)}
    };
    for (const auto& c : cases) {
      if (!check_rational_sqrt_literal_relation(c.input,
            ROUND_DOWN, c.lower, V_GE)
          || !check_rational_sqrt_literal_relation(c.input,
            ROUND_UP, c.upper, V_LE))
        return false;
    }
  }
  return irrational_precision() == saved;
}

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
      {mpq_class(1), mpq_class(1)}
    };
    for (const auto& c : cases) {
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP,
                               ROUND_DOWN | ROUND_STRICT_RELATION,
                               ROUND_UP | ROUND_STRICT_RELATION}) {
        const Result expected = round_strict_relation(dir) ? V_EQ
          : round_down(dir) ? V_GE : V_LE;
        if (!check_rational_sqrt_literal_relation(c.first, dir,
                                                  c.second, expected))
          return false;
      }
    }
  }
  return irrational_precision() == saved;
}

bool
rational_sqrt_zero_relation_controls() {
  const unsigned saved = irrational_precision();
  for (unsigned precision : {1U, 4U, 12U}) {
    const Scoped_Irrational_Precision scope(precision);
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP,
                             ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE}) {
      if (!check_rational_sqrt_literal_relation(mpq_class(0), dir,
                                                mpq_class(0), V_EQ))
        return false;
    }
  }
  return irrational_precision() == saved;
}

bool
rational_sqrt_direct_relation_controls() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(4);
    const Rational_Sqrt_Literal_Bounds cases[] = {
      {mpq_class(2), mpq_class(11, 8), mpq_class(23, 16)},
      {mpq_class(7, 3), mpq_class(3, 2), mpq_class(25, 16)},
      {mpq_class(17, 16), mpq_class(1), mpq_class(17, 16)},
      {mpq_class(9, 4), mpq_class(3, 2), mpq_class(3, 2)}
    };
    for (const auto& c : cases) {
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP,
                               ROUND_DOWN | ROUND_STRICT_RELATION,
                               ROUND_UP | ROUND_STRICT_RELATION}) {
        const bool down = round_down(dir);
        const mpq_class& value = down ? c.lower : c.upper;
        const bool exact = value*value == c.input;
        const Result expected = !round_strict_relation(dir)
          ? (down ? V_GE : V_LE) : exact ? V_EQ : (down ? V_GT : V_LT);
        if (!check_rational_sqrt_literal_relation(c.input, dir,
                                                  value, expected))
          return false;
      }
    }
  }
  return irrational_precision() == saved;
}

bool
rational_sqrt_ignore_relation_controls() {
  const unsigned saved = irrational_precision();
  {
    const Scoped_Irrational_Precision scope(4);
    // ROUND_IGNORE combines upward integer division with downward integer
    // square root. These literal results have valid V_LE relations; their
    // flags must not be inverted. No general directed-bound claim is made.
    const std::pair<mpq_class, mpq_class> cases[] = {
      {mpq_class(1, 2), mpq_class(8, 11)},
      {mpq_class(3, 5), mpq_class(4, 5)},
      {mpq_class(1, 4), mpq_class(1, 2)},
      {mpq_class(1), mpq_class(1)},
      {mpq_class(9, 4), mpq_class(3, 2)}
    };
    for (const auto& c : cases) {
      if (!check_rational_sqrt_literal_relation(c.first, ROUND_IGNORE,
                                                c.second, V_LE))
        return false;
    }
  }
  return irrational_precision() == saved;
}

// Restore both the caller's rounding mode and exception flags after each lane.
struct Scalar_Environment {
  std::fenv_t saved;
  const bool valid;
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP Scalar_Environment() : valid(std::fegetenv(&saved) == 0) {}
  PPL_TEST_UNUSED_WITHOUT_NATIVE_FP ~Scalar_Environment() { if (valid) std::fesetenv(&saved); }
};

PPL_TEST_UNUSED_WITHOUT_NATIVE_FP mpq_class scalar_dyadic(int exponent) {
  mpq_class value(1);
  if (exponent >= 0) value.get_num() <<= static_cast<unsigned>(exponent);
  else value.get_den() <<= static_cast<unsigned>(-exponent);
  value.canonicalize();
  return value;
}

PPL_TEST_UNUSED_WITHOUT_NATIVE_FP std::vector<Rounding_Dir> scalar_directions() {
  std::vector<Rounding_Dir> result{ROUND_IGNORE};
#if PPL_CAN_CONTROL_FPU
  result.push_back(ROUND_DOWN);
  result.push_back(ROUND_UP);
  result.push_back(ROUND_DOWN | ROUND_STRICT_RELATION);
  result.push_back(ROUND_UP | ROUND_STRICT_RELATION);
#endif // PPL_CAN_CONTROL_FPU
  return result;
}

template <typename T, typename Policy>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool scalar_finite_result(const Checked_Number<T, Policy>& value,
                          Result status, const mpq_class& exact,
                          Rounding_Dir dir, const mpq_class* literal = nullptr) {
  if (result_class(status) != VC_NORMAL
      || (status & (V_UNREPRESENTABLE | V_OVERFLOW)) != 0) return false;
  const T payload = value.raw_value();
  if (!std::isfinite(payload)) return false;
  const mpq_class actual = exact_value(payload);
  const int comparison = cmp(exact, actual);
  const Result_Relation truth = comparison < 0 ? VR_LT
    : comparison > 0 ? VR_GT : VR_EQ;
  bool ok = (result_relation(status) & truth) == truth
    && (!round_down(dir) || actual <= exact)
    && (!round_up(dir) || actual >= exact)
    && (!literal || actual == *literal);
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
  if (round_strict_relation(dir)) ok &= result_relation(status) == truth;
#endif // PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
  if (!ok) nout << "scalar result " << status << " actual " << actual
                << " exact " << exact << " direction " << dir << '\n';
  return ok;
}

template <typename T>
struct Scalar_Special_Policy : Arithmetic_Policy<T, true, true> {
  static constexpr bool check_inf_mod = true;
};

template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool scalar_arithmetic_family(unsigned family) {
  using Number = Checked_Number<T, Arithmetic_Policy<T, true, true>>;
  if (std::numeric_limits<T>::radix != 2) return true;
  Scalar_Environment environment;
  if (!environment.valid) return false;
  const int digits = std::numeric_limits<T>::digits;
  const auto directions = scalar_directions();
  Number out;
  if (family == 0 || family == 1) {
    const int exponent = family == 0 ? -digits : 1 - digits;
    const T step = std::ldexp(T(1), exponent);
    const mpq_class rational_step = scalar_dyadic(exponent);
    if (exact_value(step) != rational_step) return false;
    for (int sign : {-1, 1}) {
      const T left = family == 0 ? T(sign) : T(sign) * (T(1) + step);
      const T right = family == 0 ? step : T(1) + step;
      mpq_class exact = mpq_class(sign) * (1 + rational_step);
      if (family == 1) exact *= 1 + rational_step;
      mpq_class low(1), high = 1 + 2*rational_step;
      if (family == 1) {
        low += 2*rational_step;
        high += rational_step;
      }
      for (Rounding_Dir dir : directions) {
#if PPL_CAN_CONTROL_FPU
        const auto saved = fpu_get_rounding_direction();
#endif // PPL_CAN_CONTROL_FPU
        const Result status = family == 0
          ? add_assign_r(out, left, T(sign) * right, dir)
          : mul_assign_r(out, left, right, dir);
#if PPL_CAN_CONTROL_FPU
        if (fpu_get_rounding_direction() != saved) return false;
#endif // PPL_CAN_CONTROL_FPU
        mpq_class bound;
        const mpq_class* required = nullptr;
        if (round_down(dir) || round_up(dir)) {
          bound = round_down(dir) ? low : high;
          if (sign < 0) bound = -(round_down(dir) ? high : low);
          required = &bound;
        }
        if (!scalar_finite_result(out, status, exact, dir, required)) return false;
        if (family == 0) {
          // Subtraction exercises the same tie with a distinct public dispatch.
          const Result difference = sub_assign_r(out, left, -T(sign)*right, dir);
          if (!scalar_finite_result(out, difference, exact, dir, required)) return false;
        }
      }
    }
    if (family == 0) {
      const mpq_class zero(0), two(2);
      if (!scalar_finite_result(out,
              sub_assign_r(out, T(1.5), T(1.5), ROUND_NOT_NEEDED),
              zero, ROUND_NOT_NEEDED, &zero)
          || !scalar_finite_result(out,
              add_assign_r(out, T(1), T(1), ROUND_NOT_NEEDED),
              two, ROUND_NOT_NEEDED, &two)) return false;
    }
  }
  else if (family == 2) {
    if (std::numeric_limits<T>::has_denorm != std::denorm_present) return true;
    const T minimum = std::numeric_limits<T>::denorm_min();
    const mpq_class m = scalar_dyadic(std::numeric_limits<T>::min_exponent - digits);
    const T three = std::ldexp(minimum, 1) + minimum;
    if (exact_value(minimum) != m || exact_value(three) != 3*m) return false;
    for (int sign : {-1, 1}) {
      const mpq_class exact = mpq_class(sign) * 3*m/2;
      for (Rounding_Dir dir : directions) {
#if PPL_CAN_CONTROL_FPU
        const auto saved = fpu_get_rounding_direction();
#endif // PPL_CAN_CONTROL_FPU
        const Result status = div_assign_r(out, T(sign)*three, T(2), dir);
#if PPL_CAN_CONTROL_FPU
        if (fpu_get_rounding_direction() != saved) return false;
#endif // PPL_CAN_CONTROL_FPU
        mpq_class bound;
        const mpq_class* required = nullptr;
        if (round_down(dir) || round_up(dir)) {
          bound = m;
          if ((sign > 0 && round_up(dir)) || (sign < 0 && round_down(dir)))
            bound *= 2;
          if (sign < 0) bound = -bound;
          required = &bound;
        }
        if (!scalar_finite_result(out, status, exact, dir, required)) return false;
      }
    }
  }
  else if (family == 3) {
    for (int q : {1, 2, 4, 9}) {
      for (Rounding_Dir dir : directions) {
#if PPL_CAN_CONTROL_FPU
        const auto saved = fpu_get_rounding_direction();
#endif // PPL_CAN_CONTROL_FPU
        const Result status = sqrt_assign_r(out, T(q), dir);
#if PPL_CAN_CONTROL_FPU
        if (fpu_get_rounding_direction() != saved) return false;
#endif // PPL_CAN_CONTROL_FPU
        if (result_class(status) != VC_NORMAL
            || (status & (V_UNREPRESENTABLE | V_OVERFLOW)) != 0) return false;
        const T payload = out.raw_value();
        if (!std::isfinite(payload) || payload <= 0) return false;
        const mpq_class root = exact_value(payload);
        const int comparison = cmp(mpq_class(q), mpq_class(root*root));
        const Result_Relation truth = comparison < 0 ? VR_LT
          : comparison > 0 ? VR_GT : VR_EQ;
        if ((result_relation(status) & truth) != truth
            || (round_down(dir) && comparison < 0)
            || (round_up(dir) && comparison > 0)) return false;
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
        if (round_strict_relation(dir) && result_relation(status) != truth) return false;
#endif // PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
        if (q != 2 && root != (q == 1 ? 1 : q == 4 ? 2 : 3)) return false;
      }
      if (q != 2) {
        const mpq_class root(q == 1 ? 1 : q == 4 ? 2 : 3);
        if (!scalar_finite_result(out, sqrt_assign_r(out, T(q), ROUND_NOT_NEEDED),
                                 root, ROUND_NOT_NEEDED, &root)) return false;
      }
    }
  }
  else if (family == 4) {
    // These powers remain finite in every supported binary native format.
    for (unsigned exponent : {0U, 1U, 7U, 20U}) {
      const mpq_class factor = scalar_dyadic(static_cast<int>(exponent));
      for (int sign : {-1, 1}) {
        const T input = T(sign)*T(1.25);
        const mpq_class product = mpq_class(sign)*mpq_class(5, 4)*factor;
        const mpq_class quotient = mpq_class(sign)*mpq_class(5, 4)/factor;
        for (Rounding_Dir dir : directions) {
          if (!scalar_finite_result(out, mul_2exp_assign_r(out, input, exponent, dir),
                                   product, dir, &product)
              || !scalar_finite_result(out, div_2exp_assign_r(out, input, exponent, dir),
                                      quotient, dir, &quotient)) return false;
          Number history;
          const Result first = mul_2exp_assign_r(history, input, exponent, dir);
          if (!scalar_finite_result(history, first, product, dir, &product)) return false;
          const mpq_class original = mpq_class(sign)*mpq_class(5, 4);
          if (!scalar_finite_result(history,
                  div_2exp_assign_r(history, history, exponent, dir),
                  original, dir, &original)) return false;
        }
      }
    }
  }
  else if (family == 6) {
    using Special = Checked_Number<T, Scalar_Special_Policy<T>>;
    Special x, y, result;
    const T infinity = std::numeric_limits<T>::infinity();
    for (Rounding_Dir dir : directions) {
      for (int sign : {-1, 1}) {
        x.raw_value() = T(sign)*infinity;
        y.raw_value() = -T(sign)*infinity;
        if (!special_cause(add_assign_r(result, x, y, dir), V_INF_ADD_INF)
            || !special_cause(sub_assign_r(result, x, x, dir), V_INF_SUB_INF)
            || !special_cause(mul_assign_r(result, T(0), x, dir), V_INF_MUL_ZERO)
            || !special_cause(div_assign_r(result, x, y, dir), V_INF_DIV_INF)
            || !special_cause(div_assign_r(result, T(sign), T(0), dir), V_DIV_ZERO)
            || !special_cause(rem_assign_r(result, x, T(2), dir), V_INF_MOD)) return false;
        const Result sum = add_assign_r(result, x, x, dir);
        const Result_Class expected = sign > 0 ? VC_PLUS_INFINITY : VC_MINUS_INFINITY;
        // Native floating arithmetic may return lazy class information.
        // Its successful payload must still be the literal signed infinity.
        if ((result_class(sum) != VC_NORMAL && result_class(sum) != expected)
            || (sum & (V_UNREPRESENTABLE | V_OVERFLOW)) != 0
            || result_class(result.classify(true, true, true)) != expected
            || !std::isinf(result.raw_value())
            || std::signbit(result.raw_value()) != (sign < 0)) {
          nout << "same-sign infinity sum: digits=" << digits
               << " sign=" << sign << " direction=" << dir
               << " result=" << sum << " expected class=" << expected << '\n';
          return false;
        }
        const mpq_class one(sign), finite(sign*3);
        if (!scalar_finite_result(result, div_assign_r(result, T(sign*3), T(3), dir),
                                  one, dir, &one)
            || !scalar_finite_result(result, rem_assign_r(result, T(sign*3), x, dir),
                                    finite, dir, &finite)) return false;
      }
      x.raw_value() = std::numeric_limits<T>::quiet_NaN();
      if (!special_cause(add_assign_r(result, x, T(1), dir), V_NAN)) return false;
    }
  }
  else if (family == 7) {
    for (T input : {T(0), -T(0), T(1.5), T(-1.5)}) {
      const mpq_class exact = exact_value(input);
      mpz_class floor_value, ceil_value, trunc_value;
      mpz_fdiv_q(floor_value.get_mpz_t(), exact.get_num().get_mpz_t(), exact.get_den().get_mpz_t());
      mpz_cdiv_q(ceil_value.get_mpz_t(), exact.get_num().get_mpz_t(), exact.get_den().get_mpz_t());
      mpz_tdiv_q(trunc_value.get_mpz_t(), exact.get_num().get_mpz_t(), exact.get_den().get_mpz_t());
      for (Rounding_Dir dir : directions) {
        const mpq_class floor_q(floor_value), ceil_q(ceil_value), trunc_q(trunc_value);
        const mpq_class negative(-exact);
        mpq_class absolute(exact);
        if (absolute < 0) absolute = -absolute;
        if (!scalar_finite_result(out, floor_assign_r(out, input, dir), floor_q, dir, &floor_q)
            || !scalar_finite_result(out, ceil_assign_r(out, input, dir), ceil_q, dir, &ceil_q)
            || !scalar_finite_result(out, trunc_assign_r(out, input, dir), trunc_q, dir, &trunc_q)
            || !scalar_finite_result(out, neg_assign_r(out, input, dir), negative, dir, &negative)
            || (input == 0 && std::signbit(out.raw_value()) == std::signbit(input))
            || !scalar_finite_result(out, abs_assign_r(out, input, dir), absolute, dir, &absolute)
            || (input == 0 && std::signbit(out.raw_value()))) return false;
        Number history;
        const Result first = neg_assign_r(history, input, dir);
        if (!scalar_finite_result(history, first, negative, dir, &negative)
            || !scalar_finite_result(history, neg_assign_r(history, history, dir), exact, dir, &exact)) return false;
      }
    }
  }
  return true;
}

template <typename Source, typename Destination>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool scalar_narrowing_pair() {
  if (std::numeric_limits<Source>::radix != 2
      || std::numeric_limits<Destination>::radix != 2
      || std::numeric_limits<Source>::digits <= std::numeric_limits<Destination>::digits)
    return true;
  Scalar_Environment environment;
  if (!environment.valid) return false;
  using Input = Checked_Number<Source, Arithmetic_Policy<Source, true, true>>;
  using Output = Checked_Number<Destination, Arithmetic_Policy<Destination, true, true>>;
  const int precision = std::numeric_limits<Destination>::digits;
  const mpq_class half_step = scalar_dyadic(-precision);
  const Source half = std::ldexp(Source(1), -precision);
  for (int sign : {-1, 1}) {
    for (bool halfway : {false, true}) {
      Input input;
      input.raw_value() = Source(sign)*(Source(1) + (halfway ? half : Source(0)));
      const mpq_class exact = mpq_class(sign)*(1 + (halfway ? half_step : mpq_class(0)));
      if (exact_value(input.raw_value()) != exact) return false;
      for (Rounding_Dir dir : scalar_directions()) {
        Output out;
#if PPL_CAN_CONTROL_FPU
        const auto saved = fpu_get_rounding_direction();
#endif // PPL_CAN_CONTROL_FPU
        const Result status = assign_r(out, input, dir);
#if PPL_CAN_CONTROL_FPU
        if (fpu_get_rounding_direction() != saved) return false;
#endif // PPL_CAN_CONTROL_FPU
        mpq_class bound;
        const mpq_class* required = nullptr;
        if (!halfway || round_down(dir) || round_up(dir)) {
          const mpq_class low(1), high(1 + 2*half_step);
          bound = mpq_class(sign);
          if (halfway) {
            bound = round_down(dir) ? low : high;
            if (sign < 0) bound = -(round_down(dir) ? high : low);
          }
          required = &bound;
        }
        if (!scalar_finite_result(out, status, exact, dir, required)) return false;
      }
    }
  }
  return true;
}

bool scalar_supported_family(PPL_TEST_UNUSED_WITHOUT_NATIVE_FP unsigned family) {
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

bool direct_scalar_add_sub_tie_and_cancellation() { return scalar_supported_family(0); }
bool direct_scalar_product_near_one() { return scalar_supported_family(1); }
bool division_at_subnormal_halfway() { return scalar_supported_family(2); }
bool direct_native_square_root_brackets() { return scalar_supported_family(3); }
bool finite_power_of_two_scaling_boundaries() { return scalar_supported_family(4); }
bool supported_native_narrowing_halfway() {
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
bool direct_scalar_nonfinite_causes() { return scalar_supported_family(6); }
bool signed_zero_rounding_and_unary_histories() { return scalar_supported_family(7); }

} // namespace

#undef PPL_TEST_UNUSED_WITHOUT_NATIVE_FP

BEGIN_MAIN
  DO_TEST(floating_accumulations);
  DO_TEST(integer_divisions);
  DO_TEST(integer_division_allocations);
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
END_MAIN

/* Test floating multiply-accumulate and integer division contracts.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include <cfenv>
#include <cmath>
#include <limits>
#include <vector>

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
mpq_class exact_value(T value) {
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
bool check_accumulations() {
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
#if PPL_HAVE_DECL_FMAF && defined(FP_FAST_FMAF)
  if (std::is_same<T, float>::value && output != largest) {
    return false;
  }
#endif
#if PPL_HAVE_DECL_FMA && defined(FP_FAST_FMA)
  if (std::is_same<T, double>::value && output != largest) {
    return false;
  }
#endif
#if PPL_HAVE_DECL_FMAL && defined(FP_FAST_FMAL)
  if (std::is_same<T, long double>::value && output != largest) {
    return false;
  }
#endif
  return cancellation != V_INF_ADD_INF && cancellation != V_INF_SUB_INF;
}

template <typename T>
bool integer_is_representable(const mpz_class& integer) {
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
bool check_integer_division(T x, T y) {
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
          const T above = std::nextafter(output,
                                        std::numeric_limits<T>::infinity());
          const T below = std::nextafter(output,
                                        -std::numeric_limits<T>::infinity());
          if ((round_down(dir) && std::isfinite(above)
               && exact_value(above) <= integer)
              || (round_up(dir) && std::isfinite(below)
                  && exact_value(below) >= integer)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

template <typename T>
bool check_divisions() {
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
bool accumulations_for_type() {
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
  Count_GMP_Allocations() {
    mp_get_memory_functions(&original_allocate, &original_reallocate,
                           &original_free);
    // Delegate to the existing allocator family, including for objects that
    // outlive this scope. Restore all callbacks before test stream teardown.
    mp_set_memory_functions(counted_allocate, counted_reallocate, original_free);
  }
  ~Count_GMP_Allocations() {
    mp_set_memory_functions(original_allocate, original_reallocate, original_free);
  }
};

template <typename T>
bool check_integer_division_allocations() {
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

} // namespace

BEGIN_MAIN
  DO_TEST(floating_accumulations);
  DO_TEST(integer_divisions);
  DO_TEST(integer_division_allocations);
END_MAIN

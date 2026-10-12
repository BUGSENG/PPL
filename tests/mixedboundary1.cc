/* Test mixed comparisons and checked interval boundary dispatch.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include <cmath>
#include <cfenv>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>

// Keep optional native helpers available without warnings when no native
// floating-point type satisfies the configured support requirements.
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#define PPL_TEST_UNUSED_WITHOUT_NATIVE_FP
#else // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
#define PPL_TEST_UNUSED_WITHOUT_NATIVE_FP [[maybe_unused]]
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

namespace {

template <typename T>
mpq_class exact_value(T value) {
  if constexpr (std::is_integral<T>::value) {
    using U = typename std::make_unsigned<T>::type;
    const bool negative = std::is_signed<T>::value && value < 0;
    const U magnitude = negative ? U(0) - static_cast<U>(value)
                                 : static_cast<U>(value);
    mpz_class integer;
    mpz_import(integer.get_mpz_t(), 1, 1, sizeof(U), 0, 0, &magnitude);
    return mpq_class(negative ? -integer : integer);
  }
  else {
    if (!std::isfinite(value)) {
      throw std::invalid_argument("Nonfinite input to finite-value oracle.");
    }
    if (value == 0) {
      return 0;
    }
    const bool negative = value < 0;
    int exponent;
    T fraction = std::frexp(negative ? -value : value, &exponent);
    mpz_class bits(0);
    const int digits = std::numeric_limits<T>::digits;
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
}

mpq_class exact_value(const mpz_class& value) { return mpq_class(value); }
mpq_class exact_value(const mpq_class& value) { return value; }

template <typename T, typename P>
mpq_class exact_value(const Checked_Number<T, P>& value) {
  return exact_value(value.raw_value());
}

template <typename I, typename F>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool mixed_pair() {
  const I integers[] = {I(0), I(1), I(2), std::numeric_limits<I>::min(),
                         std::numeric_limits<I>::max()};
  // Populate at runtime: GCC 12 on aarch64 misemits constant tables
  // containing double denorm_min(), also corrupting adjacent table data.
  std::vector<F> floats;
  floats.reserve(23);
  floats.push_back(F(0));
  floats.push_back(-F(0));
  floats.push_back(F(0.5));
  floats.push_back(F(-0.5));
  floats.push_back(F(1));
  floats.push_back(F(-1));
  floats.push_back(std::numeric_limits<F>::min());
  floats.push_back(-std::numeric_limits<F>::min());
  floats.push_back(std::numeric_limits<F>::denorm_min());
  floats.push_back(std::numeric_limits<F>::max());
  floats.push_back(-std::numeric_limits<F>::max());
  for (int exponent : {std::numeric_limits<F>::digits,
                        std::numeric_limits<I>::digits}) {
    const F power = std::ldexp(F(1), exponent);
    for (F value : {power, std::nextafter(power, F(0)),
                    std::nextafter(power, std::numeric_limits<F>::infinity())}) {
      floats.push_back(value);
      floats.push_back(-value);
    }
  }
  for (I integer : integers) {
    for (F value : floats) {
      const mpq_class qi = exact_value(integer);
      const mpq_class qf = exact_value(value);
      const auto saved = fpu_get_rounding_direction();
      if (equal(integer, value) != (qi == qf)
          || equal(value, integer) != (qf == qi)
          || less_than(integer, value) != (qi < qf)
          || less_than(value, integer) != (qf < qi)
          || less_or_equal(integer, value) != (qi <= qf)
          || less_or_equal(value, integer) != (qf <= qi)
          || fpu_get_rounding_direction() != saved) {
        nout << "mixed comparison mismatch: integer=" << qi
             << ", floating=" << qf << endl;
        return false;
      }
    }
    const F inf = std::numeric_limits<F>::infinity();
    const F nan = std::numeric_limits<F>::quiet_NaN();
    using IP = Checked_Number_Transparent_Policy<I>;
    using FP = Checked_Number_Transparent_Policy<F>;
    if (equal(integer, inf) || equal(integer, -inf)
        || !less_than(integer, inf) || less_than(integer, -inf)
        || !less_or_equal(integer, inf) || less_or_equal(integer, -inf)
        || less_than(inf, integer) || !less_than(-inf, integer)
        || less_or_equal(inf, integer) || !less_or_equal(-inf, integer)
        || equal(integer, nan) || equal(nan, integer)
        || less_than(integer, nan) || less_than(nan, integer)
        || less_or_equal(integer, nan) || less_or_equal(nan, integer)
        || Checked::cmp_generic<IP, FP>(integer, nan) != VR_EMPTY
        || Checked::cmp_generic<FP, IP>(nan, integer) != VR_EMPTY) {
      nout << "mixed special-value mismatch" << endl;
      return false;
    }
  }
  return true;
}

template <typename F>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool mixed_for_float() {
  return mixed_pair<signed char, F>() && mixed_pair<unsigned char, F>()
    && mixed_pair<short, F>() && mixed_pair<unsigned short, F>()
    && mixed_pair<int, F>() && mixed_pair<unsigned int, F>()
    && mixed_pair<long, F>() && mixed_pair<unsigned long, F>()
    && mixed_pair<long long, F>() && mixed_pair<unsigned long long, F>();
}

template <typename F, typename G>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool gmp_mixed_pair() {
  mpz_class huge(1);
  huge <<= 2000;
  const G numbers[] = {G(0), G(1), G(-1), G(huge), G(-huge)};
  // Avoid the same GCC constant-table issue as in mixed_pair().
  std::vector<F> values;
  values.reserve(9);
  values.push_back(F(0));
  values.push_back(-F(0));
  values.push_back(F(0.5));
  values.push_back(F(-0.5));
  values.push_back(F(1)/F(3));
  values.push_back(std::numeric_limits<F>::min());
  values.push_back(std::numeric_limits<F>::denorm_min());
  values.push_back(std::numeric_limits<F>::max());
  values.push_back(-std::numeric_limits<F>::max());
  for (const G& number : numbers) {
    const mpq_class qg = exact_value(number);
    for (F value : values) {
      const mpq_class qf = exact_value(value);
      if (equal(number, value) != (qg == qf)
          || equal(value, number) != (qf == qg)
          || less_than(number, value) != (qg < qf)
          || less_than(value, number) != (qf < qg)
          || less_or_equal(number, value) != (qg <= qf)
          || less_or_equal(value, number) != (qf <= qg)) {
        return false;
      }
    }
    const F inf = std::numeric_limits<F>::infinity();
    const F nan = std::numeric_limits<F>::quiet_NaN();
    if (equal(number, nan) || equal(nan, number)
        || less_than(number, nan) || less_than(nan, number)
        || less_or_equal(number, nan) || less_or_equal(nan, number)
        || !less_than(number, inf) || !less_or_equal(number, inf)
        || less_than(number, -inf) || less_or_equal(number, -inf)
        || less_than(inf, number) || less_or_equal(inf, number)
        || !less_than(-inf, number) || !less_or_equal(-inf, number)) {
      return false;
    }
  }
  // An exact rational fraction also exercises the retained, noninteger path.
  if constexpr (std::is_same<G, mpq_class>::value) {
    const mpq_class fraction(1, 3);
    const F above = F(1)/F(3);
    return !equal(above, fraction) && !equal(fraction, above)
      && less_than(fraction, above) && !less_or_equal(above, fraction);
  }
  return true;
}

template <typename F>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool finite_oracle_for_float() {
  for (F value : {std::numeric_limits<F>::quiet_NaN(),
                   std::numeric_limits<F>::infinity(),
                   -std::numeric_limits<F>::infinity()}) {
    try {
      exact_value(value);
    }
    catch (const std::invalid_argument&) {
      continue;
    }
    return false;
  }
  return true;
}

bool finite_oracle() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = ok && finite_oracle_for_float<float>();
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = ok && finite_oracle_for_float<double>();
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = ok && finite_oracle_for_float<long double>();
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

bool mixed_comparisons() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  // Directed native arithmetic follows the library's upward FPU convention.
  const auto saved = fpu_get_rounding_direction();
  fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = ok && mixed_for_float<float>()
    && gmp_mixed_pair<float, mpz_class>() && gmp_mixed_pair<float, mpq_class>();
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = ok && mixed_for_float<double>()
    && gmp_mixed_pair<double, mpz_class>() && gmp_mixed_pair<double, mpq_class>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = ok && mixed_for_float<long double>()
    && gmp_mixed_pair<long double, mpz_class>()
    && gmp_mixed_pair<long double, mpq_class>();
#endif
  // Generic checked conversions use FE_INEXACT as scratch state, but leave
  // the rounding direction and unrelated exceptions intact.
  std::feclearexcept(FE_ALL_EXCEPT);
  std::feraiseexcept(FE_INVALID);
#if PPL_SUPPORTED_FLOAT
  const long long value = (1LL << 24) + 1;
  const float rounded = std::ldexp(1.0f, 24);
  ok = ok && !equal(rounded, value) && less_or_equal(rounded, value)
    && (std::fetestexcept(FE_INVALID) != 0)
    && fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
#endif
  std::feclearexcept(FE_ALL_EXCEPT);
  fpu_set_rounding_direction(saved);
  return ok;
#else
  return true;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
}

template <typename T>
bool finite_boundaries() {
  using namespace Boundary_NS;
  for (Boundary_Type side : {LOWER, UPPER}) {
    for (int operation : {0, 1, 2, 3}) {
      const Boundary_Type second_side = operation == 1
        ? (side == LOWER ? UPPER : LOWER) : side;
      for (bool open1 : {false, true}) {
        for (bool open2 : {false, true}) {
          for (int alias : {0, 1, 2}) {
            T x, y, separate;
            assign_r(x, 7, ROUND_NOT_NEEDED);
            assign_r(y, 3, ROUND_NOT_NEEDED);
            assign_r(separate, 0, ROUND_NOT_NEEDED);
            Rational_Interval_Info xi, yi, info;
            xi.clear(); yi.clear(); info.clear();
            xi.set_boundary_property(side, OPEN, open1);
            yi.set_boundary_property(second_side, OPEN, open2);
            T& to = alias == 1 ? x : alias == 2 ? y : separate;
            Rational_Interval_Info& ti = alias == 1 ? xi : alias == 2 ? yi : info;
            mpq_class expected;
            if (operation == 0) expected = 10;
            else if (operation == 1) expected = 4;
            else if (operation == 2) expected = 21;
            else expected = mpq_class(7, 3);
            Result r;
            if (operation == 0) {
              r = Boundary_NS::add_assign(side, to, ti, side, x, xi,
                                           second_side, y, yi);
            }
            else if (operation == 1) {
              r = Boundary_NS::sub_assign(side, to, ti, side, x, xi,
                                           second_side, y, yi);
            }
            else if (operation == 2) {
              r = Boundary_NS::mul_assign(side, to, ti, side, x, xi,
                                           second_side, y, yi);
            }
            else {
              r = Boundary_NS::div_assign(side, to, ti, side, x, xi,
                                           second_side, y, yi);
            }
            const mpq_class actual = exact_value(to);
            const bool inexact = actual != expected;
            if ((side == LOWER && actual > expected)
                || (side == UPPER && actual < expected)
                || ti.get_boundary_property(side, SPECIAL)
                || ti.get_boundary_property(side, OPEN)
                     != (open1 || open2 || inexact)
                || ((result_relation(r) & (actual < expected ? VR_GT
                       : actual > expected ? VR_LT : VR_EQ)) == 0)) {
              nout << "finite boundary mismatch: op=" << operation
                   << ", side=" << side << ", alias=" << alias
                   << ", actual=" << actual << ", expected=" << expected
                   << ", open=" << ti.get_boundary_property(side, OPEN)
                   << ", r=" << r << ", type=" << typeid(T).name() << endl;
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

bool gmp_division_aliases() {
  for (long numerator : {-7, -6, 6, 7}) {
    for (long denominator : {-3, 3}) {
      mpq_class exact(numerator, denominator);
      exact.canonicalize();
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP,
                               ROUND_DOWN | ROUND_STRICT_RELATION,
                               ROUND_UP | ROUND_STRICT_RELATION}) {
        for (int alias : {0, 1, 2}) {
          mpz_class x(numerator), y(denominator), separate;
          mpz_class& to = alias == 1 ? x : alias == 2 ? y : separate;
          const Result r = div_assign_r(to, x, y, dir);
          const mpq_class actual(to);
          const Result_Relation truth = actual < exact ? VR_GT
            : actual > exact ? VR_LT : VR_EQ;
          if ((result_relation(r) & truth) == 0
              || (round_down(dir) && actual > exact)
              || (round_up(dir) && actual < exact)
              || (round_strict_relation(dir) && result_relation(r) != truth)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

bool boundary_dispatch() {
  using namespace Boundary_NS;
  using Small = Checked_Number<signed char, Check_Overflow_Policy<signed char>>;
  if (!finite_boundaries<int>() || !finite_boundaries<Small>()
      || !finite_boundaries<mpz_class>() || !finite_boundaries<mpq_class>()) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!finite_boundaries<float>()) return false;
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!finite_boundaries<double>()) return false;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!finite_boundaries<long double>()) return false;
#endif
  // Finite operands may overflow the destination: the checked policy still
  // supplies a directed finite bound or an open, unbounded endpoint.
  for (Boundary_Type side : {LOWER, UPPER}) {
    for (int operation : {0, 2}) {
      Small x, y, to;
      assign_r(x, 120, ROUND_NOT_NEEDED);
      assign_r(y, operation == 0 ? 20 : 2, ROUND_NOT_NEEDED);
      Rational_Interval_Info xi, yi, ti;
      xi.clear(); yi.clear(); ti.clear();
      const Result r = operation == 0
        ? Boundary_NS::add_assign(side, to, ti, side, x, xi, side, y, yi)
        : Boundary_NS::mul_assign(side, to, ti, side, x, xi, side, y, yi);
      if (!ti.get_boundary_property(side, OPEN)
          || ti.get_boundary_property(side, SPECIAL) != (side == UPPER)
          || (side == LOWER && (to.raw_value() != 127 || r != V_GT))) {
        return false;
      }
    }
    // Metadata-encoded infinity is separate from the payload (which stays 7).
    mpq_class x(7), y(3), to;
    Rational_Interval_Info xi, yi, ti;
    xi.clear(); yi.clear(); ti.clear();
    xi.set_boundary_property(side, SPECIAL);
    xi.set_boundary_property(side, OPEN);
    Boundary_NS::add_assign(side, to, ti, side, x, xi, side, y, yi);
    if (!ti.get_boundary_property(side, SPECIAL)
        || !ti.get_boundary_property(side, OPEN)) {
      return false;
    }
  }
  return true;
}

// Check_Overflow_Policy reports a Result; it does not install an exception
// handler or implicit rounding mode.  Never evaluate an overflowing native
// expression while constructing the independent mathematical expectations.
template <typename T, typename Output>
bool
integer_result_matches(const Output& output, Result result,
                       const mpq_class& exact, Rounding_Dir dir) {
  const mpq_class low = exact_value(std::numeric_limits<T>::min());
  const mpq_class high = exact_value(std::numeric_limits<T>::max());
  const bool up = (dir & ROUND_DIR_MASK) == ROUND_UP;
  const bool down = (dir & ROUND_DIR_MASK) == ROUND_DOWN;
  if (exact < low) {
    return up ? result == V_LT_INF && exact_value(output) == low
              : result == (V_GT_MINUS_INFINITY | V_UNREPRESENTABLE);
  }
  if (exact > high) {
    return down ? result == V_GT_SUP && exact_value(output) == high
                : result == (V_LT_PLUS_INFINITY | V_UNREPRESENTABLE);
  }
  return result == V_EQ && exact_value(output) == exact;
}

template <typename T, typename Output>
bool
signed_overflow_results_for_output() {
  const T high = std::numeric_limits<T>::max();
  const T low = std::numeric_limits<T>::min();
  const T one = 1;
  const T minus_one = -1;
  const mpq_class exact_high = exact_value(high);
  const mpq_class exact_low = exact_value(low);
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                           ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION}) {
    Output output;
    if (assign_r(output, T(7), ROUND_NOT_NEEDED) != V_EQ
        || !integer_result_matches<T>(output,
          neg_assign_r(output, low, dir), -exact_low, dir)
        || !integer_result_matches<T>(output,
          div_assign_r(output, low, minus_one, dir), -exact_low, dir)
        || !integer_result_matches<T>(output,
          neg_assign_r(output, T(low + one), dir), -exact_low - 1, dir)) {
      return false;
    }
    // The existing checkedint1 primitive table already checks native
    // addition/subtraction.  Only add their checked-destination dispatch here.
    if constexpr (Is_Checked<Output>::value) {
      if (!integer_result_matches<T>(output,
            add_assign_r(output, high, one, dir), exact_high + 1, dir)
          || !integer_result_matches<T>(output,
            add_assign_r(output, low, minus_one, dir), exact_low - 1, dir)
          || !integer_result_matches<T>(output,
            sub_assign_r(output, low, one, dir), exact_low - 1, dir)
          || !integer_result_matches<T>(output,
            add_assign_r(output, T(high - one), one, dir), exact_high, dir)) {
        return false;
      }
    }
  }
  return true;
}

template <typename T>
bool
signed_overflow_results_for_type() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  return signed_overflow_results_for_output<T, T>()
    && signed_overflow_results_for_output<T, Number>();
}

bool
native_signed_overflow_results() {
  // signed char normally uses a wider intermediate; long long exercises
  // the checks that must avoid evaluating overflowing machine arithmetic.
  return signed_overflow_results_for_type<signed char>()
    && signed_overflow_results_for_type<signed int>()
    && signed_overflow_results_for_type<signed long long>();
}

template <typename T, typename Output>
bool
unsigned_overflow_results_for_output() {
  const T high = std::numeric_limits<T>::max();
  const T one = 1;
  const T zero = 0;
  const mpq_class exact_high = exact_value(high);
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                           ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION}) {
    Output output;
    if (assign_r(output, T(7), ROUND_NOT_NEEDED) != V_EQ
        || !integer_result_matches<T>(output,
          add_assign_r(output, high, one, dir), exact_high + 1, dir)
        || !integer_result_matches<T>(output,
          sub_assign_r(output, zero, one, dir), mpq_class(-1), dir)
        || !integer_result_matches<T>(output,
          neg_assign_r(output, one, dir), mpq_class(-1), dir)
        || !integer_result_matches<T>(output,
          mul_assign_r(output, high, T(2), dir), 2*exact_high, dir)
        || !integer_result_matches<T>(output,
          neg_assign_r(output, zero, dir), mpq_class(0), dir)
        || !integer_result_matches<T>(output,
          add_assign_r(output, T(high - one), one, dir), exact_high, dir)) {
      return false;
    }
  }
  return true;
}

bool
native_unsigned_overflow_results() {
  using Small = Checked_Number<unsigned char,
                               Check_Overflow_Policy<unsigned char>>;
  using Large = Checked_Number<unsigned long long,
                               Check_Overflow_Policy<unsigned long long>>;
  return unsigned_overflow_results_for_output<unsigned char, unsigned char>()
    && unsigned_overflow_results_for_output<unsigned char, Small>()
    && unsigned_overflow_results_for_output<unsigned long long,
                                            unsigned long long>()
    && unsigned_overflow_results_for_output<unsigned long long, Large>();
}

// This test supplies the application policy explicitly.  Overflow detection
// alone promises a Result, not that Check_Overflow_Policy itself throws.
// These calls are sequential, so a single cause witness serves both types.
Result integer_overflow_cause = V_EQ;

template <typename T>
struct Throwing_Integer_Overflow_Policy : Check_Overflow_Policy<T> {
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = ROUND_NOT_NEEDED;
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_DOWN;
  static constexpr Rounding_Dir ROUND_DEFAULT_FUNCTION = ROUND_DOWN;
  static void handle_result(Result result) {
    integer_overflow_cause = result;
    if (result_overflow(result) != 0) {
      throw_result_exception(result);
    }
  }
};

template <typename T, typename Action>
bool
has_integer_overflow_cause(Action action, Result expected) {
  integer_overflow_cause = V_EQ;
  try {
    action();
  }
  catch (const std::overflow_error&) {
    return integer_overflow_cause == expected;
  }
  catch (...) {
  }
  return false;
}

template <typename T>
bool
integer_operator_overflow_for_type() {
  using Number = Checked_Number<T, Throwing_Integer_Overflow_Policy<T>>;
  const Number high(std::numeric_limits<T>::max());
  const Number low(std::numeric_limits<T>::min());
  const Number one(T(1)), minus_one(T(-1));
  if ((one + one).raw_value() != T(2)
      || !has_integer_overflow_cause<T>([&]() { (void) (high + one); },
                                        V_GT_SUP)
      || !has_integer_overflow_cause<T>([&]() { (void) (low - one); },
                              V_GT_MINUS_INFINITY | V_UNREPRESENTABLE)) {
    return false;
  }
  // Negation and division overflow only when the signed range is asymmetric.
  if (-exact_value(low) > exact_value(std::numeric_limits<T>::max())) {
    return has_integer_overflow_cause<T>([&]() { (void) -low; }, V_GT_SUP)
      && has_integer_overflow_cause<T>([&]() { (void) (low/minus_one); },
                                       V_GT_SUP);
  }
  return (-low).raw_value() == std::numeric_limits<T>::max()
    && (low/minus_one).raw_value() == std::numeric_limits<T>::max();
}

bool
native_integer_exception_policy() {
  return integer_operator_overflow_for_type<signed int>()
    && integer_operator_overflow_for_type<signed long long>();
}

// Powers of two are formed in unbounded arithmetic: in particular, the
// full-width power must never be evaluated as a native shift.
template <typename T>
bool
native_binary_scale_overflows_for_type() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const unsigned width = std::numeric_limits<T>::digits
                         + (std::numeric_limits<T>::is_signed ? 1 : 0);
  const unsigned high_bit = width - 1;
  const T low = std::numeric_limits<T>::min();
  const T high = std::numeric_limits<T>::max();
  mpz_class full_power(1), high_power(1);
  full_power <<= width;
  high_power <<= high_bit;
  const mpq_class full(full_power), high_bit_value(high_power);
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                           ROUND_DOWN | ROUND_STRICT_RELATION,
                           ROUND_UP | ROUND_STRICT_RELATION}) {
    Number output;
    if (assign_r(output, T(7), ROUND_NOT_NEEDED) != V_EQ
        || !integer_result_matches<T>(output,
             add_2exp_assign_r(output, T(0), width, dir), full, dir)
        || !integer_result_matches<T>(output,
             sub_2exp_assign_r(output, T(0), width, dir), -full, dir)
        || !integer_result_matches<T>(output,
             mul_2exp_assign_r(output, T(1), width, dir), full, dir)
        || !integer_result_matches<T>(output,
             mul_2exp_assign_r(output, T(0), width, dir), mpq_class(0), dir)
        || !integer_result_matches<T>(output,
             add_2exp_assign_r(output, low, high_bit, dir),
             exact_value(low) + high_bit_value, dir)
        || !integer_result_matches<T>(output,
             sub_2exp_assign_r(output, high, high_bit, dir),
             exact_value(high) - high_bit_value, dir)) {
      return false;
    }
    if constexpr (std::numeric_limits<T>::is_signed) {
      if (!integer_result_matches<T>(output,
               mul_2exp_assign_r(output, T(-1), width, dir), -full, dir)
          || !integer_result_matches<T>(output,
               mul_2exp_assign_r(output, T(-1), high_bit, dir),
               -high_bit_value, dir)) {
        return false;
      }
    }
  }
  return true;
}

bool
native_binary_scale_overflows() {
  return native_binary_scale_overflows_for_type<signed char>()
    && native_binary_scale_overflows_for_type<signed long long>()
    && native_binary_scale_overflows_for_type<unsigned char>()
    && native_binary_scale_overflows_for_type<unsigned long long>();
}

template <typename T>
bool
native_binary_scale_division_for_type() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const unsigned width = std::numeric_limits<T>::digits
                         + (std::numeric_limits<T>::is_signed ? 1 : 0);
  mpz_class power(1);
  power <<= width;
  // At this exponent, every finite native input divided by the exact
  // positive power lies strictly between -1 and 1.  Its directed integer
  // results are therefore literal bounds, independent of native shifts.
  for (T source : {std::numeric_limits<T>::min(), T(0),
                    std::numeric_limits<T>::max()}) {
    const mpq_class exact = exact_value(source)/mpq_class(power);
    for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION,
                             ROUND_IGNORE}) {
      Number output;
      if (assign_r(output, T(7), ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
      const Result result = div_2exp_assign_r(output, source, width, dir);
      const bool down = (dir & ROUND_DIR_MASK) == ROUND_DOWN;
      const bool up = (dir & ROUND_DIR_MASK) == ROUND_UP;
      const T expected = source == 0 ? T(0)
        : down && exact < 0 ? T(-1) : up && exact > 0 ? T(1) : T(0);
      const mpq_class actual = exact_value(output);
      const Result_Relation truth = actual < exact ? VR_GT
        : actual > exact ? VR_LT : VR_EQ;
      if (output.raw_value() != expected
          || (result_relation(result) & truth) == 0
          || (round_strict_relation(dir) && result_relation(result) != truth)) {
        return false;
      }
    }
  }
  return true;
}

bool
native_binary_scale_division() {
  return native_binary_scale_division_for_type<signed char>()
    && native_binary_scale_division_for_type<signed long long>()
    && native_binary_scale_division_for_type<unsigned char>()
    && native_binary_scale_division_for_type<unsigned long long>();
}

struct Quotient_Case {
  const char* name;
  int numerator;
  int denominator;
  int lower;
  int upper;
};

bool
negative_divisor_rounding() {
  bool ok = true;
  for (const Quotient_Case& item : {
       Quotient_Case{"negative/negative fraction", -7, -3, 2, 3},
       Quotient_Case{"positive/negative fraction", 7, -3, -3, -2},
       Quotient_Case{"negative/positive fraction control", -7, 3, -3, -2},
       Quotient_Case{"positive/positive fraction control", 7, 3, 2, 3},
       Quotient_Case{"negative/negative exact control", -6, -3, 2, 2},
       Quotient_Case{"positive/negative exact control", 6, -3, -2, -2}}) {
    for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION}) {
      int actual = 99;
      const Result result = div_assign_r(actual, item.numerator,
                                         item.denominator, dir);
      const bool down = (dir & ROUND_DIR_MASK) == ROUND_DOWN;
      const int expected = down ? item.lower : item.upper;
      const Result expected_result = item.lower == item.upper ? V_EQ
        : down ? V_GT : V_LT;
      const bool match = actual == expected && result == expected_result;
      nout << item.name << ": " << item.numerator << "/" << item.denominator
           << (down ? " DOWN" : " UP") << ", actual=" << actual
           << ", result=" << static_cast<unsigned>(result)
           << ", expected=" << expected
           << ", expected_result=" << static_cast<unsigned>(expected_result)
           << ", match=" << match << endl;
      ok = match && ok;
    }
  }
  return ok;
}

} // namespace

#undef PPL_TEST_UNUSED_WITHOUT_NATIVE_FP

BEGIN_MAIN
  DO_TEST(finite_oracle);
  DO_TEST(mixed_comparisons);
  DO_TEST(boundary_dispatch);
  DO_TEST(gmp_division_aliases);
  DO_TEST(native_signed_overflow_results);
  DO_TEST(native_unsigned_overflow_results);
  DO_TEST(native_integer_exception_policy);
  DO_TEST(native_binary_scale_overflows);
  DO_TEST(native_binary_scale_division);
  DO_TEST(negative_divisor_rounding);
END_MAIN

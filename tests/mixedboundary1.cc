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
#include <sstream>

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
  \brief Reconstruct exact scalar values for mixed-order comparisons.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename T>
mpq_class
exact_value(T value) {
  if constexpr (std::is_integral<T>::value) {
    using U = typename std::make_unsigned<T>::type;
    const bool negative = std::is_signed<T>::value && value < 0;
    const U magnitude =
      negative ? U(0) - static_cast<U>(value) : static_cast<U>(value);
    mpz_class integer;
    mpz_import(integer.get_mpz_t(), 1, 1, sizeof(U), 0, 0, &magnitude);
    return mpq_class(negative ? -integer : integer);
  } else {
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
    } else {
      result.get_den() <<= static_cast<unsigned>(digits - exponent);
    }
    result.canonicalize();
    return result;
  }
}

/*!
  \brief Reconstruct exact scalar values for mixed-order comparisons.
  \param value Input value inspected or supplied by this control.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
mpq_class
exact_value(const mpz_class& value) {
  return mpq_class(value);
}

/*!
  \brief Reconstruct exact scalar values for mixed-order comparisons.
  \param value Input value inspected or supplied by this control.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
mpq_class
exact_value(const mpq_class& value) {
  return value;
}

/*!
  \brief Reconstruct exact scalar values for mixed-order comparisons.
  \tparam T Scalar or control type selected for this verification family.
  \tparam P Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename T, typename P>
mpq_class
exact_value(const Checked_Number<T, P>& value) {
  return exact_value(value.raw_value());
}

/*!
  \brief Reconstruct exact scalar values for mixed-order comparisons.
  \tparam I Scalar or control type selected for this verification family.
  \tparam F Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename I, typename F>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
mixed_pair() {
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
  for (int exponent :
       {std::numeric_limits<F>::digits, std::numeric_limits<I>::digits}) {
    const F power = std::ldexp(F(1), exponent);
    for (F value :
         {power, std::nextafter(power, F(0)),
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
      if (equal(integer, value) != (qi == qf) ||
          equal(value, integer) != (qf == qi) ||
          less_than(integer, value) != (qi < qf) ||
          less_than(value, integer) != (qf < qi) ||
          less_or_equal(integer, value) != (qi <= qf) ||
          less_or_equal(value, integer) != (qf <= qi) ||
          fpu_get_rounding_direction() != saved) {
        nout << "mixed comparison mismatch: integer=" << qi
             << ", floating=" << qf << endl;
        return false;
      }
    }
    const F inf = std::numeric_limits<F>::infinity();
    const F nan = std::numeric_limits<F>::quiet_NaN();
    using IP = Checked_Number_Transparent_Policy<I>;
    using FP = Checked_Number_Transparent_Policy<F>;
    if (equal(integer, inf) || equal(integer, -inf) ||
        !less_than(integer, inf) || less_than(integer, -inf) ||
        !less_or_equal(integer, inf) || less_or_equal(integer, -inf) ||
        less_than(inf, integer) || !less_than(-inf, integer) ||
        less_or_equal(inf, integer) || !less_or_equal(-inf, integer) ||
        equal(integer, nan) || equal(nan, integer) ||
        less_than(integer, nan) || less_than(nan, integer) ||
        less_or_equal(integer, nan) || less_or_equal(nan, integer) ||
        Checked::cmp_generic<IP, FP>(integer, nan) != VR_EMPTY ||
        Checked::cmp_generic<FP, IP>(nan, integer) != VR_EMPTY) {
      nout << "mixed special-value mismatch" << endl;
      return false;
    }
  }
  return true;
}

/*!
  \brief Reconstruct exact scalar values for mixed-order comparisons.
  \tparam F Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename F>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
mixed_for_float() {
  return mixed_pair<signed char, F>() && mixed_pair<unsigned char, F>() &&
         mixed_pair<short, F>() && mixed_pair<unsigned short, F>() &&
         mixed_pair<int, F>() && mixed_pair<unsigned int, F>() &&
         mixed_pair<long, F>() && mixed_pair<unsigned long, F>() &&
         mixed_pair<long long, F>() && mixed_pair<unsigned long long, F>();
}

/*!
  \brief Reconstruct exact scalar values for mixed-order comparisons.
  \tparam F Scalar or control type selected for this verification family.
  \tparam G Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename F, typename G>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
gmp_mixed_pair() {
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
  values.push_back(F(1) / F(3));
  values.push_back(std::numeric_limits<F>::min());
  values.push_back(std::numeric_limits<F>::denorm_min());
  values.push_back(std::numeric_limits<F>::max());
  values.push_back(-std::numeric_limits<F>::max());
  for (const G& number : numbers) {
    const mpq_class qg = exact_value(number);
    for (F value : values) {
      const mpq_class qf = exact_value(value);
      if (equal(number, value) != (qg == qf) ||
          equal(value, number) != (qf == qg) ||
          less_than(number, value) != (qg < qf) ||
          less_than(value, number) != (qf < qg) ||
          less_or_equal(number, value) != (qg <= qf) ||
          less_or_equal(value, number) != (qf <= qg)) {
        return false;
      }
    }
    const F inf = std::numeric_limits<F>::infinity();
    const F nan = std::numeric_limits<F>::quiet_NaN();
    if (equal(number, nan) || equal(nan, number) || less_than(number, nan) ||
        less_than(nan, number) || less_or_equal(number, nan) ||
        less_or_equal(nan, number) || !less_than(number, inf) ||
        !less_or_equal(number, inf) || less_than(number, -inf) ||
        less_or_equal(number, -inf) || less_than(inf, number) ||
        less_or_equal(inf, number) || !less_than(-inf, number) ||
        !less_or_equal(-inf, number)) {
      return false;
    }
  }
  // An exact rational fraction also exercises the retained, noninteger path.
  if constexpr (std::is_same<G, mpq_class>::value) {
    const mpq_class fraction(1, 3);
    const F above = F(1) / F(3);
    return !equal(above, fraction) && !equal(fraction, above) &&
           less_than(fraction, above) && !less_or_equal(above, fraction);
  }
  return true;
}

/*!
  \brief Reconstruct exact scalar values for mixed-order comparisons.
  \tparam F Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename F>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
finite_oracle_for_float() {
  for (F value : {std::numeric_limits<F>::quiet_NaN(),
                  std::numeric_limits<F>::infinity(),
                  -std::numeric_limits<F>::infinity()}) {
    try {
      exact_value(value);
    } catch (const std::invalid_argument&) {
      continue;
    }
    return false;
  }
  return true;
}

/*!
  \brief Reconstruct exact scalar values for mixed-order comparisons.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
bool
finite_oracle() {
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

/*!
  \brief Check mixed native and exact scalar order against rational values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
bool
mixed_comparisons() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  // Directed native arithmetic follows the library's upward FPU convention.
  const auto saved = fpu_get_rounding_direction();
  fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = ok && mixed_for_float<float>() && gmp_mixed_pair<float, mpz_class>() &&
       gmp_mixed_pair<float, mpq_class>();
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = ok && mixed_for_float<double>() &&
       gmp_mixed_pair<double, mpz_class>() &&
       gmp_mixed_pair<double, mpq_class>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = ok && mixed_for_float<long double>() &&
       gmp_mixed_pair<long double, mpz_class>() &&
       gmp_mixed_pair<long double, mpq_class>();
#endif
  // Generic checked conversions use FE_INEXACT as scratch state, but leave
  // the rounding direction and unrelated exceptions intact.
  std::feclearexcept(FE_ALL_EXCEPT);
  std::feraiseexcept(FE_INVALID);
#if PPL_SUPPORTED_FLOAT
  const long long value = (1LL << 24) + 1;
  const float rounded = std::ldexp(1.0f, 24);
  ok = ok && !equal(rounded, value) && less_or_equal(rounded, value) &&
       (std::fetestexcept(FE_INVALID) != 0) &&
       fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
#endif
  std::feclearexcept(FE_ALL_EXCEPT);
  fpu_set_rounding_direction(saved);
  return ok;
#else
  return true;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
}

/*!
  \brief Check outward endpoint arithmetic and openness at exact rational
    cuts.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
*/
template <typename T>
bool
finite_boundaries() {
  using namespace Boundary_NS;
  for (Boundary_Type side : {LOWER, UPPER}) {
    for (int operation : {0, 1, 2, 3}) {
      const Boundary_Type second_side =
        operation == 1 ? (side == LOWER ? UPPER : LOWER) : side;
      for (bool open1 : {false, true}) {
        for (bool open2 : {false, true}) {
          for (int alias : {0, 1, 2}) {
            T x, y, separate;
            assign_r(x, 7, ROUND_NOT_NEEDED);
            assign_r(y, 3, ROUND_NOT_NEEDED);
            assign_r(separate, 0, ROUND_NOT_NEEDED);
            Rational_Interval_Info xi, yi, info;
            xi.clear();
            yi.clear();
            info.clear();
            xi.set_boundary_property(side, OPEN, open1);
            yi.set_boundary_property(second_side, OPEN, open2);
            T& to = alias == 1 ? x : alias == 2 ? y : separate;
            Rational_Interval_Info& ti = alias == 1   ? xi
                                         : alias == 2 ? yi
                                                      : info;
            mpq_class expected;
            if (operation == 0) {
              expected = 10;
            } else if (operation == 1) {
              expected = 4;
            } else if (operation == 2) {
              expected = 21;
            } else {
              expected = mpq_class(7, 3);
            }
            Result r;
            if (operation == 0) {
              r = Boundary_NS::add_assign(side, to, ti, side, x, xi,
                                          second_side, y, yi);
            } else if (operation == 1) {
              r = Boundary_NS::sub_assign(side, to, ti, side, x, xi,
                                          second_side, y, yi);
            } else if (operation == 2) {
              r = Boundary_NS::mul_assign(side, to, ti, side, x, xi,
                                          second_side, y, yi);
            } else {
              r = Boundary_NS::div_assign(side, to, ti, side, x, xi,
                                          second_side, y, yi);
            }
            const mpq_class actual = exact_value(to);
            const bool inexact = actual != expected;
            if ((side == LOWER && actual > expected) ||
                (side == UPPER && actual < expected) ||
                ti.get_boundary_property(side, SPECIAL) ||
                ti.get_boundary_property(side, OPEN) !=
                  (open1 || open2 || inexact) ||
                ((result_relation(r) & (actual < expected   ? VR_GT
                                        : actual > expected ? VR_LT
                                                            : VR_EQ)) == 0)) {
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

/*!
  \brief Check directed GMP quotients at each supported destination alias.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000513
*/
bool
gmp_division_aliases() {
  for (long numerator : {-7, -6, 6, 7}) {
    for (long denominator : {-3, 3}) {
      mpq_class exact(numerator, denominator);
      exact.canonicalize();
      for (Rounding_Dir dir :
           {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
            ROUND_UP | ROUND_STRICT_RELATION}) {
        for (int alias : {0, 1, 2}) {
          mpz_class x(numerator), y(denominator), separate;
          mpz_class& to = alias == 1 ? x : alias == 2 ? y : separate;
          const Result r = div_assign_r(to, x, y, dir);
          const mpq_class actual(to);
          const Result_Relation truth = actual < exact   ? VR_GT
                                        : actual > exact ? VR_LT
                                                         : VR_EQ;
          if ((result_relation(r) & truth) == 0 ||
              (round_down(dir) && actual > exact) ||
              (round_up(dir) && actual < exact) ||
              (round_strict_relation(dir) && result_relation(r) != truth)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Run outward arithmetic checks for each supported boundary carrier.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
*/
bool
boundary_dispatch() {
  using namespace Boundary_NS;
  using Small =
    Checked_Number<signed char, Check_Overflow_Policy<signed char>>;
  if (!finite_boundaries<int>() || !finite_boundaries<Small>() ||
      !finite_boundaries<mpz_class>() || !finite_boundaries<mpq_class>()) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!finite_boundaries<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!finite_boundaries<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!finite_boundaries<long double>()) {
    return false;
  }
#endif
  // Finite operands may overflow the destination: the checked policy still
  // supplies a directed finite bound or an open, unbounded endpoint.
  for (Boundary_Type side : {LOWER, UPPER}) {
    for (int operation : {0, 2}) {
      Small x, y, to;
      assign_r(x, 120, ROUND_NOT_NEEDED);
      assign_r(y, operation == 0 ? 20 : 2, ROUND_NOT_NEEDED);
      Rational_Interval_Info xi, yi, ti;
      xi.clear();
      yi.clear();
      ti.clear();
      const Result r =
        operation == 0
          ? Boundary_NS::add_assign(side, to, ti, side, x, xi, side, y, yi)
          : Boundary_NS::mul_assign(side, to, ti, side, x, xi, side, y, yi);
      if (!ti.get_boundary_property(side, OPEN) ||
          ti.get_boundary_property(side, SPECIAL) != (side == UPPER) ||
          (side == LOWER && (to.raw_value() != 127 || r != V_GT))) {
        return false;
      }
    }
    // Metadata-encoded infinity is separate from the payload (which stays 7).
    mpq_class x(7), y(3), to;
    Rational_Interval_Info xi, yi, ti;
    xi.clear();
    yi.clear();
    ti.clear();
    xi.set_boundary_property(side, SPECIAL);
    xi.set_boundary_property(side, OPEN);
    Boundary_NS::add_assign(side, to, ti, side, x, xi, side, y, yi);
    if (!ti.get_boundary_property(side, SPECIAL) ||
        !ti.get_boundary_property(side, OPEN)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check_Overflow_Policy reports a Result; it does not install an
    exception handler or implicit rounding mode.  Never evaluate an
    overflowing native expression while constructing the independent
    mathematical expectations.
  \tparam T Scalar or control type selected for this verification family.
  \tparam Output Scalar or control type selected for this verification
    family.
  \param output Observed destination value or output carrier.
  \param result Numerical result code produced by the selected operation.
  \param exact Exact rational or integer reference value.
  \param dir Rounding request passed to the numerical operation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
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

/*!
  \brief Check native arithmetic overflow bounds against exact values.
  \tparam T Scalar or control type selected for this verification family.
  \tparam Output Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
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
    if (assign_r(output, T(7), ROUND_NOT_NEEDED) != V_EQ ||
        !integer_result_matches<T>(output, neg_assign_r(output, low, dir),
                                   -exact_low, dir) ||
        !integer_result_matches<T>(output,
                                   div_assign_r(output, low, minus_one, dir),
                                   -exact_low, dir) ||
        !integer_result_matches<T>(output,
                                   neg_assign_r(output, T(low + one), dir),
                                   -exact_low - 1, dir)) {
      return false;
    }
    // The existing checkedint1 primitive table already checks native
    // addition/subtraction.  Only add their checked-destination dispatch
    // here.
    if constexpr (Is_Checked<Output>::value) {
      if (!integer_result_matches<T>(output,
                                     add_assign_r(output, high, one, dir),
                                     exact_high + 1, dir) ||
          !integer_result_matches<T>(
            output, add_assign_r(output, low, minus_one, dir), exact_low - 1,
            dir) ||
          !integer_result_matches<T>(output,
                                     sub_assign_r(output, low, one, dir),
                                     exact_low - 1, dir) ||
          !integer_result_matches<T>(
            output, add_assign_r(output, T(high - one), one, dir), exact_high,
            dir)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check native arithmetic overflow bounds against exact values.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
template <typename T>
bool
signed_overflow_results_for_type() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  return signed_overflow_results_for_output<T, T>() &&
         signed_overflow_results_for_output<T, Number>();
}

/*!
  \brief Check native arithmetic overflow bounds against exact values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
bool
native_signed_overflow_results() {
  // signed char normally uses a wider intermediate; long long exercises
  // the checks that must avoid evaluating overflowing machine arithmetic.
  return signed_overflow_results_for_type<signed char>() &&
         signed_overflow_results_for_type<signed int>() &&
         signed_overflow_results_for_type<signed long long>();
}

/*!
  \brief Check native arithmetic overflow bounds against exact values.
  \tparam T Scalar or control type selected for this verification family.
  \tparam Output Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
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
    if (assign_r(output, T(7), ROUND_NOT_NEEDED) != V_EQ ||
        !integer_result_matches<T>(output,
                                   add_assign_r(output, high, one, dir),
                                   exact_high + 1, dir) ||
        !integer_result_matches<T>(
          output, sub_assign_r(output, zero, one, dir), mpq_class(-1), dir) ||
        !integer_result_matches<T>(output, neg_assign_r(output, one, dir),
                                   mpq_class(-1), dir) ||
        !integer_result_matches<T>(output,
                                   mul_assign_r(output, high, T(2), dir),
                                   2 * exact_high, dir) ||
        !integer_result_matches<T>(output, neg_assign_r(output, zero, dir),
                                   mpq_class(0), dir) ||
        !integer_result_matches<T>(
          output, add_assign_r(output, T(high - one), one, dir), exact_high,
          dir)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check native arithmetic overflow bounds against exact values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
bool
native_unsigned_overflow_results() {
  using Small =
    Checked_Number<unsigned char, Check_Overflow_Policy<unsigned char>>;
  using Large = Checked_Number<unsigned long long,
                               Check_Overflow_Policy<unsigned long long>>;
  return unsigned_overflow_results_for_output<unsigned char,
                                              unsigned char>() &&
         unsigned_overflow_results_for_output<unsigned char, Small>() &&
         unsigned_overflow_results_for_output<unsigned long long,
                                              unsigned long long>() &&
         unsigned_overflow_results_for_output<unsigned long long, Large>();
}

/*!
  \brief This test supplies the application policy explicitly.  Overflow
    detection alone promises a Result, not that Check_Overflow_Policy itself
    throws. These calls are sequential, so a single cause witness serves both
    types.
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000128
  @verifies PPL-SPEC-000551
*/
Result integer_overflow_cause = V_EQ;

/*!
  \brief Observe checked integer overflow causes and policy exception
    routing.
  \tparam T Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000128
  @verifies PPL-SPEC-000551
*/
template <typename T>
struct Throwing_Integer_Overflow_Policy : Check_Overflow_Policy<T> {
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = ROUND_NOT_NEEDED;
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_DOWN;
  static constexpr Rounding_Dir ROUND_DEFAULT_FUNCTION = ROUND_DOWN;

  /*!
    \brief Observe checked integer overflow causes and policy exception
      routing.
    \param result Numerical result code produced by the selected operation.
    @verifies PPL-SPEC-000834
    @verifies PPL-SPEC-000128
    @verifies PPL-SPEC-000551
  */
  static void
  handle_result(Result result) {
    integer_overflow_cause = result;
    if (result_overflow(result) != 0) {
      throw_result_exception(result);
    }
  }
};

/*!
  \brief Observe checked integer overflow causes and policy exception
    routing.
  \tparam T Scalar or control type selected for this verification family.
  \tparam Action Callable type applying the selected operation or independent
    check.
  \param action Callable whose result or exception is observed.
  \param expected Independent expected value or diagnostic result.
  \return Whether the action reports the expected integer overflow cause.
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000128
  @verifies PPL-SPEC-000551
*/
template <typename T, typename Action>
bool
has_integer_overflow_cause(Action action, Result expected) {
  integer_overflow_cause = V_EQ;
  try {
    action();
  } catch (const std::overflow_error&) {
    return integer_overflow_cause == expected;
  } catch (...) {
  }
  return false;
}

/*!
  \brief Observe checked integer overflow causes and policy exception
    routing.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000128
  @verifies PPL-SPEC-000551
*/
template <typename T>
bool
integer_operator_overflow_for_type() {
  using Number = Checked_Number<T, Throwing_Integer_Overflow_Policy<T>>;
  const Number high(std::numeric_limits<T>::max());
  const Number low(std::numeric_limits<T>::min());
  const Number one(T(1)), minus_one(T(-1));
  if ((one + one).raw_value() != T(2) ||
      !has_integer_overflow_cause<T>(
        [&]() {
          (void)(high + one);
        },
        V_GT_SUP) ||
      !has_integer_overflow_cause<T>(
        [&]() {
          (void)(low - one);
        },
        V_GT_MINUS_INFINITY | V_UNREPRESENTABLE)) {
    return false;
  }
  // Negation and division overflow only when the signed range is asymmetric.
  if (-exact_value(low) > exact_value(std::numeric_limits<T>::max())) {
    return has_integer_overflow_cause<T>(
             [&]() {
               (void)-low;
             },
             V_GT_SUP) &&
           has_integer_overflow_cause<T>(
             [&]() {
               (void)(low / minus_one);
             },
             V_GT_SUP);
  }
  return (-low).raw_value() == std::numeric_limits<T>::max() &&
         (low / minus_one).raw_value() == std::numeric_limits<T>::max();
}

/*!
  \brief Observe checked integer overflow causes and policy exception
    routing.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000128
  @verifies PPL-SPEC-000551
*/
bool
native_integer_exception_policy() {
  return integer_operator_overflow_for_type<signed int>() &&
         integer_operator_overflow_for_type<signed long long>();
}

/*!
  \brief Powers of two are formed in unbounded arithmetic: in particular, the
    full-width power must never be evaluated as a native shift.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000834
*/
template <typename T>
bool
native_binary_scale_overflows_for_type() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const unsigned width = std::numeric_limits<T>::digits +
                         (std::numeric_limits<T>::is_signed ? 1 : 0);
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
    if (assign_r(output, T(7), ROUND_NOT_NEEDED) != V_EQ ||
        !integer_result_matches<T>(
          output, add_2exp_assign_r(output, T(0), width, dir), full, dir) ||
        !integer_result_matches<T>(
          output, sub_2exp_assign_r(output, T(0), width, dir), -full, dir) ||
        !integer_result_matches<T>(
          output, mul_2exp_assign_r(output, T(1), width, dir), full, dir) ||
        !integer_result_matches<T>(
          output, mul_2exp_assign_r(output, T(0), width, dir), mpq_class(0),
          dir) ||
        !integer_result_matches<T>(
          output, add_2exp_assign_r(output, low, high_bit, dir),
          exact_value(low) + high_bit_value, dir) ||
        !integer_result_matches<T>(
          output, sub_2exp_assign_r(output, high, high_bit, dir),
          exact_value(high) - high_bit_value, dir)) {
      return false;
    }
    if constexpr (std::numeric_limits<T>::is_signed) {
      if (!integer_result_matches<T>(
            output, mul_2exp_assign_r(output, T(-1), width, dir), -full,
            dir) ||
          !integer_result_matches<T>(
            output, mul_2exp_assign_r(output, T(-1), high_bit, dir),
            -high_bit_value, dir)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check native binary-scale overflow against exact integer bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000834
*/
bool
native_binary_scale_overflows() {
  return native_binary_scale_overflows_for_type<signed char>() &&
         native_binary_scale_overflows_for_type<signed long long>() &&
         native_binary_scale_overflows_for_type<unsigned char>() &&
         native_binary_scale_overflows_for_type<unsigned long long>();
}

/*!
  \brief Check directed native quotient cells with signed divisors.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000838
*/
template <typename T>
bool
native_binary_scale_division_for_type() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const unsigned width = std::numeric_limits<T>::digits +
                         (std::numeric_limits<T>::is_signed ? 1 : 0);
  mpz_class power(1);
  power <<= width;
  // At this exponent, every finite native input divided by the exact
  // positive power lies strictly between -1 and 1.  Its directed integer
  // results are therefore literal bounds, independent of native shifts.
  for (T source :
       {std::numeric_limits<T>::min(), T(0), std::numeric_limits<T>::max()}) {
    const mpq_class exact = exact_value(source) / mpq_class(power);
    for (Rounding_Dir dir :
         {ROUND_DOWN | ROUND_STRICT_RELATION,
          ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE}) {
      Number output;
      if (assign_r(output, T(7), ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
      const Result result = div_2exp_assign_r(output, source, width, dir);
      const bool down = (dir & ROUND_DIR_MASK) == ROUND_DOWN;
      const bool up = (dir & ROUND_DIR_MASK) == ROUND_UP;
      const T expected = source == 0         ? T(0)
                         : down && exact < 0 ? T(-1)
                         : up && exact > 0   ? T(1)
                                             : T(0);
      const mpq_class actual = exact_value(output);
      const Result_Relation truth = actual < exact   ? VR_GT
                                    : actual > exact ? VR_LT
                                                     : VR_EQ;
      if (output.raw_value() != expected ||
          (result_relation(result) & truth) == 0 ||
          (round_strict_relation(dir) && result_relation(result) != truth)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check directed native quotient cells with signed divisors.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000838
*/
bool
native_binary_scale_division() {
  return native_binary_scale_division_for_type<signed char>() &&
         native_binary_scale_division_for_type<signed long long>() &&
         native_binary_scale_division_for_type<unsigned char>() &&
         native_binary_scale_division_for_type<unsigned long long>();
}

/*!
  \brief Check directed native quotient cells with signed divisors.
  @verifies PPL-SPEC-000838
*/
struct Quotient_Case {
  const char* name;
  int numerator;
  int denominator;
  int lower;
  int upper;
};

/*!
  \brief Check directed native quotient cells with signed divisors.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000838
*/
bool
negative_divisor_rounding() {
  bool ok = true;
  for (const Quotient_Case& item :
       {Quotient_Case{"negative/negative fraction", -7, -3, 2, 3},
        Quotient_Case{"positive/negative fraction", 7, -3, -3, -2},
        Quotient_Case{"negative/positive fraction control", -7, 3, -3, -2},
        Quotient_Case{"positive/positive fraction control", 7, 3, 2, 3},
        Quotient_Case{"negative/negative exact control", -6, -3, 2, 2},
        Quotient_Case{"positive/negative exact control", 6, -3, -2, -2}}) {
    for (Rounding_Dir dir : {ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION}) {
      int actual = 99;
      const Result result =
        div_assign_r(actual, item.numerator, item.denominator, dir);
      const bool down = (dir & ROUND_DIR_MASK) == ROUND_DOWN;
      const int expected = down ? item.lower : item.upper;
      const Result expected_result = item.lower == item.upper ? V_EQ
                                     : down                   ? V_GT
                                                              : V_LT;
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

/*!
  \brief Check exact integral ordering across native widths and GMP storage.
  \tparam X Scalar or control type selected for this verification family.
  \tparam Y Scalar or control type selected for this verification family.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \return Whether every checked predicate agrees with the exact source order.
  @verifies PPL-SPEC-000575
*/
template <typename X, typename Y>
bool
finite_order_matches(const X& x, const Y& y) {
  const mpq_class qx = exact_value(x);
  const mpq_class qy = exact_value(y);
  const int expected = qx < qy ? -1 : qx > qy ? 1 : 0;
  using Raw_X =
    std::decay_t<decltype(Native_Checked_From_Wrapper<X>::raw_value(x))>;
  using Raw_Y =
    std::decay_t<decltype(Native_Checked_From_Wrapper<Y>::raw_value(y))>;
  // Exercise three-way comparison where the raw types match, and check
  // the public relational operations independently for every type pair.
  if constexpr (std::is_same<Raw_X, Raw_Y>::value) {
    const int forward = Parma_Polyhedra_Library::cmp(x, y);
    const int reverse = Parma_Polyhedra_Library::cmp(y, x);
    if ((forward < 0) != (expected < 0) ||
        (forward == 0) != (expected == 0) ||
        (forward > 0) != (expected > 0) || (reverse < 0) != (expected > 0) ||
        (reverse == 0) != (expected == 0) ||
        (reverse > 0) != (expected < 0)) {
      return false;
    }
  }
  if (equal(x, y) != (expected == 0) || equal(y, x) != (expected == 0) ||
      less_than(x, y) != (expected < 0) ||
      less_than(y, x) != (expected > 0) ||
      less_or_equal(x, y) != (expected <= 0) ||
      less_or_equal(y, x) != (expected >= 0)) {
    nout << "finite order mismatch: " << qx << ", " << qy << endl;
    return false;
  }
  return true;
}

/*!
  \brief Check exact integral ordering across native widths and GMP storage.
  \tparam T Scalar or control type selected for this verification family.
  \param negative_only Restrict the control to the negative reference cases.
  \return Reference value or control result for the selected verification
    case.
  @verifies PPL-SPEC-000575
*/
template <typename T>
std::vector<T>
native_order_samples(bool negative_only = false) {
  if (negative_only) {
    return {std::numeric_limits<T>::min(), T(-2), T(-1)};
  }
  std::vector<T> values{T(0),
                        T(1),
                        T(2),
                        std::numeric_limits<T>::min(),
                        std::numeric_limits<T>::max(),
                        T(std::numeric_limits<T>::max() - T(1))};
  if constexpr (std::numeric_limits<T>::is_signed) {
    values.push_back(T(-1));
    values.push_back(T(-2));
  }
  return values;
}

/*!
  \brief Check exact integral ordering across native widths and GMP storage.
  \tparam X Scalar or control type selected for this verification family.
  \tparam Y Scalar or control type selected for this verification family.
  \param negative_first Whether to put the negative input in the first
    operand.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
template <typename X, typename Y>
bool
native_order_pair(bool negative_first = false) {
  for (X x : native_order_samples<X>(negative_first)) {
    for (Y y : native_order_samples<Y>()) {
      if (!finite_order_matches(x, y)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check exact integral ordering across native widths and GMP storage.
  \tparam X Scalar or control type selected for this verification family.
  \param negative_first Whether to put the negative input in the first
    operand.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
template <typename X>
bool
signed_order_row(bool negative_first = false) {
  return native_order_pair<X, signed char>(negative_first) &&
         native_order_pair<X, short>(negative_first) &&
         native_order_pair<X, int>(negative_first) &&
         native_order_pair<X, long>(negative_first) &&
         native_order_pair<X, long long>(negative_first);
}

/*!
  \brief Check exact integral ordering across native widths and GMP storage.
  \tparam X Scalar or control type selected for this verification family.
  \param negative_first Whether to put the negative input in the first
    operand.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
template <typename X>
bool
unsigned_order_row(bool negative_first = false) {
  return native_order_pair<X, unsigned char>(negative_first) &&
         native_order_pair<X, unsigned short>(negative_first) &&
         native_order_pair<X, unsigned int>(negative_first) &&
         native_order_pair<X, unsigned long>(negative_first) &&
         native_order_pair<X, unsigned long long>(negative_first);
}

/*!
  \brief Check exact integral ordering across native widths and GMP storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
bool
signed_native_order_lattice() {
  return signed_order_row<signed char>() && signed_order_row<short>() &&
         signed_order_row<int>() && signed_order_row<long>() &&
         signed_order_row<long long>();
}

/*!
  \brief Check exact integral ordering across native widths and GMP storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
bool
unsigned_native_order_lattice() {
  return unsigned_order_row<unsigned char>() &&
         unsigned_order_row<unsigned short>() &&
         unsigned_order_row<unsigned int>() &&
         unsigned_order_row<unsigned long>() &&
         unsigned_order_row<unsigned long long>();
}

/*!
  \brief Check exact integral ordering across native widths and GMP storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
bool
opposite_sign_native_order_lattice() {
  // Every negative signed value precedes every unsigned value, including
  // pairs whose usual arithmetic conversions would discard that sign.
  return unsigned_order_row<signed char>(true) &&
         unsigned_order_row<short>(true) && unsigned_order_row<int>(true) &&
         unsigned_order_row<long>(true) &&
         unsigned_order_row<long long>(true);
}

/*!
  \brief Check exact integral ordering across native widths and GMP storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
bool
mixed_width_native_order_lattice() {
  return signed_order_row<unsigned char>() &&
         signed_order_row<unsigned short>() &&
         signed_order_row<unsigned int>() &&
         signed_order_row<unsigned long>() &&
         signed_order_row<unsigned long long>();
}

/*!
  \brief Check exact integral ordering across native widths and GMP storage.
  \tparam T Scalar or control type selected for this verification family.
  \param fractional Select the fractional rather than integral reference
    cell.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
template <typename T>
bool
gmp_native_order_row(bool fractional) {
  const mpz_class huge = (mpz_class(1) << 201) + 3;
  for (T value : native_order_samples<T>()) {
    const mpq_class exact = exact_value(value);
    mpz_class integer(exact.get_num());
    for (const mpz_class& offset :
         {mpz_class(-1), mpz_class(0), mpz_class(1)}) {
      const mpz_class neighbor = integer + offset;
      if (fractional) {
        for (int sign : {-1, 1}) {
          const mpq_class fraction = mpq_class(neighbor) + mpq_class(sign, 2);
          if (!finite_order_matches(value, fraction)) {
            return false;
          }
        }
      } else if (!finite_order_matches(value, neighbor) ||
                 !finite_order_matches(value, mpq_class(neighbor))) {
        return false;
      }
    }
    if (!finite_order_matches(value, huge) ||
        !finite_order_matches(value, mpz_class(-huge))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check exact integral ordering across native widths and GMP storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
bool
signed_gmp_order_lattice() {
  return gmp_native_order_row<signed char>(false) &&
         gmp_native_order_row<short>(false) &&
         gmp_native_order_row<int>(false) &&
         gmp_native_order_row<long>(false) &&
         gmp_native_order_row<long long>(false);
}

/*!
  \brief Check exact integral ordering across native widths and GMP storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
bool
unsigned_gmp_order_lattice() {
  return gmp_native_order_row<unsigned char>(false) &&
         gmp_native_order_row<unsigned short>(false) &&
         gmp_native_order_row<unsigned int>(false) &&
         gmp_native_order_row<unsigned long>(false) &&
         gmp_native_order_row<unsigned long long>(false);
}

/*!
  \brief Check exact mixed floating and rational scalar ordering.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
bool
rational_native_fractional_order() {
  return gmp_native_order_row<signed char>(true) &&
         gmp_native_order_row<unsigned char>(true) &&
         gmp_native_order_row<short>(true) &&
         gmp_native_order_row<unsigned short>(true) &&
         gmp_native_order_row<int>(true) &&
         gmp_native_order_row<unsigned int>(true) &&
         gmp_native_order_row<long>(true) &&
         gmp_native_order_row<unsigned long>(true) &&
         gmp_native_order_row<long long>(true) &&
         gmp_native_order_row<unsigned long long>(true);
}

/*!
  \brief Check exact mixed floating and rational scalar ordering.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
bool
rational_integer_fractional_order() {
  const mpz_class huge = (mpz_class(1) << 257) + 19;
  for (const mpz_class& center :
       {mpz_class(0), mpz_class(1), mpz_class(-1), huge, mpz_class(-huge)}) {
    for (int numerator : {-7, -3, -1, 0, 1, 3, 7}) {
      mpq_class rational_offset(numerator, 2);
      rational_offset.canonicalize();
      const mpq_class fraction = mpq_class(center) + rational_offset;
      for (int offset : {-4, -1, 0, 1, 4}) {
        if (!finite_order_matches(fraction, mpz_class(center + offset)) ||
            !finite_order_matches(fraction, mpq_class(center + offset))) {
          return false;
        }
      }
    }
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Check exact mixed floating and rational scalar ordering.
  \tparam T Scalar or control type selected for this verification family.
  \param family Operation or scalar family selected by the driver.
  \return Reference value or control result for the selected verification
    case.
  @verifies PPL-SPEC-000576
*/
template <typename T>
std::vector<T>
native_float_order_samples(unsigned family) {
  std::vector<T> values;
  if (family == 0) {
    for (int numerator : {-7, -3, -1, 0, 1, 3, 7}) {
      values.push_back(T(numerator) / T(4));
    }
  } else if (family == 1) {
    values.push_back(std::numeric_limits<T>::min());
    values.push_back(-std::numeric_limits<T>::min());
    values.push_back(std::numeric_limits<T>::max());
    values.push_back(-std::numeric_limits<T>::max());
    values.push_back(T(1));
    values.push_back(T(-1));
  } else if (family == 2) {
    values.push_back(T(0));
    values.push_back(-T(0));
    values.push_back(std::numeric_limits<T>::denorm_min());
    values.push_back(-std::numeric_limits<T>::denorm_min());
    values.push_back(std::numeric_limits<T>::min());
    values.push_back(-std::numeric_limits<T>::min());
  } else {
    const T power = std::ldexp(T(1), std::numeric_limits<T>::digits);
    for (T value :
         {std::nextafter(power, T(0)), power,
          std::nextafter(power, std::numeric_limits<T>::infinity())}) {
      values.push_back(value);
      values.push_back(-value);
    }
  }
  return values;
}

/*!
  \brief Check exact mixed floating and rational scalar ordering.
  \tparam X Scalar or control type selected for this verification family.
  \tparam Y Scalar or control type selected for this verification family.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
template <typename X, typename Y>
bool
native_float_order_pair(unsigned family) {
  for (X x : native_float_order_samples<X>(family)) {
    for (Y y : native_float_order_samples<Y>(family)) {
      const auto saved = fpu_get_rounding_direction();
      if (!finite_order_matches(x, y) ||
          fpu_get_rounding_direction() != saved) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check exact mixed floating and rational scalar ordering.
  \tparam X Scalar or control type selected for this verification family.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
template <typename X>
bool
native_float_order_row(unsigned family) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_float_order_pair<X, float>(family) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_float_order_pair<X, double>(family) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = native_float_order_pair<X, long double>(family) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
/*!
  \brief PPL_SUPPORTED_LONG_DOUBLE
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
bool
native_float_order_family(unsigned family) {
  (void)family;
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_float_order_row<float>(family) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_float_order_row<double>(family) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = native_float_order_row<long double>(family) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check exact mixed floating and rational scalar ordering.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
bool
cross_float_fractional_order() {
  return native_float_order_family(0);
}

/*!
  \brief Check exact mixed floating and rational scalar ordering.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
bool
cross_float_exponent_order() {
  return native_float_order_family(1);
}

/*!
  \brief Check exact mixed floating and rational scalar ordering.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
bool
cross_float_zero_subnormal_order() {
  return native_float_order_family(2);
}

/*!
  \brief Check exact mixed floating and rational scalar ordering.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000576
*/
bool
cross_float_precision_neighbor_order() {
  return native_float_order_family(3);
}

/*!
  \brief Check unbounded-to-native assignment at finite endpoints.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
template <typename T>
bool
gmp_assignment_endpoints_for_type() {
  const mpz_class huge = (mpz_class(1) << 211) + 17;
  const mpq_class stale(huge, mpz_class(7));
  for (T source : native_order_samples<T>()) {
    const mpq_class expected = exact_value(source);
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                             ROUND_DOWN | ROUND_STRICT_RELATION,
                             ROUND_UP | ROUND_STRICT_RELATION}) {
      mpz_class integer(huge);
      mpq_class rational(stale);
      if (assign_r(integer, source, dir) != V_EQ ||
          assign_r(rational, source, dir) != V_EQ ||
          mpq_class(integer) != expected || rational != expected ||
          rational.get_den() != 1) {
        return false;
      }
      using Integer = Checked_Number<mpz_class, Extended_Number_Policy>;
      using Rational = Checked_Number<mpq_class, Extended_Number_Policy>;
      const Integer constructed_integer(source, ROUND_NOT_NEEDED);
      const Rational constructed_rational(source, ROUND_NOT_NEEDED);
      if (constructed_integer.raw_value() != integer ||
          constructed_rational.raw_value() != rational) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check unbounded-to-native assignment at finite endpoints.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
signed_gmp_assignment_endpoints() {
  return gmp_assignment_endpoints_for_type<signed char>() &&
         gmp_assignment_endpoints_for_type<short>() &&
         gmp_assignment_endpoints_for_type<int>() &&
         gmp_assignment_endpoints_for_type<long>() &&
         gmp_assignment_endpoints_for_type<long long>();
}

/*!
  \brief Check unbounded-to-native assignment at finite endpoints.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
unsigned_gmp_assignment_endpoints() {
  return gmp_assignment_endpoints_for_type<unsigned char>() &&
         gmp_assignment_endpoints_for_type<unsigned short>() &&
         gmp_assignment_endpoints_for_type<unsigned int>() &&
         gmp_assignment_endpoints_for_type<unsigned long>() &&
         gmp_assignment_endpoints_for_type<unsigned long long>();
}

/*!
  \brief Check exact GMP assignment histories and independent retained
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000091
  @verifies PPL-SPEC-000261
  @verifies PPL-SPEC-001633
*/
bool
gmp_cross_representation_histories() {
  using Integer = Checked_Number<mpz_class, Extended_Number_Policy>;
  using Rational = Checked_Number<mpq_class, Extended_Number_Policy>;
  const mpz_class magnitude = (mpz_class(1) << 509) + 27;
  for (int sign : {-1, 1}) {
    const mpz_class literal = sign * magnitude;
    Integer source(literal, ROUND_NOT_NEEDED);
    Rational lifted(source, ROUND_NOT_NEEDED);
    Integer restored(lifted, ROUND_NOT_NEEDED);
    const Rational snapshot(lifted);
    if (!finite_order_matches(source, lifted) ||
        !finite_order_matches(restored, literal) ||
        assign_r(source, 0, ROUND_NOT_NEEDED) != V_EQ ||
        assign_r(lifted, mpq_class(1, 3), ROUND_NOT_NEEDED) != V_EQ ||
        snapshot.raw_value() != mpq_class(literal) ||
        restored.raw_value() != literal || !finite_order_matches(source, 0) ||
        !finite_order_matches(lifted, mpq_class(1, 3))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check mixed-policy order across scalar assignment histories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
bool
checked_mixed_policy_order_histories() {
  using Bounded = Checked_Number<long long, Check_Overflow_Policy<long long>>;
  using Integer = Checked_Number<mpz_class, Extended_Number_Policy>;
  using Rational =
    Checked_Number<mpq_class, Checked_Number_Transparent_Policy<mpq_class>>;
  for (long long literal : native_order_samples<long long>()) {
    Bounded bounded;
    if (assign_r(bounded, literal, ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    Integer integer(bounded, ROUND_NOT_NEEDED);
    Rational rational(integer, ROUND_NOT_NEEDED);
    const mpq_class expected = exact_value(literal);
    if (!finite_order_matches(bounded, integer) ||
        !finite_order_matches(bounded, rational) ||
        !finite_order_matches(integer, rational) ||
        assign_r(integer, mpz_class(expected.get_num() + 1),
                 ROUND_NOT_NEEDED) != V_EQ ||
        !finite_order_matches(bounded, integer) ||
        rational.raw_value() != expected) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Keep all finite inputs in the exact range of the chosen native
    types. GMP arithmetic supplies an independent unbounded value model.
  \tparam T Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-000551
*/
template <typename T>
using Exact_Checked = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;

/*!
  \brief Check finite cross-type construction and its selected policy
    default.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-000551
*/
bool
checked_default_cross_type_constructor_histories() {
  for (short literal :
       {short(-31), short(-1), short(0), short(7), short(31)}) {
    const Exact_Checked<short> source(literal);
    Exact_Checked<mpz_class> integer(source);
    Exact_Checked<mpq_class> rational(integer);
    Exact_Checked<long long> bounded(rational);
    const mpq_class expected(literal);
    if (exact_value(integer) != expected ||
        exact_value(rational) != expected ||
        exact_value(bounded) != expected) {
      return false;
    }
    integer += 1;
    bounded -= 1;
    if (exact_value(source) != expected ||
        exact_value(rational) != expected ||
        exact_value(integer) != expected + 1 ||
        exact_value(bounded) != expected - 1) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check finite native constructor overloads against literal values.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
*/
template <typename T>
bool
checked_finite_native_constructor_model() {
  for (T literal : {T(0), T(1), T(7), T(31)}) {
    const Exact_Checked<mpz_class> integer(literal);
    const Exact_Checked<mpq_class> rational(literal);
    if (exact_value(integer) != exact_value(literal) ||
        exact_value(rational) != exact_value(literal)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check finite native constructor overloads against literal values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000557
*/
bool
checked_native_constructor_overload_models() {
  return checked_finite_native_constructor_model<char>() &&
         checked_finite_native_constructor_model<signed char>() &&
         checked_finite_native_constructor_model<unsigned char>() &&
         checked_finite_native_constructor_model<short>() &&
         checked_finite_native_constructor_model<unsigned short>() &&
         checked_finite_native_constructor_model<int>() &&
         checked_finite_native_constructor_model<unsigned int>() &&
         checked_finite_native_constructor_model<long>() &&
         checked_finite_native_constructor_model<unsigned long>() &&
         checked_finite_native_constructor_model<long long>() &&
         checked_finite_native_constructor_model<unsigned long long>();
}

/*!
  \brief Check scalar value conversion and independent copied storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000556
  @verifies PPL-SPEC-000558
*/
bool
checked_native_value_conversion_and_independent_copy() {
  for (long long literal : {-31LL, -1LL, 0LL, 7LL, 31LL}) {
    Exact_Checked<long long> value(literal);
    const long long extracted = static_cast<long long>(value);
    Exact_Checked<long long> copy(value);
    copy += 2;
    if (extracted != literal || static_cast<long long>(value) != literal ||
        static_cast<long long>(copy) != literal + 2) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check prefix updates return the mutated checked object.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000906
*/
bool
checked_prefix_update_returns_the_mutated_object() {
  for (int literal : {-11, -1, 0, 1, 11}) {
    Exact_Checked<int> value(literal);
    if (&++value != &value || value.raw_value() != literal + 1 ||
        &--value != &value || value.raw_value() != literal) {
      return false;
    }
    Exact_Checked<mpz_class> wide(literal);
    if (&++wide != &wide || wide.raw_value() != literal + 1 ||
        &--wide != &wide || wide.raw_value() != literal) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check postfix updates preserve an independent entry snapshot.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001195
*/
bool
checked_postfix_update_retains_the_previous_owned_value() {
  for (int literal : {-11, -1, 0, 1, 11}) {
    Exact_Checked<mpz_class> value(literal);
    Exact_Checked<mpz_class> previous = value++;
    if (previous.raw_value() != literal || value.raw_value() != literal + 1) {
      return false;
    }
    previous += 17;
    Exact_Checked<mpz_class> later = value--;
    if (previous.raw_value() != literal + 17 ||
        later.raw_value() != literal + 1 || value.raw_value() != literal) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check binary checked values and raw/checked operand conversion.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
*/
bool
checked_binary_integer_wrappers_follow_literal_arithmetic() {
  for (long a : {-11L, -3L, 0L, 2L, 13L}) {
    for (long b : {-3L, 2L, 5L}) {
      const Exact_Checked<mpz_class> x(a), y(b);
      mpz_class r;
      const mpz_class za(a), zb(b);
      const Exact_Checked<mpz_class> product = x * y;
      mpz_tdiv_r(r.get_mpz_t(), za.get_mpz_t(), zb.get_mpz_t());
      if ((x + y).raw_value() != za + zb || (x - y).raw_value() != za - zb ||
          (x * y).raw_value() != za * zb || (product / y).raw_value() != za ||
          (x % y).raw_value() != r || x.raw_value() != a ||
          y.raw_value() != b) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check binary checked values and raw/checked operand conversion.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
*/
bool
checked_raw_left_and_right_integer_wrappers() {
  for (int a : {-11, -3, 0, 2, 13}) {
    for (int b : {-3, 2, 5}) {
      const Exact_Checked<int> x(a), y(b);
      if ((a + y).raw_value() != a + b || (x + b).raw_value() != a + b ||
          (a - y).raw_value() != a - b || (x - b).raw_value() != a - b ||
          (a * y).raw_value() != a * b || (x * b).raw_value() != a * b ||
          (a / y).raw_value() != a / b || (x / b).raw_value() != a / b ||
          (a % y).raw_value() != a % b || (x % b).raw_value() != a % b) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check compound arithmetic with mixed raw and checked sources.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000905
*/
bool
checked_compound_updates_with_mixed_raw_and_checked_sources() {
  for (int a : {-11, -1, 0, 7, 11}) {
    Exact_Checked<int> value(a);
    const Exact_Checked<long> three(3L);
    if (&(value += three) != &value || value.raw_value() != a + 3 ||
        &(value -= short(2)) != &value || value.raw_value() != a + 1 ||
        &(value *= 2L) != &value || value.raw_value() != 2 * (a + 1) ||
        &(value /= 2) != &value || value.raw_value() != a + 1 ||
        &(value %= three) != &value || value.raw_value() != (a + 1) % 3 ||
        three.raw_value() != 3L) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check unary checked signs without changing the source.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000906
*/
bool
checked_unary_sign_wrappers_preserve_the_source() {
  for (int literal : {-31, -1, 0, 7, 31}) {
    const Exact_Checked<mpz_class> source(literal);
    Exact_Checked<mpz_class> positive = +source;
    Exact_Checked<mpz_class> negative = -source;
    if (positive.raw_value() != literal || negative.raw_value() != -literal ||
        source.raw_value() != literal ||
        sgn(source) != (literal > 0   ? 1
                        : literal < 0 ? -1
                                      : 0)) {
      return false;
    }
    positive += 1;
    negative -= 1;
    if (source.raw_value() != literal) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check exact quotient and binary-scale convenience functions.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000908
  @verifies PPL-SPEC-000911
*/
bool
checked_exact_division_and_binary_scaling_histories() {
  for (int a : {-31, -1, 0, 7, 31}) {
    for (int b : {-7, -1, 1, 5}) {
      const Exact_Checked<mpz_class> divisor(b);
      const mpz_class dividend_value = mpz_class(a) * b;
      const Exact_Checked<mpz_class> dividend(dividend_value);
      Exact_Checked<mpz_class> quotient;
      exact_div_assign(quotient, dividend, divisor);
      if (quotient.raw_value() != a || divisor.raw_value() != b ||
          dividend.raw_value() != mpz_class(a) * b) {
        return false;
      }
      Exact_Checked<mpz_class> scaled;
      mul_2exp_assign(scaled, quotient, 65);
      mpz_class expected(a);
      expected <<= 65;
      if (scaled.raw_value() != expected) {
        return false;
      }
      div_2exp_assign(quotient, scaled, 65);
      if (quotient.raw_value() != a || scaled.raw_value() != expected) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check divisor and Bezout convenience functions with literal
    identities.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000909
*/
bool
checked_gcd_lcm_and_bezout_wrapper_identities() {
  for (int a : {-21, -7, 0, 14, 35}) {
    for (int b : {-15, -5, 6, 10}) {
      const Exact_Checked<mpz_class> x(a), y(b);
      Exact_Checked<mpz_class> gcd, lcm, extended, s, t;
      gcd_assign(gcd, x, y);
      lcm_assign(lcm, x, y);
      gcdext_assign(extended, s, t, x, y);
      mpz_class expected;
      const mpz_class za(a), zb(b);
      mpz_gcd(expected.get_mpz_t(), za.get_mpz_t(), zb.get_mpz_t());
      mpz_class product = za * zb;
      if (product < 0) {
        product = -product;
      }
      if (gcd.raw_value() != expected || extended.raw_value() != expected ||
          s.raw_value() * za + t.raw_value() * zb != expected ||
          gcd.raw_value() * lcm.raw_value() != product ||
          lcm.raw_value() < 0 || x.raw_value() != a || y.raw_value() != b) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check convenience rounding against exact rational floor and ceiling.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000907
*/
bool
checked_rational_rounding_wrappers_follow_euclidean_bounds() {
  for (int n : {-17, -6, -1, 0, 1, 6, 17}) {
    for (int d : {1, 2, 5}) {
      mpq_class literal(n, d);
      literal.canonicalize();
      const Exact_Checked<mpq_class> source(literal);
      Exact_Checked<mpq_class> floor, ceil, trunc;
      floor_assign(floor, source);
      ceil_assign(ceil, source);
      trunc_assign(trunc, source);
      mpz_class down, up, toward;
      mpz_fdiv_q(down.get_mpz_t(), literal.get_num_mpz_t(),
                 literal.get_den_mpz_t());
      mpz_cdiv_q(up.get_mpz_t(), literal.get_num_mpz_t(),
                 literal.get_den_mpz_t());
      mpz_tdiv_q(toward.get_mpz_t(), literal.get_num_mpz_t(),
                 literal.get_den_mpz_t());
      Exact_Checked<mpq_class> in_place(source);
      floor_assign(in_place);
      if (floor.raw_value() != down || ceil.raw_value() != up ||
          trunc.raw_value() != toward || in_place.raw_value() != down) {
        return false;
      }
      in_place = source;
      ceil_assign(in_place);
      if (in_place.raw_value() != up) {
        return false;
      }
      in_place = source;
      trunc_assign(in_place);
      if (in_place.raw_value() != toward || source.raw_value() != literal) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check named finite accumulation and unchanged factor values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000910
*/
bool
checked_accumulated_products_preserve_independent_inputs() {
  for (int a : {-11, 0, 13}) {
    for (int b : {-7, 0, 5}) {
      const Exact_Checked<mpz_class> x(a), y(b);
      Exact_Checked<mpz_class> accumulator(17);
      add_mul_assign(accumulator, x, y);
      if (accumulator.raw_value() != mpz_class(17) + mpz_class(a) * b) {
        return false;
      }
      sub_mul_assign(accumulator, x, y);
      if (accumulator.raw_value() != 17 || x.raw_value() != a ||
          y.raw_value() != b) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check checked numeric stream roundtrips and owned results.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000530
  @verifies PPL-SPEC-000556
*/
bool
checked_human_roundtrip_owns_the_extracted_exact_number() {
  for (const char* text :
       {"-123456789012345678901234567890", "0", "7/9", "-11/4"}) {
    const Exact_Checked<mpq_class> source(text);
    std::stringstream stream;
    stream << source << ' ';
    Exact_Checked<mpq_class> restored;
    stream >> restored;
    const mpq_class expected(text);
    if (stream.fail() || source.raw_value() != expected ||
        restored.raw_value() != expected) {
      return false;
    }
    restored += 1;
    if (source.raw_value() != expected ||
        restored.raw_value() != expected + 1) {
      return false;
    }
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Check scalar constraint conversion against exact directed cutoff
    values.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000686
*/
template <typename T>
bool
native_constraint_exact_dyadic_relations() {
  for (const mpq_class& cutoff :
       {mpq_class(0), mpq_class(3, 2), mpq_class(-3, 2), mpq_class(1, 4),
        mpq_class(-5, 4), mpq_class(17)}) {
    for (Result relation : {V_LT, V_LE, V_EQ, V_NE, V_GE, V_GT}) {
      const I_Constraint<mpq_class, By_Ref> source(relation, cutoff, true);
      T output = 19;
      const Result converted = source.convert_real(output);
      if (converted != relation || !std::isfinite(output) ||
          exact_value(output) != cutoff) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check scalar constraint conversion against exact directed cutoff
    values.
  \tparam T Scalar or control type selected for this verification family.
  \param cutoff Exact cutoff supplied to the interval constraint.
  \param relation Independently expected ordering relation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000686
*/
template <typename T>
bool
native_constraint_strict_upper_bracket(const mpq_class& cutoff,
                                       Result relation) {
  const I_Constraint<mpq_class, By_Ref> source(relation, cutoff, true);
  T output = 19;
  const Result converted = source.convert_real(output);
  const mpq_class maximum = exact_value(std::numeric_limits<T>::max());
  if (std::isinf(output)) {
    return output > 0 && cutoff > maximum && converted == V_LT_PLUS_INFINITY;
  }
  if (converted != V_LT || !std::isfinite(output) ||
      !(cutoff < exact_value(output))) {
    return false;
  }
  // The lowest finite endpoint has no finite predecessor.  Certify it
  // directly, avoiding overflowing arithmetic inside std::nextafter under
  // the active directed rounding mode.
  if (output == -std::numeric_limits<T>::max()) {
    return cutoff < -maximum;
  }
  // std::nextafter is independent of PPL's raw-format successor machinery.
  const T previous =
    std::nextafter(output, -std::numeric_limits<T>::infinity());
  return std::isfinite(previous) && exact_value(previous) < cutoff;
}

/*!
  \brief Check scalar constraint conversion against exact directed cutoff
    values.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000686
*/
template <typename T>
bool
native_constraint_inexact_thirds_upper_cutoffs() {
  for (int numerator : {-5, -1, 1, 5, 7}) {
    const mpq_class cutoff(numerator, 3);
    for (Result relation : {V_LT, V_LE}) {
      if (!native_constraint_strict_upper_bracket<T>(cutoff, relation)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check scalar constraint conversion against exact directed cutoff
    values.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000686
*/
template <typename T>
bool
native_constraint_unrepresentable_disequalities() {
  // A reduced denominator3 cannot equal any finite binary native value.
  for (int numerator : {-5, -1, 1, 5, 7}) {
    const mpq_class cutoff(numerator, 3);
    const I_Constraint<mpq_class, By_Ref> source(V_NE, cutoff, true);
    T inactive_output = 19;
    if (source.convert_real(inactive_output) != V_LGE) {
      return false;
    }
    // V_LGE has no active bound; its output payload is deliberately ignored.
  }
  return true;
}

/*!
  \brief Check scalar constraint conversion against exact directed cutoff
    values.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000686
*/
template <typename T>
bool
native_constraint_finite_extreme_upper_cutoffs() {
  mpq_class huge(1, 3), tiny(1, 3);
  huge.get_num() <<=
    static_cast<unsigned>(std::numeric_limits<T>::max_exponent + 4);
  tiny.get_den() <<=
    static_cast<unsigned>(std::numeric_limits<T>::digits -
                          std::numeric_limits<T>::min_exponent + 4);
  huge.canonicalize();
  tiny.canonicalize();
  const mpq_class maximum = exact_value(std::numeric_limits<T>::max());
  const mpq_class least = exact_value(std::numeric_limits<T>::denorm_min());
  if (!(huge > maximum) || !(tiny > 0) || !(tiny < least)) {
    return false;
  }
  for (const mpq_class& cutoff :
       {huge, mpq_class(-huge), tiny, mpq_class(-tiny)}) {
    for (Result relation : {V_LT, V_LE}) {
      if (!native_constraint_strict_upper_bracket<T>(cutoff, relation)) {
        return false;
      }
    }
  }
  return true;
}

#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
/*!
  \brief PPL_SUPPORTED_LONG_DOUBLE
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000687
*/
bool
two_output_relation_conversion() {
  mpq_class cutoff(3, 2), lower(17), upper(19);
  const I_Constraint<mpq_class, By_Value> constraint(V_LE, cutoff);
  Result upper_relation = V_EMPTY;
  const Result lower_relation =
    constraint.convert_real(lower, upper_relation, upper);
  return lower_relation == V_LGE && upper_relation == V_LE && upper == cutoff;
}

/*!
  \brief Check independently typed finite scalar comparison combinations.
  \tparam A Scalar or control type selected for this verification family.
  \tparam B Scalar or control type selected for this verification family.
  \param a First exact input of the independent arithmetic model.
  \param b Second exact input of the independent arithmetic model.
  \param expected Independent expected value or diagnostic result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename A, typename B>
bool
mixed_order(const A& a, const B& b, int expected) {
  // Compare with a literal mathematical order, without assigning an order
  // to NaN or infinity.
  const int got = Parma_Polyhedra_Library::cmp(a, b);
  const int reverse = Parma_Polyhedra_Library::cmp(b, a);
  return (got < 0   ? -1
          : got > 0 ? 1
                    : 0) == expected &&
         (reverse < 0   ? -1
          : reverse > 0 ? 1
                        : 0) == -expected;
}

/*!
  \brief Check independently typed finite scalar comparison combinations.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
bool
independently_typed_finite_orders() {
  return mixed_order(static_cast<signed char>(-1), short(0), -1) &&
         mixed_order(short(12), int(12), 0) &&
         mixed_order(std::numeric_limits<int>::min(), 0LL, -1) &&
         mixed_order(std::numeric_limits<unsigned int>::max(), -1LL, 1) &&
         mixed_order(mpz_class(-2), mpq_class(-3, 2), -1) &&
         mixed_order(mpz_class(3), mpq_class(6, 2), 0);
}

/*!
  \brief Check reversed ordering predicates respect each operand policy.
  \tparam Raw Scalar or control type selected for this verification family.
  \param inclusive Whether the selected endpoint belongs to the reference
    set.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
template <typename Raw>
bool
check_reversed_predicate_policies(bool inclusive) {
  using Number = Checked_Number<Raw, Extended_Number_Policy>;
  bool ok = true;
  for (int sign : {-1, 1}) {
    Number infinity;
    if (sign < 0) {
      assign_r(infinity, MINUS_INFINITY, ROUND_IGNORE);
    } else {
      assign_r(infinity, PLUS_INFINITY, ROUND_IGNORE);
    }
    const Raw plain = infinity.raw_value();
    const bool forward = inclusive ? infinity >= plain : infinity > plain;
    const bool reverse = inclusive ? plain >= infinity : plain > infinity;
    const bool free_forward = inclusive ? greater_or_equal(infinity, plain)
                                        : greater_than(infinity, plain);
    const bool free_reverse = inclusive ? greater_or_equal(plain, infinity)
                                        : greater_than(plain, infinity);
    const bool control =
      infinity_sign(plain) == 0 &&
      Parma_Polyhedra_Library::cmp(infinity, plain) == sign &&
      less_than(infinity, plain) == (sign < 0) &&
      less_than(plain, infinity) == (sign > 0);
    const bool matched =
      control && forward == (sign > 0) && reverse == (sign < 0) &&
      free_forward == (sign > 0) && free_reverse == (sign < 0);
    nout << "bytes=" << sizeof(Raw)
         << ", signed=" << std::numeric_limits<Raw>::is_signed
         << ", infinity=" << sign << ", inclusive=" << inclusive
         << ", forward=" << forward << ", reverse=" << reverse
         << ", free_forward=" << free_forward
         << ", free_reverse=" << free_reverse << ", control=" << control
         << ", matched=" << matched << '\n';
    ok = matched && ok;
  }
  Number nan;
  assign_r(nan, NOT_A_NUMBER, ROUND_IGNORE);
  const Raw zero(0);
  const bool forward = inclusive ? nan >= zero : nan > zero;
  const bool reverse = inclusive ? zero >= nan : zero > nan;
  const bool free_forward =
    inclusive ? greater_or_equal(nan, zero) : greater_than(nan, zero);
  const bool free_reverse =
    inclusive ? greater_or_equal(zero, nan) : greater_than(zero, nan);
  const bool control = is_not_a_number(nan) && !less_than(nan, zero) &&
                       !less_than(zero, nan) && !equal(nan, zero) &&
                       !equal(zero, nan);
  const bool matched =
    control && !forward && !reverse && !free_forward && !free_reverse;
  nout << "bytes=" << sizeof(Raw)
       << ", signed=" << std::numeric_limits<Raw>::is_signed
       << ", nan/zero, inclusive=" << inclusive << ", forward=" << forward
       << ", reverse=" << reverse << ", free_forward=" << free_forward
       << ", free_reverse=" << free_reverse << ", control=" << control
       << ", matched=" << matched << '\n';
  return matched && ok;
}

/*!
  \brief Check reversed ordering predicates respect each operand policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
strict_greater_respects_operand_policies() {
  const bool a = check_reversed_predicate_policies<signed char>(false);
  const bool b = check_reversed_predicate_policies<unsigned char>(false);
  return a && b;
}

/*!
  \brief Check reversed ordering predicates respect each operand policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
nonstrict_greater_respects_operand_policies() {
  const bool a = check_reversed_predicate_policies<signed char>(true);
  const bool b = check_reversed_predicate_policies<unsigned char>(true);
  return a && b;
}

/*!
  \brief Check directed lower rational cuts on the integral carrier.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000688
*/
template <typename T>
bool
lower_rational_cutoff() {
  for (int sign : {-1, 1}) {
    const mpq_class cutoff(sign, 3);
    for (Result relation : {V_GE, V_GT}) {
      const I_Constraint<mpq_class, By_Ref> source(relation, cutoff, true);
      T output = 17;
      if (source.convert_real(output) != V_GT) {
        return false;
      }
      mpq_class exact_output;
      if (assign_r(exact_output, output, ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
      const T next =
        std::nextafter(output, std::numeric_limits<T>::infinity());
      mpq_class exact_next;
      if (assign_r(exact_next, next, ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
      // The cutoff lies strictly between adjacent native representables.
      // Thus t>=cutoff and t>cutoff both mean t>output on the native grid.
      if (!(exact_output < cutoff && cutoff < exact_next)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check directed lower rational cuts on the integral carrier.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000688
*/
bool
native_lower_thirds_match_adjacent_rationals() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = lower_rational_cutoff<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = lower_rational_cutoff<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = lower_rational_cutoff<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Distinguish integer singleton points from real interval geometry.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000709
*/
bool
finite_rational_integer_singletons() {
  for (int x : {-7, 0, 9}) {
    const rt_r_oc singleton{mpq_class(x)};
    if (!is_singleton_integer(singleton)) {
      return false;
    }
  }
  for (mpq_class x : {mpq_class(-7, 3), mpq_class(1, 2), mpq_class(19, 2)}) {
    const rt_r_oc singleton(x);
    if (is_singleton_integer(singleton)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Distinguish integer singleton points from real interval geometry.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000709
*/
bool
nonsingleton_real_sets_are_not_singleton_integers() {
  const rt_r_oc empty(EMPTY), universe(UNIVERSE);
  rt_r_oc open, closed;
  open.build(i_constraint(GREATER_THAN, 0), i_constraint(LESS_THAN, 1));
  closed.build(i_constraint(GREATER_OR_EQUAL, 0),
               i_constraint(LESS_OR_EQUAL, 1));
  return !is_singleton_integer(empty) && !is_singleton_integer(universe) &&
         !is_singleton_integer(open) && !is_singleton_integer(closed);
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
DO_TEST(signed_native_order_lattice);
DO_TEST(unsigned_native_order_lattice);
DO_TEST(opposite_sign_native_order_lattice);
DO_TEST(mixed_width_native_order_lattice);
DO_TEST(signed_gmp_order_lattice);
DO_TEST(unsigned_gmp_order_lattice);
DO_TEST(rational_native_fractional_order);
DO_TEST(rational_integer_fractional_order);
DO_TEST(cross_float_fractional_order);
DO_TEST(cross_float_exponent_order);
DO_TEST(cross_float_zero_subnormal_order);
DO_TEST(cross_float_precision_neighbor_order);
DO_TEST(signed_gmp_assignment_endpoints);
DO_TEST(unsigned_gmp_assignment_endpoints);
DO_TEST(gmp_cross_representation_histories);
DO_TEST(checked_mixed_policy_order_histories);
DO_TEST(checked_default_cross_type_constructor_histories);
DO_TEST(checked_native_constructor_overload_models);
DO_TEST(checked_native_value_conversion_and_independent_copy);
DO_TEST(checked_prefix_update_returns_the_mutated_object);
DO_TEST(checked_postfix_update_retains_the_previous_owned_value);
DO_TEST(checked_binary_integer_wrappers_follow_literal_arithmetic);
DO_TEST(checked_raw_left_and_right_integer_wrappers);
DO_TEST(checked_compound_updates_with_mixed_raw_and_checked_sources);
DO_TEST(checked_unary_sign_wrappers_preserve_the_source);
DO_TEST(checked_exact_division_and_binary_scaling_histories);
DO_TEST(checked_gcd_lcm_and_bezout_wrapper_identities);
DO_TEST(checked_rational_rounding_wrappers_follow_euclidean_bounds);
DO_TEST(checked_accumulated_products_preserve_independent_inputs);
DO_TEST(checked_human_roundtrip_owns_the_extracted_exact_number);

#if PPL_SUPPORTED_FLOAT
DO_TEST(native_constraint_exact_dyadic_relations<float>);
DO_TEST(native_constraint_inexact_thirds_upper_cutoffs<float>);
DO_TEST(native_constraint_unrepresentable_disequalities<float>);
DO_TEST(native_constraint_finite_extreme_upper_cutoffs<float>);
#endif // PPL_SUPPORTED_FLOAT

#if PPL_SUPPORTED_DOUBLE
DO_TEST(native_constraint_exact_dyadic_relations<double>);
DO_TEST(native_constraint_inexact_thirds_upper_cutoffs<double>);
DO_TEST(native_constraint_unrepresentable_disequalities<double>);
DO_TEST(native_constraint_finite_extreme_upper_cutoffs<double>);
#endif // PPL_SUPPORTED_DOUBLE

#if PPL_SUPPORTED_LONG_DOUBLE
DO_TEST(native_constraint_exact_dyadic_relations<long double>);
DO_TEST(native_constraint_inexact_thirds_upper_cutoffs<long double>);
DO_TEST(native_constraint_unrepresentable_disequalities<long double>);
DO_TEST(native_constraint_finite_extreme_upper_cutoffs<long double>);
#endif // PPL_SUPPORTED_LONG_DOUBLE
DO_TEST(two_output_relation_conversion);
DO_TEST(independently_typed_finite_orders);
DO_TEST(strict_greater_respects_operand_policies);
DO_TEST(nonstrict_greater_respects_operand_policies);
DO_TEST(native_lower_thirds_match_adjacent_rationals);
DO_TEST(finite_rational_integer_singletons);
DO_TEST(nonsingleton_real_sets_are_not_singleton_integers);
END_MAIN

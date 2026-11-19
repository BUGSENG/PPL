/* Finite native floating-point product accumulation tests.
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

#include "ppl-config.h"
#include "Checked_Number_defs.hh"
#include <algorithm>
#include <array>
#include <cfloat>
#include <cfenv>
#include <climits>
#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000523
*/
class Environment_Guard {
public:
  /*!
    @verifies PPL-SPEC-000523
  */
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  /*! \brief
    Restore the complete floating environment if saving it succeeded.

    @verifies PPL-SPEC-000523
  */
  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /*!
    @verifies PPL-SPEC-000521
    @verifies PPL-SPEC-000522
    @verifies PPL-SPEC-000523
  */
  bool
  valid() const {
    return held;
  }

private:
  std::fenv_t saved;
  bool held;
};

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F>
mpq_class
exact_native(F source) {
  const volatile F stored_source = source;
  source = stored_source;
  if (source == F(0)) {
    return mpq_class(0);
  }
  const bool negative = source < 0;
  int exponent;
  F mantissa = std::frexp(negative ? -source : source, &exponent);
  const int precision = std::numeric_limits<F>::digits;
  mpz_class significand(0);
  for (int bit = 0; bit != precision; ++bit) {
    mantissa *= F(2);
    significand <<= 1;
    if (mantissa >= F(1)) {
      ++significand;
      mantissa -= F(1);
    }
  }
  if (negative) {
    significand = -significand;
  }
  mpq_class value;
  const int power = exponent - precision;
  if (power >= 0) {
    value.get_num() = significand << power;
    value.get_den() = 1;
  } else {
    value.get_num() = significand;
    value.get_den() = mpz_class(1) << -power;
  }
  value.canonicalize();
  return value;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename Number, typename Raw>
void
put(Number& output, Raw source) {
  Native_Checked_To_Wrapper<Number>::raw_value(output) = source;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename Number>
auto
stored(const Number& source) {
  using F = std::remove_cvref_t<
    decltype(Native_Checked_From_Wrapper<Number>::raw_value(source))>;
  const volatile F value =
    Native_Checked_From_Wrapper<Number>::raw_value(source);
  return value;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename Number, typename Raw>
bool
preserved(const Number& source, Raw entry) {
  if constexpr (std::is_floating_point<Raw>::value) {
    return stored(source) == entry &&
           std::signbit(stored(source)) == std::signbit(entry);
  } else {
    return stored(source) == entry;
  }
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
bool
inexact_information_available() {
  return fpu_check_inexact() != -1;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F>
bool
above(const F value, const mpq_class& source) {
  return std::isinf(value) ? !std::signbit(value)
                           : exact_native(value) > source;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F>
bool
below(const F value, const mpq_class& source) {
  return std::isinf(value) ? std::signbit(value)
                           : exact_native(value) < source;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F>
bool
rounded_value(F output, const mpq_class& source, Rounding_Dir direction,
              int hardware, bool source_negative) {
  if (!std::isfinite(output)) {
    return false;
  }
  const mpq_class result(exact_native(output));
  if (output == F(0) && std::signbit(output) != source_negative) {
    return false;
  }
  if (result == source) {
    return true;
  }
  int mode = round_down(direction) ? FE_DOWNWARD
             : round_up(direction) ? FE_UPWARD
                                   : hardware;
  if (mode == FE_TOWARDZERO) {
    mode = source < 0 ? FE_UPWARD : FE_DOWNWARD;
  }
  const F infinity = std::numeric_limits<F>::infinity();
  if (mode == FE_DOWNWARD) {
    return result < source && above(std::nextafter(output, infinity), source);
  }
  if (mode == FE_UPWARD) {
    return result > source &&
           below(std::nextafter(output, -infinity), source);
  }
  const F neighbor =
    std::nextafter(output, result < source ? infinity : -infinity);
  if (std::isinf(neighbor)) {
    const int power = std::numeric_limits<F>::max_exponent -
                      std::numeric_limits<F>::digits - 1;
    mpq_class half_spacing;
    if (power >= 0) {
      half_spacing = mpz_class(1) << power;
    } else {
      half_spacing.get_num() = 1;
      half_spacing.get_den() = mpz_class(1) << -power;
    }
    const mpq_class magnitude(source < 0 ? -source : source);
    return magnitude <
           exact_native(std::numeric_limits<F>::max()) + half_spacing;
  }
  const mpq_class other(exact_native(neighbor));
  const mpq_class distance(result < source ? source - result
                                           : result - source);
  const mpq_class other_distance(other < source ? source - other
                                                : other - source);
  if (distance != other_distance) {
    return distance < other_distance;
  }
  const mpq_class gap(other < result ? result - other : other - result);
  const mpq_class parity(result / gap);
  return parity.get_den() == 1 && parity.get_num() % 2 == 0;
}

/*!
  @verifies PPL-SPEC-000523
*/
template <typename F>
struct Triple {
  F accumulator;
  F left;
  F right;
};

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F>
bool
fused_path() {
#if PPL_HAVE_DECL_FMAF && defined(FP_FAST_FMAF) && !defined(__FreeBSD__)
  if constexpr (std::is_same<F, float>::value) {
    return true;
  }
#endif
#if PPL_HAVE_DECL_FMA && defined(FP_FAST_FMA) && !defined(__FreeBSD__)
  if constexpr (std::is_same<F, double>::value) {
    return true;
  }
#endif
#if PPL_HAVE_DECL_FMAL && defined(FP_FAST_FMAL) && !defined(__FreeBSD__)
  if constexpr (std::is_same<F, long double>::value) {
    return true;
  }
#endif
  return false;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F>
bool
same_entry(F x, F y) {
  return x == y && std::signbit(x) == std::signbit(y);
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename To, typename Left, typename Right>
Result
accumulate(unsigned operation, To& to, const Left& left, const Right& right,
           Rounding_Dir direction) {
  return operation == 0 ? add_mul_assign_r(to, left, right, direction)
                        : sub_mul_assign_r(to, left, right, direction);
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F>
mpq_class
exact_expression(const Triple<F>& source, unsigned operation) {
  const mpq_class product(exact_native(source.left) *
                          exact_native(source.right));
  return operation == 0
           ? mpq_class(exact_native(source.accumulator) + product)
           : mpq_class(exact_native(source.accumulator) - product);
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F>
bool
zero_sign(const Triple<F>& source, const mpq_class& exact, unsigned operation,
          int evaluation) {
  if (exact != 0) {
    return exact < 0;
  }
  const bool product_sign = (std::signbit(source.left) !=
                             std::signbit(source.right)) != (operation != 0);
  if (source.accumulator == F(0) &&
      (source.left == F(0) || source.right == F(0)) &&
      std::signbit(source.accumulator) == product_sign) {
    return product_sign;
  }
  return evaluation == FE_DOWNWARD;
}

// Exact dyadic oracle for native accumulation evaluation and storage formats.
// All calculations here use GMP rationals and integers, never native FMA.
/*!
  @verifies PPL-SPEC-000523
*/
struct Model_Format {
  int precision;
  int minimum_exponent;
  int maximum_exponent;
};

/*!
  @verifies PPL-SPEC-000523
*/
struct Model_Value {
  mpq_class value;
  bool negative;
  bool infinite;
};

/*!
  @verifies PPL-SPEC-000523
*/
mpq_class
model_power(int exponent) {
  if (exponent >= 0) {
    return mpq_class(mpz_class(1) << exponent);
  }
  return mpq_class(1, mpz_class(1) << -exponent);
}

/*!
  @verifies PPL-SPEC-000523
*/
Model_Value
model_round(const mpq_class& exact, Model_Format format, int mode,
            bool zero_negative) {
  if (exact == 0) {
    return {mpq_class(0), zero_negative, false};
  }
  const bool negative = exact < 0;
  const mpq_class magnitude(negative ? -exact : exact);
  const mpq_class maximum((mpz_class(1) << format.precision) - 1);
  const mpq_class last(
    maximum * model_power(format.maximum_exponent - format.precision));
  if (magnitude > last) {
    const bool infinity =
      mode == FE_TONEAREST
        ? magnitude >=
            last + model_power(format.maximum_exponent - format.precision - 1)
        : mode == (negative ? FE_DOWNWARD : FE_UPWARD);
    return {infinity ? mpq_class(0) : mpq_class(negative ? -last : last),
            negative, infinity};
  }
  int exponent =
    static_cast<int>(mpz_sizeinbase(magnitude.get_num_mpz_t(), 2)) -
    static_cast<int>(mpz_sizeinbase(magnitude.get_den_mpz_t(), 2));
  if (magnitude < model_power(exponent)) {
    --exponent;
  }
  const int quantum_exponent =
    std::max(exponent - format.precision + 1,
             format.minimum_exponent - format.precision);
  const mpq_class scaled(magnitude / model_power(quantum_exponent));
  mpz_class whole, remainder;
  mpz_fdiv_qr(whole.get_mpz_t(), remainder.get_mpz_t(),
              scaled.get_num_mpz_t(), scaled.get_den_mpz_t());
  const bool outward = mode == (negative ? FE_DOWNWARD : FE_UPWARD);
  const mpz_class twice(2 * remainder);
  if (remainder != 0 &&
      (outward ||
       (mode == FE_TONEAREST &&
        (twice > scaled.get_den() ||
         (twice == scaled.get_den() && mpz_odd_p(whole.get_mpz_t())))))) {
    ++whole;
  }
  const mpq_class rounded(whole * model_power(quantum_exponent));
  return {negative ? mpq_class(-rounded) : rounded, negative, false};
}

/*!
  @verifies PPL-SPEC-000523
*/
Model_Value
model_store(const Model_Value& value, Model_Format format, int mode) {
  return value.infinite
           ? value
           : model_round(value.value, format, mode, value.negative);
}

/*!
  @verifies PPL-SPEC-000523
*/
Model_Value
model_staged(const mpq_class& accumulator, bool accumulator_negative,
             const mpq_class& product, bool product_negative,
             Model_Format storage, Model_Format evaluation, int mode,
             bool spill_product) {
  Model_Value p = model_round(product, evaluation, mode, product_negative);
  if (spill_product) {
    p = model_store(p, storage, mode);
  }
  if (p.infinite) {
    return p;
  }
  const mpq_class sum(accumulator + p.value);
  const bool negative =
    sum != 0 ? sum < 0
    : accumulator == 0 && p.value == 0 && accumulator_negative == p.negative
      ? p.negative
      : mode == FE_DOWNWARD;
  return model_store(model_round(sum, evaluation, mode, negative), storage,
                     mode);
}

/* @verifies PPL-SPEC-000521
   @verifies PPL-SPEC-000522
   @verifies PPL-SPEC-000523 */
template <typename F>
[[maybe_unused]] Model_Format
model_storage_format() {
  return {std::numeric_limits<F>::digits,
          std::numeric_limits<F>::min_exponent,
          std::numeric_limits<F>::max_exponent};
}

/* @verifies PPL-SPEC-000521
   @verifies PPL-SPEC-000522
   @verifies PPL-SPEC-000523 */
template <typename F>
[[maybe_unused]] bool
model_matches(F value, const Model_Value& expected) {
  if (expected.infinite) {
    return std::isinf(value) && std::signbit(value) == expected.negative;
  }
  return std::isfinite(value) && exact_native(value) == expected.value &&
         (value != F(0) || std::signbit(value) == expected.negative);
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F>
bool
configured_excess_precision_value([[maybe_unused]] F value,
                                  [[maybe_unused]] const Triple<F>& source,
                                  [[maybe_unused]] unsigned operation,
                                  [[maybe_unused]] Rounding_Dir direction,
                                  [[maybe_unused]] int hardware) {
#if defined(__i386__) && defined(PPL_FPMATH_MAY_USE_387) &&                  \
  PPL_SUPPORTED_LONG_DOUBLE
  if (FLT_EVAL_METHOD != 2 ||
      std::numeric_limits<long double>::digits != 64 ||
      std::numeric_limits<long double>::min_exponent != -16381 ||
      std::numeric_limits<long double>::max_exponent != 16384 ||
      (fpu_get_control() & 0x300) != 0x300) {
    return false;
  }
  const mpq_class accumulator(exact_native(source.accumulator));
  const mpq_class product(exact_native(source.left) *
                          exact_native(source.right) *
                          (operation == 0 ? 1 : -1));
  const bool product_negative =
    (std::signbit(source.left) != std::signbit(source.right)) !=
    (operation != 0);
  const int evaluation = round_down(direction) ? FE_DOWNWARD
                         : round_up(direction) ? FE_UPWARD
                                               : hardware;
  for (bool spill : {false, true}) {
    if (model_matches(
          value,
          model_staged(accumulator, std::signbit(source.accumulator), product,
                       product_negative, model_storage_format<F>(),
                       {64, -16381, 16384}, evaluation, spill))) {
      return true;
    }
  }
#endif
  return false;
}

/*! @verifies PPL-SPEC-000523 Checks exact specified rounding paths, product
    spills and signed-zero rules with independent literal dyadic separators.
 */
bool
configured_evaluation_model_regressions() {
  const Model_Format binary64{53, -1021, 1024};
  const Model_Format extended{64, -16381, 16384};
  const mpq_class a(1 + model_power(-52));
  const mpq_class product(a * a);
  const mpq_class exact(product - 1);
  const Model_Value wide = model_staged(-1, true, product, false, binary64,
                                        extended, FE_UPWARD, false);
  const Model_Value fused = model_round(exact, binary64, FE_UPWARD, false);
  const Model_Value narrow = model_staged(-1, true, product, false, binary64,
                                          binary64, FE_UPWARD, false);
  if (wide.infinite || fused.infinite || narrow.infinite ||
      wide.value != model_power(-51) + model_power(-63) ||
      fused.value != model_power(-51) + model_power(-103) ||
      narrow.value != 3 * model_power(-52) ||
      !(wide.value > exact && fused.value > exact && narrow.value > exact)) {
    return false;
  }
  // Check an independently known nearest-even spill separator. Both source
  // factors producing -9/64 are representable in the small storage format.
  const Model_Format small{3, -2, 4};
  const Model_Format wider{5, -5, 6};
  const Model_Value retained =
    model_staged(mpq_class(1, 32), false, mpq_class(-9, 64), true, small,
                 wider, FE_TONEAREST, false);
  const Model_Value spilled =
    model_staged(mpq_class(1, 32), false, mpq_class(-9, 64), true, small,
                 wider, FE_TONEAREST, true);
  if (retained.infinite || spilled.infinite ||
      retained.value != mpq_class(-1, 8) ||
      spilled.value != mpq_class(-3, 32)) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    const Model_Value zero =
      model_staged(0, false, 0, true, binary64, extended, mode, false);
    if (zero.infinite || zero.value != 0 ||
        zero.negative != (mode == FE_DOWNWARD)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F>
bool
correct_value(F value, const Triple<F>& source, unsigned operation,
              Rounding_Dir direction, int hardware) {
  const mpq_class exact(exact_expression(source, operation));
  const int evaluation = round_down(direction) ? FE_DOWNWARD
                         : round_up(direction) ? FE_UPWARD
                                               : hardware;
  const bool fused_correct =
    rounded_value(value, exact, direction, hardware,
                  zero_sign(source, exact, operation, evaluation));
  if (fused_path<F>()) {
    return fused_correct;
  }
  const F right = operation == 0 ? source.right : -source.right;
  const bool product_negative =
    std::signbit(source.left) != std::signbit(right);
  if (std::fesetround(evaluation) != 0) {
    return false;
  }
  const F product = std::fma(
    source.left, right, std::copysign(F(0), product_negative ? F(-1) : F(1)));
  if (std::fesetround(hardware) != 0) {
    return false;
  }
  if (!std::isfinite(product)) {
    return configured_excess_precision_value(value, source, operation,
                                             direction, hardware);
  }
  const mpq_class product_exact(exact_native(source.left) *
                                exact_native(right));
  if (!rounded_value(product, product_exact, direction, hardware,
                     product_negative)) {
    return false;
  }
  const mpq_class staged(exact_native(source.accumulator) +
                         exact_native(product));
  bool negative;
  if (staged != 0) {
    negative = staged < 0;
  } else if (source.accumulator == F(0) && product == F(0) &&
             std::signbit(source.accumulator) == std::signbit(product)) {
    negative = std::signbit(product);
  } else {
    negative = evaluation == FE_DOWNWARD;
  }
  return fused_correct ||
         rounded_value(value, staged, direction, hardware, negative) ||
         configured_excess_precision_value(value, source, operation,
                                           direction, hardware);
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename Number, typename F>
bool
accumulation_result(const Number& output, const Triple<F>& source,
                    unsigned operation, Rounding_Dir direction, int hardware,
                    Result status, bool information) {
  const F value = stored(output);
  if (!std::isfinite(value) ||
      !correct_value(value, source, operation, direction, hardware)) {
    return false;
  }
  const mpq_class exact(exact_expression(source, operation));
  const mpq_class actual(exact_native(value));
  Result expected;
  if (round_strict_relation(direction) && information) {
    expected = actual == exact         ? V_EQ
               : round_down(direction) ? V_GT
               : round_up(direction)   ? V_LT
                                       : V_NE;
  } else {
    expected = round_down(direction) ? V_GE
               : round_up(direction) ? V_LE
                                     : V_LGE;
  }
  return status == expected && result_representable(status) &&
         std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename To, typename Left, typename Right, typename F>
bool
accumulation_forms(const Triple<F>& source, unsigned operation,
                   Rounding_Dir direction) {
  Left left;
  Right right;
  To output;
  put(left, source.left);
  put(right, source.right);
  put(output, source.accumulator);
  const int hardware = std::fegetround();
  const bool information = inexact_information_available();
  const Result status = accumulate(operation, output, left, right, direction);
  auto correct = [&](const auto& value, Result result) {
    return accumulation_result(value, source, operation, direction, hardware,
                               result, information);
  };
  if (!correct(output, status) || !preserved(left, source.left) ||
      !preserved(right, source.right)) {
    return false;
  }
  if (same_entry(source.accumulator, source.left)) {
    if constexpr (std::is_same<To, Left>::value) {
      put(output, source.accumulator);
      const Result result =
        accumulate(operation, output, output, right, direction);
      if (!correct(output, result)) {
        return false;
      }
    }
    if constexpr (Is_Checked<To>::value && !Is_Checked<Left>::value) {
      put(output, source.accumulator);
      const Result result =
        accumulate(operation, output, output.raw_value(), right, direction);
      if (!correct(output, result)) {
        return false;
      }
    }
    if constexpr (!Is_Checked<To>::value && Is_Checked<Left>::value) {
      put(left, source.accumulator);
      const Result result =
        accumulate(operation, left.raw_value(), left, right, direction);
      if (!correct(left, result)) {
        return false;
      }
      put(left, source.left);
    }
  }
  if (same_entry(source.accumulator, source.right)) {
    if constexpr (std::is_same<To, Right>::value) {
      put(output, source.accumulator);
      const Result result =
        accumulate(operation, output, left, output, direction);
      if (!correct(output, result)) {
        return false;
      }
    }
    if constexpr (Is_Checked<To>::value && !Is_Checked<Right>::value) {
      put(output, source.accumulator);
      const Result result =
        accumulate(operation, output, left, output.raw_value(), direction);
      if (!correct(output, result)) {
        return false;
      }
    }
    if constexpr (!Is_Checked<To>::value && Is_Checked<Right>::value) {
      put(right, source.accumulator);
      const Result result =
        accumulate(operation, right.raw_value(), left, right, direction);
      if (!correct(right, result)) {
        return false;
      }
      put(right, source.right);
    }
  }
  if constexpr (std::is_same<To, Left>::value &&
                std::is_same<To, Right>::value) {
    if (same_entry(source.accumulator, source.left) &&
        same_entry(source.accumulator, source.right)) {
      put(output, source.accumulator);
      const Result result =
        accumulate(operation, output, output, output, direction);
      if (!correct(output, result)) {
        return false;
      }
    }
  }
  put(output, F(13));
  return preserved(left, source.left) && preserved(right, source.right) &&
         std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F, typename Function>
bool
both_forms(Function function) {
  return function.template operator()<F>() &&
         function.template
         operator()<Checked_Number<F, Check_Overflow_Policy<F>>>();
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F, typename Function>
bool
all_forms(Function function) {
  return both_forms<F>([&]<typename To>() {
    return both_forms<F>([&]<typename Left>() {
      return both_forms<F>([&]<typename Right>() {
        return function.template operator()<To, Left, Right>();
      });
    });
  });
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename F>
bool
finite_accumulations(unsigned operation) {
  const int hardware = std::fegetround();
  const F small = std::numeric_limits<F>::denorm_min();
  const F normal = std::numeric_limits<F>::min();
  const F maximum = std::numeric_limits<F>::max();
  const F neighbor = std::nextafter(F(1), F(2));
  std::vector<Triple<F>> sources{{F(1), F(1), F(1)},
                                 {F(-2), F(1), F(2)},
                                 {F(2), F(1), F(2)},
                                 {F(3), F(3), F(2)},
                                 {F(2), F(3), F(2)},
                                 {F(2), F(2), F(2)},
                                 {F(-3), F(-3), F(2)},
                                 {F(1), neighbor, neighbor},
                                 {F(-1), neighbor, neighbor},
                                 {small, F(.5), small},
                                 {F(0), F(.5), -small},
                                 {F(-0.0), F(.5), -small},
                                 {normal, F(.5), normal},
                                 {maximum / F(2), maximum / F(4), F(2)},
                                 {-maximum / F(2), maximum / F(4), F(2)}};
  for (F accumulator : {F(0), F(-0.0)}) {
    for (F left : {F(0), F(-0.0)}) {
      for (F right : {F(0), F(-0.0)}) {
        sources.push_back({accumulator, left, right});
      }
    }
  }
  const Rounding_Dir requests[] = {ROUND_DOWN,
                                   ROUND_UP,
                                   ROUND_IGNORE,
                                   ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION,
                                   ROUND_IGNORE | ROUND_STRICT_RELATION};
  for (const Triple<F>& source : sources) {
    for (Rounding_Dir direction : requests) {
      if (hardware != FE_UPWARD &&
          (!round_ignore(direction) || round_strict_relation(direction))) {
        continue;
      }
      if (!all_forms<F>([&]<typename To, typename Left, typename Right>() {
            return accumulation_forms<To, Left, Right>(source, operation,
                                                       direction);
          })) {
        std::cerr << "operation=" << operation
                  << " precision=" << std::numeric_limits<F>::digits
                  << " accumulator=" << source.accumulator
                  << " left=" << source.left << " right=" << source.right
                  << " direction=" << static_cast<unsigned>(direction)
                  << " hardware=" << hardware << '\n';
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename Function>
bool
all_formats(Function function) {
#if PPL_SUPPORTED_FLOAT
  if (!function.template operator()<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!function.template operator()<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!function.template operator()<long double>()) {
    return false;
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename Function>
bool
all_modes(Function function) {
  const Environment_Guard saved;
  if (!saved.valid()) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    if (!all_formats(function) || std::fegetround() != mode) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000521 Checks exact complete-expression and configured
    rounding oracles for native product addition and accumulator aliases.
    @verifies PPL-SPEC-000523 Checks conservative directions, statuses,
    signed zeros, subnormals and hardware preservation. */
bool
product_addition() {
  return all_modes([]<typename F>() {
    return finite_accumulations<F>(0);
  });
}

/*! @verifies PPL-SPEC-000522 Checks exact complete-expression and configured
    rounding oracles for native product subtraction and accumulator aliases.
    @verifies PPL-SPEC-000523 Checks conservative directions, statuses,
    signed zeros, subnormals and hardware preservation. */
bool
product_subtraction() {
  return all_modes([]<typename F>() {
    return finite_accumulations<F>(1);
  });
}

/*!
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
template <typename To, typename Left, typename Right, typename F>
bool
classified_overflow_accumulation(unsigned operation, bool negative,
                                 Rounding_Dir direction) {
  const F maximum = std::numeric_limits<F>::max();
  const F entry = negative ? -maximum : maximum;
  const F x = operation == 0 ? entry : -entry;
  const F y = F(2);
  const Triple<F> source{entry, x, y};
  const mpq_class exact(exact_expression(source, operation));
  if ((exact < 0 ? -exact : exact) <= exact_native(maximum)) {
    return false;
  }
  Left left;
  Right right;
  To output;
  put(left, x);
  put(right, y);
  put(output, entry);
  const bool information = inexact_information_available();
  const bool infinite =
    negative ? round_down(direction) : !round_down(direction);
  const Result relation = round_strict_relation(direction) && information
                            ? round_down(direction) ? V_GT
                              : round_up(direction) ? V_LT
                                                    : V_NE
                          : round_down(direction) ? V_GE
                          : round_up(direction)   ? V_LE
                                                  : V_LGE;
  const Result expected =
    relation |
    static_cast<Result>(
      infinite ? negative ? VC_MINUS_INFINITY : VC_PLUS_INFINITY : VC_NORMAL);
  const auto correct = [&](const auto& value, Result status) {
    const F actual = stored(value);
    return status == expected && result_representable(status) &&
           (infinite ? std::isinf(actual) && std::signbit(actual) == negative
                     : actual == entry);
  };
  if (!correct(output,
               accumulate(operation, output, left, right, direction)) ||
      !preserved(left, x) || !preserved(right, y)) {
    return false;
  }
  if constexpr (std::is_same<To, Left>::value) {
    if (operation == 0) {
      To alias;
      put(alias, entry);
      if (!correct(alias,
                   accumulate(operation, alias, alias, right, direction)) ||
          !preserved(right, y)) {
        return false;
      }
    }
  }
  put(output, F(7));
  return stored(output) == F(7);
}

/*! @verifies PPL-SPEC-000523 Checks accumulated finite-source overflows carry
    their actual infinity class for fused or permitted staged precision paths.
 */
bool
actual_classes_of_native_accumulation_range_results() {
  const Environment_Guard saved;
  if (!saved.valid() || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  return all_formats([]<typename F>() {
           return all_forms<F>([]<typename To, typename Left,
                                  typename Right>() {
             for (unsigned operation = 0; operation != 2; ++operation) {
               for (bool negative : {false, true}) {
                 for (Rounding_Dir direction :
                      {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                       ROUND_DOWN | ROUND_STRICT_RELATION,
                       ROUND_UP | ROUND_STRICT_RELATION,
                       ROUND_IGNORE | ROUND_STRICT_RELATION}) {
                   if (!classified_overflow_accumulation<To, Left, Right, F>(
                         operation, negative, direction)) {
                     return false;
                   }
                 }
               }
             }
             return true;
           });
         }) &&
         std::fegetround() == FE_UPWARD;
}

/*! @verifies PPL-SPEC-000523 Checks strict exactness requests only when all
    selected accumulation steps and the complete expression are exact and
   finite. */
bool
strict_no_rounding_native_accumulation_results() {
  const Environment_Guard saved;
  if (!saved.valid() || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  return all_formats([]<typename F>() {
           return all_forms<F>(
             []<typename To, typename Left, typename Right>() {
               Left left;
               Right right;
               To output;
               put(left, F(2));
               put(right, F(2));
               for (unsigned operation = 0; operation != 2; ++operation) {
                 put(output, F(3));
                 const mpq_class exact =
                   operation == 0 ? mpq_class(7) : mpq_class(-1);
                 if (accumulate(operation, output, left, right,
                                ROUND_NOT_NEEDED | ROUND_STRICT_RELATION) !=
                       V_EQ ||
                     exact_native(stored(output)) != exact ||
                     !preserved(left, F(2)) || !preserved(right, F(2))) {
                   return false;
                 }
               }
               return true;
             });
         }) &&
         std::fegetround() == FE_UPWARD;
}

/*! @verifies PPL-SPEC-000523 Checks complete-expression relations for
    inexact intermediate products at admitted upward hardware entry. */
bool
configured_accumulation_relations_at_upward_entry() {
  const Environment_Guard saved;
  if (!saved.valid() || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  return all_formats([]<typename F>() {
           const F neighbor = std::nextafter(F(1), F(2));
           const F step = neighbor - F(1);
           const F cancellation = -(step * step);
           for (unsigned operation = 0; operation != 2; ++operation) {
             const Triple<F> witness{cancellation, neighbor,
                                     operation == 0 ? neighbor : -neighbor};
             const Triple<F> exact{F(3), F(2), F(2)};
             for (Rounding_Dir direction :
                  {ROUND_DOWN | ROUND_STRICT_RELATION,
                   ROUND_UP | ROUND_STRICT_RELATION,
                   ROUND_IGNORE | ROUND_STRICT_RELATION}) {
               if (!all_forms<F>(
                     [&]<typename To, typename Left, typename Right>() {
                       return accumulation_forms<To, Left, Right>(
                                witness, operation, direction) &&
                              accumulation_forms<To, Left, Right>(
                                exact, operation, direction);
                     })) {
                 return false;
               }
             }
           }
           return true;
         }) &&
         std::fegetround() == FE_UPWARD;
}

#endif

/*!
  \brief Run the floatingaccumulationspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the floatingaccumulationspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
  @verifies PPL-SPEC-000523
*/
int
main() {
#if !PPL_SUPPORTED_FLOAT && !PPL_SUPPORTED_DOUBLE &&                         \
  !PPL_SUPPORTED_LONG_DOUBLE
  std::cout << "Native floating accumulation is not configured.\n";
  return 77;
#else
  fpu_initialize_control_functions();
  const Test tests[] = {
    {"configured_evaluation_model_regressions",
     configured_evaluation_model_regressions},
    {"product_addition", product_addition},
    {"product_subtraction", product_subtraction},

    {"actual_classes_of_native_accumulation_range_results",
     actual_classes_of_native_accumulation_range_results},
    {"strict_no_rounding_native_accumulation_results",
     strict_no_rounding_native_accumulation_results},
    {"configured_accumulation_relations_at_upward_entry",
     configured_accumulation_relations_at_upward_entry},
  };
  bool all_succeeded = true;
  for (const Test& test : tests) {
    bool succeeded = false;
    try {
      succeeded = test.function();
    } catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    } catch (...) {
      std::cerr << test.name << ": unexpected exception\n";
    }
    if (!succeeded) {
      std::cerr << test.name << ": failed\n";
      all_succeeded = false;
    }
  }
  return all_succeeded ? 0 : 1;
#endif
}

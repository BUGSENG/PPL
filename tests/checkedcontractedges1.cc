/* Test integer and parser contract boundaries.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <type_traits>
#include <limits>
#include <sstream>
#include <string>

namespace {

/*!
  \brief Check signed-to-unsigned conversion bounds and reusable
    destinations.
  \tparam Unsigned Scalar or control type selected for this verification
    family.
  \tparam Signed Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
template <typename Unsigned, typename Signed>
bool
positive_signed_to_unsigned_cells() {
  if constexpr (std::numeric_limits<Unsigned>::digits >=
                std::numeric_limits<Signed>::digits) {
    return true;
  } else {
    using Number = Checked_Number<Unsigned, Check_Overflow_Policy<Unsigned>>;
    const Signed maximum =
      static_cast<Signed>(std::numeric_limits<Unsigned>::max());
    const std::array<Signed, 5> values = {
      {Signed(0), Signed(1), maximum, static_cast<Signed>(maximum + 1),
       std::numeric_limits<Signed>::max()}};
    for (const Signed value : values) {
      const Signed saved = value;
      for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
        Number output;
        if (assign_r(output, Signed(17), ROUND_NOT_NEEDED) != V_EQ) {
          return false;
        }
        const Result status =
          assign_r(output, value, direction | ROUND_STRICT_RELATION);
        if (value <= maximum) {
          if (status != V_EQ ||
              output.raw_value() != static_cast<Unsigned>(value)) {
            return false;
          }
        } else if (direction == ROUND_DOWN) {
          // No larger finite destination value exists below this input.
          if (status != V_GT_SUP ||
              output.raw_value() != std::numeric_limits<Unsigned>::max()) {
            return false;
          }
        } else {
          // Native unsigned integers cannot represent the required +infinity.
          // The failed destination has no promised value; do not inspect it.
          if (status != (V_LT_PLUS_INFINITY | V_UNREPRESENTABLE)) {
            return false;
          }
        }
        if (value != saved ||
            assign_r(output, Signed(3), ROUND_NOT_NEEDED) != V_EQ ||
            output.raw_value() != Unsigned(3)) {
          return false;
        }
      }
    }
    return true;
  }
}

/*!
  \brief Check signed-to-unsigned conversion bounds and reusable
    destinations.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
positive_signed_to_smaller_unsigned_bounds_and_recovery() {
  return positive_signed_to_unsigned_cells<unsigned char, short>() &&
         positive_signed_to_unsigned_cells<unsigned char, int>() &&
         positive_signed_to_unsigned_cells<unsigned char, long long>() &&
         positive_signed_to_unsigned_cells<unsigned short, int>() &&
         positive_signed_to_unsigned_cells<unsigned short, long long>() &&
         positive_signed_to_unsigned_cells<unsigned int, long long>();
}

/*!
  \brief Check diagnosed zero-divisor remainders and finite recovery.
  \tparam T Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-001713
*/
template <typename T>
struct Checked_Zero_Divisor_Policy : Check_Overflow_Policy<T> {
  static constexpr bool check_div_zero = true;
};

/*!
  \brief Check diagnosed zero-divisor remainders and finite recovery.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
template <typename T>
bool
signed_zero_remainder_cells() {
  using Number = Checked_Number<T, Checked_Zero_Divisor_Policy<T>>;
  const std::array<T, 5> values = {{std::numeric_limits<T>::min(), T(-7),
                                    T(0), T(7),
                                    std::numeric_limits<T>::max()}};
  for (const T value : values) {
    Number source, zero, output;
    if (assign_r(source, value, ROUND_NOT_NEEDED) != V_EQ ||
        assign_r(zero, T(0), ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      const Result status = rem_assign_r(output, source, zero, direction);
      if ((status != V_MOD_ZERO &&
           status != (V_MOD_ZERO | V_UNREPRESENTABLE)) ||
          source.raw_value() != value || zero.raw_value() != T(0)) {
        return false;
      }
      // No NaN payload exists for this policy. Reuse the destination only
      // after a successful assignment, without inspecting its failed value.
      if (assign_r(output, T(3), ROUND_NOT_NEEDED) != V_EQ ||
          output.raw_value() != T(3)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check diagnosed zero-divisor remainders and finite recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
signed_checked_remainder_zero_causes_and_recovery() {
  return signed_zero_remainder_cells<signed char>() &&
         signed_zero_remainder_cells<short>() &&
         signed_zero_remainder_cells<int>() &&
         signed_zero_remainder_cells<long>() &&
         signed_zero_remainder_cells<long long>();
}

/*!
  \brief Extended rational carrier for numeric-input rejection controls.
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
*/
using Extended_Rational = Checked_Number<mpq_class, Extended_Number_Policy>;

/*!
  \brief Check numeric token grammar with literal radix values and rejection
    cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
*/
bool
radix36_all_digits_match_a_literal_polynomial() {
  // These two literal words have digits 0,1,...,35. Compute the mathematical
  // polynomial directly; never call the parser or its digit decoder here.
  const std::array<const char*, 2> words = {
    {"0123456789abcdefghijklmnopqrstuvwxyz",
     "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"}};
  mpz_class expected = 0;
  for (unsigned digit = 0; digit != 36; ++digit) {
    expected = expected * 36 + digit;
  }
  for (const char* word : words) {
    for (const int sign : {-1, 1}) {
      const std::string text =
        std::string(sign < 0 ? "-36^^" : "36^^") + word + ";tail";
      std::istringstream stream(text);
      Extended_Rational output;
      const Result status = input(output, stream, ROUND_UP);
      if (status != V_EQ || output.raw_value() != sign * expected ||
          stream.fail() || stream.peek() != ';') {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check numeric token grammar with literal radix values and rejection
    cases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
*/
bool
malformed_special_radix_and_exponent_prefixes_reject_then_recover() {
  const std::array<const char*, 10> malformed = {{"na?", "ix", "in?", "36^",
                                                  "0^^1", "1^^1", "1*", "1*x",
                                                  "36^^a*", "36^^a*x"}};
  Extended_Rational output;
  for (const char* text : malformed) {
    if (assign_r(output, mpq_class(17, 5), ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    std::istringstream stream(text);
    if (input(output, stream, ROUND_UP) != V_CVT_STR_UNK || !stream.fail()) {
      return false;
    }
    // Failed input need not preserve the destination. Clear and replace the
    // stream text, then observe only a fresh successful public conversion.
    stream.clear();
    stream.str("7/3;tail");
    if (input(output, stream, ROUND_DOWN) != V_EQ ||
        output.raw_value() != mpq_class(7, 3) || stream.fail() ||
        stream.peek() != ';') {
      return false;
    }
  }
  return true;
}

// Each value is initialized through checked assignment, including the
// policy's supported infinities and NaN. No raw sentinel is manufactured.
/*!
  @verifies PPL-SPEC-001660
*/
struct Arithmetic_Cell {
  int kind;
  int finite;
};

/*!
  @verifies PPL-SPEC-001660
*/
constexpr int FINITE_CELL = 0;
/*!
  @verifies PPL-SPEC-001660
*/
constexpr int MINUS_INFINITY_CELL = -1;
/*!
  @verifies PPL-SPEC-001660
*/
constexpr int PLUS_INFINITY_CELL = 1;
/*!
  @verifies PPL-SPEC-001660
*/
constexpr int NAN_CELL = 2;

/*!
  @verifies PPL-SPEC-001660
*/
const Arithmetic_Cell ARITHMETIC_CELLS[] = {
  {FINITE_CELL, -3},       {FINITE_CELL, -1}, {FINITE_CELL, 0},
  {FINITE_CELL, 2},        {FINITE_CELL, 5},  {MINUS_INFINITY_CELL, 0},
  {PLUS_INFINITY_CELL, 0}, {NAN_CELL, 0}};

/*!
  \brief Scalar carrier for the independent binary arithmetic matrix.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
*/
template <typename Raw, typename Policy = Debug_WRD_Extended_Number_Policy>
using Matrix_Number = Checked_Number<Raw, Policy>;

/*!
  @verifies PPL-SPEC-001660
*/
template <typename Raw, typename Policy>
bool
assign_cell(Matrix_Number<Raw, Policy>& value, Arithmetic_Cell cell) {
  Result result;
  if (cell.kind == FINITE_CELL) {
    return assign_r(value, Raw(cell.finite), ROUND_NOT_NEEDED) == V_EQ;
  }
  if (cell.kind == MINUS_INFINITY_CELL) {
    result = assign_r(value, MINUS_INFINITY, ROUND_IGNORE);
  } else if (cell.kind == PLUS_INFINITY_CELL) {
    result = assign_r(value, PLUS_INFINITY, ROUND_IGNORE);
  } else {
    result = assign_r(value, NOT_A_NUMBER, ROUND_IGNORE);
  }
  return result_class(result) == (cell.kind == NAN_CELL ? VC_NAN
                                  : cell.kind < 0       ? VC_MINUS_INFINITY
                                                        : VC_PLUS_INFINITY);
}

/*!
  @verifies PPL-SPEC-001660
*/
template <typename Raw>
mpq_class
exact_matrix_payload(const Raw& value) {
  if constexpr (std::is_same<Raw, mpq_class>::value) {
    return value;
  } else if constexpr (std::is_same<Raw, mpz_class>::value) {
    return mpq_class(value);
  } else if constexpr (std::is_integral<Raw>::value) {
    return mpq_class(static_cast<long>(value));
  } else {
    if (value == 0) {
      return 0;
    }
    const bool negative = value < 0;
    int exponent;
    Raw fraction = std::frexp(negative ? -value : value, &exponent);
    mpz_class bits = 0;
    const int digits = std::numeric_limits<Raw>::digits;
    for (int i = 0; i < digits; ++i) {
      bits <<= 1;
      fraction *= 2;
      if (fraction >= 1) {
        ++bits;
        fraction -= 1;
      }
    }
    mpq_class exact(negative ? -bits : bits);
    if (exponent >= digits) {
      exact.get_num() <<= static_cast<unsigned>(exponent - digits);
    } else {
      exact.get_den() <<= static_cast<unsigned>(digits - exponent);
    }
    exact.canonicalize();
    return exact;
  }
}

/*!
  @verifies PPL-SPEC-001660
*/
template <typename Raw, typename Policy>
bool
cell_is_preserved(const Matrix_Number<Raw, Policy>& value,
                  Arithmetic_Cell cell) {
  if (cell.kind == NAN_CELL) {
    return is_not_a_number(value);
  }
  if (cell.kind != FINITE_CELL) {
    return infinity_sign(value) == cell.kind;
  }
  return result_class(value.classify()) == VC_NORMAL &&
         exact_matrix_payload(value.raw_value()) == cell.finite;
}

/*!
  \brief Compute the independent finite and extended binary-operation oracle.
  \param cell Independent finite or special value-class description.
  \return Independent sign, classification or size selected by this reference
    model.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
*/
int
cell_sign(Arithmetic_Cell cell) {
  return cell.kind == FINITE_CELL ? (cell.finite > 0   ? 1
                                     : cell.finite < 0 ? -1
                                                       : 0)
                                  : cell.kind;
}

/*!
  @verifies PPL-SPEC-001660
*/
struct Arithmetic_Model {
  int kind;
  mpq_class finite;
  Result cause;
};

/*!
  \brief Compute the independent finite and extended binary-operation oracle.
  \param operation Operation index selected by the independent model.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \return Independent expected value class, exact value and diagnostic cause.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
*/
Arithmetic_Model
binary_arithmetic_model(unsigned operation, Arithmetic_Cell x,
                        Arithmetic_Cell y) {
  // NaN need not have the same diagnostic priority as another undefined
  // operand. Its mathematical result is unordered in every backend.
  if (x.kind == NAN_CELL || y.kind == NAN_CELL) {
    return {NAN_CELL, 0, V_EQ};
  }
  const bool xi = x.kind != FINITE_CELL, yi = y.kind != FINITE_CELL;
  const int xs = cell_sign(x), ys = cell_sign(y);
  if (operation == 0 || operation == 1) {
    const int signed_y = operation == 1 ? -ys : ys;
    if (xi && yi && xs != signed_y) {
      return {NAN_CELL, 0, operation == 0 ? V_INF_ADD_INF : V_INF_SUB_INF};
    }
    if (xi || yi) {
      return {xi ? xs : signed_y, 0, V_EQ};
    }
    return {FINITE_CELL,
            operation == 0 ? mpq_class(x.finite + y.finite)
                           : mpq_class(x.finite - y.finite),
            V_EQ};
  }
  if (operation == 2) {
    if ((xi && ys == 0) || (yi && xs == 0)) {
      return {NAN_CELL, 0, V_INF_MUL_ZERO};
    }
    if (xi || yi) {
      return {xs * ys, 0, V_EQ};
    }
    return {FINITE_CELL, mpq_class(x.finite * y.finite), V_EQ};
  }
  if (operation == 5) {
    if (xi) {
      return {NAN_CELL, 0, V_INF_MOD};
    }
    if (ys == 0) {
      return {NAN_CELL, 0, V_MOD_ZERO};
    }
    if (yi) {
      return {FINITE_CELL, mpq_class(x.finite), V_EQ};
    }
  } else {
    if (xi && yi) {
      return {NAN_CELL, 0, V_INF_DIV_INF};
    }
    if (ys == 0) {
      return {NAN_CELL, 0, V_DIV_ZERO};
    }
    if (xi) {
      return {xs * ys, 0, V_EQ};
    }
    if (yi) {
      return {FINITE_CELL, 0, V_EQ};
    }
  }
  mpq_class quotient(x.finite);
  quotient /= y.finite;
  if (operation == 3) {
    return {FINITE_CELL, quotient, V_EQ};
  }
  mpz_class truncated;
  mpz_tdiv_q(truncated.get_mpz_t(), quotient.get_num_mpz_t(),
             quotient.get_den_mpz_t());
  return {FINITE_CELL,
          operation == 4 ? mpq_class(truncated)
                         : mpq_class(x.finite - truncated * y.finite),
          V_EQ};
}

/*!
  \brief Compute the independent finite and extended binary-operation oracle.
  \tparam Number Scalar or control type selected for this verification
    family.
  \param operation Operation index selected by the independent model.
  \param output Observed destination value or output carrier.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \param direction Rounding request passed to the numerical operation.
  \return Numerical result from the selected operation under test.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
*/
template <typename Number>
Result
apply_binary_arithmetic(unsigned operation, Number& output, const Number& x,
                        const Number& y, Rounding_Dir direction) {
  switch (operation) {
  case 0:
    return add_assign_r(output, x, y, direction);
  case 1:
    return sub_assign_r(output, x, y, direction);
  case 2:
    return mul_assign_r(output, x, y, direction);
  case 3:
    return div_assign_r(output, x, y, direction);
  case 4:
    return idiv_assign_r(output, x, y, direction);
  default:
    return rem_assign_r(output, x, y, direction);
  }
}

/*!
  @verifies PPL-SPEC-001660
*/
template <typename Raw, typename Policy>
bool
arithmetic_result_matches(const Matrix_Number<Raw, Policy>& output,
                          Result status, const Arithmetic_Model& model,
                          Rounding_Dir direction) {
  if (model.kind == NAN_CELL) {
    // No numerical payload is read after an unsuccessful operation.
    return result_class(status) == VC_NAN &&
           (model.cause == V_EQ || status == model.cause ||
            status == (model.cause | V_UNREPRESENTABLE));
  }
  if (!result_representable(status)) {
    return false;
  }
  if (model.kind != FINITE_CELL) {
    return infinity_sign(output) == model.kind &&
           (result_relation(status) & VR_EQ) != 0;
  }
  if (result_class(output.classify()) != VC_NORMAL) {
    return false;
  }
  const mpq_class actual = exact_matrix_payload(output.raw_value());
  const Result_Relation required = actual == model.finite  ? VR_EQ
                                   : actual < model.finite ? VR_GT
                                                           : VR_LT;
  if ((result_relation(status) & required) == 0 ||
      (round_down(direction) && actual > model.finite) ||
      (round_up(direction) && actual < model.finite)) {
    return false;
  }
  if (std::numeric_limits<Raw>::is_integer) {
    return actual > model.finite - 1 && actual < model.finite + 1;
  }
  if constexpr (std::is_floating_point<Raw>::value) {
    // Every exact finite result has magnitude below32. One lattice unit at
    // that magnitude bounds the rounding error, independently of nextafter.
    mpq_class unit(1);
    unit.get_den() <<= std::numeric_limits<Raw>::digits - 5;
    const mpq_class error =
      actual >= model.finite ? actual - model.finite : model.finite - actual;
    return error <= unit;
  }
  return actual == model.finite;
}

/*!
  \brief Compare scalar binary operations with the independent class/value
    model.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \param operation Operation index selected by the independent model.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
*/
template <typename Raw, typename Policy>
bool
checked_binary_matrix(unsigned operation) {
  using Number = Matrix_Number<Raw, Policy>;
  for (const Arithmetic_Cell x_cell : ARITHMETIC_CELLS) {
    for (const Arithmetic_Cell y_cell : ARITHMETIC_CELLS) {
      const Arithmetic_Model model =
        binary_arithmetic_model(operation, x_cell, y_cell);
      // Respect unchecked operand preconditions even when a NaN could
      // otherwise take diagnostic priority in a particular backend.
      if (!Policy::check_div_zero && operation >= 3 &&
          y_cell.kind == FINITE_CELL && y_cell.finite == 0) {
        continue;
      }
      if (!Policy::check_inf_mod && operation == 5 &&
          (x_cell.kind == MINUS_INFINITY_CELL ||
           x_cell.kind == PLUS_INFINITY_CELL)) {
        continue;
      }
      if ((model.cause == V_INF_ADD_INF && !Policy::check_inf_add_inf) ||
          (model.cause == V_INF_SUB_INF && !Policy::check_inf_sub_inf) ||
          (model.cause == V_INF_MUL_ZERO && !Policy::check_inf_mul_zero) ||
          (model.cause == V_INF_DIV_INF && !Policy::check_inf_div_inf) ||
          (model.cause == V_DIV_ZERO && !Policy::check_div_zero) ||
          (model.cause == V_INF_MOD && !Policy::check_inf_mod) ||
          (model.cause == V_MOD_ZERO && !Policy::check_div_zero)) {
        continue;
      }
      for (const Rounding_Dir direction :
           {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
            ROUND_DOWN | ROUND_STRICT_RELATION,
            ROUND_UP | ROUND_STRICT_RELATION}) {
        for (unsigned alias : {0U, 1U, 2U}) {
          Number x, y, separate;
          if (!assign_cell(x, x_cell) || !assign_cell(y, y_cell) ||
              assign_r(separate, Raw(17), ROUND_NOT_NEEDED) != V_EQ) {
            return false;
          }
          Number& output = alias == 1 ? x : alias == 2 ? y : separate;
          const Result status =
            apply_binary_arithmetic(operation, output, x, y, direction);
          const bool good =
            arithmetic_result_matches(output, status, model, direction) &&
            (alias == 1 || cell_is_preserved(x, x_cell)) &&
            (alias == 2 || cell_is_preserved(y, y_cell));
          if (!good) {
            nout << "checked matrix: op=" << operation
                 << ", bytes=" << sizeof(Raw)
                 << ", integer=" << std::numeric_limits<Raw>::is_integer
                 << ", x=(" << x_cell.kind << ',' << x_cell.finite << "), y=("
                 << y_cell.kind << ',' << y_cell.finite
                 << "), dir=" << direction << ", alias=" << alias
                 << ", status=" << status << ", model=" << model.kind << ','
                 << model.finite << ',' << model.cause << '\n';
            return false;
          }
          // Reuse a failed output only after successful fresh assignment.
          if (assign_r(output, Raw(7), ROUND_NOT_NEEDED) != V_EQ ||
              !cell_is_preserved(output, {FINITE_CELL, 7})) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Compare scalar binary operations with the independent class/value
    model.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \param operation Operation index selected by the independent model.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
*/
template <typename Policy>
bool
supported_binary_policy_matrix(unsigned operation) {
  bool good = checked_binary_matrix<signed char, Policy>(operation) &&
              checked_binary_matrix<int, Policy>(operation) &&
              checked_binary_matrix<mpz_class, Policy>(operation) &&
              checked_binary_matrix<mpq_class, Policy>(operation);
#if PPL_SUPPORTED_FLOAT
  good = checked_binary_matrix<float, Policy>(operation) && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = checked_binary_matrix<double, Policy>(operation) && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good = checked_binary_matrix<long double, Policy>(operation) && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Compare scalar binary operations with the independent class/value
    model.
  \param operation Operation index selected by the independent model.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
*/
bool
supported_binary_matrix(unsigned operation) {
  // Preserve the complete floating environment, including exception flags.
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  const bool good =
    supported_binary_policy_matrix<Debug_WRD_Extended_Number_Policy>(
      operation) &&
    supported_binary_policy_matrix<Extended_Number_Policy>(operation);
  return std::fesetenv(&saved) == 0 && good;
}

/*!
  \brief Check finite and extended addition or subtraction policy matrices.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000831
*/
bool
checked_addition_finite_and_special_policy_matrix() {
  return supported_binary_matrix(0);
}

/*!
  \brief Check finite and extended addition or subtraction policy matrices.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000831
*/
bool
checked_subtraction_finite_and_special_policy_matrix() {
  return supported_binary_matrix(1);
}

/*!
  \brief Check finite and extended multiplication policy matrices.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000831
*/
bool
checked_multiplication_finite_and_special_policy_matrix() {
  return supported_binary_matrix(2);
}

/*!
  \brief Check finite and extended directed division policy matrices.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000093
  @verifies PPL-SPEC-000832
*/
bool
checked_division_finite_and_special_policy_matrix() {
  return supported_binary_matrix(3);
}

/*!
  \brief Check truncated quotient values and nonfinite division causes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000506
*/
bool
checked_integral_quotient_finite_and_special_policy_matrix() {
  return supported_binary_matrix(4);
}

/*!
  \brief Check finite remainders and enabled nonfinite modulus faults.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
  @verifies PPL-SPEC-000095
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-001654
*/
bool
checked_remainder_finite_and_special_policy_matrix() {
  return supported_binary_matrix(5);
}

// Infinity extends the magnitude divisibility lattice by a greatest element:
// gcd(infinity,a)=abs(a), lcm(infinity,a)=infinity, including a=0. These
// existing conventions do not extend a finite Bezout identity to infinity.
/*!
  @verifies PPL-SPEC-001660
*/
Arithmetic_Model
number_theory_model(bool least_multiple, Arithmetic_Cell x,
                    Arithmetic_Cell y) {
  if (x.kind == NAN_CELL || y.kind == NAN_CELL) {
    return {NAN_CELL, 0, V_NAN};
  }
  const bool xi = x.kind != FINITE_CELL, yi = y.kind != FINITE_CELL;
  if (xi || yi) {
    if (least_multiple || (xi && yi)) {
      return {PLUS_INFINITY_CELL, 0, V_EQ};
    }
    const int finite = xi ? y.finite : x.finite;
    return {FINITE_CELL, mpq_class(finite < 0 ? -finite : finite), V_EQ};
  }
  const int a = x.finite < 0 ? -x.finite : x.finite;
  const int b = y.finite < 0 ? -y.finite : y.finite;
  int gcd = a, remainder = b;
  while (remainder != 0) {
    const int next = gcd % remainder;
    gcd = remainder;
    remainder = next;
  }
  return {
    FINITE_CELL,
    mpq_class(least_multiple ? (a == 0 || b == 0 ? 0 : a / gcd * b) : gcd),
    V_EQ};
}

/*!
  @verifies PPL-SPEC-001660
*/
template <typename Raw, typename Policy>
bool
checked_number_theory_matrix(bool least_multiple) {
  using Number = Matrix_Number<Raw, Policy>;
  for (const Arithmetic_Cell x_cell : ARITHMETIC_CELLS) {
    for (const Arithmetic_Cell y_cell : ARITHMETIC_CELLS) {
      const Arithmetic_Model model =
        number_theory_model(least_multiple, x_cell, y_cell);
      for (const Rounding_Dir direction :
           {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
            ROUND_DOWN | ROUND_STRICT_RELATION,
            ROUND_UP | ROUND_STRICT_RELATION}) {
        for (unsigned alias : {0U, 1U, 2U}) {
          Number x, y, separate;
          if (!assign_cell(x, x_cell) || !assign_cell(y, y_cell) ||
              assign_r(separate, Raw(17), ROUND_NOT_NEEDED) != V_EQ) {
            return false;
          }
          Number& output = alias == 1 ? x : alias == 2 ? y : separate;
          const Result status = least_multiple
                                  ? lcm_assign_r(output, x, y, direction)
                                  : gcd_assign_r(output, x, y, direction);
          const bool good =
            arithmetic_result_matches(output, status, model, direction) &&
            (alias == 1 || cell_is_preserved(x, x_cell)) &&
            (alias == 2 || cell_is_preserved(y, y_cell));
          if (!good) {
            nout << "number theory matrix: lcm=" << least_multiple
                 << ", bytes=" << sizeof(Raw) << ", x=(" << x_cell.kind << ','
                 << x_cell.finite << "), y=(" << y_cell.kind << ','
                 << y_cell.finite << "), dir=" << direction
                 << ", alias=" << alias << ", status=" << status << '\n';
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001660
*/
template <typename Policy>
bool
supported_number_theory_matrix(bool least_multiple) {
  bool good =
    checked_number_theory_matrix<signed char, Policy>(least_multiple) &&
    checked_number_theory_matrix<int, Policy>(least_multiple) &&
    checked_number_theory_matrix<mpz_class, Policy>(least_multiple);
#if PPL_SUPPORTED_FLOAT
  good = checked_number_theory_matrix<float, Policy>(least_multiple) && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = checked_number_theory_matrix<double, Policy>(least_multiple) && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good =
    checked_number_theory_matrix<long double, Policy>(least_multiple) && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*! @verifies PPL-SPEC-001660 Checks gcd specials and output aliases. */
bool
checked_gcd_finite_and_infinite_operand_matrix() {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  const bool good =
    supported_number_theory_matrix<Debug_WRD_Extended_Number_Policy>(false) &&
    supported_number_theory_matrix<Extended_Number_Policy>(false);
  return std::fesetenv(&saved) == 0 && good;
}

/*! @verifies PPL-SPEC-001660 Checks lcm specials and output aliases. */
bool
checked_lcm_finite_and_infinite_operand_matrix() {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  const bool good =
    supported_number_theory_matrix<Debug_WRD_Extended_Number_Policy>(true) &&
    supported_number_theory_matrix<Extended_Number_Policy>(true);
  return std::fesetenv(&saved) == 0 && good;
}

/*!
  \brief Compare scalar ordering with an independent extended-value oracle.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \return Reference value or control result for the selected verification
    case.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
  @verifies PPL-SPEC-000920
*/
Result_Relation
comparison_model(Arithmetic_Cell x, Arithmetic_Cell y) {
  if (x.kind == NAN_CELL || y.kind == NAN_CELL) {
    return VR_EMPTY;
  }
  if (x.kind == y.kind) {
    return x.kind != FINITE_CELL || x.finite == y.finite ? VR_EQ
           : x.finite < y.finite                         ? VR_LT
                                                         : VR_GT;
  }
  if (x.kind == MINUS_INFINITY_CELL || y.kind == PLUS_INFINITY_CELL) {
    return VR_LT;
  }
  if (x.kind == PLUS_INFINITY_CELL || y.kind == MINUS_INFINITY_CELL) {
    return VR_GT;
  }
  return x.finite < y.finite ? VR_LT : VR_GT;
}

/*!
  \brief Compare scalar ordering with an independent extended-value oracle.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
  @verifies PPL-SPEC-000920
*/
template <typename Raw, typename Policy>
bool
checked_comparison_matrix() {
  for (const Arithmetic_Cell x_cell : ARITHMETIC_CELLS) {
    for (const Arithmetic_Cell y_cell : ARITHMETIC_CELLS) {
      Matrix_Number<Raw, Policy> x, y;
      if (!assign_cell(x, x_cell) || !assign_cell(y, y_cell)) {
        return false;
      }
      const Result_Relation expected = comparison_model(x_cell, y_cell);
      // This declared relation-descriptor API represents unordered precisely;
      // do not impose an exception type on public cmp(), which returns int.
      const Result_Relation actual =
        Checked::cmp_ext<Policy, Policy>(x.raw_value(), y.raw_value());
      if (actual != expected || equal(x, y) != (expected == VR_EQ) ||
          not_equal(x, y) != (expected != VR_EQ) ||
          less_than(x, y) != (expected == VR_LT) ||
          less_or_equal(x, y) != (expected == VR_LT || expected == VR_EQ) ||
          greater_than(x, y) != (expected == VR_GT) ||
          greater_or_equal(x, y) !=
            (expected == VR_GT || expected == VR_EQ) ||
          !cell_is_preserved(x, x_cell) || !cell_is_preserved(y, y_cell)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Compare scalar ordering with an independent extended-value oracle.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
  @verifies PPL-SPEC-000920
*/
template <typename Policy>
bool
supported_comparison_matrix() {
  bool good = checked_comparison_matrix<signed char, Policy>() &&
              checked_comparison_matrix<int, Policy>() &&
              checked_comparison_matrix<mpz_class, Policy>() &&
              checked_comparison_matrix<mpq_class, Policy>();
#if PPL_SUPPORTED_FLOAT
  good = checked_comparison_matrix<float, Policy>() && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = checked_comparison_matrix<double, Policy>() && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good = checked_comparison_matrix<long double, Policy>() && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Compare scalar ordering with an independent extended-value oracle.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
  @verifies PPL-SPEC-000920
*/
bool
checked_ordering_and_unordered_special_value_matrix() {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  const bool good =
    supported_comparison_matrix<Debug_WRD_Extended_Number_Policy>() &&
    supported_comparison_matrix<Extended_Number_Policy>();
  return std::fesetenv(&saved) == 0 && good;
}

/*!
  \brief Check accumulated products against independent finite and extended
    models.
  \param subtract Select subtraction rather than addition.
  \param accumulator Accumulator entry value in the independent product
    model.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \return Independent expected value class, exact value and diagnostic cause.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
*/
Arithmetic_Model
accumulated_product_model(bool subtract, Arithmetic_Cell accumulator,
                          Arithmetic_Cell x, Arithmetic_Cell y) {
  if (accumulator.kind == NAN_CELL || x.kind == NAN_CELL ||
      y.kind == NAN_CELL) {
    return {NAN_CELL, 0, V_EQ};
  }
  const Arithmetic_Model product = binary_arithmetic_model(2, x, y);
  if (product.kind == NAN_CELL) {
    return product;
  }
  const Arithmetic_Cell product_cell = {
    product.kind, product.kind == FINITE_CELL ? x.finite * y.finite : 0};
  return binary_arithmetic_model(subtract ? 1 : 0, accumulator, product_cell);
}

/*!
  \brief Check accumulated products against independent finite and extended
    models.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \return Whether the stored value matches the independent arithmetic cell.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
*/
bool
same_arithmetic_cell(Arithmetic_Cell x, Arithmetic_Cell y) {
  return x.kind == y.kind && (x.kind != FINITE_CELL || x.finite == y.finite);
}

/*!
  \brief Check accumulated products against independent finite and extended
    models.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \param subtract Select subtraction rather than addition.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
*/
template <typename Raw, typename Policy>
bool
checked_accumulated_product_matrix(bool subtract) {
  using Number = Matrix_Number<Raw, Policy>;
  for (const Arithmetic_Cell a_cell : ARITHMETIC_CELLS) {
    for (const Arithmetic_Cell x_cell : ARITHMETIC_CELLS) {
      for (const Arithmetic_Cell y_cell : ARITHMETIC_CELLS) {
        // These preconditions apply even if another operand is NaN.
        const bool infinity_times_zero =
          ((x_cell.kind == MINUS_INFINITY_CELL ||
            x_cell.kind == PLUS_INFINITY_CELL) &&
           y_cell.kind == FINITE_CELL && y_cell.finite == 0) ||
          ((y_cell.kind == MINUS_INFINITY_CELL ||
            y_cell.kind == PLUS_INFINITY_CELL) &&
           x_cell.kind == FINITE_CELL && x_cell.finite == 0);
        if (!Policy::check_inf_mul_zero && infinity_times_zero) {
          continue;
        }
        const Arithmetic_Model model =
          accumulated_product_model(subtract, a_cell, x_cell, y_cell);
        if ((model.cause == V_INF_ADD_INF && !Policy::check_inf_add_inf) ||
            (model.cause == V_INF_SUB_INF && !Policy::check_inf_sub_inf)) {
          continue;
        }
        for (const Rounding_Dir direction :
             {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
              ROUND_DOWN | ROUND_STRICT_RELATION,
              ROUND_UP | ROUND_STRICT_RELATION}) {
          for (const unsigned alias : {0U, 1U, 2U, 3U}) {
            // A single object cannot have two distinct initial values. Test
            // every triple separately, and only the mathematically matching
            // accumulator/input histories for each supported alias pattern.
            if ((alias == 1 && !same_arithmetic_cell(a_cell, x_cell)) ||
                (alias == 2 && !same_arithmetic_cell(a_cell, y_cell)) ||
                (alias == 3 && (!same_arithmetic_cell(a_cell, x_cell) ||
                                !same_arithmetic_cell(a_cell, y_cell)))) {
              continue;
            }
            Number x, y, separate;
            if (!assign_cell(x, x_cell) || !assign_cell(y, y_cell) ||
                !assign_cell(separate, a_cell)) {
              return false;
            }
            Number& output = alias == 1 || alias == 3 ? x
                             : alias == 2             ? y
                                                      : separate;
            const Number& right = alias == 3 ? x : y;
            const Result status =
              subtract ? sub_mul_assign_r(output, x, right, direction)
                       : add_mul_assign_r(output, x, right, direction);
            const bool good =
              arithmetic_result_matches(output, status, model, direction) &&
              (alias == 1 || alias == 3 || cell_is_preserved(x, x_cell)) &&
              (alias == 2 || cell_is_preserved(y, y_cell));
            if (!good) {
              nout << "accumulated product: subtract=" << subtract
                   << ", bytes=" << sizeof(Raw)
                   << ", integer=" << std::numeric_limits<Raw>::is_integer
                   << ", a=(" << a_cell.kind << ',' << a_cell.finite
                   << "), x=(" << x_cell.kind << ',' << x_cell.finite
                   << "), y=(" << y_cell.kind << ',' << y_cell.finite
                   << "), dir=" << direction << ", alias=" << alias
                   << ", status=" << status << ", model=" << model.kind << ','
                   << model.finite << ',' << model.cause << '\n';
              return false;
            }
            if (assign_r(output, Raw(7), ROUND_NOT_NEEDED) != V_EQ ||
                !cell_is_preserved(output, {FINITE_CELL, 7})) {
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
  \brief Check accumulated products against independent finite and extended
    models.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \param subtract Select subtraction rather than addition.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
*/
template <typename Policy>
bool
supported_accumulated_product_matrix(bool subtract) {
  bool good =
    checked_accumulated_product_matrix<signed char, Policy>(subtract) &&
    checked_accumulated_product_matrix<int, Policy>(subtract) &&
    checked_accumulated_product_matrix<mpz_class, Policy>(subtract) &&
    checked_accumulated_product_matrix<mpq_class, Policy>(subtract);
#if PPL_SUPPORTED_FLOAT
  good = checked_accumulated_product_matrix<float, Policy>(subtract) && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = checked_accumulated_product_matrix<double, Policy>(subtract) && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good =
    checked_accumulated_product_matrix<long double, Policy>(subtract) && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Check accumulated products against independent finite and extended
    models.
  \param subtract Select subtraction rather than addition.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
*/
bool
checked_accumulated_product_policy_matrix(bool subtract) {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  const bool good =
    supported_accumulated_product_matrix<Debug_WRD_Extended_Number_Policy>(
      subtract) &&
    supported_accumulated_product_matrix<Extended_Number_Policy>(subtract);
  return std::fesetenv(&saved) == 0 && good;
}

/*!
  \brief Check each accumulated-product policy and operand position.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
*/
bool
checked_add_multiply_accumulator_and_operand_policy_matrix() {
  return checked_accumulated_product_policy_matrix(false);
}

/*!
  \brief Check each accumulated-product policy and operand position.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
*/
bool
checked_subtract_multiply_accumulator_and_operand_policy_matrix() {
  return checked_accumulated_product_policy_matrix(true);
}

/*!
  \brief Exercise the mixed operand policies separately from the same-policy
    matrix. The destination policy controls checking; input policies describe
    their existing representations. Reuse the independent exact arithmetic
    model.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Left_Policy Scalar or control type selected for this verification
    family.
  \tparam Right_Policy Scalar or control type selected for this verification
    family.
  \param subtract Select subtraction rather than addition.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
*/
template <typename Raw, typename Left_Policy, typename Right_Policy>
bool
checked_accumulated_policy_matrix(bool subtract) {
  using Output = Matrix_Number<Raw, Debug_WRD_Extended_Number_Policy>;
  for (const Arithmetic_Cell z_cell : ARITHMETIC_CELLS) {
    for (const Arithmetic_Cell x_cell : ARITHMETIC_CELLS) {
      for (const Arithmetic_Cell y_cell : ARITHMETIC_CELLS) {
        const Arithmetic_Model model =
          accumulated_product_model(subtract, z_cell, x_cell, y_cell);
        for (const Rounding_Dir direction :
             {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
              ROUND_DOWN | ROUND_STRICT_RELATION,
              ROUND_UP | ROUND_STRICT_RELATION}) {
          Output output;
          Matrix_Number<Raw, Left_Policy> x;
          Matrix_Number<Raw, Right_Policy> y;
          if (!assign_cell(output, z_cell) || !assign_cell(x, x_cell) ||
              !assign_cell(y, y_cell)) {
            return false;
          }
          const Result status = subtract
                                  ? sub_mul_assign_r(output, x, y, direction)
                                  : add_mul_assign_r(output, x, y, direction);
          if (!arithmetic_result_matches(output, status, model, direction) ||
              !cell_is_preserved(x, x_cell) ||
              !cell_is_preserved(y, y_cell)) {
            nout << "accumulated matrix: subtract=" << subtract
                 << ", bytes=" << sizeof(Raw) << ", z=(" << z_cell.kind << ','
                 << z_cell.finite << "), x=(" << x_cell.kind << ','
                 << x_cell.finite << "), y=(" << y_cell.kind << ','
                 << y_cell.finite << "), dir=" << direction
                 << ", result=" << status << ", expected=" << model.kind
                 << ',' << model.finite << ',' << model.cause << '\n';
            return false;
          }
          if (assign_r(output, Raw(7), ROUND_NOT_NEEDED) != V_EQ ||
              !cell_is_preserved(output, {FINITE_CELL, 7})) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check cross-policy accumulated products and unchanged source values.
  \tparam Raw Scalar or control type selected for this verification family.
  \param subtract Select subtraction rather than addition.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
*/
template <typename Raw>
bool
checked_accumulated_raw_matrix(bool subtract) {
  // Both are shipped policies. The checked destination diagnoses every
  // undefined extended operation; no unchecked source operation is invoked.
  return checked_accumulated_policy_matrix<Raw, Extended_Number_Policy,
                                           Debug_WRD_Extended_Number_Policy>(
           subtract) &&
         checked_accumulated_policy_matrix<
           Raw, Debug_WRD_Extended_Number_Policy, Extended_Number_Policy>(
           subtract);
}

/*!
  \brief Check cross-policy accumulated products and unchanged source values.
  \param subtract Select subtraction rather than addition.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
*/
bool
supported_accumulated_policy_matrix(bool subtract) {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  bool good = checked_accumulated_raw_matrix<signed char>(subtract) &&
              checked_accumulated_raw_matrix<int>(subtract) &&
              checked_accumulated_raw_matrix<mpz_class>(subtract);
  // Rational NaN representation/return status is a separate held question.
  // Do not use a payload after an unrepresentable NaN assignment.
#if PPL_SUPPORTED_FLOAT
  good = checked_accumulated_raw_matrix<float>(subtract) && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = checked_accumulated_raw_matrix<double>(subtract) && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good = checked_accumulated_raw_matrix<long double>(subtract) && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return std::fesetenv(&saved) == 0 && good;
}

/*!
  \brief Check cross-policy accumulated products and unchanged source values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
*/
bool
checked_add_multiply_cross_policy_three_operand_matrix() {
  return supported_accumulated_policy_matrix(false);
}

/*!
  \brief Check cross-policy accumulated products and unchanged source values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001714
  @verifies PPL-SPEC-000097
  @verifies PPL-SPEC-000512
  @verifies PPL-SPEC-000521
  @verifies PPL-SPEC-000522
*/
bool
checked_subtract_multiply_cross_policy_three_operand_matrix() {
  return supported_accumulated_policy_matrix(true);
}

/*!
  \brief Check heterogeneous scalar ordering without narrowing away its
    value.
  \tparam Left_Raw Scalar or control type selected for this verification
    family.
  \tparam Right_Raw Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
  @verifies PPL-SPEC-000920
*/
template <typename Left_Raw, typename Right_Raw>
bool
heterogeneous_comparison_cells() {
  using Left_Policy = Debug_WRD_Extended_Number_Policy;
  using Right_Policy = Extended_Number_Policy;
  for (const Arithmetic_Cell x_cell : ARITHMETIC_CELLS) {
    if (std::is_same<Left_Raw, mpq_class>::value && x_cell.kind == NAN_CELL) {
      continue;
    }
    for (const Arithmetic_Cell y_cell : ARITHMETIC_CELLS) {
      if (std::is_same<Right_Raw, mpq_class>::value &&
          y_cell.kind == NAN_CELL) {
        continue;
      }
      Matrix_Number<Left_Raw, Left_Policy> x;
      Matrix_Number<Right_Raw, Right_Policy> y;
      if (!assign_cell(x, x_cell) || !assign_cell(y, y_cell)) {
        return false;
      }
      const Result_Relation expected = comparison_model(x_cell, y_cell);
      const Result_Relation actual =
        Checked::cmp_ext<Left_Policy, Right_Policy>(x.raw_value(),
                                                    y.raw_value());
      if (actual != expected || equal(x, y) != (expected == VR_EQ) ||
          not_equal(x, y) != (expected != VR_EQ) ||
          less_than(x, y) != (expected == VR_LT) ||
          less_or_equal(x, y) != (expected == VR_LT || expected == VR_EQ) ||
          greater_than(x, y) != (expected == VR_GT) ||
          greater_or_equal(x, y) !=
            (expected == VR_GT || expected == VR_EQ) ||
          !cell_is_preserved(x, x_cell) || !cell_is_preserved(y, y_cell)) {
        nout << "heterogeneous comparison: bytes=" << sizeof(Left_Raw) << ','
             << sizeof(Right_Raw) << ", x=(" << x_cell.kind << ','
             << x_cell.finite << "), y=(" << y_cell.kind << ','
             << y_cell.finite << "), expected=" << expected
             << ", computed=" << actual << '\n';
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check heterogeneous scalar ordering without narrowing away its
    value.
  \tparam Left Scalar or control type selected for this verification family.
  \tparam Right Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
  @verifies PPL-SPEC-000920
*/
template <typename Left, typename Right>
bool
heterogeneous_comparison_pair() {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  const bool good = heterogeneous_comparison_cells<Left, Right>() &&
                    heterogeneous_comparison_cells<Right, Left>();
  return std::fesetenv(&saved) == 0 && good;
}

/*!
  \brief Check heterogeneous scalar ordering without narrowing away its
    value.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
  @verifies PPL-SPEC-000920
*/
bool
checked_mixed_integer_widths_compare_finite_and_special_values() {
  return heterogeneous_comparison_pair<signed char, long long>();
}

/*!
  \brief Check heterogeneous scalar ordering without narrowing away its
    value.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
  @verifies PPL-SPEC-000920
*/
bool
checked_gmp_and_native_integers_compare_finite_and_special_values() {
  return heterogeneous_comparison_pair<mpz_class, int>();
}

/*!
  \brief Check heterogeneous scalar ordering without narrowing away its
    value.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
  @verifies PPL-SPEC-000920
*/
bool
checked_rational_and_native_integers_compare_finite_and_special_values() {
  return heterogeneous_comparison_pair<mpq_class, int>();
}

/*!
  \brief Check heterogeneous scalar ordering without narrowing away its
    value.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
  @verifies PPL-SPEC-000920
*/
bool
checked_native_precisions_compare_finite_and_special_values() {
  bool good = true;
#if PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE
  good = heterogeneous_comparison_pair<float, double>() && good;
#endif // PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_DOUBLE && PPL_SUPPORTED_LONG_DOUBLE
  good = heterogeneous_comparison_pair<double, long double>() && good;
#endif // PPL_SUPPORTED_DOUBLE && PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Check heterogeneous scalar ordering without narrowing away its
    value.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
  @verifies PPL-SPEC-000920
*/
bool
checked_gmp_integer_and_native_floats_compare_finite_and_special_values() {
  bool good = true;
#if PPL_SUPPORTED_FLOAT
  good = heterogeneous_comparison_pair<mpz_class, float>() && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = heterogeneous_comparison_pair<mpz_class, double>() && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good = heterogeneous_comparison_pair<mpz_class, long double>() && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Check heterogeneous scalar ordering without narrowing away its
    value.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
  @verifies PPL-SPEC-000920
*/
bool
checked_rational_and_native_floats_compare_finite_and_special_values() {
  bool good = true;
#if PPL_SUPPORTED_FLOAT
  good = heterogeneous_comparison_pair<mpq_class, float>() && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = heterogeneous_comparison_pair<mpq_class, double>() && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good = heterogeneous_comparison_pair<mpq_class, long double>() && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Native endpoints are ordinary integers in a transparent source, even
    when the same bit pattern is reserved by an extended destination.
    Compute the exact input and public destination limits in GMP, before
    selecting a bound.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
template <typename T>
mpz_class
conversion_literal(T value) {
  return mpz_class(std::to_string(value));
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \return Reference value or control result for the selected verification
    case.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
template <typename T>
T
native_from_conversion_literal(const mpz_class& value) {
  if constexpr (std::numeric_limits<T>::is_signed) {
    return static_cast<T>(std::stoll(value.get_str()));
  } else {
    return static_cast<T>(std::stoull(value.get_str()));
  }
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \tparam Number Scalar or control type selected for this verification
    family.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
template <typename Number>
mpz_class
finite_conversion_lower() {
  return conversion_literal(std::numeric_limits<Number>::min().raw_value());
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \tparam Number Scalar or control type selected for this verification
    family.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
template <typename Number>
mpz_class
finite_conversion_upper() {
  return conversion_literal(std::numeric_limits<Number>::max().raw_value());
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \tparam Output Scalar or control type selected for this verification
    family.
  \param output Observed destination value or output carrier.
  \param result Numerical result code produced by the selected operation.
  \param value Input value inspected or supplied by this control.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param direction Rounding request passed to the numerical operation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
template <typename Output>
bool
directed_integer_conversion_matches(const Output& output, Result result,
                                    const mpz_class& value,
                                    const mpz_class& lower,
                                    const mpz_class& upper,
                                    Rounding_Dir direction) {
  if (value >= lower && value <= upper) {
    return result == V_EQ && result_class(output.classify()) == VC_NORMAL &&
           conversion_literal(output.raw_value()) == value;
  }
  const bool negative = value < lower;
  const bool inward = negative ? round_up(direction) : round_down(direction);
  if (inward) {
    return result == (negative ? V_LT_INF : V_GT_SUP) &&
           result_class(output.classify()) == VC_NORMAL &&
           conversion_literal(output.raw_value()) ==
             (negative ? lower : upper);
  }
  Result expected = negative ? V_GT_MINUS_INFINITY : V_LT_PLUS_INFINITY;
  if constexpr (std::numeric_limits<Output>::has_infinity) {
    return result == expected && infinity_sign(output) == (negative ? -1 : 1);
  } else {
    // No output access follows an unrepresentable result.
    expected = expected | V_UNREPRESENTABLE;
    return result == expected;
  }
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \tparam To Scalar or control type selected for this verification family.
  \tparam From Scalar or control type selected for this verification family.
  \tparam Extended_Destination Whether the destination policy admits special
    values.
  \tparam Extended_Source Whether the source policy admits special values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
template <typename To, typename From, bool Extended_Destination,
          bool Extended_Source = false>
bool
finite_native_conversion_pairs() {
  using To_Policy =
    typename std::conditional<Extended_Destination, Extended_Number_Policy,
                              Check_Overflow_Policy<To>>::type;
  using From_Policy =
    typename std::conditional<Extended_Source, Extended_Number_Policy,
                              Check_Overflow_Policy<From>>::type;
  using Output = Checked_Number<To, To_Policy>;
  using Input = Checked_Number<From, From_Policy>;
  const mpz_class lower = finite_conversion_lower<Output>();
  const mpz_class upper = finite_conversion_upper<Output>();
  const mpz_class source_lower = finite_conversion_lower<Input>();
  const mpz_class source_upper = finite_conversion_upper<Input>();
  const std::array<mpz_class, 13> values = {
    {source_lower, source_lower + 1, mpz_class(-1), mpz_class(0),
     mpz_class(1), source_upper - 1, source_upper, lower - 1, lower,
     lower + 1, upper - 1, upper, upper + 1}};
  for (const mpz_class& value : values) {
    if (value < source_lower || value > source_upper) {
      continue;
    }
    const From raw = native_from_conversion_literal<From>(value);
    Input input;
    if (assign_r(input, raw, ROUND_NOT_NEEDED) != V_EQ ||
        result_class(input.classify()) != VC_NORMAL ||
        conversion_literal(input.raw_value()) != value) {
      return false;
    }
    for (Rounding_Dir direction :
         {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
          ROUND_UP | ROUND_STRICT_RELATION}) {
      Output output;
      if (assign_r(output, To(7), ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
      const Result result = assign_r(output, input, direction);
      if (!directed_integer_conversion_matches(output, result, value, lower,
                                               upper, direction) ||
          result_class(input.classify()) != VC_NORMAL ||
          conversion_literal(input.raw_value()) != value) {
        nout << "native conversion: signed="
             << std::numeric_limits<From>::is_signed << ','
             << std::numeric_limits<To>::is_signed
             << ", bytes=" << sizeof(From) << ',' << sizeof(To)
             << ", extended=" << Extended_Source << ','
             << Extended_Destination << ", value=" << value
             << ", lower=" << lower << ", upper=" << upper
             << ", direction=" << direction << ", result=" << result << '\n';
        return false;
      }
      if (assign_r(output, To(3), ROUND_NOT_NEEDED) != V_EQ ||
          result_class(output.classify()) != VC_NORMAL ||
          output.raw_value() != To(3)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
signed_same_width_policy_reservations_are_directed_overflows() {
  return finite_native_conversion_pairs<signed char, signed char, true>() &&
         finite_native_conversion_pairs<short, short, true>() &&
         finite_native_conversion_pairs<int, int, true>() &&
         finite_native_conversion_pairs<long, long, true>() &&
         finite_native_conversion_pairs<long long, long long, true>();
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
unsigned_same_width_policy_reservations_are_directed_overflows() {
  return finite_native_conversion_pairs<unsigned char, unsigned char,
                                        true>() &&
         finite_native_conversion_pairs<unsigned short, unsigned short,
                                        true>() &&
         finite_native_conversion_pairs<unsigned int, unsigned int, true>() &&
         finite_native_conversion_pairs<unsigned long, unsigned long,
                                        true>() &&
         finite_native_conversion_pairs<unsigned long long,
                                        unsigned long long, true>();
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
signed_narrowing_checks_both_finite_endpoints_and_recovers() {
  return finite_native_conversion_pairs<signed char, short, false>() &&
         finite_native_conversion_pairs<short, int, false>() &&
         finite_native_conversion_pairs<int, long long, false>();
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
unsigned_narrowing_checks_its_upper_endpoint_and_recovers() {
  return finite_native_conversion_pairs<unsigned char, unsigned short,
                                        false>() &&
         finite_native_conversion_pairs<unsigned short, unsigned int,
                                        false>() &&
         finite_native_conversion_pairs<unsigned int, unsigned long long,
                                        false>();
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
signed_to_unsigned_conversion_distinguishes_negative_and_large_inputs() {
  return finite_native_conversion_pairs<unsigned char, short, false>() &&
         finite_native_conversion_pairs<unsigned int, long long, false>() &&
         finite_native_conversion_pairs<unsigned long long, int, false>();
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
unsigned_to_signed_conversion_checks_equal_and_unequal_widths() {
  return finite_native_conversion_pairs<signed char, unsigned short,
                                        false>() &&
         finite_native_conversion_pairs<int, unsigned int, false>() &&
         finite_native_conversion_pairs<long long, unsigned long long,
                                        false>();
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
widening_native_conversions_preserve_signed_and_unsigned_values() {
  return finite_native_conversion_pairs<long long, signed char, false>() &&
         finite_native_conversion_pairs<unsigned long long, unsigned char,
                                        false>() &&
         finite_native_conversion_pairs<long long, unsigned char, false>();
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
widening_extended_destinations_do_not_reserve_source_endpoint_values() {
  return finite_native_conversion_pairs<long long, signed char, true>() &&
         finite_native_conversion_pairs<unsigned long long, unsigned char,
                                        true>() &&
         finite_native_conversion_pairs<long long, unsigned char, true>();
}

/*!
  \brief Check finite native conversions against exact directed endpoint
    values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
finite_extended_sources_keep_their_meaning_across_policy_changes() {
  return finite_native_conversion_pairs<signed char, int, false, true>() &&
         finite_native_conversion_pairs<unsigned char, int, false, true>() &&
         finite_native_conversion_pairs<long long, signed char, false,
                                        true>() &&
         finite_native_conversion_pairs<unsigned long long, unsigned char,
                                        false, true>();
}

/*!
  \brief Check cross-policy special conversion and destination
    representability.
  \tparam To Scalar or control type selected for this verification family.
  \tparam From Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
*/
template <typename To, typename From>
bool
special_native_conversion_pairs() {
  using Input = Checked_Number<From, Extended_Number_Policy>;
  using Output = Checked_Number<To, Check_Overflow_Policy<To>>;
  const mpz_class lower = finite_conversion_lower<Output>();
  const mpz_class upper = finite_conversion_upper<Output>();
  for (int kind : {-1, 0, 1}) {
    Input input;
    const Result assigned =
      kind < 0   ? assign_r(input, MINUS_INFINITY, ROUND_IGNORE)
      : kind > 0 ? assign_r(input, PLUS_INFINITY, ROUND_IGNORE)
                 : assign_r(input, NOT_A_NUMBER, ROUND_IGNORE);
    if (result_class(assigned) != (kind < 0   ? VC_MINUS_INFINITY
                                   : kind > 0 ? VC_PLUS_INFINITY
                                              : VC_NAN)) {
      return false;
    }
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
      Output output;
      if (assign_r(output, To(7), ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
      const Result result = assign_r(output, input, direction);
      if (kind == 0) {
        if (result != (V_NAN | V_UNREPRESENTABLE) ||
            !is_not_a_number(input)) {
          return false;
        }
      } else {
        const bool inward =
          kind < 0 ? round_up(direction) : round_down(direction);
        const Result expected =
          inward ? (kind < 0 ? V_LT_INF : V_GT_SUP)
                 : ((kind < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY) |
                    V_UNREPRESENTABLE);
        if (result != expected || infinity_sign(input) != kind) {
          return false;
        }
        if (inward && (result_class(output.classify()) != VC_NORMAL ||
                       conversion_literal(output.raw_value()) !=
                         (kind < 0 ? lower : upper))) {
          return false;
        }
      }
      if (assign_r(output, To(3), ROUND_NOT_NEEDED) != V_EQ ||
          output.raw_value() != To(3)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check cross-policy special conversion and destination
    representability.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
*/
bool
extended_native_symbols_convert_to_finite_signed_bounds_or_diagnose() {
  return special_native_conversion_pairs<signed char, int>() &&
         special_native_conversion_pairs<short, signed char>() &&
         special_native_conversion_pairs<long long, long long>();
}

/*!
  \brief Check cross-policy special conversion and destination
    representability.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
*/
bool
extended_native_symbols_convert_to_finite_unsigned_bounds_or_diagnose() {
  return special_native_conversion_pairs<unsigned char, int>() &&
         special_native_conversion_pairs<unsigned int, unsigned char>() &&
         special_native_conversion_pairs<unsigned long long, long long>();
}

/*!
  \brief Compare short sums using exact original addends and directed bounds.
  \tparam Raw Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-001635
*/
template <typename Raw>
mpz_class
sum_filter_exact_integer(Raw value) {
  return mpz_class(std::to_string(value));
}

/*!
  \brief Compare short sums using exact original addends and directed bounds.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
template <typename Raw>
bool
checked_three_term_sum_retains_prefix_inexactness_for() {
  using Number = Checked_Number<Raw, Debug_WRD_Extended_Number_Policy>;
  const Raw maximum = std::numeric_limits<Number>::max().raw_value();
  const Raw magnitude = static_cast<Raw>(maximum / 2 + maximum / 4);
  const Raw negative = static_cast<Raw>(-magnitude);
  for (unsigned scenario = 0; scenario != 3; ++scenario) {
    const Raw a = scenario == 0 ? Raw(10) : magnitude;
    const Raw b = scenario == 0   ? Raw(20)
                  : scenario == 1 ? magnitude
                                  : Raw(0);
    const Raw c = scenario == 0   ? Raw(-5)
                  : scenario == 1 ? negative
                                  : magnitude;
    Number x, y, z, sum;
    if (assign_r(x, a, ROUND_NOT_NEEDED) != V_EQ ||
        assign_r(y, b, ROUND_NOT_NEEDED) != V_EQ ||
        assign_r(z, c, ROUND_NOT_NEEDED) != V_EQ ||
        assign_r(sum, Raw(17), ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    const Number* const operands[] = {&x, &y, &z};
    const bool exact =
      Implementation::checked_sum_assign<3>(sum, operands, ROUND_DOWN);
    const mpz_class expected = scenario == 0 ? mpz_class(25)
                               : scenario == 1
                                 ? sum_filter_exact_integer(maximum) -
                                     sum_filter_exact_integer(magnitude)
                                 : sum_filter_exact_integer(maximum);
    if (exact != (scenario == 0) ||
        result_class(sum.classify()) != VC_NORMAL ||
        sum_filter_exact_integer(sum.raw_value()) != expected ||
        x.raw_value() != a || y.raw_value() != b || z.raw_value() != c) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Compare short sums using exact original addends and directed bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
bool
checked_three_term_sum_keeps_a_clamped_prefix_inexact_after_recovery() {
  return checked_three_term_sum_retains_prefix_inexactness_for<
           signed char>() &&
         checked_three_term_sum_retains_prefix_inexactness_for<short>() &&
         checked_three_term_sum_retains_prefix_inexactness_for<int>() &&
         checked_three_term_sum_retains_prefix_inexactness_for<long>() &&
         checked_three_term_sum_retains_prefix_inexactness_for<long long>();
}

/*!
  \brief Compare short sums using exact original addends and directed bounds.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
template <typename Raw>
bool
checked_three_term_comparison_recovers_exact_originals_for() {
  using Number = Checked_Number<Raw, Debug_WRD_Extended_Number_Policy>;
  const Raw maximum = std::numeric_limits<Number>::max().raw_value();
  const Raw magnitude = static_cast<Raw>(maximum / 2 + maximum / 4);
  for (bool cancellation_on_left : {false, true}) {
    for (int offset : {-1, 0, 1}) {
      const std::array<Raw, 3> cancellation = {
        {magnitude, magnitude, static_cast<Raw>(-magnitude)}};
      const std::array<Raw, 3> nearby = {
        {Raw(0), magnitude, static_cast<Raw>(offset)}};
      const std::array<Raw, 3>& l =
        cancellation_on_left ? cancellation : nearby;
      const std::array<Raw, 3>& r =
        cancellation_on_left ? nearby : cancellation;
      std::array<Number, 3> left, right;
      mpz_class left_sum(0), right_sum(0);
      for (unsigned i = 0; i != 3; ++i) {
        if (assign_r(left[i], l[i], ROUND_NOT_NEEDED) != V_EQ ||
            assign_r(right[i], r[i], ROUND_NOT_NEEDED) != V_EQ) {
          return false;
        }
        left_sum += sum_filter_exact_integer(l[i]);
        right_sum += sum_filter_exact_integer(r[i]);
      }
      const Number* const lp[] = {&left[0], &left[1], &left[2]};
      const Number* const rp[] = {&right[0], &right[1], &right[2]};
      if (Implementation::checked_sum_less<3, 3>(lp, rp) !=
          (left_sum < right_sum)) {
        return false;
      }
      for (unsigned i = 0; i != 3; ++i) {
        if (left[i].raw_value() != l[i] || right[i].raw_value() != r[i]) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Compare short sums using exact original addends and directed bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
bool
checked_three_term_comparisons_use_originals_after_prefix_overflow() {
  return checked_three_term_comparison_recovers_exact_originals_for<
           signed char>() &&
         checked_three_term_comparison_recovers_exact_originals_for<
           short>() &&
         checked_three_term_comparison_recovers_exact_originals_for<int>() &&
         checked_three_term_comparison_recovers_exact_originals_for<long>() &&
         checked_three_term_comparison_recovers_exact_originals_for<
           long long>();
}

/*!
  \brief All source bounds are finite.  A directed prefix may saturate to a
    finite endpoint or infinity before an opposite-signed third addend is
    processed. The oracle uses unbounded integers and models each directed
    addition.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
template <typename Raw>
bool
directed_checked_sum_matrix_for() {
  using Number = Checked_Number<Raw, Debug_WRD_Extended_Number_Policy>;
  const Raw maximum = std::numeric_limits<Number>::max().raw_value();
  const Raw minimum = std::numeric_limits<Number>::min().raw_value();
  const Raw a = static_cast<Raw>(maximum / 2 + maximum / 4);
  const Raw n = static_cast<Raw>(-a);
  const std::array<std::array<Raw, 3>, 10> cells = {{{{a, a, n}},
                                                     {{n, n, a}},
                                                     {{a, 0, a}},
                                                     {{n, 0, n}},
                                                     {{maximum, 0, -1}},
                                                     {{minimum, 0, 1}},
                                                     {{maximum, -1, 1}},
                                                     {{minimum, 1, -1}},
                                                     {{1, -1, 0}},
                                                     {{-1, 1, 0}}}};
  const mpz_class lo = sum_filter_exact_integer(minimum);
  const mpz_class hi = sum_filter_exact_integer(maximum);
  for (const auto& cell : cells) {
    for (const Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
      std::array<Number, 3> inputs;
      for (unsigned i = 0; i != 3; ++i) {
        if (assign_r(inputs[i], cell[i], ROUND_NOT_NEEDED) != V_EQ) {
          return false;
        }
      }
      const Number* const operands[] = {&inputs[0], &inputs[1], &inputs[2]};
      Number actual;
      const bool exact =
        Implementation::checked_sum_assign<3>(actual, operands, direction);
      mpz_class expected = sum_filter_exact_integer(cell[0]);
      int infinity = 0;
      bool expected_exact = true;
      for (unsigned i = 1; i != 3; ++i) {
        if (infinity != 0) {
          continue;
        }
        expected += sum_filter_exact_integer(cell[i]);
        if (expected > hi) {
          expected_exact = false;
          if (direction == ROUND_UP) {
            infinity = 1;
          } else {
            expected = hi;
          }
        } else if (expected < lo) {
          expected_exact = false;
          if (direction == ROUND_DOWN) {
            infinity = -1;
          } else {
            expected = lo;
          }
        }
      }
      if (exact != expected_exact ||
          (infinity > 0 ? !is_plus_infinity(actual)
           : infinity < 0
             ? !is_minus_infinity(actual)
             : result_class(actual.classify()) != VC_NORMAL ||
                 sum_filter_exact_integer(actual.raw_value()) != expected)) {
        return false;
      }
      for (unsigned i = 0; i != 3; ++i) {
        if (inputs[i].raw_value() != cell[i]) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Compare short sums using exact original addends and directed bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
bool
directed_checked_sums_match_sequential_saturation_and_keep_sources() {
  return directed_checked_sum_matrix_for<signed char>() &&
         directed_checked_sum_matrix_for<short>() &&
         directed_checked_sum_matrix_for<int>() &&
         directed_checked_sum_matrix_for<long>() &&
         directed_checked_sum_matrix_for<long long>();
}

/*!
  \brief Compare short sums using exact original addends and directed bounds.
  \tparam Left_Count Number of addends in the first independently modeled
    sum.
  \tparam Right_Count Number of addends in the second independently modeled
    sum.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
template <unsigned Left_Count, unsigned Right_Count, typename Raw>
bool
exact_checked_sum_order_matrix_for() {
  using Number = Checked_Number<Raw, Debug_WRD_Extended_Number_Policy>;
  const Raw maximum = std::numeric_limits<Number>::max().raw_value();
  const Raw minimum = std::numeric_limits<Number>::min().raw_value();
  const Raw a = static_cast<Raw>(maximum / 2 + maximum / 4);
  const Raw n = static_cast<Raw>(-a);
  const std::array<std::array<Raw, 3>, 12> cells = {{{{a, a, n}},
                                                     {{n, n, a}},
                                                     {{a, a, 0}},
                                                     {{n, n, 0}},
                                                     {{a, 0, -1}},
                                                     {{a, 0, 0}},
                                                     {{a, 0, 1}},
                                                     {{n, 0, -1}},
                                                     {{n, 0, 0}},
                                                     {{n, 0, 1}},
                                                     {{maximum, -1, 0}},
                                                     {{minimum, 1, 0}}}};
  for (const auto& l : cells) {
    for (const auto& r : cells) {
      std::array<Number, 3> left, right;
      mpz_class lhs(0), rhs(0);
      for (unsigned i = 0; i != 3; ++i) {
        if (assign_r(left[i], l[i], ROUND_NOT_NEEDED) != V_EQ ||
            assign_r(right[i], r[i], ROUND_NOT_NEEDED) != V_EQ) {
          return false;
        }
        if (i < Left_Count) {
          lhs += sum_filter_exact_integer(l[i]);
        }
        if (i < Right_Count) {
          rhs += sum_filter_exact_integer(r[i]);
        }
      }
      const Number* const lp[] = {&left[0], &left[1], &left[2]};
      const Number* const rp[] = {&right[0], &right[1], &right[2]};
      Number bound;
      const bool exact =
        Implementation::checked_sum_assign<Left_Count>(bound, lp, ROUND_UP);
      if (Implementation::checked_sum_less<Left_Count, Right_Count>(lp, rp) !=
            (lhs < rhs) ||
          Implementation::checked_sum_less<Left_Count, Right_Count>(
            lp, rp, bound, exact) != (lhs < rhs)) {
        return false;
      }
      for (unsigned i = 0; i != 3; ++i) {
        if (left[i].raw_value() != l[i] || right[i].raw_value() != r[i]) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Compare short sums using exact original addends and directed bounds.
  \tparam Left_Count Number of addends in the first independently modeled
    sum.
  \tparam Right_Count Number of addends in the second independently modeled
    sum.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
template <unsigned Left_Count, unsigned Right_Count>
bool
exact_checked_sum_order_widths() {
  return exact_checked_sum_order_matrix_for<Left_Count, Right_Count,
                                            signed char>() &&
         exact_checked_sum_order_matrix_for<Left_Count, Right_Count,
                                            short>() &&
         exact_checked_sum_order_matrix_for<Left_Count, Right_Count, int>() &&
         exact_checked_sum_order_matrix_for<Left_Count, Right_Count,
                                            long>() &&
         exact_checked_sum_order_matrix_for<Left_Count, Right_Count,
                                            long long>();
}

/*!
  \brief Compare short sums using exact original addends and directed bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
bool
two_term_sum_order_matches_exact_original_addends() {
  return exact_checked_sum_order_widths<2, 2>();
}

/*!
  \brief Compare short sums using exact original addends and directed bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
bool
mixed_arity_sum_order_matches_exact_original_addends() {
  return exact_checked_sum_order_widths<2, 3>() &&
         exact_checked_sum_order_widths<3, 2>();
}

/*!
  \brief Compare short sums using exact original addends and directed bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
bool
three_term_sum_order_matches_exact_original_addends() {
  return exact_checked_sum_order_widths<3, 3>();
}

/*!
  \brief Each source is exactly representable.  A cached sum may already have
    been stored while the other sum is still evaluated in an x87 register.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
template <typename Raw>
bool
floating_two_term_sum_order_for() {
  using Number = Checked_Number<Raw, Debug_WRD_Extended_Number_Policy>;
  using Q = Checked_Number<mpq_class, Extended_Number_Policy>;
  mpz_class c(1), denominator(1), h(1);
  mpz_mul_2exp(c.get_mpz_t(), c.get_mpz_t(),
               std::numeric_limits<Raw>::digits);
  mpz_mul_2exp(denominator.get_mpz_t(), denominator.get_mpz_t(),
               std::numeric_limits<Raw>::digits - 2);
  mpz_mul_2exp(h.get_mpz_t(), h.get_mpz_t(),
               std::numeric_limits<Raw>::max_exponent - 1);
  const std::array<std::array<mpq_class, 4>, 4> cases = {
    {{{mpq_class(c - 1), mpq_class(13, 4) + mpq_class(1, denominator),
       mpq_class(c), mpq_class(13, 4)}},
     {{mpq_class(h), mpq_class(h), mpq_class(h),
       mpq_class(h) * mpq_class(3, 2)}},
     {{mpq_class(1), mpq_class(2), mpq_class(2), mpq_class(2)}},
     {{mpq_class(c), mpq_class(13, 4), mpq_class(c), mpq_class(13, 4)}}}};
  for (const auto& cell : cases) {
    for (int sign : {-1, 1}) {
      for (bool reverse : {false, true}) {
        Number left[2], right[2];
        mpq_class exact_left(0), exact_right(0);
        for (unsigned i = 0; i != 2; ++i) {
          const mpq_class a = sign * cell[(reverse ? 2 : 0) + i];
          const mpq_class b = sign * cell[(reverse ? 0 : 2) + i];
          if (assign_r(left[i], a, ROUND_NOT_NEEDED) != V_EQ ||
              assign_r(right[i], b, ROUND_NOT_NEEDED) != V_EQ) {
            return false;
          }
          exact_left += a;
          exact_right += b;
        }
        const Number* const lp[] = {&left[0], &left[1]};
        const Number* const rp[] = {&right[0], &right[1]};
        Number cached;
        const bool exact =
          Implementation::checked_sum_assign<2>(cached, lp, ROUND_UP);
        PPL_CC_FLUSH(cached);
        const bool direct_result =
          Implementation::checked_sum_less<2, 2>(lp, rp);
        const bool cached_result =
          Implementation::checked_sum_less<2, 2>(lp, rp, cached, exact);
        if (direct_result != (exact_left < exact_right) ||
            cached_result != (exact_left < exact_right)) {
          nout << "sum-order width=" << std::numeric_limits<Raw>::digits
               << " sign=" << sign << " reverse=" << reverse << '\n';
          return false;
        }
        // Both helper overloads leave all original addends untouched.
        for (unsigned i = 0; i != 2; ++i) {
          Q a, b;
          assign_r(a, left[i], ROUND_NOT_NEEDED);
          assign_r(b, right[i], ROUND_NOT_NEEDED);
          if (a.raw_value() != sign * cell[(reverse ? 2 : 0) + i] ||
              b.raw_value() != sign * cell[(reverse ? 0 : 2) + i]) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Compare short sums using exact original addends and directed bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001635
*/
bool
floating_two_term_sums_compare_exact_original_addends() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = floating_two_term_sum_order_for<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = floating_two_term_sum_order_for<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = floating_two_term_sum_order_for<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

} // namespace

BEGIN_MAIN
DO_TEST(positive_signed_to_smaller_unsigned_bounds_and_recovery);
DO_TEST(signed_checked_remainder_zero_causes_and_recovery);
DO_TEST(radix36_all_digits_match_a_literal_polynomial);
DO_TEST(malformed_special_radix_and_exponent_prefixes_reject_then_recover);
DO_TEST(checked_addition_finite_and_special_policy_matrix);
DO_TEST(checked_subtraction_finite_and_special_policy_matrix);
DO_TEST(checked_multiplication_finite_and_special_policy_matrix);
DO_TEST(checked_division_finite_and_special_policy_matrix);
DO_TEST(checked_integral_quotient_finite_and_special_policy_matrix);
DO_TEST(checked_remainder_finite_and_special_policy_matrix);
DO_TEST(checked_gcd_finite_and_infinite_operand_matrix);
DO_TEST(checked_lcm_finite_and_infinite_operand_matrix);
DO_TEST(checked_ordering_and_unordered_special_value_matrix);
DO_TEST(checked_add_multiply_accumulator_and_operand_policy_matrix);
DO_TEST(checked_subtract_multiply_accumulator_and_operand_policy_matrix);
DO_TEST(checked_add_multiply_cross_policy_three_operand_matrix);
DO_TEST(checked_subtract_multiply_cross_policy_three_operand_matrix);
DO_TEST(checked_mixed_integer_widths_compare_finite_and_special_values);
DO_TEST(checked_gmp_and_native_integers_compare_finite_and_special_values);
DO_TEST(
  checked_rational_and_native_integers_compare_finite_and_special_values);
DO_TEST(checked_native_precisions_compare_finite_and_special_values);
DO_TEST(
  checked_gmp_integer_and_native_floats_compare_finite_and_special_values);
DO_TEST(checked_rational_and_native_floats_compare_finite_and_special_values);
DO_TEST(signed_same_width_policy_reservations_are_directed_overflows);
DO_TEST(unsigned_same_width_policy_reservations_are_directed_overflows);
DO_TEST(signed_narrowing_checks_both_finite_endpoints_and_recovers);
DO_TEST(unsigned_narrowing_checks_its_upper_endpoint_and_recovers);
DO_TEST(
  signed_to_unsigned_conversion_distinguishes_negative_and_large_inputs);
DO_TEST(unsigned_to_signed_conversion_checks_equal_and_unequal_widths);
DO_TEST(widening_native_conversions_preserve_signed_and_unsigned_values);
DO_TEST(widening_extended_destinations_do_not_reserve_source_endpoint_values);
DO_TEST(finite_extended_sources_keep_their_meaning_across_policy_changes);
DO_TEST(extended_native_symbols_convert_to_finite_signed_bounds_or_diagnose);
DO_TEST(
  extended_native_symbols_convert_to_finite_unsigned_bounds_or_diagnose);
DO_TEST(checked_three_term_sum_keeps_a_clamped_prefix_inexact_after_recovery);
DO_TEST(checked_three_term_comparisons_use_originals_after_prefix_overflow);
DO_TEST(directed_checked_sums_match_sequential_saturation_and_keep_sources);
DO_TEST(two_term_sum_order_matches_exact_original_addends);
DO_TEST(floating_two_term_sums_compare_exact_original_addends);
DO_TEST(mixed_arity_sum_order_matches_exact_original_addends);
DO_TEST(three_term_sum_order_matches_exact_original_addends);
END_MAIN

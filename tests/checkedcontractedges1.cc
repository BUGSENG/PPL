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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <type_traits>
#include <limits>
#include <sstream>
#include <string>

namespace {

template <typename Unsigned, typename Signed>
bool
positive_signed_to_unsigned_cells() {
  if constexpr (std::numeric_limits<Unsigned>::digits
                >= std::numeric_limits<Signed>::digits) {
    return true;
  }
  else {
    using Number = Checked_Number<Unsigned, Check_Overflow_Policy<Unsigned>>;
    const Signed maximum
      = static_cast<Signed>(std::numeric_limits<Unsigned>::max());
    const std::array<Signed, 5> values = {{
      Signed(0), Signed(1), maximum,
      static_cast<Signed>(maximum + 1), std::numeric_limits<Signed>::max()
    }};
    for (const Signed value : values) {
      const Signed saved = value;
      for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
        Number output;
        if (assign_r(output, Signed(17), ROUND_NOT_NEEDED) != V_EQ)
          return false;
        const Result status
          = assign_r(output, value, direction | ROUND_STRICT_RELATION);
        if (value <= maximum) {
          if (status != V_EQ || output.raw_value() != static_cast<Unsigned>(value))
            return false;
        }
        else if (direction == ROUND_DOWN) {
          // No larger finite destination value exists below this input.
          if (status != V_GT_SUP
              || output.raw_value() != std::numeric_limits<Unsigned>::max())
            return false;
        }
        else {
          // Native unsigned integers cannot represent the required +infinity.
          // The failed destination has no promised value; do not inspect it.
          if (status != (V_LT_PLUS_INFINITY | V_UNREPRESENTABLE))
            return false;
        }
        if (value != saved || assign_r(output, Signed(3), ROUND_NOT_NEEDED) != V_EQ
            || output.raw_value() != Unsigned(3))
          return false;
      }
    }
    return true;
  }
}

bool
positive_signed_to_smaller_unsigned_bounds_and_recovery() {
  return positive_signed_to_unsigned_cells<unsigned char, short>()
    && positive_signed_to_unsigned_cells<unsigned char, int>()
    && positive_signed_to_unsigned_cells<unsigned char, long long>()
    && positive_signed_to_unsigned_cells<unsigned short, int>()
    && positive_signed_to_unsigned_cells<unsigned short, long long>()
    && positive_signed_to_unsigned_cells<unsigned int, long long>();
}

template <typename T>
struct Checked_Zero_Divisor_Policy : Check_Overflow_Policy<T> {
  static constexpr bool check_div_zero = true;
};

template <typename T>
bool
signed_zero_remainder_cells() {
  using Number = Checked_Number<T, Checked_Zero_Divisor_Policy<T>>;
  const std::array<T, 5> values = {{
    std::numeric_limits<T>::min(), T(-7), T(0), T(7),
    std::numeric_limits<T>::max()
  }};
  for (const T value : values) {
    Number source, zero, output;
    if (assign_r(source, value, ROUND_NOT_NEEDED) != V_EQ
        || assign_r(zero, T(0), ROUND_NOT_NEEDED) != V_EQ)
      return false;
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      const Result status = rem_assign_r(output, source, zero, direction);
      if ((status != V_MOD_ZERO
           && status != (V_MOD_ZERO | V_UNREPRESENTABLE))
          || source.raw_value() != value || zero.raw_value() != T(0))
        return false;
      // No NaN payload exists for this policy. Reuse the destination only
      // after a successful assignment, without inspecting its failed value.
      if (assign_r(output, T(3), ROUND_NOT_NEEDED) != V_EQ
          || output.raw_value() != T(3))
        return false;
    }
  }
  return true;
}

bool
signed_checked_remainder_zero_causes_and_recovery() {
  return signed_zero_remainder_cells<signed char>()
    && signed_zero_remainder_cells<short>()
    && signed_zero_remainder_cells<int>()
    && signed_zero_remainder_cells<long>()
    && signed_zero_remainder_cells<long long>();
}

using Extended_Rational = Checked_Number<mpq_class, Extended_Number_Policy>;

bool
radix36_all_digits_match_a_literal_polynomial() {
  // These two literal words have digits 0,1,...,35. Compute the mathematical
  // polynomial directly; never call the parser or its digit decoder here.
  const std::array<const char*, 2> words = {{
    "0123456789abcdefghijklmnopqrstuvwxyz",
    "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
  }};
  mpz_class expected = 0;
  for (unsigned digit = 0; digit != 36; ++digit)
    expected = expected*36 + digit;
  for (const char* word : words) {
    for (const int sign : {-1, 1}) {
      const std::string text = std::string(sign < 0 ? "-36^^" : "36^^")
        + word + ";tail";
      std::istringstream stream(text);
      Extended_Rational output;
      const Result status = input(output, stream, ROUND_UP);
      if (status != V_EQ || output.raw_value() != sign*expected
          || stream.fail() || stream.peek() != ';')
        return false;
    }
  }
  return true;
}

bool
malformed_special_radix_and_exponent_prefixes_reject_then_recover() {
  const std::array<const char*, 10> malformed = {{
    "na?", "ix", "in?", "36^", "0^^1", "1^^1",
    "1*", "1*x", "36^^a*", "36^^a*x"
  }};
  Extended_Rational output;
  for (const char* text : malformed) {
    if (assign_r(output, mpq_class(17, 5), ROUND_NOT_NEEDED) != V_EQ)
      return false;
    std::istringstream stream(text);
    if (input(output, stream, ROUND_UP) != V_CVT_STR_UNK || !stream.fail())
      return false;
    // Failed input need not preserve the destination. Clear and replace the
    // stream text, then observe only a fresh successful public conversion.
    stream.clear();
    stream.str("7/3;tail");
    if (input(output, stream, ROUND_DOWN) != V_EQ
        || output.raw_value() != mpq_class(7, 3)
        || stream.fail() || stream.peek() != ';')
      return false;
  }
  return true;
}

// Each value is initialized through checked assignment, including the policy's
// supported infinities and NaN. No raw sentinel is manufactured.
struct Arithmetic_Cell {
  int kind;
  int finite;
};

constexpr int FINITE_CELL = 0;
constexpr int MINUS_INFINITY_CELL = -1;
constexpr int PLUS_INFINITY_CELL = 1;
constexpr int NAN_CELL = 2;

const Arithmetic_Cell ARITHMETIC_CELLS[] = {
  {FINITE_CELL, -3}, {FINITE_CELL, -1}, {FINITE_CELL, 0},
  {FINITE_CELL, 2}, {FINITE_CELL, 5},
  {MINUS_INFINITY_CELL, 0}, {PLUS_INFINITY_CELL, 0}, {NAN_CELL, 0}
};

template <typename Raw, typename Policy = Debug_WRD_Extended_Number_Policy>
using Matrix_Number = Checked_Number<Raw, Policy>;

template <typename Raw, typename Policy>
bool assign_cell(Matrix_Number<Raw, Policy>& value, Arithmetic_Cell cell) {
  Result result;
  if (cell.kind == FINITE_CELL)
    return assign_r(value, Raw(cell.finite), ROUND_NOT_NEEDED) == V_EQ;
  if (cell.kind == MINUS_INFINITY_CELL)
    result = assign_r(value, MINUS_INFINITY, ROUND_IGNORE);
  else if (cell.kind == PLUS_INFINITY_CELL)
    result = assign_r(value, PLUS_INFINITY, ROUND_IGNORE);
  else
    result = assign_r(value, NOT_A_NUMBER, ROUND_IGNORE);
  return result_class(result) == (cell.kind == NAN_CELL ? VC_NAN
                                 : cell.kind < 0 ? VC_MINUS_INFINITY
                                                 : VC_PLUS_INFINITY);
}

template <typename Raw>
mpq_class exact_matrix_payload(const Raw& value) {
  if constexpr (std::is_same<Raw, mpq_class>::value)
    return value;
  else if constexpr (std::is_same<Raw, mpz_class>::value)
    return mpq_class(value);
  else if constexpr (std::is_integral<Raw>::value)
    return mpq_class(static_cast<long>(value));
  else {
    if (value == 0)
      return 0;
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
    if (exponent >= digits)
      exact.get_num() <<= static_cast<unsigned>(exponent - digits);
    else
      exact.get_den() <<= static_cast<unsigned>(digits - exponent);
    exact.canonicalize();
    return exact;
  }
}

template <typename Raw, typename Policy>
bool cell_is_preserved(const Matrix_Number<Raw, Policy>& value, Arithmetic_Cell cell) {
  if (cell.kind == NAN_CELL)
    return is_not_a_number(value);
  if (cell.kind != FINITE_CELL)
    return infinity_sign(value) == cell.kind;
  return result_class(value.classify()) == VC_NORMAL
    && exact_matrix_payload(value.raw_value()) == cell.finite;
}

int cell_sign(Arithmetic_Cell cell) {
  return cell.kind == FINITE_CELL
    ? (cell.finite > 0 ? 1 : cell.finite < 0 ? -1 : 0) : cell.kind;
}

struct Arithmetic_Model {
  int kind;
  mpq_class finite;
  Result cause;
};

Arithmetic_Model binary_arithmetic_model(unsigned operation,
                                         Arithmetic_Cell x,
                                         Arithmetic_Cell y) {
  // NaN need not have the same diagnostic priority as another undefined
  // operand. Its mathematical result is unordered in every backend.
  if (x.kind == NAN_CELL || y.kind == NAN_CELL)
    return {NAN_CELL, 0, V_EQ};
  const bool xi = x.kind != FINITE_CELL, yi = y.kind != FINITE_CELL;
  const int xs = cell_sign(x), ys = cell_sign(y);
  if (operation == 0 || operation == 1) {
    const int signed_y = operation == 1 ? -ys : ys;
    if (xi && yi && xs != signed_y)
      return {NAN_CELL, 0, operation == 0 ? V_INF_ADD_INF : V_INF_SUB_INF};
    if (xi || yi)
      return {xi ? xs : signed_y, 0, V_EQ};
    return {FINITE_CELL, operation == 0 ? mpq_class(x.finite + y.finite)
                                       : mpq_class(x.finite - y.finite), V_EQ};
  }
  if (operation == 2) {
    if ((xi && ys == 0) || (yi && xs == 0))
      return {NAN_CELL, 0, V_INF_MUL_ZERO};
    if (xi || yi)
      return {xs*ys, 0, V_EQ};
    return {FINITE_CELL, mpq_class(x.finite*y.finite), V_EQ};
  }
  if (operation == 5) {
    if (xi)
      return {NAN_CELL, 0, V_INF_MOD};
    if (ys == 0)
      return {NAN_CELL, 0, V_MOD_ZERO};
    if (yi)
      return {FINITE_CELL, mpq_class(x.finite), V_EQ};
  }
  else {
    if (xi && yi)
      return {NAN_CELL, 0, V_INF_DIV_INF};
    if (ys == 0)
      return {NAN_CELL, 0, V_DIV_ZERO};
    if (xi)
      return {xs*ys, 0, V_EQ};
    if (yi)
      return {FINITE_CELL, 0, V_EQ};
  }
  mpq_class quotient(x.finite);
  quotient /= y.finite;
  if (operation == 3)
    return {FINITE_CELL, quotient, V_EQ};
  mpz_class truncated;
  mpz_tdiv_q(truncated.get_mpz_t(), quotient.get_num_mpz_t(),
              quotient.get_den_mpz_t());
  return {FINITE_CELL, operation == 4 ? mpq_class(truncated)
                                     : mpq_class(x.finite - truncated*y.finite),
          V_EQ};
}

template <typename Number>
Result apply_binary_arithmetic(unsigned operation, Number& output,
                               const Number& x, const Number& y,
                               Rounding_Dir direction) {
  switch (operation) {
  case 0: return add_assign_r(output, x, y, direction);
  case 1: return sub_assign_r(output, x, y, direction);
  case 2: return mul_assign_r(output, x, y, direction);
  case 3: return div_assign_r(output, x, y, direction);
  case 4: return idiv_assign_r(output, x, y, direction);
  default: return rem_assign_r(output, x, y, direction);
  }
}

template <typename Raw, typename Policy>
bool arithmetic_result_matches(const Matrix_Number<Raw, Policy>& output,
                               Result status, const Arithmetic_Model& model,
                               Rounding_Dir direction) {
  if (model.kind == NAN_CELL) {
    // No numerical payload is read after an unsuccessful operation.
    return result_class(status) == VC_NAN
      && (model.cause == V_EQ || status == model.cause
          || status == (model.cause | V_UNREPRESENTABLE));
  }
  if (!result_representable(status))
    return false;
  if (model.kind != FINITE_CELL)
    return infinity_sign(output) == model.kind
      && (result_relation(status) & VR_EQ) != 0;
  if (result_class(output.classify()) != VC_NORMAL)
    return false;
  const mpq_class actual = exact_matrix_payload(output.raw_value());
  const Result_Relation required = actual == model.finite ? VR_EQ
    : actual < model.finite ? VR_GT : VR_LT;
  if ((result_relation(status) & required) == 0
      || (round_down(direction) && actual > model.finite)
      || (round_up(direction) && actual < model.finite))
    return false;
  if (std::numeric_limits<Raw>::is_integer)
    return actual > model.finite - 1 && actual < model.finite + 1;
  if constexpr (std::is_floating_point<Raw>::value) {
    // Every exact finite result has magnitude below32. One lattice unit at
    // that magnitude bounds the rounding error, independently of nextafter.
    mpq_class unit(1);
    unit.get_den() <<= std::numeric_limits<Raw>::digits - 5;
    const mpq_class error = actual >= model.finite ? actual - model.finite
                                                 : model.finite - actual;
    return error <= unit;
  }
  return actual == model.finite;
}

template <typename Raw, typename Policy>
bool checked_binary_matrix(unsigned operation) {
  using Number = Matrix_Number<Raw, Policy>;
  for (const Arithmetic_Cell x_cell : ARITHMETIC_CELLS) {
    for (const Arithmetic_Cell y_cell : ARITHMETIC_CELLS) {
      const Arithmetic_Model model
        = binary_arithmetic_model(operation, x_cell, y_cell);
      // Respect unchecked operand preconditions even when a NaN could
      // otherwise take diagnostic priority in a particular backend.
      if (!Policy::check_div_zero && operation >= 3
          && y_cell.kind == FINITE_CELL && y_cell.finite == 0)
        continue;
      if (!Policy::check_inf_mod && operation == 5
          && (x_cell.kind == MINUS_INFINITY_CELL
              || x_cell.kind == PLUS_INFINITY_CELL))
        continue;
      if ((model.cause == V_INF_ADD_INF && !Policy::check_inf_add_inf)
          || (model.cause == V_INF_SUB_INF && !Policy::check_inf_sub_inf)
          || (model.cause == V_INF_MUL_ZERO && !Policy::check_inf_mul_zero)
          || (model.cause == V_INF_DIV_INF && !Policy::check_inf_div_inf)
          || (model.cause == V_DIV_ZERO && !Policy::check_div_zero)
          || (model.cause == V_INF_MOD && !Policy::check_inf_mod)
          || (model.cause == V_MOD_ZERO && !Policy::check_div_zero))
        continue;
      for (const Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
               ROUND_DOWN | ROUND_STRICT_RELATION,
               ROUND_UP | ROUND_STRICT_RELATION}) {
        for (unsigned alias : {0U, 1U, 2U}) {
          Number x, y, separate;
          if (!assign_cell(x, x_cell) || !assign_cell(y, y_cell)
              || assign_r(separate, Raw(17), ROUND_NOT_NEEDED) != V_EQ)
            return false;
          Number& output = alias == 1 ? x : alias == 2 ? y : separate;
          const Result status
            = apply_binary_arithmetic(operation, output, x, y, direction);
          const bool good
            = arithmetic_result_matches(output, status, model, direction)
              && (alias == 1 || cell_is_preserved(x, x_cell))
              && (alias == 2 || cell_is_preserved(y, y_cell));
          if (!good) {
            nout << "checked matrix: op=" << operation << ", bytes=" << sizeof(Raw)
                 << ", integer=" << std::numeric_limits<Raw>::is_integer
                 << ", x=(" << x_cell.kind << ',' << x_cell.finite
                 << "), y=(" << y_cell.kind << ',' << y_cell.finite
                 << "), dir=" << direction << ", alias=" << alias
                 << ", status=" << status << ", model=" << model.kind
                 << ',' << model.finite << ',' << model.cause << '\n';
            return false;
          }
          // Reuse a failed output only after successful fresh assignment.
          if (assign_r(output, Raw(7), ROUND_NOT_NEEDED) != V_EQ
              || !cell_is_preserved(output, {FINITE_CELL, 7}))
            return false;
        }
      }
    }
  }
  return true;
}

template <typename Policy>
bool supported_binary_policy_matrix(unsigned operation) {
  bool good = checked_binary_matrix<signed char, Policy>(operation)
    && checked_binary_matrix<int, Policy>(operation)
    && checked_binary_matrix<mpz_class, Policy>(operation)
    && checked_binary_matrix<mpq_class, Policy>(operation);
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

bool supported_binary_matrix(unsigned operation) {
  // Preserve the complete floating environment, including exception flags.
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0)
    return false;
  const bool good
    = supported_binary_policy_matrix<Debug_WRD_Extended_Number_Policy>(operation)
      && supported_binary_policy_matrix<Extended_Number_Policy>(operation);
  return std::fesetenv(&saved) == 0 && good;
}

bool checked_addition_finite_and_special_policy_matrix() {
  return supported_binary_matrix(0);
}
bool checked_subtraction_finite_and_special_policy_matrix() {
  return supported_binary_matrix(1);
}
bool checked_multiplication_finite_and_special_policy_matrix() {
  return supported_binary_matrix(2);
}
bool checked_division_finite_and_special_policy_matrix() {
  return supported_binary_matrix(3);
}
bool checked_integral_quotient_finite_and_special_policy_matrix() {
  return supported_binary_matrix(4);
}
bool checked_remainder_finite_and_special_policy_matrix() {
  return supported_binary_matrix(5);
}

// Infinity extends the magnitude divisibility lattice by a greatest element:
// gcd(infinity,a)=abs(a), lcm(infinity,a)=infinity, including a=0. These
// existing conventions do not extend a finite Bezout identity to infinity.
Arithmetic_Model number_theory_model(bool least_multiple,
                                     Arithmetic_Cell x, Arithmetic_Cell y) {
  if (x.kind == NAN_CELL || y.kind == NAN_CELL)
    return {NAN_CELL, 0, V_NAN};
  const bool xi = x.kind != FINITE_CELL, yi = y.kind != FINITE_CELL;
  if (xi || yi) {
    if (least_multiple || (xi && yi))
      return {PLUS_INFINITY_CELL, 0, V_EQ};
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
  return {FINITE_CELL, mpq_class(least_multiple
    ? (a == 0 || b == 0 ? 0 : a/gcd*b) : gcd), V_EQ};
}

template <typename Raw, typename Policy>
bool checked_number_theory_matrix(bool least_multiple) {
  using Number = Matrix_Number<Raw, Policy>;
  for (const Arithmetic_Cell x_cell : ARITHMETIC_CELLS) {
    for (const Arithmetic_Cell y_cell : ARITHMETIC_CELLS) {
      const Arithmetic_Model model
        = number_theory_model(least_multiple, x_cell, y_cell);
      for (const Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
               ROUND_DOWN | ROUND_STRICT_RELATION,
               ROUND_UP | ROUND_STRICT_RELATION}) {
        for (unsigned alias : {0U, 1U, 2U}) {
          Number x, y, separate;
          if (!assign_cell(x, x_cell) || !assign_cell(y, y_cell)
              || assign_r(separate, Raw(17), ROUND_NOT_NEEDED) != V_EQ)
            return false;
          Number& output = alias == 1 ? x : alias == 2 ? y : separate;
          const Result status = least_multiple
            ? lcm_assign_r(output, x, y, direction)
            : gcd_assign_r(output, x, y, direction);
          const bool good
            = arithmetic_result_matches(output, status, model, direction)
              && (alias == 1 || cell_is_preserved(x, x_cell))
              && (alias == 2 || cell_is_preserved(y, y_cell));
          if (!good) {
            nout << "number theory matrix: lcm=" << least_multiple
                 << ", bytes=" << sizeof(Raw)
                 << ", x=(" << x_cell.kind << ',' << x_cell.finite
                 << "), y=(" << y_cell.kind << ',' << y_cell.finite
                 << "), dir=" << direction << ", alias=" << alias
                 << ", status=" << status << '\n';
            return false;
          }
        }
      }
    }
  }
  return true;
}

template <typename Policy>
bool supported_number_theory_matrix(bool least_multiple) {
  bool good = checked_number_theory_matrix<signed char, Policy>(least_multiple)
    && checked_number_theory_matrix<int, Policy>(least_multiple)
    && checked_number_theory_matrix<mpz_class, Policy>(least_multiple);
#if PPL_SUPPORTED_FLOAT
  good = checked_number_theory_matrix<float, Policy>(least_multiple) && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = checked_number_theory_matrix<double, Policy>(least_multiple) && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good = checked_number_theory_matrix<long double, Policy>(least_multiple) && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

bool checked_gcd_finite_and_infinite_operand_matrix() {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0)
    return false;
  const bool good
    = supported_number_theory_matrix<Debug_WRD_Extended_Number_Policy>(false)
      && supported_number_theory_matrix<Extended_Number_Policy>(false);
  return std::fesetenv(&saved) == 0 && good;
}
bool checked_lcm_finite_and_infinite_operand_matrix() {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0)
    return false;
  const bool good
    = supported_number_theory_matrix<Debug_WRD_Extended_Number_Policy>(true)
      && supported_number_theory_matrix<Extended_Number_Policy>(true);
  return std::fesetenv(&saved) == 0 && good;
}

Result_Relation comparison_model(Arithmetic_Cell x, Arithmetic_Cell y) {
  if (x.kind == NAN_CELL || y.kind == NAN_CELL)
    return VR_EMPTY;
  if (x.kind == y.kind)
    return x.kind != FINITE_CELL || x.finite == y.finite ? VR_EQ
      : x.finite < y.finite ? VR_LT : VR_GT;
  if (x.kind == MINUS_INFINITY_CELL || y.kind == PLUS_INFINITY_CELL)
    return VR_LT;
  if (x.kind == PLUS_INFINITY_CELL || y.kind == MINUS_INFINITY_CELL)
    return VR_GT;
  return x.finite < y.finite ? VR_LT : VR_GT;
}

template <typename Raw, typename Policy>
bool checked_comparison_matrix() {
  for (const Arithmetic_Cell x_cell : ARITHMETIC_CELLS) {
    for (const Arithmetic_Cell y_cell : ARITHMETIC_CELLS) {
      Matrix_Number<Raw, Policy> x, y;
      if (!assign_cell(x, x_cell) || !assign_cell(y, y_cell))
        return false;
      const Result_Relation expected = comparison_model(x_cell, y_cell);
      // This declared relation-descriptor API represents unordered precisely;
      // do not impose an exception type on public cmp(), which returns int.
      const Result_Relation actual
        = Checked::cmp_ext<Policy, Policy>(x.raw_value(), y.raw_value());
      if (actual != expected
          || equal(x, y) != (expected == VR_EQ)
          || not_equal(x, y) != (expected != VR_EQ)
          || less_than(x, y) != (expected == VR_LT)
          || less_or_equal(x, y) != (expected == VR_LT || expected == VR_EQ)
          || greater_than(x, y) != (expected == VR_GT)
          || greater_or_equal(x, y) != (expected == VR_GT || expected == VR_EQ)
          || !cell_is_preserved(x, x_cell) || !cell_is_preserved(y, y_cell))
        return false;
    }
  }
  return true;
}

template <typename Policy>
bool supported_comparison_matrix() {
  bool good = checked_comparison_matrix<signed char, Policy>()
    && checked_comparison_matrix<int, Policy>()
    && checked_comparison_matrix<mpz_class, Policy>()
    && checked_comparison_matrix<mpq_class, Policy>();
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

bool checked_ordering_and_unordered_special_value_matrix() {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0)
    return false;
  const bool good
    = supported_comparison_matrix<Debug_WRD_Extended_Number_Policy>()
      && supported_comparison_matrix<Extended_Number_Policy>();
  return std::fesetenv(&saved) == 0 && good;
}


Arithmetic_Model accumulated_product_model(bool subtract,
                                            Arithmetic_Cell accumulator,
                                            Arithmetic_Cell x,
                                            Arithmetic_Cell y) {
  if (accumulator.kind == NAN_CELL || x.kind == NAN_CELL || y.kind == NAN_CELL)
    return {NAN_CELL, 0, V_EQ};
  const Arithmetic_Model product = binary_arithmetic_model(2, x, y);
  if (product.kind == NAN_CELL)
    return product;
  const Arithmetic_Cell product_cell
    = {product.kind, product.kind == FINITE_CELL
                       ? x.finite*y.finite : 0};
  return binary_arithmetic_model(subtract ? 1 : 0, accumulator, product_cell);
}

bool same_arithmetic_cell(Arithmetic_Cell x, Arithmetic_Cell y) {
  return x.kind == y.kind && (x.kind != FINITE_CELL || x.finite == y.finite);
}

template <typename Raw, typename Policy>
bool checked_accumulated_product_matrix(bool subtract) {
  using Number = Matrix_Number<Raw, Policy>;
  for (const Arithmetic_Cell a_cell : ARITHMETIC_CELLS) {
    for (const Arithmetic_Cell x_cell : ARITHMETIC_CELLS) {
      for (const Arithmetic_Cell y_cell : ARITHMETIC_CELLS) {
        // These preconditions apply even if another operand is NaN.
        const bool infinity_times_zero
          = ((x_cell.kind == MINUS_INFINITY_CELL
              || x_cell.kind == PLUS_INFINITY_CELL)
             && y_cell.kind == FINITE_CELL && y_cell.finite == 0)
            || ((y_cell.kind == MINUS_INFINITY_CELL
                 || y_cell.kind == PLUS_INFINITY_CELL)
                && x_cell.kind == FINITE_CELL && x_cell.finite == 0);
        if (!Policy::check_inf_mul_zero && infinity_times_zero)
          continue;
        const Arithmetic_Model model
          = accumulated_product_model(subtract, a_cell, x_cell, y_cell);
        if ((model.cause == V_INF_ADD_INF && !Policy::check_inf_add_inf)
            || (model.cause == V_INF_SUB_INF && !Policy::check_inf_sub_inf))
          continue;
        for (const Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                 ROUND_DOWN | ROUND_STRICT_RELATION,
                 ROUND_UP | ROUND_STRICT_RELATION}) {
          for (const unsigned alias : {0U, 1U, 2U, 3U}) {
            // A single object cannot have two distinct initial values. Test
            // every triple separately, and only the mathematically matching
            // accumulator/input histories for each supported alias pattern.
            if ((alias == 1 && !same_arithmetic_cell(a_cell, x_cell))
                || (alias == 2 && !same_arithmetic_cell(a_cell, y_cell))
                || (alias == 3 && (!same_arithmetic_cell(a_cell, x_cell)
                                  || !same_arithmetic_cell(a_cell, y_cell))))
              continue;
            Number x, y, separate;
            if (!assign_cell(x, x_cell) || !assign_cell(y, y_cell)
                || !assign_cell(separate, a_cell))
              return false;
            Number& output = alias == 1 || alias == 3 ? x
                              : alias == 2 ? y : separate;
            const Number& right = alias == 3 ? x : y;
            const Result status = subtract
              ? sub_mul_assign_r(output, x, right, direction)
              : add_mul_assign_r(output, x, right, direction);
            const bool good
              = arithmetic_result_matches(output, status, model, direction)
                && (alias == 1 || alias == 3 || cell_is_preserved(x, x_cell))
                && (alias == 2 || cell_is_preserved(y, y_cell));
            if (!good) {
              nout << "accumulated product: subtract=" << subtract
                   << ", bytes=" << sizeof(Raw)
                   << ", integer=" << std::numeric_limits<Raw>::is_integer
                   << ", a=(" << a_cell.kind << ',' << a_cell.finite
                   << "), x=(" << x_cell.kind << ',' << x_cell.finite
                   << "), y=(" << y_cell.kind << ',' << y_cell.finite
                   << "), dir=" << direction << ", alias=" << alias
                   << ", status=" << status << ", model=" << model.kind
                   << ',' << model.finite << ',' << model.cause << '\n';
              return false;
            }
            if (assign_r(output, Raw(7), ROUND_NOT_NEEDED) != V_EQ
                || !cell_is_preserved(output, {FINITE_CELL, 7}))
              return false;
          }
        }
      }
    }
  }
  return true;
}

template <typename Policy>
bool supported_accumulated_product_matrix(bool subtract) {
  bool good = checked_accumulated_product_matrix<signed char, Policy>(subtract)
    && checked_accumulated_product_matrix<int, Policy>(subtract)
    && checked_accumulated_product_matrix<mpz_class, Policy>(subtract)
    && checked_accumulated_product_matrix<mpq_class, Policy>(subtract);
#if PPL_SUPPORTED_FLOAT
  good = checked_accumulated_product_matrix<float, Policy>(subtract) && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = checked_accumulated_product_matrix<double, Policy>(subtract) && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good = checked_accumulated_product_matrix<long double, Policy>(subtract) && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

bool checked_accumulated_product_policy_matrix(bool subtract) {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0)
    return false;
  const bool good
    = supported_accumulated_product_matrix<Debug_WRD_Extended_Number_Policy>(subtract)
      && supported_accumulated_product_matrix<Extended_Number_Policy>(subtract);
  return std::fesetenv(&saved) == 0 && good;
}

bool checked_add_multiply_accumulator_and_operand_policy_matrix() {
  return checked_accumulated_product_policy_matrix(false);
}
bool checked_subtract_multiply_accumulator_and_operand_policy_matrix() {
  return checked_accumulated_product_policy_matrix(true);
}

// Exercise the mixed operand policies separately from the same-policy matrix.
// The destination policy controls checking; input policies describe their
// existing representations. Reuse the independent exact arithmetic model.
template <typename Raw, typename Left_Policy, typename Right_Policy>
bool checked_accumulated_policy_matrix(bool subtract) {
  using Output = Matrix_Number<Raw, Debug_WRD_Extended_Number_Policy>;
  for (const Arithmetic_Cell z_cell : ARITHMETIC_CELLS) {
    for (const Arithmetic_Cell x_cell : ARITHMETIC_CELLS) {
      for (const Arithmetic_Cell y_cell : ARITHMETIC_CELLS) {
        const Arithmetic_Model model
          = accumulated_product_model(subtract, z_cell, x_cell, y_cell);
        for (const Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                 ROUND_DOWN | ROUND_STRICT_RELATION,
                 ROUND_UP | ROUND_STRICT_RELATION}) {
          Output output;
          Matrix_Number<Raw, Left_Policy> x;
          Matrix_Number<Raw, Right_Policy> y;
          if (!assign_cell(output, z_cell) || !assign_cell(x, x_cell)
              || !assign_cell(y, y_cell)) return false;
          const Result status = subtract
            ? sub_mul_assign_r(output, x, y, direction)
            : add_mul_assign_r(output, x, y, direction);
          if (!arithmetic_result_matches(output, status, model, direction)
              || !cell_is_preserved(x, x_cell) || !cell_is_preserved(y, y_cell)) {
            nout << "accumulated matrix: subtract=" << subtract
                 << ", bytes=" << sizeof(Raw) << ", z=(" << z_cell.kind
                 << ',' << z_cell.finite << "), x=(" << x_cell.kind << ','
                 << x_cell.finite << "), y=(" << y_cell.kind << ','
                 << y_cell.finite << "), dir=" << direction
                 << ", result=" << status << ", expected=" << model.kind
                 << ',' << model.finite << ',' << model.cause << '\n';
            return false;
          }
          if (assign_r(output, Raw(7), ROUND_NOT_NEEDED) != V_EQ
              || !cell_is_preserved(output, {FINITE_CELL, 7})) return false;
        }
      }
    }
  }
  return true;
}

template <typename Raw>
bool checked_accumulated_raw_matrix(bool subtract) {
  // Both are shipped policies. The checked destination diagnoses every
  // undefined extended operation; no unchecked source operation is invoked.
  return checked_accumulated_policy_matrix<Raw, Extended_Number_Policy,
    Debug_WRD_Extended_Number_Policy>(subtract)
    && checked_accumulated_policy_matrix<Raw, Debug_WRD_Extended_Number_Policy,
      Extended_Number_Policy>(subtract);
}

bool supported_accumulated_policy_matrix(bool subtract) {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) return false;
  bool good = checked_accumulated_raw_matrix<signed char>(subtract)
    && checked_accumulated_raw_matrix<int>(subtract)
    && checked_accumulated_raw_matrix<mpz_class>(subtract);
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

bool checked_add_multiply_cross_policy_three_operand_matrix() {
  return supported_accumulated_policy_matrix(false);
}
bool checked_subtract_multiply_cross_policy_three_operand_matrix() {
  return supported_accumulated_policy_matrix(true);
}

template <typename Left_Raw, typename Right_Raw>
bool heterogeneous_comparison_cells() {
  using Left_Policy = Debug_WRD_Extended_Number_Policy;
  using Right_Policy = Extended_Number_Policy;
  for (const Arithmetic_Cell x_cell : ARITHMETIC_CELLS) {
    if (std::is_same<Left_Raw, mpq_class>::value && x_cell.kind == NAN_CELL)
      continue;
    for (const Arithmetic_Cell y_cell : ARITHMETIC_CELLS) {
      if (std::is_same<Right_Raw, mpq_class>::value && y_cell.kind == NAN_CELL)
        continue;
      Matrix_Number<Left_Raw, Left_Policy> x;
      Matrix_Number<Right_Raw, Right_Policy> y;
      if (!assign_cell(x, x_cell) || !assign_cell(y, y_cell)) return false;
      const Result_Relation expected = comparison_model(x_cell, y_cell);
      const Result_Relation actual
        = Checked::cmp_ext<Left_Policy, Right_Policy>(x.raw_value(), y.raw_value());
      if (actual != expected || equal(x, y) != (expected == VR_EQ)
          || not_equal(x, y) != (expected != VR_EQ)
          || less_than(x, y) != (expected == VR_LT)
          || less_or_equal(x, y) != (expected == VR_LT || expected == VR_EQ)
          || greater_than(x, y) != (expected == VR_GT)
          || greater_or_equal(x, y) != (expected == VR_GT || expected == VR_EQ)
          || !cell_is_preserved(x, x_cell) || !cell_is_preserved(y, y_cell)) {
        nout << "heterogeneous comparison: bytes=" << sizeof(Left_Raw) << ','
             << sizeof(Right_Raw) << ", x=(" << x_cell.kind << ','
             << x_cell.finite << "), y=(" << y_cell.kind << ',' << y_cell.finite
             << "), expected=" << expected << ", computed=" << actual << '\n';
        return false;
      }
    }
  }
  return true;
}

template <typename Left, typename Right>
bool heterogeneous_comparison_pair() {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) return false;
  const bool good = heterogeneous_comparison_cells<Left, Right>()
    && heterogeneous_comparison_cells<Right, Left>();
  return std::fesetenv(&saved) == 0 && good;
}

bool checked_mixed_integer_widths_compare_finite_and_special_values() {
  return heterogeneous_comparison_pair<signed char, long long>();
}
bool checked_gmp_and_native_integers_compare_finite_and_special_values() {
  return heterogeneous_comparison_pair<mpz_class, int>();
}
bool checked_rational_and_native_integers_compare_finite_and_special_values() {
  return heterogeneous_comparison_pair<mpq_class, int>();
}
bool checked_native_precisions_compare_finite_and_special_values() {
  bool good = true;
#if PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE
  good = heterogeneous_comparison_pair<float, double>() && good;
#endif // PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_DOUBLE && PPL_SUPPORTED_LONG_DOUBLE
  good = heterogeneous_comparison_pair<double, long double>() && good;
#endif // PPL_SUPPORTED_DOUBLE && PPL_SUPPORTED_LONG_DOUBLE
  return good;
}
bool checked_gmp_integer_and_native_floats_compare_finite_and_special_values() {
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
bool checked_rational_and_native_floats_compare_finite_and_special_values() {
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
  DO_TEST(checked_rational_and_native_integers_compare_finite_and_special_values);
  DO_TEST(checked_native_precisions_compare_finite_and_special_values);
  DO_TEST(checked_gmp_integer_and_native_floats_compare_finite_and_special_values);
  DO_TEST(checked_rational_and_native_floats_compare_finite_and_special_values);
END_MAIN

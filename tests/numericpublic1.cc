/* Installed public numerical interfaces.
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

#include <ppl.hh>
#include <iostream>
#include <sstream>

namespace PPL = Parma_Polyhedra_Library;

namespace {

/*! @verifies PPL-SPEC-000122 Checks installed Result field extraction.
    @verifies PPL-SPEC-000124 Checks installed rounding-direction composition.
*/
bool
protocols() {
  const PPL::Rounding_Dir down = PPL::ROUND_DOWN | PPL::ROUND_STRICT_RELATION;
  return PPL::result_class(PPL::V_GT_MINUS_INFINITY) ==
           PPL::VC_MINUS_INFINITY &&
         PPL::result_relation(PPL::V_GT_MINUS_INFINITY) == PPL::VR_GT &&
         PPL::round_down(down) && !PPL::round_up(down);
}

/*! @verifies PPL-SPEC-000161 Checks installed native/checked integral
   assignment.
    @verifies PPL-SPEC-000162 Checks installed unbounded-to-native assignment.
    @verifies PPL-SPEC-000261 Checks installed native-to-unbounded assignment.
    @verifies PPL-SPEC-000262 Checks installed directed rational-to-unbounded
   bounds.
*/
bool
integral_conversions() {
  PPL::Checked_Number<int, PPL::Check_Overflow_Policy<int>> checked;
  mpz_class integer(0);
  const mpq_class fraction(-7, 2);
  if (PPL::assign_r(checked, -17L, PPL::ROUND_NOT_NEEDED) != PPL::V_EQ ||
      checked.raw_value() != -17 ||
      PPL::assign_r(integer, checked, PPL::ROUND_NOT_NEEDED) != PPL::V_EQ ||
      integer != -17) {
    return false;
  }
  int native = 0;
  return PPL::assign_r(native, integer, PPL::ROUND_NOT_NEEDED) == PPL::V_EQ &&
         native == -17 &&
         PPL::assign_r(integer, fraction,
                       PPL::ROUND_DOWN | PPL::ROUND_STRICT_RELATION) ==
           PPL::V_GT &&
         integer == -4 && fraction == mpq_class(-7, 2);
}

/*! @verifies PPL-SPEC-000091 Checks installed exact rational assignment.
    @verifies PPL-SPEC-000093 Checks installed rational arithmetic.
*/
bool
rational_arithmetic() {
  const mpq_class half(1, 2), third(1, 3);
  mpq_class result;
  return PPL::assign_r(result, -3, PPL::ROUND_NOT_NEEDED) == PPL::V_EQ &&
         result == -3 &&
         PPL::add_assign_r(result, half, third, PPL::ROUND_NOT_NEEDED) ==
           PPL::V_EQ &&
         result == mpq_class(5, 6) && half == mpq_class(1, 2) &&
         third == mpq_class(1, 3);
}

struct Installed_Stream_Policy : PPL::Check_Overflow_Policy<int> {
  static constexpr PPL::Rounding_Dir ROUND_DEFAULT_INPUT = PPL::ROUND_DOWN;
  static constexpr PPL::Rounding_Dir ROUND_DEFAULT_OPERATOR =
    PPL::ROUND_NOT_NEEDED;
  inline static unsigned calls = 0;
  inline static PPL::Result last = PPL::V_EMPTY;

  static void
  handle_result(PPL::Result result) {
    ++calls;
    last = result;
  }
};

/*! @verifies PPL-SPEC-000525 Checks installed exact-radix/fraction token
   syntax.
    @verifies PPL-SPEC-000526 Checks installed canonical rational input and
   retained framing.
    @verifies PPL-SPEC-000527 Checks installed directed integral input and
   unbounded token precision.
    @verifies PPL-SPEC-000529 Checks installed mathematical rational output.
    @verifies PPL-SPEC-000530 Checks installed checked-stream policy dispatch
   and syntax failure.
*/
bool
text_interfaces() {
  mpq_class rational;
  std::istringstream exact("16^^A.8/2 NEXT");
  if (PPL::input(rational, exact, PPL::ROUND_UP) != PPL::V_EQ ||
      rational != mpq_class(21, 4)) {
    return false;
  }
  std::string next;
  if (!(exact >> next) || next != "NEXT") {
    return false;
  }
  int integer = 0;
  std::istringstream fraction("-7/2;");
  if (PPL::input(integer, fraction,
                 PPL::ROUND_DOWN | PPL::ROUND_STRICT_RELATION) != PPL::V_GT ||
      integer != -4 || fraction.peek() != ';') {
    return false;
  }
  const char* const digits = "1234567890123456789012345678901234567890";
  std::istringstream large(digits);
  mpz_class unbounded;
  if (PPL::input(unbounded, large,
                 PPL::ROUND_NOT_NEEDED | PPL::ROUND_STRICT_RELATION) !=
        PPL::V_EQ ||
      unbounded != mpz_class(digits)) {
    return false;
  }
  std::ostringstream output;
  if (PPL::output(output, rational, PPL::Numeric_Format(),
                  PPL::ROUND_IGNORE) != PPL::V_EQ ||
      output.str() != "21/4") {
    return false;
  }
  PPL::Checked_Number<int, Installed_Stream_Policy> checked;
  Installed_Stream_Policy::calls = 0;
  std::istringstream checked_input("17");
  if (&(checked_input >> checked) != &checked_input ||
      checked.raw_value() != 17 || Installed_Stream_Policy::calls != 1 ||
      Installed_Stream_Policy::last != PPL::V_EQ) {
    return false;
  }
  std::ostringstream checked_output;
  if (&(checked_output << checked) != &checked_output ||
      checked_output.str() != "17" || checked.raw_value() != 17 ||
      Installed_Stream_Policy::calls != 2) {
    return false;
  }
  std::istringstream invalid("bad");
  invalid >> checked;
  return invalid.fail() && Installed_Stream_Policy::calls == 2;
}

/*! @verifies PPL-SPEC-000551 Checks installed policy-independent storage
   operations and explicit conversion handling.
    @verifies PPL-SPEC-000556 Checks installed zero initialization and
   independent copies.
    @verifies PPL-SPEC-000557 Checks installed converting construction and
   assignment handling.
    @verifies PPL-SPEC-000558 Checks installed raw references and independent
   value conversion.
    @verifies PPL-SPEC-000559 Checks installed value swap and retained storage
   references.
    @verifies PPL-SPEC-000577 Checks installed native integer classification.
    @verifies PPL-SPEC-000560 Checks installed native storage-size queries.
*/
bool
scalar_objects() {
  static_assert(PPL::Native_Number<int> && PPL::Native_Number<mpq_class>);
  static_assert(!PPL::Native_Number<bool> && !PPL::Native_Number<const int>);
  static_assert(PPL::C_Integer_Type<unsigned long long>);
  static_assert(!PPL::C_Integer_Type<double> && !PPL::C_Integer_Type<mpq_class>);
  using Number = PPL::Checked_Number<int, Installed_Stream_Policy>;
  static_assert(PPL::Native_Or_Checked_Number<Number>);
  static_assert(!PPL::Native_Or_Checked_Number<const Number>);
  static_assert(PPL::Special_Marker<PPL::Plus_Infinity>);
  static_assert(!PPL::Special_Marker<int>);
  static_assert(PPL::Interval_Singleton<Number>);
  static_assert(PPL::Interval_Like<PPL::Rational_Interval>);
  static_assert(PPL::Interval_Source<int>);
  static_assert(!PPL::Interval_Source<PPL::Variable>);
  static_assert(!std::is_constructible_v<PPL::Rational_Interval, bool>);
  static_assert(!std::is_constructible_v<PPL::Rational_Interval, PPL::Variable>);
  Installed_Stream_Policy::calls = 0;
  Number first;
  if (first.raw_value() != 0 || Installed_Stream_Policy::calls != 0) {
    return false;
  }
  first.raw_value() = 7;
  Number second(first);
  int& retained = PPL::raw_value(first);
  const Number& source = first;
  if (&PPL::raw_value(source) != &retained ||
      &second.raw_value() == &retained) {
    return false;
  }
  second.raw_value() = -3;
  PPL::swap(first, second);
  const int converted = first;
  if (&first.raw_value() != &retained || retained != -3 || converted != -3 ||
      second.raw_value() != 7 || PPL::external_memory_in_bytes(first) != 0 ||
      PPL::total_memory_in_bytes(first) != sizeof(int) ||
      Installed_Stream_Policy::calls != 0) {
    return false;
  }
  Number third(17, PPL::ROUND_NOT_NEEDED);
  if (third.raw_value() != 17 || Installed_Stream_Policy::calls != 1 ||
      Installed_Stream_Policy::last != PPL::V_EQ) {
    return false;
  }
  if (&(third = first) != &third || third.raw_value() != -3 ||
      Installed_Stream_Policy::calls != 1) {
    return false;
  }
  return &(third = 11) == &third && third.raw_value() == 11 &&
         first.raw_value() == -3 && Installed_Stream_Policy::calls == 2 &&
         Installed_Stream_Policy::last == PPL::V_EQ;
}

/*! @verifies PPL-SPEC-000571 Checks installed exact scalar ASCII records.
    @verifies PPL-SPEC-000574 Checks installed scalar record stream delivery
   and framing.
    @verifies PPL-SPEC-000575 Checks installed exact scalar comparisons and
   sign.
*/
bool
persistence_and_ordering() {
  const mpq_class value(3, 2);
  const mpz_class integer(2);
  std::ostringstream output;
  PPL::ascii_dump(output, value);
  if (output.str() != "3/2") {
    return false;
  }
  mpq_class restored;
  std::istringstream input(output.str() + " NEXT");
  if (!PPL::ascii_load(input, restored) || restored != value) {
    return false;
  }
  std::string next;
  return (input >> next) && next == "NEXT" && PPL::cmp(value, integer) < 0 &&
         PPL::sgn(value) == 1 && PPL::less_than(value, integer) &&
         PPL::less_or_equal(value, integer) &&
         !PPL::greater_than(value, integer) &&
         !PPL::greater_or_equal(value, integer) &&
         !PPL::equal(value, integer) && PPL::not_equal(value, integer);
}

/*! @verifies PPL-SPEC-000502 Checks an installed exact rational square root.
    @verifies PPL-SPEC-000503 Checks installed precision selection and
   restoration without explicit initialization.
*/
bool
rational_square_root() {
  const unsigned old = PPL::irrational_precision();
  PPL::set_irrational_precision(4);
  mpq_class root;
  const bool ok =
    PPL::irrational_precision() == 4 &&
    PPL::sqrt_assign_r(root, mpq_class(4),
                       PPL::ROUND_DOWN | PPL::ROUND_STRICT_RELATION) ==
      PPL::V_EQ &&
    root == 2;
  PPL::set_irrational_precision(old);
  return ok && PPL::irrational_precision() == old;
}

/*! @verifies PPL-SPEC-000511 Checks installed unbounded named arithmetic.
    @verifies PPL-SPEC-000512 Checks installed unbounded accumulation.
    @verifies PPL-SPEC-000513 Checks installed directed unbounded division.
    @verifies PPL-SPEC-000514 Checks installed truncated quotient and
   remainder.
    @verifies PPL-SPEC-000515 Checks installed exact dyadic scaling and
   directed dyadic division.
    @verifies PPL-SPEC-000516 Checks installed centered and nonnegative
   integer residues.
*/
bool
unbounded_arithmetic() {
  const mpz_class x(7), y(2), negative(-7);
  mpz_class value;
  return PPL::add_assign_r(value, x, y, PPL::ROUND_IGNORE) == PPL::V_EQ &&
         value == 9 &&
         PPL::add_mul_assign_r(value, x, y, PPL::ROUND_IGNORE) == PPL::V_EQ &&
         value == 23 &&
         PPL::div_assign_r(value, x, y,
                           PPL::ROUND_DOWN | PPL::ROUND_STRICT_RELATION) ==
           PPL::V_GT &&
         value == 3 &&
         PPL::idiv_assign_r(value, x, y, PPL::ROUND_IGNORE) == PPL::V_EQ &&
         value == 3 &&
         PPL::rem_assign_r(value, x, y, PPL::ROUND_IGNORE) == PPL::V_EQ &&
         value == 1 &&
         PPL::mul_2exp_assign_r(value, x, 4, PPL::ROUND_IGNORE) ==
           PPL::V_EQ &&
         value == 112 &&
         PPL::div_2exp_assign_r(value, x, 1,
                                PPL::ROUND_DOWN |
                                  PPL::ROUND_STRICT_RELATION) == PPL::V_GT &&
         value == 3 &&
         PPL::smod_2exp_assign_r(value, x, 2, PPL::ROUND_IGNORE) ==
           PPL::V_EQ &&
         value == -1 &&
         PPL::umod_2exp_assign_r(value, negative, 2, PPL::ROUND_IGNORE) ==
           PPL::V_EQ &&
         value == 1 && x == 7 && y == 2;
}

/*! @verifies PPL-SPEC-000517 Checks installed unbounded gcd and lcm.
    @verifies PPL-SPEC-000518 Checks an installed extended-gcd identity.
    @verifies PPL-SPEC-000519 Checks an installed exact directed integer root.
*/
bool
unbounded_functions() {
  const mpz_class x(7), y(2);
  mpz_class value, g, left, right;
  return PPL::gcd_assign_r(value, x, y, PPL::ROUND_IGNORE) == PPL::V_EQ &&
         value == 1 &&
         PPL::lcm_assign_r(value, x, y, PPL::ROUND_IGNORE) == PPL::V_EQ &&
         value == 14 &&
         PPL::gcdext_assign_r(g, left, right, x, y, PPL::ROUND_IGNORE) ==
           PPL::V_EQ &&
         g == 1 && left * x + right * y == g &&
         PPL::sqrt_assign_r(value, mpz_class(9),
                            PPL::ROUND_DOWN | PPL::ROUND_STRICT_RELATION) ==
           PPL::V_EQ &&
         value == 3 && x == 7 && y == 2;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*! @verifies PPL-SPEC-000201 Checks installed exact rational-to-native
   floating assignment.
    @verifies PPL-SPEC-000202 Checks an installed exact finite directed bound.
    @verifies PPL-SPEC-000241 Checks installed finite floating-to-integral
   assignment.
    @verifies PPL-SPEC-000243 Checks installed truncation toward zero.
    @verifies PPL-SPEC-000321 Checks installed native/checked infinity
   predicates.
    @verifies PPL-SPEC-000322 Checks installed selective checked-value
   classification.
    @verifies PPL-SPEC-000323 Checks installed finite integrality queries.
    @verifies PPL-SPEC-000324 Checks installed typed infinity assignment.
    @verifies PPL-SPEC-000481 Checks installed finite add/sub result-returning
   interfaces.
    @verifies PPL-SPEC-000482 Checks installed finite multiplication.
    @verifies PPL-SPEC-000483 Checks installed finite division by a nonzero
   source.
    @verifies PPL-SPEC-000484 Checks delegated exact-value payloads and lazy
   result codes.
    @verifies PPL-SPEC-000501 Checks an installed exact native square root.
    @verifies PPL-SPEC-000504 Checks installed native power-of-two addition.
    @verifies PPL-SPEC-000505 Checks installed native power-of-two scaling.
    @verifies PPL-SPEC-000506 Checks an installed exact integer quotient.
    @verifies PPL-SPEC-000507 Checks an installed exact truncating remainder.
    @verifies PPL-SPEC-000508 Checks installed centered native residues.
    @verifies PPL-SPEC-000509 Checks installed nonnegative native residues.
    @verifies PPL-SPEC-000521 Checks an installed native product accumulation.
    @verifies PPL-SPEC-000522 Checks installed native product subtraction.
    @verifies PPL-SPEC-000523 Checks delegated accumulation status and exact
   stored values.
    @verifies PPL-SPEC-000528 Checks installed exact floating token
   conversion.
    @verifies PPL-SPEC-000529 Checks installed exact mathematical floating
   output.
    @verifies PPL-SPEC-000572 Checks installed finite floating byte-record
   output.
    @verifies PPL-SPEC-000573 Checks installed finite floating byte-record
   reload.
    @verifies PPL-SPEC-000576 Checks installed mixed floating/rational
   comparison.
*/
template <typename F>
bool
floating_interfaces() {
  const mpq_class fraction(3, 2);
  F value = F(0);
  std::istringstream token("1.5;");
  std::ostringstream mathematical;
  std::ostringstream record;
  PPL::ascii_dump(record, F(1.5));
  std::istringstream reload(record.str());
  F restored = F(0);
  if (!PPL::ascii_load(reload, restored) || restored != F(1.5) ||
      PPL::cmp(restored, fraction) != 0 || !PPL::equal(restored, fraction) ||
      PPL::not_equal(restored, fraction)) {
    return false;
  }
  if (PPL::input(value, token, PPL::ROUND_IGNORE) != PPL::V_EQ ||
      value != F(1.5) || token.peek() != ';' ||
      PPL::output(mathematical, value, PPL::Numeric_Format(),
                  PPL::ROUND_IGNORE) != PPL::V_EQ ||
      mathematical.str() != "1.5") {
    return false;
  }

  if (PPL::assign_r(value, fraction, PPL::ROUND_DOWN) != PPL::V_EQ ||
      value != F(1.5) || PPL::is_integer(value)) {
    return false;
  }
  int truncated = 0;
  if (PPL::assign_r(truncated, value, PPL::ROUND_IGNORE) != PPL::V_LGE ||
      truncated != 1 || fraction != mpq_class(3, 2)) {
    return false;
  }
  PPL::Checked_Number<F, PPL::Check_Overflow_Policy<F>> checked;
  if (PPL::assign_r(checked, F(2), PPL::ROUND_NOT_NEEDED) != PPL::V_EQ ||
      checked.classify() != PPL::V_GT || !PPL::is_integer(checked) ||
      PPL::is_not_a_number(checked) || PPL::infinity_sign(checked) != 0) {
    return false;
  }
  if (PPL::add_assign_r(value, F(1.5), F(2.5), PPL::ROUND_IGNORE) !=
        PPL::V_LGE ||
      value != F(4) ||
      PPL::sub_assign_r(value, value, F(1), PPL::ROUND_IGNORE) !=
        PPL::V_LGE ||
      value != F(3) ||
      PPL::mul_assign_r(value, value, F(2), PPL::ROUND_IGNORE) !=
        PPL::V_LGE ||
      value != F(6) ||
      PPL::div_assign_r(value, value, F(4), PPL::ROUND_IGNORE) !=
        PPL::V_LGE ||
      value != F(1.5)) {
    return false;
  }
  if (PPL::sqrt_assign_r(value, F(4), PPL::ROUND_IGNORE) != PPL::V_LGE ||
      value != F(2) ||
      PPL::add_2exp_assign_r(value, value, 3, PPL::ROUND_IGNORE) !=
        PPL::V_LGE ||
      value != F(10) ||
      PPL::mul_2exp_assign_r(value, value, 2, PPL::ROUND_IGNORE) !=
        PPL::V_LGE ||
      value != F(40) ||
      PPL::add_mul_assign_r(value, F(2), F(3), PPL::ROUND_IGNORE) !=
        PPL::V_LGE ||
      value != F(46) ||
      PPL::sub_mul_assign_r(value, F(2), F(3), PPL::ROUND_IGNORE) !=
        PPL::V_LGE ||
      value != F(40) ||
      PPL::idiv_assign_r(value, F(8), F(2), PPL::ROUND_IGNORE) != PPL::V_EQ ||
      value != F(4) ||
      PPL::rem_assign_r(value, F(7), F(2), PPL::ROUND_IGNORE) != PPL::V_EQ ||
      value != F(1) ||
      PPL::smod_2exp_assign_r(value, F(7), 2, PPL::ROUND_IGNORE) !=
        PPL::V_EQ ||
      value != F(-1) ||
      PPL::umod_2exp_assign_r(value, F(7), 2, PPL::ROUND_IGNORE) !=
        PPL::V_EQ ||
      value != F(3)) {
    return false;
  }
  const PPL::Plus_Infinity plus;
  return PPL::assign_r(checked, plus, PPL::ROUND_DOWN) ==
           PPL::V_EQ_PLUS_INFINITY &&
         PPL::is_plus_infinity(checked) && !PPL::is_minus_infinity(checked) &&
         PPL::infinity_sign(checked) == 1 &&
         checked.classify() == PPL::V_EQ_PLUS_INFINITY &&
         checked.classify(false, false, true) == PPL::V_GT;
}
#endif

struct Special_Order_Policy : PPL::Check_Overflow_Policy<long> {
  static constexpr bool has_infinity = true, has_nan = true,
                        convertible = false;
};

/*! @verifies PPL-SPEC-000920 Checks installed infinity order, quiet unordered
    predicates, operand history and source policies without defaults/handlers.
 */
bool
special_ordering() {
  using S = PPL::Checked_Number<long, Special_Order_Policy>;
  S lower, upper, unordered;
  if (PPL::assign_r(lower, PPL::MINUS_INFINITY, PPL::ROUND_UP) !=
        PPL::V_EQ_MINUS_INFINITY ||
      PPL::assign_r(upper, PPL::PLUS_INFINITY, PPL::ROUND_UP) !=
        PPL::V_EQ_PLUS_INFINITY ||
      PPL::assign_r(unordered, PPL::NOT_A_NUMBER, PPL::ROUND_UP) !=
        PPL::V_NAN) {
    return false;
  }
  const S copied(upper);
  if (PPL::sgn(lower) != -1 || PPL::sgn(upper) != 1 ||
      PPL::cmp(lower, upper) >= 0 || PPL::cmp(upper, copied) != 0 ||
      !PPL::less_than(lower, 7) || !PPL::greater_than(upper, 7) ||
      !PPL::equal(upper, copied) || PPL::not_equal(upper, copied) ||
      PPL::equal(unordered, unordered) ||
      !PPL::not_equal(unordered, unordered) ||
      PPL::less_than(unordered, lower) ||
      PPL::less_or_equal(upper, unordered) ||
      PPL::greater_than(unordered, upper) ||
      PPL::greater_or_equal(lower, unordered) || !(lower < upper) ||
      !(upper == copied) || !(unordered != unordered) || unordered <= upper ||
      lower >= unordered) {
    return false;
  }
  upper.raw_value() = 17;
  return PPL::is_plus_infinity(copied) && PPL::is_minus_infinity(lower) &&
         PPL::is_not_a_number(unordered) &&
         PPL::greater_than(copied, upper) &&
         PPL::less_or_equal(upper, copied);
}

} // namespace

int
main() {
  bool result = protocols() && integral_conversions() &&
                rational_arithmetic() && rational_square_root() &&
                unbounded_arithmetic() && unbounded_functions() &&
                text_interfaces() && scalar_objects() &&
                persistence_and_ordering() && special_ordering();
#if PPL_SUPPORTED_FLOAT
  result = result && floating_interfaces<float>();
#endif
#if PPL_SUPPORTED_DOUBLE
  result = result && floating_interfaces<double>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = result && floating_interfaces<long double>();
#endif
  if (!result) {
    std::cerr << "Installed numerical interfaces failed.\n";
  }
  return result ? 0 : 1;
}

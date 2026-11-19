/* Test number input and output.
   Copyright (C) 2001-2010 Roberto Bagnara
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

#include "ppl_test.hh"
#include <limits>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <array>
#include <streambuf>

namespace {

using namespace Checked;

/*!
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
  @verifies PPL-SPEC-000529
*/
struct Test_Extended_Number_Policy {
  static constexpr bool check_overflow = true;
  [[maybe_unused]] static constexpr bool check_inf_add_inf = false;
  [[maybe_unused]] static constexpr bool check_inf_sub_inf = false;
  [[maybe_unused]] static constexpr bool check_inf_mul_zero = false;
  [[maybe_unused]] static constexpr bool check_div_zero = false;
  [[maybe_unused]] static constexpr bool check_inf_div_inf = false;
  [[maybe_unused]] static constexpr bool check_inf_mod = false;
  [[maybe_unused]] static constexpr bool check_sqrt_neg = false;
  static constexpr bool has_nan = true;
  static constexpr bool has_infinity = true;
  [[maybe_unused]] static constexpr bool check_fpu_inexact = false;
  [[maybe_unused]] static constexpr bool check_fpu_nan_result = true;
  /* @verifies PPL-SPEC-000527 */
  static void handle_result(Result r);
};

inline void
Test_Extended_Number_Policy::handle_result(Result r) {
  if (r == V_NAN)
    return;
  Extended_Number_Policy::handle_result(r);
}

/*!
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
*/
bool
aux_test(std::string input_string,
         std::string expected_output,
         std::string expected_residual,
         Result expected_result) {
  std::stringstream input_stream(input_string);
  Checked_Number<mpq_class, Test_Extended_Number_Policy> value;
  Result result = input(value, input_stream, ROUND_UP);
  // NOTE: clear input_stream status bits, since otherwise the next call
  // to getline will retrieve nothing at all.
  input_stream.clear();
  std::string residual;
  getline(input_stream, residual, '\0');
  std::stringstream output_stream;
  output_stream << value;
  std::string output = output_stream.str();

  bool ok = (result == expected_result
             && residual == expected_residual
             && output == expected_output);

  nout << "input = \"" << input_string << "\""
       << endl
       << "expected result = " << expected_result
       << ", actual result = " << result
       << endl
       << "expected value = \"" << expected_output << "\""
       << ", actual value = \"" << output << "\""
       << endl
       << "expected residual = \"" << expected_residual << "\""
       << ", actual residual = \"" << residual << "\""
       << endl;

  return ok;
}

// Testing symbols.
/*! @verifies PPL-SPEC-000526 Checks recognized special tokens and stream outcomes. */
bool
parse_infinity_and_nan_symbols() {
  return aux_test("inf", "+inf", "", V_EQ_PLUS_INFINITY)
    && aux_test("InF", "+inf", "", V_EQ_PLUS_INFINITY)
    && aux_test("+inF", "+inf", "", V_EQ_PLUS_INFINITY)
    && aux_test("-InF", "-inf", "", V_EQ_MINUS_INFINITY)
    && aux_test("-InFinity", "-inf", "inity", V_EQ_MINUS_INFINITY)
    && aux_test("Inf7", "+inf", "7", V_EQ_PLUS_INFINITY)
    && aux_test("nan", "nan", "", V_NAN)
    && aux_test("NAN", "nan", "", V_NAN)
    && aux_test("Nan", "nan", "", V_NAN);
}

// Testing symbols with trailing input and errors.
/*! @verifies PPL-SPEC-000526 Checks recognized special tokens and stream outcomes. */
bool
parse_special_symbols_with_trailing_input() {
  return aux_test("nAn+", "nan", "+", V_NAN)
    && aux_test("naN/", "nan", "/", V_NAN)
    && aux_test("nAN/0", "nan", "/0", V_NAN)
    && aux_test("nAN/-3", "nan", "/-3", V_NAN)
    && aux_test("inF/3", "+inf", "/3", V_EQ_PLUS_INFINITY)
    && aux_test("Inf/-3", "+inf", "/-3", V_EQ_PLUS_INFINITY)
    && aux_test("-inf/-3", "-inf", "/-3", V_EQ_MINUS_INFINITY)
    && aux_test("-NAn", "nan", "NAn", V_CVT_STR_UNK);
}

// Testing integers.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
parse_integer_signs_and_whitespace() {
  return aux_test("  -  2", "nan", "  2", V_CVT_STR_UNK)
    && aux_test("15", "15", "", V_EQ)
    && aux_test("34976098", "34976098", "", V_EQ)
    && aux_test("34976098349760983497609834976098",
                "34976098349760983497609834976098", "", V_EQ)
    && aux_test("3/-inf", "nan", "", V_CVT_STR_UNK)
    && aux_test("+77", "77", "", V_EQ)
    && aux_test("-77", "-77", "", V_EQ)
    && aux_test("-7777777777777777777777777",
                "-7777777777777777777777777", "", V_EQ)
    && aux_test("-77 ", "-77", " ", V_EQ)
    && aux_test("-77   ", "-77", "   ", V_EQ)
    && aux_test("-77ab", "-77", "ab", V_EQ)
    && aux_test("-77,33", "-77", ",33", V_EQ)
    && aux_test(" -  2", "nan", "  2", V_CVT_STR_UNK);
}

// Testing fractions.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
parse_decimal_fractions() {
  return aux_test("71.3", "713/10", "", V_EQ)
    && aux_test("0.123456", "1929/15625", "", V_EQ)
    && aux_test("12345678910111213141516.12345678910111213141516",
                "308641972752780328537903086419727527803285379/25000000000000000000000",
                "", V_EQ)
    && aux_test("0.123456 101", "1929/15625", " 101", V_EQ)
    && aux_test("0.123456   101", "1929/15625", "   101", V_EQ)
    && aux_test("0.123456     ", "1929/15625", "     ", V_EQ)
    && aux_test(".499975", "19999/40000", "", V_EQ)
    && aux_test(".333", "333/1000", "", V_EQ)
    && aux_test("+.333", "333/1000", "", V_EQ)
    && aux_test("-.333", "-333/1000", "", V_EQ)
    && aux_test(".0x333", "0", "x333", V_EQ);
}

// Testing exponent.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
parse_decimal_exponents() {
  return aux_test("15e1", "150", "", V_EQ)
    && aux_test("15*^8", "1500000000", "", V_EQ)
    && aux_test("1*^009", "1000000000", "", V_EQ)
    && aux_test("15*^111",
                "15000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000",
                "", V_EQ)
    && aux_test("151515e+1", "1515150", "", V_EQ)
    && aux_test("151515151515151515e+1", "1515151515151515150", "", V_EQ)
    && aux_test("9200e-2", "92", "", V_EQ)
    && aux_test("15*^7e4", "150000000", "e4", V_EQ)
    && aux_test("15*^6/", "nan", "", V_CVT_STR_UNK)
    && aux_test("9200e", "nan", "", V_CVT_STR_UNK)
    && aux_test("9200ea", "nan", "a", V_CVT_STR_UNK)
    && aux_test("9200*^", "nan", "", V_CVT_STR_UNK)
    && aux_test("9200*^b", "nan", "b", V_CVT_STR_UNK)
    // Exponent and fraction.
    && aux_test("5.3e3", "5300", "", V_EQ)
    && aux_test("2.2e-1", "11/50", "", V_EQ)
    && aux_test("5.33333*^-4", "533333/1000000000", "", V_EQ)
    && aux_test("-2.20001*^+3", "-220001/100", "", V_EQ)
    && aux_test("7.e", "nan", "", V_CVT_STR_UNK)
    && aux_test("7.0 e3", "7", " e3", V_EQ);
}

// Testing exponent size limit.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
reject_oversized_exponents() {
  std::stringstream ss;
  ss << "1e" << (LONG_MAX / 10) + 1 << "0";
  std::stringstream ss2;
  ss2 << "1e" << (LONG_MAX / 10) << (LONG_MAX % 10) + 1;
  return aux_test(ss.str(), "nan", "", V_CVT_STR_UNK)
    && aux_test(ss2.str(), "nan", "", V_CVT_STR_UNK);
}

// Testing hexadecimals.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
parse_hexadecimal_integers() {
  return aux_test("0x", "nan", "", V_CVT_STR_UNK)
    && aux_test("0xx", "nan", "x", V_CVT_STR_UNK)
    && aux_test("0x0.f", "15/16", "", V_EQ)
    && aux_test("0x.f", "15/16", "", V_EQ)
    && aux_test("0x.fp3", "15/2", "", V_EQ)
    && aux_test("16^^.fp3", "15/2", "", V_EQ)
    && aux_test("0x100p-9", "1/2", "", V_EQ)
    && aux_test("16^^100p-9", "1/2", "", V_EQ)
    && aux_test("100p-9", "nan", "p-9", V_CVT_STR_UNK)
    && aux_test("0x.f*^1", "15", "", V_EQ)
    && aux_test("0x-f", "nan", "-f", V_CVT_STR_UNK)
    && aux_test("0xfa", "250", "", V_EQ)
    && aux_test("-0xfa", "-250", "", V_EQ)
    && aux_test("-0x000000000000000000000000fa", "-250", "", V_EQ)
    && aux_test("-0xfaz", "-250", "z", V_EQ)
    && aux_test("-0xfa .", "-250", " .", V_EQ)
    && aux_test("0xfa0xfa", "4000", "xfa", V_EQ)
    && aux_test("0x0b123", "45347", "", V_EQ);
}

// Testing hexadecimals fractions and exponents.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
parse_hexadecimal_fractions_and_exponents() {
  return
    // Fraction.
    aux_test("0xfa.a", "2005/8", "", V_EQ)
    && aux_test("0xfa.ay", "2005/8", "y", V_EQ)
    && aux_test("-0xfa.", "-250", "", V_EQ)
    // Exponent.
    && aux_test("0x1e2", "482", "", V_EQ)
    && aux_test("0x1*^2", "256", "", V_EQ)
    && aux_test("0x1*^2-1", "256", "-1", V_EQ)
    // Fraction and exponent.
    && aux_test("0x0.1*^3", "256", "", V_EQ)
    && aux_test("-0x29382a093589c501594f729e672567.2f09f342582b4598*^-2",
                "-493504168323155221903720496056512238754896365637429427/590295810358705651712",
                "", V_EQ)
    && aux_test("-0x29382a093589c501594f729e672567.2f09f342582b4598*^-20",
                "-493504168323155221903720496056512238754896365637429427/2787593149816327892691964784081045188247552",
                "", V_EQ)
    && aux_test("-0x29382a093589c501594f729e672567.2f09f342582b4598*^-20b",
                "-493504168323155221903720496056512238754896365637429427/2787593149816327892691964784081045188247552",
                "b", V_EQ)
    && aux_test("0x0.1*^3   -0", "256", "   -0", V_EQ);
}

// Testing bases.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
parse_explicit_radix_integers() {
  return aux_test("3^^", "nan", "", V_CVT_STR_UNK)
    && aux_test("3^^z", "nan", "z", V_CVT_STR_UNK)
    && aux_test("^^3", "nan", "^^3", V_CVT_STR_UNK)
    && aux_test("3^^1", "1", "", V_EQ)
    && aux_test("2^^0", "0", "", V_EQ)
    && aux_test("2^^1", "1", "", V_EQ)
    && aux_test("2^^10", "2", "", V_EQ)
    && aux_test("2^^11", "3", "", V_EQ)
    && aux_test("36^^z", "35", "", V_EQ)
    && aux_test("36^^yz", "1259", "", V_EQ)
    && aux_test("36^^xyz", "44027", "", V_EQ)
    && aux_test("37^^2", "nan", "^2", V_CVT_STR_UNK)
    && aux_test("37^^1.1", "nan", "^1.1", V_CVT_STR_UNK)
    && aux_test("2^^113", "3", "3", V_EQ)
    && aux_test("2^^11 3", "3", " 3", V_EQ)
    && aux_test("3^^e2", "nan", "e2", V_CVT_STR_UNK);
}

// Testing bases with fractions and exponents.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
parse_explicit_radix_fractions_and_exponents() {
  return
    // Fraction.
    aux_test("2^^11.1", "7/2", "", V_EQ)
    && aux_test("2^^11.1a", "7/2", "a", V_EQ)
    && aux_test("2^^11.1.", "7/2", ".", V_EQ)
    && aux_test("2^^11.1   ", "7/2", "   ", V_EQ)
    // Exponent.
    && aux_test("10^^2e3", "2000", "", V_EQ)
    && aux_test("8^^2e3", "1024", "", V_EQ)
    && aux_test("8^^2e38", "41538374868278621028243970633760768", "", V_EQ)
    && aux_test("8^^2e3e", "1024", "e", V_EQ)
    // Fraction and exponent.
    && aux_test("8^^2.1e3", "1088", "", V_EQ)
    && aux_test("8^^20402543.120347e7", "9073863231288", "", V_EQ)
    && aux_test("8^^2.18e3", "17/8", "8e3", V_EQ);
}

// Testing denominators.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
parse_zero_and_finite_denominators() {
  return aux_test("15/0", "nan", "", V_NAN)
    && aux_test("15/1", "15", "", V_EQ)
    && aux_test("15/3", "5", "", V_EQ)
    && aux_test("15/-3", "-5", "", V_EQ)
    && aux_test("15/3f", "5", "f", V_EQ);
}

// Testing denominators with fractions and exponents.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
parse_fraction_denominator_exponents() {
  return
    // Fraction.
    aux_test("27.9/3.1", "9", "", V_EQ)
    && aux_test("27.9/3.1=9", "9", "=9", V_EQ)
    // Exponent.
    && aux_test("15/30e-1", "5", "", V_EQ)
    && aux_test("27e3/30e-1", "9000", "", V_EQ)
    && aux_test("15*^-3/29e2", "3/580000", "", V_EQ)
    && aux_test("15/30e-1,2", "5", ",2", V_EQ)
    && aux_test("15/30e-1.2", "5", ".2", V_EQ)
    // Exponent and fraction.
    && aux_test("27.9e3/30e-1", "9300", "", V_EQ)
    && aux_test("27.9e3/30e-1/2", "9300", "/2", V_EQ)
    && aux_test("27.9e3/30e-1^^", "9300", "^^", V_EQ);
}

// Testing denominators with hexadecimals and bases.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
parse_hexadecimal_and_explicit_radix_denominators() {
  return
    // Hexadecimal.
    aux_test("0xf/0x3", "5", "", V_EQ)
    && aux_test("3048227.23429e3/0x230abc43",
                "304822723429/58790611500", "", V_EQ)
    && aux_test("0xf/0x3g", "5", "g", V_EQ)
    // Base.
    && aux_test("16^^f/4^^3.0e0*^3", "5", "*^3", V_EQ);
}

// LARGE_NUM has 14057 digits.
#define LARGE_NUM "29382093589501594796725672938209358950159472967256372938209358950159472967256729382093589501594729672567293820935899501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729611972567293820935899501594729672567229382093589501594292729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567299382093589501594072967256729382093589501594729672567293820935895015947296725672938209358950159472967256729383333332093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567293820935895015947296725672938209358950159472967256729382093589501594729672567"

// Testing a very large number.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
parse_arbitrary_precision_integer() {
  return aux_test(LARGE_NUM, LARGE_NUM, "", V_EQ);
}


#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000529
*/
template <typename T>
bool
test_floating_roundtrip() {
  struct Example {
    long numerator;
    unsigned long denominator;
    const char* decimal;
  };
  const Example examples[] = {
    {-1, 8, "-0.125"},
    {-1, 16, "-0.0625"},
    {-1, 67108864, "-0.00000001490116119384765625"},
    {-3, 2, "-1.5"},
    {-17, 1, "-17"},
    {1, 16, "0.0625"},
    {1, 67108864, "0.00000001490116119384765625"},
    {3, 2, "1.5"},
    {0, 1, "0"}
  };
  bool ok = true;
  for (const auto& example : examples) {
    const mpq_class expected(example.numerator, example.denominator);
    Checked_Number<T, Test_Extended_Number_Policy> value;
    assign_r(value, expected, ROUND_NOT_NEEDED);
    std::ostringstream output;
    output << value;
    std::istringstream stream(output.str() + " tail");
    Checked_Number<T, Test_Extended_Number_Policy> parsed;
    const Result result = input(parsed, stream, ROUND_UP);
    std::string residual;
    std::getline(stream, residual);
    bool exact = false;
    if (result != V_CVT_STR_UNK && result != V_NAN) {
      mpq_class actual;
      assign_r(actual, parsed, ROUND_NOT_NEEDED);
      exact = actual == expected;
    }
    const bool canonical = output.str() == example.decimal;
    nout << "digits=" << std::numeric_limits<T>::digits
         << ", expected=" << example.decimal << ", actual=" << output.str()
         << ", exact=" << exact << ", residual=" << residual << '\n';
    ok = canonical && exact && residual == " tail" && ok;
  }
  return ok;
}

#endif

// Floating output must keep the sign before any leading fractional zeroes,
// and the input parser must consume precisely the resulting decimal token.
/*! @verifies PPL-SPEC-000529 Checks numeric token or stream semantics with literal outcomes. */
bool
floating_decimal_roundtrip_preserves_negative_fraction_sign() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = test_floating_roundtrip<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = test_floating_roundtrip<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = test_floating_roundtrip<long double>() && ok;
#endif
  return ok;
}

/*!
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
*/
bool
exact_high_base_input(const char* input_text, int numerator, int denominator,
                      const char* expected_residual = "") {
  std::istringstream stream(input_text);
  Checked_Number<mpq_class, Test_Extended_Number_Policy> parsed;
  const Result result = input(parsed, stream, ROUND_UP);
  // Inspect a finite payload only after the exact normal Result is known.
  if (result != V_EQ)
    return false;
  const mpq_class expected{mpz_class(numerator), mpz_class(denominator)};
  const bool exact = parsed.raw_value() == expected;
  stream.clear();
  std::string residual;
  std::getline(stream, residual, '\0');
  if (!exact || residual != expected_residual) {
    nout << "high-base input mismatch: " << input_text
         << ", expected=" << expected << ", actual=" << parsed.raw_value()
         << ", residual=" << residual << endl;
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
high_base_fractional_digits() {
  return exact_high_base_input("36^^a.b", 371, 36)
    && exact_high_base_input("36^^J.k", 176, 9)
    && exact_high_base_input("27^^q.1", 703, 27)
    && exact_high_base_input("32^^V.u", 511, 16)
    && exact_high_base_input("-36^^a.B", -371, 36);
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
high_base_explicit_fractional_exponents() {
  return exact_high_base_input("36^^a.b*^2", 13356, 1)
    && exact_high_base_input("36^^j.k*^-1", 44, 81)
    && exact_high_base_input("27^^q.1*^-2", 703, 19683)
    && exact_high_base_input("32^^v.u*^1", 1022, 1);
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
exponent_letter_digit_boundary() {
  // e is an exponent marker in base14, but a digit (14) in base15.
  return exact_high_base_input("14^^1e2", 196, 1)
    && exact_high_base_input("15^^1e2", 437, 1)
    && exact_high_base_input("15^^1.e2", 437, 225)
    && exact_high_base_input("15^^1*^2", 225, 1)
    && exact_high_base_input("14^^1.0E+2", 196, 1);
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
binary_exponent_and_high_base_p_digit() {
  // Hexadecimal p scales by2; in base26 p is the ordinary digit25.
  return exact_high_base_input("16^^1.8p+2", 6, 1)
    && exact_high_base_input("0X1.8P-1", 3, 4)
    && exact_high_base_input("26^^p.1", 651, 26)
    && exact_high_base_input("26^^P.1*^1", 651, 1);
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
mixed_base_fraction_ratios() {
  return exact_high_base_input("36^^a.b/16^^2.8", 371, 90)
    && exact_high_base_input("36^^a.b/-0x2.8", -371, 90)
    && exact_high_base_input("16^^1.fp-2/3^^2.1", 93, 448)
    && exact_high_base_input("27^^q.1/36^^j.k", 703, 528);
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
rational_exponent_cancellation() {
  return exact_high_base_input("36^^a.b*^3/36^^j.k*^2", 3339, 176)
    && exact_high_base_input("36^^a.b*^-2/36^^j.k*^-3", 3339, 176)
    && exact_high_base_input("16^^1.8p+3/16^^0.8p-1", 48, 1)
    && exact_high_base_input("16^^1.8*^2/16^^0.8p+4", 48, 1);
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
high_base_delimiters_and_reused_destination() {
  std::istringstream stream("36^^a.b,27^^q.1;16^^1.8p2 tail");
  Checked_Number<mpq_class, Test_Extended_Number_Policy> parsed;
  char separator;
  if (input(parsed, stream, ROUND_UP) != V_EQ
      || parsed.raw_value() != mpq_class(371, 36)
      || !stream.get(separator) || separator != ',')
    return false;
  if (input(parsed, stream, ROUND_DOWN) != V_EQ
      || parsed.raw_value() != mpq_class(703, 27)
      || !stream.get(separator) || separator != ';')
    return false;
  if (input(parsed, stream, ROUND_IGNORE) != V_EQ
      || parsed.raw_value() != mpq_class(6))
    return false;
  std::string residual;
  std::getline(stream, residual, '\0');
  return residual == " tail"
    && exact_high_base_input("36^^a.b!", 371, 36, "!")
    && exact_high_base_input("27^^q.1  next", 703, 27, "  next");
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
malformed_high_base_terminators() {
  const char* const malformed[] = {
    "36^x", "36^^", "36^^.", "36^^a*^", "36^^a*^+?",
    "36^^a*^+-1", "36^^a/", "36^^a/36^^", "36^^a/36^^.?",
    "25^^o.1p2", "17^^g.1P-1"
  };
  bool ok = true;
  for (const char* text : malformed) {
    std::istringstream stream(text);
    Checked_Number<mpq_class, Test_Extended_Number_Policy> parsed;
    const Result result = input(parsed, stream, ROUND_UP);
    // No value or residual contract is imposed after a parsing error.
    ok = (result == V_CVT_STR_UNK) && ok;
  }
  return ok;
}

// An optional exponent sign must be followed by at least one decimal digit.
// Check only the error cause; the failed destination and residual are unspecified.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
signed_empty_exponents_at_eof() {
  const char* const malformed[] = {
    "36^^a*^+", "36^^a*^-", "16^^1.8p+", "16^^1.8p-",
    "1e+", "1e-", "1*^+", "1*^-",
    "1.25E+", "1.25E-", "0x1.8p+", "0X1.8P-",
    "1/2e+", "1/2e-"
  };
  bool ok = true;
  for (const char* text : malformed) {
    std::istringstream stream(text);
    Checked_Number<mpq_class, Test_Extended_Number_Policy> parsed;
    const Result result = input(parsed, stream, ROUND_UP);
    if (result != V_CVT_STR_UNK) {
      nout << "incomplete signed exponent: " << text
           << ", result=" << result << endl;
      ok = false;
    }
  }
  return ok;
}

// Zero is a complete exponent digit, including after either sign.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
signed_zero_exponents_at_eof() {
  return exact_high_base_input("15e+0", 15, 1)
    && exact_high_base_input("15e-0", 15, 1)
    && exact_high_base_input("36^^a*^+0", 10, 1)
    && exact_high_base_input("36^^a*^-0", 10, 1)
    && exact_high_base_input("16^^1.8p+0", 3, 2)
    && exact_high_base_input("16^^1.8p-0", 3, 2)
    && exact_high_base_input("0.0e+0", 0, 1)
    && exact_high_base_input("0X1.8P-0", 3, 2);
}

// Exponent digits are decimal; p scales hexadecimal mantissas by2.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
signed_nonzero_exponents_at_eof() {
  return exact_high_base_input("15e+2", 1500, 1)
    && exact_high_base_input("15e-2", 3, 20)
    && exact_high_base_input("36^^a*^+1", 360, 1)
    && exact_high_base_input("36^^a*^-1", 5, 18)
    && exact_high_base_input("16^^1.8p+1", 3, 1)
    && exact_high_base_input("16^^1.8p-1", 3, 4)
    && exact_high_base_input("0x1.8P+2", 6, 1)
    && exact_high_base_input("0X1.8P-2", 3, 8)
    && exact_high_base_input("1/2e+1", 1, 20)
    && exact_high_base_input("1/2e-1", 5, 1);
}

// Digit priority in high bases and complete exponent delimiters are preserved.
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
signed_exponent_digits_and_delimiters() {
  return exact_high_base_input("14^^1e+2,tail", 196, 1, ",tail")
    && exact_high_base_input("16^^1.8P-1;tail", 3, 4, ";tail")
    && exact_high_base_input("36^^a*^+1 tail", 360, 1, " tail")
    && exact_high_base_input("16^^1e2+tail", 482, 1, "+tail")
    && exact_high_base_input("36^^e-tail", 14, 1, "-tail")
    && exact_high_base_input("26^^p+tail", 25, 1, "+tail");
}

/*!
  @verifies PPL-SPEC-000571
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
  @verifies PPL-SPEC-000574
*/
template <typename T>
bool
bidirectional_stream_ascii_round_trip(const T& expected) {
  std::stringstream stream;
  ascii_dump(stream, expected);
  T actual = T();
  return ascii_load(stream, actual) && actual == expected;
}

/*! @verifies PPL-SPEC-000571 Checks exact integer ASCII round trips.
    @verifies PPL-SPEC-000574 Checks a bidirectional stream as producer and consumer. */
bool
signed_integer_ascii_load_accepts_bidirectional_streams() {
  return bidirectional_stream_ascii_round_trip<int>(-23)
    && bidirectional_stream_ascii_round_trip<int>(0)
    && bidirectional_stream_ascii_round_trip<int>(19);
}

#if PPL_SUPPORTED_DOUBLE
/*! @verifies PPL-SPEC-000572 Checks finite native floating ASCII production.
    @verifies PPL-SPEC-000573 Checks compatible finite floating ASCII reload.
    @verifies PPL-SPEC-000574 Checks bidirectional stream persistence. */
bool
finite_double_ascii_load_accepts_bidirectional_streams() {
  return bidirectional_stream_ascii_round_trip<double>(-1.25)
    && bidirectional_stream_ascii_round_trip<double>(0.0)
    && bidirectional_stream_ascii_round_trip<double>(2.5);
}
#endif // PPL_SUPPORTED_DOUBLE


/*!
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
*/
using Parsed_Rational =
  Checked_Number<mpq_class, Test_Extended_Number_Policy>;

/*!
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
*/
bool
finite_parse_matches(const std::string& text, mpq_class expected,
                     const std::string& residual = " tail") {
  expected.canonicalize();
  std::istringstream stream(text);
  Parsed_Rational actual(17, ROUND_NOT_NEEDED);
  if (input(actual, stream, ROUND_UP) != V_EQ
      || actual.raw_value() != expected)
    return false;
  stream.clear();
  std::string rest;
  std::getline(stream, rest, '\0');
  return rest == residual;
}

/*!
  @verifies PPL-SPEC-000526
*/
bool
unavailable_stream_recovery(std::ios::iostate state) {
  std::stringstream stream("7/2 tail");
  stream.setstate(state);
  Parsed_Rational actual(17, ROUND_NOT_NEEDED);
  if (input(actual, stream, ROUND_UP) != V_CVT_STR_UNK)
    return false;
  // A failed parse has no payload promise. Recovery starts with the source.
  stream.clear();
  stream.seekg(0);
  if (input(actual, stream, ROUND_UP) != V_EQ
      || actual.raw_value() != mpq_class(7, 2))
    return false;
  stream.clear();
  std::string residual;
  std::getline(stream, residual, '\0');
  return residual == " tail";
}

/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
preexisting_fail_state_recovers() {
  return unavailable_stream_recovery(std::ios::failbit);
}
/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
preexisting_bad_state_recovers() {
  return unavailable_stream_recovery(std::ios::badbit);
}
/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
preexisting_eof_state_recovers() {
  return unavailable_stream_recovery(std::ios::eofbit);
}

/*!
  @verifies PPL-SPEC-000526
*/
bool
truncated_parse_recovers(const char* text) {
  std::stringstream stream(text);
  Parsed_Rational actual(17, ROUND_NOT_NEEDED);
  if (input(actual, stream, ROUND_UP) != V_CVT_STR_UNK || !stream.fail())
    return false;
  stream.clear();
  stream.str(" -7/2 tail");
  stream.seekg(0);
  if (input(actual, stream, ROUND_UP) != V_EQ
      || actual.raw_value() != mpq_class(-7, 2))
    return false;
  stream.clear();
  std::string residual;
  std::getline(stream, residual, '\0');
  return residual == " tail";
}

/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
empty_input_recovers() {
  return truncated_parse_recovers("");
}
/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
whitespace_only_input_recovers() {
  return truncated_parse_recovers(" \t\n\r");
}
/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
truncated_symbol_input_recovers() {
  for (const char* text : {"i", "in", "n", "na", "-i", "+in", ".", "+.", "-."})
    if (!truncated_parse_recovers(text))
      return false;
  return true;
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
rational_signed_denominator_matrix() {
  for (int numerator : {-15, 0, 15})
    for (int denominator : {-6, -3, 2, 5}) {
      mpq_class expected{mpz_class(numerator), mpz_class(denominator)};
      expected.canonicalize();
      const std::string text = std::to_string(numerator) + "/"
        + std::to_string(denominator) + " tail";
      if (!finite_parse_matches(text, expected))
        return false;
    }
  return true;
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
rational_mixed_base_signed_ratios() {
  return finite_parse_matches("-16^^f/2^^11 tail", mpq_class(-5))
    && finite_parse_matches("36^^Z/-0x5 tail", mpq_class(-7))
    && finite_parse_matches("-8^^17/-16^^3 tail", mpq_class(5))
    && finite_parse_matches("2^^1.1/0x0.8 tail", mpq_class(3));
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
rational_canonicalization_reuse_history() {
  std::stringstream stream;
  Parsed_Rational actual(17, ROUND_NOT_NEEDED);
  for (int numerator : {-42, 0, 42})
    for (int denominator : {-18, 6, 14}) {
      stream.clear();
      stream.str(std::to_string(numerator) + "/"
        + std::to_string(denominator));
      stream.seekg(0);
      if (input(actual, stream, ROUND_UP) != V_EQ)
        return false;
      mpq_class expected{mpz_class(numerator), mpz_class(denominator)};
      expected.canonicalize();
      const mpq_class& raw = actual.raw_value();
      mpz_class divisor;
      mpz_gcd(divisor.get_mpz_t(), raw.get_num_mpz_t(), raw.get_den_mpz_t());
      if (raw != expected || divisor != 1 || raw.get_den() <= 0)
        return false;
    }
  return true;
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
sequential_rational_tokens_preserve_delimiters() {
  std::stringstream stream(" -1/2 \t3/4\n5;tail");
  Parsed_Rational actual(17, ROUND_NOT_NEEDED);
  const std::array<mpq_class, 3> expected =
    {{mpq_class(-1, 2), mpq_class(3, 4), mpq_class(5)}};
  for (const mpq_class& value : expected)
    if (input(actual, stream, ROUND_UP) != V_EQ || actual.raw_value() != value)
      return false;
  return stream.peek() == ';';
}

/*!
  @verifies PPL-SPEC-000525
*/
template<typename Raw>
bool
directed_integer_input(bool signed_values) {
  using Number = Checked_Number<Raw, Test_Extended_Number_Policy>;
  for (int numerator : {-13, -6, -1, 0, 1, 6, 13}) {
    if (!signed_values && numerator < 0)
      continue;
    for (unsigned denominator : {1U, 2U, 3U, 7U})
      for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        const std::string text = std::to_string(numerator) + "/"
          + std::to_string(denominator) + ";tail";
        std::istringstream stream(text);
        Number actual(17, ROUND_NOT_NEEDED);
        const Result result = input(actual, stream, dir);
        if (result_class(result) != VC_NORMAL
            || (result & (V_UNREPRESENTABLE | V_OVERFLOW)) != 0)
          return false;
        mpq_class exact_value(numerator, denominator);
        exact_value.canonicalize();
        mpz_class floor_value, ceil_value;
        mpz_fdiv_q(floor_value.get_mpz_t(), exact_value.get_num_mpz_t(),
                    exact_value.get_den_mpz_t());
        mpz_cdiv_q(ceil_value.get_mpz_t(), exact_value.get_num_mpz_t(),
                    exact_value.get_den_mpz_t());
        const mpq_class observed(std::to_string(actual.raw_value()));
        const Result_Relation truth = exact_value == observed ? VR_EQ
          : exact_value > observed ? VR_GT : VR_LT;
        const bool payload = dir == ROUND_DOWN ? observed == floor_value
          : dir == ROUND_UP ? observed == ceil_value
          : floor_value <= observed && observed <= ceil_value;
        if (!payload || (result_relation(result) & truth) == 0)
          return false;
        stream.clear();
        std::string residual;
        std::getline(stream, residual, '\0');
        if (residual != ";tail")
          return false;
      }
  }
  return true;
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes. */
bool
signed_native_directed_fraction_input() {
  return directed_integer_input<signed char>(true)
    && directed_integer_input<short>(true)
    && directed_integer_input<int>(true)
    && directed_integer_input<long>(true)
    && directed_integer_input<long long>(true);
}
/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes. */
bool
unsigned_native_directed_fraction_input() {
  return directed_integer_input<unsigned char>(false)
    && directed_integer_input<unsigned short>(false)
    && directed_integer_input<unsigned int>(false)
    && directed_integer_input<unsigned long>(false)
    && directed_integer_input<unsigned long long>(false);
}

/*!
  @verifies PPL-SPEC-000525
*/
bool
gmp_directed_fraction_input_case(const mpz_class& numerator,
                                const mpz_class& denominator) {
  using Number = Checked_Number<mpz_class, Test_Extended_Number_Policy>;
  mpq_class exact_value(numerator, denominator);
  exact_value.canonicalize();
  mpz_class lower, upper;
  mpz_fdiv_q(lower.get_mpz_t(), exact_value.get_num_mpz_t(),
              exact_value.get_den_mpz_t());
  mpz_cdiv_q(upper.get_mpz_t(), exact_value.get_num_mpz_t(),
              exact_value.get_den_mpz_t());
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
    std::istringstream stream(numerator.get_str() + "/"
      + denominator.get_str() + ";tail");
    Number actual(17, ROUND_NOT_NEEDED);
    const Result result = input(actual, stream, dir);
    if (result_class(result) != VC_NORMAL
        || (result & (V_UNREPRESENTABLE | V_OVERFLOW)) != 0)
      return false;
    const mpz_class& value = actual.raw_value();
    const Result_Relation truth = exact_value == value ? VR_EQ
      : exact_value > value ? VR_GT : VR_LT;
    const bool payload = dir == ROUND_DOWN ? value == lower
      : dir == ROUND_UP ? value == upper : lower <= value && value <= upper;
    stream.clear();
    std::string residual;
    std::getline(stream, residual, '\0');
    if (!payload || (result_relation(result) & truth) == 0
        || residual != ";tail")
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes. */
bool
gmp_integer_directed_fraction_input() {
  for (int numerator : {-13, -6, -1, 0, 1, 6, 13})
    for (int denominator : {1, 2, 3, 7})
      if (!gmp_directed_fraction_input_case(mpz_class(numerator),
                                            mpz_class(denominator)))
        return false;
  return true;
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes. */
bool
gmp_large_integer_directed_fraction_input() {
  for (unsigned exponent : {140U, 256U}) {
    mpz_class numerator = 1;
    numerator <<= exponent;
    numerator += 13;
    for (int sign : {-1, 1})
      if (!gmp_directed_fraction_input_case(sign*numerator, mpz_class(7)))
        return false;
  }
  return true;
}

/*!
  \brief Check gmp integer special token history.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000527
  @verifies PPL-SPEC-000847
*/
bool
gmp_integer_special_token_history() {
  using Number = Checked_Number<mpz_class, Test_Extended_Number_Policy>;
  Number actual(17, ROUND_NOT_NEEDED);
  for (const std::string text : {"+inf", "-INF", "NaN"}) {
    std::istringstream stream(text);
    const Result result = input(actual, stream, ROUND_UP);
    if ((text.front() == '+' && (result != V_EQ_PLUS_INFINITY || !is_plus_infinity(actual)))
        || (text.front() == '-' && (result != V_EQ_MINUS_INFINITY || !is_minus_infinity(actual)))
        || (text.front() == 'N' && (result != V_NAN || !is_not_a_number(actual))))
      return false;
    std::istringstream normal("-7");
    const Result restored = input(actual, normal, ROUND_UP);
    if (result_class(restored) != VC_NORMAL
        || (result_relation(restored) & VR_EQ) == 0
        || actual.raw_value() != -7)
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes. */
bool
exact_integer_tokens_preserve_boundaries() {
  for (const std::string text : {"0;tail", "+7;tail", "-7;tail", "0xf;tail"}) {
    Checked_Number<int, Test_Extended_Number_Policy> actual(17, ROUND_NOT_NEEDED);
    std::istringstream stream(text);
    const Result result = input(actual, stream, ROUND_UP);
    const int expected = text.front() == '-' ? -7
      : text.at(1) == 'x' ? 15 : text.front() == '+' ? 7 : 0;
    if (result != V_EQ || actual.raw_value() != expected || stream.peek() != ';')
      return false;
  }
  return true;
}


// Stream defaults are part of the public policy: these tests choose ROUND_UP
// explicitly, rather than adding defaults to the library's extended policy.
/*!
  @verifies PPL-SPEC-000530
*/
struct Literal_Stream_Input_Policy : Extended_Number_Policy {
  static constexpr Rounding_Dir ROUND_DEFAULT_INPUT = ROUND_UP;
};
/*! @verifies PPL-SPEC-000530 Checks numeric token or stream semantics with literal outcomes. */
bool checked_rational_extraction_keeps_exact_tokens_and_delimiters() {
  using Number = Checked_Number<mpq_class, Literal_Stream_Input_Policy>;
  for (const auto& sample : {
       std::pair<const char*, const char*>{"-7/4", "-7/4"},
       {"16^^f/2^^11", "5"}, {"1.25e-1", "1/8"}, {"-0x1.8p+1", "-3"}}) {
    Number value(Coefficient(17), ROUND_NOT_NEEDED);
    std::istringstream input(std::string(sample.first) + ";tail");
    if (!(input >> value) || value.raw_value() != mpq_class(sample.second)
        || input.peek() != ';') return false;
    char delimiter = 0; std::string tail;
    if (!input.get(delimiter) || delimiter != ';' || !(input >> tail)
        || tail != "tail") return false;
  }
  return true;
}
/*!
  @verifies PPL-SPEC-000530
*/
template <typename T>
bool checked_integer_extraction_literal_ceilings() {
  using Number = Checked_Number<T, Literal_Stream_Input_Policy>;
  for (const auto& sample : {
       std::pair<const char*, int>{"-7/4", -1}, {"7/4", 2},
       {"-0x1.8p+1", -3}, {"16^^f/2^^11", 5}, {"0", 0}}) {
    Number value(17, ROUND_NOT_NEEDED);
    std::istringstream input(std::string(sample.first) + ";");
    if (!(input >> value) || value.raw_value() != sample.second
        || input.peek() != ';') return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-000530 Checks numeric token or stream semantics with literal outcomes. */
bool checked_integer_stream_rounding_uses_literal_positive_and_negative_ceilings() {
  return checked_integer_extraction_literal_ceilings<int>()
    && checked_integer_extraction_literal_ceilings<mpz_class>();
}
/*!
  @verifies PPL-SPEC-000530
*/
template <typename T>
bool checked_failed_extraction_then_assignment() {
  using Number = Checked_Number<T, Literal_Stream_Input_Policy>;
  for (const char* text : {"", " \n\t", "word", "1/", "0x", "1e+"}) {
    Number value(17, ROUND_NOT_NEEDED);
    std::istringstream input(text);
    input >> value;
    if (!input.fail()) return false;
    // Do not read an unspecified failed result. Assign a new value before
    // reusing the object, and reset the stream independently.
    assign_r(value, 23, ROUND_NOT_NEEDED);
    input.clear(); input.str("-7;tail");
    if (!(input >> value) || value.raw_value() != -7 || input.peek() != ';')
      return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-000530 Checks numeric token or stream semantics with literal outcomes. */
bool checked_stream_failbit_recovery_reinitializes_failed_destinations() {
  return checked_failed_extraction_then_assignment<mpq_class>()
    && checked_failed_extraction_then_assignment<mpz_class>()
    && checked_failed_extraction_then_assignment<int>();
}
/*! @verifies PPL-SPEC-000530 Checks numeric token or stream semantics with literal outcomes. */
bool checked_rational_stream_sequences_keep_owned_snapshots_and_tail() {
  using Number = Checked_Number<mpq_class, Literal_Stream_Input_Policy>;
  std::istringstream input("1/2 -7/4 16^^f tail");
  Number value(0, ROUND_NOT_NEEDED);
  if (!(input >> value) || value.raw_value() != mpq_class(1, 2)) return false;
  const Number first(value);
  if (!(input >> value) || value.raw_value() != mpq_class(-7, 4)) return false;
  const Number second(value);
  if (!(input >> value) || value.raw_value() != 15) return false;
  std::string tail;
  return (input >> tail) && tail == "tail"
    && first.raw_value() == mpq_class(1, 2)
    && second.raw_value() == mpq_class(-7, 4);
}


/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
overflowing_radix_two_exponent_is_rejected() {
  mpz_class exponent = 1;
  exponent <<= std::numeric_limits<unsigned long>::digits;
  std::istringstream stream("2^^1*^" + exponent.get_str());
  Checked_Number<mpq_class, Test_Extended_Number_Policy> actual;
  const Result result = input(actual, stream, ROUND_UP);
  nout << "exponent=" << exponent << " result=" << result << std::endl;
  if (result == V_EQ)
    nout << "incorrectly accepted value=" << actual.raw_value() << std::endl;
  return result == V_CVT_STR_UNK;
}

/*! @verifies PPL-SPEC-000525 Checks numeric token or stream semantics with literal outcomes.
    @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
within_limit_high_radix_exponents_cancel() {
  const std::string exponent = std::to_string(std::numeric_limits<long>::max());
  const std::string term = "16^^1*^" + exponent;
  std::istringstream stream(term + "/" + term);
  Checked_Number<mpq_class, Test_Extended_Number_Policy> actual;
  const Result result = input(actual, stream, ROUND_UP);
  nout << "canceled exponent=" << exponent << " result=" << result << std::endl;
  return result == V_EQ && actual.raw_value() == 1;
}


// A streambuf is allowed to provide no putback area. This source advances
// normally but refuses unget; it does not set stream flags itself.
/*!
  @verifies PPL-SPEC-000526
*/
class Forward_Only_Number_Buffer : public std::streambuf {
  const std::string text_;
  std::string::size_type next_ = 0;
  unsigned putback_calls_ = 0;
public:
  /*!
    @verifies PPL-SPEC-000526
  */
  explicit Forward_Only_Number_Buffer(const char* text) : text_(text) {}
  /*!
    @verifies PPL-SPEC-000526
  */
  unsigned putback_calls() const { return putback_calls_; }
protected:
  /*! \brief
    Inspect the current input character without advancing.

    \return
    The current character, or EOF at the end of the stored text.

    @verifies PPL-SPEC-000526
  */
  int_type underflow() override {
    return next_ == text_.size() ? traits_type::eof()
      : traits_type::to_int_type(text_.at(next_));
  }
  /*! \brief
    Read the current character and advance only after a non-EOF result.

    \return
    The character returned by underflow(), or EOF at end of input.

    @verifies PPL-SPEC-000526
  */
  int_type uflow() override {
    const int_type value = underflow();
    if (!traits_type::eq_int_type(value, traits_type::eof()))
      ++next_;
    return value;
  }
  /*! \brief
    Count a putback attempt and reject it regardless of the character.

    \return
    EOF, indicating that putback is unsupported.

    @verifies PPL-SPEC-000526
  */
  int_type pbackfail(int_type = traits_type::eof()) override {
    ++putback_calls_;
    return traits_type::eof();
  }
};

/*!
  @verifies PPL-SPEC-000526
*/
bool
putback_refusal_rejects_and_recovers(const char* text, const bool exceptions) {
  Forward_Only_Number_Buffer buffer(text);
  std::istream source(&buffer);
  if (exceptions)
    source.exceptions(std::ios::badbit);
  Parsed_Rational output(17, ROUND_NOT_NEEDED);
  bool caught = false;
  Result result = V_EQ;
  try {
    result = input(output, source, ROUND_UP);
  }
  catch (const std::ios_base::failure&) {
    caught = true;
  }
  if (caught != exceptions || (!exceptions && result != V_CVT_STR_UNK)
      || !source.bad() || buffer.putback_calls() != 1)
    return false;
  // Neither a failed numeric payload nor its preservation is assumed.
  // A fresh ordinary stream must still populate the same live destination.
  std::istringstream recovery("-7/2;tail");
  if (input(output, recovery, ROUND_DOWN) != V_EQ
      || output.raw_value() != mpq_class(-7, 2) || recovery.bad())
    return false;
  recovery.clear();
  std::string residual;
  std::getline(recovery, residual, '\0');
  return residual == ";tail";
}

/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
forward_only_decimal_mantissa_reports_putback_failure() {
  return putback_refusal_rejects_and_recovers("7;tail", false)
    && putback_refusal_rejects_and_recovers("-7.5;tail", false)
    && putback_refusal_rejects_and_recovers(".125;tail", false);
}

/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
forward_only_radix_and_exponent_input_reports_putback_failure() {
  return putback_refusal_rejects_and_recovers("16^^f;tail", false)
    && putback_refusal_rejects_and_recovers("7e2;tail", false)
    && putback_refusal_rejects_and_recovers("-0x1.fp+3;tail", false);
}

/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
forward_only_numeric_input_respects_the_stream_exception_mask() {
  return putback_refusal_rejects_and_recovers("7;tail", true)
    && putback_refusal_rejects_and_recovers("-7.5;tail", true)
    && putback_refusal_rejects_and_recovers("7e2;tail", true);
}

/*!
  @verifies PPL-SPEC-000526
*/
struct Exception_Token {
  const char *text;
  mpq_class expected;
};

/*!
  @verifies PPL-SPEC-000526
*/
bool
rational_eof_exception_cells(const std::vector<Exception_Token> &cells) {
  for (const Exception_Token &cell : cells) {
    for (std::ios_base::iostate mask :
         {std::ios_base::eofbit, std::ios_base::failbit,
          std::ios_base::eofbit | std::ios_base::failbit}) {
      // A delimiter keeps every parser lookahead inside the stream. The
      // exception mask must not alter the exact rational or consume its tail.
      std::istringstream delimited(std::string(cell.text) + ";tail");
      delimited.exceptions(mask);
      mpq_class value(23);
      if (Checked::input_mpq(value, delimited) != V_EQ ||
          value != cell.expected ||
          delimited.rdstate() != std::ios_base::goodbit)
        return false;
      delimited.exceptions(std::ios_base::goodbit);
      std::string residual;
      std::getline(delimited, residual, '\0');
      if (residual != ";tail")
        return false;

      // The same finite token without a delimiter performs an EOF read.
      // Standard stream exceptions propagate. No failed payload is inspected.
      std::istringstream exhausted(cell.text);
      exhausted.exceptions(mask);
      bool caught = false;
      try {
        Checked::input_mpq(value, exhausted);
      } catch (const std::ios_base::failure &) {
        caught = true;
      }
      if (!caught || !exhausted.eof() || !exhausted.fail())
        return false;
      exhausted.exceptions(std::ios_base::goodbit);
      // Recovery establishes its value through a fresh complete frame.
      std::istringstream fresh("-7/9;tail");
      if (Checked::input_mpq(value, fresh) != V_EQ ||
          value != mpq_class(-7, 9))
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
rational_integer_eof_propagates_enabled_stream_exceptions() {
  return rational_eof_exception_cells(
    {{"12", mpq_class(12)}, {"-17", mpq_class(-17)}});
}

/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
rational_decimal_eof_propagates_enabled_stream_exceptions() {
  return rational_eof_exception_cells(
    {{".125", mpq_class(1, 8)}, {"-7.5", mpq_class(-15, 2)}});
}

/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
rational_exponent_eof_propagates_enabled_stream_exceptions() {
  return rational_eof_exception_cells(
    {{"3e-2", mpq_class(3, 100)}, {"-7*^2", mpq_class(-700)}});
}

/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
rational_radix_eof_propagates_enabled_stream_exceptions() {
  return rational_eof_exception_cells(
    {{"0x1.fp+3", mpq_class(31, 2)}, {"16^^a.8", mpq_class(21, 2)}});
}

/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
rational_denominator_eof_propagates_enabled_stream_exceptions() {
  return rational_eof_exception_cells(
    {{"-12/5", mpq_class(-12, 5)}, {"0x1.f/0x2", mpq_class(31, 32)}});
}

/*! @verifies PPL-SPEC-000526 Checks numeric token or stream semantics with literal outcomes. */
bool
rational_syntax_rejection_obeys_failbit_exceptions_without_payload_assumptions() {
  for (const char *text : {";tail", "1/;tail", "3e+;tail", "0x;tail",
                           "1^^0;tail", "37^^1;tail", "nox;tail"}) {
    std::istringstream input(text);
    input.exceptions(std::ios_base::failbit);
    mpq_class value(23);
    bool caught = false;
    try {
      Checked::input_mpq(value, input);
    } catch (const std::ios_base::failure &) {
      caught = true;
    }
    if (!caught || !input.fail())
      return false;
    input.exceptions(std::ios_base::goodbit);
    std::istringstream fresh("5/7;tail");
    if (Checked::input_mpq(value, fresh) != V_EQ || value != mpq_class(5, 7))
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(parse_infinity_and_nan_symbols);
  DO_TEST(parse_special_symbols_with_trailing_input);
  DO_TEST(parse_integer_signs_and_whitespace);
  DO_TEST(parse_decimal_fractions);
  DO_TEST(parse_decimal_exponents);
  DO_TEST(reject_oversized_exponents);
  DO_TEST(parse_hexadecimal_integers);
  DO_TEST(parse_hexadecimal_fractions_and_exponents);
  DO_TEST(parse_explicit_radix_integers);
  DO_TEST(parse_explicit_radix_fractions_and_exponents);
  DO_TEST(parse_zero_and_finite_denominators);
  DO_TEST(parse_fraction_denominator_exponents);
  DO_TEST(parse_hexadecimal_and_explicit_radix_denominators);
  DO_TEST(parse_arbitrary_precision_integer);
  DO_TEST(floating_decimal_roundtrip_preserves_negative_fraction_sign);
  DO_TEST(high_base_fractional_digits);
  DO_TEST(high_base_explicit_fractional_exponents);
  DO_TEST(exponent_letter_digit_boundary);
  DO_TEST(binary_exponent_and_high_base_p_digit);
  DO_TEST(mixed_base_fraction_ratios);
  DO_TEST(rational_exponent_cancellation);
  DO_TEST(high_base_delimiters_and_reused_destination);
  DO_TEST(malformed_high_base_terminators);
  DO_TEST(signed_empty_exponents_at_eof);
  DO_TEST(signed_zero_exponents_at_eof);
  DO_TEST(signed_nonzero_exponents_at_eof);
  DO_TEST(signed_exponent_digits_and_delimiters);
  DO_TEST(signed_integer_ascii_load_accepts_bidirectional_streams);
#if PPL_SUPPORTED_DOUBLE
  DO_TEST(finite_double_ascii_load_accepts_bidirectional_streams);
#endif // PPL_SUPPORTED_DOUBLE
  DO_TEST(preexisting_fail_state_recovers);
  DO_TEST(preexisting_bad_state_recovers);
  DO_TEST(preexisting_eof_state_recovers);
  DO_TEST(empty_input_recovers);
  DO_TEST(whitespace_only_input_recovers);
  DO_TEST(truncated_symbol_input_recovers);
  DO_TEST(rational_signed_denominator_matrix);
  DO_TEST(rational_mixed_base_signed_ratios);
  DO_TEST(rational_canonicalization_reuse_history);
  DO_TEST(sequential_rational_tokens_preserve_delimiters);
  DO_TEST(signed_native_directed_fraction_input);
  DO_TEST(unsigned_native_directed_fraction_input);
  DO_TEST(gmp_integer_directed_fraction_input);
  DO_TEST(gmp_large_integer_directed_fraction_input);
  DO_TEST(gmp_integer_special_token_history);
  DO_TEST(exact_integer_tokens_preserve_boundaries);
  DO_TEST(checked_rational_extraction_keeps_exact_tokens_and_delimiters);
  DO_TEST(checked_integer_stream_rounding_uses_literal_positive_and_negative_ceilings);
  DO_TEST(checked_stream_failbit_recovery_reinitializes_failed_destinations);
  DO_TEST(checked_rational_stream_sequences_keep_owned_snapshots_and_tail);
  DO_TEST(overflowing_radix_two_exponent_is_rejected);
  DO_TEST(within_limit_high_radix_exponents_cancel);
  DO_TEST(forward_only_decimal_mantissa_reports_putback_failure);
  DO_TEST(forward_only_radix_and_exponent_input_reports_putback_failure);
  DO_TEST(forward_only_numeric_input_respects_the_stream_exception_mask);
  DO_TEST(rational_integer_eof_propagates_enabled_stream_exceptions);
  DO_TEST(rational_decimal_eof_propagates_enabled_stream_exceptions);
  DO_TEST(rational_exponent_eof_propagates_enabled_stream_exceptions);
  DO_TEST(rational_radix_eof_propagates_enabled_stream_exceptions);
  DO_TEST(rational_denominator_eof_propagates_enabled_stream_exceptions);
  DO_TEST(rational_syntax_rejection_obeys_failbit_exceptions_without_payload_assumptions);
END_MAIN

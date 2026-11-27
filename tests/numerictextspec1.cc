/* Mathematical numeric text tests.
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
#include <array>
#include <cfenv>
#include <cmath>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <streambuf>
#include <string>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
  @verifies PPL-SPEC-000527
  @verifies PPL-SPEC-000528
  @verifies PPL-SPEC-000529
*/
const std::array<Rounding_Dir, 8> directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
   ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
   ROUND_IGNORE | ROUND_STRICT_RELATION,
   ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000528
  @verifies PPL-SPEC-000529
*/
template <typename F>
mpq_class
exact_native(F source) {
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
  @verifies PPL-SPEC-000527
  @verifies PPL-SPEC-000528
  @verifies PPL-SPEC-000529
  @verifies PPL-SPEC-000530
*/
template <typename Number, typename Raw>
void
put(Number& output, Raw source) {
  Native_Checked_To_Wrapper<Number>::raw_value(output) = source;
}

/*!
  @verifies PPL-SPEC-000527
  @verifies PPL-SPEC-000528
  @verifies PPL-SPEC-000529
  @verifies PPL-SPEC-000530
*/
template <typename Number>
auto
stored(const Number& source) {
  return Native_Checked_From_Wrapper<Number>::raw_value(source);
}

/*!
  @verifies PPL-SPEC-000529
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
  @verifies PPL-SPEC-000528
*/
template <typename F>
bool
above(const F value, const mpq_class& source) {
  return std::isinf(value) ? !std::signbit(value)
                           : exact_native(value) > source;
}

/*!
  @verifies PPL-SPEC-000528
*/
template <typename F>
bool
below(const F value, const mpq_class& source) {
  return std::isinf(value) ? std::signbit(value)
                           : exact_native(value) < source;
}

/*!
  @verifies PPL-SPEC-000528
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
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
*/
bool
canonical(const mpq_class& source) {
  mpz_class gcd;
  mpz_gcd(gcd.get_mpz_t(), source.get_num().get_mpz_t(),
          source.get_den().get_mpz_t());
  return source.get_den() > 0 && gcd == 1;
}

/*!
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
  @verifies PPL-SPEC-000527
  @verifies PPL-SPEC-000528
  @verifies PPL-SPEC-000529
  @verifies PPL-SPEC-000530
*/
std::string
tail(std::istream& stream) {
  stream.clear();
  std::string result;
  std::getline(stream, result, '\0');
  return result;
}

/*!
  \brief Rational input policy for exact token and canonicalization checks.
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
*/
struct Rational_Input_Policy {
  static constexpr bool has_nan = false;
  static constexpr bool has_infinity = false;
};

/*! @verifies PPL-SPEC-000525 Checks literal radix, fraction, exponent and
    delimiter semantics without a floating or configured-coefficient oracle.
    @verifies PPL-SPEC-000526 Checks canonical values and repeated
   destinations for all eight requests without library initialization. */
bool
exact_tokens() {
  struct Case {
    const char* text;
    const char* value;
    const char* remaining;
  };

  const Case cases[] = {
    {"  -0012;", "-12", ";"},
    {"+.125!", "1/8", "!"},
    {"71.3 ", "713/10", " "},
    {"15e-2,", "3/20", ","},
    {"8^^2.1e3;", "1088", ";"},
    {"0x1.8p-1!", "3/4", "!"},
    {"0X1.8P1!", "3", "!"},
    {"1E2!", "100", "!"},
    {"2^^00010!", "2", "!"},
    {"16^^1e2!", "482", "!"},
    {"16^^1*^2!", "256", "!"},
    {"36^^p!", "25", "!"},
    {"36^^z.z!", "1295/36", "!"},
    {"2^^11.1!", "7/2", "!"},
    {"16^^1.8/ -2^^11!", "-1/2", "!"},
    {"-15/-30e-1!", "5", "!"},
    {"-0.000e123456!", "0", "!"},
    {"1e100000/1e100000!", "1", "!"},
    {"1e-3/1e-1!", "1/100", "!"},
    {"1e1/1e2!", "1/10", "!"},
    {"2^^1e2/3^^1e1!", "4/3", "!"},
    {"4^^3*^40/2^^1*^80!", "3", "!"},
    {"125e7/5^^1*^10!", "128", "!"},
    {"1e7/2^^1*^7!", "78125", "!"},
    {"243/3^^1*^2!", "27", "!"},
    {"2^^1e-2/3^^1e1!", "1/12", "!"},
    {"2^^1e2/3^^1e-1!", "12", "!"},
    {"2^^1e-2/3^^1e-1!", "3/4", "!"},
    {"0x1p2/0x1*^1!", "1/4", "!"},
    {"0x1*^1/0x1p2!", "4", "!"},
    {"100000000000000000000000000000000000000003/7!",
     "100000000000000000000000000000000000000003/7", "!"},
    {"1.5suffix", "3/2", "suffix"},
    {"12 /2", "12", " /2"},
  };
  mpq_class value(97, 101);
  for (Rounding_Dir direction : directions) {
    for (const Case& example : cases) {
      std::istringstream stream(example.text);
      const mpq_class expected(example.value);
      if (input(value, stream, direction) != V_EQ || value != expected ||
          !canonical(value) || tail(stream) != example.remaining) {
        return false;
      }
      Checked_Number<mpq_class, Rational_Input_Policy> checked;
      std::istringstream checked_stream(example.text);
      if (input(checked, checked_stream, direction) != V_EQ ||
          checked.raw_value() != expected ||
          !canonical(checked.raw_value()) ||
          tail(checked_stream) != example.remaining) {
        return false;
      }
    }
    for (unsigned radix = 2; radix <= 36; ++radix) {
      std::istringstream stream(std::to_string(radix) + "^^10.1!");
      const mpq_class expected(mpz_class(radix * radix + 1),
                               mpz_class(radix));
      if (input(value, stream, direction) != V_EQ || value != expected ||
          !canonical(value) || tail(stream) != "!") {
        return false;
      }
      const unsigned maximum_digit = radix - 1;
      const char symbol = static_cast<char>(
        maximum_digit < 10 ? '0' + maximum_digit : 'a' + maximum_digit - 10);
      std::istringstream boundary(std::to_string(radix) + "^^" + symbol +
                                  "!");
      if (input(value, boundary, direction) != V_EQ ||
          value != maximum_digit || !canonical(value) ||
          tail(boundary) != "!") {
        return false;
      }
    }
    for (unsigned digit = 10; digit <= 35; ++digit) {
      for (char first : {'a', 'A'}) {
        const std::string text =
          "36^^" + std::string(1, static_cast<char>(first + digit - 10)) +
          "!";
        std::istringstream stream(text);
        if (input(value, stream, direction) != V_EQ || value != digit ||
            !canonical(value) || tail(stream) != "!") {
          return false;
        }
      }
    }
  }
  std::istringstream sequential(" 3/2 -7/3 16^^f!");
  for (const char* literal : {"3/2", "-7/3", "15"}) {
    if (input(value, sequential, ROUND_UP) != V_EQ ||
        value != mpq_class(literal)) {
      return false;
    }
  }
  return tail(sequential) == "!";
}

/*!
  @verifies PPL-SPEC-000526
*/
class Reject_Putback_Input : public std::streambuf {
  std::string text;
  std::size_t position = 0;

public:
  /*!
    @verifies PPL-SPEC-000526
  */
  explicit Reject_Putback_Input(std::string source) : text(source) {
  }

protected:
  /*! \brief
    Inspect the current input character without advancing.

    \return
    The current character, or EOF at the end of the stored text.

    @verifies PPL-SPEC-000526
  */
  int_type
  underflow() override {
    return position == text.size() ? traits_type::eof()
                                   : traits_type::to_int_type(text[position]);
  }

  /*! \brief
    Read the current character and advance only after a non-EOF result.

    \return
    The character returned by underflow(), or EOF at end of input.

    @verifies PPL-SPEC-000526
  */
  int_type
  uflow() override {
    const int_type next = underflow();
    if (!traits_type::eq_int_type(next, traits_type::eof())) {
      ++position;
    }
    return next;
  }

  /*! \brief
    Reject putback regardless of the ignored character argument.

    \return
    EOF, indicating refusal.

    @verifies PPL-SPEC-000526
  */
  int_type
  pbackfail(int_type) override {
    return traits_type::eof();
  }
};

/*!
  @verifies PPL-SPEC-000526
*/
class Throw_Input : public std::streambuf {
  std::string text;
  std::size_t position = 0;

public:
  /*!
    @verifies PPL-SPEC-000526
  */
  explicit Throw_Input(std::string prefix) : text(prefix) {
  }

protected:
  /*! \brief
    Inspect the current character and inject failure at end of input.

    \return
    The current character, without advancing.

    \exception std::runtime_error
    The input position reaches the end of the stored text.

    @verifies PPL-SPEC-000526
  */
  int_type
  underflow() override {
    if (position == text.size()) {
      throw std::runtime_error("input delivery");
    }
    return traits_type::to_int_type(text[position]);
  }

  /*! \brief
    Read the current character and then advance the input position.

    If underflow() throws, the position is not advanced.

    \return
    The character supplied by underflow().

    @verifies PPL-SPEC-000526
  */
  int_type
  uflow() override {
    const int_type next = underflow();
    ++position;
    return next;
  }

  /*! \brief
    Attempt to restore the preceding character.

    Refuse without moving at the beginning of input or when a supplied
    character differs from the preceding one.

    \return
    EOF on refusal; otherwise the restored character.

    \param next
    Character to put back, or EOF to request unget.

    @verifies PPL-SPEC-000526
  */
  int_type
  pbackfail(int_type next) override {
    if (position == 0 ||
        (!traits_type::eq_int_type(next, traits_type::eof()) &&
         traits_type::to_char_type(next) != text[position - 1])) {
      return traits_type::eof();
    }
    --position;
    return traits_type::to_int_type(text[position]);
  }
};

/*! @verifies PPL-SPEC-000526 Checks syntax/EOF state, enabled exceptions,
    failed putback, throwing delivery, nonfinite outcomes and explicit reuse
    after stream rejection. */
bool
syntax_and_stream_failures() {
  for (const char* text :
       {"",   " ",    "+",    "-",     ".",     "1e",   "1e+",   "0x",
        "1/", "1/0x", "1^^1", "37^^1", "2^^.",  "-nan", "n",     "na",
        "nx", "nax",  "i",    "in",    "ix",    "inx",  "1^",    "1^x",
        "1*", "1*x",  "1e!",  "2^^.!", "0x.p1", "1p2",  "1/nan", "1/inf"}) {
    mpq_class value(17, 19);
    std::istringstream stream(text);
    if (input(value, stream, ROUND_UP) != V_CVT_STR_UNK || !stream.fail()) {
      return false;
    }
    value = 0;
    stream.clear();
    stream.str("3/2!");
    if (input(value, stream, ROUND_UP) != V_EQ || value != mpq_class(3, 2) ||
        !canonical(value) || tail(stream) != "!") {
      return false;
    }
  }
  for (const char* text : {"inf", "+inf", "-inf", "INF", "+InF", "-INF",
                           "NaN", "nan", "NAN", "iNf", "1/0", "0/0"}) {
    mpq_class value(17, 19);
    std::istringstream stream(text);
    if (input(value, stream, ROUND_UP) == V_EQ) {
      return false;
    }
    value = 0;
    if (!canonical(value)) {
      return false;
    }
  }
  const std::string oversized =
    "1e" + std::to_string(std::numeric_limits<long>::max()) + "0";
  mpq_class value;
  std::istringstream overflow(oversized);
  if (input(value, overflow, ROUND_UP) != V_CVT_STR_UNK || !overflow.fail()) {
    return false;
  }
  const mpz_class exponent_limit(std::numeric_limits<long>::max());
  for (const char* sign : {"", "-"}) {
    std::istringstream limit("0e" + std::string(sign) +
                             exponent_limit.get_str() + "!");
    if (input(value, limit, ROUND_UP) != V_EQ || value != 0 ||
        !canonical(value) || tail(limit) != "!") {
      return false;
    }
  }
  const std::string first_excess =
    "0e" + mpz_class(exponent_limit + 1).get_str();
  std::istringstream exponent_overflow(first_excess);
  if (input(value, exponent_overflow, ROUND_UP) != V_CVT_STR_UNK ||
      !exponent_overflow.fail()) {
    return false;
  }
  const std::string combined_exponents = "100e" + exponent_limit.get_str() +
                                         "/0e-" + exponent_limit.get_str() +
                                         "!";
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
    std::istringstream stream(combined_exponents);
    if (input(value, stream, direction) != V_NAN || tail(stream) != "!") {
      return false;
    }
    value = 0;
    stream.clear();
    stream.str("3/2!");
    if (input(value, stream, direction) != V_EQ || value != mpq_class(3, 2) ||
        !canonical(value) || tail(stream) != "!") {
      return false;
    }
  }
  for (unsigned radix = 2; radix <= 35; ++radix) {
    const char symbol =
      static_cast<char>(radix < 10 ? '0' + radix : 'a' + radix - 10);
    std::istringstream stream(std::to_string(radix) + "^^" + symbol + "!");
    if (input(value, stream, ROUND_UP) != V_CVT_STR_UNK || !stream.fail()) {
      return false;
    }
    value = 0;
    stream.clear();
    stream.str("3/2!");
    if (input(value, stream, ROUND_UP) != V_EQ || value != mpq_class(3, 2) ||
        !canonical(value) || tail(stream) != "!") {
      return false;
    }
  }
  std::istringstream eof("7");
  if (input(value, eof, ROUND_UP) != V_EQ || value != 7 || !eof.eof() ||
      eof.fail()) {
    return false;
  }
  std::istringstream exponent_eof("1e1");
  if (input(value, exponent_eof, ROUND_UP) != V_EQ || value != 10 ||
      !exponent_eof.eof() || exponent_eof.fail()) {
    return false;
  }
  for (const char* text : {"?", "1e+"}) {
    std::istringstream stream(text);
    stream.exceptions(std::ios::failbit);
    bool caught = false;
    try {
      (void)input(value, stream, ROUND_UP);
    } catch (const std::ios_base::failure&) {
      caught = true;
    }
    if (!caught || !stream.fail()) {
      return false;
    }
    value = 0;
  }
  for (std::ios::iostate state :
       {std::ios::failbit, std::ios::badbit, std::ios::eofbit}) {
    std::istringstream stream("5!");
    stream.setstate(state);
    if (input(value, stream, ROUND_UP) != V_CVT_STR_UNK || !stream.fail()) {
      return false;
    }
    stream.clear();
    value = 0;
    if (input(value, stream, ROUND_UP) != V_EQ || value != 5 ||
        tail(stream) != "!") {
      return false;
    }
  }
  for (const char* text : {"1!", "1.5!", "0x1!", "?"}) {
    Reject_Putback_Input buffer(text);
    std::istream stream(&buffer);
    if (input(value, stream, ROUND_UP) != V_CVT_STR_UNK || !stream.bad()) {
      return false;
    }
    value = 0;
    std::stringbuf replacement("3/2!");
    stream.rdbuf(&replacement);
    stream.clear();
    if (input(value, stream, ROUND_UP) != V_EQ || value != mpq_class(3, 2) ||
        !canonical(value) || tail(stream) != "!") {
      return false;
    }
  }
  for (const char* prefix : {"", "1", "1e", "1e1"}) {
    for (bool enabled : {false, true}) {
      Throw_Input buffer(prefix);
      std::istream stream(&buffer);
      if (enabled) {
        stream.exceptions(std::ios::badbit);
      }
      bool caught = false;
      try {
        if (input(value, stream, ROUND_UP) != V_CVT_STR_UNK) {
          return false;
        }
      } catch (const std::runtime_error&) {
        caught = true;
      }
      if (caught != enabled || !stream.bad()) {
        return false;
      }
      value = 0;
      stream.exceptions(std::ios::goodbit);
      std::stringbuf replacement("3/2!");
      stream.rdbuf(&replacement);
      stream.clear();
      if (input(value, stream, ROUND_UP) != V_EQ ||
          value != mpq_class(3, 2) || !canonical(value) ||
          tail(stream) != "!") {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000527
  @verifies PPL-SPEC-000529
*/
template <typename Number>
bool
integer_input_type() {
  using I =
    std::remove_cv_t<std::remove_reference_t<decltype(stored(Number()))>>;
  const Rounding_Dir requests[] = {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                                   ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION};
  for (bool negative : {false, true}) {
    if (negative && !std::numeric_limits<I>::is_signed) {
      continue;
    }
    for (Rounding_Dir direction : requests) {
      Number value;
      put(value, I(17));
      const char* text = negative ? "-7/2!" : "7/2!";
      std::istringstream stream(text);
      const long expected = negative ? (round_down(direction) ? -4 : -3)
                                     : (round_up(direction) ? 4 : 3);
      const Result expected_status = round_ignore(direction) ? V_LGE
                                     : round_down(direction) ? V_GT
                                                             : V_LT;
      const Result status = input(value, stream, direction);
      if (status != expected_status ||
          stored(value) != static_cast<I>(expected) || tail(stream) != "!") {
        return false;
      }
    }
  }
  Number value;
  std::istringstream exact("8/2!");
#ifdef NDEBUG
  const Result status = V_LGE;
#else
  const Result status = V_EQ;
#endif
  return input(value, exact, ROUND_NOT_NEEDED) == status &&
         stored(value) == 4 && tail(exact) == "!";
}

/*!
  @verifies PPL-SPEC-000527
  @verifies PPL-SPEC-000529
*/
template <typename Function>
bool
all_integer_types(Function function) {
  return function.template operator()<char>() &&
         function.template operator()<signed char>() &&
         function.template operator()<unsigned char>() &&
         function.template operator()<short>() &&
         function.template operator()<unsigned short>() &&
         function.template operator()<int>() &&
         function.template operator()<unsigned int>() &&
         function.template operator()<long>() &&
         function.template operator()<unsigned long>() &&
         function.template operator()<long long>() &&
         function.template operator()<unsigned long long>();
}

/*! @verifies PPL-SPEC-000527 Checks literal directed/truncated fractional
    input for every native integer and checked form, plus unbounded storage.
 */
bool
integral_destinations() {
  if (!all_integer_types([]<typename I>() {
        return integer_input_type<I>() &&
               integer_input_type<
                 Checked_Number<I, Check_Overflow_Policy<I>>>();
      })) {
    return false;
  }
  for (bool negative : {false, true}) {
    const Rounding_Dir requests[] = {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                                     ROUND_DOWN | ROUND_STRICT_RELATION,
                                     ROUND_UP | ROUND_STRICT_RELATION};
    for (Rounding_Dir direction : requests) {
      mpz_class value;
      std::istringstream stream(negative ? "-7/2!" : "7/2!");
      const long expected = negative ? (round_down(direction) ? -4 : -3)
                                     : (round_up(direction) ? 4 : 3);
      const Result expected_status = round_ignore(direction) ? V_LGE
                                     : round_strict_relation(direction)
                                       ? (round_down(direction) ? V_GT : V_LT)
                                     : round_down(direction) ? V_GE
                                                             : V_LE;
      if (input(value, stream, direction) != expected_status ||
          value != expected || tail(stream) != "!") {
        return false;
      }
    }
  }
  std::istringstream stream("100000000000000000000000000000000000000003!");
  mpz_class value;
  return input(value, stream, ROUND_UP) == V_LE &&
         value == mpz_class("100000000000000000000000000000000000000003") &&
         tail(stream) == "!";
}

/*! @verifies PPL-SPEC-000527 Exercises native range decisions after
    combining both exponent scales. */
bool
scaled_integral_destinations() {
  using I = signed char;
  using Number = Checked_Number<I, Check_Overflow_Policy<I>>;
  const int digits = std::numeric_limits<I>::digits;
  const std::string beyond_range = "0x1p" + std::to_string(digits + 3) + "!";
  Number above;
  std::istringstream positive(beyond_range);
  if (input(above, positive, ROUND_DOWN) != V_GT_SUP
      || stored(above) != std::numeric_limits<I>::max()
      || tail(positive) != "!") {
    return false;
  }
  Number below;
  std::istringstream negative("-" + beyond_range);
  if (input(below, negative, ROUND_UP) != V_LT_INF
      || stored(below) != std::numeric_limits<I>::min()
      || tail(negative) != "!") {
    return false;
  }
  Number exact;
  std::istringstream at_minimum("-0x1p" + std::to_string(digits) + "!");
  if (input(exact, at_minimum, ROUND_DOWN) != V_EQ
      || stored(exact) != std::numeric_limits<I>::min()
      || tail(at_minimum) != "!") {
    return false;
  }
  I value{};
  std::istringstream tiny("-1e-28!");
  if (input(value, tiny, ROUND_DOWN | ROUND_STRICT_RELATION) != V_GT
      || value != -1 || tail(tiny) != "!") {
    return false;
  }
  std::istringstream reduced("4^^3*^40/2^^1*^80!");
  return input(value, reduced, ROUND_UP) == V_EQ && value == 3
    && tail(reduced) == "!";
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000528
*/
template <typename Number, typename F>
bool
floating_input_type() {
  for (bool negative : {false, true}) {
    for (Rounding_Dir direction : directions) {
      if (round_not_needed(direction)) {
        continue;
      }
      Number value;
      put(value, F(17));
      std::istringstream stream(negative ? "-0.1!" : "0.1!");
      const mpq_class expected(negative ? -1 : 1, 10);
      const Result status = input(value, stream, direction);
      const F actual = stored(value);
      const mpq_class rational(exact_native(actual));
      if (!rounded_value(actual, expected, direction, FE_TOWARDZERO,
                         negative) ||
          status != (rational < expected ? V_GT : V_LT) ||
          tail(stream) != "!") {
        return false;
      }
    }
  }
  for (Rounding_Dir direction : directions) {
    Number value;
    std::istringstream exact("1.5!");
    if (input(value, exact, direction) != V_EQ || stored(value) != F(1.5) ||
        tail(exact) != "!") {
      return false;
    }
    std::istringstream zero("-0.0!");
    if (input(value, zero, direction) != V_EQ || stored(value) != F(0) ||
        std::signbit(stored(value)) || tail(zero) != "!") {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000528 Exercises directed bounds and signed
    zero for nonzero values far from the rounding boundaries. */
template <typename F>
bool
scaled_floating_input_type() {
  using Limit = std::numeric_limits<F>;
  const std::string above = "0x1p" + std::to_string(Limit::max_exponent + 8) + "!";
  const int denorm_exponent = Limit::min_exponent - Limit::digits;
  const std::string tiny = "0x1p" + std::to_string(denorm_exponent - 8) + "!";
  for (bool negative : {false, true}) {
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      F value{};
      const std::string sign = negative ? "-" : "";
      std::istringstream overflow(sign + above);
      const bool toward_finite = negative ? round_up(direction) : round_down(direction);
      const F bound = toward_finite ? Limit::max() : Limit::infinity();
      const Result expected_overflow = negative
        ? (toward_finite ? V_LT_INF : V_GT_MINUS_INFINITY)
        : (toward_finite ? V_GT_SUP : V_LT_PLUS_INFINITY);
      if (input(value, overflow, direction) != expected_overflow
          || value != (negative ? -bound : bound) || tail(overflow) != "!") {
        return false;
      }
      std::istringstream underflow(sign + tiny);
      const bool away_from_zero = negative ? round_down(direction) : round_up(direction);
      const F magnitude = away_from_zero ? Limit::denorm_min() : F(0);
      const Result expected_underflow = (negative == away_from_zero) ? V_GT : V_LT;
      if (input(value, underflow, direction) != expected_underflow
          || value != (negative ? -magnitude : magnitude)
          || std::signbit(value) != negative || tail(underflow) != "!") {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000528 Checks exact token-to-rational rounding,
    raw/checked formats, every request and lexical negative-zero semantics. */
bool
floating_destinations() {
#if PPL_SUPPORTED_FLOAT
  if (!scaled_floating_input_type<float>() ||
      !floating_input_type<float, float>() ||
      !floating_input_type<
        Checked_Number<float, Check_Overflow_Policy<float>>, float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!scaled_floating_input_type<double>() ||
      !floating_input_type<double, double>() ||
      !floating_input_type<
        Checked_Number<double, Check_Overflow_Policy<double>>, double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!scaled_floating_input_type<long double>() ||
      !floating_input_type<long double, long double>() ||
      !floating_input_type<
        Checked_Number<long double, Check_Overflow_Policy<long double>>,
        long double>()) {
    return false;
  }
#endif
  return true;
}

#endif

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000529
*/
std::string
decimal_oracle(const mpq_class& source) {
  mpz_class numerator(source.get_num() < 0 ? -source.get_num()
                                           : source.get_num());
  const mpz_class denominator(source.get_den());
  const mpz_class integer(numerator / denominator);
  mpz_class remainder(numerator % denominator);
  std::string text(integer.get_str(10));
  if (source < 0) {
    text.insert(text.begin(), '-');
  }
  if (remainder == 0) {
    return text;
  }
  text += '.';
  while (remainder != 0) {
    remainder *= 10;
    const mpz_class digit(remainder / denominator);
    text += static_cast<char>('0' + digit.get_ui());
    remainder %= denominator;
  }
  return text;
}

/*!
  @verifies PPL-SPEC-000529
*/
template <typename Number, typename F>
bool
floating_output_type() {
  const F entries[] = {F(0),
                       F(-0.0),
                       F(.1),
                       F(-.1),
                       F(1.5),
                       F(-1.5),
                       std::numeric_limits<F>::denorm_min(),
                       -std::numeric_limits<F>::denorm_min(),
                       std::numeric_limits<F>::min(),
                       std::numeric_limits<F>::max()};
  for (F entry : entries) {
    Number value;
    put(value, entry);
    const mpq_class exact(exact_native(entry));
    const std::string expected(decimal_oracle(exact));
    for (Rounding_Dir direction : directions) {
      std::ostringstream stream;
      stream << std::hexfloat;
      stream.precision(1);
      const auto flags = stream.flags();
      const int hardware = std::fegetround();
      if (output(stream, value, Numeric_Format(), direction) != V_EQ ||
          stream.str() != expected || stream.flags() != flags ||
          stream.precision() != 1 || !preserved(value, entry) ||
          std::fegetround() != hardware) {
        return false;
      }
      mpq_class roundtrip;
      std::istringstream input_stream(stream.str());
      if (input(roundtrip, input_stream, ROUND_UP) != V_EQ ||
          roundtrip != exact) {
        return false;
      }
    }
  }
  for (bool negative : {false, true}) {
    Number value;
    const F infinity = std::numeric_limits<F>::infinity();
    put(value, negative ? -infinity : infinity);
    std::ostringstream stream;
    if (output(stream, value, Numeric_Format(), ROUND_IGNORE) != V_EQ ||
        stream.str() != (negative ? "-inf" : "+inf") ||
        !std::isinf(stored(value)) ||
        std::signbit(stored(value)) != negative) {
      return false;
    }
  }
  Number nan;
  put(nan, std::numeric_limits<F>::quiet_NaN());
  std::ostringstream stream;
  return output(stream, nan, Numeric_Format(), ROUND_IGNORE) == V_EQ &&
         stream.str() == "nan" && std::isnan(stored(nan));
}

#endif

/*!
  @verifies PPL-SPEC-000529
*/
class Reject_Output : public std::streambuf {
  /*! \brief
    Reject bulk output without inspecting the ignored buffer and count.

    \return
    Zero accepted bytes.

    @verifies PPL-SPEC-000529
  */
  std::streamsize
  xsputn(const char*, std::streamsize) override {
    return 0;
  }

  /*! \brief
    Reject single-character output without consuming its ignored input.

    \return
    EOF, indicating output refusal.

    @verifies PPL-SPEC-000529
  */
  int_type
  overflow(int_type) override {
    return traits_type::eof();
  }
};

/*!
  @verifies PPL-SPEC-000529
*/
class Throw_Output : public std::streambuf {
  /*! \brief
    Inject output failure before accepting any character.

    All unnamed output arguments are deliberately ignored.

    \return
    No value is returned normally.

    \exception std::runtime_error
    This output callback is invoked.

    @verifies PPL-SPEC-000529
  */
  std::streamsize
  xsputn(const char*, std::streamsize) override {
    throw std::runtime_error("stream buffer rejected output");
  }

  /*! \brief
    Inject output failure before accepting any character.

    All unnamed output arguments are deliberately ignored.

    \return
    No value is returned normally.

    \exception std::runtime_error
    This output callback is invoked.

    @verifies PPL-SPEC-000529
  */
  int_type
  overflow(int_type) override {
    throw std::runtime_error("stream buffer rejected output");
  }
};

/*! @verifies PPL-SPEC-000529 Checks literal integral/rational formatting,
    exact native decimal oracles, width/precision, round trips and delivery
   errors. */
bool
mathematical_output() {
  if (!all_integer_types([]<typename I>() {
        const I source = I(15);
        for (Rounding_Dir direction : directions) {
          std::ostringstream stream;
          if (output(stream, source, Numeric_Format(), direction) != V_EQ ||
              stream.str() != "15" || source != I(15)) {
            return false;
          }
          std::ostringstream hex;
          hex << std::hex;
          if (output(hex, source, Numeric_Format(), direction) != V_EQ ||
              hex.str() != "f") {
            return false;
          }
        }
        return true;
      })) {
    return false;
  }
  const mpz_class large("-100000000000000000000000000000000000000003");
  const mpq_class rational(-15, 8);
  for (Rounding_Dir direction : directions) {
    std::ostringstream integer_stream, rational_stream;
    if (output(integer_stream, large, Numeric_Format(), direction) != V_EQ ||
        integer_stream.str() !=
          "-100000000000000000000000000000000000000003" ||
        output(rational_stream, rational, Numeric_Format(), direction) !=
          V_EQ ||
        rational_stream.str() != "-15/8") {
      return false;
    }
  }
  const int source(15);
  std::ostringstream padded;
  padded << std::setfill('_') << std::setw(4);
  if (output(padded, source, Numeric_Format(), ROUND_IGNORE) != V_EQ ||
      padded.str() != "__15" || padded.width() != 0) {
    return false;
  }
  Reject_Output reject;
  std::ostream rejected(&reject);
  if (output(rejected, source, Numeric_Format(), ROUND_IGNORE) != V_EQ ||
      !rejected.bad()) {
    return false;
  }
  Throw_Output throwing;
  std::ostream caught_by_stream(&throwing);
  if (output(caught_by_stream, source, Numeric_Format(), ROUND_IGNORE) !=
        V_EQ ||
      !caught_by_stream.bad()) {
    return false;
  }
  std::ostream rethrown(&throwing);
  rethrown.exceptions(std::ios::badbit);
  bool caught = false;
  try {
    (void)output(rethrown, source, Numeric_Format(), ROUND_IGNORE);
  } catch (const std::runtime_error&) {
    caught = true;
  }
  if (!caught || !rethrown.bad() || source != 15) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!floating_output_type<float, float>() ||
      !floating_output_type<
        Checked_Number<float, Check_Overflow_Policy<float>>, float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!floating_output_type<double, double>() ||
      !floating_output_type<
        Checked_Number<double, Check_Overflow_Policy<double>>, double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!floating_output_type<long double, long double>() ||
      !floating_output_type<
        Checked_Number<long double, Check_Overflow_Policy<long double>>,
        long double>()) {
    return false;
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-000530
*/
template <typename T>
struct Observed_Policy : Check_Overflow_Policy<T> {
  static constexpr Rounding_Dir ROUND_DEFAULT_INPUT = ROUND_UP;
  static inline std::vector<Result> results;
  static inline bool reject = false;

  /*!
    @verifies PPL-SPEC-000530
  */
  static void
  handle_result(Result result) {
    results.push_back(result);
    if (reject) {
      throw std::runtime_error("policy rejected result");
    }
  }
};

/*!
  @verifies PPL-SPEC-000530
*/
struct Output_Only_Policy : Check_Overflow_Policy<int> {
  static inline std::vector<Result> results;

  /*!
    @verifies PPL-SPEC-000530
  */
  static void
  handle_result(Result result) {
    results.push_back(result);
  }
};

/*! @verifies PPL-SPEC-000530 Checks policy defaults, exact stream identity,
    handler counts, syntax rejection, recovery and handler/stream exceptions.
 */
bool
checked_stream_policy() {
  using Policy = Observed_Policy<int>;
  using Number = Checked_Number<int, Policy>;
  Number value;
  put(value, 17);
  Policy::results.clear();
  Policy::reject = false;
  std::istringstream stream("7/2!");
  if (&(stream >> value) != &stream || stored(value) != 4 ||
      Policy::results != std::vector<Result>{V_LT} || tail(stream) != "!") {
    return false;
  }
  std::ostringstream text;
  if (&(text << value) != &text || text.str() != "4" ||
      Policy::results != std::vector<Result>({V_LT, V_EQ}) ||
      stored(value) != 4) {
    return false;
  }
  Policy::results.clear();
  std::istringstream invalid("?");
  if (&(invalid >> value) != &invalid || !invalid.fail() ||
      !Policy::results.empty()) {
    return false;
  }
  put(value, 0);
  invalid.clear();
  invalid.str("3/2!");
  if (&(invalid >> value) != &invalid || stored(value) != 2 ||
      Policy::results != std::vector<Result>{V_LT}) {
    return false;
  }
  Policy::results.clear();
  std::istringstream failmask("?");
  failmask.exceptions(std::ios::failbit);
  bool caught = false;
  try {
    failmask >> value;
  } catch (const std::ios_base::failure&) {
    caught = true;
  }
  if (!caught || !failmask.fail() || !Policy::results.empty()) {
    return false;
  }
  put(value, 0);
  Policy::results.clear();
  Policy::reject = true;
  std::istringstream rejected("7/2!");
  caught = false;
  try {
    rejected >> value;
  } catch (const std::runtime_error&) {
    caught = true;
  }
  Policy::reject = false;
  if (!caught || Policy::results != std::vector<Result>{V_LT}) {
    return false;
  }
  put(value, 4);
  Policy::results.clear();
  Policy::reject = true;
  std::ostringstream rejected_output;
  caught = false;
  try {
    rejected_output << value;
  } catch (const std::runtime_error&) {
    caught = true;
  }
  Policy::reject = false;
  if (!caught || Policy::results != std::vector<Result>{V_EQ} ||
      rejected_output.str() != "4" || stored(value) != 4) {
    return false;
  }
  Checked_Number<int, Output_Only_Policy> output_only;
  put(output_only, 17);
  Output_Only_Policy::results.clear();
  std::ostringstream only;
  return &(only << output_only) == &only && only.str() == "17" &&
         Output_Only_Policy::results == std::vector<Result>{V_EQ};
}

/*!
  \brief Run the numerictextspec1 contract controls and report their outcome.
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
  @verifies PPL-SPEC-000527
  @verifies PPL-SPEC-000528
  @verifies PPL-SPEC-000529
  @verifies PPL-SPEC-000530
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the numerictextspec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
  @verifies PPL-SPEC-000527
  @verifies PPL-SPEC-000528
  @verifies PPL-SPEC-000529
  @verifies PPL-SPEC-000530
*/
int
main() {
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return 1;
  }
  const Test tests[] = {
    {"exact_tokens", exact_tokens},
    {"syntax_and_stream_failures", syntax_and_stream_failures},
    {"integral_destinations", integral_destinations},
    {"scaled_integral_destinations", scaled_integral_destinations},
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    {"floating_destinations", floating_destinations},
#endif
    {"mathematical_output", mathematical_output},
    {"checked_stream_policy", checked_stream_policy},
  };
  bool all_succeeded = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    for (const Test& test : tests) {
      bool succeeded = false;
      try {
        succeeded = test.function();
      } catch (const std::exception& error) {
        std::cerr << test.name << ": " << error.what() << '\n';
      } catch (...) {
        std::cerr << test.name << ": unexpected exception\n";
      }
      if (!succeeded || std::fegetround() != mode) {
        std::cerr << test.name << ": failed in hardware mode " << mode
                  << '\n';
        all_succeeded = false;
      }
    }
  }
  std::fesetenv(&saved);
  return all_succeeded ? 0 : 1;
}

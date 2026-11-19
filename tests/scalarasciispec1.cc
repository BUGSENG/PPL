/* Scalar machine ASCII persistence tests.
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
#include "checked_numeric_limits.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <streambuf>
#include <string>
#include <type_traits>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000571
  @verifies PPL-SPEC-000574
*/
template <typename T>
struct Ascii_Policy : Check_Overflow_Policy<T> {
  static constexpr Rounding_Dir ROUND_DEFAULT_INPUT =
    static_cast<Rounding_Dir>(static_cast<unsigned>(ROUND_UP) |
                              static_cast<unsigned>(ROUND_STRICT_RELATION));
  inline static unsigned calls = 0;
  inline static bool reject = false;

  /*!
    @verifies PPL-SPEC-000571
    @verifies PPL-SPEC-000574
  */
  static void
  handle_result(Result) {
    ++calls;
    if (reject) {
      throw std::runtime_error("ASCII result");
    }
  }
};

/*!
  @verifies PPL-SPEC-000571
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
  @verifies PPL-SPEC-000574
*/
template <typename T>
void
put(T& destination, const T& value) {
  destination = value;
}

/*!
  @verifies PPL-SPEC-000571
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
  @verifies PPL-SPEC-000574
*/
template <typename T, typename Policy>
void
put(Checked_Number<T, Policy>& destination, const T& value) {
  destination.raw_value() = value;
}

/*!
  @verifies PPL-SPEC-000571
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
  @verifies PPL-SPEC-000574
*/
template <typename Number>
const auto&
stored(const Number& source) {
  return Native_Checked_From_Wrapper<Number>::raw_value(source);
}

/*!
  @verifies PPL-SPEC-000571
*/
template <typename Number, typename T>
bool
exact_round_trip(const T& literal) {
  Number source, destination;
  put(source, literal);
  put(destination, T(7));
  std::stringstream stream;
  stream.imbue(std::locale::classic());
  ascii_dump(stream, source);
  if (stored(source) != literal || !ascii_load(stream, destination) ||
      stored(destination) != literal) {
    return false;
  }
  put(source, T(3));
  return stored(destination) == literal;
}

/*!
  @verifies PPL-SPEC-000571
*/
template <typename I>
bool
integral_type() {
  using Number = Checked_Number<I, Ascii_Policy<I>>;
  for (I value : {I(0), I(1), I(65), std::numeric_limits<I>::max(),
                  std::numeric_limits<I>::min()}) {
    if (!exact_round_trip<I>(value) || !exact_round_trip<Number>(value)) {
      return false;
    }
  }
  for (I value : {I(9), I(10), I(11), I(12), I(13), I(32)}) {
    if (!exact_round_trip<Number>(value)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000571 Checks exact scalar round trips, integer
    endpoints, checked character whitespace values and large GMP values. */
bool
exact_record_values() {
  if (!integral_type<char>() || !integral_type<signed char>() ||
      !integral_type<unsigned char>() || !integral_type<short>() ||
      !integral_type<unsigned short>() || !integral_type<int>() ||
      !integral_type<unsigned int>() || !integral_type<long>() ||
      !integral_type<unsigned long>() || !integral_type<long long>() ||
      !integral_type<unsigned long long>()) {
    return false;
  }
  const mpz_class huge((mpz_class(1) << 8192) + 17);
  for (const mpz_class& integer : {mpz_class(0), huge, mpz_class(-huge)}) {
    if (!exact_round_trip<mpz_class>(integer) ||
        !exact_round_trip<Checked_Number<mpz_class, Ascii_Policy<mpz_class>>>(
          integer)) {
      return false;
    }
  }
  const mpq_class fraction(huge, 19);
  for (const mpq_class& rational :
       {mpq_class(0), mpq_class(-7, 3), fraction}) {
    if (!exact_round_trip<mpq_class>(rational) ||
        !exact_round_trip<Checked_Number<mpq_class, Ascii_Policy<mpq_class>>>(
          rational)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000571
*/
template <typename Number, typename T>
bool
decimal_format(const T& literal, const char* expected) {
  Number source;
  put(source, literal);
  std::ostringstream stream;
  ascii_dump(stream, source);
  return stream.str() == expected && stored(source) == literal;
}

/*! @verifies PPL-SPEC-000571 Checks decimal formats and record framing,
    plus ordinary raw GMP representation extraction without arithmetic use. */
bool
exact_formats_and_framing() {
  if (!decimal_format<int>(-23, "-23") ||
      !decimal_format<unsigned long>(19UL, "19") ||
      !decimal_format<Checked_Number<char, Ascii_Policy<char>>>(char(65),
                                                                "65") ||
      !decimal_format<Checked_Number<signed char, Ascii_Policy<signed char>>>(
        static_cast<signed char>(-13), "-13") ||
      !decimal_format<
        Checked_Number<unsigned char, Ascii_Policy<unsigned char>>>(
        static_cast<unsigned char>(32), "32") ||
      !decimal_format<mpq_class>(mpq_class(-7, 3), "-7/3") ||
      !decimal_format<Checked_Number<mpq_class, Ascii_Policy<mpq_class>>>(
        mpq_class(-7, 3), "-7/3")) {
    return false;
  }
  std::stringstream stream;
  for (int value : {-23, 0, 19}) {
    ascii_dump(stream, value);
    stream << ' ';
  }
  for (int expected : {-23, 0, 19}) {
    int value = 7;
    if (!ascii_load(stream, value) || value != expected) {
      return false;
    }
  }
  for (const char* token : {"2/4", "1/0"}) {
    mpq_class representation;
    std::istringstream raw(token);
    if (!ascii_load(raw, representation)) {
      return false;
    }
    const mpz_class expected_num(token[0] - '0');
    const mpz_class expected_den(token[2] - '0');
    if (representation.get_num() != expected_num ||
        representation.get_den() != expected_den) {
      return false;
    }
    representation = 0;
    if (representation.get_num() != 0 || representation.get_den() != 1) {
      return false;
    }
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
  @verifies PPL-SPEC-000574
*/
template <typename Number>
std::string
byte_token(const Number& value, bool uppercase = false) {
  const char* alphabet = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
  std::array<unsigned char, sizeof(Number)> bytes;
  std::memcpy(bytes.data(), std::addressof(value), sizeof(Number));
  std::string result;
  for (unsigned char byte : bytes) {
    result += alphabet[byte >> 4];
    result += alphabet[byte & 15];
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
*/
template <typename Number, typename F>
bool
floating_record_value(F literal) {
  Number source;
  put(source, literal);
  const std::string expected = byte_token(source);
  for (int precision : {1, 6, 30}) {
    std::stringstream stream;
    stream.precision(precision);
    const auto flags = stream.flags();
    ascii_dump(stream, source);
    if (stream.str().substr(0, expected.size()) != expected ||
        stream.str().substr(expected.size(), 2) != " (" ||
        stream.str().back() != ')' || stream.fill() != '0' ||
        stream.flags() != flags || stored(source) != literal ||
        std::signbit(stored(source)) != std::signbit(literal)) {
      return false;
    }
    Number restored;
    put(restored, F(7));
    if (!ascii_load(stream, restored) ||
        std::memcmp(std::addressof(source), std::addressof(restored),
                    sizeof(Number)) != 0 ||
        stored(restored) != literal ||
        std::signbit(stored(restored)) != std::signbit(literal)) {
      return false;
    }
  }
  for (bool uppercase : {false, true}) {
    std::istringstream independent(byte_token(source, uppercase) +
                                   " (discarded) next");
    Number restored;
    if (!ascii_load(independent, restored) ||
        std::memcmp(std::addressof(source), std::addressof(restored),
                    sizeof(Number)) != 0) {
      return false;
    }
    std::string next;
    independent >> next;
    if (next != "next") {
      return false;
    }
  }
  using Recorded = Checked_Number<F, Ascii_Policy<F>>;
  Recorded result_source, result_destination;
  result_source.raw_value() = literal;
  std::istringstream result_only(byte_token(result_source) + " (any)");
  Ascii_Policy<F>::calls = 0;
  return ascii_load(result_only, result_destination) &&
         std::memcmp(std::addressof(result_source),
                     std::addressof(result_destination),
                     sizeof(Recorded)) == 0 &&
         Ascii_Policy<F>::calls == 0;
}

/*!
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
*/
template <typename F>
bool
floating_type() {
  for (F value :
       {F(0), -F(0), F(1.25), F(-2.5), F(0xabcdefU) / F(0x800000U),
        F(0x1abcdef1234567ULL) / F(0x10000000000000ULL),
        std::numeric_limits<F>::denorm_min(),
        -std::numeric_limits<F>::denorm_min(), std::numeric_limits<F>::min(),
        -std::numeric_limits<F>::max(), std::numeric_limits<F>::max()}) {
    if (!floating_record_value<F>(value) ||
        !floating_record_value<Checked_Number<F, Ascii_Policy<F>>>(value)) {
      return false;
    }
  }
  std::stringstream sequence;
  const F first = F(1.25), second = -F(0);
  ascii_dump(sequence, first);
  sequence << '\n';
  ascii_dump(sequence, second);
  F restored_first = F(7), restored_second = F(7);
  if (!ascii_load(sequence, restored_first) ||
      !ascii_load(sequence, restored_second) || restored_first != first ||
      restored_second != second ||
      std::signbit(restored_second) != std::signbit(second)) {
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000572 Checks independent byte encoding, precision
    independence and formatting state for every supported floating type.
    @verifies PPL-SPEC-000573 Checks byte-authoritative reload, hex letter
    cases, signed zero, following tokens and no-handler-call checked reload.
 */
bool
floating_records() {
#if PPL_SUPPORTED_FLOAT
  if (!floating_type<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!floating_type<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!floating_type<long double>()) {
    return false;
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-000573
  @verifies PPL-SPEC-000574
*/
template <typename F>
bool
malformed_floating_type() {
  const F source = F(1.25);
  const std::string bytes = byte_token(source);
  for (const std::string& malformed :
       {std::string(), std::string("0"), bytes + "00 (1)",
        bytes.substr(1) + " (1)", bytes, bytes + " ()", bytes + " (",
        bytes + " 1)", bytes + " (1", bytes + " []", bytes + " [1)",
        bytes + " (1]"}) {
    F destination = F(7);
    std::istringstream stream(malformed);
    if (ascii_load(stream, destination)) {
      return false;
    }
    destination = F(0);
    stream.clear();
    stream.str(bytes + " (reset)");
    if (!ascii_load(stream, destination) || destination != source) {
      return false;
    }
  }
  for (std::size_t position = 0; position < bytes.size(); ++position) {
    for (char invalid : {'g', '/', ':', '@', '`', 'G'}) {
      std::string malformed(bytes);
      malformed[position] = invalid;
      F destination = F(7);
      std::istringstream stream(malformed + " (1)");
      if (ascii_load(stream, destination)) {
        return false;
      }
      destination = F(0);
    }
  }
  F destination = F(7);
  std::istringstream shape(bytes + " ()");
  if (ascii_load(shape, destination) || shape.fail()) {
    return false;
  }
  destination = F(0);
  std::istringstream truncated(bytes);
  truncated.exceptions(std::ios::failbit);
  bool caught = false;
  try {
    (void)ascii_load(truncated, destination);
  } catch (const std::ios_base::failure&) {
    caught = true;
  }
  destination = F(0);
  return caught && truncated.fail();
}

/*! @verifies PPL-SPEC-000573 Checks each malformed byte/delimiter stage,
    false return without failbit, extraction exceptions and explicit reuse.
    @verifies PPL-SPEC-000574 Checks failed floating extraction and retry. */
bool
malformed_floating_records() {
#if PPL_SUPPORTED_FLOAT
  if (!malformed_floating_type<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!malformed_floating_type<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!malformed_floating_type<long double>()) {
    return false;
  }
#endif
  return true;
}

#endif

/*!
  @verifies PPL-SPEC-000574
*/
class Reject_Output : public std::streambuf {
protected:
  /*! \brief
    Reject bulk output without inspecting the ignored buffer and count.

    \return
    Zero accepted bytes.

    @verifies PPL-SPEC-000574
  */
  std::streamsize
  xsputn(const char*, std::streamsize) override {
    return 0;
  }

  /*! \brief
    Reject single-character output without consuming its ignored input.

    \return
    EOF, indicating output refusal.

    @verifies PPL-SPEC-000574
  */
  int_type
  overflow(int_type) override {
    return traits_type::eof();
  }
};

/*!
  @verifies PPL-SPEC-000574
*/
class Throw_Output : public std::streambuf {
protected:
  /*! \brief
    Inject output failure before accepting any character.

    All unnamed output arguments are deliberately ignored.

    \return
    No value is returned normally.

    \exception std::runtime_error
    This output callback is invoked.

    @verifies PPL-SPEC-000574
  */
  std::streamsize
  xsputn(const char*, std::streamsize) override {
    throw std::runtime_error("ASCII output");
  }

  /*! \brief
    Inject output failure before accepting any character.

    All unnamed output arguments are deliberately ignored.

    \return
    No value is returned normally.

    \exception std::runtime_error
    This output callback is invoked.

    @verifies PPL-SPEC-000574
  */
  int_type
  overflow(int_type) override {
    throw std::runtime_error("ASCII output");
  }
};

/*!
  @verifies PPL-SPEC-000574
*/
class Throw_Input : public std::streambuf {
protected:
  /*! \brief
    Inject the scalar ASCII test input-delivery failure.

    \return
    No character is returned normally.

    \exception std::runtime_error
    This input callback is invoked.

    @verifies PPL-SPEC-000574
  */
  int_type
  underflow() override {
    throw std::runtime_error("ASCII input");
  }
};

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
  @verifies PPL-SPEC-000574
*/
template <typename Number, typename F>
bool
floating_stream_type(F literal) {
  Number source;
  put(source, literal);
  const std::string bytes = byte_token(source);
  Reject_Output reject;
  std::ostream rejected(&reject);
  const auto flags = rejected.flags();
  ascii_dump(rejected, source);
  if (!rejected.bad() || rejected.flags() != flags ||
      byte_token(source) != bytes) {
    return false;
  }
  for (bool enabled : {false, true}) {
    Throw_Output output_buffer;
    std::ostream output(&output_buffer);
    const auto original_flags = output.flags();
    if (enabled) {
      output.exceptions(std::ios::badbit);
    }
    bool caught = false;
    try {
      ascii_dump(output, source);
    } catch (const std::runtime_error&) {
      caught = true;
    }
    if (caught != enabled || !output.bad() || byte_token(source) != bytes ||
        (!caught && output.flags() != original_flags)) {
      return false;
    }
    Throw_Input ordinary_buffer;
    std::istream ordinary(&ordinary_buffer);
    if (enabled) {
      ordinary.exceptions(std::ios::badbit);
    }
    std::string ordinary_token;
    bool ordinary_caught = false;
    try {
      ordinary >> ordinary_token;
    } catch (const std::runtime_error&) {
      ordinary_caught = true;
    }
    Throw_Input input_buffer;
    std::istream input(&input_buffer);
    if (enabled) {
      input.exceptions(std::ios::badbit);
    }
    Number destination;
    put(destination, F(7));
    caught = false;
    try {
      if (ascii_load(input, destination)) {
        return false;
      }
    } catch (const std::runtime_error&) {
      caught = true;
    }
    if (caught != ordinary_caught || input.rdstate() != ordinary.rdstate() ||
        (!caught && !input.fail())) {
      return false;
    }
    input.exceptions(std::ios::goodbit);
    put(destination, F(0));
    std::stringbuf replacement(bytes + " (retry)");
    input.rdbuf(&replacement);
    input.clear();
    if (!ascii_load(input, destination) || byte_token(destination) != bytes ||
        byte_token(source) != bytes) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000572 Checks native/checked byte-output flags and
    source preservation through returning and throwing stream buffers.
    @verifies PPL-SPEC-000573 Checks byte-input delivery failure and retry.
    @verifies PPL-SPEC-000574 Checks floating persistence stream exceptions.
 */
bool
floating_stream_failures() {
#if PPL_SUPPORTED_FLOAT
  if (!floating_stream_type<float>(1.25f) ||
      !floating_stream_type<Checked_Number<float, Ascii_Policy<float>>>(
        1.25f)) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!floating_stream_type<double>(1.25) ||
      !floating_stream_type<Checked_Number<double, Ascii_Policy<double>>>(
        1.25)) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!floating_stream_type<long double>(1.25L) ||
      !floating_stream_type<
        Checked_Number<long double, Ascii_Policy<long double>>>(1.25L)) {
    return false;
  }
#endif
  return true;
}

#endif

/*!
  @verifies PPL-SPEC-000574
*/
template <typename Number, typename T>
bool
exact_input_failures(const T& expected, const char* recovery) {
  Number destination;
  for (const char* invalid : {"", "?", "-"}) {
    put(destination, T(7));
    std::istringstream stream(invalid);
    if (ascii_load(stream, destination) || !stream.fail()) {
      return false;
    }
    put(destination, T(0));
    stream.clear();
    stream.str(recovery);
    if (!ascii_load(stream, destination) || stored(destination) != expected) {
      return false;
    }
  }
  std::istringstream invalid("?");
  invalid.exceptions(std::ios::failbit);
  bool caught = false;
  try {
    (void)ascii_load(invalid, destination);
  } catch (const std::ios_base::failure&) {
    caught = true;
  }
  put(destination, T(0));
  return caught && invalid.fail();
}

/*! @verifies PPL-SPEC-000574 Checks stream masks, returning/throwing
    delivery, policy exceptions, preexisting state and successful retry. */
bool
stream_failures() {
  if (!exact_input_failures<int>(19, "19") ||
      !exact_input_failures<mpz_class>(mpz_class(19), "19") ||
      !exact_input_failures<mpq_class>(mpq_class(7, 3), "7/3") ||
      !exact_input_failures<Checked_Number<int, Ascii_Policy<int>>>(19,
                                                                    "19") ||
      !exact_input_failures<
        Checked_Number<mpq_class, Ascii_Policy<mpq_class>>>(mpq_class(7, 3),
                                                            "7/3")) {
    return false;
  }
  const int source = 23;
  Reject_Output reject;
  std::ostream rejected(&reject);
  ascii_dump(rejected, source);
  if (!rejected.bad() || source != 23) {
    return false;
  }
  for (bool enabled : {false, true}) {
    Throw_Output output_buffer;
    std::ostream output(&output_buffer);
    if (enabled) {
      output.exceptions(std::ios::badbit);
    }
    bool caught = false;
    try {
      ascii_dump(output, source);
    } catch (const std::runtime_error&) {
      caught = true;
    }
    if (caught != enabled || !output.bad() || source != 23) {
      return false;
    }
    Throw_Input ordinary_buffer;
    std::istream ordinary(&ordinary_buffer);
    if (enabled) {
      ordinary.exceptions(std::ios::badbit);
    }
    int ordinary_value = 7;
    bool ordinary_caught = false;
    try {
      ordinary >> ordinary_value;
    } catch (const std::runtime_error&) {
      ordinary_caught = true;
    }
    Throw_Input input_buffer;
    std::istream input(&input_buffer);
    if (enabled) {
      input.exceptions(std::ios::badbit);
    }
    int destination = 7;
    caught = false;
    try {
      if (ascii_load(input, destination)) {
        return false;
      }
    } catch (const std::runtime_error&) {
      caught = true;
    }
    if (caught != ordinary_caught || input.rdstate() != ordinary.rdstate() ||
        (!caught && !input.fail())) {
      return false;
    }
    input.exceptions(std::ios::goodbit);
    destination = 0;
    std::stringbuf replacement("19");
    input.rdbuf(&replacement);
    input.clear();
    if (!ascii_load(input, destination) || destination != 19) {
      return false;
    }
  }
  for (std::ios::iostate state :
       {std::ios::badbit, std::ios::failbit, std::ios::eofbit}) {
    std::istringstream input("19");
    input.setstate(state);
    int destination = 7;
    if (ascii_load(input, destination)) {
      return false;
    }
    input.clear();
    destination = 0;
    if (!ascii_load(input, destination) || destination != 19) {
      return false;
    }
  }
  using Policy = Ascii_Policy<int>;
  Checked_Number<int, Policy> checked;
  checked.raw_value() = 23;
  Policy::reject = true;
  bool output_caught = false, input_caught = false;
  std::ostringstream output;
  try {
    ascii_dump(output, checked);
  } catch (const std::runtime_error&) {
    output_caught = true;
  }
  std::istringstream input("19");
  try {
    (void)ascii_load(input, checked);
  } catch (const std::runtime_error&) {
    input_caught = true;
  }
  Policy::reject = false;
  checked.raw_value() = 0;
  input.clear();
  input.str("17");
  return output_caught && input_caught && ascii_load(input, checked) &&
         checked.raw_value() == 17;
}

/*!
  @verifies PPL-SPEC-000571
  @verifies PPL-SPEC-000574
*/
template <typename C>
std::string
character_decimal(C value) {
  if constexpr (std::numeric_limits<C>::is_signed) {
    return std::to_string(static_cast<long long>(value));
  } else {
    return std::to_string(static_cast<unsigned long long>(value));
  }
}

/*!
  @verifies PPL-SPEC-000571
*/
template <typename C>
bool
character_numeric_frames_type() {
  for (C value :
       {C(0), C(9), C(10), C(11), C(12), C(13), C(32), C(65),
        std::numeric_limits<C>::min(), std::numeric_limits<C>::max()}) {
    C destination = C(7);
    std::stringstream frame;
    frame.imbue(std::locale::classic());
    ascii_dump(frame, value);
    frame << " NEXT";
    if (frame.str() != character_decimal(value) + " NEXT" ||
        !ascii_load(frame, destination) || destination != value) {
      return false;
    }
    std::string next;
    if (!(frame >> next) || next != "NEXT") {
      return false;
    }
  }
  const C space = C(32), letter = C(65);
  std::stringstream sequence;
  ascii_dump(sequence, space);
  sequence << ' ';
  ascii_dump(sequence, letter);
  C first = C(7), second = C(7);
  return ascii_load(sequence, first) && ascii_load(sequence, second) &&
         first == space && second == letter && space == C(32) &&
         letter == C(65);
}

/*! @verifies PPL-SPEC-000571 Checks raw character numeric tokens, endpoints,
    whitespace-valued scalars and successive framed records. */
bool
raw_character_numeric_frames() {
  return character_numeric_frames_type<char>() &&
         character_numeric_frames_type<signed char>() &&
         character_numeric_frames_type<unsigned char>();
}

/*!
  @verifies PPL-SPEC-000571
  @verifies PPL-SPEC-000574
*/
template <typename C>
bool
character_input_failures_type() {
  const mpz_class lower(character_decimal(std::numeric_limits<C>::min()));
  const mpz_class upper(character_decimal(std::numeric_limits<C>::max()));
  for (const std::string& token :
       {mpz_class(lower - 1).get_str(), mpz_class(upper + 1).get_str(),
        std::string("-18446744073709551615"),
        std::string("18446744073709551616"), std::string("nonsense"),
        std::string()}) {
    for (bool exceptions : {false, true}) {
      C destination = C(7);
      std::istringstream input(token);
      if (exceptions) {
        input.exceptions(std::ios::failbit | std::ios::badbit);
      }
      bool caught = false, accepted = false;
      try {
        accepted = ascii_load(input, destination);
      } catch (const std::ios_base::failure&) {
        caught = true;
      }
      if (accepted || caught != exceptions || !input.fail()) {
        return false;
      }
      input.exceptions(std::ios::goodbit);
      input.clear();
      input.str("65 NEXT");
      destination = C(0);
      std::string next;
      if (!ascii_load(input, destination) || destination != C(65) ||
          !(input >> next) || next != "NEXT") {
        return false;
      }
    }
  }
  for (const char* text : {"65 NEXT", " 65 NEXT"}) {
    C destination = C(0);
    std::istringstream input(text);
    input >> std::noskipws;
    const bool accepted = ascii_load(input, destination);
    if (text[0] == ' ') {
      if (accepted || !input.fail()) {
        return false;
      }
    } else if (!accepted || destination != C(65) || input.peek() != ' ') {
      return false;
    }
  }
  // Compatible nondecimal flags retain ordinary formatted stream behavior.
  std::stringstream hex;
  hex << std::hex;
  ascii_dump(hex, C(65));
  if (hex.str() != "41") {
    return false;
  }
  hex >> std::hex;
  C restored = C(0);
  return ascii_load(hex, restored) && restored == C(65);
}

/*! @verifies PPL-SPEC-000571
    @verifies PPL-SPEC-000574 Checks character parse/range failures, huge
    unsigned-negative tokens, stream masks and explicit reset/retry. */
bool
raw_character_input_failures() {
  return character_input_failures_type<char>() &&
         character_input_failures_type<signed char>() &&
         character_input_failures_type<unsigned char>();
}

/*!
  \brief Run the scalarasciispec1 contract controls and report their outcome.
  @verifies PPL-SPEC-000571
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
  @verifies PPL-SPEC-000574
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the scalarasciispec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000571
  @verifies PPL-SPEC-000572
  @verifies PPL-SPEC-000573
  @verifies PPL-SPEC-000574
*/
int
main() {
  const Test tests[] = {
    {"exact_record_values", exact_record_values},
    {"exact_formats_and_framing", exact_formats_and_framing},
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    {"floating_records", floating_records},
    {"malformed_floating_records", malformed_floating_records},
    {"floating_stream_failures", floating_stream_failures},
#endif
    {"stream_failures", stream_failures},
    {"raw_character_numeric_frames", raw_character_numeric_frames},
    {"raw_character_input_failures", raw_character_input_failures},
  };
  const int original = std::fegetround();
  bool passed = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return 1;
    }
    for (const Test& test : tests) {
      bool result = false;
      try {
        result = test.function();
      } catch (const std::exception& error) {
        std::cerr << test.name << ": " << error.what() << '\n';
      }
      if (!result || std::fegetround() != mode) {
        std::cerr << test.name << " failed in hardware mode " << mode << '\n';
        passed = false;
      }
    }
  }
  if (std::fesetround(original) != 0) {
    return 1;
  }
  return passed ? 0 : 1;
}

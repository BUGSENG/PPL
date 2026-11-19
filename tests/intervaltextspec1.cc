/* Interval literal, text framing and persistence contracts.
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

#include "ppl-config.h"
#include "Rational_Interval.hh"
#include "Integer_Interval.hh"
#include <array>
#include <climits>
#include <iostream>
#include <limits>
#include <sstream>
#include <streambuf>
#include <string>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000725
  @verifies PPL-SPEC-000726
*/
struct Model {
  int lo, hi;
  bool open_lo, open_hi, empty;
};

/*!
  @verifies PPL-SPEC-000725
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000727
  @verifies PPL-SPEC-000728
*/
const std::array<mpq_class, 11> samples{{-3, -2, mpq_class(-3, 2), -1,
                                         mpq_class(-1, 2), 0, mpq_class(1, 2),
                                         1, mpq_class(3, 2), 2, 3}};

/*!
  @verifies PPL-SPEC-000725
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000727
  @verifies PPL-SPEC-000728
*/
bool
member(const Model& x, const mpq_class& q) {
  return !x.empty && (x.lo == -3 || q > x.lo || (q == x.lo && !x.open_lo)) &&
         (x.hi == 3 || q < x.hi || (q == x.hi && !x.open_hi));
}

/*!
  @verifies PPL-SPEC-000725
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000727
  @verifies PPL-SPEC-000728
*/
std::vector<Model>
models() {
  std::vector<Model> result{{0, 0, false, false, true}};
  for (int lo = -3; lo <= 2; ++lo) {
    for (int hi = lo; hi <= 3; ++hi) {
      if (hi == -3 || lo == 3) {
        continue;
      }
      for (bool ol : {false, true}) {
        for (bool oh : {false, true}) {
          if ((lo == -3 && ol) || (hi == 3 && oh)) {
            continue;
          }
          result.push_back({lo, hi, ol, oh, lo == hi && (ol || oh)});
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000725
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000727
  @verifies PPL-SPEC-000728
*/
Rational_Interval
interval(const Model& model) {
  Rational_Interval value(model.empty ? EMPTY : UNIVERSE);
  if (!model.empty) {
    if (model.lo != -3) {
      value.add_constraint(i_constraint(
        model.open_lo ? GREATER_THAN : GREATER_OR_EQUAL, model.lo));
    }
    if (model.hi != 3) {
      value.add_constraint(
        i_constraint(model.open_hi ? LESS_THAN : LESS_OR_EQUAL, model.hi));
    }
  }
  return value;
}

/*!
  @verifies PPL-SPEC-000725
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000727
  @verifies PPL-SPEC-000728
*/
bool
matches(const Rational_Interval& value, const Model& model) {
  if (!value.OK() || value.is_empty() != model.empty) {
    return false;
  }
  if (model.empty) {
    return true;
  }
  if (value.lower_is_boundary_infinity() != (model.lo == -3) ||
      value.upper_is_boundary_infinity() != (model.hi == 3)) {
    return false;
  }
  if (model.lo != -3 &&
      (value.lower() != model.lo || value.lower_is_open() != model.open_lo)) {
    return false;
  }
  if (model.hi != 3 &&
      (value.upper() != model.hi || value.upper_is_open() != model.open_hi)) {
    return false;
  }
  for (const mpq_class& q : samples) {
    if (value.contains(q) != member(model, q)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000724 Checks exact and inexact scalar literals, source
 * preservation and rejected syntax. */
bool
scalar_literals() {
  for (const auto& entry : std::array<std::pair<const char*, mpq_class>, 6>{
         {{"-3/2", mpq_class(-3, 2)},
          {"1/3", mpq_class(1, 3)},
          {"0", 0},
          {"2", 2},
          {"0.125", mpq_class(1, 8)},
          {"1.25e2", 125}}}) {
    std::string source = entry.first;
    const auto before = source;
    const Rational_Interval value(source.c_str());
    if (!value.OK() || !value.is_singleton() ||
        value.lower() != entry.second || value.upper() != entry.second ||
        source != before) {
      return false;
    }
  }
  for (const char* text : {"1/3", "-1/3"}) {
    const Integer_Interval value(text);
    const int lower = *text == '-' ? -1 : 0, upper = *text == '-' ? 0 : 1;
    if (!value.OK() || value.lower() != lower || value.upper() != upper) {
      return false;
    }
  }
  for (const char* text : {"", "word", "1/", "1e+", "[0,1]", "nan"}) {
    bool caught = false;
    try {
      const Rational_Interval value(text);
    } catch (const std::invalid_argument&) {
      caught = true;
    }
    if (!caught) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000725 Checks literal finite/ray formatting and
 * scalar-only singleton presentation. */
bool
readable_output() {
  for (const Model& model : models()) {
    const auto value = interval(model);
    std::ostringstream stream;
    if (&(stream << value) != &stream || !matches(value, model)) {
      return false;
    }
    std::ostringstream expected;
    if (model.empty) {
      expected << "[]";
    } else if (model.lo == model.hi) {
      expected << model.lo;
    } else {
      expected << (model.open_lo || model.lo == -3 ? '(' : '[');
      if (model.lo == -3) {
        expected << "-inf";
      } else {
        expected << model.lo;
      }
      expected << ", ";
      if (model.hi == 3) {
        expected << "+inf";
      } else {
        expected << model.hi;
      }
      expected << (model.open_hi || model.hi == 3 ? ')' : ']');
    }
    if (stream.str() != expected.str()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000726 Checks bracket framing, replacement, suffixes
 * and unchanged destinations on syntactic rejection. */
bool
bracketed_input() {
  for (const Model& model : models()) {
    if (!model.empty && model.lo != -3 && model.hi != 3) {
      std::ostringstream text;
      text << (model.open_lo ? '(' : '[') << model.lo << ", " << model.hi
           << (model.open_hi ? ')' : ']') << " tail";
      Rational_Interval value(27);
      std::istringstream stream(text.str());
      if (&(stream >> value) != &stream || stream.fail() ||
          !matches(value, model)) {
        return false;
      }
      std::string tail;
      if (!(stream >> tail) || tail != "tail") {
        return false;
      }
    }
  }
  for (const char* text : {"", "[", "[1,", "[1 2]", "{1,2]", "[1,2}", "word",
                           "3", "[nan,2]", "[0,nan]"}) {
    auto value = interval({-1, 1, true, false, false});
    std::istringstream stream(text);
    stream >> value;
    if (!stream.fail() || !matches(value, {-1, 1, true, false, false})) {
      return false;
    }
    stream.clear();
    stream.str("[0,2) tail");
    stream >> value;
    if (stream.fail() || !matches(value, {0, 2, false, true, false})) {
      return false;
    }
  }
  for (const char* text : {"[]", "[2,1]", "[2,2)", "(2,2]", "(2,2)"}) {
    Rational_Interval value;
    std::istringstream stream(text);
    stream >> value;
    if (stream.fail() || !value.OK() || !value.is_empty()) {
      return false;
    }
  }
  std::istringstream fractional("(-1/3,1/3)");
  Integer_Interval converted;
  fractional >> converted;
  return !fractional.fail() && converted.OK() && converted.lower() == -1 &&
         converted.upper() == 1;
}

/*! @verifies PPL-SPEC-000724
    @verifies PPL-SPEC-000726 Checks finite text beyond native storage bounds
   using outward endpoints and special metadata. */
bool
native_metadata_outward_text() {
  using Native =
    Interval<int,
             Interval_Info_Bitset<unsigned, Rational_Interval_Info_Policy>>;
  mpz_class magnitude = 1;
  magnitude <<= sizeof(int) * CHAR_BIT;
  magnitude += 17;
  const mpz_class negative_magnitude = -magnitude,
                  larger_magnitude = 2 * magnitude;
  const std::string positive = magnitude.get_str();
  const std::string negative = negative_magnitude.get_str();
  const std::string larger = larger_magnitude.get_str();
  auto matches_native = [](const Native& value, bool lower_infinite,
                           bool upper_infinite, int lower, int upper,
                           bool lower_open, bool upper_open) {
    return value.OK() && !value.is_empty() &&
           value.lower_is_boundary_infinity() == lower_infinite &&
           value.upper_is_boundary_infinity() == upper_infinite &&
           value.lower_is_open() == lower_open &&
           value.upper_is_open() == upper_open &&
           (lower_infinite || value.lower() == lower) &&
           (upper_infinite || value.upper() == upper);
  };
  const int minimum = std::numeric_limits<int>::min();
  const int maximum = std::numeric_limits<int>::max();
  for (bool negative_source : {false, true}) {
    std::string source = negative_source ? negative : positive;
    const std::string before = source;
    const Native value(source.c_str());
    if (source != before ||
        !matches_native(value, negative_source, !negative_source, maximum,
                        minimum, true, true)) {
      return false;
    }
  }

  struct Case {
    std::string text;
    bool lower_infinite, upper_infinite;
    int lower, upper;
    bool lower_open, upper_open;
  };

  for (const Case& test : std::array<Case, 5>{
         {{"[" + positive + "," + larger + "]", false, true, maximum, 0, true,
           true},
          {"[-" + larger + "," + negative + "]", true, false, 0, minimum,
           true, true},
          {"[" + negative + ",0]", true, false, 0, 0, true, false},
          {"[0," + positive + "]", false, true, 0, 0, false, true},
          {"[" + negative + "," + positive + "]", true, true, 0, 0, true,
           true}}}) {
    const std::string source = test.text + " tail", before = source;
    std::istringstream input(source);
    Native value(19);
    if (&(input >> value) != &input || input.fail() || source != before ||
        !matches_native(value, test.lower_infinite, test.upper_infinite,
                        test.lower, test.upper, test.lower_open,
                        test.upper_open)) {
      return false;
    }
    std::string tail;
    if (!(input >> tail) || tail != "tail") {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000727
    @verifies PPL-SPEC-000728 Checks framed complete replacement including
   special metadata and exact stored flags. */
bool
machine_roundtrips() {
  for (const Model& model : models()) {
    const auto source = interval(model);
    std::ostringstream output;
    source.ascii_dump(output);
    if (output.str().rfind("info ", 0) != 0 || output.str().back() != '\n' ||
        output.str().find(" lower ") == std::string::npos ||
        output.str().find(" upper ") == std::string::npos) {
      return false;
    }
    if (model.lo == -3 &&
        output.str().find(" lower 0 upper ") == std::string::npos) {
      return false;
    }
    if (model.hi == 3 &&
        output.str().find(" upper 0\n") == std::string::npos) {
      return false;
    }
    for (bool fresh : {false, true}) {
      Rational_Interval target;
      if (!fresh) {
        target.assign(19);
      }
      std::istringstream input(output.str() + output.str() + "tail");
      if (!target.ascii_load(input)) {
        return false;
      }
      std::ostringstream stored;
      target.ascii_dump(stored);
      if (stored.str() != output.str() || !matches(target, model)) {
        return false;
      }
      if (!target.ascii_load(input) || !matches(target, model)) {
        return false;
      }
      std::string tail;
      if (!(input >> tail) || tail != "tail") {
        return false;
      }
    }
    if (!matches(source, model)) {
      return false;
    }
  }
  using Native =
    Interval<int,
             Interval_Info_Bitset<unsigned, Rational_Interval_Info_Policy>>;
  Native universe(UNIVERSE);
  std::ostringstream dump;
  universe.ascii_dump(dump);
  if (dump.str().find(" lower 0 upper 0\n") == std::string::npos) {
    return false;
  }
  Native copy;
  std::istringstream input(dump.str());
  return copy.ascii_load(input) && copy.is_universe();
}

/*! @verifies PPL-SPEC-000728 Checks every staged lexical rejection followed
 * by complete valid replacement. */
bool
machine_rejection_and_replacement() {
  const auto source = interval({-1, 1, true, false, false});
  std::ostringstream good;
  source.ascii_dump(good);
  const std::string text = good.str();
  const auto lower = text.find(" lower "), upper = text.find(" upper ");
  const std::vector<std::string> bad{
    "",
    "wrong ",
    "info ! lower 0 upper 1",
    text.substr(0, lower),
    text.substr(0, lower) + " wrong 0 upper 1",
    text.substr(0, lower) + " lower ",
    text.substr(0, lower) + " lower word upper 1",
    text.substr(0, upper),
    text.substr(0, upper) + " wrong 1",
    text.substr(0, upper) + " upper ",
    text.substr(0, upper) + " upper word"};
  for (const auto& malformed : bad) {
    Rational_Interval value(19);
    std::istringstream input(malformed);
    if (value.ascii_load(input)) {
      return false;
    }
    input.clear();
    input.str(text + " tail");
    if (!value.ascii_load(input) ||
        !matches(value, {-1, 1, true, false, false})) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Reject output delivery during interval text checks.
  @verifies PPL-SPEC-000725
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000727
  @verifies PPL-SPEC-000728
*/
struct Failing_Output : std::streambuf {
  /*!
    \brief Reject output delivery during interval text checks.
    \return Failure/short-delivery result selected by this stream control.
    @verifies PPL-SPEC-000725
    @verifies PPL-SPEC-000726
    @verifies PPL-SPEC-000727
    @verifies PPL-SPEC-000728
  */
  std::streamsize
  xsputn(const char*, std::streamsize) override {
    return 0;
  }

  /*!
    \brief Reject output delivery during interval text checks.
    \return Failure/short-delivery result selected by this stream control.
    @verifies PPL-SPEC-000725
    @verifies PPL-SPEC-000726
    @verifies PPL-SPEC-000727
    @verifies PPL-SPEC-000728
  */
  int_type
  overflow(int_type) override {
    return traits_type::eof();
  }
};

/*! @verifies PPL-SPEC-000725
    @verifies PPL-SPEC-000726
    @verifies PPL-SPEC-000727
    @verifies PPL-SPEC-000728 Checks returned stream identity, returning
   delivery failure and exception-mask propagation. */
bool
stream_failures() {
  const auto value = interval({-1, 1, true, false, false});
  for (bool machine : {false, true}) {
    for (bool throwing : {false, true}) {
      Failing_Output buffer;
      std::ostream output(&buffer);
      if (throwing) {
        output.exceptions(std::ios::badbit | std::ios::failbit);
      }
      bool caught = false;
      try {
        if (machine) {
          value.ascii_dump(output);
        } else {
          output << value;
        }
      } catch (const std::ios_base::failure&) {
        caught = true;
      }
      if (caught != throwing || !output.fail() ||
          !matches(value, {-1, 1, true, false, false})) {
        return false;
      }
      auto target = value;
      std::istringstream input(machine ? "info " : "{1,2]");
      if (throwing) {
        input.exceptions(std::ios::badbit | std::ios::failbit);
      }
      caught = false;
      try {
        if (machine) {
          if (target.ascii_load(input)) {
            return false;
          }
        } else {
          input >> target;
        }
      } catch (const std::ios_base::failure&) {
        caught = true;
      }
      if (caught != throwing || !input.fail() ||
          (!machine && !matches(target, {-1, 1, true, false, false}))) {
        return false;
      }
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the intervaltextspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000724
  @verifies PPL-SPEC-000725
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000727
  @verifies PPL-SPEC-000728
*/
int
main() {
  const std::array<bool (*)(), 7> groups{
    {scalar_literals, readable_output, bracketed_input,
     native_metadata_outward_text, machine_roundtrips,
     machine_rejection_and_replacement, stream_failures}};
  for (unsigned n = 0; n < groups.size(); ++n) {
    if (!groups[n]()) {
      std::cerr << "interval text group " << n + 1 << " failed\n";
      return 1;
    }
  }
  std::cout << "PASS interval text contracts: " << groups.size()
            << " groups\n";
}

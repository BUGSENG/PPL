/* Box display, reloadable records and independently observed owned storage.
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
#include "boxallocationfixture.hh"
#include "Rational_Interval.hh"
#include "Rational_Box.hh"
#include <array>
#include <iostream>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <streambuf>
#include <string>
#include <vector>
using namespace Parma_Polyhedra_Library;
using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

/*!
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
  @verifies PPL-SPEC-000972
*/
using Native_Interval = Interval<int, Rational_Interval_Info>;
/*!
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
  @verifies PPL-SPEC-000972
*/
using Native_Box = Box<Native_Interval>;
/*!
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
  @verifies PPL-SPEC-000972
*/
using Core_Box = Box<Rational_Interval>;

/*!
  @verifies PPL-SPEC-000969
*/
struct Axis {
  int lo, hi;
  bool open_lo, open_hi;
};

/*!
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000971
*/
struct Product {
  std::vector<Axis> axes;
  bool forced_empty;
};

/*!
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
const std::array<Product, 8> products{
  {{{}, false},
   {{}, true},
   {{{-9, 9, false, false}}, false},
   {{{-2, 3, true, false}, {-9, 9, false, false}, {4, 4, false, false}},
    false},
   {{{-9, 0, false, true}, {1, 9, false, false}}, false},
   {{{-2, 3, false, true}, {0, 1, true, true}}, false},
   {{{0, 0, true, false}, {-2, 3, false, false}}, false},
   {{{-2, 3, false, false}, {0, 1, false, false}}, true}}};

/*!
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
bool
empty(const Product& p) {
  if (p.forced_empty) {
    return true;
  }
  for (const auto& a : p.axes) {
    if (a.lo == a.hi && (a.open_lo || a.open_hi)) {
      return true;
    }
  }
  return false;
}

/*!
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
bool
universe(const Product& p) {
  if (empty(p)) {
    return false;
  }
  for (const auto& a : p.axes) {
    if (a.lo != -9 || a.hi != 9) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
template <typename I>
I
axis(const Axis& a) {
  I result(UNIVERSE);
  if (a.lo != -9) {
    result.add_constraint(
      i_constraint(a.open_lo ? GREATER_THAN : GREATER_OR_EQUAL, a.lo));
  }
  if (a.hi != 9) {
    result.add_constraint(
      i_constraint(a.open_hi ? LESS_THAN : LESS_OR_EQUAL, a.hi));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
template <typename I>
Box<I>
box(const Product& p) {
  Box<I> result(p.axes.size(), p.forced_empty ? EMPTY : UNIVERSE);
  if (!p.forced_empty) {
    for (bool empty_axis : {false, true}) {
      for (std::size_t n = 0; n < p.axes.size(); ++n) {
        const auto& a = p.axes[n];
        if ((a.lo == a.hi && (a.open_lo || a.open_hi)) == empty_axis) {
          result.set_interval(Variable(n), axis<I>(a));
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
template <typename I>
bool
matches(const Box<I>& value, const Product& p) {
  if (!value.OK() || value.space_dimension() != p.axes.size() ||
      value.is_empty() != empty(p)) {
    return false;
  }
  if (empty(p)) {
    return true;
  }
  if (value.is_universe() != universe(p)) {
    return false;
  }
  for (std::size_t n = 0; n < p.axes.size(); ++n) {
    const auto& a = p.axes[n];
    const I& v = value.get_interval(Variable(n));
    if (v.lower_is_boundary_infinity() != (a.lo == -9) ||
        v.upper_is_boundary_infinity() != (a.hi == 9)) {
      return false;
    }
    if (a.lo != -9 && (v.lower() != a.lo || v.lower_is_open() != a.open_lo)) {
      return false;
    }
    if (a.hi != 9 && (v.upper() != a.hi || v.upper_is_open() != a.open_hi)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000969
*/
std::string
axis_display(const Axis& a) {
  if (a.lo == a.hi) {
    return std::to_string(a.lo);
  }
  return std::string(a.lo == -9 || a.open_lo ? "(" : "[") +
         (a.lo == -9 ? "-inf" : std::to_string(a.lo)) + ", " +
         (a.hi == 9 ? "+inf" : std::to_string(a.hi)) +
         (a.hi == 9 || a.open_hi ? ")" : "]");
}

/*!
  @verifies PPL-SPEC-000969
*/
std::string
display(const Product& p, bool custom) {
  if (empty(p)) {
    return "false";
  }
  if (universe(p)) {
    return "true";
  }
  std::string result;
  for (std::size_t n = 0; n < p.axes.size(); ++n) {
    if (n) {
      result += ", ";
    }
    result += custom ? "coord_" + std::to_string(n)
                     : std::string(1, static_cast<char>('A' + n));
    result += " in " + axis_display(p.axes[n]);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000969
*/
struct Formatter_Guard {
  Variable::output_function_type* old = Variable::get_output_function();

  /*! \brief
    Restore the variable-output formatter saved before the formatting test.

    @verifies PPL-SPEC-000969
  */
  ~Formatter_Guard() {
    Variable::set_output_function(old);
  }
};

/*!
  @verifies PPL-SPEC-000969
*/
void
custom_formatter(std::ostream& s, Variable v) {
  s << "coord_" << v.id();
}

/*!
  @verifies PPL-SPEC-000969
*/
struct Format_Error {};

/*!
  @verifies PPL-SPEC-000969
*/
void
throw_formatter(std::ostream& s, Variable) {
  s << "prefix";
  throw Format_Error();
}

/*!
  @verifies PPL-SPEC-000969
*/
struct Cerr_Guard {
  std::streambuf* old;

  /*!
    @verifies PPL-SPEC-000969
  */
  explicit Cerr_Guard(std::streambuf* p) : old(std::cerr.rdbuf(p)) {
  }

  /*! \brief
    Restore the standard-error stream buffer saved before diagnostic
    capture.

    @verifies PPL-SPEC-000969
  */
  ~Cerr_Guard() {
    std::cerr.rdbuf(old);
  }
};

/*!
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
struct Stream_Error {};

/*!
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000970
*/
class Limited_Output : public std::streambuf {
  std::string text_;
  std::size_t remaining_;
  bool throwing_;

  /*! \brief
    Accept one output character subject to the fixture quota.

    Exhausted quota either rejects the character or throws, according to the
    configured failure mode. Successful output consumes one quota unit.

    \return
    The accepted character, a non-EOF value for EOF input, or EOF on
    configured refusal.

    \param c
    Character to append, or EOF for a request with no character.

    \exception Stream_Error
    Quota is exhausted and the fixture is configured to throw.

    @verifies PPL-SPEC-000969
    @verifies PPL-SPEC-000970
  */
  int_type
  overflow(int_type c) override {
    if (traits_type::eq_int_type(c, traits_type::eof())) {
      return traits_type::not_eof(c);
    }
    if (remaining_ == 0) {
      if (throwing_) {
        throw Stream_Error();
      }
      return traits_type::eof();
    }
    --remaining_;
    text_.push_back(traits_type::to_char_type(c));
    return c;
  }

  /*! \brief
    Write the prefix accepted by the single-character output callback.

    Use overflow() for each character so quota and injected failures agree
    with single-character output.

    \return
    The number of bytes accepted before completion or refusal.

    \param p
    Source bytes to write.

    \param n
    Requested number of bytes.

    @verifies PPL-SPEC-000969
    @verifies PPL-SPEC-000970
  */
  std::streamsize
  xsputn(const char* p, std::streamsize n) override {
    std::streamsize used = 0;
    while (used < n && !traits_type::eq_int_type(
                         overflow(traits_type::to_int_type(p[used])),
                         traits_type::eof())) {
      ++used;
    }
    return used;
  }

  /*! \brief
    Record a successful synchronization request.

    \return
    Zero, indicating success.

    @verifies PPL-SPEC-000969
    @verifies PPL-SPEC-000970
  */
  int
  sync() override {
    ++sync_calls;
    return 0;
  }

public:
  unsigned sync_calls = 0;

  /*!
    @verifies PPL-SPEC-000969
    @verifies PPL-SPEC-000970
  */
  Limited_Output(std::size_t limit, bool throwing)
    : remaining_(limit), throwing_(throwing) {
  }

  /*!
    @verifies PPL-SPEC-000969
    @verifies PPL-SPEC-000970
  */
  const std::string&
  text() const {
    return text_;
  }
};

/*!
  @verifies PPL-SPEC-000971
*/
class Throw_Input : public std::streambuf {
  /*! \brief
    Inject the formatting test input-delivery failure.

    \return
    No character is returned normally.

    \exception Stream_Error
    This input callback is invoked.

    @verifies PPL-SPEC-000971
  */
  int_type
  underflow() override {
    throw Stream_Error();
  }
};

/*! @verifies PPL-SPEC-000969 Checks literal Cartesian presentation,
 * coordinate order, active formatters and stderr delivery. */
bool
readable_presentation() {
  Formatter_Guard restore;
  for (bool custom : {false, true}) {
    Variable::set_output_function(custom ? custom_formatter
                                         : Variable::default_output_function);
    for (const Product& p : products) {
      const auto value = box<Rational_Interval>(p);
      std::ostringstream output;
      if (&(output << value) != &output ||
          output.str() != display(p, custom) || !matches(value, p)) {
        return false;
      }
      Limited_Output observed(4096, false);
      std::ostream unflushed(&observed);
      unflushed << value;
      if (observed.text() != display(p, custom) || observed.sync_calls != 0) {
        return false;
      }
      std::ostringstream diagnostic;
      {
        Cerr_Guard redirect(diagnostic.rdbuf());
        value.print();
      }
      if (diagnostic.str() != display(p, custom)) {
        return false;
      }
    }
  }
  const Product lazy{{{-2, 3, true, false}, {0, 0, true, false}}, false};
  Core_Box value(2);
  value.set_interval(Variable(0), axis<Rational_Interval>(lazy.axes[0]));
  value.set_interval(Variable(1), Rational_Interval(EMPTY));
  std::ostringstream output;
  output << value;
  if (output.str() != "false" || !matches(value, lazy)) {
    return false;
  }
  Variable::set_output_function(Variable::default_output_function);
  Core_Box fractions(2);
  Rational_Interval fractional;
  mpq_class lo(-1, 3), hi(2, 5), singleton(7, 9);
  fractional.build(i_constraint(GREATER_THAN, lo),
                   i_constraint(LESS_OR_EQUAL, hi));
  fractions.set_interval(Variable(0), fractional);
  fractions.set_interval(Variable(1), Rational_Interval(singleton));
  std::ostringstream rational;
  rational << fractions;
  if (rational.str() != "A in (-1/3, 2/5], B in 7/9") {
    return false;
  }
  Native_Box formatted(1);
  Native_Interval finite;
  finite.build(i_constraint(GREATER_OR_EQUAL, 10),
               i_constraint(LESS_OR_EQUAL, 15));
  formatted.set_interval(Variable(0), finite);
  std::ostringstream hexadecimal;
  hexadecimal << std::hex << std::showbase;
  const auto flags = hexadecimal.flags();
  hexadecimal << formatted;
  return hexadecimal.str() == "A in [0xa, 0xf]" &&
         hexadecimal.flags() == flags;
}

/*! @verifies PPL-SPEC-000969 Checks escaping formatter exceptions, partial
 * writes, stream masks and unchanged values. */
bool
presentation_failures() {
  Formatter_Guard restore;
  const Product p = products[3];
  const auto value = box<Rational_Interval>(p);
  Variable::set_output_function(throw_formatter);
  std::ostringstream output;
  bool caught = false;
  try {
    output << value;
  } catch (const Format_Error&) {
    caught = true;
  }
  if (!caught || output.str() != "prefix" || !matches(value, p)) {
    return false;
  }
  Variable::set_output_function(Variable::default_output_function);
  for (bool throwing : {false, true}) {
    for (bool exceptions : {false, true}) {
      Limited_Output buffer(7, throwing);
      std::ostream stream(&buffer);
      if (exceptions) {
        stream.exceptions(std::ios::badbit);
      }
      caught = false;
      try {
        stream << value;
      } catch (const Stream_Error&) {
        caught = throwing && exceptions;
      } catch (const std::ios_base::failure&) {
        caught = !throwing && exceptions;
      }
      if (caught != exceptions || !stream.bad() ||
          buffer.text() != display(p, false).substr(0, 7) ||
          !matches(value, p)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
template <typename I>
std::string
record(const Box<I>& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
*/
template <typename I>
bool
record_factors(const std::string& text, const Product& p,
               bool canonical_empty) {
  std::istringstream input(text);
  std::string eup, em, un, label;
  dimension_type count = 99;
  if (!(input >> eup >> em >> un >> label >> count) || label != "space_dim" ||
      count != p.axes.size()) {
    return false;
  }
  for (std::size_t n = 0; n < p.axes.size(); ++n) {
    I v;
    if (!v.ascii_load(input)) {
      return false;
    }
    if (canonical_empty) {
      if (!v.is_universe()) {
        return false;
      }
    } else if (!(v == axis<I>(p.axes[n]))) {
      return false;
    }
  }
  input >> std::ws;
  return input.eof();
}

/*! @verifies PPL-SPEC-000970
    @verifies PPL-SPEC-000971 Checks classified and lazy records, coordinate
   framing, independent producer records and concatenated replacement. */
bool
machine_roundtrips() {
  for (const Product& p : products) {
    for (bool classified : {false, true}) {
      auto source = box<Rational_Interval>(p);
      if (classified) {
        (void)source.is_empty();
      }
      const std::string text = record(source);
      if (!record_factors<Rational_Interval>(
            text, p, empty(p) && (p.forced_empty || classified))) {
        return false;
      }
      std::ostringstream diagnostic;
      {
        Cerr_Guard redirect(diagnostic.rdbuf());
        source.ascii_dump();
      }
      if (diagnostic.str() != text || !matches(source, p)) {
        return false;
      }
      for (unsigned prior : {0U, 1U, 5U}) {
        Core_Box target(prior, EMPTY);
        std::istringstream input(text + text + "tail");
        if (!target.ascii_load(input) || !matches(target, p) ||
            !target.ascii_load(input) || !matches(target, p)) {
          return false;
        }
        std::string suffix;
        if (!(input >> suffix) || suffix != "tail") {
          return false;
        }
      }
    }
  }
  const Product p = products[3];
  std::ostringstream independent;
  independent << "-EUP -EM -UN space_dim " << p.axes.size() << '\n';
  for (const auto& a : p.axes) {
    axis<Rational_Interval>(a).ascii_dump(independent);
  }
  Core_Box target(7, EMPTY);
  std::istringstream input(independent.str() + "suffix");
  if (!target.ascii_load(input) || !matches(target, p)) {
    return false;
  }
  std::string suffix;
  if (!(input >> suffix) || suffix != "suffix") {
    return false;
  }
  Core_Box rational(2);
  Rational_Interval fractional;
  mpq_class lo(-1, 3), hi(2, 5), singleton(7, 9);
  fractional.build(i_constraint(GREATER_THAN, lo),
                   i_constraint(LESS_OR_EQUAL, hi));
  rational.set_interval(Variable(0), fractional);
  rational.set_interval(Variable(1), Rational_Interval(singleton));
  const std::string text = record(rational);
  std::istringstream rational_input(text);
  if (!target.ascii_load(rational_input) || target.space_dimension() != 2) {
    return false;
  }
  const auto& a = target.get_interval(Variable(0));
  const auto& b = target.get_interval(Variable(1));
  return a.lower() == lo && a.upper() == hi && a.lower_is_open() &&
         !a.upper_is_open() && b.is_singleton() && b.lower() == singleton &&
         rational.get_interval(Variable(0)).lower() == lo;
}

/*! @verifies PPL-SPEC-000970
    @verifies PPL-SPEC-000971 Checks native inactive factors by serialized
   metadata without copying or inspecting their payloads. */
bool
native_inactive_records() {
  for (auto kind : {EMPTY, UNIVERSE}) {
    for (unsigned count : {0U, 1U, 4U}) {
      Native_Box source(count, kind);
      const std::string text = record(source);
      const Product model{std::vector<Axis>(count, {-9, 9, false, false}),
                          kind == EMPTY};
      if (!record_factors<Native_Interval>(text, model, true)) {
        return false;
      }
      std::size_t position = 0;
      for (unsigned n = 0; n < count; ++n) {
        position = text.find(" lower 0 upper 0\n", position);
        if (position == std::string::npos) {
          return false;
        }
        position += 17;
      }
      const std::string prefix =
        std::string("+EUP ") + (kind == EMPTY ? "+EM" : "-EM") +
        " -UN space_dim " + std::to_string(count) + "\n";
      if (text.rfind(prefix, 0) != 0) {
        return false;
      }
      std::istringstream input(text + "tail");
      Native_Box target(0);
      if (!target.ascii_load(input) || target.space_dimension() != count ||
          target.is_empty() != (kind == EMPTY) ||
          target.is_universe() != (kind == UNIVERSE)) {
        return false;
      }
      std::string tail;
      if (!(input >> tail) || tail != "tail") {
        return false;
      }
      if (source.space_dimension() != count ||
          source.is_empty() != (kind == EMPTY)) {
        return false;
      }
    }
  }
  const Product p = products[5];
  Native_Box finite(p.axes.size());
  for (std::size_t n = 0; n < p.axes.size(); ++n) {
    finite.set_interval(Variable(n), axis<Native_Interval>(p.axes[n]));
  }
  const std::string text = record(finite);
  Native_Box restored(0);
  std::istringstream input(text);
  return restored.ascii_load(input) && matches(restored, p) &&
         matches(finite, p);
}

/*! @verifies PPL-SPEC-000971 Checks every lexical record prefix and field
 * failure with valid reassignment before reuse. */
bool
machine_rejections_and_reuse() {
  const Core_Box source = box<Rational_Interval>(products[3]);
  const std::string good = record(source);
  const auto header_end = good.find('\n'),
             axis_end = good.find('\n', header_end + 1);
  std::vector<std::string> bad{"",
                               "wrong",
                               "+EUP",
                               "+EUP -EM",
                               "+EUP -EM -UN",
                               "+EUP -EM -UN wrong 1",
                               "+EUP -EM -UN space_dim",
                               "+EUP -EM -UN space_dim word",
                               "+EUP -EM -UN space_dim -0",
                               good.substr(0, header_end + 1),
                               good.substr(0, axis_end + 1),
                               good.substr(0, good.size() - 4)};
  for (const std::string& field :
       {std::string("EUP"), std::string("EM"), std::string("UN"),
        std::string("space_dim")}) {
    auto corrupt = good;
    corrupt.replace(corrupt.find(field), field.size(), "wrong");
    bad.push_back(corrupt);
  }
  {
    auto corrupt = good;
    corrupt[0] = '!';
    bad.push_back(corrupt);
  }
  for (std::size_t pos :
       {good.find("info "), good.find(" lower "), good.find(" upper ")}) {
    auto corrupt = good;
    corrupt.replace(pos + (good[pos] == ' ' ? 1 : 0), 1, "!");
    bad.push_back(corrupt);
  }
  for (const auto& text : bad) {
    Core_Box target(6);
    std::istringstream input(text);
    if (target.ascii_load(input)) {
      return false;
    }
    target = source;
    if (!matches(target, products[3])) {
      return false;
    }
    input.clear();
    input.str(good + "tail");
    if (!target.ascii_load(input) || !matches(target, products[3])) {
      return false;
    }
  }
  for (const auto& text : bad) {
    Core_Box target(1);
    std::istringstream input(text);
    input.exceptions(std::ios::failbit | std::ios::badbit);
    try {
      if (target.ascii_load(input)) {
        return false;
      }
    } catch (const std::ios_base::failure&) {
    }
    target = source;
    if (!matches(target, products[3])) {
      return false;
    }
  }
  for (bool exceptions : {false, true}) {
    Throw_Input ordinary_buffer;
    std::istream ordinary(&ordinary_buffer);
    if (exceptions) {
      ordinary.exceptions(std::ios::badbit);
    }
    bool expected_exception = false;
    std::string field;
    try {
      ordinary >> field;
    } catch (const Stream_Error&) {
      expected_exception = true;
    }
    Throw_Input buffer;
    std::istream input(&buffer);
    if (exceptions) {
      input.exceptions(std::ios::badbit);
    }
    Core_Box target(2);
    bool caught = false;
    try {
      if (target.ascii_load(input)) {
        return false;
      }
    } catch (const Stream_Error&) {
      caught = true;
    }
    if (caught != expected_exception ||
        input.rdstate() != ordinary.rdstate()) {
      return false;
    }
    target = source;
    if (!matches(target, products[3])) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000971 Checks escaped owned-sequence allocation failure
 * and complete valid replacement before reuse. */
bool
machine_allocation_failure() {
  if (Box_Allocation::live_bytes() != 0) {
    return false;
  }
  Native_Box source(2);
  source.set_interval(Variable(0), Native_Interval(3));
  source.set_interval(Variable(1), Native_Interval(5));
  const std::string text = record(source);
  {
    Native_Box target(0);
    std::istringstream input(text);
    Box_Allocation::Observe observe;
    Box_Allocation::fail_after = 0;
    bool caught = false;
    try {
      (void)target.ascii_load(input);
    } catch (const std::bad_alloc&) {
      caught = true;
    }
    Box_Allocation::fail_after = -1;
    if (!caught) {
      return false;
    }
    target = source;
    if (target.space_dimension() != 2 || target.is_empty() ||
        target.get_interval(Variable(0)).lower() != 3 ||
        target.get_interval(Variable(1)).upper() != 5) {
      return false;
    }
  }
  return Box_Allocation::live_bytes() == 0;
}

/*! @verifies PPL-SPEC-000970 Checks machine output failures and partial
 * delivery with ordinary exception masks. */
bool
machine_output_failures() {
  const auto source = box<Rational_Interval>(products[3]);
  (void)source.is_empty();
  const std::string text = record(source);
  for (bool throwing : {false, true}) {
    for (bool exceptions : {false, true}) {
      Limited_Output buffer(17, throwing);
      std::ostream output(&buffer);
      if (exceptions) {
        output.exceptions(std::ios::badbit);
      }
      bool caught = false;
      try {
        source.ascii_dump(output);
      } catch (const Stream_Error&) {
        caught = throwing && exceptions;
      } catch (const std::ios_base::failure&) {
        caught = !throwing && exceptions;
      }
      if (caught != exceptions || !output.bad() ||
          buffer.text() != text.substr(0, 17) ||
          !matches(source, products[3])) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000972 Checks exact slot bytes from observed
 * allocations, retained capacity, copies, exchanges and empty ownership. */
bool
native_memory_accounting() {
  if (Box_Allocation::live_bytes() != 0) {
    return false;
  }
  {
    Box_Allocation::Observe observe;
    Native_Box zero(0);
    if (zero.external_memory_in_bytes() != 0 ||
        zero.total_memory_in_bytes() != sizeof(zero)) {
      return false;
    }
    Native_Box first(9);
    for (unsigned n = 0; n < 9; ++n) {
      first.set_interval(Variable(n), Native_Interval(n + 1));
    }
    const auto allocated = Box_Allocation::live_bytes();
    if (first.external_memory_in_bytes() != allocated ||
        allocated < 9 * sizeof(Native_Interval) ||
        first.total_memory_in_bytes() != sizeof(first) + allocated) {
      return false;
    }
    first.remove_higher_space_dimensions(2);
    if (Box_Allocation::live_bytes() != allocated ||
        first.external_memory_in_bytes() != allocated ||
        first.space_dimension() != 2 ||
        first.get_interval(Variable(1)).lower() != 2) {
      return false;
    }
    Native_Box copy(first);
    const auto copied = Box_Allocation::live_bytes() - allocated;
    if (copy.external_memory_in_bytes() != copied ||
        copy.total_memory_in_bytes() != sizeof(copy) + copied) {
      return false;
    }
    first.m_swap(copy);
    if (first.external_memory_in_bytes() != copied ||
        copy.external_memory_in_bytes() != allocated) {
      return false;
    }
    Native_Box inactive(7, EMPTY);
    const auto inactive_bytes =
      Box_Allocation::live_bytes() - allocated - copied;
    if (inactive.external_memory_in_bytes() != inactive_bytes ||
        inactive.total_memory_in_bytes() !=
          sizeof(inactive) + inactive_bytes) {
      return false;
    }
    inactive.remove_higher_space_dimensions(0);
    if (inactive.external_memory_in_bytes() != inactive_bytes ||
        inactive.space_dimension() != 0) {
      return false;
    }
  }
  return !Box_Allocation::exhausted && Box_Allocation::live_bytes() == 0;
}

/*!
  @verifies PPL-SPEC-000972
*/
memory_size_type
rational_owned(const mpq_class& value) {
  return (mpq_numref(value.get_mpq_t())->_mp_alloc +
          mpq_denref(value.get_mpq_t())->_mp_alloc) *
         sizeof(mp_limb_t);
}

/*! @verifies PPL-SPEC-000972 Checks GMP-owned limb bytes in every live factor
 * independently of cached emptiness. */
bool
rational_memory_accounting() {
  mpz_class large = 1;
  large <<= 4096;
  large += 7;
  Rational_Interval factor;
  mpq_class lo(-large, 3), hi(large, 5);
  factor.build(i_constraint(GREATER_THAN, lo),
               i_constraint(LESS_OR_EQUAL, hi));
  const auto element_bytes =
    rational_owned(factor.lower()) + rational_owned(factor.upper());
  if (factor.external_memory_in_bytes() != element_bytes ||
      element_bytes == 0) {
    return false;
  }
  if (Box_Allocation::live_bytes() != 0) {
    return false;
  }
  {
    Box_Allocation::Observe observe;
    Core_Box value(3);
    for (unsigned n = 0; n < 3; ++n) {
      value.set_interval(Variable(n), factor);
    }
    const auto slots = Box_Allocation::live_bytes();
    memory_size_type limbs = 0;
    for (unsigned n = 0; n < 3; ++n) {
      const auto& a = value.get_interval(Variable(n));
      limbs += rational_owned(a.lower()) + rational_owned(a.upper());
    }
    if (value.external_memory_in_bytes() != slots + limbs ||
        value.total_memory_in_bytes() != sizeof(value) + slots + limbs) {
      return false;
    }
    value.set_interval(Variable(2), Rational_Interval(EMPTY));
    const auto before = value.external_memory_in_bytes();
    if (!value.is_empty() || value.external_memory_in_bytes() != before ||
        before < slots) {
      return false;
    }
    value.remove_higher_space_dimensions(0);
    if (value.external_memory_in_bytes() != slots ||
        Box_Allocation::live_bytes() != slots) {
      return false;
    }
  }
  return !Box_Allocation::exhausted && Box_Allocation::live_bytes() == 0;
}

/*! @verifies PPL-SPEC-000971 Checks contradictory status is propagated as a
    rejected box record and valid assignment restores a usable value. */
bool
contradictory_status_rejects_box_records() {
  const Core_Box source = box<Rational_Interval>(products[3]);
  std::ostringstream output;
  source.ascii_dump(output);
  const std::string record = output.str();
  const std::size_t payload = record.find("space_dim");
  if (payload == std::string::npos) {
    return false;
  }
  for (const Product& prior : products) {
    Core_Box receiver = box<Rational_Interval>(prior);
    std::istringstream input("+EUP +EM +UN " + record.substr(payload));
    std::ostringstream diagnostic;
    bool accepted;
    {
      struct Restore {
        std::streambuf* previous;

        ~Restore() {
          std::cerr.rdbuf(previous);
        }
      } restore{std::cerr.rdbuf(diagnostic.rdbuf())};

      accepted = receiver.ascii_load(input);
    }
    if (accepted) {
      return false;
    }
    receiver = source;
    if (!matches(receiver, products[3]) || !matches(source, products[3])) {
      return false;
    }
  }
  const Native_Box native_source = box<Native_Interval>(products[3]);
  std::ostringstream native_record;
  native_source.ascii_dump(native_record);
  Native_Box native_receiver(1, EMPTY);
  std::istringstream invalid("+EUP +EM +UN NEXT");
  std::ostringstream diagnostic;
  bool accepted;
  {
    struct Restore {
      std::streambuf* previous;

      ~Restore() {
        std::cerr.rdbuf(previous);
      }
    } restore{std::cerr.rdbuf(diagnostic.rdbuf())};

    accepted = native_receiver.ascii_load(invalid);
  }
  std::string next;
  if (accepted || !(invalid >> next) || next != "NEXT") {
    return false;
  }
  std::istringstream replacement(native_record.str());
  return native_receiver.ascii_load(replacement) &&
         matches(native_receiver, products[3]) &&
         matches(native_source, products[3]);
}

} // namespace

/*!
  \brief Run the boxtextspec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000969
  @verifies PPL-SPEC-000970
  @verifies PPL-SPEC-000971
  @verifies PPL-SPEC-000972
*/
int
main() {
  Formatter_Guard restore;
  Variable::set_output_function(Variable::default_output_function);
  const std::array<bool (*)(), 11> groups{
    {readable_presentation, presentation_failures, machine_roundtrips,
     native_inactive_records, machine_rejections_and_reuse,
     machine_output_failures, machine_allocation_failure,
     native_memory_accounting, rational_memory_accounting,
     []() {
       return Box_Allocation::live_bytes() == 0 && !Box_Allocation::enabled;
     },
     contradictory_status_rejects_box_records}};
  for (std::size_t n = 0; n < groups.size(); ++n) {
    if (!groups[n]()) {
      std::cerr << "box text/memory group " << n + 1 << " failed\n";
      return 1;
    }
  }
  std::cout << "PASS box text/memory contracts: " << groups.size()
            << " groups\n";
}

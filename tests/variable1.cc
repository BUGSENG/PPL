/* Test coordinate type and Variable contracts.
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
#include <array>
#include <charconv>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <streambuf>
#include <string>
#include <type_traits>
#include <utility>
#ifdef PPL_THREAD_SAFE
#include <atomic>
#include <thread>
#endif // defined(PPL_THREAD_SAFE)

namespace PPL = Parma_Polyhedra_Library;

namespace {

/*! \brief Checks the public coordinate type and reserved boundary.
  @verifies PPL-SPEC-000011 Checks unsigned size type identity and its
  sentinel.
*/
bool
coordinate_type_and_reserved_value() {
  static_assert(std::is_same<PPL::dimension_type, std::size_t>::value);
  static_assert(std::is_integral<PPL::dimension_type>::value);
  static_assert(std::is_unsigned<PPL::dimension_type>::value);
  const PPL::dimension_type sentinel =
    std::numeric_limits<PPL::dimension_type>::max();
  return PPL::not_a_dimension() == sentinel &&
         PPL::Variable::max_space_dimension() == sentinel - 1 &&
         PPL::dimension_type(0) < sentinel;
}

/*! \brief Checks admitted identifiers and both rejected boundary values.
  @verifies PPL-SPEC-000013 Checks identity, dimension and length-error
  rejection.
*/
bool
variable_bounds_and_dimensions() {
  const PPL::dimension_type limit = PPL::not_a_dimension() - 1;
  for (PPL::dimension_type id :
       {PPL::dimension_type(0), PPL::dimension_type(1),
        PPL::dimension_type(25), PPL::dimension_type(26),
        PPL::dimension_type(51), limit - 1}) {
    const PPL::Variable value(id);
    if (value.id() != id || value.space_dimension() != id + 1 ||
        !value.OK()) {
      return false;
    }
  }
  for (PPL::dimension_type id : {limit, PPL::not_a_dimension()}) {
    try {
      const PPL::Variable rejected(id);
      (void)rejected;
      return false;
    } catch (const std::length_error&) {
    }
  }
  const PPL::Variable valid_after_failure(7);
  return valid_after_failure.id() == 7 &&
         valid_after_failure.space_dimension() == 8;
}

/*! \brief Checks implicit value operations and independence of coordinates.
  @verifies PPL-SPEC-000012 Checks copies, moves, assignment references and
  self-use.
  @verifies PPL-SPEC-000013 Checks unchanged exact identities and dimensions.
*/
bool
variable_value_operations_preserve_coordinate_identity() {
  static_assert(std::is_trivially_copyable<PPL::Variable>::value);
  static_assert(std::is_nothrow_copy_constructible<PPL::Variable>::value);
  static_assert(std::is_nothrow_move_constructible<PPL::Variable>::value);
  static_assert(std::is_nothrow_copy_assignable<PPL::Variable>::value);
  static_assert(std::is_nothrow_move_assignable<PPL::Variable>::value);
  static_assert(std::is_nothrow_destructible<PPL::Variable>::value);
  for (PPL::dimension_type id :
       {PPL::dimension_type(0), PPL::dimension_type(26),
        PPL::Variable::max_space_dimension() - 1}) {
    PPL::Variable source(id);
    PPL::Variable copied(source);
    PPL::Variable moved(std::move(source));
    if (source.id() != id || copied.id() != id || moved.id() != id) {
      return false;
    }
    PPL::Variable target(3);
    if (&(target = source) != &target || target.id() != id ||
        source.id() != id) {
      return false;
    }
    PPL::Variable other(4);
    if (&(other = std::move(source)) != &other || other.id() != id ||
        source.id() != id) {
      return false;
    }
    PPL::Variable& alias = target;
    if (&(target = alias) != &target || target.id() != id ||
        &(target = std::move(alias)) != &target || target.id() != id) {
      return false;
    }
    PPL::Variable outer(9);
    if (&(outer = target = source) != &outer || outer.id() != id ||
        target.id() != id || source.id() != id) {
      return false;
    }
    target = PPL::Variable(8);
    if (target.id() != 8 || source.id() != id || copied.id() != id ||
        moved.id() != id || other.id() != id ||
        outer.space_dimension() != id + 1) {
      return false;
    }
  }
  return true;
}

/*! \brief Compares both ordering entry points with an independent index
  order.
  @verifies PPL-SPEC-000014 Checks equal, reversed, boundary and transitive
  cases.
*/
bool
variable_ordering_matches_identifier_order() {
  const std::array<PPL::dimension_type, 6> ids = {
    {0, 1, 25, 26, 26, PPL::Variable::max_space_dimension() - 1}};
  const PPL::Variable::Compare compare;
  for (PPL::dimension_type i : ids) {
    for (PPL::dimension_type j : ids) {
      const PPL::Variable first(i);
      const PPL::Variable second(j);
      if (PPL::less(first, second) != (i < j) ||
          compare(first, second) != (i < j) || first.id() != i ||
          second.id() != j) {
        return false;
      }
      for (PPL::dimension_type k : ids) {
        const PPL::Variable third(k);
        if (compare(first, second) && compare(second, third) &&
            !compare(first, third)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! \brief Checks both exchanges with distinct, equal and aliased operands.
  @verifies PPL-SPEC-000015 Checks exact exchange and self-exchange.
*/
bool
variable_swap_exchanges_only_the_two_values() {
  const std::array<PPL::dimension_type, 3> ids = {
    {0, 26, PPL::Variable::max_space_dimension() - 1}};
  for (PPL::dimension_type i : ids) {
    for (PPL::dimension_type j : ids) {
      PPL::Variable first(i);
      PPL::Variable second(j);
      const PPL::Variable unaffected(7);
      first.m_swap(second);
      if (first.id() != j || second.id() != i) {
        return false;
      }
      PPL::swap(first, second);
      if (first.id() != i || second.id() != j) {
        return false;
      }
      first.m_swap(first);
      PPL::swap(second, second);
      if (first.id() != i || second.id() != j || unaffected.id() != 7 ||
          first.space_dimension() != i + 1 ||
          second.space_dimension() != j + 1 || !first.OK() || !second.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! \brief Checks validity and exact memory accounting for coordinate values.
  @verifies PPL-SPEC-000016 Checks valid states and zero external storage.
*/
bool
variable_validity_and_memory_are_value_independent() {
  PPL::Variable::output_function_type* const formatter =
    PPL::Variable::get_output_function();
  for (PPL::dimension_type id :
       {PPL::dimension_type(0), PPL::dimension_type(26),
        PPL::Variable::max_space_dimension() - 1}) {
    PPL::Variable value(id);
    PPL::Variable copied(value);
    PPL::Variable assigned(3);
    assigned = value;
    copied.m_swap(assigned);
    for (const PPL::Variable* observed : {&value, &copied, &assigned}) {
      if (!observed->OK() || observed->id() != id ||
          observed->external_memory_in_bytes() != 0 ||
          observed->total_memory_in_bytes() != sizeof(PPL::Variable) ||
          PPL::Variable::get_output_function() != formatter) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000017
  @verifies PPL-SPEC-000018
*/
class Formatter_Guard {
  PPL::Variable::output_function_type* saved;

public:
  /*!
    @verifies PPL-SPEC-000017
    @verifies PPL-SPEC-000018
  */
  Formatter_Guard() : saved(PPL::Variable::get_output_function()) {
  }

  /*! \brief
    Restore the variable-output formatter saved before the formatting test.

    @verifies PPL-SPEC-000017
    @verifies PPL-SPEC-000018
  */
  ~Formatter_Guard() {
    PPL::Variable::set_output_function(saved);
  }

  /*!
    @verifies PPL-SPEC-000017
    @verifies PPL-SPEC-000018
  */
  Formatter_Guard(const Formatter_Guard&) = delete;
  /*!
    @verifies PPL-SPEC-000017
    @verifies PPL-SPEC-000018
  */
  Formatter_Guard&
  operator=(const Formatter_Guard&) = delete;
};

/*!
  @verifies PPL-SPEC-000017
  @verifies PPL-SPEC-000018
*/
unsigned formatter_calls;
/*!
  @verifies PPL-SPEC-000017
  @verifies PPL-SPEC-000018
*/
PPL::dimension_type formatted_identifier;
/*!
  @verifies PPL-SPEC-000017
  @verifies PPL-SPEC-000018
*/
std::ostream* formatted_stream;

/*!
  @verifies PPL-SPEC-000017
  @verifies PPL-SPEC-000018
*/
void
counting_formatter(std::ostream& output, const PPL::Variable value) {
  ++formatter_calls;
  formatted_identifier = value.id();
  formatted_stream = &output;
  output << "custom";
}

/*!
  @verifies PPL-SPEC-000017
  @verifies PPL-SPEC-000018
*/
void
indexed_formatter(std::ostream& output, const PPL::Variable value) {
  output << 'v' << value.id();
}

/*!
  @verifies PPL-SPEC-000017
  @verifies PPL-SPEC-000018
*/
void
changing_formatter(std::ostream& output, const PPL::Variable value) {
  indexed_formatter(output, value);
  PPL::Variable::set_output_function(counting_formatter);
}

/*!
  @verifies PPL-SPEC-000018
*/
struct Formatter_Failure {};

/*!
  @verifies PPL-SPEC-000018
*/
void
changing_throwing_formatter(std::ostream& output, const PPL::Variable value) {
  indexed_formatter(output, value);
  PPL::Variable::set_output_function(counting_formatter);
  output.fill('_');
  throw Formatter_Failure();
}

/*! \brief Checks pointer storage without dispatch, including null and
  restoration.
  @verifies PPL-SPEC-000017 Checks initial default, exact pointer storage and
  no call.
*/
bool
variable_formatter_pointer_round_trips_without_calls() {
  Formatter_Guard guard;
  if (PPL::Variable::get_output_function() !=
      PPL::Variable::default_output_function) {
    return false;
  }
  formatter_calls = 0;
  const PPL::Variable value(9);
  for (PPL::Variable::output_function_type* formatter :
       {counting_formatter, indexed_formatter, changing_formatter}) {
    PPL::Variable::set_output_function(formatter);
    if (PPL::Variable::get_output_function() != formatter ||
        formatter_calls != 0 || value.id() != 9) {
      return false;
    }
  }
  PPL::Variable::set_output_function(nullptr);
  if (PPL::Variable::get_output_function() != nullptr ||
      formatter_calls != 0) {
    return false;
  }
  PPL::Variable::set_output_function(PPL::Variable::default_output_function);
  return PPL::Variable::get_output_function() ==
         PPL::Variable::default_output_function;
}

/*!
  @verifies PPL-SPEC-000018
*/
class Counting_Buffer : public std::stringbuf {
public:
  unsigned flushes = 0;

protected:
  /*! \brief
    Record a successful synchronization request.

    \return
    Zero, indicating success.

    @verifies PPL-SPEC-000018
  */
  int
  sync() override {
    ++flushes;
    return 0;
  }
};

/*!
  @verifies PPL-SPEC-000018
*/
std::string
independent_name(PPL::dimension_type id) {
  const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  std::string result(1, letters[id % 26]);
  if (id >= 26) {
    std::array<char, std::numeric_limits<PPL::dimension_type>::digits10 + 2>
      digits;
    const auto converted =
      std::to_chars(digits.data(), digits.data() + digits.size(), id / 26);
    if (converted.ec != std::errc()) {
      throw std::runtime_error("coordinate name conversion failed");
    }
    result.append(digits.data(), converted.ptr);
  }
  return result;
}

/*! \brief Checks all letters and suffix transitions with independent
  conversion.
  @verifies PPL-SPEC-000018 Checks default names, no flush and direct-call
  independence.
*/
bool
variable_default_names_follow_alphabet_and_quotient() {
  Formatter_Guard guard;
  PPL::Variable::set_output_function(counting_formatter);
  formatter_calls = 0;
  for (PPL::dimension_type id = 0; id != 26 * 28; ++id) {
    const PPL::Variable value(id);
    Counting_Buffer buffer;
    std::ostream output(&buffer);
    PPL::Variable::default_output_function(output, value);
    if (!output.good() || buffer.str() != independent_name(id) ||
        buffer.flushes != 0 || value.id() != id || formatter_calls != 0 ||
        PPL::Variable::get_output_function() != counting_formatter) {
      return false;
    }
  }
  const PPL::dimension_type largest =
    PPL::Variable::max_space_dimension() - 1;
  const PPL::Variable value(largest);
  std::ostringstream output;
  PPL::Variable::default_output_function(output, value);
  return output.str() == independent_name(largest) && value.id() == largest;
}

/*!
  @verifies PPL-SPEC-000018
*/
class Grouped_Numbers : public std::numpunct<char> {
protected:
  /*! \brief
    Select the test locale thousands separator.

    \return
    The underscore character '_'.

    @verifies PPL-SPEC-000018
  */
  char
  do_thousands_sep() const override {
    return '_';
  }

  /*! \brief
    Select groups of three digits for the test locale.

    \return
    A grouping string containing the single byte 3, not the printable digit.

    @verifies PPL-SPEC-000018
  */
  std::string
  do_grouping() const override {
    return "\3";
  }
};

/*! \brief Checks character and numeric insertion formatting and locale.
  @verifies PPL-SPEC-000018 Checks width consumption, fill, alignment, base
  and locale.
*/
bool
variable_default_output_honors_stream_format_and_locale() {
  const PPL::Variable value(26 * 26 + 1);
  std::ostringstream right;
  right << std::right << std::hex << std::showbase << std::setfill('_')
        << std::setw(4);
  PPL::Variable::default_output_function(right, value);
  if (right.str() != "___B0x1a" || right.width() != 0 ||
      right.fill() != '_' ||
      (right.flags() & std::ios_base::basefield) != std::ios_base::hex) {
    return false;
  }
  std::ostringstream left;
  left << std::left << std::setfill('.') << std::setw(4);
  PPL::Variable::default_output_function(left, PPL::Variable(25));
  if (left.str() != "Z..." || left.width() != 0 || left.fill() != '.') {
    return false;
  }
  std::ostringstream grouped;
  grouped.imbue(std::locale(std::locale::classic(), new Grouped_Numbers));
  PPL::Variable::default_output_function(grouped,
                                         PPL::Variable(26 * 1234 + 3));
  return grouped.str() == "D1_234";
}

/*! \brief Checks one dispatch per insertion, its arguments and callback
  changes.
  @verifies PPL-SPEC-000017 Checks active-pointer changes between calls.
  @verifies PPL-SPEC-000018 Checks callback arguments, count and returned
  stream identity.
*/
bool
variable_insertion_dispatches_once_and_keeps_callback_changes() {
  Formatter_Guard guard;
  formatter_calls = 0;
  formatted_identifier = PPL::not_a_dimension();
  formatted_stream = nullptr;
  PPL::Variable::set_output_function(counting_formatter);
  const PPL::Variable value(26);
  std::ostringstream first;
  if (&PPL::IO_Operators::operator<<(first, value) != &first ||
      first.str() != "custom" || formatter_calls != 1 ||
      formatted_identifier != 26 || formatted_stream != &first ||
      value.id() != 26) {
    return false;
  }
  PPL::Variable::set_output_function(changing_formatter);
  std::ostringstream changed;
  if (&PPL::IO_Operators::operator<<(changed, value) != &changed ||
      changed.str() != "v26" ||
      PPL::Variable::get_output_function() != counting_formatter) {
    return false;
  }
  PPL::IO_Operators::operator<<(changed, PPL::Variable(7));
  return changed.str() == "v26custom" && formatter_calls == 2 &&
         formatted_identifier == 7 && formatted_stream == &changed &&
         value.id() == 26;
}

/*!
  @verifies PPL-SPEC-000018
*/
class Rejecting_Buffer : public std::streambuf {};

/*! \brief Checks stream and callback failures with retained partial effects.
  @verifies PPL-SPEC-000018 Checks silent/throwing failures, dispatch and
  state preservation.
*/
bool
variable_output_failures_preserve_identity_and_callback_effects() {
  Formatter_Guard guard;
  const PPL::Variable value(26);
  PPL::Variable::set_output_function(PPL::Variable::default_output_function);
  Rejecting_Buffer buffer;
  std::ostream silent(&buffer);
  if (&PPL::IO_Operators::operator<<(silent, value) != &silent ||
      !silent.bad() || value.id() != 26) {
    return false;
  }
  std::ostream throwing(&buffer);
  throwing.exceptions(std::ios_base::badbit | std::ios_base::failbit);
  try {
    PPL::IO_Operators::operator<<(throwing, value);
    return false;
  } catch (const std::ios_base::failure&) {
  }
  if (!throwing.bad() || value.id() != 26) {
    return false;
  }
  formatter_calls = 0;
  PPL::Variable::set_output_function(counting_formatter);
  std::ostringstream prefailed;
  prefailed.setstate(std::ios_base::failbit);
  if (&PPL::IO_Operators::operator<<(prefailed, value) != &prefailed ||
      !prefailed.fail() || !prefailed.str().empty() || formatter_calls != 1 ||
      formatted_identifier != 26 || formatted_stream != &prefailed) {
    return false;
  }
  PPL::Variable::set_output_function(changing_throwing_formatter);
  std::ostringstream partial;
  try {
    PPL::IO_Operators::operator<<(partial, value);
    return false;
  } catch (const Formatter_Failure&) {
  }
  if (partial.str() != "v26" || partial.fill() != '_' ||
      PPL::Variable::get_output_function() != counting_formatter ||
      value.id() != 26) {
    return false;
  }
  PPL::IO_Operators::operator<<(partial, value);
  return partial.str() == "v26custom" && formatter_calls == 2 && value.OK();
}

#ifdef PPL_THREAD_SAFE
/*! \brief Checks isolated formatter state on initialized concurrent workers.
  @verifies PPL-SPEC-000017 Checks default entry and independent pointers and
  streams.
  @verifies PPL-SPEC-000018 Checks concurrent output using each worker's
  formatter.
*/
bool
variable_formatters_are_thread_local() {
  Formatter_Guard parent_guard;
  PPL::Variable::set_output_function(changing_formatter);
  std::array<bool, 2> succeeded = {{false, false}};
  std::atomic<unsigned> ready{0};
  std::atomic<bool> release{false};
  const auto worker = [&](unsigned index) {
    bool announced = false;
    try {
      PPL::Thread_Init initialized;
      Formatter_Guard guard;
      bool ok = PPL::Variable::get_output_function() ==
                PPL::Variable::default_output_function;
      PPL::Variable::output_function_type* const formatter =
        index == 0 ? indexed_formatter
                   : PPL::Variable::default_output_function;
      PPL::Variable::set_output_function(formatter);
      ready.fetch_add(1, std::memory_order_release);
      announced = true;
      while (!release.load(std::memory_order_acquire)) {
        std::this_thread::yield();
      }
      const PPL::Variable value(26);
      for (unsigned repeat = 0; repeat != 64; ++repeat) {
        std::ostringstream output;
        PPL::IO_Operators::operator<<(output, value);
        ok = ok && output.str() == (index == 0 ? "v26" : "A1") &&
             PPL::Variable::get_output_function() == formatter;
      }
      succeeded[index] = ok;
    } catch (...) {
      if (!announced) {
        ready.fetch_add(1, std::memory_order_release);
      }
    }
  };
  std::thread first;
  std::thread second;
  bool parent_preserved = false;
  try {
    first = std::thread(worker, 0);
    second = std::thread(worker, 1);
    while (ready.load(std::memory_order_acquire) != 2) {
      std::this_thread::yield();
    }
    parent_preserved =
      PPL::Variable::get_output_function() == changing_formatter;
    release.store(true, std::memory_order_release);
    first.join();
    second.join();
  } catch (...) {
    release.store(true, std::memory_order_release);
    if (first.joinable()) {
      first.join();
    }
    if (second.joinable()) {
      second.join();
    }
    return false;
  }
  return parent_preserved && succeeded[0] && succeeded[1] &&
         PPL::Variable::get_output_function() == changing_formatter;
}
#endif // defined(PPL_THREAD_SAFE)

} // namespace

BEGIN_MAIN
DO_TEST(coordinate_type_and_reserved_value);
DO_TEST(variable_bounds_and_dimensions);
DO_TEST(variable_value_operations_preserve_coordinate_identity);
DO_TEST(variable_ordering_matches_identifier_order);
DO_TEST(variable_swap_exchanges_only_the_two_values);
DO_TEST(variable_validity_and_memory_are_value_independent);
DO_TEST(variable_formatter_pointer_round_trips_without_calls);
DO_TEST(variable_default_names_follow_alphabet_and_quotient);
DO_TEST(variable_default_output_honors_stream_format_and_locale);
DO_TEST(variable_insertion_dispatches_once_and_keeps_callback_changes);
DO_TEST(variable_output_failures_preserve_identity_and_callback_effects);
#ifdef PPL_THREAD_SAFE
DO_TEST(variable_formatters_are_thread_local);
#endif // defined(PPL_THREAD_SAFE)
END_MAIN

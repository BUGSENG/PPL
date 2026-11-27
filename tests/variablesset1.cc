/* Test Variables_Set coordinate and container contracts.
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
#include "throw_on_allocation.hh"
#include <array>
#include <iomanip>
#include <limits>
#include <optional>
#include <set>
#include <streambuf>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000021
  @verifies PPL-SPEC-000022
  @verifies PPL-SPEC-000023
  @verifies PPL-SPEC-000025
  @verifies PPL-SPEC-000028
*/
class Allocation_Failure {
public:
  /*!
    @verifies PPL-SPEC-000021
    @verifies PPL-SPEC-000022
    @verifies PPL-SPEC-000023
    @verifies PPL-SPEC-000025
    @verifies PPL-SPEC-000028
  */
  explicit Allocation_Failure(long allocation) {
    Test_Allocation::countdown = allocation;
  }

  /*! \brief
    Disable the allocation-failure countdown when the test scope ends.

    @verifies PPL-SPEC-000021
    @verifies PPL-SPEC-000022
    @verifies PPL-SPEC-000023
    @verifies PPL-SPEC-000025
    @verifies PPL-SPEC-000028
  */
  ~Allocation_Failure() {
    Test_Allocation::countdown = -1;
  }
};

/*!
  @verifies PPL-SPEC-000021
  @verifies PPL-SPEC-000022
  @verifies PPL-SPEC-000023
  @verifies PPL-SPEC-000024
  @verifies PPL-SPEC-000025
  @verifies PPL-SPEC-000026
  @verifies PPL-SPEC-000027
  @verifies PPL-SPEC-000028
  @verifies PPL-SPEC-000030
*/
bool
matches(const Variables_Set& set,
        const std::vector<dimension_type>& expected) {
  if (set.size() != expected.size()) {
    return false;
  }
  auto actual = set.begin();
  for (dimension_type index : expected) {
    if (actual == set.end() || *actual != index) {
      return false;
    }
    ++actual;
  }
  return actual == set.end();
}

/*! @verifies PPL-SPEC-000021 Checks the type's base and value representation.
    @verifies PPL-SPEC-000022 Checks empty, singleton and inclusive
   construction.
    @verifies PPL-SPEC-000024 Checks valid greatest-index construction.
    @verifies PPL-SPEC-000030 Checks the valid construction outcomes. */
bool
construction_is_empty_singleton_or_inclusive_range() {
  const dimension_type greatest = Variable::max_space_dimension() - 1;
  const Variables_Set empty;
  const Variables_Set zero(Variable(0));
  const Variables_Set high{Variable(greatest)};
  const Variables_Set equal(Variable(7), Variable(7));
  const Variables_Set interval(Variable(3), Variable(7));
  const Variables_Set reversed(Variable(7), Variable(3));
  const Variables_Set reversed_high(Variable(greatest), Variable(0));
  const std::set<dimension_type>& base = interval;
  return empty.OK() && zero.OK() && high.OK() && equal.OK() &&
         interval.OK() && reversed.OK() && reversed_high.OK() &&
         matches(empty, {}) && matches(zero, {0}) &&
         matches(high, {greatest}) &&
         high.space_dimension() == Variable::max_space_dimension() &&
         matches(equal, {7}) && matches(interval, {3, 4, 5, 6, 7}) &&
         matches(reversed, {}) && matches(reversed_high, {}) &&
         base.size() == 5;
}

/*! @verifies PPL-SPEC-000021 Checks independent copied and moved values. */
bool
copies_assignment_and_moves_retain_independent_values() {
  Variables_Set source;
  source.insert({0, 3, 17});
  Variables_Set copy(source);
  Variables_Set assigned(Variable(91));
  if (&(assigned = source) != &assigned) {
    return false;
  }
  source.erase(3);
  copy.insert(Variable(7));
  assigned.insert(Variable(9));
  if (!matches(source, {0, 17}) || !matches(copy, {0, 3, 7, 17}) ||
      !matches(assigned, {0, 3, 9, 17})) {
    return false;
  }
  const Variables_Set& alias = assigned;
  if (&(assigned = alias) != &assigned || !matches(assigned, {0, 3, 9, 17})) {
    return false;
  }
  Variables_Set moved(std::move(copy));
  copy.clear();
  copy.insert(Variable(23));
  Variables_Set move_assigned(Variable(99));
  move_assigned = std::move(assigned);
  assigned.clear();
  assigned.insert(Variable(25));
  return matches(moved, {0, 3, 7, 17}) && matches(copy, {23}) &&
         matches(move_assigned, {0, 3, 9, 17}) && matches(assigned, {25}) &&
         source.OK() && moved.OK() && move_assigned.OK();
}

/*! @verifies PPL-SPEC-000023 Checks Variable/raw overloads and duplicate
 * handling. */
bool
insertion_overloads_store_exact_unique_indices() {
  Variables_Set set;
  set.insert(Variable(3));
  set.insert(Variable(3));
  const auto first = set.insert(dimension_type(7));
  const auto duplicate = set.insert(dimension_type(7));
  if (!first.second || *first.first != 7 || duplicate.second ||
      duplicate.first != first.first) {
    return false;
  }
  set.insert(set.end(), dimension_type(17));
  const std::array<dimension_type, 4> indices = {{9, 0, 3, 9}};
  set.insert(indices.begin(), indices.end());
  set.insert({23, 9, 1});
  const auto emplaced = set.emplace(19);
  const auto hinted = set.emplace_hint(set.end(), 29);
  return emplaced.second && *emplaced.first == 19 && *hinted == 29 &&
         matches(set, {0, 1, 3, 7, 9, 17, 19, 23, 29}) && set.OK();
}

/*! @verifies PPL-SPEC-000023 Checks iteration, lookup, bounds and
 * invalidation. */
bool
ordered_queries_and_erasure_preserve_unrelated_elements() {
  Variables_Set set;
  set.insert({23, 0, 9, 3, 17});
  const auto retained = set.find(9);
  const dimension_type* retained_address = &*retained;
  set.insert(Variable(7));
  set.erase(dimension_type(3));
  if (set.find(9) != retained || &*retained != retained_address ||
      !matches(set, {0, 7, 9, 17, 23}) || set.count(9) != 1 ||
      set.count(8) != 0 || !set.contains(9) || set.contains(8)) {
    return false;
  }
  const std::array<dimension_type, 5> reverse = {{23, 17, 9, 7, 0}};
  auto actual = set.rbegin();
  for (dimension_type expected : reverse) {
    if (actual == set.rend() || *actual++ != expected) {
      return false;
    }
  }
  const Variables_Set& view = set;
  if (actual != set.rend() || *view.cbegin() != 0 || *view.crbegin() != 23 ||
      *view.lower_bound(8) != 9 || *view.upper_bound(9) != 17 ||
      view.lower_bound(99) != view.end()) {
    return false;
  }
  const auto equal = view.equal_range(9);
  if (equal.first != retained || *equal.second != 17) {
    return false;
  }
  const auto next = set.erase(set.begin());
  if (next != set.begin() || *next != 7 || *retained != 9) {
    return false;
  }
  set.erase(set.lower_bound(17), set.end());
  if (!matches(set, {7, 9}) || set.erase(dimension_type(99)) != 0) {
    return false;
  }
  set.clear();
  return set.empty() && set.begin() == set.end() && set.OK();
}

/*! @verifies PPL-SPEC-000023 Checks node transfer, raw rekeying and
 * comparison. */
bool
node_handles_merge_and_set_algorithms_preserve_values() {
  Variables_Set set;
  set.insert({0, 3, 17});
  auto node = set.extract(dimension_type(3));
  if (node.empty() || node.value() != 3 || !matches(set, {0, 17})) {
    return false;
  }
  node.value() = 9;
  const auto inserted = set.insert(std::move(node));
  if (!inserted.inserted || *inserted.position != 9 ||
      !inserted.node.empty()) {
    return false;
  }
  std::set<dimension_type> donor = {9, 23};
  set.merge(donor);
  Variables_Set expected;
  expected.insert({0, 9, 17, 23});
  if (!matches(set, {0, 9, 17, 23}) || donor != std::set<dimension_type>{9} ||
      set != expected) {
    return false;
  }
  Variables_Set lower(Variable(0));
  if (!(lower < expected)) {
    return false;
  }
  Variables_Set other;
  other.insert({9, 29});
  Variables_Set united;
  std::set_union(set.begin(), set.end(), other.begin(), other.end(),
                 std::inserter(united, united.end()));
  Variables_Set difference;
  std::set_difference(set.begin(), set.end(), other.begin(), other.end(),
                      std::inserter(difference, difference.end()));
  return matches(united, {0, 9, 17, 23, 29}) &&
         matches(difference, {0, 17, 23});
}

/*! @verifies PPL-SPEC-000024 Checks dimensions after sparse mutation and
 * clear. */
bool
enclosing_dimension_tracks_greatest_valid_index() {
  Variables_Set set;
  const dimension_type greatest = Variable::max_space_dimension() - 1;
  if (Variables_Set::max_space_dimension() !=
        Variable::max_space_dimension() ||
      set.space_dimension() != 0) {
    return false;
  }
  set.insert(Variable(0));
  if (set.space_dimension() != 1) {
    return false;
  }
  set.insert(Variable(23));
  if (set.space_dimension() != 24 || set.size() != 2) {
    return false;
  }
  set.insert(Variable(greatest));
  if (set.space_dimension() != Variables_Set::max_space_dimension()) {
    return false;
  }
  set.erase(greatest);
  if (!matches(set, {0, 23}) || set.space_dimension() != 24) {
    return false;
  }
  set.clear();
  return set.space_dimension() == 0;
}

/*! @verifies PPL-SPEC-000025 Checks value/iterator ownership and self-swap.
 */
bool
swap_transfers_nodes_without_allocating() {
  Variables_Set left;
  left.insert({0, 3, 17});
  Variables_Set right(Variable(9));
  const auto left_node = left.find(3);
  const auto right_node = right.find(9);
  const dimension_type* left_address = &*left_node;
  const dimension_type* right_address = &*right_node;
  {
    Allocation_Failure fail(0);
    left.swap(right);
  }
  if (!matches(left, {9}) || !matches(right, {0, 3, 17}) ||
      right.find(3) != left_node || left.find(9) != right_node ||
      &*right.find(3) != left_address || &*left.find(9) != right_address) {
    return false;
  }
  Variables_Set& alias = left;
  left.swap(alias);
  Variables_Set empty;
  right.swap(empty);
  return matches(left, {9}) && matches(right, {}) &&
         matches(empty, {0, 3, 17}) && left.space_dimension() == 10 &&
         right.space_dimension() == 0 && empty.space_dimension() == 18;
}

/*! @verifies PPL-SPEC-000029 Checks memory estimates through value histories.
 */
bool
memory_estimates_are_linear_and_track_stored_nodes() {
  Variables_Set set;
  if (set.external_memory_in_bytes() != 0 ||
      set.total_memory_in_bytes() != sizeof(set)) {
    return false;
  }
  set.insert(Variable(3));
  const memory_size_type one = set.external_memory_in_bytes();
  if (one < sizeof(dimension_type) + 3 * sizeof(void*) ||
      set.total_memory_in_bytes() != sizeof(set) + one) {
    return false;
  }
  set.insert(Variable(3));
  if (set.external_memory_in_bytes() != one) {
    return false;
  }
  set.insert({7, 9, 17});
  Variables_Set copy(set);
  if (set.external_memory_in_bytes() != 4 * one ||
      copy.external_memory_in_bytes() != 4 * one ||
      set.total_memory_in_bytes() != sizeof(set) + 4 * one) {
    return false;
  }
  set.erase(dimension_type(9));
  if (set.external_memory_in_bytes() != 3 * one) {
    return false;
  }
  Variables_Set other(Variable(99));
  set.swap(other);
  if (set.external_memory_in_bytes() != one ||
      other.external_memory_in_bytes() != 3 * one) {
    return false;
  }
  other.clear();
  return other.external_memory_in_bytes() == 0 &&
         other.total_memory_in_bytes() == sizeof(other) &&
         copy.external_memory_in_bytes() == 4 * one;
}

/*! @verifies PPL-SPEC-000021 Distinguishes raw storage from coordinate
   validity.
    @verifies PPL-SPEC-000023 Checks raw invalid-index insertion and erasure.
    @verifies PPL-SPEC-000030 Checks all valid/invalid index boundaries
   safely. */
bool
validity_checks_raw_indices_without_constructing_variables() {
  const dimension_type limit = Variable::max_space_dimension();
  Variables_Set valid;
  valid.insert({0, 3, limit - 1});
  if (!valid.OK() || !matches(valid, {0, 3, limit - 1})) {
    return false;
  }
  for (dimension_type invalid : {limit, not_a_dimension()}) {
    Variables_Set set(valid);
    set.insert(invalid);
    const std::vector<dimension_type> before(set.begin(), set.end());
    if (set.OK() || !matches(set, before)) {
      return false;
    }
    set.erase(invalid);
    if (!set.OK() || !matches(set, {0, 3, limit - 1})) {
      return false;
    }
    set.clear();
    set.insert(invalid);
    if (set.OK() || !matches(set, {invalid})) {
      return false;
    }
    set.clear();
    if (!set.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000026
*/
class Output_Function {
  Variable::output_function_type* saved;

public:
  /*!
    @verifies PPL-SPEC-000026
  */
  explicit Output_Function(Variable::output_function_type* formatter)
    : saved(Variable::get_output_function()) {
    Variable::set_output_function(formatter);
  }

  /*! \brief
    Restore the variable-output formatter saved before the formatting test.

    @verifies PPL-SPEC-000026
  */
  ~Output_Function() {
    Variable::set_output_function(saved);
  }
};

/*!
  @verifies PPL-SPEC-000026
  @verifies PPL-SPEC-000027
*/
void
indexed_formatter(std::ostream& stream, Variable variable) {
  stream << '[' << variable.id() << ']';
}

/* @verifies PPL-SPEC-000024
   @verifies PPL-SPEC-000026
   @verifies PPL-SPEC-000027
   @verifies PPL-SPEC-000028 */
struct Formatter_Error {};

/*!
  @verifies PPL-SPEC-000024
  @verifies PPL-SPEC-000026
  @verifies PPL-SPEC-000027
  @verifies PPL-SPEC-000028
*/
void
throwing_formatter(std::ostream&, Variable) {
  throw Formatter_Error();
}

/*!
  @verifies PPL-SPEC-000026
*/
class Counting_Buffer : public std::stringbuf {
public:
  unsigned flushes = 0;

  /*! \brief
    Count a synchronization request and delegate it to the string buffer.

    \return
    The status returned by std::stringbuf::sync().

    @verifies PPL-SPEC-000026
  */
  int
  sync() override {
    ++flushes;
    return std::stringbuf::sync();
  }
};

/* @verifies PPL-SPEC-000026
   @verifies PPL-SPEC-000027 */
class Redirect_Stream {
  std::ostream& stream;
  std::streambuf* saved;

public:
  /* @verifies PPL-SPEC-000026
     @verifies PPL-SPEC-000027 */
  Redirect_Stream(std::ostream& destination, std::streambuf* buffer)
    : stream(destination), saved(destination.rdbuf(buffer)) {
  }

  /* @verifies PPL-SPEC-000026
     @verifies PPL-SPEC-000027 */
  ~Redirect_Stream() {
    stream.rdbuf(saved);
  }
};

/*! @verifies PPL-SPEC-000026 Checks exact formatting and custom Variable
 * names. */
bool
diagnostic_output_orders_indices_and_honors_stream_formatting() {
  Output_Function formatter(&indexed_formatter);
  Variables_Set set;
  set.insert({23, 0, 3});
  Counting_Buffer buffer;
  std::ostream output(&buffer);
  if (&Parma_Polyhedra_Library::IO_Operators::operator<<(output, set) !=
        &output ||
      buffer.str() != "{ [0], [3], [23] }" || buffer.flushes != 0 ||
      !matches(set, {0, 3, 23})) {
    return false;
  }
  const Variables_Set empty;
  std::ostringstream padded;
  padded << std::setfill('_') << std::setw(4);
  Parma_Polyhedra_Library::IO_Operators::operator<<(padded, empty);
  return padded.str() == "___{ }" && padded.width() == 0;
}

/*! @verifies PPL-SPEC-000026 Checks print forwarding to std::cerr.
    @verifies PPL-SPEC-000027 Checks ascii_dump forwarding to std::cerr. */
bool
no_argument_output_members_forward_to_standard_error() {
  Output_Function formatter(&indexed_formatter);
  Variables_Set set;
  set.insert({0, 3, 17});
  Counting_Buffer buffer;
  {
    Redirect_Stream redirect(std::cerr, &buffer);
    set.print();
    set.ascii_dump();
  }
  return buffer.str() == "{ [0], [3], [17] }\nvariables( 3 )\n0 3 17 " &&
         matches(set, {0, 3, 17});
}

/* @verifies PPL-SPEC-000026
   @verifies PPL-SPEC-000027 */
class Failing_Buffer : public std::streambuf {
  std::size_t remaining;

protected:
  /* @verifies PPL-SPEC-000028 */
  int_type
  overflow(int_type character) override {
    if (traits_type::eq_int_type(character, traits_type::eof())) {
      return traits_type::not_eof(character);
    }
    if (remaining == 0) {
      return traits_type::eof();
    }
    --remaining;
    return character;
  }

public:
  /* @verifies PPL-SPEC-000026
     @verifies PPL-SPEC-000027 */
  explicit Failing_Buffer(std::size_t capacity) : remaining(capacity) {
  }
};

/*! @verifies PPL-SPEC-000026 Checks stream/formatter failures preserve the
   set.
    @verifies PPL-SPEC-000027 Checks dump failures preserve raw indices. */
bool
output_failures_leave_the_source_unchanged() {
  Variables_Set set;
  set.insert({0, 3, 17});
  {
    Output_Function formatter(&indexed_formatter);
    for (bool machine : {false, true}) {
      for (bool throwing : {false, true}) {
        Failing_Buffer buffer(2);
        std::ostream output(&buffer);
        if (throwing) {
          output.exceptions(std::ios::failbit | std::ios::badbit);
        }
        bool caught = false;
        try {
          if (machine) {
            set.ascii_dump(output);
          } else {
            Parma_Polyhedra_Library::IO_Operators::operator<<(output, set);
          }
        } catch (const std::ios_base::failure&) {
          caught = true;
        }
        if (caught != throwing || !output.fail() ||
            !matches(set, {0, 3, 17})) {
          return false;
        }
      }
    }
  }
  Output_Function formatter(&throwing_formatter);
  std::ostringstream output;
  try {
    Parma_Polyhedra_Library::IO_Operators::operator<<(output, set);
    return false;
  } catch (const Formatter_Error&) {
    return output.str() == "{ " && matches(set, {0, 3, 17});
  }
}

/*! @verifies PPL-SPEC-000027 Checks exact machine output without formatter
   use.
    @verifies PPL-SPEC-000028 Checks round-trip contents and payload framing.
    @verifies PPL-SPEC-000024 Checks the reloaded dimension at index
   boundaries. */
bool
literal_machine_output_and_round_trip_preserve_indices() {
  Output_Function formatter(&throwing_formatter);
  for (const std::vector<dimension_type>& indices :
       {std::vector<dimension_type>{},
        {0},
        {0, 3, 17},
        {Variable::max_space_dimension() - 1}}) {
    Variables_Set set;
    set.insert(indices.begin(), indices.end());
    std::ostringstream dumped;
    set.ascii_dump(dumped);
    std::ostringstream literal;
    literal << "\nvariables( " << indices.size() << " )\n";
    for (dimension_type index : indices) {
      literal << index << ' ';
    }
    if (dumped.str() != literal.str() || !matches(set, indices)) {
      return false;
    }
    Variables_Set loaded(Variable(99));
    std::istringstream input(dumped.str() + " FRAME");
    std::string sentinel;
    if (!loaded.ascii_load(input) || !matches(loaded, indices) ||
        !loaded.OK() || loaded.space_dimension() != set.space_dimension() ||
        !(input >> sentinel) || sentinel != "FRAME") {
      return false;
    }
  }
  Variables_Set empty;
  std::ostringstream empty_dump;
  empty.ascii_dump(empty_dump);
  Variables_Set sparse;
  sparse.insert({0, 3, 17});
  std::ostringstream sparse_dump;
  sparse.ascii_dump(sparse_dump);
  return empty_dump.str() == "\nvariables( 0 )\n" &&
         sparse_dump.str() == "\nvariables( 3 )\n0 3 17 ";
}

/*! @verifies PPL-SPEC-000028 Checks unsorted, duplicate and whitespace input.
 */
bool
machine_loading_collapses_duplicates_and_consumes_only_its_frame() {
  for (const std::string& whitespace :
       {std::string(" "), std::string("\n\t ")}) {
    Variables_Set loaded(Variable(99));
    const std::string frame = "variables(" + whitespace + "5" + whitespace +
                              ")" + whitespace + "17" + whitespace + "0" +
                              whitespace + "3" + whitespace + "17" +
                              whitespace + "3";
    std::istringstream input(frame + " FRAME");
    std::string sentinel;
    if (!loaded.ascii_load(input) || !matches(loaded, {0, 3, 17}) ||
        !loaded.OK() || !(input >> sentinel) || sentinel != "FRAME") {
      return false;
    }
  }
  Variables_Set loaded(Variable(99));
  std::istringstream empty("variables( 0 ) FRAME");
  std::string sentinel;
  return loaded.ascii_load(empty) && matches(loaded, {}) && loaded.OK() &&
         (empty >> sentinel) && sentinel == "FRAME";
}

/*! @verifies PPL-SPEC-000028 Checks each truncated frame's exact prefix
 * state. */
bool
truncated_machine_frames_retain_only_the_inserted_prefix() {
  const std::array<std::string, 6> tokens = {
    {"variables(", "3", ")", "0", "3", "17"}};
  std::string prefix;
  for (std::size_t count = 0; count != tokens.size(); ++count) {
    Variables_Set loaded(Variable(99));
    std::istringstream input(prefix);
    std::vector<dimension_type> expected;
    if (count > 3) {
      expected.push_back(0);
    }
    if (count > 4) {
      expected.push_back(3);
    }
    if (loaded.ascii_load(input) || !matches(loaded, expected) ||
        !loaded.OK()) {
      return false;
    }
    loaded.clear();
    std::istringstream good("variables( 1 ) 9");
    if (!loaded.ascii_load(good) || !matches(loaded, {9})) {
      return false;
    }
    prefix += tokens[count] + ' ';
  }
  return true;
}

/*! @verifies PPL-SPEC-000028 Checks malformed and overflowing fields' state.
 */
bool
malformed_machine_frames_clear_or_retain_the_exact_prefix() {
  const std::string overflow = std::to_string(not_a_dimension()) + '0';
  for (const std::string& frame :
       {std::string("wrong 3 ) 0 3 17"), std::string("variables( wrong ) 0"),
        std::string("variables( -0 )"),
        std::string("variables( 1 ] 0"), "variables( " + overflow + " ) 0"}) {
    Variables_Set loaded(Variable(99));
    std::istringstream input(frame);
    if (loaded.ascii_load(input) || !matches(loaded, {}) || !loaded.OK()) {
      return false;
    }
  }
  for (unsigned bad_position = 0; bad_position != 3; ++bad_position) {
    for (const std::string& bad : {std::string("invalid"), std::string("-0"),
                                  overflow}) {
      std::ostringstream frame;
      frame << "variables( 3 )";
      std::vector<dimension_type> expected;
      for (unsigned position = 0; position != 3; ++position) {
        if (position == bad_position) {
          frame << ' ' << bad;
        } else {
          frame << ' ' << position;
          if (position < bad_position) {
            expected.push_back(position);
          }
        }
      }
      Variables_Set loaded(Variable(99));
      std::istringstream input(frame.str());
      if (loaded.ascii_load(input) || !matches(loaded, expected) ||
          !loaded.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000028 Checks rejection of invalid coordinates.
    @verifies PPL-SPEC-000030 Checks explicitly inserted raw values.
    @verifies PPL-SPEC-000027 Checks raw invalid indices can be dumped. */
bool
loading_rejects_invalid_coordinate_indices() {
  for (dimension_type invalid :
       {Variable::max_space_dimension(), not_a_dimension()}) {
    std::ostringstream frame;
    frame << "variables( 2 ) 0 " << invalid;
    Variables_Set loaded(Variable(99));
    std::istringstream input(frame.str());
    if (loaded.ascii_load(input) || !matches(loaded, {0}) || !loaded.OK()) {
      return false;
    }
    loaded.insert(invalid);
    if (loaded.OK()) {
      return false;
    }
    std::ostringstream dumped;
    loaded.ascii_dump(dumped);
    std::ostringstream expected;
    expected << "\nvariables( 2 )\n0 " << invalid << ' ';
    if (dumped.str() != expected.str() || !matches(loaded, {0, invalid})) {
      return false;
    }
    loaded.clear();
    if (!loaded.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000028 Checks stream exceptions and later destination
 * reuse. */
bool
throwing_input_leaves_a_live_prefix_and_allows_reload() {
  Variables_Set loaded(Variable(99));
  std::istringstream input("variables( 3 ) 0 3 invalid");
  input.exceptions(std::ios::failbit | std::ios::badbit);
  bool caught = false;
  try {
    (void)loaded.ascii_load(input);
  } catch (const std::ios_base::failure&) {
    caught = true;
  }
  if (!caught || !matches(loaded, {0, 3}) || !loaded.OK()) {
    return false;
  }
  std::istringstream good("variables( 1 ) 17");
  return loaded.ascii_load(good) && matches(loaded, {17}) && loaded.OK();
}

/*! @verifies PPL-SPEC-000022 Checks cleanup and retry after construction
 * failure. */
bool
allocation_failures_during_construction_allow_retry() {
  for (bool interval : {false, true}) {
    unsigned failures = 0;
    bool success = false;
    for (long allocation = 0; allocation != 32; ++allocation) {
      std::optional<Variables_Set> result;
      bool caught = false;
      {
        Allocation_Failure fail(allocation);
        try {
          if (interval) {
            result.emplace(Variable(3), Variable(7));
          } else {
            result.emplace(Variable(3));
          }
        } catch (const std::bad_alloc&) {
          caught = true;
        }
      }
      if (!caught) {
        if (!result ||
            !matches(*result, interval
                                ? std::vector<dimension_type>{3, 4, 5, 6, 7}
                                : std::vector<dimension_type>{3})) {
          return false;
        }
        success = true;
        break;
      }
      ++failures;
      if (result) {
        return false;
      }
      if (interval) {
        result.emplace(Variable(3), Variable(7));
      } else {
        result.emplace(Variable(3));
      }
      if (!result->OK()) {
        return false;
      }
    }
    if (!success || failures == 0) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000023 Checks failed insertion preserves every old
 * index. */
bool
failed_single_insertion_preserves_the_whole_set_before_retry() {
  Variables_Set set;
  set.insert({0, 3, 17});
  bool caught = false;
  {
    Allocation_Failure fail(0);
    try {
      set.insert(Variable(512));
    } catch (const std::bad_alloc&) {
      caught = true;
    }
  }
  if (!caught || !matches(set, {0, 3, 17}) || !set.OK()) {
    return false;
  }
  set.insert(Variable(512));
  return matches(set, {0, 3, 17, 512}) && set.OK();
}

/*! @verifies PPL-SPEC-000021 Checks failed copies preserve the source and
 * cleanup. */
bool
allocation_failures_during_copy_preserve_the_source() {
  const Variables_Set source(Variable(3), Variable(7));
  for (bool assignment : {false, true}) {
    unsigned failures = 0;
    bool success = false;
    for (long allocation = 0; allocation != 32; ++allocation) {
      std::optional<Variables_Set> target;
      if (assignment) {
        target.emplace(Variable(99));
      }
      bool caught = false;
      {
        Allocation_Failure fail(allocation);
        try {
          if (assignment) {
            *target = source;
          } else {
            target.emplace(source);
          }
        } catch (const std::bad_alloc&) {
          caught = true;
        }
      }
      if (!matches(source, {3, 4, 5, 6, 7}) || !source.OK()) {
        return false;
      }
      if (!caught) {
        if (!target || !matches(*target, {3, 4, 5, 6, 7}) || !target->OK()) {
          return false;
        }
        success = true;
        break;
      }
      ++failures;
      if (assignment) {
        if (!target->OK()) {
          return false;
        }
        *target = source;
      } else {
        if (target) {
          return false;
        }
        target.emplace(source);
      }
      if (!matches(*target, {3, 4, 5, 6, 7}) || !target->OK()) {
        return false;
      }
    }
    if (!success || failures == 0) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000028 Checks allocation failures retain only inserted
 * input. */
bool
allocation_failures_during_loading_leave_a_reusable_prefix() {
  unsigned failures = 0;
  for (long allocation = 0; allocation != 32; ++allocation) {
    Variables_Set loaded(Variable(99));
    std::istringstream input("variables( 3 ) 0 3 17");
    bool caught = false;
    {
      Allocation_Failure fail(allocation);
      try {
        if (!loaded.ascii_load(input)) {
          return false;
        }
      } catch (const std::bad_alloc&) {
        caught = true;
      }
    }
    if (!caught) {
      return failures != 0 && matches(loaded, {0, 3, 17}) && loaded.OK();
    }
    ++failures;
    const std::vector<dimension_type> actual(loaded.begin(), loaded.end());
    const std::vector<dimension_type> complete = {0, 3, 17};
    if (actual.size() > complete.size() ||
        !std::equal(actual.begin(), actual.end(), complete.begin()) ||
        loaded.count(99) != 0 || !loaded.OK()) {
      return false;
    }
    loaded.clear();
    std::istringstream retry("variables( 1 ) 23");
    if (!loaded.ascii_load(retry) || !matches(loaded, {23}) || !loaded.OK()) {
      return false;
    }
  }
  return false;
}

} // namespace

BEGIN_MAIN
DO_TEST(construction_is_empty_singleton_or_inclusive_range);
DO_TEST(copies_assignment_and_moves_retain_independent_values);
DO_TEST(insertion_overloads_store_exact_unique_indices);
DO_TEST(ordered_queries_and_erasure_preserve_unrelated_elements);
DO_TEST(node_handles_merge_and_set_algorithms_preserve_values);
DO_TEST(enclosing_dimension_tracks_greatest_valid_index);
DO_TEST(swap_transfers_nodes_without_allocating);
DO_TEST(memory_estimates_are_linear_and_track_stored_nodes);
DO_TEST(validity_checks_raw_indices_without_constructing_variables);
DO_TEST(diagnostic_output_orders_indices_and_honors_stream_formatting);
DO_TEST(no_argument_output_members_forward_to_standard_error);
DO_TEST(output_failures_leave_the_source_unchanged);
DO_TEST(literal_machine_output_and_round_trip_preserve_indices);
DO_TEST(machine_loading_collapses_duplicates_and_consumes_only_its_frame);
DO_TEST(truncated_machine_frames_retain_only_the_inserted_prefix);
DO_TEST(malformed_machine_frames_clear_or_retain_the_exact_prefix);
DO_TEST(loading_rejects_invalid_coordinate_indices);
DO_TEST(throwing_input_leaves_a_live_prefix_and_allows_reload);
DO_TEST(allocation_failures_during_construction_allow_retry);
DO_TEST(failed_single_insertion_preserves_the_whole_set_before_retry);
DO_TEST(allocation_failures_during_copy_preserve_the_source);
DO_TEST(allocation_failures_during_loading_leave_a_reusable_prefix);
END_MAIN

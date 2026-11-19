/* Test rejection of incomplete public status prefixes with recognized flags.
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
#include <cstddef>
#include <initializer_list>
#include <sstream>
#include <string>

namespace {

// These negative cases end after a recognized signed status word. They do not
// claim that a complete dump with a currently unproduced flag can be
// restored. A failed receiver is only destroyed: it is never queried, copied
// or reused.

/* @verifies PPL-SPEC-000971
   @verifies PPL-SPEC-001262 */
template <std::size_t N>
bool
signed_positions(std::istringstream& input,
                 const std::array<const char*, N>& names,
                 std::array<std::size_t, N>& positions,
                 std::array<char, N>& signs) {
  for (std::size_t i = 0; i != N; ++i) {
    input >> std::ws;
    const std::streamoff position =
      static_cast<std::streamoff>(input.tellg());
    std::string word;
    if (position < 0 || !(input >> word) || word.size() < 2 ||
        (word[0] != '+' && word[0] != '-') || word.substr(1) != names[i]) {
      return false;
    }
    positions[i] = static_cast<std::size_t>(position);
    signs[i] = word[0];
  }
  return true;
}

/* @verifies PPL-SPEC-000971
   @verifies PPL-SPEC-001262 */
std::string
positive_prefix(const std::string& complete, std::size_t position,
                const char* word) {
  // Both the keyword and original negative sign are checked by the caller.
  std::string prefix =
    complete.substr(0, position + 1 + std::string(word).size());
  prefix[position] = '+';
  prefix += ' ';
  return prefix;
}

/* @verifies PPL-SPEC-000971
   @verifies PPL-SPEC-001262 */
template <typename Domain>
bool
reject_and_destroy(const std::string& prefix, dimension_type dimension) {
  Domain receiver(dimension, UNIVERSE);
  std::istringstream input(prefix);
  return !receiver.ascii_load(input);
}

/* @verifies PPL-SPEC-000971
   @verifies PPL-SPEC-001262 */
template <typename Domain>
bool
roundtrip(const std::string& complete, const Domain& expected) {
  Domain receiver(expected.space_dimension(), UNIVERSE);
  std::istringstream input(complete);
  return receiver.ascii_load(input) && receiver.OK() && receiver == expected;
}

/*!
  \brief Check box universe status requires the following dimension record.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000971
  @verifies PPL-SPEC-001262
*/
bool
box_universe_status_requires_the_following_dimension_record() {
  const std::array<const char*, 3> names = {{"EUP", "EM", "UN"}};
  for (dimension_type dimension : {dimension_type(0), dimension_type(2)}) {
    const Rational_Box source(dimension, UNIVERSE);
    const Rational_Box expected(dimension, UNIVERSE);
    std::ostringstream output;
    source.ascii_dump(output);
    const std::string complete = output.str();
    std::istringstream input(complete);
    std::array<std::size_t, 3> positions;
    std::array<char, 3> signs;
    std::string next;
    if (!signed_positions(input, names, positions, signs) ||
        signs != std::array<char, 3>{{'+', '-', '-'}} || !(input >> next) ||
        next != "space_dim" || !roundtrip(complete, expected)) {
      return false;
    }
    // The status invariant holds: the universe is nonempty, so EMPTY is
    // false. The outer loader must still reject EOF before its required
    // space_dim.
    if (!reject_and_destroy<Rational_Box>(
          positive_prefix(complete, positions[2], names[2]), dimension)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000971
   @verifies PPL-SPEC-001262 */
Linear_Expression
ambient(Linear_Expression expression) {
  expression.set_space_dimension(2);
  return expression;
}

/* @verifies PPL-SPEC-000971
   @verifies PPL-SPEC-001262 */
Grid
lattice_source() {
  const Variable A(0);
  Grid source(2);
  source.add_congruence((ambient(2 * A) %= 1) / 4);
  (void) source.minimized_congruences();
  (void) source.minimized_grid_generators();
  return source;
}

/* @verifies PPL-SPEC-000971
   @verifies PPL-SPEC-001262 */
Grid
lattice_expected() {
  // 2*A == 1 (mod 4) means A = 1/2 + 2*k; B is arbitrary.
  const Variable A(0), B(1);
  Grid_Generator_System generators(dimension_type(2));
  generators.insert(grid_point(ambient(A), 2));
  generators.insert(parameter(ambient(2 * A), 1));
  generators.insert(grid_line(ambient(B)));
  return Grid(generators);
}

/* @verifies PPL-SPEC-000971
   @verifies PPL-SPEC-001262 */
const std::array<const char*, 10> grid_names = {
  {"ZE", "EM", "CM", "GM", "CS", "GS", "CP", "GP", "SC", "SG"}};

/* @verifies PPL-SPEC-000971
   @verifies PPL-SPEC-001262 */
bool
prepare_grid_record(const Grid& source, const Grid& expected,
                    std::string& complete,
                    std::array<std::size_t, 10>& positions) {
  std::ostringstream output;
  source.ascii_dump(output);
  complete = output.str();
  std::istringstream input(complete);
  std::string word;
  dimension_type dimension;
  std::array<char, 10> signs;
  if (!(input >> word >> dimension) || word != "space_dim" ||
      dimension != 2 ||
      !signed_positions(input, grid_names, positions, signs) ||
      signs != std::array<char, 10>{{'-', '-', '+', '+', '+', '+', '-', '-',
                                     '-', '-'}} ||
      !(input >> word) || word != "con_sys") {
    return false;
  }
  return source.OK() && expected.OK() && source == expected &&
         roundtrip(complete, expected);
}

/*!
  \brief Check grid pending prefix requires the remaining status words.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000971
  @verifies PPL-SPEC-001262
*/
bool
grid_pending_prefix_requires_the_remaining_status_words() {
  const Grid source = lattice_source();
  const Grid expected = lattice_expected();
  std::string complete;
  std::array<std::size_t, 10> positions;
  if (!prepare_grid_record(source, expected, complete, positions)) {
    return false;
  }
  // +CP is followed by missing GP, and +GP by missing SC. Both return false
  // before the status invariant check or any system payload is loaded.
  for (std::size_t field : {std::size_t(6), std::size_t(7)}) {
    if (!reject_and_destroy<Grid>(
          positive_prefix(complete, positions[field], grid_names[field]),
          2)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check grid saturation prefix requires the remaining input.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000971
  @verifies PPL-SPEC-001262
*/
bool
grid_saturation_prefix_requires_the_remaining_input() {
  const Grid source = lattice_source();
  const Grid expected = lattice_expected();
  std::string complete;
  std::array<std::size_t, 10> positions;
  if (!prepare_grid_record(source, expected, complete, positions)) {
    return false;
  }
  // +SC lacks its required SG token. Final +SG has a coherent status (both
  // systems are current, with no pending flags), but lacks outer con_sys.
  for (std::size_t field : {std::size_t(8), std::size_t(9)}) {
    if (!reject_and_destroy<Grid>(
          positive_prefix(complete, positions[field], grid_names[field]),
          2)) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(box_universe_status_requires_the_following_dimension_record);
DO_TEST(grid_pending_prefix_requires_the_remaining_status_words);
DO_TEST(grid_saturation_prefix_requires_the_remaining_input);
END_MAIN

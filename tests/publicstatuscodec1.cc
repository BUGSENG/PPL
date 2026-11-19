/* Test rejection of malformed required status words through public codecs.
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
#include <utility>

namespace {

// Both public domain dump writers emit these ten signed words in this order.
// They are grammar tokens, not fabricated flag values or private Status
// objects.
/* @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001373 */
const std::array<const char*, 10> required_words = {
  {"ZE", "EM", "CM", "GM", "CS", "GS", "CP", "GP", "SC", "SG"}};

/* @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001373 */
Linear_Expression
ambient(Linear_Expression expression, dimension_type dimension) {
  expression.set_space_dimension(dimension);
  return expression;
}

/* @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001373 */
Generator
pnt(const Linear_Expression& expression) {
  return point(ambient(expression, 2));
}

/* @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001373 */
Generator
cp(const Linear_Expression& expression) {
  return closure_point(ambient(expression, 2));
}

/* @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001373 */
C_Polyhedron
closed_hull(std::initializer_list<std::pair<int, int>> vertices) {
  const Variable A(0), B(1);
  Generator_System generators;
  for (const auto& vertex : vertices) {
    generators.insert(pnt(vertex.first * A + vertex.second * B));
  }
  return C_Polyhedron(generators);
}

/* @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001373 */
template <typename Domain>
void
cache_both_systems(Domain& source) {
  (void) source.minimized_constraints();
  (void) source.minimized_generators();
}

// Parsing is limited to the complete valid public dump's fixed status prefix.
// No signed value is changed. The con_sys delimiter checks the token
// boundary.
/* @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001373 */
bool
status_positions(const std::string& text, dimension_type dimension,
                 std::array<std::size_t, 10>& positions) {
  std::istringstream input(text);
  std::string word;
  dimension_type encoded_dimension;
  if (!(input >> word >> encoded_dimension) || word != "space_dim" ||
      encoded_dimension != dimension) {
    return false;
  }
  for (std::size_t i = 0; i != required_words.size(); ++i) {
    input >> std::ws;
    const std::streamoff position =
      static_cast<std::streamoff>(input.tellg());
    if (position < 0 || !(input >> word) || word.size() != 3 ||
        (word[0] != '+' && word[0] != '-') ||
        word.substr(1) != required_words[i]) {
      return false;
    }
    positions[i] = static_cast<std::size_t>(position);
  }
  return (input >> word) && word == "con_sys";
}

/* @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001373 */
template <typename Domain>
bool
reject_and_destroy(const std::string& malformed) {
  Domain receiver(dimension_type(0));
  std::istringstream input(malformed);
  // Do not inspect the receiving domain after failure; only destruction
  // follows.
  return !receiver.ascii_load(input);
}

/* @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001373 */
template <typename Domain>
bool
check_record(Domain& source, const Domain& expected, const char* label) {
  const Domain saved(source);
  std::ostringstream output;
  source.ascii_dump(output);
  const std::string complete = output.str();
  std::array<std::size_t, 10> positions;
  if (!status_positions(complete, source.space_dimension(), positions)) {
    nout << label
         << ": valid writer did not supply the required status grammar\n";
    return false;
  }
  {
    Domain receiver(dimension_type(0));
    std::istringstream input(complete);
    if (!receiver.ascii_load(input) || !receiver.OK() ||
        receiver.space_dimension() != expected.space_dimension() ||
        receiver != expected) {
      nout << label << ": complete public dump failed semantic roundtrip\n";
      return false;
    }
  }
  unsigned rejected = 0;
  for (std::size_t i = 0; i != required_words.size(); ++i) {
    std::string renamed(complete);
    // Replace only the keyword spelling; retain its actual legal +/- sign.
    renamed.replace(positions[i] + 1, 2,
                    std::string("UNRECOGNIZED_") + required_words[i] +
                      "_FIELD");
    if (!reject_and_destroy<Domain>(renamed)) {
      nout << label << ": accepted invalid keyword " << required_words[i]
           << '\n';
      return false;
    }
    ++rejected;
    if (!reject_and_destroy<Domain>(complete.substr(0, positions[i]))) {
      nout << label << ": accepted missing keyword " << required_words[i]
           << '\n';
      return false;
    }
    ++rejected;
  }
  // Source/cache queries may normalize representations, but the geometry must
  // remain the original independently specified set. No byte-identity
  // promise.
  if (source != expected || saved != expected || !source.OK() ||
      !saved.OK()) {
    return false;
  }
  nout << label << ": " << rejected << " required-keyword rejections\n";
  return rejected == 20;
}

/* @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001373 */
template <typename Domain>
bool
scalar_and_empty_family(const char* label) {
  for (dimension_type dimension : {dimension_type(0), dimension_type(2)}) {
    for (bool empty : {false, true}) {
      Domain source(dimension, empty ? EMPTY : UNIVERSE);
      const Domain expected(dimension, empty ? EMPTY : UNIVERSE);
      if (!check_record(source, expected, label)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check closed polyhedron scalar top and bottom records reject bad
  status words.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001373
*/
bool
closed_polyhedron_scalar_top_and_bottom_records_reject_bad_status_words() {
  return scalar_and_empty_family<C_Polyhedron>("C scalar/degenerate");
}

/*!
  \brief Check closed polyhedron geometry and pending histories reject bad
  status words.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001373
*/
bool
closed_polyhedron_geometry_and_pending_histories_reject_bad_status_words() {
  const Variable A(0), B(1);
  {
    C_Polyhedron source(2);
    source.add_constraint(ambient(A, 2) >= -1);
    source.add_constraint(ambient(A, 2) <= 2);
    source.add_constraint(ambient(B, 2) >= 0);
    source.add_constraint(ambient(B, 2) <= 3);
    const C_Polyhedron expected =
      closed_hull({{-1, 0}, {2, 0}, {2, 3}, {-1, 3}});
    if (!check_record(source, expected, "C rectangle")) {
      return false;
    }
  }
  {
    C_Polyhedron source(2);
    source.add_constraint(ambient(A, 2) >= 0);
    source.add_constraint(ambient(B, 2) >= 0);
    source.add_constraint(ambient(A + B, 2) <= 2);
    cache_both_systems(source);
    const C_Polyhedron expected = closed_hull({{0, 0}, {2, 0}, {0, 2}});
    if (!check_record(source, expected, "C cached triangle")) {
      return false;
    }
  }
  {
    C_Polyhedron source(2);
    source.add_constraint(ambient(A, 2) >= -1);
    source.add_constraint(ambient(A, 2) <= 2);
    source.add_constraint(ambient(B, 2) >= 0);
    source.add_constraint(ambient(B, 2) <= 3);
    cache_both_systems(source);
    source.add_constraint(ambient(A + B, 2) <= 2);
    const C_Polyhedron expected = closed_hull({{-1, 0}, {2, 0}, {-1, 3}});
    if (!check_record(source, expected, "C constraint insertion")) {
      return false;
    }
  }
  C_Polyhedron source(2);
  source.add_constraint(ambient(A, 2) >= 0);
  source.add_constraint(ambient(B, 2) >= 0);
  source.add_constraint(ambient(A + B, 2) <= 2);
  cache_both_systems(source);
  source.add_generator(pnt(2 * A + 2 * B));
  const C_Polyhedron expected = closed_hull({{0, 0}, {2, 0}, {2, 2}, {0, 2}});
  return check_record(source, expected, "C generator insertion");
}

/*!
  \brief Check nnc polyhedron scalar top and bottom records reject bad status
  words.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001373
*/
bool
nnc_polyhedron_scalar_top_and_bottom_records_reject_bad_status_words() {
  return scalar_and_empty_family<NNC_Polyhedron>("NNC scalar/degenerate");
}

/*!
  \brief Check nnc polyhedron open faces and pending histories reject bad
  status words.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001373
*/
bool
nnc_polyhedron_open_faces_and_pending_histories_reject_bad_status_words() {
  const Variable A(0), B(1);
  {
    NNC_Polyhedron source(2);
    source.add_constraint(ambient(A, 2) > 0);
    source.add_constraint(ambient(A, 2) < 2);
    source.add_constraint(ambient(B, 2) > -1);
    source.add_constraint(ambient(B, 2) <= 1);
    Generator_System corners;
    corners.insert(pnt(A + B));
    corners.insert(cp(-B));
    corners.insert(cp(2 * A - B));
    corners.insert(cp(B));
    corners.insert(cp(2 * A + B));
    const NNC_Polyhedron expected(corners);
    if (!check_record(source, expected, "NNC half-open rectangle")) {
      return false;
    }
  }
  {
    NNC_Polyhedron source(2);
    source.add_constraint(ambient(A, 2) > 0);
    source.add_constraint(ambient(B, 2) > 0);
    source.add_constraint(ambient(A + B, 2) < 3);
    cache_both_systems(source);
    Generator_System corners;
    corners.insert(pnt(A + B));
    corners.insert(cp(0 * A));
    corners.insert(cp(3 * A));
    corners.insert(cp(3 * B));
    const NNC_Polyhedron expected(corners);
    if (!check_record(source, expected, "NNC cached open triangle")) {
      return false;
    }
  }
  {
    NNC_Polyhedron source(closed_hull({{0, 0}, {3, 0}, {3, 3}, {0, 3}}));
    cache_both_systems(source);
    source.add_constraint(ambient(A + B, 2) < 3);
    Generator_System corners;
    corners.insert(pnt(0 * A));
    corners.insert(cp(3 * A));
    corners.insert(cp(3 * B));
    const NNC_Polyhedron expected(corners);
    if (!check_record(source, expected, "NNC strict constraint insertion")) {
      return false;
    }
  }
  NNC_Polyhedron source(closed_hull({{0, 0}, {2, 0}, {2, 2}, {0, 2}}));
  cache_both_systems(source);
  source.add_generator(cp(4 * A));
  Generator_System corners;
  corners.insert(pnt(0 * A));
  corners.insert(pnt(2 * B));
  corners.insert(pnt(2 * A + 2 * B));
  corners.insert(cp(4 * A));
  const NNC_Polyhedron expected(corners);
  return check_record(source, expected, "NNC closure-point insertion");
}

/*!
  \brief Check grid scalar top and bottom records reject bad status words.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001373
*/
bool
grid_scalar_top_and_bottom_records_reject_bad_status_words() {
  return scalar_and_empty_family<Grid>("Grid scalar/degenerate");
}

/*!
  \brief Check grid affine and lattice cache histories reject bad status
  words.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001373
*/
bool
grid_affine_and_lattice_cache_histories_reject_bad_status_words() {
  const Variable A(0), B(1), C(2);
  {
    Grid source(3);
    source.add_constraint(ambient(3 * A - 6 * B, 3) == 1);
    Grid_Generator_System generators(dimension_type(3));
    generators.insert(grid_point(ambient(A, 3), 3));
    generators.insert(grid_line(ambient(2 * A + B, 3)));
    generators.insert(grid_line(ambient(C, 3)));
    const Grid expected(generators);
    if (!check_record(source, expected, "Grid affine plane")) {
      return false;
    }
  }
  {
    Grid source(3);
    source.add_congruence((ambient(2 * A, 3) %= 1) / 4);
    // The two rational cosets remain distinct with a smaller B period when
    // the coefficient type cannot hold the original conversion products.
    const int b_period = PPL_COEFFICIENT_BITS == 8 ? 1 : 3;
    source.add_congruence((ambient(3 * B, 3) %= -1) / (3 * b_period));
    (void) source.minimized_congruences();
    (void) source.minimized_grid_generators();
    Grid_Generator_System generators(dimension_type(3));
    generators.insert(grid_point(ambient(3 * A - 2 * B, 3), 6));
    generators.insert(parameter(ambient(2 * A, 3), 1));
    generators.insert(parameter(ambient(b_period * B, 3), 1));
    generators.insert(grid_line(ambient(C, 3)));
    const Grid expected(generators);
    if (!check_record(source, expected, "Grid cached rational cosets")) {
      return false;
    }
  }
  {
    Grid_Generator_System initial(dimension_type(2));
    initial.insert(grid_point(ambient(0 * A, 2)));
    initial.insert(parameter(ambient(2 * A, 2), 1));
    initial.insert(grid_line(ambient(B, 2)));
    Grid source(initial);
    (void) source.minimized_congruences();
    (void) source.minimized_grid_generators();
    source.add_congruence((ambient(A, 2) %= 0) / 4);
    Grid_Generator_System generators(dimension_type(2));
    generators.insert(grid_point(ambient(0 * A, 2)));
    generators.insert(parameter(ambient(4 * A, 2), 1));
    generators.insert(grid_line(ambient(B, 2)));
    const Grid expected(generators);
    if (!check_record(source, expected, "Grid congruence insertion")) {
      return false;
    }
  }
  Grid source(2);
  source.add_congruence((ambient(A, 2) %= 0) / 4);
  source.add_constraint(ambient(2 * B, 2) == 1);
  (void) source.minimized_congruences();
  (void) source.minimized_grid_generators();
  source.add_grid_generator(parameter(ambient(2 * A, 2), 1));
  Grid_Generator_System generators(dimension_type(2));
  generators.insert(grid_point(ambient(B, 2), 2));
  generators.insert(parameter(ambient(2 * A, 2), 1));
  const Grid expected(generators);
  return check_record(source, expected, "Grid parameter insertion");
}

} // namespace

BEGIN_MAIN
DO_TEST(
  closed_polyhedron_scalar_top_and_bottom_records_reject_bad_status_words);
DO_TEST(
  closed_polyhedron_geometry_and_pending_histories_reject_bad_status_words);
DO_TEST(nnc_polyhedron_scalar_top_and_bottom_records_reject_bad_status_words);
DO_TEST(
  nnc_polyhedron_open_faces_and_pending_histories_reject_bad_status_words);
DO_TEST(grid_scalar_top_and_bottom_records_reject_bad_status_words);
DO_TEST(grid_affine_and_lattice_cache_histories_reject_bad_status_words);
END_MAIN

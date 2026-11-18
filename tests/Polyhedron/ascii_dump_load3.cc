/* Test Polyhedron::ascii_dump() and Polyhedron::ascii_load().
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
#include <vector>
#include <array>
#include <algorithm>
#include <cctype>
#include <sstream>

#include "files.hh"
#include <string>
#include <fstream>

using std::string;
using std::fstream;
using std::ios_base;

namespace {

/*!
 * @verifies PPL-SPEC-001373
 */
bool
load_cached_equality_and_halfspace() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A == 2);
  ph.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_corrupted_constraint_relation() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A == 2);
  ph.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "=");
  f.seekp(0, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_corrupted_enlarged_constraint_row() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(A == 2);
  ph1.add_constraint(B >= 0);

  Constraint_System cs = ph1.constraints();

  C_Polyhedron ph(6);
  ph.add_constraints(cs);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "=");
  f.seekp(-6, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_corrupted_topology_token() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "NECESSARILY_CLOSED");
  f.seekp(-2, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_corrupted_matrix_dimensions() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "x");
  f.seekp(1, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_corrupted_sortedness_token() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "(not_sorted)");
  f.seekp(-2, ios_base::cur);
  f << "A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_nonnumeric_constraint_saturation_dimensions() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  ph.generators();

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "sat_c");
  do
    f >> str;
  while (str != "x");
  f.seekp(0, ios_base::cur);
  f << " A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_truncated_constraint_saturation_header() {
  const char* my_file = "ascii_dump_load3.dat";
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  ph.generators();

  fstream f;
  open(f, my_file, ios_base::out);
  ph.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in | ios_base::out);
  string str;
  do
    f >> str;
  while (str != "sat_c");
  f.seekp(8, ios_base::cur);
  f << " A";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_truncated_constraint_row() {
  const char* my_file = "ascii_dump_load3.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  -CM -GM  +CS -GS  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "topology NECESSARILY_CLOSED\n"
    << "3 x 3 (not_sorted)\n"
    << "1 0 0";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_truncated_generator_row() {
  const char* my_file = "ascii_dump_load3.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  -CM -GM  +CS -GS  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "topology NECESSARILY_CLOSED\n"
    << "3 x 3 (not_sorted)\n"
    << "1 0 0   >=\n"
    << "0 1 0   >=\n"
    << "0 0 1   >=\n\n"
    << "gen_sys (not_up-to-date)\n"
    << "topology NECESSARILY_CLOSED\n"
    <<" 3 x 3 (not_sorted)\n"
    << "1 0 0";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_truncated_constraint_matrix_dimensions() {
  const char* my_file = "ascii_dump_load3.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  -CM -GM  +CS -GS  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "topology NECESSARILY_CLOSED\n"
    << "3";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_missing_topology_value() {
  const char* my_file = "ascii_dump_load3.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 2\n"
    << "-ZE -EM  -CM -GM  +CS -GS  -SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "topology";
  close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
reject_truncated_nnc_saturation_matrix() {
  const char* my_file = "ascii_dump_load3.dat";
  fstream f;
  open(f, my_file, ios_base::out);
  f << "space_dim 3\n"
    << "-ZE -EM  +CM +GM  +CS +GS  +SC -SG\n"
    << "con_sys (up-to-date)\n"
    << "topology NOT_NECESSARILY_CLOSED\n"
    << "4 x 5 (sorted)\n"
    << "1 0 0 0 -1   >\n"
    << "0 0 0 0 1   >=\n"
    << "0 0 1 0 0   >=\n"
    << "-2 1 -1 0 0   >=\n"
    << "\n"
    << "gen_sys (up-to-date)\n"
    << "topology NOT_NECESSARILY_CLOSED\n"
    << "5 x 5 (sorted)\n"
    << "0 0 0 1 0   L\n"
    << "0 1 0 0 0   R\n"
    << "0 1 1 0 0   R\n"
    << "1 2 0 0 0   C\n"
    << "1 2 0 0 1   P\n"
    << "\n"
    << "sat_c\n"
    << "5";
    close(f);

  open(f, my_file, ios_base::in);
  C_Polyhedron ph2;
  bool ok = !ph2.ascii_load(f);
  close(f);

  return ok;
}


/*!
  @verifies PPL-SPEC-001373
*/
template <typename Poly>
std::string
current_polyhedron_codec_text(const Poly& polyhedron) {
  std::ostringstream output;
  polyhedron.ascii_dump(output);
  return output.str();
}

/*!
  @verifies PPL-SPEC-001373
*/
C_Polyhedron
current_polyhedron_codec_source() {
  const Variable A(0), B(1);
  C_Polyhedron source(2);
  source.add_constraint(A >= 0);
  source.add_constraint(B >= 0);
  source.add_constraint(A+B <= 3);
  source.minimized_constraints();
  source.minimized_generators();
  return source;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
polyhedron_rejects_codec_fragment(const std::string& text) {
  C_Polyhedron destination;
  std::istringstream input(text);
  // Failed loads do not promise a usable destination state.
  return !destination.ascii_load(input);
}

/*!
 * @verifies PPL-SPEC-001373
 */
template <typename Poly>
bool
polyhedron_codec_fresh_roundtrips() {
  const Variable A(0), B(1);
  std::vector<Poly> sources;
  for (dimension_type dim : {0U, 1U, 3U}) {
    sources.emplace_back(dim, UNIVERSE);
    sources.emplace_back(dim, EMPTY);
  }
  Poly segment(2);
  segment.add_constraint(A+B == 1);
  segment.add_constraint(B >= -2);
  segment.add_constraint(B <= 3);
  sources.push_back(segment);
  for (const Poly& source : sources) {
    Poly decoded;
    std::istringstream input(current_polyhedron_codec_text(source));
    if (!decoded.ascii_load(input) || !decoded.OK() || decoded != source)
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001373
*/
bool
polyhedron_codec_roundtrips_both_topologies_and_ambient_dimensions() {
  return polyhedron_codec_fresh_roundtrips<C_Polyhedron>()
    && polyhedron_codec_fresh_roundtrips<NNC_Polyhedron>();
}

/*!
  @verifies PPL-SPEC-001373
*/
bool
polyhedron_codec_rejects_truncated_outer_sections_and_payloads() {
  const std::string text =
    current_polyhedron_codec_text(current_polyhedron_codec_source());
  for (const char* section : {"space_dim", "con_sys", "gen_sys", "sat_c", "sat_g"}) {
    const std::string token(section);
    const auto at = text.find(token);
    if (at == std::string::npos
        || !polyhedron_rejects_codec_fragment(text.substr(0, at))
        || !polyhedron_rejects_codec_fragment(text.substr(0, at+token.size())))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001373
*/
bool
polyhedron_codec_rejects_unknown_section_and_cache_tokens() {
  const std::string text =
    current_polyhedron_codec_text(current_polyhedron_codec_source());
  for (const char* section : {"space_dim", "con_sys", "gen_sys", "sat_c", "sat_g"}) {
    const std::string token(section);
    const auto at = text.find(token);
    if (at == std::string::npos)
      return false;
    std::string malformed(text);
    malformed.replace(at, token.size(), "unrecognized_section");
    if (!polyhedron_rejects_codec_fragment(malformed))
      return false;
    if (token == "con_sys" || token == "gen_sys") {
      const auto value = text.find('(', at+token.size());
      const auto end = text.find(')', value);
      if (value == std::string::npos || end == std::string::npos)
        return false;
      malformed = text;
      malformed.replace(value, end-value+1, "(unrecognized_state)");
      if (!polyhedron_rejects_codec_fragment(malformed))
        return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001373
 */
template <typename Poly>
bool
polyhedron_codec_record_history() {
  const Variable A(0), B(1);
  Poly first(2);
  first.add_constraint(A+B == 1);
  first.add_constraint(A >= 0);
  first.add_constraint(A <= 1);
  const std::vector<Poly> sources = {
    first, Poly(0), Poly(3), Poly(2, EMPTY)
  };
  std::ostringstream records;
  for (const Poly& source : sources)
    source.ascii_dump(records);
  records << "END_OF_RECORDS";
  std::istringstream input(records.str());
  Poly destination(1);
  for (const Poly& source : sources) {
    if (!destination.ascii_load(input) || !destination.OK()
        || destination != source)
      return false;
  }
  std::string trailer;
  return bool(input >> trailer) && trailer == "END_OF_RECORDS";
}

/*!
  @verifies PPL-SPEC-001373
*/
bool
polyhedron_codec_replaces_nonempty_domains_and_leaves_the_next_record() {
  return polyhedron_codec_record_history<C_Polyhedron>()
    && polyhedron_codec_record_history<NNC_Polyhedron>();
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
polyhedron_codec_restores_constraints_added_to_a_generator_history() {
  const Variable A(0), B(1);
  Generator_System rows;
  rows.insert(point()); rows.insert(point(2*A));
  rows.insert(ray(B));
  C_Polyhedron source(rows);
  source.add_constraint(A+B <= 2);
  std::istringstream input(current_polyhedron_codec_text(source));
  C_Polyhedron decoded;
  if (!decoded.ascii_load(input))
    return false;
  C_Polyhedron literal(2);
  literal.add_constraint(A >= 0);
  literal.add_constraint(B >= 0);
  literal.add_constraint(A+B <= 2);
  if (!decoded.OK() || decoded != literal || source != literal)
    return false;
  decoded.add_constraint(A >= 1);
  C_Polyhedron refined(literal);
  refined.add_constraint(A >= 1);
  return decoded.OK() && decoded == refined && source == literal;
}


template <typename System>
struct Public_System_Codec_Model;

/*!
  @verifies PPL-SPEC-000119
*/
template <>
struct Public_System_Codec_Model<Constraint_System> {
  /*! \brief
    Build the literal constraint-system serialization fixture.

    \return
    The two-dimensional fixture with 2*A == 1, B >= -1, B <= 2 and A + B >
    0.

    \param representation
    Storage representation of the constructed system.

    @verifies PPL-SPEC-000119
  */
  static Constraint_System make(Representation representation) {
    const Variable A(0), B(1);
    Constraint_System result(representation);
    result.insert(2*A == 1);
    result.insert(B >= -1);
    result.insert(B <= 2);
    result.insert(A + B > 0);
    return result;
  }
  /*! \brief
    Recognize the literal constraint rows independently of their
    normalization.

    Classify rows by their coefficient ratios and relation kinds. Reject
    unexpected or duplicate rows instead of relying on insertion order.

    \return
    True for a valid two-dimensional system with each expected row exactly
    once.

    \param system
    Deserialized constraint system to check.

    @verifies PPL-SPEC-000119
  */
  static bool matches(const Constraint_System& system) {
    if (!system.OK() || system.space_dimension() != 2)
      return false;
    const Variable A(0), B(1);
    std::array<bool, 4> seen = {{false, false, false, false}};
    for (const Constraint& row : system) {
      const Coefficient& a = row.coefficient(A);
      const Coefficient& b = row.coefficient(B);
      const Coefficient& c = row.inhomogeneous_term();
      unsigned kind;
      if (row.is_equality() && b == 0 && a != 0 && 2*c == -a)
        kind = 0;
      else if (!row.is_equality() && !row.is_strict_inequality()
               && a == 0 && c > 0 && b == c)
        kind = 1;
      else if (!row.is_equality() && !row.is_strict_inequality()
               && a == 0 && c > 0 && 2*b == -c)
        kind = 2;
      else if (row.is_strict_inequality() && c == 0 && a > 0 && a == b)
        kind = 3;
      else
        return false;
      if (seen.at(kind))
        return false;
      seen.at(kind) = true;
    }
    return std::all_of(seen.begin(), seen.end(), [](bool value) { return value; });
  }
};

/*!
  @verifies PPL-SPEC-000200
*/
template <>
struct Public_System_Codec_Model<Generator_System> {
  /*! \brief
    Build the literal generator-system serialization fixture.

    \return
    The fixture containing closure_point(2*B), point(A + 4*B, 2), ray(A) and
    line(B).

    \param representation
    Storage representation of the constructed system.

    @verifies PPL-SPEC-000200
  */
  static Generator_System make(Representation representation) {
    const Variable A(0), B(1);
    Generator_System result(closure_point(2*B), representation);
    result.insert(point(A + 4*B, 2));
    result.insert(ray(A));
    result.insert(line(B));
    return result;
  }
  /*! \brief
    Recognize the literal generator rows independently of their
    normalization.

    Classify points, closure points, rays and lines by their normalized
    directions or coordinates, rejecting unexpected and duplicate rows.

    \return
    True for a valid two-dimensional system with each expected row exactly
    once.

    \param system
    Deserialized generator system to check.

    @verifies PPL-SPEC-000200
  */
  static bool matches(const Generator_System& system) {
    if (!system.OK() || system.space_dimension() != 2)
      return false;
    const Variable A(0), B(1);
    std::array<bool, 4> seen = {{false, false, false, false}};
    for (const Generator& row : system) {
      const Coefficient& a = row.coefficient(A);
      const Coefficient& b = row.coefficient(B);
      unsigned kind;
      if (row.is_line() && a == 0 && b != 0)
        kind = 0;
      else if (row.is_ray() && a > 0 && b == 0)
        kind = 1;
      else if (row.is_point() && 2*a == row.divisor()
               && b == 2*row.divisor())
        kind = 2;
      else if (row.is_closure_point() && a == 0
               && b == 2*row.divisor())
        kind = 3;
      else
        return false;
      if (seen.at(kind))
        return false;
      seen.at(kind) = true;
    }
    return std::all_of(seen.begin(), seen.end(), [](bool value) { return value; });
  }
};

/*!
  @verifies PPL-SPEC-000160
*/
template <>
struct Public_System_Codec_Model<Congruence_System> {
  /*! \brief
    Build the literal congruence-system serialization fixture.

    \return
    The fixture containing A congruent to 1 modulo 2 and the equality A - B
    == 0.

    \param representation
    Storage representation of the constructed system.

    @verifies PPL-SPEC-000160
  */
  static Congruence_System make(Representation representation) {
    const Variable A(0), B(1);
    Congruence_System result(representation);
    result.insert((A %= 1) / 2);
    result.insert((A - B %= 0) / 0);
    return result;
  }
  /*! \brief
    Check the normalized literal congruence rows after deserialization.

    Require the expected normalized moduli and coefficients, irrespective of
    row insertion order. Reject unexpected and duplicate rows.

    \return
    True for the valid two-dimensional fixture with its expected rows.

    \param system
    Deserialized congruence system to check.

    @verifies PPL-SPEC-000160
  */
  static bool matches(const Congruence_System& system) {
    if (!system.OK() || system.space_dimension() != 2)
      return false;
    const Variable A(0), B(1);
    std::array<bool, 2> seen = {{false, false}};
    for (const Congruence& row : system) {
      const Coefficient& a = row.coefficient(A);
      const Coefficient& b = row.coefficient(B);
      const Coefficient& c = row.inhomogeneous_term();
      unsigned kind;
      if (row.modulus() == 0 && c == 0 && a != 0 && a == -b)
        kind = 0;
      else if (row.modulus() == 2 && b == 0
               && (a == 1 || a == -1) && (c == 1 || c == -1))
        kind = 1;
      else
        return false;
      if (seen.at(kind))
        return false;
      seen.at(kind) = true;
    }
    return seen.at(0) && seen.at(1);
  }
};

/*!
  @verifies PPL-SPEC-000240
*/
template <>
struct Public_System_Codec_Model<Grid_Generator_System> {
  /*! \brief
    Build the literal grid-generator serialization fixture.

    \return
    The fixture containing grid_point(A - 2*B, 2), parameter(3*A, 2) and
    grid_line(B).

    \param representation
    Storage representation of the constructed system.

    @verifies PPL-SPEC-000240
  */
  static Grid_Generator_System make(Representation representation) {
    const Variable A(0), B(1);
    Grid_Generator_System result(representation);
    result.insert(grid_point(A - 2*B, 2));
    result.insert(parameter(3*A, 2));
    result.insert(grid_line(B));
    return result;
  }
  /*! \brief
    Recognize the literal grid generators independently of their
    normalization.

    Distinguish grid points, parameters and lines by their normalized
    coordinates or directions; reject unexpected and duplicate rows.

    \return
    True for the valid two-dimensional fixture with its expected rows.

    \param system
    Deserialized grid-generator system to check.

    @verifies PPL-SPEC-000240
  */
  static bool matches(const Grid_Generator_System& system) {
    if (!system.OK() || system.space_dimension() != 2)
      return false;
    const Variable A(0), B(1);
    std::array<bool, 3> seen = {{false, false, false}};
    for (const Grid_Generator& row : system) {
      const Coefficient& a = row.coefficient(A);
      const Coefficient& b = row.coefficient(B);
      unsigned kind;
      if (row.is_line() && a == 0 && b != 0)
        kind = 0;
      else if (row.is_point() && 2*a == row.divisor()
               && b == -row.divisor())
        kind = 1;
      else if (row.is_parameter() && b == 0
               && (2*a == 3*row.divisor() || 2*a == -3*row.divisor()))
        kind = 2;
      else
        return false;
      if (seen.at(kind))
        return false;
      seen.at(kind) = true;
    }
    return seen.at(0) && seen.at(1) && seen.at(2);
  }
};

/*!
  @verifies PPL-SPEC-000119
  @verifies PPL-SPEC-000160
  @verifies PPL-SPEC-000200
  @verifies PPL-SPEC-000240
*/
template <typename System>
std::string public_system_codec_text(const System& system) {
  std::ostringstream output;
  system.ascii_dump(output);
  return output.str();
}

/*!
 * @verifies PPL-SPEC-000119
 * @verifies PPL-SPEC-000160
 * @verifies PPL-SPEC-000200
 * @verifies PPL-SPEC-000240
 */
template <typename System>
bool public_system_codec_roundtrip_owns_rows() {
  for (Representation representation : {DENSE, SPARSE}) {
    System source = Public_System_Codec_Model<System>::make(representation);
    if (!Public_System_Codec_Model<System>::matches(source))
      return false;
    const std::string record = public_system_codec_text(source);
    System decoded = Public_System_Codec_Model<System>::make(
      representation == DENSE ? SPARSE : DENSE);
    std::istringstream input(record);
    if (!decoded.ascii_load(input)
        || decoded.representation() != representation
        || !Public_System_Codec_Model<System>::matches(decoded))
      return false;
    source.clear();
    if (!source.empty() || source.space_dimension() != 0
        || !Public_System_Codec_Model<System>::matches(decoded))
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-000119
 * @verifies PPL-SPEC-000160
 * @verifies PPL-SPEC-000200
 * @verifies PPL-SPEC-000240
 */
template <typename System>
bool public_system_codec_consecutive_records_replace_rows() {
  for (Representation representation : {DENSE, SPARSE}) {
    const System source = Public_System_Codec_Model<System>::make(representation);
    const System empty(representation == DENSE ? SPARSE : DENSE);
    const std::string records = public_system_codec_text(source)
      + public_system_codec_text(empty) + "RECORDS_END";
    System decoded;
    std::istringstream input(records);
    if (!decoded.ascii_load(input)
        || !Public_System_Codec_Model<System>::matches(decoded)
        || !decoded.ascii_load(input) || !decoded.OK() || !decoded.empty()
        || decoded.space_dimension() != 0
        || decoded.representation() != empty.representation())
      return false;
    std::string tail;
    if (!(input >> tail) || tail != "RECORDS_END")
      return false;
    std::istringstream again(public_system_codec_text(source));
    if (!decoded.ascii_load(again)
        || !Public_System_Codec_Model<System>::matches(decoded))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000119
  @verifies PPL-SPEC-000160
  @verifies PPL-SPEC-000200
  @verifies PPL-SPEC-000240
*/
struct Public_System_Codec_Token {
  std::size_t first;
  std::size_t last;
  std::string value;
};

/*!
  @verifies PPL-SPEC-000119
  @verifies PPL-SPEC-000160
  @verifies PPL-SPEC-000200
  @verifies PPL-SPEC-000240
*/
std::vector<Public_System_Codec_Token>
public_system_codec_tokens(const std::string& text) {
  std::vector<Public_System_Codec_Token> tokens;
  std::size_t position = 0;
  while (position != text.size()) {
    if (std::isspace(static_cast<unsigned char>(text.at(position)))) {
      ++position;
      continue;
    }
    const std::size_t first = position;
    do {
      ++position;
    } while (position != text.size()
             && !std::isspace(static_cast<unsigned char>(text.at(position))));
    tokens.push_back({first, position, text.substr(first, position - first)});
  }
  return tokens;
}

/*!
  @verifies PPL-SPEC-000119
  @verifies PPL-SPEC-000160
  @verifies PPL-SPEC-000200
  @verifies PPL-SPEC-000240
*/
bool public_system_codec_header_matches(
  const std::vector<Public_System_Codec_Token>& tokens, bool linear) {
  if (linear)
    return tokens.size() > 9 && tokens.at(0).value == "topology"
      && tokens.at(3).value == "x"
      && tokens.at(7).value == "index_first_pending";
  return tokens.size() > 4 && tokens.at(1).value == "x";
}

/*!
 * @verifies PPL-SPEC-000119
 * @verifies PPL-SPEC-000160
 * @verifies PPL-SPEC-000200
 * @verifies PPL-SPEC-000240
 */
template <typename System>
bool public_system_codec_fragment_is_rejected(const std::string& text) {
  System fresh;
  std::istringstream input(text);
  // No state or rollback guarantee is assumed after this public failure.
  return !fresh.ascii_load(input);
}

/*!
  @verifies PPL-SPEC-000119
  @verifies PPL-SPEC-000160
  @verifies PPL-SPEC-000200
  @verifies PPL-SPEC-000240
*/
template <typename System>
bool public_system_codec_rejects_lexical_headers(bool linear) {
  for (Representation representation : {DENSE, SPARSE}) {
    const System source = Public_System_Codec_Model<System>::make(representation);
    if (!Public_System_Codec_Model<System>::matches(source))
      return false;
    const std::string text = public_system_codec_text(source);
    const auto tokens = public_system_codec_tokens(text);
    if (!public_system_codec_header_matches(tokens, linear))
      return false;
    const std::size_t header_tokens = linear ? 9 : 4;
    for (std::size_t field = 0; field != header_tokens; ++field) {
      const auto& token = tokens.at(field);
      std::string malformed = text;
      malformed.replace(token.first, token.last - token.first,
                        "INVALID_RECORD_TOKEN");
      if (!public_system_codec_fragment_is_rejected<System>(malformed))
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000119
  @verifies PPL-SPEC-000160
  @verifies PPL-SPEC-000200
  @verifies PPL-SPEC-000240
*/
template <typename System>
bool public_system_codec_rejects_mandatory_prefixes(bool linear) {
  for (Representation representation : {DENSE, SPARSE}) {
    const System source = Public_System_Codec_Model<System>::make(representation);
    if (!Public_System_Codec_Model<System>::matches(source))
      return false;
    const std::string text = public_system_codec_text(source);
    const auto tokens = public_system_codec_tokens(text);
    if (!public_system_codec_header_matches(tokens, linear))
      return false;
    const std::size_t header_tokens = linear ? 9 : 4;
    // Each prefix lacks a required header token or the first required row.
    for (std::size_t field = 0; field <= header_tokens; ++field) {
      if (!public_system_codec_fragment_is_rejected<System>(
            text.substr(0, tokens.at(field).first)))
        return false;
    }
    // The final row's topology/kind/modulus token is also mandatory.
    if (!public_system_codec_fragment_is_rejected<System>(
          text.substr(0, tokens.back().first)))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000119
*/
bool constraint_system_codec_owns_literal_affine_rows() {
  return public_system_codec_roundtrip_owns_rows<Constraint_System>();
}
/*!
  @verifies PPL-SPEC-000200
*/
bool generator_system_codec_owns_literal_point_recession_rows() {
  return public_system_codec_roundtrip_owns_rows<Generator_System>();
}
/*!
  @verifies PPL-SPEC-000160
*/
bool congruence_system_codec_owns_literal_odd_diagonal_rows() {
  return public_system_codec_roundtrip_owns_rows<Congruence_System>();
}
/*!
  @verifies PPL-SPEC-000240
*/
bool grid_generator_system_codec_owns_literal_rational_period_rows() {
  return public_system_codec_roundtrip_owns_rows<Grid_Generator_System>();
}
/*!
  @verifies PPL-SPEC-000119
*/
bool constraint_system_codec_consumes_consecutive_records() {
  return public_system_codec_consecutive_records_replace_rows<Constraint_System>();
}
/*!
  @verifies PPL-SPEC-000200
*/
bool generator_system_codec_consumes_consecutive_records() {
  return public_system_codec_consecutive_records_replace_rows<Generator_System>();
}
/*!
  @verifies PPL-SPEC-000160
*/
bool congruence_system_codec_consumes_consecutive_records() {
  return public_system_codec_consecutive_records_replace_rows<Congruence_System>();
}
/*!
  @verifies PPL-SPEC-000240
*/
bool grid_generator_system_codec_consumes_consecutive_records() {
  return public_system_codec_consecutive_records_replace_rows<Grid_Generator_System>();
}
/*!
  @verifies PPL-SPEC-000119
*/
bool constraint_system_codec_rejects_invalid_header_tokens() {
  return public_system_codec_rejects_lexical_headers<Constraint_System>(true);
}
/*!
  @verifies PPL-SPEC-000200
*/
bool generator_system_codec_rejects_invalid_header_tokens() {
  return public_system_codec_rejects_lexical_headers<Generator_System>(true);
}
/*!
  @verifies PPL-SPEC-000160
*/
bool congruence_system_codec_rejects_invalid_header_tokens() {
  return public_system_codec_rejects_lexical_headers<Congruence_System>(false);
}
/*!
  @verifies PPL-SPEC-000240
*/
bool grid_generator_system_codec_rejects_invalid_header_tokens() {
  return public_system_codec_rejects_lexical_headers<Grid_Generator_System>(true);
}
/*!
  @verifies PPL-SPEC-000119
*/
bool constraint_system_codec_rejects_incomplete_mandatory_records() {
  return public_system_codec_rejects_mandatory_prefixes<Constraint_System>(true);
}
/*!
  @verifies PPL-SPEC-000200
*/
bool generator_system_codec_rejects_incomplete_mandatory_records() {
  return public_system_codec_rejects_mandatory_prefixes<Generator_System>(true);
}
/*!
  @verifies PPL-SPEC-000160
*/
bool congruence_system_codec_rejects_incomplete_mandatory_records() {
  return public_system_codec_rejects_mandatory_prefixes<Congruence_System>(false);
}
/*!
  @verifies PPL-SPEC-000240
*/
bool grid_generator_system_codec_rejects_incomplete_mandatory_records() {
  return public_system_codec_rejects_mandatory_prefixes<Grid_Generator_System>(true);
}

/*!
  @verifies PPL-SPEC-001373
*/
bool
polyhedron_codec_rejects_each_incomplete_status_field() {
  const std::string text =
    current_polyhedron_codec_text(current_polyhedron_codec_source());
  std::istringstream fields(text);
  std::string field;
  if (!(fields >> field) || field != "space_dim" || !(fields >> field))
    return false;
  for (unsigned i = 0; i != 10; ++i) {
    if (!(fields >> field))
      return false;
    const std::size_t at = text.find(field);
    if (at == std::string::npos
        || !polyhedron_rejects_codec_fragment(text.substr(0, at))
        || !polyhedron_rejects_codec_fragment(text.substr(0, at)+field.front()))
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
polyhedron_codec_recovers_a_rational_triangle_from_vertices() {
  const Variable A(0), B(1);
  Generator_System vertices;
  vertices.insert(point(A+B, 2));
  vertices.insert(point(3*A+B, 2));
  vertices.insert(point(A+3*B, 2));
  const C_Polyhedron source(vertices);
  C_Polyhedron decoded;
  std::istringstream input(current_polyhedron_codec_text(source));
  if (!decoded.ascii_load(input))
    return false;
  // The three vertices are (1/2,1/2), (3/2,1/2), (1/2,3/2).
  C_Polyhedron expected(2);
  expected.add_constraint(2*A >= 1);
  expected.add_constraint(2*B >= 1);
  expected.add_constraint(A+B <= 2);
  return decoded.OK() && decoded == expected;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
polyhedron_codec_recovers_an_open_strip_from_closure_points() {
  const Variable A(0), B(1);
  Generator_System rows;
  rows.insert(closure_point(0*A));
  rows.insert(closure_point(2*A));
  rows.insert(point(A));
  rows.insert(line(B));
  const NNC_Polyhedron source(rows);
  NNC_Polyhedron decoded;
  std::istringstream input(current_polyhedron_codec_text(source));
  if (!decoded.ascii_load(input))
    return false;
  // The closure endpoints are excluded; line(B) makes B arbitrary.
  NNC_Polyhedron expected(2);
  expected.add_constraint(A > 0);
  expected.add_constraint(A < 2);
  return decoded.OK() && decoded == expected;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
polyhedron_codec_recovers_a_rational_affine_half_plane() {
  const Variable A(0), B(1), C(2);
  Generator_System rows;
  rows.insert(point(A+3*B, 2));
  rows.insert(ray(A+B));
  rows.insert(line(C));
  const C_Polyhedron source(rows);
  C_Polyhedron decoded;
  std::istringstream input(current_polyhedron_codec_text(source));
  if (!decoded.ascii_load(input))
    return false;
  // (A,B,C) = (1/2,3/2,0) + t(1,1,0) + u(0,0,1), t >= 0.
  C_Polyhedron expected(3);
  expected.add_constraint(2*A >= 1);
  expected.add_constraint(B-A == 1);
  return decoded.OK() && decoded == expected;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
polyhedron_codec_restores_generators_added_after_dual_minimization() {
  const Variable A(0), B(1);
  Generator_System vertices;
  vertices.insert(point(0*A));
  vertices.insert(point(2*A));
  vertices.insert(point(2*B));
  C_Polyhedron source(vertices);
  source.minimized_constraints();
  source.minimized_generators();
  source.add_generator(point(2*A+2*B));
  C_Polyhedron decoded;
  std::istringstream input(current_polyhedron_codec_text(source));
  if (!decoded.ascii_load(input))
    return false;
  // Adding the fourth corner changes the triangular hull to [0,2]^2.
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 2);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 2);
  return decoded.OK() && decoded == expected;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
constraint_codec_changes_an_existing_strict_row_to_closed_topology() {
  const Variable A(0);
  const Constraint source(A >= 1);
  std::ostringstream output;
  source.ascii_dump(output);
  Constraint decoded(A > 0);
  std::istringstream input(output.str());
  if (!decoded.ascii_load(input) || !decoded.OK())
    return false;
  return decoded.is_nonstrict_inequality()
    && decoded.coefficient(A) == 1 && decoded.inhomogeneous_term() == -1;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
constraint_codec_rejects_a_strict_expression_declared_nonstrict() {
  const Variable A(0);
  const Constraint source(A > 1);
  std::ostringstream output;
  source.ascii_dump(output);
  std::string malformed = output.str();
  const std::size_t at = malformed.find("> (NNC)");
  if (at == std::string::npos)
    return false;
  malformed.replace(at, 1, ">=");
  Constraint decoded(A >= 0);
  std::istringstream input(malformed);
  // The type label must agree with the encoded epsilon coefficient.
  return !decoded.ascii_load(input);
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
constraint_codec_rejects_a_nonstrict_expression_declared_strict() {
  const Variable A(0);
  const Constraint source(A >= 1);
  std::ostringstream output;
  source.ascii_dump(output);
  std::string malformed = output.str();
  const std::size_t at = malformed.find(">= (C)");
  if (at == std::string::npos)
    return false;
  malformed.replace(at, 2, ">");
  Constraint decoded(A >= 0);
  std::istringstream input(malformed);
  return !decoded.ascii_load(input);
}

/*!
  @verifies PPL-SPEC-001373
*/
std::string
generator_codec_with_tags(const Generator& source,
                          const std::string& kind,
                          const std::string& topology) {
  std::ostringstream output;
  source.ascii_dump(output);
  std::string record = output.str();
  const std::string whitespace(" \t\r\n");
  const std::size_t topology_end = record.find_last_not_of(whitespace);
  if (topology_end == std::string::npos)
    return std::string();
  const std::size_t topology_separator
    = record.find_last_of(whitespace, topology_end);
  if (topology_separator == std::string::npos)
    return std::string();
  const std::size_t kind_end
    = record.find_last_not_of(whitespace, topology_separator);
  if (kind_end == std::string::npos)
    return std::string();
  const std::size_t kind_separator = record.find_last_of(whitespace, kind_end);
  if (kind_separator == std::string::npos)
    return std::string();
  record.erase(kind_separator + 1);
  return record + kind + " " + topology + "\n";
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
generator_codec_rejects_unknown_kind_and_topology_tokens() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    for (const Generator& source : {point(2*A - 3*B, 5, representation),
         closure_point(2*A - 3*B, 5, representation),
         ray(2*A - 3*B, representation), line(2*A - 3*B, representation)}) {
      const std::string kind = source.is_line() ? "L" : source.is_ray() ? "R"
        : source.is_closure_point() ? "C" : "P";
      const std::string topology = source.is_closure_point() ? "(NNC)" : "(C)";
      Generator control(point(representation));
      std::istringstream valid(generator_codec_with_tags(source, kind, topology));
      if (!control.ascii_load(valid) || !control.OK() || control != source) {
        nout << "valid generator codec control failed for " << kind
             << ' ' << topology << ":\n";
        source.ascii_dump(nout);
        return false;
      }
      for (bool bad_kind : {false, true}) {
        const std::string record = generator_codec_with_tags(
          source, bad_kind ? "unknown-kind" : kind,
          bad_kind ? topology : "(unknown-topology)");
        if (record.empty()) {
          nout << "generator codec tag replacement found no payload\n";
          return false;
        }
        Generator decoded(point(representation));
        std::istringstream input(record);
        // Only rejection is promised; the failed destination is not read.
        if (decoded.ascii_load(input)) {
          nout << "unknown generator codec tag was accepted:\n" << record;
          return false;
        }
      }
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001373
 */
bool
generator_codec_rejects_kind_labels_inconsistent_with_affine_payloads() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    const std::array<Generator, 3> sources
      = {{ray(2*A - 3*B, representation),
          point(2*A - 3*B, 5, representation),
          closure_point(2*A - 3*B, 5, representation)}};
    const std::array<const char*, 3> wrong_kind = {{"P", "R", "P"}};
    for (unsigned i = 0; i != sources.size(); ++i) {
      const std::string record = generator_codec_with_tags(
        sources[i], wrong_kind[i], sources[i].is_closure_point() ? "(NNC)"
                                                               : "(C)");
      if (record.empty()) {
        nout << "generator codec tag replacement found no payload\n";
        return false;
      }
      Generator decoded(point(representation));
      std::istringstream input(record);
      // A zero divisor identifies a direction; a positive divisor identifies
      // a point, whose NNC epsilon distinguishes an actual from a closure point.
      if (decoded.ascii_load(input)) {
        nout << "generator codec accepted an inconsistent kind tag:\n"
             << record;
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(load_cached_equality_and_halfspace);
  DO_TEST(reject_corrupted_constraint_relation);
  DO_TEST(reject_corrupted_enlarged_constraint_row);
  DO_TEST(reject_corrupted_topology_token);
  DO_TEST(reject_corrupted_matrix_dimensions);
  DO_TEST(reject_corrupted_sortedness_token);
  DO_TEST(reject_nonnumeric_constraint_saturation_dimensions);
  DO_TEST(reject_truncated_constraint_saturation_header);
  DO_TEST(reject_truncated_constraint_row);
  DO_TEST(reject_truncated_generator_row);
  DO_TEST(reject_truncated_constraint_matrix_dimensions);
  DO_TEST(reject_missing_topology_value);
  DO_TEST(reject_truncated_nnc_saturation_matrix);
  DO_TEST(polyhedron_codec_roundtrips_both_topologies_and_ambient_dimensions);
  DO_TEST(polyhedron_codec_rejects_truncated_outer_sections_and_payloads);
  DO_TEST(polyhedron_codec_rejects_unknown_section_and_cache_tokens);
  DO_TEST(polyhedron_codec_replaces_nonempty_domains_and_leaves_the_next_record);
  DO_TEST(polyhedron_codec_restores_constraints_added_to_a_generator_history);
  DO_TEST(constraint_system_codec_owns_literal_affine_rows);
  DO_TEST(generator_system_codec_owns_literal_point_recession_rows);
  DO_TEST(congruence_system_codec_owns_literal_odd_diagonal_rows);
  DO_TEST(grid_generator_system_codec_owns_literal_rational_period_rows);
  DO_TEST(constraint_system_codec_consumes_consecutive_records);
  DO_TEST(generator_system_codec_consumes_consecutive_records);
  DO_TEST(congruence_system_codec_consumes_consecutive_records);
  DO_TEST(grid_generator_system_codec_consumes_consecutive_records);
  DO_TEST(constraint_system_codec_rejects_invalid_header_tokens);
  DO_TEST(generator_system_codec_rejects_invalid_header_tokens);
  DO_TEST(congruence_system_codec_rejects_invalid_header_tokens);
  DO_TEST(grid_generator_system_codec_rejects_invalid_header_tokens);
  DO_TEST(constraint_system_codec_rejects_incomplete_mandatory_records);
  DO_TEST(generator_system_codec_rejects_incomplete_mandatory_records);
  DO_TEST(congruence_system_codec_rejects_incomplete_mandatory_records);
  DO_TEST(grid_generator_system_codec_rejects_incomplete_mandatory_records);
  DO_TEST(polyhedron_codec_rejects_each_incomplete_status_field);
  DO_TEST(polyhedron_codec_recovers_a_rational_triangle_from_vertices);
  DO_TEST(polyhedron_codec_recovers_an_open_strip_from_closure_points);
  DO_TEST(polyhedron_codec_recovers_a_rational_affine_half_plane);
  DO_TEST(polyhedron_codec_restores_generators_added_after_dual_minimization);
  DO_TEST(constraint_codec_changes_an_existing_strict_row_to_closed_topology);
  DO_TEST(constraint_codec_rejects_a_strict_expression_declared_nonstrict);
  DO_TEST(constraint_codec_rejects_a_nonstrict_expression_declared_strict);
  DO_TEST(generator_codec_rejects_unknown_kind_and_topology_tokens);
  DO_TEST(generator_codec_rejects_kind_labels_inconsistent_with_affine_payloads);
END_MAIN

/* Test Pointset_Powerset<PH>::total_memory_in_bytes().
        Pointset_Powerset<PH>::external_memory_in_bytes().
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
#include <sstream>
#include <array>
#include <cctype>

namespace {

// Powerset of C polyhedra: total_memory_in_bytes() and
// external_memory_in_bytes().
/*!
 * @verifies PPL-SPEC-001387
 * @verifies PPL-SPEC-001391
 * @verifies PPL-SPEC-001432
 */
bool
polyhedral_powerset_memory_queries_on_bottom_and_top() {
  Pointset_Powerset<C_Polyhedron> c_ps(1, EMPTY);

  bool ok = c_ps.is_bottom();

  c_ps.add_disjunct(C_Polyhedron(1, UNIVERSE));

  bool ok1 = c_ps.is_top();

  c_ps.total_memory_in_bytes();
  c_ps.external_memory_in_bytes();

  return ok && ok1;
}

// Powerset of boxes: total_memory_in_bytes() and external_memory_in_bytes().
/*!
 * @verifies PPL-SPEC-001387
 * @verifies PPL-SPEC-001391
 * @verifies PPL-SPEC-001432
 */
bool
box_powerset_memory_queries_on_bottom_and_top() {
  Pointset_Powerset<TBox> pps_box(1, EMPTY);

  bool ok = pps_box.is_bottom();

  pps_box.add_disjunct(TBox(1, UNIVERSE));

  bool ok1 = pps_box.is_top();

  pps_box.total_memory_in_bytes();
  pps_box.external_memory_in_bytes();

  return ok && ok1;
}


/*!
  @verifies PPL-SPEC-001432
*/
template <typename PH>
Pointset_Powerset<PH> powerset_codec_literal_fibers() {
  const Variable A(0), B(1), C(2);
  PH first(3), second(3);
  first.add_constraint(A == B+1); first.add_constraint(B >= 0);
  first.add_constraint(B <= 2); first.add_constraint(C == 4);
  second.add_constraint(A == B-2); second.add_constraint(B >= -3);
  second.add_constraint(B <= -1); second.add_constraint(C == -5);
  Pointset_Powerset<PH> value(3, EMPTY);
  value.add_disjunct(first); value.add_disjunct(second);
  return value;
}
/* @verifies PPL-SPEC-001431
   @verifies PPL-SPEC-001432 */
template <typename PH>
bool powerset_valid_codec_replace(Pointset_Powerset<PH>& target,
                                  const Pointset_Powerset<PH>& source) {
  std::ostringstream output;
  source.ascii_dump(output);
  std::istringstream input(output.str());
  if (!target.ascii_load(input)) return false;
  input >> std::ws;
  return input.eof() && target.space_dimension() == source.space_dimension()
    && target == source && target.OK();
}
/*!
  \brief Check powerset closed codec snapshots own disjuncts after source
  mutation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001431
  @verifies PPL-SPEC-001432
*/
bool powerset_closed_codec_snapshots_own_disjuncts_after_source_mutation() {
  auto source = powerset_codec_literal_fibers<C_Polyhedron>();
  Pointset_Powerset<C_Polyhedron> loaded(1, UNIVERSE);
  if (!powerset_valid_codec_replace(loaded, source)) return false;
  const auto snapshot(loaded);
  source.affine_image(Variable(0), Linear_Expression(99));
  loaded.affine_image(Variable(2), Linear_Expression(8));
  return snapshot == powerset_codec_literal_fibers<C_Polyhedron>()
    && loaded != snapshot && source != snapshot && loaded.OK() && source.OK();
}
/*!
  \brief Check powerset open unbounded codec keeps strict faces and free
  axes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001431
  @verifies PPL-SPEC-001432
*/
bool powerset_open_unbounded_codec_keeps_strict_faces_and_free_axes() {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron first(3), second(3);
  first.add_constraint(A > 0); first.add_constraint(A < 2);
  first.add_constraint(B == 7);
  second.add_constraint(A >= 4); second.add_constraint(C > -3);
  Pointset_Powerset<NNC_Polyhedron> source(3, EMPTY), loaded(0, EMPTY);
  source.add_disjunct(first); source.add_disjunct(second);
  if (!powerset_valid_codec_replace(loaded, source)) return false;
  NNC_Polyhedron excluded(3);
  excluded.add_constraint(A == 0); excluded.add_constraint(B == 7);
  return !check_containment(excluded, loaded) && !loaded.is_topologically_closed()
    && loaded == source && source.OK();
}
/* @verifies PPL-SPEC-001431
   @verifies PPL-SPEC-001432 */
template <typename PH>
bool powerset_codec_dimension_replacement() {
  Pointset_Powerset<PH> target(4, UNIVERSE);
  const auto literal = powerset_codec_literal_fibers<PH>();
  if (!powerset_valid_codec_replace(target, literal)) return false;
  for (dimension_type dimension : {dimension_type(5), dimension_type(0), dimension_type(2)})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Pointset_Powerset<PH> source(dimension, kind);
      if (!powerset_valid_codec_replace(target, source)) return false;
    }
  return powerset_valid_codec_replace(target, literal)
    && target == powerset_codec_literal_fibers<PH>();
}
/*!
  \brief Check powerset valid codec replaces dimensions empty and zero
  dimensional states.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001431
  @verifies PPL-SPEC-001432
*/
bool powerset_valid_codec_replaces_dimensions_empty_and_zero_dimensional_states() {
  return powerset_codec_dimension_replacement<C_Polyhedron>()
    && powerset_codec_dimension_replacement<NNC_Polyhedron>();
}
/*!
  @verifies PPL-SPEC-001432
*/
class Powerset_Diagnostic_Capture {
  std::streambuf* previous;
public:
  /*!
    @verifies PPL-SPEC-001432
  */
  explicit Powerset_Diagnostic_Capture(std::ostream& output)
    : previous(std::cerr.rdbuf(output.rdbuf())) { }
  /*! \brief
    Restore the standard-error stream buffer saved before diagnostic
    capture.

    @verifies PPL-SPEC-001432
  */
  ~Powerset_Diagnostic_Capture() { std::cerr.rdbuf(previous); }
};
/*!
  @verifies PPL-SPEC-001432
*/
template <typename PH>
bool powerset_codec_stream_overloads() {
  using IO_Operators::operator<<;
  const auto source = powerset_codec_literal_fibers<PH>();
  std::ostringstream direct_dump, captured_dump, direct_print, captured_print;
  source.ascii_dump(direct_dump);
  { Powerset_Diagnostic_Capture capture(captured_dump); source.ascii_dump(); }
  direct_print << source;
  { Powerset_Diagnostic_Capture capture(captured_print); source.print(); }
  const memory_size_type external = source.external_memory_in_bytes();
  return !direct_dump.str().empty() && !direct_print.str().empty()
    && captured_dump.str() == direct_dump.str()
    && captured_print.str() == direct_print.str()
    && source.total_memory_in_bytes() == sizeof(source) + external
    && source == powerset_codec_literal_fibers<PH>() && source.OK();
}
/*!
  @verifies PPL-SPEC-001432
*/
bool powerset_machine_and_diagnostic_streams_preserve_owned_literal_models() {
  return powerset_codec_stream_overloads<C_Polyhedron>()
    && powerset_codec_stream_overloads<NNC_Polyhedron>();
}


// Two disjoint affine segments: the literal model is
// { (a, 2) | -3 <= a <= -1 } union { (a, -4) | 2 <= a <= 5 }.
// In the NNC model only the outer faces a=-3 and a=5 are excluded.
/* @verifies PPL-SPEC-001431
   @verifies PPL-SPEC-001432 */
template <typename PH>
Pointset_Powerset<PH> powerset_parser_literal_segments(bool open_outer_faces) {
  const Variable A(0), B(1);
  PH left(2), right(2);
  left.add_constraint(open_outer_faces ? A > -3 : A >= -3);
  left.add_constraint(A <= -1);
  left.add_constraint(B == 2);
  right.add_constraint(A >= 2);
  right.add_constraint(open_outer_faces ? A < 5 : A <= 5);
  right.add_constraint(B == -4);
  Pointset_Powerset<PH> result(2, EMPTY);
  result.add_disjunct(left);
  result.add_disjunct(right);
  return result;
}

/* @verifies PPL-SPEC-001431
   @verifies PPL-SPEC-001432 */
template <typename PH>
bool powerset_parser_literal_membership(const Pointset_Powerset<PH>& value,
                                       bool open_outer_faces) {
  const Variable A(0), B(1);
  // a numerator, a denominator, b, closed membership, NNC membership.
  const std::array<std::array<int, 5>, 11> examples = {{
    {{-4, 1, 2, 0, 0}}, {{-3, 1, 2, 1, 0}},
    {{-5, 2, 2, 1, 1}}, {{-1, 1, 2, 1, 1}},
    {{0, 1, 2, 0, 0}}, {{2, 1, -4, 1, 1}},
    {{9, 2, -4, 1, 1}}, {{5, 1, -4, 1, 0}},
    {{6, 1, -4, 0, 0}}, {{2, 1, 2, 0, 0}},
    {{-2, 1, -4, 0, 0}}
  }};
  if (value.space_dimension() != 2 || !value.OK())
    return false;
  for (const auto& example : examples) {
    const Linear_Expression coordinates
      = example[0]*A + (example[2]*example[1])*B;
    const bool actual = value.relation_with(point(coordinates, example[1]))
      .implies(Poly_Gen_Relation::subsumes());
    const bool expected = example[open_outer_faces ? 4 : 3] != 0;
    if (actual != expected)
      return false;
  }
  return value == powerset_parser_literal_segments<PH>(open_outer_faces);
}

/* @verifies PPL-SPEC-001431
   @verifies PPL-SPEC-001432 */
template <typename PH>
bool powerset_parser_consecutive_literal_records(bool open_outer_faces) {
  Pointset_Powerset<PH> snapshot(0, EMPTY);
  {
    auto source = powerset_parser_literal_segments<PH>(open_outer_faces);
    const Pointset_Powerset<PH> zero_empty(0, EMPTY), higher_universe(3, UNIVERSE);
    std::ostringstream serialized;
    source.ascii_dump(serialized);
    zero_empty.ascii_dump(serialized);
    higher_universe.ascii_dump(serialized);
    source.ascii_dump(serialized);
    serialized << "POWERS_GRAPH_RECORD_TAIL";
    std::istringstream input(serialized.str());
    Pointset_Powerset<PH> loaded(4, UNIVERSE);
    if (!loaded.ascii_load(input)
        || !powerset_parser_literal_membership(loaded, open_outer_faces))
      return false;
    snapshot = loaded;
    if (!loaded.ascii_load(input) || loaded.space_dimension() != 0
        || !loaded.is_bottom() || !loaded.OK())
      return false;
    if (!loaded.ascii_load(input) || loaded.space_dimension() != 3
        || !loaded.is_top() || !loaded.OK())
      return false;
    if (!loaded.ascii_load(input)
        || !powerset_parser_literal_membership(loaded, open_outer_faces))
      return false;
    std::string tail;
    if (!(input >> tail) || tail != "POWERS_GRAPH_RECORD_TAIL")
      return false;
    input >> std::ws;
    if (!input.eof())
      return false;
    source.clear();
    loaded.clear();
  }
  // The source and successive receiver are both destroyed here.
  return powerset_parser_literal_membership(snapshot, open_outer_faces);
}

/*!
  \brief Check powerset closed codec literal consecutive records.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001431
  @verifies PPL-SPEC-001432
*/
bool powerset_closed_codec_literal_consecutive_records() {
  return powerset_parser_consecutive_literal_records<C_Polyhedron>(false);
}
/*!
  \brief Check powerset nnc codec literal consecutive records.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001431
  @verifies PPL-SPEC-001432
*/
bool powerset_nnc_codec_literal_consecutive_records() {
  return powerset_parser_consecutive_literal_records<NNC_Polyhedron>(true);
}

// Every failed receiver is new and is destroyed without any subsequent query.
// No unchanged-state or reuse guarantee is assumed for ascii_load(false).
/* @verifies PPL-SPEC-001431
   @verifies PPL-SPEC-001432 */
template <typename PH>
bool powerset_parser_rejects_fresh(const std::string& text) {
  Pointset_Powerset<PH> failed_receiver(3, UNIVERSE);
  std::istringstream input(text);
  return !failed_receiver.ascii_load(input);
}

/* @verifies PPL-SPEC-001431
   @verifies PPL-SPEC-001432 */
template <typename PH>
std::array<std::string, 2> powerset_parser_disjunct_records(bool open_outer_faces) {
  const auto source = powerset_parser_literal_segments<PH>(open_outer_faces);
  std::array<std::string, 2> records;
  auto position = source.begin();
  for (decltype(records)::size_type i = 0; i < records.size(); ++i) {
    if (position == source.end())
      return {};
    std::ostringstream output;
    position->pointset().ascii_dump(output);
    records.at(i) = output.str();
    ++position;
  }
  if (position != source.end())
    return {};
  return records;
}

/* @verifies PPL-SPEC-001431
   @verifies PPL-SPEC-001432 */
template <typename PH>
bool powerset_parser_bad_header(unsigned field, bool open_outer_faces) {
  const auto children = powerset_parser_disjunct_records<PH>(open_outer_faces);
  if (children[0].empty() || children[1].empty())
    return false;
  const std::string payload = children[0] + children[1];
  const std::array<std::array<std::string, 3>, 4> invalid_headers = {{
    {{"", "WRONG_SIZE", "WRONG_SIZE 2 space_dim 2\n" + payload}},
    {{"size", "size NOT_A_COUNT", "size NOT_A_COUNT space_dim 2\n" + payload}},
    {{"size 2", "size 2 WRONG_DIMENSION",
      "size 2 WRONG_DIMENSION 2\n" + payload}},
    {{"size 2 space_dim", "size 2 space_dim NOT_A_DIMENSION",
      "size 2 space_dim NOT_A_DIMENSION\n" + payload}}
  }};
  for (const auto& text : invalid_headers.at(field))
    if (!powerset_parser_rejects_fresh<PH>(text))
      return false;
  return true;
}

/* @verifies PPL-SPEC-001431
   @verifies PPL-SPEC-001432 */
template <unsigned Field>
bool powerset_parser_bad_header_both_topologies() {
  return powerset_parser_bad_header<C_Polyhedron>(Field, false)
    && powerset_parser_bad_header<NNC_Polyhedron>(Field, true);
}

/*!
  \brief Check powerset codec rejects missing or unknown size label.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001431
  @verifies PPL-SPEC-001432
*/
bool powerset_codec_rejects_missing_or_unknown_size_label() {
  return powerset_parser_bad_header_both_topologies<0>();
}
/*!
  \brief Check powerset codec rejects missing or nonnumeric size.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001431
  @verifies PPL-SPEC-001432
*/
bool powerset_codec_rejects_missing_or_nonnumeric_size() {
  return powerset_parser_bad_header_both_topologies<1>();
}
/*!
  \brief Check powerset codec rejects missing or unknown dimension label.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001431
  @verifies PPL-SPEC-001432
*/
bool powerset_codec_rejects_missing_or_unknown_dimension_label() {
  return powerset_parser_bad_header_both_topologies<2>();
}
/*!
  \brief Check powerset codec rejects missing or nonnumeric dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001431
  @verifies PPL-SPEC-001432
*/
bool powerset_codec_rejects_missing_or_nonnumeric_dimension() {
  return powerset_parser_bad_header_both_topologies<3>();
}

/* @verifies PPL-SPEC-001431
   @verifies PPL-SPEC-001432 */
template <typename PH>
bool powerset_parser_missing_disjuncts(bool open_outer_faces) {
  const auto children = powerset_parser_disjunct_records<PH>(open_outer_faces);
  if (children[0].empty() || children[1].empty())
    return false;
  const std::string header = "size 2\nspace_dim 2\n";
  return powerset_parser_rejects_fresh<PH>(header)
    && powerset_parser_rejects_fresh<PH>(header + children[0]);
}
/*!
  \brief Check powerset codec rejects missing required disjuncts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001431
  @verifies PPL-SPEC-001432
*/
bool powerset_codec_rejects_missing_required_disjuncts() {
  return powerset_parser_missing_disjuncts<C_Polyhedron>(false)
    && powerset_parser_missing_disjuncts<NNC_Polyhedron>(true);
}

// A polyhedron dump ends with the required sat_g matrix. Its final token
// is either a required column count or a required matrix bit, never optional
// whitespace. Removing that entire token makes the disjunct incomplete.
/* @verifies PPL-SPEC-001431
   @verifies PPL-SPEC-001432 */
std::string powerset_parser_without_required_final_token(const std::string& text) {
  std::string::size_type end = text.size();
  while (end != 0 && std::isspace(static_cast<unsigned char>(text.at(end-1))))
    --end;
  while (end != 0 && !std::isspace(static_cast<unsigned char>(text.at(end-1))))
    --end;
  return text.substr(0, end);
}
/* @verifies PPL-SPEC-001431
   @verifies PPL-SPEC-001432 */
template <typename PH>
bool powerset_parser_incomplete_disjuncts(bool open_outer_faces) {
  const auto children = powerset_parser_disjunct_records<PH>(open_outer_faces);
  if (children[0].empty() || children[1].empty())
    return false;
  const std::string header = "size 2\nspace_dim 2\n";
  return powerset_parser_rejects_fresh<PH>(header + "INVALID_DISJUNCT")
    && powerset_parser_rejects_fresh<PH>(
      header + powerset_parser_without_required_final_token(children[0]))
    && powerset_parser_rejects_fresh<PH>(
      header + children[0] + powerset_parser_without_required_final_token(children[1]));
}
/*!
  \brief Check powerset codec rejects incomplete required disjunct records.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001431
  @verifies PPL-SPEC-001432
*/
bool powerset_codec_rejects_incomplete_required_disjunct_records() {
  return powerset_parser_incomplete_disjuncts<C_Polyhedron>(false)
    && powerset_parser_incomplete_disjuncts<NNC_Polyhedron>(true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(polyhedral_powerset_memory_queries_on_bottom_and_top);
  DO_TEST(box_powerset_memory_queries_on_bottom_and_top);
  DO_TEST(powerset_closed_codec_snapshots_own_disjuncts_after_source_mutation);
  DO_TEST(powerset_open_unbounded_codec_keeps_strict_faces_and_free_axes);
  DO_TEST(powerset_valid_codec_replaces_dimensions_empty_and_zero_dimensional_states);
  DO_TEST(powerset_machine_and_diagnostic_streams_preserve_owned_literal_models);
  DO_TEST(powerset_closed_codec_literal_consecutive_records);
  DO_TEST(powerset_nnc_codec_literal_consecutive_records);
  DO_TEST(powerset_codec_rejects_missing_or_unknown_size_label);
  DO_TEST(powerset_codec_rejects_missing_or_nonnumeric_size);
  DO_TEST(powerset_codec_rejects_missing_or_unknown_dimension_label);
  DO_TEST(powerset_codec_rejects_missing_or_nonnumeric_dimension);
  DO_TEST(powerset_codec_rejects_missing_required_disjuncts);
  DO_TEST(powerset_codec_rejects_incomplete_required_disjunct_records);
END_MAIN

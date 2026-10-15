/* Test Pointset_Powerset<PH>::total_memory_in_bytes().
        Pointset_Powerset<PH>::external_memory_in_bytes().
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <sstream>

namespace {

// Powerset of C polyhedra: total_memory_in_bytes() and
// external_memory_in_bytes().
bool
test01() {
  Pointset_Powerset<C_Polyhedron> c_ps(1, EMPTY);

  bool ok = c_ps.is_bottom();

  c_ps.add_disjunct(C_Polyhedron(1, UNIVERSE));

  bool ok1 = c_ps.is_top();

  c_ps.total_memory_in_bytes();
  c_ps.external_memory_in_bytes();

  return ok && ok1;
}

// Powerset of boxes: total_memory_in_bytes() and external_memory_in_bytes().
bool
test02() {
  Pointset_Powerset<TBox> pps_box(1, EMPTY);

  bool ok = pps_box.is_bottom();

  pps_box.add_disjunct(TBox(1, UNIVERSE));

  bool ok1 = pps_box.is_top();

  pps_box.total_memory_in_bytes();
  pps_box.external_memory_in_bytes();

  return ok && ok1;
}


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
bool powerset_valid_codec_replaces_dimensions_empty_and_zero_dimensional_states() {
  return powerset_codec_dimension_replacement<C_Polyhedron>()
    && powerset_codec_dimension_replacement<NNC_Polyhedron>();
}
class Powerset_Diagnostic_Capture {
  std::streambuf* previous;
public:
  explicit Powerset_Diagnostic_Capture(std::ostream& output)
    : previous(std::cerr.rdbuf(output.rdbuf())) { }
  ~Powerset_Diagnostic_Capture() { std::cerr.rdbuf(previous); }
};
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
bool powerset_machine_and_diagnostic_streams_preserve_owned_literal_models() {
  return powerset_codec_stream_overloads<C_Polyhedron>()
    && powerset_codec_stream_overloads<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(powerset_closed_codec_snapshots_own_disjuncts_after_source_mutation);
  DO_TEST(powerset_open_unbounded_codec_keeps_strict_faces_and_free_axes);
  DO_TEST(powerset_valid_codec_replaces_dimensions_empty_and_zero_dimensional_states);
  DO_TEST(powerset_machine_and_diagnostic_streams_preserve_owned_literal_models);
END_MAIN

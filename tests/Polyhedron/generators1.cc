/* Test the construction of a polyhedron using generators.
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
#include <utility>
#include <string>
#include <vector>
#include <sstream>

namespace Parma_Polyhedra_Library {

/* @verifies PPL-SPEC-000427 */
struct Generator_System_Test_Access {
  /* @verifies PPL-SPEC-000427 */
  static bool simplify(Generator_System& generators) {
    if (!generators.OK() || generators.num_pending_rows() != 0) {
      return false;
    }
    generators.simplify();
    return generators.OK() && generators.num_pending_rows() == 0;
  }
};

} // namespace Parma_Polyhedra_Library

namespace {

/*!
 * @verifies PPL-SPEC-001327
 */
bool
normalize_negative_point_divisor() {
  Variable x(0);
  Variable y(1);

  Generator_System gs;
  gs.insert(point(x + y, -1));

  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph ***");

  Constraint_System cs = ph.constraints();

  C_Polyhedron known_result(2);
  known_result.add_constraint(x == -1);
  known_result.add_constraint(y == -1);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph constraints ***");
  print_generators(ph, "*** ph generators ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
inconsistent_constraints_export_empty_generator_system() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x + y >= 2);
  cs.insert(x + y <= 1);

  C_Polyhedron known_result(cs);

  const Generator_System& gs = known_result.generators();

  print_generators(gs, "*** gs ***");

  C_Polyhedron ph(gs);

  bool ok = (gs.space_dimension() == known_result.space_dimension()
             && gs.begin() == gs.end()
             && ph == known_result);

  print_generators(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
empty_and_zero_dimensional_generator_exports() {
  Variable A(0);

  C_Polyhedron ph1(2, EMPTY);

  C_Polyhedron ph2(0);

  C_Polyhedron ph3(2);
  ph3.add_constraint(A >= 1);
  ph3.add_constraint(A <= -1);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");
  print_generators(ph3, "*** ph3 ***");

  Generator_System gs1 = ph1.generators();
  Generator_System gs2 = ph2.generators();
  Generator_System gs3 = ph3.generators();

  Generator_System known_result2;
  known_result2.insert(point());

  bool ok = (gs1.begin() == gs1.end()
             && C_Polyhedron(gs2) == C_Polyhedron(known_result2)
             && gs3.begin() == gs3.end());

  print_generators(gs1, "*** gs1 ***");
  print_generators(gs2, "*** gs2 ***");
  print_generators(gs3, "*** gs3 ***");

  return ok;
}

/*!
  \brief Check construct from const empty generator system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000196
*/
bool
construct_from_const_empty_generator_system() {
  const Generator_System gs;

  C_Polyhedron ph(gs);

  C_Polyhedron known_result(0, EMPTY);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
construct_from_const_singleton_generator_export() {
  Generator_System gs1;
  gs1.insert(point());

  C_Polyhedron ph1(gs1);
  C_Polyhedron known_result(ph1);

  print_generators(ph1, "*** ph1 ***");

  const Generator_System gs2 = ph1.generators();

  C_Polyhedron ph2(gs2);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** ph2 ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
generator_export_roundtrips_pending_quadrant_constraints() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.generators();
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(B >= 0);

  C_Polyhedron known_result(ph1);

  Generator_System gs = ph1.generators();
  C_Polyhedron ph2(gs);

  bool ok = (ph2 == known_result);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");
  print_generators(gs, "*** gs ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
generator_export_roundtrips_pending_quadrant_rays() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point());
  ph1.constraints();
  ph1.add_generator(ray(A));
  ph1.add_generator(ray(B));

  C_Polyhedron known_result(ph1);

  Generator_System gs = ph1.generators();
  C_Polyhedron ph2(gs);

  bool ok = (ph2 == known_result);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");
  print_generators(gs, "*** gs ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
exported_generators_accept_independent_redundant_points() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  ph.add_generator(ray(A));
  ph.add_generator(ray(B));

  print_generators(ph, "*** ph ***");

  Generator_System gs = ph.generators();
  gs.insert(point(A));
  gs.insert(point(B));

  print_generators(gs, "*** gs ***");

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);

  return C_Polyhedron(gs) == known_result;
}

/*!
  \brief Check representation selected origins.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000186
  @verifies PPL-SPEC-000196
*/
bool
representation_selected_origins() {
  for (Representation rep : {DENSE, SPARSE}) {
    const Generator points[] = {Generator::point(rep), point(rep)};
    for (const Generator& g : points) {
      if (!g.is_point() || g.space_dimension() != 0
          || g.divisor() != 1 || g.representation() != rep || !g.OK())
        return false;
    }
    const Generator closures[] = {
      Generator::closure_point(rep), closure_point(rep)};
    for (const Generator& g : closures) {
      if (!g.is_closure_point() || g.space_dimension() != 0
          || g.divisor() != 1 || g.representation() != rep || !g.OK())
        return false;
    }
  }
  return true;
}

/*!
  \brief Check representation selected integer points.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000186
  @verifies PPL-SPEC-000196
*/
bool
representation_selected_integer_points() {
  const Variable A(0), B(1), C(2);
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression expression(2*A - 3*B + 11,
                                 rep == DENSE ? SPARSE : DENSE);
    expression.set_space_dimension(3);
    const Linear_Expression original(expression);
    const Generator points[] = {
      Generator::point(expression, rep), point(expression, rep)};
    const Generator closures[] = {
      Generator::closure_point(expression, rep), closure_point(expression, rep)};
    for (const Generator& g : points) {
      if (!g.is_point() || g.space_dimension() != 3
          || g.coefficient(A) != 2*g.divisor()
          || g.coefficient(B) != -3*g.divisor() || g.coefficient(C) != 0
          || g.representation() != rep || !g.OK())
        return false;
    }
    for (const Generator& g : closures) {
      if (!g.is_closure_point() || g.space_dimension() != 3
          || g.coefficient(A) != 2*g.divisor()
          || g.coefficient(B) != -3*g.divisor() || g.coefficient(C) != 0
          || g.representation() != rep || !g.OK())
        return false;
    }
    if (!expression.is_equal_to(original) || !expression.OK())
      return false;
  }
  return true;
}

/*!
  \brief Check representation selected half open generator segment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000186
  @verifies PPL-SPEC-000196
*/
bool
representation_selected_half_open_generator_segment() {
  const Variable A(0), B(1), C(2);
  for (Representation rep : {DENSE, SPARSE}) {
    Generator_System gs;
    gs.insert(closure_point(Linear_Expression(0*C), rep));
    gs.insert(point(Linear_Expression(2*A - 3*B + 0*C), rep));
    const NNC_Polyhedron actual(gs);
    NNC_Polyhedron expected(3);
    // t*(2,-3,0), 0<t<=1, is defined by these four literal constraints.
    expected.add_constraint(3*A + 2*B == 0);
    expected.add_constraint(C == 0);
    expected.add_constraint(A > 0);
    expected.add_constraint(A <= 2);
    if (actual != expected || !actual.OK() || !expected.OK())
      return false;
  }
  return true;
}

/*!
  \brief Check generator system representation preserves rational halfplane.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000186
  @verifies PPL-SPEC-000196
*/
bool
generator_system_representation_preserves_rational_halfplane() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron expected(3);
  expected.add_constraint(2*A >= 1);
  expected.add_constraint(3*B == -1);
  for (Representation initial : {DENSE, SPARSE}) {
    Generator_System source(initial);
    if (!source.empty() || source.begin() != source.end() || !source.OK())
      return false;
    source.insert(point(3*A - 2*B, 6));
    source.insert(ray(A));
    source.insert(line(C));
    const Generator_System saved(source);
    const Representation other = initial == DENSE ? SPARSE : DENSE;
    for (Representation rep : {initial, other, other, initial}) {
      source.set_representation(rep);
      if (source.representation() != rep || source.space_dimension() != 3
          || source.empty() || !source.OK() || C_Polyhedron(source) != expected)
        return false;
      unsigned points = 0, rays = 0, lines = 0;
      for (const Generator& row : source) {
        if (row.representation() != rep || row.space_dimension() != 3
            || !row.OK())
          return false;
        points += row.is_point();
        rays += row.is_ray();
        lines += row.is_line();
      }
      if (points != 1 || rays != 1 || lines != 1)
        return false;
    }
    if (saved.representation() != initial || !saved.OK()
        || C_Polyhedron(saved) != expected)
      return false;
  }
  return true;
}

/*!
  \brief Check generator system conversion preserves open segment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000186
  @verifies PPL-SPEC-000196
*/
bool
generator_system_conversion_preserves_open_segment() {
  const Variable A(0), B(1);
  NNC_Polyhedron expected(2);
  expected.add_constraint(A > 0);
  expected.add_constraint(A < 3);
  expected.add_constraint(2*B == 1);
  for (Representation initial : {DENSE, SPARSE}) {
    Generator_System donor(initial);
    donor.insert(closure_point(B, 2));
    donor.insert(closure_point(6*A + B, 2));
    donor.insert(point(3*A + B, 2));
    const Representation other = initial == DENSE ? SPARSE : DENSE;
    Generator_System copy(donor, other);
    donor.clear();
    donor.insert(point());
    copy.set_representation(initial);
    if (copy.representation() != initial || copy.space_dimension() != 2
        || !copy.OK() || NNC_Polyhedron(copy) != expected
        || donor.space_dimension() != 0 || !donor.OK())
      return false;
    unsigned points = 0, closures = 0;
    for (const Generator& row : copy) {
      if (row.representation() != initial || row.space_dimension() != 2)
        return false;
      points += row.is_point();
      closures += row.is_closure_point();
    }
    if (points != 1 || closures != 2)
      return false;
  }
  return true;
}

/*!
  \brief Check generator iterator assignment rebinds topology and position.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000199
*/
bool
generator_iterator_assignment_rebinds_topology_and_position() {
  const Variable A(0), B(1), D(3);
  Generator_System first(DENSE);
  first.insert(closure_point(0*A + 0*B));
  first.insert(point(A));
  first.insert(ray(B));
  Generator_System second(SPARSE);
  second.insert(point(7*D, 3));
  Generator_System::const_iterator assigned;
  unsigned rows = 0;
  for (Generator_System::const_iterator i = first.begin();
       i != first.end(); ++i) {
    if (&(assigned = i) != &assigned || assigned != i
        || &*assigned != assigned.operator->()
        || !assigned->is_equal_to(*i))
      return false;
    const Generator_System::const_iterator& alias = assigned;
    assigned = alias;
    if (assigned != i)
      return false;
    Generator_System::const_iterator next = assigned;
    const Generator_System::const_iterator previous = next++;
    if (previous != i)
      return false;
    ++assigned;
    if (assigned != next)
      return false;
    ++rows;
  }
  if (rows != 3)
    return false;
  assigned = second.begin();
  if (!assigned->is_point() || assigned->space_dimension() != 4
      || 3*assigned->coefficient(D) != 7*assigned->divisor()
      || assigned->coefficient(A) != 0)
    return false;
  ++assigned;
  if (assigned != second.end())
    return false;
  assigned = first.end();
  return assigned == first.end() && first.OK() && second.OK();
}


/* @verifies PPL-SPEC-000188 */
Generator
literal_shift_generator(Generator::Type kind, const Linear_Expression& e,
                        Representation representation) {
  switch (kind) {
  case Generator::POINT: return point(e, 6, representation);
  case Generator::CLOSURE_POINT: return closure_point(e, 6, representation);
  case Generator::RAY: return ray(e, representation);
  case Generator::LINE: return line(e, representation);
  }
  throw std::logic_error("unexpected generator kind");
}

/*!
  \brief Check generator interior shift preserves coordinates and kind.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000188
*/
bool
generator_interior_shift_preserves_coordinates_and_kind() {
  const Variable x(0), y(1), z(2), w(3), v(4);
  for (Representation representation : {DENSE, SPARSE}) {
    for (Generator::Type kind : {Generator::POINT, Generator::CLOSURE_POINT,
                                  Generator::RAY, Generator::LINE}) {
      const Generator original
        = literal_shift_generator(kind, 2*x - 3*y + 6*z, representation);
      Generator actual(original);
      actual.shift_space_dimensions(y, 2);
      const Generator expected
        = literal_shift_generator(kind, 2*x - 3*w + 6*v, representation);
      if (actual != expected || actual.space_dimension() != 5
          || actual.type() != kind || actual.coefficient(y) != 0
          || actual.coefficient(z) != 0 || !actual.OK() || !original.OK())
        return false;
      if (original != literal_shift_generator(kind, 2*x - 3*y + 6*z,
                                               representation))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check generator tail and zero shifts preserve endpoint kind.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000188
*/
bool
generator_tail_and_zero_shifts_preserve_endpoint_kind() {
  const Variable x(0), y(1), z(2), w(3);
  for (Representation representation : {DENSE, SPARSE}) {
    for (Generator::Type kind : {Generator::POINT, Generator::CLOSURE_POINT,
                                  Generator::RAY, Generator::LINE}) {
      Generator actual
        = literal_shift_generator(kind, 2*x - 3*y + 6*z, representation);
      const Generator saved(actual);
      actual.shift_space_dimensions(x, 0);
      if (actual != saved || !actual.OK()) return false;
      actual.shift_space_dimensions(w, 1);
      const Generator expected
        = literal_shift_generator(kind, 2*x - 3*y + 6*z + 0*w, representation);
      if (actual != expected || actual.space_dimension() != 4
          || actual.type() != kind || actual.coefficient(w) != 0 || !actual.OK())
        return false;
      // The epsilon coordinate of a closure point stays outside the
      // newly appended ambient coordinate.
      if (kind == Generator::POINT || kind == Generator::CLOSURE_POINT)
        if (actual.divisor() != 6) return false;
    }
  }
  return true;
}

/*!
  \brief Check generator cropping distinguishes collapsed directions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000189
*/
bool
generator_cropping_distinguishes_collapsed_directions() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Variables_Set remove_xz(x); remove_xz.insert(z);
    for (Generator::Type kind : {Generator::POINT, Generator::CLOSURE_POINT}) {
      Generator actual
        = literal_shift_generator(kind, 2*x - 3*y + 6*z, representation);
      if (!actual.remove_space_dimensions(remove_xz)
          || actual != literal_shift_generator(kind, -3*x, representation)
          || actual.type() != kind || actual.space_dimension() != 1
          || !actual.OK()) return false;
    }
    for (Generator::Type kind : {Generator::RAY, Generator::LINE}) {
      Generator actual
        = literal_shift_generator(kind, 2*x + 0*y, representation);
      const Generator saved(actual);
      if (actual.remove_space_dimensions(Variables_Set(x))
          || !actual.is_point() || actual != point(0*x, representation)
          || actual.space_dimension() != 1 || !actual.OK() || !saved.OK())
        return false;
    }
  }
  return true;
}

/*!
  \brief Check real generator dumps replace nnc and closed state.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000192
*/
bool
real_generator_dumps_replace_nnc_and_closed_state() {
  const Variable x(0), y(1);
  for (Representation representation : {DENSE, SPARSE}) {
    for (Generator::Type kind : {Generator::POINT, Generator::RAY,
                                  Generator::LINE}) {
      const Generator original
        = literal_shift_generator(kind, 2*x - 3*y, representation);
      std::ostringstream dump; original.ascii_dump(dump);
      const std::string original_dump = dump.str();
      const Representation other = representation == DENSE ? SPARSE : DENSE;
      Generator actual = closure_point(7*x - 11*y, 5, other);
      std::istringstream input(original_dump);
      if (!actual.ascii_load(input) || actual != original
          || actual.type() != kind || actual.space_dimension() != 2
          || !actual.OK()) return false;
      const Generator boundary = closure_point(2*x - 3*y, 6, representation);
      std::ostringstream boundary_dump; boundary.ascii_dump(boundary_dump);
      std::istringstream second_input(boundary_dump.str());
      if (!actual.ascii_load(second_input) || actual != boundary
          || !actual.is_closure_point() || actual.space_dimension() != 2
          || actual.divisor() != 6 || !actual.OK()) return false;
      std::ostringstream after; original.ascii_dump(after);
      if (after.str() != original_dump || !original.OK()) return false;
    }
  }
  return true;
}


/*!
  \brief Check closure point negative divisors normalize literal rational
  coordinates.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000183
*/
bool closure_point_negative_divisors_normalize_literal_rational_coordinates() {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression expression(7*A-11*B+0*C, representation), saved(expression);
    const Generator value = closure_point(expression, -6, representation);
    if (!value.OK() || !value.is_closure_point() || value.space_dimension() != 3
        || value.divisor() <= 0 || 6*value.coefficient(A) != -7*value.divisor()
        || 6*value.coefficient(B) != 11*value.divisor() || value.coefficient(C) != 0
        || !expression.is_equal_to(saved)) return false;
    const Generator opposite = closure_point(-7*A+11*B+0*C, 6, representation);
    if (!value.is_equivalent_to(opposite)) return false;
  }
  return true;
}
/*!
  \brief Check generator equivalence respects ambient dimensions kind and
  oriented scaling.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000191
*/
bool generator_equivalence_respects_ambient_dimensions_kind_and_oriented_scaling() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    const auto other = representation == DENSE ? SPARSE : DENSE;
    for (const Generator& original : {point(2*A-B, 3, representation),
         closure_point(2*A-B, 3, representation), ray(2*A-B, representation),
         line(2*A-B, representation)}) {
      const Generator larger(original, dimension_type(3), other);
      if (original.is_equivalent_to(larger) || larger.is_equivalent_to(original)
          || !original.OK() || !larger.OK()) return false;
      const Generator copied(original, other);
      if (!original.is_equivalent_to(copied) || !copied.is_equivalent_to(original)) return false;
    }
    const Generator forward = ray(2*A-B, representation);
    const Generator reversed = ray(-2*A+B, other);
    if (forward.is_equivalent_to(reversed)
        || !forward.is_equivalent_to(ray(6*A-3*B, other))
        || !line(2*A-B, representation).is_equivalent_to(line(-6*A+3*B, other))
        || point(2*A-B, 3, representation).is_equivalent_to(
             closure_point(2*A-B, 3, other))) return false;
  }
  return true;
}
/*!
  \brief Check negative divisor closure points form literal half open
  segments.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001320
*/
bool negative_divisor_closure_points_form_literal_half_open_segments() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    Generator_System generators(representation);
    generators.insert(closure_point(2*A+B, -2, representation));
    generators.insert(point(6*A-B, 2, representation));
    const NNC_Polyhedron actual(generators);
    NNC_Polyhedron expected(2);
    expected.add_constraint(A > -1); expected.add_constraint(A <= 3);
    expected.add_constraint(2*B == -1);
    if (actual != expected || !actual.OK() || !generators.OK()) return false;
    NNC_Polyhedron closed(actual); closed.topological_closure_assign();
    NNC_Polyhedron expected_closed(2);
    expected_closed.add_constraint(A >= -1); expected_closed.add_constraint(A <= 3);
    expected_closed.add_constraint(2*B == -1);
    if (closed != expected_closed || actual != expected) return false;
  }
  return true;
}

/* @verifies PPL-SPEC-000192 */
template <typename Row, typename Fresh>
bool every_incomplete_literal_row_dump(const Row& source, Fresh fresh) {
  std::ostringstream dump; source.ascii_dump(dump);
  std::istringstream tokenizer(dump.str());
  std::vector<std::string> tokens;
  for (std::string token; tokenizer >> token; ) tokens.push_back(token);
  if (tokens.empty() || !source.OK()) return false;
  std::string complete;
  for (const auto& token : tokens) complete += token + " ";
  Row restored = fresh();
  std::istringstream input(complete + " literal_row_boundary_sentinel");
  std::string sentinel, extra;
  if (!restored.ascii_load(input) || !restored.OK()
      || !restored.is_equivalent_to(source)
      || !(input >> sentinel) || sentinel != "literal_row_boundary_sentinel"
      || (input >> extra)) return false;
  std::string prefix;
  for (const auto& token : tokens) {
    Row rejected = fresh();
    std::istringstream interrupted(prefix);
    if (rejected.ascii_load(interrupted)) return false;
    // No reads of the failed result: only destruction follows this scope.
    prefix += token + " ";
  }
  return source.OK();
}

/*!
  \brief Check generator authentic token prefixes reject interrupted signed
  rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000192
*/
bool generator_authentic_token_prefixes_reject_interrupted_signed_rows() {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    const auto fresh = [=]() { return point(representation); };
    for (const Generator& source : {point(-7*A+11*B+0*C, 6, representation),
         closure_point(7*A-11*B+0*C, -6, representation),
         ray(-7*A+11*B+0*C, representation), line(-7*A+11*B+0*C, representation)}) {
      if (!every_incomplete_literal_row_dump(source, fresh)) return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001579
   @verifies PPL-SPEC-001580
   @verifies PPL-SPEC-001581
   @verifies PPL-SPEC-001582 */
bool
generator_metric(unsigned metric,
                 Checked_Number<mpq_class, Extended_Number_Policy>& result,
                 const Generator& left, const Generator& right,
                 Rounding_Dir direction) {
  if (metric == 0)
    return rectilinear_distance_assign(result, left, right, direction);
  if (metric == 1)
    return euclidean_distance_assign(result, left, right, direction);
  return l_infinity_distance_assign(result, left, right, direction);
}

/*!
  \brief Check generator metrics reject directions and different ambient
  dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
*/
bool
generator_metrics_reject_directions_and_different_ambient_dimensions() {
  const Variable A(0), B(1);
  const std::array<unsigned, 3> expected = {{7, 5, 4}};
  for (Representation representation : {DENSE, SPARSE}) {
    const Generator origin(point(0*A + 0*B, 1, representation));
    const Generator other(closure_point(3*A + 4*B, 1, representation));
    const Generator one_dimensional(point(A, 1, representation));
    for (unsigned metric = 0; metric != expected.size(); ++metric) {
      Checked_Number<mpq_class, Extended_Number_Policy> result(19, ROUND_NOT_NEEDED);
      if (!generator_metric(metric, result, origin, other, ROUND_UP)
          || result.raw_value() != expected[metric])
        return false;
      if (generator_metric(metric, result, origin, one_dimensional, ROUND_UP)
          || generator_metric(metric, result, one_dimensional, origin, ROUND_UP))
        return false;
      for (const Generator& direction : {ray(A + B, representation),
                                        line(A - B, representation)}) {
        if (generator_metric(metric, result, origin, direction, ROUND_UP)
            || generator_metric(metric, result, direction, other, ROUND_UP))
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check generator metrics zero dimensional points have zero distance.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
*/
bool
generator_metrics_zero_dimensional_points_have_zero_distance() {
  for (Representation representation : {DENSE, SPARSE}) {
    const std::array<Generator, 2> origins
      = {{point(representation), closure_point(representation)}};
    for (const Generator& left : origins) {
      for (const Generator& right : origins) {
        for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
          for (unsigned metric = 0; metric != 3; ++metric) {
            Checked_Number<mpq_class, Extended_Number_Policy> result(19, ROUND_NOT_NEEDED);
            if (!generator_metric(metric, result, left, right, direction)
                || result.raw_value() != 0)
              return false;
          }
        }
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000427 */
bool
simplified_generator_kinds_are_valid(const Generator_System& generators,
                                    dimension_type expected_lines,
                                    dimension_type expected_rays) {
  dimension_type lines = 0;
  dimension_type rays = 0;
  for (const auto& generator : std::as_const(generators)) {
    if (!generator.OK()) {
      return false;
    }
    lines += generator.is_line();
    rays += generator.is_ray();
  }
  return lines == expected_lines && rays == expected_rays;
}

/*!
  \brief Check private generator simplification removes dependent lines and
  zero rays.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000427
*/
bool
private_generator_simplification_removes_dependent_lines_and_zero_rays() {
  const Variable A(0), B(1);
  const C_Polyhedron expected(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Generator_System generators(representation);
    generators.insert(point(A + 2*B));
    generators.insert(line(A));
    generators.insert(line(B));
    generators.insert(line(A + B));
    generators.insert(ray(A + B));
    if (C_Polyhedron(generators) != expected) {
      return false;
    }
    const Generator_System source(generators);
    if (!Generator_System_Test_Access::simplify(generators)
        || generators.space_dimension() != 2
        || !simplified_generator_kinds_are_valid(generators, 2, 0)
        || C_Polyhedron(generators) != expected
        || C_Polyhedron(source) != expected) {
      return false;
    }
    if (!Generator_System_Test_Access::simplify(generators)
        || !simplified_generator_kinds_are_valid(generators, 2, 0)
        || C_Polyhedron(generators) != expected) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check private generator simplification preserves a strict halfplane.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000427
*/
bool
private_generator_simplification_preserves_a_strict_halfplane() {
  const Variable A(0), B(1);
  NNC_Polyhedron expected(2);
  expected.add_constraint(A > 0);
  for (Representation representation : {DENSE, SPARSE}) {
    Generator_System generators(representation);
    generators.insert(closure_point(0*A + 0*B));
    generators.insert(point(A + B));
    generators.insert(line(B));
    generators.insert(line(2*B));
    generators.insert(ray(B));
    generators.insert(ray(A + B));
    if (NNC_Polyhedron(generators) != expected) {
      return false;
    }
    const Generator_System source(generators);
    if (!Generator_System_Test_Access::simplify(generators)
        || generators.space_dimension() != 2
        || !simplified_generator_kinds_are_valid(generators, 1, 1)
        || NNC_Polyhedron(generators) != expected
        || NNC_Polyhedron(source) != expected) {
      return false;
    }
    if (!Generator_System_Test_Access::simplify(generators)
        || !simplified_generator_kinds_are_valid(generators, 1, 1)
        || NNC_Polyhedron(generators) != expected) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check private generator simplification preserves empty and zero
  dimensional systems.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000427
*/
bool
private_generator_simplification_preserves_empty_and_zero_dimensional_systems() {
  for (Representation representation : {DENSE, SPARSE}) {
    for (dimension_type dimension : {dimension_type(0), dimension_type(2)}) {
      Generator_System empty(representation);
      empty.set_space_dimension(dimension);
      if (!Generator_System_Test_Access::simplify(empty)
          || empty.space_dimension() != dimension
          || empty.begin() != empty.end()
          || C_Polyhedron(empty) != C_Polyhedron(dimension, EMPTY)) {
        return false;
      }
    }
    Generator_System origin(point(), representation);
    if (!Generator_System_Test_Access::simplify(origin)
        || origin.space_dimension() != 0
        || !simplified_generator_kinds_are_valid(origin, 0, 0)
        || C_Polyhedron(origin) != C_Polyhedron(0)) {
      return false;
    }
  }
  return true;
}

} // namespace


namespace {

/* @verifies PPL-SPEC-001320 */
Generator
point_exported_from_nnc_singleton(dimension_type dim, int first) {
  NNC_Polyhedron singleton(dim);
  for (dimension_type i = 0; i < dim; ++i)
    singleton.add_constraint(Variable(i) == (i == 0 ? first : 0));
  const Generator_System& generators = singleton.generators();
  for (auto& element : generators)
    if (element.is_point()) return element;
  // A nonempty singleton necessarily has a point generator.
  throw std::logic_error("no point generator for a literal singleton");
}

/*!
  \brief Check closed and nnc singleton points are equivalent in both orders.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000191
*/
bool
closed_and_nnc_singleton_points_are_equivalent_in_both_orders() {
  const Variable A(0);
  for (dimension_type dim : {1U, 3U})
    for (int coordinate : {-1, 0, 1})
      for (Representation left : {DENSE, SPARSE})
        for (Representation right : {DENSE, SPARSE}) {
          Generator closed = point(coordinate*A + 0*Variable(dim-1), 1, left);
          Generator nnc = point_exported_from_nnc_singleton(dim, coordinate);
          nnc.set_representation(right);
          const Generator saved_closed(closed), saved_nnc(nnc);
          if (!closed.OK() || !nnc.OK() || !closed.is_point() || !nnc.is_point()
              || closed.space_dimension() != dim || nnc.space_dimension() != dim
              || !closed.is_equivalent_to(nnc) || !nnc.is_equivalent_to(closed)
              || !closed.is_equal_to(saved_closed) || !nnc.is_equal_to(saved_nnc)) {
            nout << "closed/NNC singleton equivalence: dim=" << dim
                 << ", coordinate=" << coordinate << '\n';
            return false;
          }
        }
  return true;
}

/*!
  \brief Check generator identity keeps nnc topology distinct from an extra
  coordinate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000191
*/
bool
generator_identity_keeps_nnc_topology_distinct_from_an_extra_coordinate() {
  const Variable A(0), B(1);
  for (int coordinate : {-1, 0, 1})
    for (Representation left : {DENSE, SPARSE})
      for (Representation right : {DENSE, SPARSE}) {
        Generator nnc = point_exported_from_nnc_singleton(1, coordinate);
        nnc.set_representation(left);
        const Generator closed = point(coordinate*A + B, 1, right);
        // These are valid points of different ambient spaces. The second
        // coordinate of the closed point is a real coordinate, not NNC data.
        if (!nnc.OK() || !closed.OK()
            || nnc.space_dimension() != 1 || closed.space_dimension() != 2
            || nnc.is_equal_to(closed) || closed.is_equal_to(nnc)
            || nnc.is_equivalent_to(closed) || closed.is_equivalent_to(nnc))
          return false;
      }
  return true;
}

/*!
  \brief Check ray divisors reject both orientations without changing the
  generator.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000190
*/
bool
ray_divisors_reject_both_orientations_without_changing_the_generator() {
  const Variable A(0), B(1);
  for (dimension_type dim : {1U, 3U})
    for (int orientation : {-1, 1})
      for (Representation representation : {DENSE, SPARSE}) {
        const Linear_Expression direction
          = (dim == 1 ? Linear_Expression(orientation*A)
                      : Linear_Expression(orientation*(A-2*B) + 0*Variable(dim-1)));
        const Generator actual = ray(direction, representation);
        const Generator saved(actual);
        bool rejected = false;
        try {
          (void) actual.divisor();
        }
        catch (const std::invalid_argument&) {
          rejected = true;
        }
        const Generator finite = point(direction, 3, representation);
        if (!rejected || !actual.OK() || !actual.is_ray()
            || !actual.is_equal_to(saved) || finite.divisor() <= 0)
          return false;
      }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(normalize_negative_point_divisor);
  DO_TEST(inconsistent_constraints_export_empty_generator_system);
  DO_TEST(empty_and_zero_dimensional_generator_exports);
  DO_TEST(construct_from_const_empty_generator_system);
  DO_TEST(construct_from_const_singleton_generator_export);
  DO_TEST(generator_export_roundtrips_pending_quadrant_constraints);
  DO_TEST(generator_export_roundtrips_pending_quadrant_rays);
  DO_TEST(exported_generators_accept_independent_redundant_points);
  DO_TEST(representation_selected_origins);
  DO_TEST(representation_selected_integer_points);
  DO_TEST(representation_selected_half_open_generator_segment);
  DO_TEST(generator_system_representation_preserves_rational_halfplane);
  DO_TEST(generator_system_conversion_preserves_open_segment);
  DO_TEST(generator_iterator_assignment_rebinds_topology_and_position);
  DO_TEST(generator_interior_shift_preserves_coordinates_and_kind);
  DO_TEST(generator_tail_and_zero_shifts_preserve_endpoint_kind);
  DO_TEST(generator_cropping_distinguishes_collapsed_directions);
  DO_TEST(real_generator_dumps_replace_nnc_and_closed_state);
  DO_TEST(closure_point_negative_divisors_normalize_literal_rational_coordinates);
  DO_TEST(generator_equivalence_respects_ambient_dimensions_kind_and_oriented_scaling);
  DO_TEST(negative_divisor_closure_points_form_literal_half_open_segments);
  DO_TEST(generator_authentic_token_prefixes_reject_interrupted_signed_rows);
  DO_TEST(generator_metrics_reject_directions_and_different_ambient_dimensions);
  DO_TEST(generator_metrics_zero_dimensional_points_have_zero_distance);
  DO_TEST(private_generator_simplification_removes_dependent_lines_and_zero_rays);
  DO_TEST(private_generator_simplification_preserves_a_strict_halfplane);
  DO_TEST(private_generator_simplification_preserves_empty_and_zero_dimensional_systems);
  DO_TEST(closed_and_nnc_singleton_points_are_equivalent_in_both_orders);
  DO_TEST(generator_identity_keeps_nnc_topology_distinct_from_an_extra_coordinate);
  DO_TEST(ray_divisors_reject_both_orientations_without_changing_the_generator);
END_MAIN

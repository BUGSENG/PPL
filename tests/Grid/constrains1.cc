/* Test Grid::constrains().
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

namespace {

/*!
  @verifies PPL-SPEC-001249
*/
bool
check_queries(const Grid& input, const std::array<bool, 3>& expected) {
  dimension_type dimension = 0;
  for (const bool constrained : expected) {
    const Variable var(dimension++);
    // Each query sees the original representation.  In particular, do
    // not print, compare or minimize the grid before querying it.
    Grid actual(input);
    const bool answer = actual.constrains(var);
    Grid original(input);
    Grid forgotten(input);
    forgotten.unconstrain(var);
    // Apart from the specified empty-grid convention, constraining a
    // coordinate means that forgetting it changes the represented set.
    const bool forgetting_ok = original.is_empty()
      ? answer : answer == (forgotten != original);
    const bool unchanged = actual == original;
    nout << "constrains variable " << var.id() << ": " << answer
         << ", expected " << constrained << endl;
    if (answer != constrained || !forgetting_ok || !unchanged) {
      nout << "forgetting_ok = " << forgetting_ok
           << ", unchanged = " << unchanged << endl;
      print_congruences(original, "*** grid ***");
      print_congruences(forgotten, "*** after forgetting variable ***");
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001249
*/
bool
check_representations(const Grid_Generator_System& gs,
                      const Congruence_System& cs,
                      const std::array<bool, 3>& expected) {
  enum class Form {
    GENERATORS, CONGRUENCES, MINIMAL_GENERATORS, MINIMAL_CONGRUENCES, BOTH
  };
  const std::array<Form, 5> forms
    = {{Form::GENERATORS, Form::CONGRUENCES, Form::MINIMAL_GENERATORS,
        Form::MINIMAL_CONGRUENCES, Form::BOTH}};
  for (const Form form : forms) {
    const bool from_congruences = form == Form::CONGRUENCES
      || form == Form::MINIMAL_CONGRUENCES;
    Grid input = from_congruences ? Grid(cs) : Grid(gs);
    if (form == Form::MINIMAL_GENERATORS) {
      input.minimized_grid_generators();
    }
    else if (form == Form::MINIMAL_CONGRUENCES) {
      input.minimized_congruences();
    }
    else if (form == Form::BOTH) {
      input.congruences();
    }
    nout << "representation " << static_cast<unsigned>(form) << endl;
    if (!check_queries(input, expected)) {
      return false;
    }
    // Verify the independently supplied descriptions agree, but only
    // after all queries have tested this representation.
    if (input != Grid(cs)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001249
*/
bool
axis_line_frees_exactly_its_coordinate() {
  const Variable x(0), y(1), z(2);
  const std::array<int, 3> numerators = {{1, -2, 3}};
  const std::array<dimension_type, 3> axes = {{0, 1, 2}};
  for (const dimension_type axis : axes) {
    Grid_Generator_System gs;
    gs.insert(grid_point(x - 2*y + 3*z, 2));
    gs.insert(grid_line(-3*Variable(axis)));
    Congruence_System cs;
    cs.set_space_dimension(3);
    std::array<bool, 3> expected = {{true, true, true}};
    expected[axis] = false;
    for (const dimension_type i : axes) {
      if (i != axis) {
        cs.insert((2*Variable(i) %= numerators[i]) / 0);
      }
    }
    // All real displacements in the selected axis are possible.  The
    // other two coordinates stay fixed at the shifted rational point.
    if (!check_representations(gs, cs, expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001249
*/
bool
independent_lines_free_their_real_span() {
  const Variable x(0), y(1), z(2);
  Grid_Generator_System plane;
  plane.insert(grid_point(3*z, 2));
  plane.insert(grid_line(x + y));
  plane.insert(grid_line(x - 2*y));
  Congruence_System plane_cs;
  plane_cs.insert((2*z %= 3) / 0);
  // Neither supplied line is an axis, but their real span frees x,y.
  if (!check_representations(plane, plane_cs, {{false, false, true}})) {
    return false;
  }

  Grid_Generator_System universe;
  universe.insert(grid_point(x - 2*y + 3*z, 2));
  universe.insert(grid_line(x + y));
  universe.insert(grid_line(y + z));
  universe.insert(grid_line(x + z));
  Congruence_System universe_cs;
  universe_cs.set_space_dimension(3);
  // These three independent lines span the whole three-dimensional space.
  return check_representations(universe, universe_cs,
                               {{false, false, false}});
}

/*!
  @verifies PPL-SPEC-001249
*/
bool
diagonal_line_and_periodic_parameter_still_constrain_coordinates() {
  const Variable x(0), y(1), z(2);
  Grid_Generator_System diagonal;
  diagonal.insert(grid_point(x - 2*y + 3*z, 2));
  diagonal.insert(grid_line(x + y + z));
  Congruence_System diagonal_cs;
  diagonal_cs.insert((2*x - 2*y %= 3) / 0);
  diagonal_cs.insert((2*z - 2*y %= 5) / 0);
  // Every coordinate is unbounded, but changing any one alone violates
  // a difference equality: all three coordinates are constrained.
  if (!check_representations(diagonal, diagonal_cs, {{true, true, true}})) {
    return false;
  }

  Grid_Generator_System periodic;
  periodic.insert(grid_point(-x + 2*y + 3*z, 2));
  periodic.insert(parameter(3*x, 2));
  periodic.insert(grid_line(-2*y));
  Congruence_System periodic_cs;
  periodic_cs.insert((2*x %= -1) / 3);
  periodic_cs.insert((2*z %= 3) / 0);
  // x=-1/2+3k/2 is unbounded but periodic; y is genuinely free and
  // z is fixed.  A parameter must not be mistaken for a line.
  return check_representations(periodic, periodic_cs, {{true, false, true}});
}

/*!
  @verifies PPL-SPEC-001249
*/
bool
singletons_and_latent_empty_grids_constrain_all_coordinates() {
  const Variable x(0), y(1), z(2);
  Grid_Generator_System point;
  point.insert(grid_point(x - 2*y + 3*z, 2));
  if (!check_queries(Grid(point), {{true, true, true}})
      || !check_queries(Grid(3, EMPTY), {{true, true, true}})
      || !check_queries(Grid(3), {{false, false, false}})) {
    return false;
  }
  Grid inconsistent(3);
  inconsistent.add_congruence((x %= 0) / 2);
  inconsistent.add_congruence((x %= 1) / 2);
  // Discover emptiness through congruence minimization, without querying
  // is_empty() first.  Even coordinates absent from the input congruences
  // are constrained by the empty-grid convention.
  return check_queries(inconsistent, {{true, true, true}});
}

/*!
  @verifies PPL-SPEC-001249
*/
bool
constrains_query_rejects_out_of_range_variable() {
  const std::array<dimension_type, 2> dimensions = {{0, 3}};
  const std::array<Degenerate_Element, 2> kinds = {{EMPTY, UNIVERSE}};
  for (const dimension_type dim : dimensions) {
    for (const Degenerate_Element kind : kinds) {
      Grid input(dim, kind);
      try {
        input.constrains(Variable(dim));
        return false;
      }
      catch (const std::invalid_argument&) {
        nout << "rejected variable " << dim << endl;
        if (input != Grid(dim, kind)) {
          return false;
        }
      }
      catch (...) {
        return false;
      }
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-001249
*/
bool
periodic_coupling_constrains_unbounded_projections() {
  const Variable x(0), y(1), z(2);
  Grid_Generator_System generators;
  generators.insert(grid_point());
  generators.insert(parameter(2*x));
  generators.insert(grid_line(x - y));
  generators.insert(grid_line(z));
  Congruence_System congruences;
  congruences.set_space_dimension(3);
  congruences.insert((x + y %= 0) / 2);
  // Both x and y have projection R, but their sum must be an even integer.
  if (!check_representations(generators, congruences, {{true, true, false}}))
    return false;
  Grid actual(generators);
  if (!actual.relation_with(grid_point(x + 3*y + 10*z, 2))
         .implies(Poly_Gen_Relation::subsumes())
      || actual.relation_with(grid_point(x + y, 2))
           .implies(Poly_Gen_Relation::subsumes()))
    return false;
  actual.unconstrain(x);
  return actual.is_universe() && actual.OK()
    && !actual.constrains(x) && !actual.constrains(y) && !actual.constrains(z);
}

/*!
  @verifies PPL-SPEC-001249
*/
bool
grid_constrains_tracks_added_parameters_and_lines() {
  const Variable x(0), y(1), z(2);
  Grid_Generator_System point;
  point.insert(grid_point(x - 3*y + 14*z, 2));
  Grid actual(point);
  actual.add_grid_generator(parameter(2*x));
  actual.add_grid_generator(grid_line(y));
  if (!check_queries(actual, {{true, false, true}})) return false;
  Grid expected(3);
  expected.add_congruence((2*x %= 1) / 4);
  expected.add_congruence((z %= 7) / 0);
  if (actual != expected) return false;
  actual.add_grid_generator(grid_line(z));
  if (!check_queries(actual, {{true, false, false}})) return false;
  expected.unconstrain(z);
  if (actual != expected) return false;
  actual.add_grid_generator(grid_line(x + y));
  return check_queries(actual, {{false, false, false}})
    && actual.is_universe() && actual.OK();
}

/*!
  @verifies PPL-SPEC-001249
*/
bool
grid_constrained_coordinates_follow_dimension_changes() {
  const Variable x(0), y(1), z(2), w(3);
  Grid actual(3);
  actual.add_congruence((2*x %= 1) / 4);
  actual.add_congruence((3*y %= 2) / 0);
  const Grid saved(actual);
  if (!check_queries(actual, {{true, true, false}})) return false;
  actual.remove_space_dimensions(Variables_Set(x));
  if (!actual.constrains(x) || actual.constrains(y)
      || actual.space_dimension() != 2) return false;
  actual.add_space_dimensions_and_embed(1);
  if (!check_queries(actual, {{true, false, false}})) return false;
  actual.add_space_dimensions_and_project(1);
  Grid expected(4);
  expected.add_congruence((3*x %= 2) / 0);
  expected.add_congruence((w %= 0) / 0);
  Grid original_expected(3);
  original_expected.add_congruence((2*x %= 1) / 4);
  original_expected.add_congruence((3*y %= 2) / 0);
  return actual.constrains(x) && !actual.constrains(y) && !actual.constrains(z)
    && actual.constrains(w) && actual == expected && actual.OK()
    && saved == original_expected && saved.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(axis_line_frees_exactly_its_coordinate);
  DO_TEST(independent_lines_free_their_real_span);
  DO_TEST(diagonal_line_and_periodic_parameter_still_constrain_coordinates);
  DO_TEST(singletons_and_latent_empty_grids_constrain_all_coordinates);
  DO_TEST(constrains_query_rejects_out_of_range_variable);
  DO_TEST(periodic_coupling_constrains_unbounded_projections);
  DO_TEST(grid_constrains_tracks_added_parameters_and_lines);
  DO_TEST(grid_constrained_coordinates_follow_dimension_changes);
END_MAIN

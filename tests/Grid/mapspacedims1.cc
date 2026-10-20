/* Test Grid::map_space_dimensions().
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
#include <array>


namespace {

// Empty grid, empty mapping.
bool
empty_mapping_preserves_emptiness_while_removing_dimensions() {
  Partial_Function function;

  Grid gr(3, EMPTY);
  print_congruences(gr, "*** gr ***");

  gr.map_space_dimensions(function);

  Grid known_gr(0, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.map_space_dimensions(function) ***");

  return ok;
}

// Mapping all dimensions.
bool
permute_all_grid_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Partial_Function function;
  function.insert(0, 2);
  function.insert(2, 0);
  function.insert(1, 1);

  Grid_Generator_System gs;
  gs.insert(grid_point(2*C));
  gs.insert(grid_point(4*C));
  gs.insert(grid_point(A));

  Grid gr(gs);
  print_generators(gr, "*** gr ***");

  gr.map_space_dimensions(function);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(2*A));
  known_gs.insert(grid_point(4*A));
  known_gs.insert(grid_point(C));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.map_space_dimensions(function) ***");

  return ok;
}

// Mapping all dimensions, with overlap.
bool
cyclic_mapping_handles_overlapping_source_and_target_indices() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Partial_Function function;
  function.insert(0, 1);
  function.insert(2, 0);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_point(2*A));
  gs.insert(grid_line(A - C));

  Grid gr(gs);
  print_generators(gr, "*** gr ***");

  gr.map_space_dimensions(function);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point());
  known_gs.insert(grid_point(2*B));
  known_gs.insert(grid_line(B - A));
  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.map_space_dimensions(function) ***");

  return ok;
}

// Mapping more dimensions than there are in the grid.
bool
mapping_ignores_source_indices_beyond_grid_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Partial_Function function;
  function.insert(2, 0);
  function.insert(3, 2);
  function.insert(4, 1);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_point(A));
  gs.insert(grid_point(B));

  Grid gr(gs);
  print_generators(gr, "*** gr ***");

  gr.map_space_dimensions(function);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(0*C));
  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.map_space_dimensions(function) ***");

  return ok;
}

// Mapping all dimensions to themselves.
bool
identity_coordinate_mapping_preserves_grid() {
  Variable A(0);
  Variable B(1);

  Partial_Function function;
  function.insert(0, 0);
  function.insert(1, 1);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_point(A));
  gs.insert(grid_point(B));
  gs.insert(grid_point(A + B));

  Grid gr(gs);
  print_generators(gr, "*** gr ***");
  Grid known_gr(gr);

  gr.map_space_dimensions(function);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.map_space_dimensions(function) ***");

  return ok;
}

// Mapping all additional dimensions (in the mapping) to themselves.
bool
coordinate_swap_ignores_extra_identity_pairs() {
  Variable A(0);
  Variable B(1);

  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);
  function.insert(2, 2);
  function.insert(3, 3);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_point(A));
  gs.insert(grid_point(2*B));
  gs.insert(grid_point(A + 2*B));

  Grid gr(gs);
  print_generators(gr, "*** gr ***");

  gr.map_space_dimensions(function);

  Grid known_gr(4, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(B));
  known_gr.add_grid_generator(grid_point(2*A));
  known_gr.add_grid_generator(grid_point(2*A + B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.map_space_dimensions(function) ***");

  return ok;
}

// Mapping new dimensions over existing ones.
bool
partial_mapping_discards_unmapped_coordinates() {
  Variable A(0);
  Variable B(1);

  Partial_Function function;
  function.insert(0, 0);
  function.insert(2, 1);
  function.insert(3, 2);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_point(A));
  gs.insert(grid_line(B));
  gs.insert(grid_line(A + B));

  Grid gr(gs);
  print_generators(gr, "*** gr ***");

  gr.map_space_dimensions(function);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_line(A));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.map_space_dimensions(function) ***");

  return ok;
}

// Mapping away a dimension in an empty grid.
bool
partial_mapping_preserves_empty_grid() {
  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.map_space_dimensions(function);

  Grid known_gr(2, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.map_space_dimensions(function) ***");

  return ok;
}

// A minimized grid in which the point contains factors and the
// divisor is greater than one.
bool
map_rational_point_after_generator_minimization() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(4*A, 2));
  gr.add_grid_generator(grid_point(4*A + B, 2));

  // Force minimization.
  gr.minimized_grid_generators();
  print_generators(gr, "*** gr ***");

  gr.map_space_dimensions(function);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(4*B, 2));
  known_gr.add_grid_generator(grid_point(4*B + A, 2));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.map_space_dimensions(function) ***");

  return ok;
}

// The zero-dimensional universe is unchanged by an empty mapping.
bool
empty_mapping_preserves_zero_dimensional_universe() {
  Partial_Function function;
  Grid gr(0, UNIVERSE);

  gr.map_space_dimensions(function);

  Grid known_gr(0, UNIVERSE);
  bool ok = gr.space_dimension() == 0 && gr.OK() && gr == known_gr;

  print_congruences(gr, "*** zero-dimensional universe ***");

  return ok;
}

// The zero-dimensional empty grid is unchanged by an empty mapping.
bool
empty_mapping_preserves_zero_dimensional_empty_grid() {
  Partial_Function function;
  Grid gr(0, EMPTY);

  gr.map_space_dimensions(function);

  Grid known_gr(0, EMPTY);
  bool ok = gr.space_dimension() == 0 && gr.OK() && gr == known_gr;

  print_congruences(gr, "*** zero-dimensional empty grid ***");

  return ok;
}

// Removing all dimensions from a nonempty generator description.
bool
empty_mapping_projects_nonempty_generators_to_zero_dimensions() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System gs;
  gs.insert(grid_point(A + 2*B, 2));
  gs.insert(parameter(3*A, 2));
  gs.insert(grid_line(B));
  Grid gr(gs);
  Partial_Function function;

  gr.map_space_dimensions(function);

  Grid known_gr(0, UNIVERSE);
  bool ok = gr.space_dimension() == 0 && gr.OK() && gr == known_gr;

  print_congruences(gr, "*** nonempty grid after removing all dimensions ***");

  return ok;
}

// A feasible congruence description with generators still out of date.
bool
empty_mapping_updates_feasible_congruence_only_grid() {
  Variable A(0);

  Grid gr(1, UNIVERSE);
  gr.add_congruence((A %= 0) / 2);
  Partial_Function function;

  // Do not query the grid before mapping: this must update its generators.
  gr.map_space_dimensions(function);

  Grid known_gr(0, UNIVERSE);
  bool ok = gr.space_dimension() == 0 && gr.OK() && gr == known_gr;

  print_congruences(gr, "*** feasible grid after removing all dimensions ***");

  return ok;
}

// Contradictory congruences whose emptiness has not yet been detected.
bool
empty_mapping_detects_latent_inconsistent_congruences() {
  Variable A(0);

  Grid gr(1, UNIVERSE);
  gr.add_congruence((A %= 0) / 2);
  gr.add_congruence((A %= 1) / 2);
  Partial_Function function;

  // Do not query the grid before mapping: conversion must detect emptiness.
  gr.map_space_dimensions(function);

  Grid known_gr(0, EMPTY);
  bool ok = gr.space_dimension() == 0 && gr.OK() && gr == known_gr;

  print_congruences(gr,
                    "*** contradictory grid after removing all dimensions ***");

  return ok;
}

// A parameter wholly in a removed dimension disappears under projection.
bool
projected_parameter_in_removed_coordinate_disappears() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(A + 2*B + 3*C, 2));
  gs.insert(parameter(2*A, 2));
  gs.insert(parameter(5*C, 2));
  Grid gr(gs);

  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  gr.map_space_dimensions(function);

  // The image is {(1, 1/2 + k) | k in Z}; the C parameter has no image.
  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(2*A + B, 2));
  known_gs.insert(parameter(B));
  Grid known_gr(known_gs);
  bool ok = gr.space_dimension() == 2 && gr.OK() && gr == known_gr;

  print_generators(gr, "*** grid after projecting away a parameter ***");

  return ok;
}


bool
partial_function_empty_queries_preserve_output() {
  Partial_Function f;
  if (!f.has_empty_codomain())
    return false;
  for (dimension_type index : {dimension_type(0), dimension_type(127),
                               not_a_dimension()}) {
    dimension_type output = 37;
    if (f.maps(index, output) || output != 37)
      return false;
  }
  std::ostringstream printed;
  f.print(printed);
  if (printed.str() != "empty\n")
    return false;
  try {
    (void) f.max_in_codomain();
    return false;
  }
  catch (const std::runtime_error&) {
    return true;
  }
}

bool
partial_function_sparse_growth_preserves_holes_and_maximum() {
  Partial_Function f;
  const std::array<dimension_type, 7> domain = {{0, 1, 7, 31, 63, 64, 127}};
  const std::array<dimension_type, 7> images = {{4, 6, 2, 0, 5, 3, 1}};
  for (unsigned inserted = 0; inserted != domain.size(); ++inserted) {
    f.insert(domain[inserted], images[inserted]);
    const dimension_type maximum = inserted == 0 ? 4 : 6;
    if (f.has_empty_codomain() || f.max_in_codomain() != maximum)
      return false;
    for (dimension_type i = 0; i != 132; ++i) {
      bool expected_defined = false;
      dimension_type expected = 47;
      for (unsigned j = 0; j <= inserted; ++j)
        if (domain[j] == i) {
          expected_defined = true;
          expected = images[j];
        }
      dimension_type output = 47;
      if (f.maps(i, output) != expected_defined || output != expected)
        return false;
    }
  }
  return true;
}

bool
partial_function_copies_and_assignment_have_independent_storage() {
  Partial_Function original;
  original.insert(0, 2);
  original.insert(26, 0);
  Partial_Function copied(original);
  Partial_Function assigned;
  assigned.insert(5, 8);
  assigned = original;
  copied.insert(63, 1);
  original.insert(1, 7);
  const Partial_Function& self = assigned;
  assigned = self;
  dimension_type result = 99;
  if (assigned.max_in_codomain() != 2 || copied.max_in_codomain() != 2
      || original.max_in_codomain() != 7
      || assigned.maps(63, result) || result != 99
      || assigned.maps(1, result) || result != 99
      || original.maps(63, result) || result != 99
      || !copied.maps(63, result) || result != 1)
    return false;
  std::ostringstream printed;
  assigned.print(printed);
  if (printed.str() != "A --> C\nA1 --> A\n")
    return false;
  assigned = Partial_Function();
  if (!assigned.has_empty_codomain())
    return false;
  result = 99;
  return !assigned.maps(26, result) && result == 99
    && copied.maps(26, result) && result == 0;
}

} // namespace


namespace {

Grid
coupled_four_coordinate_lattice() {
  const Variable A(0), B(1), C(2), D(3);
  Grid_Generator_System generators;
  generators.insert(grid_point(3 * A - 2 * B + C, 6));
  generators.insert(parameter(2 * A + 2 * C));
  generators.insert(parameter(3 * B + 3 * C));
  generators.insert(grid_line(D));
  return Grid(generators);
}

typedef std::array<int, 4> Coordinate_Row;

// Each expected row below is written in the OUTPUT coordinates. The table
// is a literal image of the four source rows, not a call to a domain mapping
// operation. Zero parameter/line images are omitted mathematically.
bool
check_literal_coordinate_mapping(
  const Coordinate_Row &mapping, unsigned output_dimension,
  const std::array<Coordinate_Row, 4> &expected_rows) {
  for (unsigned history = 0; history != 4; ++history) {
    Grid input(coupled_four_coordinate_lattice());
    if (history == 1) {
      (void)input.congruences();
    } else if (history == 2) {
      (void)input.minimized_congruences();
    } else if (history == 3) {
      (void)input.minimized_grid_generators();
    }
    Partial_Function function;
    for (unsigned source = 0; source != 4; ++source) {
      if (mapping.at(source) >= 0) {
        function.insert(source, mapping.at(source));
      }
    }
    input.map_space_dimensions(function);

    Grid_Generator_System generators;
    for (unsigned row = 0; row != 4; ++row) {
      Linear_Expression expression;
      expression.set_space_dimension(output_dimension);
      bool nonzero = false;
      for (unsigned column = 0; column != output_dimension; ++column) {
        const int value = expected_rows.at(row).at(column);
        expression += value * Variable(column);
        nonzero = nonzero || value != 0;
      }
      if (row == 0) {
        generators.insert(grid_point(expression, 6));
      } else if (nonzero && row != 3) {
        generators.insert(parameter(expression, 6));
      } else if (nonzero) {
        generators.insert(grid_line(expression));
      }
    }
    const Grid expected(generators);
    if (input.space_dimension() != output_dimension || input != expected ||
        !input.OK()) {
      print_congruences(input, "*** mapped lattice ***");
      print_generators(expected, "*** literal projected rows ***");
      return false;
    }
  }
  return true;
}

bool
swap_preserves_coupled_cosets_and_the_real_axis() {
  const Coordinate_Row mapping = {{1, 0, 2, 3}};
  const std::array<Coordinate_Row, 4> rows = {
    {Coordinate_Row{{-2, 3, 1, 0}}, Coordinate_Row{{0, 12, 12, 0}},
     Coordinate_Row{{18, 0, 18, 0}}, Coordinate_Row{{0, 0, 0, 1}}}};
  return check_literal_coordinate_mapping(mapping, 4, rows);
}

bool
three_cycle_moves_two_periods_and_their_sum_together() {
  const Coordinate_Row mapping = {{1, 2, 0, 3}};
  const std::array<Coordinate_Row, 4> rows = {
    {Coordinate_Row{{1, 3, -2, 0}}, Coordinate_Row{{12, 12, 0, 0}},
     Coordinate_Row{{18, 0, 18, 0}}, Coordinate_Row{{0, 0, 0, 1}}}};
  return check_literal_coordinate_mapping(mapping, 4, rows);
}

bool
projection_preserves_the_correlation_with_a_removed_coordinate() {
  const Coordinate_Row mapping = {{-1, 0, 1, 2}};
  const std::array<Coordinate_Row, 4> rows = {
    {Coordinate_Row{{-2, 1, 0, 0}}, Coordinate_Row{{0, 12, 0, 0}},
     Coordinate_Row{{18, 18, 0, 0}}, Coordinate_Row{{0, 0, 1, 0}}}};
  return check_literal_coordinate_mapping(mapping, 3, rows);
}

bool
projecting_the_free_axis_preserves_both_lattice_parameters() {
  const Coordinate_Row mapping = {{0, 1, 2, -1}};
  const std::array<Coordinate_Row, 4> rows = {
    {Coordinate_Row{{3, -2, 1, 0}}, Coordinate_Row{{12, 0, 12, 0}},
     Coordinate_Row{{0, 18, 18, 0}}, Coordinate_Row{{0, 0, 0, 0}}}};
  return check_literal_coordinate_mapping(mapping, 3, rows);
}

bool
projection_of_coprime_periods_has_unit_sum_frequency() {
  const Coordinate_Row mapping = {{-1, -1, 0, -1}};
  const std::array<Coordinate_Row, 4> rows = {
    {Coordinate_Row{{1, 0, 0, 0}}, Coordinate_Row{{12, 0, 0, 0}},
     Coordinate_Row{{18, 0, 0, 0}}, Coordinate_Row{{0, 0, 0, 0}}}};
  return check_literal_coordinate_mapping(mapping, 1, rows);
}

bool
projecting_all_discrete_axes_leaves_the_real_line() {
  const Coordinate_Row mapping = {{-1, -1, -1, 0}};
  const std::array<Coordinate_Row, 4> rows = {
    {Coordinate_Row{{0, 0, 0, 0}}, Coordinate_Row{{0, 0, 0, 0}},
     Coordinate_Row{{0, 0, 0, 0}}, Coordinate_Row{{1, 0, 0, 0}}}};
  return check_literal_coordinate_mapping(mapping, 1, rows);
}

bool
projecting_the_sum_axis_leaves_independent_rational_cosets() {
  const Coordinate_Row mapping = {{0, 1, -1, -1}};
  const std::array<Coordinate_Row, 4> rows = {
    {Coordinate_Row{{3, -2, 0, 0}}, Coordinate_Row{{12, 0, 0, 0}},
     Coordinate_Row{{0, 18, 0, 0}}, Coordinate_Row{{0, 0, 0, 0}}}};
  return check_literal_coordinate_mapping(mapping, 2, rows);
}

bool
projecting_every_axis_preserves_nonemptiness_in_zero_dimensions() {
  const Coordinate_Row mapping = {{-1, -1, -1, -1}};
  const std::array<Coordinate_Row, 4> rows = {
    {Coordinate_Row{{0, 0, 0, 0}}, Coordinate_Row{{0, 0, 0, 0}},
     Coordinate_Row{{0, 0, 0, 0}}, Coordinate_Row{{0, 0, 0, 0}}}};
  return check_literal_coordinate_mapping(mapping, 0, rows);
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_mapping_preserves_emptiness_while_removing_dimensions);
  DO_TEST(permute_all_grid_coordinates);
  DO_TEST(cyclic_mapping_handles_overlapping_source_and_target_indices);
  DO_TEST(mapping_ignores_source_indices_beyond_grid_dimension);
  DO_TEST(identity_coordinate_mapping_preserves_grid);
  DO_TEST(coordinate_swap_ignores_extra_identity_pairs);
  DO_TEST(partial_mapping_discards_unmapped_coordinates);
  DO_TEST(partial_mapping_preserves_empty_grid);
  DO_TEST(map_rational_point_after_generator_minimization);
  DO_TEST(empty_mapping_preserves_zero_dimensional_universe);
  DO_TEST(empty_mapping_preserves_zero_dimensional_empty_grid);
  DO_TEST(empty_mapping_projects_nonempty_generators_to_zero_dimensions);
  DO_TEST(empty_mapping_updates_feasible_congruence_only_grid);
  DO_TEST(empty_mapping_detects_latent_inconsistent_congruences);
  DO_TEST(projected_parameter_in_removed_coordinate_disappears);
  DO_TEST(partial_function_empty_queries_preserve_output);
  DO_TEST(partial_function_sparse_growth_preserves_holes_and_maximum);
  DO_TEST(partial_function_copies_and_assignment_have_independent_storage);
  DO_TEST(swap_preserves_coupled_cosets_and_the_real_axis);
  DO_TEST(three_cycle_moves_two_periods_and_their_sum_together);
  DO_TEST(projection_preserves_the_correlation_with_a_removed_coordinate);
  DO_TEST(projecting_the_free_axis_preserves_both_lattice_parameters);
  DO_TEST(projection_of_coprime_periods_has_unit_sum_frequency);
  DO_TEST(projecting_all_discrete_axes_leaves_the_real_line);
  DO_TEST(projecting_the_sum_axis_leaves_independent_rational_cosets);
  DO_TEST(projecting_every_axis_preserves_nonemptiness_in_zero_dimensions);
END_MAIN

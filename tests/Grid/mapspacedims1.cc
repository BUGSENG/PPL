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
#include <iomanip>
#include <set>
#include <type_traits>
#include <utility>
#include <vector>
#ifdef PPL_THREAD_SAFE
#include <atomic>
#include <thread>
#endif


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


/*! \brief
  Checks the observable empty state and its direct query outcomes.

  @verifies PPL-SPEC-000002 Checks normal default construction's empty map.
  @verifies PPL-SPEC-000004 Checks absent and sentinel lookups preserve output.
  @verifies PPL-SPEC-000005 Checks the empty-codomain result.
  @verifies PPL-SPEC-000006 Checks the defined empty-map runtime exception.
  @verifies PPL-SPEC-000008 Checks the empty marker with default formatting.
*/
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
  }
  f.insert(3, 0);
  dimension_type output = 99;
  return !f.has_empty_codomain() && f.max_in_codomain() == 0
    && f.maps(3, output) && output == 0;
}

/*! \brief
  Compares successful sparse-map histories with an independent pair oracle.

  @verifies PPL-SPEC-000001 Checks sparse, noncontiguous maps.
  @verifies PPL-SPEC-000003 Checks preserved pairs and unmapped insertion gaps.
  @verifies PPL-SPEC-000004 Checks mapped and absent lookups against the oracle.
  @verifies PPL-SPEC-000005 Checks nonempty reporting after each insertion.
  @verifies PPL-SPEC-000006 Checks maxima during nonmonotone insertions.
*/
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

/*! \brief
  Checks ordinary copy independence and default-name diagnostic output.

  @verifies PPL-SPEC-000007 Checks normal copying, assignment and independence.
  @verifies PPL-SPEC-000008 Checks ordered pairs, separators and default names.

  The copy checks include copy construction, lvalue assignment,
  self-copy-assignment and independent subsequent insertion.
*/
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

/*! \brief
  Checks lookup aliasing and the distinction between image zero and absence.

  @verifies PPL-SPEC-000003 Checks insertion of a sole image zero.
  @verifies PPL-SPEC-000004 Checks aliased mapped, absent and sentinel lookups.
  @verifies PPL-SPEC-000005 Checks nonemptiness with sole image zero.
  @verifies PPL-SPEC-000006 Checks zero as the maximum image.
*/
bool
partial_function_aliased_lookup_and_zero_image() {
  Partial_Function f;
  f.insert(7, 0);
  dimension_type index_and_image = 7;
  if (!f.maps(index_and_image, index_and_image) || index_and_image != 0
      || f.has_empty_codomain() || f.max_in_codomain() != 0)
    return false;
  for (dimension_type absent : {dimension_type(0), dimension_type(6),
                                dimension_type(8), not_a_dimension()}) {
    index_and_image = absent;
    if (f.maps(index_and_image, index_and_image) || index_and_image != absent)
      return false;
  }
  dimension_type image = 99;
  return f.maps(7, image) && image == 0;
}

/*! \brief
  Checks a storage-small map whose image exceeds the Variable printing range.

  @verifies PPL-SPEC-000001 Checks the index range independently of printing.
  @verifies PPL-SPEC-000003 Checks insertion of the largest permitted image.
  @verifies PPL-SPEC-000004 Checks exact lookup of that image.
  @verifies PPL-SPEC-000006 Checks the largest permitted maximum image.
  @verifies PPL-SPEC-000008 Checks printing's length exception and map preservation.
*/
bool
partial_function_extreme_image_remains_valid_after_print_failure() {
  Partial_Function f;
  const dimension_type largest_image = not_a_dimension() - 1;
  f.insert(0, largest_image);
  dimension_type image = 0;
  if (f.has_empty_codomain() || f.max_in_codomain() != largest_image
      || !f.maps(0, image) || image != largest_image)
    return false;
  std::ostringstream output;
  try {
    f.print(output);
    return false;
  }
  catch (const std::length_error&) {
  }
  image = 0;
  return !f.has_empty_codomain() && f.max_in_codomain() == largest_image
    && f.maps(0, image) && image == largest_image;
}

/*! \brief
  Checks the results of lvalue copy assignments, including empty values.

  @verifies PPL-SPEC-000002 Checks copying of the default empty map.
  @verifies PPL-SPEC-000005 Checks empty copies and overwritten targets.
  @verifies PPL-SPEC-000007 Checks returned references, chaining and independence.
*/
bool
partial_function_copy_assignment_returns_its_target() {
  const Partial_Function empty;
  Partial_Function empty_copy(empty);
  Partial_Function source;
  source.insert(7, 0);
  Partial_Function left;
  left.insert(1, 3);
  Partial_Function right;
  right.insert(2, 4);
  if (&(left = right = source) != &left
      || &(right = source) != &right)
    return false;
  const Partial_Function& self = left;
  if (&(left = self) != &left)
    return false;
  dimension_type image = 99;
  if (!left.maps(7, image) || image != 0
      || !right.maps(7, image) || image != 0
      || left.maps(1, image) || right.maps(2, image))
    return false;
  right.insert(8, 1);
  image = 99;
  if (left.maps(8, image) || source.maps(8, image) || image != 99)
    return false;
  if (&(left = empty) != &left || !left.has_empty_codomain()
      || !empty_copy.has_empty_codomain())
    return false;
  left.insert(3, 2);
  empty_copy.insert(4, 1);
  return empty.has_empty_codomain() && left.max_in_codomain() == 2
    && empty_copy.max_in_codomain() == 1;
}

class Variable_Formatter_Guard {
  Variable::output_function_type* saved;
public:
  Variable_Formatter_Guard() : saved(Variable::get_output_function()) {
  }
  ~Variable_Formatter_Guard() {
    Variable::set_output_function(saved);
  }
  Variable_Formatter_Guard(const Variable_Formatter_Guard&) = delete;
  Variable_Formatter_Guard& operator=(const Variable_Formatter_Guard&) = delete;
};

void
indexed_variable_formatter(std::ostream& output, const Variable variable) {
  output << 'v' << variable.id();
}

void
changing_variable_formatter(std::ostream& output, const Variable) {
  output << "first";
  Variable::set_output_function(indexed_variable_formatter);
}

struct Formatter_Failure {
};

void
throwing_variable_formatter(std::ostream&, const Variable) {
  throw Formatter_Failure();
}

void
change_to_throwing_variable_formatter(std::ostream& output,
                                     const Variable variable) {
  indexed_variable_formatter(output, variable);
  Variable::set_output_function(throwing_variable_formatter);
}

class Flush_Counting_Buffer : public std::stringbuf {
public:
  unsigned flush_count = 0;
protected:
  int sync() override {
    ++flush_count;
    return 0;
  }
};

/*! \brief
  Checks the empty-map newline and flush independently of stored characters.

  @verifies PPL-SPEC-000008 Checks empty output and its required flush.
*/
bool
partial_function_empty_print_flushes() {
  const Partial_Function f;
  Flush_Counting_Buffer buffer;
  std::ostream output(&buffer);
  f.print(output);
  return output.good() && buffer.str() == "empty\n" && buffer.flush_count == 1;
}

/*! \brief
  Checks custom names and a formatter change between source and image writes.

  @verifies PPL-SPEC-000008 Checks ordered output using each write's active formatter.
*/
bool
partial_function_print_uses_current_variable_formatter() {
  Variable_Formatter_Guard guard;
  Partial_Function f;
  f.insert(26, 0);
  f.insert(0, 2);
  Variable::set_output_function(indexed_variable_formatter);
  std::ostringstream custom_output;
  f.print(custom_output);
  if (custom_output.str() != "v0 --> v2\nv26 --> v0\n")
    return false;
  Variable::set_output_function(changing_variable_formatter);
  std::ostringstream changing_output;
  f.print(changing_output);
  return changing_output.str() == "first --> v2\nv26 --> v0\n"
    && Variable::get_output_function() == indexed_variable_formatter;
}

/*! \brief
  Checks stream field width, fill and integer base during custom formatting.

  @verifies PPL-SPEC-000008 Checks stream-dependent formatting of inserted text.
*/
bool
partial_function_print_honors_stream_formatting() {
  Variable_Formatter_Guard guard;
  Variable::set_output_function(indexed_variable_formatter);
  Partial_Function f;
  f.insert(26, 31);
  std::ostringstream output;
  output << std::hex << std::showbase << std::setfill('_') << std::setw(4);
  f.print(output);
  return output.str() == "___v0x1a --> v0x1f\n"
    && output.fill() == '_'
    && (output.flags() & std::ios_base::basefield) == std::ios_base::hex;
}

class Rejecting_Output_Buffer : public std::streambuf {
};

bool
is_print_test_map(const Partial_Function& f) {
  if (f.has_empty_codomain() || f.max_in_codomain() != 2)
    return false;
  for (dimension_type i = 0; i != 28; ++i) {
    dimension_type image = 99;
    const bool mapped = (i == 0 || i == 26);
    const dimension_type expected = i == 0 ? 2 : i == 26 ? 0 : 99;
    if (f.maps(i, image) != mapped || image != expected)
      return false;
  }
  dimension_type image = 99;
  return !f.maps(not_a_dimension(), image) && image == 99;
}

bool
is_empty_partial_function(const Partial_Function& f) {
  if (!f.has_empty_codomain())
    return false;
  for (dimension_type index : {dimension_type(0), dimension_type(26),
                               not_a_dimension()}) {
    dimension_type image = 99;
    if (f.maps(index, image) || image != 99)
      return false;
  }
  try {
    (void) f.max_in_codomain();
    return false;
  }
  catch (const std::runtime_error&) {
    return true;
  }
}

/*! \brief
  Checks stream-state reporting and propagated stream and formatter exceptions.

  @verifies PPL-SPEC-000008 Checks failing output and continued map validity.
*/
bool
partial_function_print_failures_preserve_map_and_formatter_state() {
  Variable::output_function_type* const original_formatter
    = Variable::get_output_function();
  Partial_Function f;
  f.insert(0, 2);
  f.insert(26, 0);
  {
    Variable_Formatter_Guard guard;
    Variable::set_output_function(indexed_variable_formatter);
    Rejecting_Output_Buffer rejected;
    std::ostream silent_failure(&rejected);
    f.print(silent_failure);
    if (!silent_failure.bad() || !is_print_test_map(f))
      return false;
    std::ostream throwing_failure(&rejected);
    throwing_failure.exceptions(std::ios_base::badbit | std::ios_base::failbit);
    try {
      f.print(throwing_failure);
      return false;
    }
    catch (const std::ios_base::failure&) {
    }
    if (!throwing_failure.bad() || !is_print_test_map(f))
      return false;
    Variable::set_output_function(change_to_throwing_variable_formatter);
    std::ostringstream partial_output;
    try {
      f.print(partial_output);
      return false;
    }
    catch (const Formatter_Failure&) {
    }
    if (partial_output.str() != "v0 --> " || !is_print_test_map(f))
      return false;
  }
  return Variable::get_output_function() == original_formatter;
}

#ifdef PPL_THREAD_SAFE
/*! \brief
  Checks independent thread-local formatters while observing one shared map.

  @verifies PPL-SPEC-000001 Checks concurrent const observation in initialized threads.
  @verifies PPL-SPEC-000008 Checks formatter isolation and separate output streams.
*/
bool
partial_function_print_keeps_thread_formatters_independent() {
  Variable_Formatter_Guard parent_guard;
  Variable::set_output_function(changing_variable_formatter);
  const Partial_Function shared = [] {
    Partial_Function result;
    result.insert(0, 2);
    result.insert(26, 0);
    return result;
  }();
  const std::array<std::string, 2> expected = {{
    "v0 --> v2\nv26 --> v0\n", "A --> C\nA1 --> A\n"
  }};
  std::array<bool, 2> succeeded = {{false, false}};
  std::atomic<unsigned> ready{0};
  std::atomic<bool> release{false};
  const auto worker = [&](unsigned index,
                          Variable::output_function_type* formatter) {
    bool announced = false;
    try {
      Thread_Init thread_init;
      Variable_Formatter_Guard worker_guard;
      Variable::set_output_function(formatter);
      ready.fetch_add(1, std::memory_order_release);
      announced = true;
      while (!release.load(std::memory_order_acquire))
        std::this_thread::yield();
      std::ostringstream output;
      shared.print(output);
      succeeded[index] = output.str() == expected[index]
        && Variable::get_output_function() == formatter;
    }
    catch (...) {
      if (!announced)
        ready.fetch_add(1, std::memory_order_release);
    }
  };
  std::thread first;
  std::thread second;
  bool parent_unchanged = false;
  try {
    first = std::thread(worker, 0, indexed_variable_formatter);
    second = std::thread(worker, 1, Variable::default_output_function);
    while (ready.load(std::memory_order_acquire) != 2)
      std::this_thread::yield();
    parent_unchanged = Variable::get_output_function()
      == changing_variable_formatter;
    release.store(true, std::memory_order_release);
    first.join();
    second.join();
  }
  catch (...) {
    release.store(true, std::memory_order_release);
    if (first.joinable())
      first.join();
    if (second.joinable())
      second.join();
    throw;
  }
  return succeeded[0] && succeeded[1] && parent_unchanged
    && Variable::get_output_function() == changing_variable_formatter
    && is_print_test_map(shared);
}
#endif // defined(PPL_THREAD_SAFE)

/*! \brief
  Checks move construction and reuse of empty moved-from maps.

  @verifies PPL-SPEC-000009 Checks sparse and empty transfers and source reuse.
*/
bool
partial_function_move_construction_transfers_and_empties_source() {
  static_assert(std::is_nothrow_move_constructible<Partial_Function>::value
                == (noexcept(std::vector<dimension_type>())
#ifndef NDEBUG
                    && noexcept(std::set<dimension_type>())
#endif
                    ),
                "Partial_Function move construction's exception specification");
  Partial_Function source;
  source.insert(0, 2);
  source.insert(26, 0);
  Partial_Function target(std::move(source));
  if (!is_empty_partial_function(source) || !is_print_test_map(target))
    return false;
  source.insert(3, 4);
  dimension_type image = 99;
  if (!source.maps(3, image) || image != 4 || !is_print_test_map(target))
    return false;
  Partial_Function empty;
  Partial_Function empty_target(std::move(empty));
  if (!is_empty_partial_function(empty)
      || !is_empty_partial_function(empty_target))
    return false;
  empty.insert(1, 5);
  empty_target.insert(7, 0);
  return empty.max_in_codomain() == 5 && empty_target.max_in_codomain() == 0;
}

/*! \brief
  Checks nothrow move assignment, replacement, self-assignment and source reuse.

  @verifies PPL-SPEC-000010 Checks target identity, transfers and valid sources.
*/
bool
partial_function_move_assignment_replaces_and_empties_source() {
  static_assert(std::is_nothrow_move_assignable<Partial_Function>::value,
                "Partial_Function move assignment must be noexcept");
  Partial_Function source;
  source.insert(0, 2);
  source.insert(26, 0);
  Partial_Function target;
  target.insert(1, 5);
  if (&(target = std::move(source)) != &target
      || !is_empty_partial_function(source) || !is_print_test_map(target))
    return false;
  Partial_Function& self = target;
  if (&(target = std::move(self)) != &target || !is_print_test_map(target))
    return false;
  source.insert(3, 4);
  dimension_type image = 99;
  if (!source.maps(3, image) || image != 4 || !is_print_test_map(target))
    return false;
  Partial_Function empty;
  if (&(target = std::move(empty)) != &target
      || !is_empty_partial_function(target) || !is_empty_partial_function(empty))
    return false;
  // Repeat with both maps empty.
  if (&(target = std::move(empty)) != &target
      || !is_empty_partial_function(target) || !is_empty_partial_function(empty))
    return false;
  target.insert(5, 1);
  empty.insert(6, 2);
  if (target.max_in_codomain() != 1 || empty.max_in_codomain() != 2)
    return false;
  Partial_Function chain_source;
  chain_source.insert(0, 2);
  chain_source.insert(26, 0);
  Partial_Function middle;
  middle.insert(9, 3);
  Partial_Function outer;
  if (&(outer = std::move(middle = std::move(chain_source))) != &outer
      || !is_print_test_map(outer) || !is_empty_partial_function(middle)
      || !is_empty_partial_function(chain_source))
    return false;
  middle.insert(4, 5);
  chain_source.insert(3, 7);
  return middle.max_in_codomain() == 5 && chain_source.max_in_codomain() == 7
    && is_print_test_map(outer);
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
  DO_TEST(partial_function_aliased_lookup_and_zero_image);
  DO_TEST(partial_function_extreme_image_remains_valid_after_print_failure);
  DO_TEST(partial_function_copy_assignment_returns_its_target);
  DO_TEST(partial_function_empty_print_flushes);
  DO_TEST(partial_function_print_uses_current_variable_formatter);
  DO_TEST(partial_function_print_honors_stream_formatting);
  DO_TEST(partial_function_print_failures_preserve_map_and_formatter_state);
#ifdef PPL_THREAD_SAFE
  DO_TEST(partial_function_print_keeps_thread_formatters_independent);
#endif
  DO_TEST(partial_function_move_construction_transfers_and_empties_source);
  DO_TEST(partial_function_move_assignment_replaces_and_empties_source);
  DO_TEST(swap_preserves_coupled_cosets_and_the_real_axis);
  DO_TEST(three_cycle_moves_two_periods_and_their_sum_together);
  DO_TEST(projection_preserves_the_correlation_with_a_removed_coordinate);
  DO_TEST(projecting_the_free_axis_preserves_both_lattice_parameters);
  DO_TEST(projection_of_coprime_periods_has_unit_sum_frequency);
  DO_TEST(projecting_all_discrete_axes_leaves_the_real_line);
  DO_TEST(projecting_the_sum_axis_leaves_independent_rational_cosets);
  DO_TEST(projecting_every_axis_preserves_nonemptiness_in_zero_dimensions);
END_MAIN

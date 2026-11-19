/* Test owned linear-system assignment and pending-row lifecycles.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include "Linear_System_defs.hh"
#include <type_traits>
#include <utility>
#include <vector>

namespace {

/*!
  \brief Inspect linear-system row ranges and owned storage independently.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param row Row compared with independently specified coefficient values.
  \param dimension Ambient dimension of the independent geometric model.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000406
  @verifies PPL-SPEC-000424
*/
template <typename Row>
Row
ambient(Row row, dimension_type dimension) {
  row.set_space_dimension(dimension);
  return row;
}

/*!
  \brief Inspect linear-system row ranges and owned storage independently.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param system Geometric row system compared with its literal model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000406
  @verifies PPL-SPEC-000424
*/
template <typename Row>
bool
observe_ranges_and_owned_memory(Linear_System<Row>& system) {
  using System = Linear_System<Row>;
  using Reference = decltype(*std::declval<typename System::iterator>());
  // The mutable system overload intentionally provides a read-only row view.
  static_assert(std::is_same<Reference, const Row&>::value,
                "Linear_System iterators must not expose mutable rows.");
  memory_size_type row_external = 0;
  {
    auto current = system.begin();
    const auto end = system.end();
    for (dimension_type i = 0; i != system.num_rows(); ++i) {
      if (current == end || &*current != &system[i]) {
        return false;
      }
      row_external += current->external_memory_in_bytes();
      ++current;
    }
    if (current != end) {
      return false;
    }
  }
  {
    const System& read_only = system;
    auto current = read_only.begin();
    const auto end = read_only.end();
    for (dimension_type i = 0; i != system.num_rows(); ++i) {
      if (current == end || &*current != &read_only[i]) {
        return false;
      }
      ++current;
    }
    if (current != end) {
      return false;
    }
  }
  // The system owns its container storage plus each live row's external
  // coefficients. No equality of capacities between independent copies is
  // assumed, and no allocator or private-capacity query is needed.
  return system.total_memory_in_bytes() ==
           sizeof(system) + system.external_memory_in_bytes() &&
         system.external_memory_in_bytes() >= row_external;
}

/*!
  \brief Inspect linear-system row ranges and owned storage independently.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param system Geometric row system compared with its literal model.
  \param dimension Ambient dimension of the independent geometric model.
  \param topology Open or closed geometric topology selected by the control.
  \param representation Storage representation selected by the control.
  \param processed Number or classification of processed rows.
  \param pending Number or classification of pending rows.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000406
  @verifies PPL-SPEC-000424
*/
template <typename Row>
bool
matches(Linear_System<Row>& system, dimension_type dimension,
        Topology topology, Representation representation,
        std::vector<Row> processed, std::vector<Row> pending) {
  if (!system.OK() || system.space_dimension() != dimension ||
      system.topology() != topology ||
      system.representation() != representation ||
      system.first_pending_row() != processed.size() ||
      system.num_pending_rows() != pending.size() ||
      system.num_rows() != processed.size() + pending.size()) {
    return false;
  }
  for (dimension_type i = 0; i != system.num_rows(); ++i) {
    const Row& row = system[i];
    if (!row.OK() || row.space_dimension() != dimension ||
        row.representation() != representation) {
      return false;
    }
    auto& expected = i < system.first_pending_row() ? processed : pending;
    bool found = false;
    for (auto current = expected.begin(); current != expected.end();
         ++current) {
      if (row.type() == current->type() && row.is_equal_to(*current)) {
        expected.erase(current);
        found = true;
        break;
      }
    }
    if (!found) {
      return false;
    }
  }
  return processed.empty() && pending.empty() &&
         observe_ranges_and_owned_memory(system);
}

/*!
  \brief Check linear-system assignment owns each literal row and metadata
    value.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param processed Number or classification of processed rows.
  \param pending Number or classification of pending rows.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000404
*/
template <typename Row>
std::vector<Row>
all_rows(std::vector<Row> processed, const std::vector<Row>& pending) {
  processed.insert(processed.end(), pending.begin(), pending.end());
  return processed;
}

/*!
  \brief Check linear-system assignment owns each literal row and metadata
    value.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param processed Number or classification of processed rows.
  \param pending Number or classification of pending rows.
  \param topology Open or closed geometric topology selected by the control.
  \param representation Storage representation selected by the control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000404
*/
template <typename Row>
bool
ordinary_assignment(const std::vector<Row>& processed,
                    const std::vector<Row>& pending, Topology topology,
                    Representation representation) {
  Linear_System<Row> source(topology, 2, representation);
  for (const Row& row : processed) {
    source.insert(row);
  }
  for (const Row& row : pending) {
    source.insert_pending(row);
  }
  const Representation other = representation == DENSE ? SPARSE : DENSE;
  Linear_System<Row> destination(NECESSARILY_CLOSED, 4, other);
  destination = source;
  if (!matches(source, 2, topology, representation, processed, pending) ||
      !matches(destination, 2, topology, representation,
               all_rows(processed, pending), {}) ||
      !(destination != source)) {
    return false;
  }
  // Clearing the source after assignment must not remove destination rows.
  source.clear();
  return matches(source, 0, topology, representation, {}, {}) &&
         matches(destination, 2, topology, representation,
                 all_rows(processed, pending), {});
}

/*!
  \brief Check linear-system assignment owns each literal row and metadata
    value.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000404
*/
bool
closed_constraint_assignment_promotes_pending_and_replaces_old_metadata() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    if (!ordinary_assignment<Constraint>(
          {ambient(A >= -2, 2), A - 2 * B == 3}, {B <= 5}, NECESSARILY_CLOSED,
          representation)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system assignment owns each literal row and metadata
    value.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000404
*/
bool
strict_constraint_assignment_keeps_real_nnc_rows_and_owned_values() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    if (!ordinary_assignment<Constraint>({ambient(A > 0, 2), 2 * A - B < 3},
                                         {B < 4}, NOT_NECESSARILY_CLOSED,
                                         representation)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system assignment owns each literal row and metadata
    value.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000404
*/
bool
closed_generator_assignment_copies_points_lines_and_pending_rays() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    if (!ordinary_assignment<Generator>({point(A + 2 * B, 3), line(A - B)},
                                        {ray(-A + B)}, NECESSARILY_CLOSED,
                                        representation)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system assignment owns each literal row and metadata
    value.
  \param system Geometric row system compared with its literal model.
  \param representation Storage representation selected by the control.
  \param pending_ray Whether the literal ray is in the pending partition.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000404
*/
bool
matches_nnc_generators(Linear_System<Generator>& system,
                       Representation representation, bool pending_ray) {
  const Variable A(0), B(1);
  if (!system.OK() || system.space_dimension() != 2 ||
      system.topology() != NOT_NECESSARILY_CLOSED ||
      system.representation() != representation || system.num_rows() != 3 ||
      system.first_pending_row() != (pending_ray ? 2U : 3U)) {
    return false;
  }
  unsigned points = 0, closure_points = 0, rays = 0;
  for (dimension_type i = 0; i != system.num_rows(); ++i) {
    const Generator& row = system[i];
    if (!row.OK() || row.space_dimension() != 2 ||
        row.representation() != representation) {
      return false;
    }
    if (row.is_point()) {
      ++points;
      if (row.coefficient(A) != 1 || row.coefficient(B) != 2 ||
          row.divisor() != 1 || (pending_ray && i >= 2)) {
        return false;
      }
    } else if (row.is_closure_point()) {
      ++closure_points;
      if (row.coefficient(A) != 3 || row.coefficient(B) != -1 ||
          row.divisor() != 1 || (pending_ray && i >= 2)) {
        return false;
      }
    } else if (row.is_ray()) {
      ++rays;
      if (row.coefficient(A) != 0 || row.coefficient(B) != 1 ||
          (pending_ray && i != 2)) {
        return false;
      }
    } else {
      return false;
    }
  }
  return points == 1 && closure_points == 1 && rays == 1 &&
         observe_ranges_and_owned_memory(system);
}

/*!
  \brief Check linear-system assignment owns each literal row and metadata
    value.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000404
*/
bool
nnc_generator_assignment_preserves_included_point_and_closure_identity() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    // The public generator-system factory supplies a genuine NNC included
    // point, rather than manipulating an epsilon coefficient or type flag.
    Generator_System genuine;
    genuine.set_representation(representation);
    genuine.insert(point(A + 2 * B));
    genuine.insert(closure_point(3 * A - B));
    genuine.insert(ray(B));
    Linear_System<Generator> source(NOT_NECESSARILY_CLOSED, 2,
                                    representation);
    for (const Generator& row : genuine) {
      if (!row.is_ray()) {
        source.insert(row);
      }
    }
    for (const Generator& row : genuine) {
      if (row.is_ray()) {
        source.insert_pending(row);
      }
    }
    Linear_System<Generator> destination(NECESSARILY_CLOSED, representation);
    destination = source;
    if (!matches_nnc_generators(source, representation, true) ||
        !matches_nnc_generators(destination, representation, false) ||
        !(source != destination)) {
      return false;
    }
    source.clear();
    if (!matches_nnc_generators(destination, representation, false)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system assignment owns each literal row and metadata
    value.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000404
*/
bool
grid_generator_assignment_keeps_rational_point_parameter_and_line_rows() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    if (!ordinary_assignment<Grid_Generator>(
          {grid_point(A + 2 * B, 3), parameter(2 * A - B, 5)},
          {grid_line(A - B)}, NECESSARILY_CLOSED, representation)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system copy modes retain the intended pending boundary.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param processed Number or classification of processed rows.
  \param pending Number or classification of pending rows.
  \param representation Storage representation selected by the control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000403
*/
template <typename Row>
bool
pending_copy_modes(const Row& processed, const Row& pending,
                   Representation representation) {
  using System = Linear_System<Row>;
  System source(NECESSARILY_CLOSED, 2, representation);
  source.insert(processed);
  source.insert_pending(pending);
  System ordinary(source);
  System complete(source, typename System::With_Pending());
  System assigned(NECESSARILY_CLOSED, 4, representation);
  assigned.assign_with_pending(source);
  if (!matches(source, 2, NECESSARILY_CLOSED, representation, {processed},
               {pending}) ||
      !matches(ordinary, 2, NECESSARILY_CLOSED, representation,
               {processed, pending}, {}) ||
      !matches(complete, 2, NECESSARILY_CLOSED, representation, {processed},
               {pending}) ||
      !matches(assigned, 2, NECESSARILY_CLOSED, representation, {processed},
               {pending}) ||
      complete != source || assigned != source || !(ordinary != source)) {
    return false;
  }
  complete.clear();
  assigned.clear();
  return matches(source, 2, NECESSARILY_CLOSED, representation, {processed},
                 {pending}) &&
         matches(ordinary, 2, NECESSARILY_CLOSED, representation,
                 {processed, pending}, {});
}

/*!
  \brief Check linear-system copy modes retain the intended pending boundary.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000403
*/
bool
full_copies_preserve_pending_while_ordinary_copies_promote_it() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    if (!pending_copy_modes<Constraint>(ambient(A >= -1, 2), B <= 3,
                                        representation) ||
        !pending_copy_modes<Generator>(point(A + B, 2), ray(A - B),
                                       representation) ||
        !pending_copy_modes<Grid_Generator>(
          grid_point(A + B, 3), parameter(A - B, 2), representation)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system assignment through self, empty and reuse
    histories.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param processed Number or classification of processed rows.
  \param pending Number or classification of pending rows.
  \param representation Storage representation selected by the control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000404
*/
template <typename Row>
bool
empty_and_self_assignment(const Row& processed, const Row& pending,
                          Representation representation) {
  using System = Linear_System<Row>;
  System source(NECESSARILY_CLOSED, 2, representation);
  source.insert(processed);
  source.insert_pending(pending);
  const System& same_object = source;
  source = same_object;
  if (!matches(source, 2, NECESSARILY_CLOSED, representation,
               {processed, pending}, {})) {
    return false;
  }
  const Representation other = representation == DENSE ? SPARSE : DENSE;
  System empty(NECESSARILY_CLOSED, 4, other);
  source = empty;
  if (!matches(source, 4, NECESSARILY_CLOSED, other, {}, {}) ||
      source != empty) {
    return false;
  }
  source.clear();
  source.set_representation(representation);
  source.insert(processed);
  source.insert_pending(pending);
  return matches(source, 2, NECESSARILY_CLOSED, representation, {processed},
                 {pending}) &&
         matches(empty, 4, NECESSARILY_CLOSED, other, {}, {}) &&
         source != empty;
}

/*!
  \brief Check linear-system assignment through self, empty and reuse
    histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000404
*/
bool
self_empty_and_reused_systems_keep_rows_and_dimensions_independent() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    if (!empty_and_self_assignment<Constraint>(A + B >= 2, A - B == 1,
                                               representation) ||
        !empty_and_self_assignment<Generator>(point(2 * A - B, 3), ray(B),
                                              representation) ||
        !empty_and_self_assignment<Grid_Generator>(
          grid_point(A - B, 2), grid_line(A + B), representation)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check row-wise linear-system normalization on each valid descriptor
    kind.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param processed Number or classification of processed rows.
  \param pending Number or classification of pending rows.
  \param representation Storage representation selected by the control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000418
*/
template <typename Row>
bool
normalize_valid_rows(const std::vector<Row>& processed,
                     const std::vector<Row>& pending,
                     Representation representation) {
  Linear_System<Row> system(NECESSARILY_CLOSED, 2, representation);
  system.sign_normalize();
  if (!matches(system, 2, NECESSARILY_CLOSED, representation, {}, {})) {
    return false;
  }
  for (const Row& row : processed) {
    system.insert(row);
  }
  for (const Row& row : pending) {
    system.insert_pending(row);
  }
  system.sign_normalize();
  system.sign_normalize();
  // Real factory-created equalities/lines already have canonical signs;
  // rays, points, parameters and inequalities keep their literal meaning.
  // The optimization sorted flag is deliberately not part of the oracle.
  return matches(system, 2, NECESSARILY_CLOSED, representation, processed,
                 pending);
}

/*!
  \brief Check row-wise linear-system normalization on each valid descriptor
    kind.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000418
*/
bool
sign_normalization_is_idempotent_on_valid_mixed_row_kinds_and_partitions() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    if (!normalize_valid_rows<Constraint>(
          {A - 2 * B == 3, ambient(A >= -2, 2)}, {B <= 5}, representation) ||
        !normalize_valid_rows<Generator>(
          {point(A + 2 * B, 3), line(A - 2 * B)}, {ray(-A + B)},
          representation) ||
        !normalize_valid_rows<Grid_Generator>(
          {grid_point(A + 2 * B, 3), grid_line(A - 2 * B)},
          {parameter(-3 * A + 6 * B, 5)}, representation)) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(
  closed_constraint_assignment_promotes_pending_and_replaces_old_metadata);
DO_TEST(strict_constraint_assignment_keeps_real_nnc_rows_and_owned_values);
DO_TEST(closed_generator_assignment_copies_points_lines_and_pending_rays);
DO_TEST(
  nnc_generator_assignment_preserves_included_point_and_closure_identity);
DO_TEST(
  grid_generator_assignment_keeps_rational_point_parameter_and_line_rows);
DO_TEST(full_copies_preserve_pending_while_ordinary_copies_promote_it);
DO_TEST(self_empty_and_reused_systems_keep_rows_and_dimensions_independent);
DO_TEST(
  sign_normalization_is_idempotent_on_valid_mixed_row_kinds_and_partitions);
END_MAIN

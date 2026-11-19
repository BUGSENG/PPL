/* Test linear-system coordinate changes and pending-row partitions.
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
#include "Linear_System_defs.hh"
#include <vector>

namespace {

/*!
  \brief Check each literal row once in its processed/pending class. Sorting
    is not an ordering promise for pending rows, and removal need not keep a
    sorted flag.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param system Geometric row system compared with its literal model.
  \param dimension Ambient dimension of the independent geometric model.
  \param processed Number or classification of processed rows.
  \param pending Number or classification of pending rows.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000414
  @verifies PPL-SPEC-000415
*/
template <typename Row>
bool
matches(const Linear_System<Row>& system, const dimension_type dimension,
        std::vector<Row> processed, std::vector<Row> pending) {
  if (!system.OK() || system.space_dimension() != dimension ||
      system.first_pending_row() != processed.size() ||
      system.num_pending_rows() != pending.size() ||
      system.num_rows() != processed.size() + pending.size()) {
    return false;
  }
  for (dimension_type i = 0; i != system.num_rows(); ++i) {
    if (!system[i].OK() || system[i].space_dimension() != dimension) {
      return false;
    }
    auto& expected = i < system.first_pending_row() ? processed : pending;
    bool found = false;
    for (auto j = expected.begin(); j != expected.end(); ++j) {
      if (system[i].type() == j->type() && system[i].is_equal_to(*j)) {
        expected.erase(j);
        found = true;
        break;
      }
    }
    if (!found) {
      return false;
    }
  }
  return processed.empty() && pending.empty();
}

/*!
  \brief Check linear-system coordinate transforms preserve exact descriptor
    associations.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param row Row compared with independently specified coefficient values.
  \param dimension Ambient dimension of the independent geometric model.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000414
  @verifies PPL-SPEC-000415
*/
template <typename Row>
Row
ambient(Row row, const dimension_type dimension) {
  row.set_space_dimension(dimension);
  return row;
}

/*!
  \brief Check linear-system coordinate transforms preserve exact descriptor
    associations.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000414
  @verifies PPL-SPEC-000415
*/
bool
closed_constraints_remove_zero_columns_in_both_partitions() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_System<Constraint> system(NECESSARILY_CLOSED, 5, representation);
    system.insert(A + 2 * C - E >= 3);
    system.insert(3 * A + C == 2);
    system.sort_rows();
    system.insert_pending(A - E <= 4);
    Variables_Set removed(B);
    removed.insert(D);
    system.remove_space_dimensions(removed);
    if (!matches(system, 3, {A + 2 * B - C >= 3, ambient(3 * A + B == 2, 3)},
                 {ambient(A - C <= 4, 3)})) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system coordinate transforms preserve exact descriptor
    associations.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000414
  @verifies PPL-SPEC-000415
*/
bool
strict_constraints_keep_their_epsilon_and_pending_classes() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_System<Constraint> system(NOT_NECESSARILY_CLOSED, 5,
                                     representation);
    system.insert(A - C > 1);
    system.insert(C - E < 7);
    system.sort_rows();
    system.insert_pending(2 * A + E > -3);
    Variables_Set removed(B);
    removed.insert(D);
    system.remove_space_dimensions(removed);
    if (!matches(system, 3, {ambient(A - B > 1, 3), B - C < 7},
                 {2 * A + C > -3})) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system coordinate transforms preserve exact descriptor
    associations.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000414
  @verifies PPL-SPEC-000415
*/
bool
removing_no_dimensions_preserves_rows_and_pending_classes() {
  const Variable A(0), B(1);
  const Variables_Set none;
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_System<Constraint> scalar(NECESSARILY_CLOSED, representation);
    scalar.remove_space_dimensions(none);
    if (!matches(scalar, 0, {}, {})) {
      return false;
    }
    Linear_System<Constraint> system(NECESSARILY_CLOSED, 2, representation);
    system.insert(A >= 2);
    system.insert(B == -1);
    system.sort_rows();
    system.insert_pending(A + B <= 5);
    system.remove_space_dimensions(none);
    if (!matches(system, 2, {ambient(A >= 2, 2), B == -1}, {A + B <= 5})) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system coordinate transforms preserve exact descriptor
    associations.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000414
  @verifies PPL-SPEC-000415
*/
bool
removing_all_zero_columns_retains_constant_constraints() {
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_System<Constraint> system(NECESSARILY_CLOSED, 3, representation);
    const Constraint tautology = Linear_Expression(1) >= 0;
    const Constraint contradiction = Linear_Expression(-1) >= 0;
    system.insert(tautology);
    system.insert_pending(contradiction);
    Variables_Set all(Variable(0), Variable(2));
    system.remove_space_dimensions(all);
    if (!matches(system, 0, {tautology}, {contradiction})) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system coordinate transforms preserve exact descriptor
    associations.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000414
  @verifies PPL-SPEC-000415
*/
bool
closed_generators_insert_interior_zero_columns() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_System<Generator> system(NECESSARILY_CLOSED, 3, representation);
    system.insert(point(2 * A - B + C, 3));
    system.insert(ray(A + 2 * B - C));
    system.sort_rows();
    system.insert_pending(line(B - 2 * C));
    system.shift_space_dimensions(B, 2);
    if (!matches(system, 5, {point(2 * A - D + E, 3), ray(A + 2 * D - E)},
                 {line(D - 2 * E)})) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system coordinate transforms preserve exact descriptor
    associations.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000414
  @verifies PPL-SPEC-000415
*/
bool
nnc_generators_preserve_divisors_and_included_or_closure_kind() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_System<Generator> system(NOT_NECESSARILY_CLOSED, 3,
                                    representation);
    // A public generator system converts its existing included point when
    // the closure point introduces NNC topology. No private row setter is
    // used.
    Generator_System input;
    input.insert(point(A + 2 * B - C, 3));
    input.insert(closure_point(2 * A - B + C, 5));
    input.insert(ray(B + C));
    for (const auto& generator : input) {
      if (!generator.is_ray()) {
        system.insert(generator);
      }
    }
    system.sort_rows();
    for (const auto& generator : input) {
      if (generator.is_ray()) {
        system.insert_pending(generator);
      }
    }
    system.shift_space_dimensions(B, 2);
    Generator_System expected;
    expected.insert(point(A + 2 * D - E, 3));
    expected.insert(closure_point(2 * A - D + E, 5));
    expected.insert(ray(D + E));
    std::vector<Generator> processed;
    std::vector<Generator> pending;
    unsigned points = 0;
    unsigned closures = 0;
    for (const auto& generator : expected) {
      if (generator.is_ray()) {
        pending.push_back(generator);
      } else {
        processed.push_back(generator);
        points += generator.is_point() ? 1U : 0U;
        closures += generator.is_closure_point() ? 1U : 0U;
      }
    }
    if (points != 1 || closures != 1 ||
        !matches(system, 5, processed, pending)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system coordinate transforms preserve exact descriptor
    associations.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000414
  @verifies PPL-SPEC-000415
*/
bool
grid_generators_keep_rational_points_parameters_and_lines() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_System<Grid_Generator> system(NECESSARILY_CLOSED, 3,
                                         representation);
    system.insert(grid_point(2 * A - B + C, 3));
    system.insert(parameter(A + B - C, 2));
    system.sort_rows();
    system.insert_pending(grid_line(B + 2 * C));
    system.shift_space_dimensions(B, 2);
    if (!matches(system, 5,
                 {grid_point(2 * A - D + E, 3), parameter(A + D - E, 2)},
                 {grid_line(D + 2 * E)})) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system coordinate transforms preserve exact descriptor
    associations.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000414
  @verifies PPL-SPEC-000415
*/
bool
endpoint_and_zero_shifts_preserve_scalar_and_empty_systems() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_System<Grid_Generator> empty(NECESSARILY_CLOSED, representation);
    empty.shift_space_dimensions(A, 2);
    if (!matches(empty, 2, {}, {})) {
      return false;
    }
    Linear_System<Grid_Generator> system(NECESSARILY_CLOSED, representation);
    system.insert(grid_point());
    system.shift_space_dimensions(A, 2);
    system.insert_pending(parameter(A - B, 3));
    system.shift_space_dimensions(Variable(2), 1);
    system.shift_space_dimensions(B, 0);
    if (!matches(system, 3, {ambient(grid_point(), 3)},
                 {ambient(parameter(A - B, 3), 3)})) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(closed_constraints_remove_zero_columns_in_both_partitions);
DO_TEST(strict_constraints_keep_their_epsilon_and_pending_classes);
DO_TEST(removing_no_dimensions_preserves_rows_and_pending_classes);
DO_TEST(removing_all_zero_columns_retains_constant_constraints);
DO_TEST(closed_generators_insert_interior_zero_columns);
DO_TEST(nnc_generators_preserve_divisors_and_included_or_closure_kind);
DO_TEST(grid_generators_keep_rational_points_parameters_and_lines);
DO_TEST(endpoint_and_zero_shifts_preserve_scalar_and_empty_systems);
END_MAIN

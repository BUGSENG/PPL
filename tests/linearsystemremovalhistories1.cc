/* Test public row removal with exact processed and pending models.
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
#include "Linear_System_inlines.hh"
#include "Linear_System_templates.hh"
#include <vector>
#include <stdexcept>

namespace {

template <typename Row>
struct Model;

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
template <>
struct Model<Constraint> {
  /*!
    \brief Check linear-system removal histories against exact survivor
      sequences.
    \param label Diagnostic label identifying the selected control.
    \param representation Storage representation selected by the control.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000412
    @verifies PPL-SPEC-000413
  */
  static Constraint
  make(int label, Representation representation) {
    return Constraint(Constraint(Variable(0) >= label), representation);
  }
};

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
template <>
struct Model<Generator> {
  /*!
    \brief Check linear-system removal histories against exact survivor
      sequences.
    \param label Diagnostic label identifying the selected control.
    \param representation Storage representation selected by the control.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000412
    @verifies PPL-SPEC-000413
  */
  static Generator
  make(int label, Representation representation) {
    return point(label * Variable(0), 3, representation);
  }
};

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
template <>
struct Model<Grid_Generator> {
  /*!
    \brief Check linear-system removal histories against exact survivor
      sequences.
    \param label Diagnostic label identifying the selected control.
    \param representation Storage representation selected by the control.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000412
    @verifies PPL-SPEC-000413
  */
  static Grid_Generator
  make(int label, Representation representation) {
    return parameter(label * Variable(0), 3, representation);
  }
};

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param rows Literal rows defining the independent matrix or system.
  \param representation Storage representation selected by the control.
  \param boundary Boundary value or descriptor being checked.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
template <typename Row>
void
fill(Linear_System<Row>& rows, Representation representation,
     int boundary = 3) {
  for (int label = 1; label <= boundary; ++label) {
    rows.insert(Model<Row>::make(label, representation));
  }
  for (int label = boundary + 1; label <= 5; ++label) {
    rows.insert_pending(Model<Row>::make(label, representation));
  }
}

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param rows Literal rows defining the independent matrix or system.
  \param representation Storage representation selected by the control.
  \param processed Number or classification of processed rows.
  \param pending Number or classification of pending rows.
  \param preserve_order Whether to retain the entry sequence of row
    identities.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
template <typename Row>
bool
matches(const Linear_System<Row>& rows, Representation representation,
        const std::vector<int>& processed, const std::vector<int>& pending,
        bool preserve_order) {
  if (!rows.OK() || rows.num_rows() != processed.size() + pending.size() ||
      rows.first_pending_row() != processed.size() ||
      rows.space_dimension() != 1) {
    return false;
  }
  for (bool in_pending : {false, true}) {
    const std::vector<int>& wanted = in_pending ? pending : processed;
    const dimension_type begin = in_pending ? rows.first_pending_row() : 0;
    std::vector<bool> seen(wanted.size(), false);
    for (dimension_type i = 0; i != wanted.size(); ++i) {
      bool found = false;
      for (dimension_type j = 0; j != wanted.size(); ++j) {
        if (!seen[j] && (!preserve_order || i == j) &&
            rows[begin + i].is_equal_to(
              Model<Row>::make(wanted[j], representation))) {
          seen[j] = true;
          found = true;
          break;
        }
      }
      if (!found) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param which Selected literal reference case.
  \param representation Storage representation selected by the control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
template <typename Row>
bool
scenario(unsigned which, Representation representation) {
  Linear_System<Row> rows(NECESSARILY_CLOSED, representation);
  if (which == 0) {
    for (int label : {1, 2, 3}) {
      rows.insert(Model<Row>::make(label, representation));
    }
    rows.sort_rows();
    rows.insert_pending(Model<Row>::make(4, representation));
    rows.insert_pending(Model<Row>::make(5, representation));
    // Locate the literal row to delete without assuming a representation's
    // ordering of rational point numerators and divisors.
    dimension_type victim = rows.num_rows();
    for (dimension_type i = 0; i != rows.first_pending_row(); ++i) {
      if (rows[i].is_equal_to(Model<Row>::make(2, representation))) {
        victim = i;
      }
    }
    if (victim >= rows.first_pending_row()) {
      return false;
    }
    rows.remove_row(victim, true);
    return rows.is_sorted() &&
           matches(rows, representation, {1, 3}, {4, 5}, false);
  }
  if (which == 1) {
    for (int label : {1, 2, 3}) {
      rows.insert(Model<Row>::make(label, representation));
    }
    rows.remove_row(0, false);
    rows.insert(Model<Row>::make(4, representation));
    return matches(rows, representation, {2, 3, 4}, {}, false);
  }
  fill(rows, representation, which == 2 ? 2 : 3);
  if (which == 2) {
    rows.remove_row(
      3, false); // Delete pending label4; processed prefix is untouched.
    return matches(rows, representation, {1, 2}, {3, 5}, false);
  }
  if (which == 3) {
    rows.remove_rows(std::vector<dimension_type>{1, 4});
    return matches(rows, representation, {1, 3}, {4}, true);
  }
  if (which == 4) {
    rows.remove_rows(std::vector<dimension_type>{0, 2});
    return matches(rows, representation, {2}, {4, 5}, true);
  }
  if (which == 5) {
    rows.remove_rows(std::vector<dimension_type>{3, 4});
    if (!matches(rows, representation, {1, 2, 3}, {}, true)) {
      return false;
    }
    rows.insert(Model<Row>::make(6, representation));
    return matches(rows, representation, {1, 2, 3, 6}, {}, true);
  }
  rows.remove_rows(std::vector<dimension_type>{});
  if (!matches(rows, representation, {1, 2, 3}, {4, 5}, true)) {
    return false;
  }
  rows.remove_rows(std::vector<dimension_type>{0, 1, 2, 3, 4});
  if (!rows.OK() || rows.num_rows() != 0 || rows.first_pending_row() != 0) {
    return false;
  }
  rows.insert(Model<Row>::make(7, representation));
  rows.insert_pending(Model<Row>::make(8, representation));
  rows.remove_rows(std::vector<dimension_type>{1});
  return matches(rows, representation, {7}, {}, true);
}

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \param which Selected literal reference case.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
all_rows(unsigned which) {
  for (Representation representation : {DENSE, SPARSE}) {
    if (!scenario<Constraint>(which, representation) ||
        !scenario<Generator>(which, representation) ||
        !scenario<Grid_Generator>(which, representation)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
sorted_single_removal_preserves_the_pending_boundary() {
  return all_rows(0);
}

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
processed_only_single_removal_preserves_the_survivor_set() {
  return all_rows(1);
}

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
pending_single_removal_preserves_processed_rows() {
  return all_rows(2);
}

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
mixed_indexed_removal_preserves_order_and_status() {
  return all_rows(3);
}

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
processed_indexed_removal_preserves_pending_rows() {
  return all_rows(4);
}

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
pending_indexed_removal_allows_processed_reuse() {
  return all_rows(5);
}

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
empty_and_complete_index_lists_allow_owned_reuse() {
  return all_rows(6);
}

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \param label Diagnostic label identifying the selected control.
  \param representation Storage representation selected by the control.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
Generator
nnc_point(int label, Representation representation) {
  NNC_Polyhedron owner(1);
  owner.add_constraint(3 * Variable(0) == label);
  for (const Generator& row : owner.minimized_generators()) {
    if (row.is_point()) {
      return Generator(row, representation);
    }
  }
  throw std::logic_error("Singleton generator system has no included point.");
}

/*!
  \brief Check linear-system removal histories against exact survivor
    sequences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
nnc_indexed_removal_retains_point_and_closure_membership() {
  const Variable A(0);
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_System<Generator> rows(NOT_NECESSARILY_CLOSED, representation);
    rows.insert(nnc_point(1, representation));
    rows.insert(nnc_point(2, representation));
    rows.insert(nnc_point(3, representation));
    rows.insert_pending(closure_point(4 * A, 3, representation));
    rows.insert_pending(nnc_point(5, representation));
    rows.remove_rows(std::vector<dimension_type>{1, 4});
    if (!rows.OK() || rows.topology() != NOT_NECESSARILY_CLOSED ||
        rows.num_rows() != 3 || rows.first_pending_row() != 2 ||
        !rows[0].is_point() || !rows[1].is_point() ||
        !rows[2].is_closure_point() ||
        !rows[0].is_equal_to(nnc_point(1, representation)) ||
        !rows[1].is_equal_to(nnc_point(3, representation)) ||
        !rows[2].is_equal_to(closure_point(4 * A, 3, representation))) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(sorted_single_removal_preserves_the_pending_boundary);
DO_TEST(processed_only_single_removal_preserves_the_survivor_set);
DO_TEST(pending_single_removal_preserves_processed_rows);
DO_TEST(mixed_indexed_removal_preserves_order_and_status);
DO_TEST(processed_indexed_removal_preserves_pending_rows);
DO_TEST(pending_indexed_removal_allows_processed_reuse);
DO_TEST(empty_and_complete_index_lists_allow_owned_reuse);
DO_TEST(nnc_indexed_removal_retains_point_and_closure_membership);
END_MAIN

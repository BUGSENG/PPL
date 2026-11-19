/* Test mixed single-row deletion against literal survivor partitions.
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

namespace {

template <typename Row>
struct Row_Model;

/*!
  \brief Compare mixed row deletions with exact survivor and
    pending-partition models.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
template <>
struct Row_Model<Constraint> {
  /*!
    \brief Compare mixed row deletions with exact survivor and
      pending-partition models.
    \param label Diagnostic label identifying the selected control.
    \param rep Storage representation selected by the control.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000412
    @verifies PPL-SPEC-000413
  */
  static Constraint
  make(int label, Representation rep) {
    return Constraint(Constraint(Variable(0) >= label), rep);
  }

  /*!
    \brief Compare mixed row deletions with exact survivor and
      pending-partition models.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-000412
    @verifies PPL-SPEC-000413
  */
  static const char*
  name() {
    return "Constraint";
  }
};

/*!
  \brief Compare mixed row deletions with exact survivor and
    pending-partition models.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
template <>
struct Row_Model<Generator> {
  /*!
    \brief Compare mixed row deletions with exact survivor and
      pending-partition models.
    \param label Diagnostic label identifying the selected control.
    \param rep Storage representation selected by the control.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000412
    @verifies PPL-SPEC-000413
  */
  static Generator
  make(int label, Representation rep) {
    return point(label * Variable(0), 3, rep);
  }

  /*!
    \brief Compare mixed row deletions with exact survivor and
      pending-partition models.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-000412
    @verifies PPL-SPEC-000413
  */
  static const char*
  name() {
    return "Generator";
  }
};

/*!
  \brief Compare mixed row deletions with exact survivor and
    pending-partition models.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
template <>
struct Row_Model<Grid_Generator> {
  /*!
    \brief Compare mixed row deletions with exact survivor and
      pending-partition models.
    \param label Diagnostic label identifying the selected control.
    \param rep Storage representation selected by the control.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000412
    @verifies PPL-SPEC-000413
  */
  static Grid_Generator
  make(int label, Representation rep) {
    return parameter(label * Variable(0), 3, rep);
  }

  /*!
    \brief Compare mixed row deletions with exact survivor and
      pending-partition models.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-000412
    @verifies PPL-SPEC-000413
  */
  static const char*
  name() {
    return "Grid_Generator";
  }
};

/*!
  \brief Compare mixed row deletions with exact survivor and
    pending-partition models.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
struct Literal_Case {
  const char* name;
  std::vector<int> processed;
  std::vector<int> pending;
  dimension_type deleted_index;
  std::vector<int> surviving_processed;
  std::vector<int> surviving_pending;
  bool keep_sorted = false;
  bool require_unsorted = false;
};

/*!
  \brief These are literal deletions of original row labels in each status
    class. No expected permutation is computed from the library's swap
    sequence.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
const Literal_Case cases[] = {
  {"first_processed", {1, 2, 3}, {4, 5}, 0, {2, 3}, {4, 5}},
  {"middle_processed", {1, 2, 3}, {4, 5}, 1, {1, 3}, {4, 5}},
  {"last_processed", {1, 2, 3}, {4, 5}, 2, {1, 2}, {4, 5}},
  {"minimal_mixed_partition", {1, 2}, {3}, 0, {2}, {3}},
  {"only_processed", {1}, {2, 3}, 0, {}, {2, 3}},
  {"middle_pending", {1, 2, 3}, {4, 5, 6}, 4, {1, 2, 3}, {4, 6}},
  {"first_pending", {1, 2, 3}, {4, 5}, 3, {1, 2, 3}, {5}},
  {"last_pending", {1, 2, 3}, {4, 5}, 4, {1, 2, 3}, {4}},
  {"no_pending", {1, 2, 3}, {}, 1, {1, 3}, {}},
  {"all_pending", {}, {1, 2, 3}, 1, {}, {1, 3}},
  {"processed_singleton", {1}, {}, 0, {}, {}},
  {"pending_singleton", {}, {1}, 0, {}, {}},
  // The repeated1 with2 between forces an insertion descent in either
  // possible order of the distinct rows1 and2; no sorted flag is forged.
  {"unsorted_keep_true",
   {1, 2, 1, 3},
   {4, 5},
   1,
   {1, 1, 3},
   {4, 5},
   true,
   true}};

/*!
  \brief Compare mixed row deletions with exact survivor and
    pending-partition models.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param rows Literal rows defining the independent matrix or system.
  \param rep Storage representation selected by the control.
  \param processed Number or classification of processed rows.
  \param pending Number or classification of pending rows.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
template <typename Row>
bool
matches(const Linear_System<Row>& rows, Representation rep,
        const std::vector<int>& processed, const std::vector<int>& pending) {
  if (!rows.OK() || rows.topology() != NECESSARILY_CLOSED ||
      rows.representation() != rep || rows.space_dimension() != 1 ||
      rows.num_rows() != processed.size() + pending.size() ||
      rows.first_pending_row() != processed.size()) {
    return false;
  }
  for (bool pending_class : {false, true}) {
    const auto& wanted = pending_class ? pending : processed;
    const dimension_type first = pending_class ? processed.size() : 0;
    std::vector<bool> seen(wanted.size(), false);
    for (dimension_type k = 0; k != wanted.size(); ++k) {
      bool found = false;
      for (dimension_type j = 0; j != wanted.size(); ++j) {
        if (!seen[j] && rows[first + k].is_equal_to(
                          Row_Model<Row>::make(wanted[j], rep))) {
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
  \brief Compare mixed row deletions with exact survivor and
    pending-partition models.
  \tparam Row Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
template <typename Row>
bool
row_kind_cases() {
  for (Representation rep : {DENSE, SPARSE}) {
    for (const Literal_Case& model : cases) {
      Linear_System<Row> rows(NECESSARILY_CLOSED, rep);
      for (int label : model.processed) {
        rows.insert(Row_Model<Row>::make(label, rep));
      }
      for (int label : model.pending) {
        rows.insert_pending(Row_Model<Row>::make(label, rep));
      }
      if (!matches(rows, rep, model.processed, model.pending)) {
        return false;
      }
      if (model.require_unsorted && rows.is_sorted()) {
        return false;
      }
      // This public full-copy constructor preserves pending classifications.
      const Linear_System<Row> snapshot(
        rows, typename Linear_System<Row>::With_Pending{});
      rows.remove_row(model.deleted_index, model.keep_sorted);
      if (!matches(rows, rep, model.surviving_processed,
                   model.surviving_pending) ||
          !matches(snapshot, rep, model.processed, model.pending)) {
        nout << "FAILED literal case " << Row_Model<Row>::name() << ' '
             << (rep == DENSE ? "DENSE " : "SPARSE ") << model.name << '\n';
        rows.ascii_dump(nout);
        return false;
      }
      if (rows.num_rows() == 0) {
        rows.insert(Row_Model<Row>::make(7, rep));
        rows.insert_pending(Row_Model<Row>::make(8, rep));
        if (!matches(rows, rep, {7}, {8})) {
          return false;
        }
        rows.remove_row(1, false);
        if (!matches(rows, rep, {7}, {})) {
          return false;
        }
        rows.remove_row(0, false);
        if (!matches(rows, rep, {}, {})) {
          return false;
        }
      }
      nout << "LITERAL_CASE_PASS " << Row_Model<Row>::name() << ' '
           << (rep == DENSE ? "DENSE " : "SPARSE ") << model.name << '\n';
    }
    // A genuinely sorted processed prefix takes the unchanged stable path.
    Linear_System<Row> sorted(NECESSARILY_CLOSED, rep);
    for (int label : {1, 2, 3}) {
      sorted.insert(Row_Model<Row>::make(label, rep));
    }
    sorted.sort_rows();
    sorted.insert_pending(Row_Model<Row>::make(4, rep));
    sorted.insert_pending(Row_Model<Row>::make(5, rep));
    if (!sorted.is_sorted() || !matches(sorted, rep, {1, 2, 3}, {4, 5})) {
      return false;
    }
    dimension_type victim = sorted.first_pending_row();
    for (dimension_type i = 0; i != sorted.first_pending_row(); ++i) {
      if (sorted[i].is_equal_to(Row_Model<Row>::make(2, rep))) {
        victim = i;
      }
    }
    if (victim == sorted.first_pending_row()) {
      return false;
    }
    sorted.remove_row(victim, true);
    if (!sorted.is_sorted() || !matches(sorted, rep, {1, 3}, {4, 5})) {
      return false;
    }
    nout << "LITERAL_CASE_PASS " << Row_Model<Row>::name() << ' '
         << (rep == DENSE ? "DENSE " : "SPARSE ") << "sorted_keep_true\n";
  }
  return true;
}

/*!
  \brief Compare mixed row deletions with exact survivor and
    pending-partition models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
constraint_rows_retain_exact_survivors_and_pending_classification() {
  return row_kind_cases<Constraint>();
}

/*!
  \brief Compare mixed row deletions with exact survivor and
    pending-partition models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
point_rows_retain_exact_rational_coordinates_and_pending_classification() {
  return row_kind_cases<Generator>();
}

/*!
  \brief Compare mixed row deletions with exact survivor and
    pending-partition models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
parameter_rows_retain_exact_stored_steps_and_pending_classification() {
  // Parameter rows are compared as literal stored rational steps, without
  // equating distinct vectors on the basis of any generated-lattice hull.
  return row_kind_cases<Grid_Generator>();
}

/*!
  \brief Compare mixed row deletions with exact survivor and
    pending-partition models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
bool
deleting_an_independent_constraint_changes_the_correct_halfspace() {
  const Variable A(0), B(1), C(2);
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_System<Constraint> rows(NECESSARILY_CLOSED, rep);
    rows.insert(Constraint(Constraint(A >= 0), rep));
    rows.insert(Constraint(Constraint(B >= 0), rep));
    rows.insert_pending(Constraint(Constraint(C >= 0), rep));
    rows.remove_row(0, false);
    Constraint expected_B(B >= 0, rep);
    expected_B.set_space_dimension(3);
    const Constraint expected_C(C >= 0, rep);
    if (!rows.OK() || rows.space_dimension() != 3 ||
        rows.first_pending_row() != 1 || rows.num_rows() != 2 ||
        !rows[0].is_equal_to(expected_B) ||
        !rows[1].is_equal_to(expected_C)) {
      return false;
    }
    C_Polyhedron actual(3);
    for (const Constraint& row : rows) {
      actual.add_constraint(row);
    }
    C_Polyhedron expected(3);
    expected.add_constraint(B >= 0);
    expected.add_constraint(C >= 0);
    if (actual != expected ||
        actual.relation_with(point(-A)) != Poly_Gen_Relation::subsumes() ||
        actual.relation_with(point(-B)) != Poly_Gen_Relation::nothing()) {
      return false;
    }
    nout << "SEMANTIC_HALFSPACE_PASS " << (rep == DENSE ? "DENSE" : "SPARSE")
         << '\n';
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(constraint_rows_retain_exact_survivors_and_pending_classification);
DO_TEST(
  point_rows_retain_exact_rational_coordinates_and_pending_classification);
DO_TEST(parameter_rows_retain_exact_stored_steps_and_pending_classification);
DO_TEST(deleting_an_independent_constraint_changes_the_correct_halfspace);
END_MAIN

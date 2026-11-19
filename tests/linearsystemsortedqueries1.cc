/* Test public linear-system processed-row sortedness histories.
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
#include <initializer_list>

namespace {

template <typename Row>
struct Model;

/*!
  \brief Check processed and pending row ordering against literal sequences.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
template <>
struct Model<Constraint> {
  /*!
    \brief Check processed and pending row ordering against literal
      sequences.
    \param label Diagnostic label identifying the selected control.
    \param representation Storage representation selected by the control.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000408
    @verifies PPL-SPEC-000419
    @verifies PPL-SPEC-000420
  */
  static Constraint
  make(int label, Representation representation) {
    return Constraint(Constraint(Variable(0) >= label), representation);
  }
};

/*!
  \brief Check processed and pending row ordering against literal sequences.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
template <>
struct Model<Generator> {
  /*!
    \brief Check processed and pending row ordering against literal
      sequences.
    \param label Diagnostic label identifying the selected control.
    \param representation Storage representation selected by the control.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000408
    @verifies PPL-SPEC-000419
    @verifies PPL-SPEC-000420
  */
  static Generator
  make(int label, Representation representation) {
    return point(label * Variable(0), 3, representation);
  }
};

/*!
  \brief Check processed and pending row ordering against literal sequences.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
template <>
struct Model<Grid_Generator> {
  /*!
    \brief Check processed and pending row ordering against literal
      sequences.
    \param label Diagnostic label identifying the selected control.
    \param representation Storage representation selected by the control.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000408
    @verifies PPL-SPEC-000419
    @verifies PPL-SPEC-000420
  */
  static Grid_Generator
  make(int label, Representation representation) {
    return parameter(label * Variable(0), 3, representation);
  }
};

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param rows Literal rows defining the independent matrix or system.
  \param representation Storage representation selected by the control.
  \param processed Number or classification of processed rows.
  \param pending Number or classification of pending rows.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
template <typename Row>
bool
metadata(const Linear_System<Row>& rows, Representation representation,
         dimension_type processed, dimension_type pending) {
  if (!rows.OK() || rows.representation() != representation ||
      rows.topology() != NECESSARILY_CLOSED || rows.space_dimension() != 1 ||
      rows.num_rows() != processed + pending ||
      rows.first_pending_row() != processed ||
      rows.num_pending_rows() != pending) {
    return false;
  }
  for (dimension_type i = 0; i != rows.num_rows(); ++i) {
    if (!rows[i].OK() || rows[i].space_dimension() != 1 ||
        rows[i].representation() != representation) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param rows Literal rows defining the independent matrix or system.
  \param begin First element of the selected half-open reference range.
  \param representation Storage representation selected by the control.
  \param labels Diagnostic labels for the reference cases.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
template <typename Row>
bool
sequence(const Linear_System<Row>& rows, dimension_type begin,
         Representation representation, std::initializer_list<int> labels) {
  if (begin + labels.size() > rows.num_rows()) {
    return false;
  }
  for (int label : labels) {
    if (!rows[begin].is_equal_to(Model<Row>::make(label, representation))) {
      return false;
    }
    ++begin;
  }
  return true;
}

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param rows Literal rows defining the independent matrix or system.
  \param representation Storage representation selected by the control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
template <typename Row>
bool
two_literal_rows(const Linear_System<Row>& rows,
                 Representation representation) {
  const Row one = Model<Row>::make(1, representation);
  const Row two = Model<Row>::make(2, representation);
  // Do not assume a comparator's order of rational numerators/divisors.
  return rows.num_rows() == 2 &&
         ((rows[0].is_equal_to(one) && rows[1].is_equal_to(two)) ||
          (rows[0].is_equal_to(two) && rows[1].is_equal_to(one)));
}

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param representation Storage representation selected by the control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
template <typename Row>
bool
processed_descent(Representation representation) {
  Linear_System<Row> rows(NECESSARILY_CLOSED, 1, representation);
  for (int label : {1, 2, 1}) {
    rows.insert(Model<Row>::make(label, representation));
  }
  // For any strict order of two distinct rows x,y, x,y,x has a descent.
  // Their equality/distinctness is fixed by the literal coefficient models.
  if (!metadata(rows, representation, 3, 0) ||
      !sequence(rows, 0, representation, {1, 2, 1}) || rows.is_sorted() ||
      rows.check_sorted()) {
    return false;
  }
  rows.sort_rows();
  return metadata(rows, representation, 2, 0) &&
         two_literal_rows(rows, representation) && rows.is_sorted() &&
         rows.check_sorted();
}

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param representation Storage representation selected by the control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
template <typename Row>
bool
pending_tail_and_copy_boundaries(Representation representation) {
  using System = Linear_System<Row>;
  System source(NECESSARILY_CLOSED, 1, representation);
  source.insert(Model<Row>::make(1, representation));
  source.insert(Model<Row>::make(2, representation));
  source.sort_rows();
  for (int label : {1, 2, 1}) {
    source.insert_pending(Model<Row>::make(label, representation));
  }
  if (!metadata(source, representation, 2, 3) ||
      !sequence(source, 2, representation, {1, 2, 1}) ||
      !source.is_sorted() || !source.check_sorted()) {
    return false;
  }
  // check_sorted() classifies the processed prefix. The unsorted tail is
  // deliberately pending; do not promote it with unset_pending_rows() while
  // the true sorted flag still describes only that processed prefix.
  for (Representation destination :
       {representation, representation == DENSE ? SPARSE : DENSE}) {
    System preserved(source, destination, typename System::With_Pending());
    System promoted(source, destination);
    if (!metadata(preserved, destination, 2, 3) ||
        !sequence(preserved, 2, destination, {1, 2, 1}) ||
        !preserved.is_sorted() || !preserved.check_sorted() ||
        !metadata(promoted, destination, 5, 0) ||
        !sequence(promoted, 2, destination, {1, 2, 1}) ||
        promoted.is_sorted() || promoted.check_sorted()) {
      return false;
    }
    promoted.sort_rows();
    if (!metadata(promoted, destination, 2, 0) ||
        !two_literal_rows(promoted, destination) || !promoted.is_sorted() ||
        !promoted.check_sorted()) {
      return false;
    }
    preserved.clear();
  }
  return metadata(source, representation, 2, 3) &&
         sequence(source, 2, representation, {1, 2, 1}) &&
         source.is_sorted() && source.check_sorted();
}

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param representation Storage representation selected by the control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
template <typename Row>
bool
zero_prefix_singleton_and_duplicate_boundaries(
  Representation representation) {
  using System = Linear_System<Row>;
  System rows(NECESSARILY_CLOSED, 1, representation);
  if (!metadata(rows, representation, 0, 0) || !rows.is_sorted() ||
      !rows.check_sorted()) {
    return false;
  }
  for (int label : {1, 2, 1}) {
    rows.insert_pending(Model<Row>::make(label, representation));
  }
  System preserved(rows, typename System::With_Pending());
  System promoted(rows);
  if (!metadata(rows, representation, 0, 3) ||
      !sequence(rows, 0, representation, {1, 2, 1}) || !rows.is_sorted() ||
      !rows.check_sorted() || !metadata(preserved, representation, 0, 3) ||
      !preserved.is_sorted() || !preserved.check_sorted() ||
      !metadata(promoted, representation, 3, 0) ||
      !sequence(promoted, 0, representation, {1, 2, 1}) ||
      promoted.is_sorted() || promoted.check_sorted()) {
    return false;
  }
  rows.clear();
  rows.insert(Model<Row>::make(1, representation));
  if (!metadata(rows, representation, 1, 0) || !rows.is_sorted() ||
      !rows.check_sorted()) {
    return false;
  }
  rows.insert(Model<Row>::make(1, representation));
  // The documented query checks ordering, without requiring uniqueness.
  if (!metadata(rows, representation, 2, 0) ||
      !sequence(rows, 0, representation, {1, 1}) || !rows.is_sorted() ||
      !rows.check_sorted()) {
    return false;
  }
  rows.sort_rows();
  return metadata(rows, representation, 1, 0) &&
         sequence(rows, 0, representation, {1}) && rows.is_sorted() &&
         rows.check_sorted();
}

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param representation Storage representation selected by the control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
template <typename Row>
bool
promotion_after_a_genuine_false_sorted_flag(Representation representation) {
  Linear_System<Row> rows(NECESSARILY_CLOSED, 1, representation);
  for (int label : {1, 2, 1}) {
    rows.insert(Model<Row>::make(label, representation));
  }
  for (int label : {2, 1, 2}) {
    rows.insert_pending(Model<Row>::make(label, representation));
  }
  if (!metadata(rows, representation, 3, 3) || rows.is_sorted() ||
      rows.check_sorted()) {
    return false;
  }
  // Ordinary insertions already established the false flag. Expanding the
  // processed prefix now preserves that valid invariant; no flag setter is
  // used, and no unsorted rows are placed under a true sorted declaration.
  rows.unset_pending_rows();
  if (!metadata(rows, representation, 6, 0) ||
      !sequence(rows, 0, representation, {1, 2, 1, 2, 1, 2}) ||
      rows.is_sorted() || rows.check_sorted()) {
    return false;
  }
  rows.sort_rows();
  return metadata(rows, representation, 2, 0) &&
         two_literal_rows(rows, representation) && rows.is_sorted() &&
         rows.check_sorted();
}

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param history Selected sequence of ownership or state transitions.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
template <typename Row>
bool
all_representations(unsigned history) {
  for (Representation representation : {DENSE, SPARSE}) {
    if (history == 0 && !processed_descent<Row>(representation)) {
      return false;
    }
    if (history == 1 &&
        !pending_tail_and_copy_boundaries<Row>(representation)) {
      return false;
    }
    if (history == 2 && !zero_prefix_singleton_and_duplicate_boundaries<Row>(
                          representation)) {
      return false;
    }
    if (history == 3 &&
        !promotion_after_a_genuine_false_sorted_flag<Row>(representation)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \param history Selected sequence of ownership or state transitions.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
bool
all_row_families(unsigned history) {
  return all_representations<Constraint>(history) &&
         all_representations<Generator>(history) &&
         all_representations<Grid_Generator>(history);
}

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
bool
processed_rows_detect_a_real_descent_and_sort_to_literal_unique_rows() {
  return all_row_families(0);
}

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
bool
sorted_prefix_and_unsorted_pending_tail_have_distinct_copy_classifications() {
  return all_row_families(1);
}

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
bool
empty_prefix_singletons_and_duplicates_obey_processed_ordering() {
  return all_row_families(2);
}

/*!
  \brief Check processed and pending row ordering against literal sequences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000408
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
*/
bool
promotion_from_a_genuine_unsorted_state_preserves_valid_status() {
  return all_row_families(3);
}

} // namespace

BEGIN_MAIN
DO_TEST(processed_rows_detect_a_real_descent_and_sort_to_literal_unique_rows);
DO_TEST(
  sorted_prefix_and_unsorted_pending_tail_have_distinct_copy_classifications);
DO_TEST(empty_prefix_singletons_and_duplicates_obey_processed_ordering);
DO_TEST(promotion_from_a_genuine_unsorted_state_preserves_valid_status);
END_MAIN

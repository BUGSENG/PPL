/* Grid-generator dimension, identity and input histories.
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
#include <algorithm>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000416
  @verifies PPL-SPEC-000420
  @verifies PPL-SPEC-000422
  @verifies PPL-SPEC-000423
*/
using Labels = std::vector<int>;

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000416
  @verifies PPL-SPEC-000420
  @verifies PPL-SPEC-000422
  @verifies PPL-SPEC-000423
*/
template <typename Row>
Row
labelled_row(int label, Representation r) {
  const Variable x(0), y(1);
  if constexpr (std::is_same<Row, Constraint>::value) {
    Constraint result = x + y >= Coefficient(label);
    result.set_representation(r);
    return result;
  } else if constexpr (std::is_same<Row, Generator>::value) {
    return point(Coefficient(label) * x + y, Coefficient(2), r);
  } else {
    return grid_point(Coefficient(label) * x + y, Coefficient(2), r);
  }
}

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000416
  @verifies PPL-SPEC-000420
  @verifies PPL-SPEC-000422
  @verifies PPL-SPEC-000423
*/
template <typename Row>
bool
matches(const Linear_System<Row>& system, const Labels& expected,
        dimension_type boundary, Representation r) {
  if (!system.OK() || system.space_dimension() != 2 ||
      system.num_rows() != expected.size() ||
      system.first_pending_row() != boundary ||
      system.representation() != r) {
    return false;
  }
  for (dimension_type i = 0; i < expected.size(); ++i) {
    const Row& row = system[i];
    if (row.space_dimension() != 2 || row.representation() != r ||
        row.coefficient(Variable(1)) != 1) {
      return false;
    }
    if constexpr (std::is_same<Row, Constraint>::value) {
      if (!row.is_nonstrict_inequality() ||
          row.coefficient(Variable(0)) != 1 ||
          row.inhomogeneous_term() != -expected[i]) {
        return false;
      }
    } else if (!row.is_point() ||
               row.coefficient(Variable(0)) != expected[i] ||
               row.divisor() != 2) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000416
  @verifies PPL-SPEC-000420
*/
template <typename Row>
Labels
ordered(Labels labels, Representation r) {
  std::sort(labels.begin(), labels.end(), [r](int left, int right) {
    return compare(labelled_row<Row>(left, r), labelled_row<Row>(right, r)) <
           0;
  });
  return labels;
}

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000416
  @verifies PPL-SPEC-000420
  @verifies PPL-SPEC-000422
  @verifies PPL-SPEC-000423
*/
template <typename Row>
Linear_System<Row>
system_from(const Labels& input, dimension_type boundary, Representation r) {
  Linear_System<Row> result(NECESSARILY_CLOSED, dimension_type(2), r);
  for (int label : input) {
    result.insert_pending(labelled_row<Row>(label, r));
  }
  result.set_sorted(false);
  result.set_index_first_pending_row(boundary);
  return result;
}

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000416
*/
template <typename Row>
bool
recycled_insertion_states() {
  for (Representation r : {DENSE, SPARSE}) {
    const Labels sequence = ordered<Row>({0, 1, 2, 3}, r);
    for (bool target_empty : {false, true}) {
      for (bool donor_after : {false, true}) {
        Labels prefix = target_empty ? Labels{} : Labels{sequence[1]};
        Labels suffix = {sequence[donor_after ? 3 : 0]};
        auto target = system_from<Row>(prefix, prefix.size(), r);
        auto donor = system_from<Row>(suffix, suffix.size(), r);
        target.set_sorted(true);
        donor.set_sorted(true);
        target.insert(donor, Recycle_Input());
        prefix.insert(prefix.end(), suffix.begin(), suffix.end());
        if (!matches(target, prefix, prefix.size(), r) ||
            target.is_sorted() != (target_empty || donor_after)) {
          return false;
        }
      }
    }
    {
      auto target = system_from<Row>({sequence[0]}, 1, r);
      auto donor = system_from<Row>({sequence[1], sequence[2]}, 1, r);
      target.set_sorted(true);
      donor.set_sorted(true);
      target.insert(donor, Recycle_Input());
      if (!matches(target, {sequence[0], sequence[1], sequence[2]}, 3, r) ||
          target.is_sorted()) {
        return false;
      }
    }
    auto target = system_from<Row>(sequence, sequence.size(), r);
    target.set_sorted(true);
    Linear_System<Row> empty(NECESSARILY_CLOSED, dimension_type(5), r);
    target.insert(empty, Recycle_Input());
    if (!matches(target, sequence, sequence.size(), r) ||
        !target.is_sorted()) {
      return false;
    }
    if constexpr (!std::is_same<Row, Grid_Generator>::value) {
      target.set_topology(NECESSARILY_CLOSED);
      if (!matches(target, sequence, sequence.size(), r)) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks concatenation and certificates against explicit literal rows.
    @verifies PPL-SPEC-000411 Checks recycled empty donors and both sorted
   boundary orders.
    @verifies PPL-SPEC-000416 Checks same-topology updates of populated
   systems.
*/
bool
recycled_empty_and_sorted_donors() {
  return recycled_insertion_states<Constraint>() &&
         recycled_insertion_states<Generator>() &&
         recycled_insertion_states<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000420
*/
template <typename Row>
bool
pending_compaction_states() {
  const std::vector<std::pair<Labels, Labels>> histories = {
    {{2}, {0, 2, 3, 4, 5}},       {{0, 3}, {1, 3, 4, 5}},
    {{1, 3}, {0, 1, 2, 3, 4, 5}}, {{1, 4}, {0, 2, 4, 5}},
    {{0, 1, 4}, {0, 1, 2, 3, 5}}, {{0, 2, 4}, {1, 3, 5}},
    {{3, 4}, {0, 0, 1, 3, 5, 5}}, {{0, 5}, {0, 1, 2, 3, 4, 5}}};
  for (Representation r : {DENSE, SPARSE}) {
    for (const auto& history : histories) {
      const Labels prefix = ordered<Row>(history.first, r);
      Labels input = prefix;
      input.insert(input.end(), history.second.begin(), history.second.end());
      auto system = system_from<Row>(input, prefix.size(), r);
      system.set_sorted(true);
      Labels suffix;
      for (int value : history.second) {
        if (std::find(prefix.begin(), prefix.end(), value) == prefix.end() &&
            std::find(suffix.begin(), suffix.end(), value) == suffix.end()) {
          suffix.push_back(value);
        }
      }
      suffix = ordered<Row>(suffix, r);
      Labels expected = prefix;
      expected.insert(expected.end(), suffix.begin(), suffix.end());
      system.sort_pending_and_remove_duplicates();
      if (!matches(system, expected, prefix.size(), r) ||
          !system.is_sorted()) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks deduplication against label-set difference and explicit pending
   order.
    @verifies PPL-SPEC-000420 Checks interleaved duplicates, prefix advances
   and uncompared tail compaction.
*/
bool
pending_duplicate_tail_histories() {
  return pending_compaction_states<Constraint>() &&
         pending_compaction_states<Generator>() &&
         pending_compaction_states<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000422
  @verifies PPL-SPEC-000423
*/
template <typename Row>
bool
ascii_and_equality_states() {
  for (Representation r : {DENSE, SPARSE}) {
    auto source = system_from<Row>({1, 2}, 2, r);
    auto unequal_count = system_from<Row>({1}, 1, r);
    unequal_count.set_space_dimension(2);
    if (source == unequal_count || !(source != unequal_count)) {
      return false;
    }
    auto unequal_value = system_from<Row>({1, 3}, 2, r);
    if (source == unequal_value || !(source != unequal_value)) {
      return false;
    }
    std::ostringstream dump;
    source.ascii_dump(dump);
    const std::vector<std::string> invalid = {
      "topology",
      "topology NECESSARILY_CLOSED",
      "topology NECESSARILY_CLOSED 1",
      "topology NECESSARILY_CLOSED 1 x 2 SPARSE",
      "topology NECESSARILY_CLOSED 1 x 2 SPARSE (not_sorted)",
      "topology NECESSARILY_CLOSED 1 x 2 SPARSE (not_sorted) wrong 0",
      "topology NECESSARILY_CLOSED 1 x 2 SPARSE (not_sorted) index_first_pending",
      "topology NECESSARILY_CLOSED 1 x 2 SPARSE (not_sorted) index_first_pending nonsense",
      "topology NECESSARILY_CLOSED 1 x 2 SPARSE (not_sorted) index_first_pending 0"};
    for (const std::string& text : invalid) {
      auto target = system_from<Row>({4}, 1, r);
      std::istringstream bad(text);
      if (target.ascii_load(bad)) {
        return false;
      }
      target.clear();
      std::istringstream valid(dump.str());
      if (!target.ascii_load(valid) || !matches(target, {1, 2}, 2, r)) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks literal inequality and rejected incomplete encodings followed by
   recovery.
    @verifies PPL-SPEC-000422 Checks unequal row counts and unequal
   corresponding row values.
    @verifies PPL-SPEC-000423 Checks incomplete topology, pending-index and
   row payload rejection with reload.
*/
bool
sequence_inequality_and_ascii_retry() {
  return ascii_and_equality_states<Constraint>() &&
         ascii_and_equality_states<Generator>() &&
         ascii_and_equality_states<Grid_Generator>();
}

/*! Checks projected exact coordinates and processed/pending partitions.
    @verifies PPL-SPEC-000412 Checks removal of processed directions while
   pending rows remain.
    @verifies PPL-SPEC-000414 Checks dropped polyhedral directions, retained
   zero grid directions and rational points.
*/
bool
collapsed_direction_removal_with_pending_rows() {
  const Variable x(0), y(1);
  const Variables_Set removed(x);
  for (Representation r : {DENSE, SPARSE}) {
    for (bool ray_first : {false, true}) {
      Linear_System<Generator> system(NECESSARILY_CLOSED, r);
      system.insert(ray_first ? ray(x, r) : line(x, r));
      system.insert(point(y, Coefficient(2), r));
      system.insert(line(y, r));
      system.set_index_first_pending_row(1);
      system.set_sorted(false);
      system.remove_space_dimensions(removed);
      if (!system.OK() || system.space_dimension() != 1 ||
          system.num_rows() != 2 || system.first_pending_row() != 0 ||
          !system[0].is_line() || system[0].coefficient(x) != 1 ||
          !system[1].is_point() || system[1].coefficient(x) != 1 ||
          system[1].divisor() != 2) {
        return false;
      }
    }
    Linear_System<Grid_Generator> grid(NECESSARILY_CLOSED, r);
    grid.insert(grid_line(x, r));
    grid.insert(grid_point(y, Coefficient(2), r));
    grid.insert(grid_line(y, r));
    grid.set_index_first_pending_row(1);
    grid.set_sorted(false);
    grid.remove_space_dimensions(removed);
    if (!grid.OK() || grid.space_dimension() != 1 || grid.num_rows() != 3 ||
        grid.first_pending_row() != 1 || !grid[0].is_line() ||
        grid[0].coefficient(x) != 0 || !grid[1].is_point() ||
        grid[1].coefficient(x) != 1 || grid[1].divisor() != 2 ||
        !grid[2].is_line() || grid[2].coefficient(x) != 1) {
      return false;
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-000411
*/
template <typename Row>
bool
copied_processed_sequences() {
  for (Representation target_r : {DENSE, SPARSE}) {
    const Labels sequence = ordered<Row>({0, 1, 2, 3}, target_r);
    for (Representation source_r : {DENSE, SPARSE}) {
      for (bool target_empty : {false, true}) {
        for (bool target_certified : {false, true}) {
          for (bool source_certified : {false, true}) {
            for (bool source_pending : {false, true}) {
              for (bool donor_after : {false, true}) {
                Labels prefix = target_empty ? Labels{} : Labels{sequence[1]};
                const Labels suffix = {sequence[donor_after ? 3 : 0]};
                auto target = system_from<Row>(prefix, prefix.size(), target_r);
                auto source = system_from<Row>(suffix, source_pending ? 0 : 1,
                                               source_r);
                target.set_sorted(target_certified);
                source.set_sorted(source_certified);
                std::ostringstream before, after;
                source.ascii_dump(before);
                target.insert(source);
                source.ascii_dump(after);
                prefix.insert(prefix.end(), suffix.begin(), suffix.end());
                const bool expected_certificate = target_certified &&
                  source_certified && !source_pending &&
                  (target_empty || donor_after);
                if (!matches(target, prefix, prefix.size(), target_r) ||
                    target.is_sorted() != expected_certificate ||
                    !matches(source, suffix, source_pending ? 0 : 1, source_r) ||
                    before.str() != after.str()) {
                  return false;
                }
              }
            }
          }
          auto target = system_from<Row>(sequence, sequence.size(), target_r);
          target.set_sorted(target_certified);
          // Empty processed insertion does not require matching dimensions.
          Linear_System<Row> empty(NECESSARILY_CLOSED, dimension_type(5), source_r);
          target.insert(empty);
          if (!matches(target, sequence, sequence.size(), target_r) ||
              target.is_sorted() != target_certified) {
            return false;
          }
        }
      }
    }
    for (const Labels& prefix : {Labels{}, Labels{sequence[0]}, sequence}) {
      auto self = system_from<Row>(prefix, prefix.size(), target_r);
      self.set_sorted(true);
      self.insert(self);
      Labels expected = prefix;
      expected.insert(expected.end(), prefix.begin(), prefix.end());
      if (!matches(self, expected, expected.size(), target_r) ||
          self.is_sorted() != (prefix.size() <= 1)) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks integration and conservative ordering of copied row sequences.
    @verifies PPL-SPEC-000411 Checks certified/uncertified inputs, pending
    donors, both concatenation orders, source ownership and processed self-copy.
*/
bool
processed_copy_preserves_ordering_certificates() {
  return copied_processed_sequences<Constraint>() &&
         copied_processed_sequences<Generator>() &&
         copied_processed_sequences<Grid_Generator>();
}

} // namespace

BEGIN_MAIN
DO_TEST(recycled_empty_and_sorted_donors);
DO_TEST(pending_duplicate_tail_histories);
DO_TEST(sequence_inequality_and_ascii_retry);
DO_TEST(collapsed_direction_removal_with_pending_rows);
DO_TEST(processed_copy_preserves_ordering_certificates);
END_MAIN

/* Internal linear-system container and bookkeeping contracts.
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
#include "throw_on_allocation.hh"
#include <algorithm>
#include <array>
#include <iterator>
#include <set>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000423
*/
using Labels = std::vector<int>;

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000423
*/
template <typename Row>
Row
make_row(int label, Representation r, Topology topology) {
  const Variable x(0), y(1);
  Row row = [&]() -> Row {
    if constexpr (std::is_same<Row, Constraint>::value) {
      return x + y >= Coefficient(label);
    } else if constexpr (std::is_same<Row, Generator>::value) {
      return point(Coefficient(label) * x + y, Coefficient(2), r);
    } else {
      return grid_point(Coefficient(label) * x + y, Coefficient(2), r);
    }
  }();
  row.set_representation(r);
  if (topology == NOT_NECESSARILY_CLOSED) {
    if constexpr (!std::is_same<Row, Grid_Generator>::value) {
      Linear_System<Row> layout(NECESSARILY_CLOSED, r);
      layout.insert(row);
      layout.set_not_necessarily_closed();
      row = layout[0];
    }
  }
  return row;
}

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000423
*/
template <typename Row>
int
row_label(const Row& row) {
  for (int label = 0; label != 10; ++label) {
    if constexpr (std::is_same<Row, Constraint>::value) {
      if (row.inhomogeneous_term() == -label) {
        return label;
      }
    } else if (row.coefficient(Variable(0)) == label) {
      return label;
    }
  }
  return -1;
}

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000423
*/
template <typename Row>
Labels
labels(const Linear_System<Row>& system) {
  Labels result;
  for (const Row& row : system) {
    result.push_back(row_label(row));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000423
*/
template <typename Row>
bool
matches(const Linear_System<Row>& system, const Labels& expected,
        dimension_type boundary, Topology topology, Representation r,
        dimension_type dimension = 2) {
  if (!system.OK() || system.space_dimension() != dimension ||
      system.topology() != topology || system.representation() != r ||
      system.num_rows() != expected.size() ||
      system.first_pending_row() != boundary ||
      system.num_pending_rows() != expected.size() - boundary ||
      system.has_no_rows() != expected.empty()) {
    return false;
  }
  const Variable x(0), y(1);
  for (dimension_type i = 0; i != system.num_rows(); ++i) {
    const Row& row = system[i];
    if (!row.OK() || row.space_dimension() != dimension ||
        row.representation() != r) {
      return false;
    }
    if constexpr (std::is_same<Row, Constraint>::value) {
      if (row.inhomogeneous_term() != -expected[i] ||
          row.coefficient(x) != 1 || row.coefficient(y) != 1 ||
          !row.is_nonstrict_inequality()) {
        return false;
      }
    } else {
      if (row.divisor() != 2 || row.coefficient(x) != expected[i] ||
          row.coefficient(y) != 1) {
        return false;
      }
      if constexpr (std::is_same<Row, Generator>::value) {
        if (topology == NECESSARILY_CLOSED ? !row.is_point()
                                           : !row.is_closure_point()) {
          return false;
        }
      } else if (!row.is_point()) {
        return false;
      }
    }
    for (dimension_type j = 2; j < dimension; ++j) {
      if (row.coefficient(Variable(j)) != 0) {
        return false;
      }
    }
  }
  return labels(system) == expected;
}

/*!
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000423
*/
template <typename Row>
Linear_System<Row>
system_from(const Labels& input, dimension_type boundary, Representation r,
            Topology topology = NECESSARILY_CLOSED) {
  Linear_System<Row> result(topology, dimension_type(2), r);
  for (int label : input) {
    result.insert_pending(make_row<Row>(label, r, topology));
  }
  result.set_sorted(false);
  result.set_index_first_pending_row(boundary);
  return result;
}

/*!
  @verifies PPL-SPEC-000401
  @verifies PPL-SPEC-000402
  @verifies PPL-SPEC-000403
  @verifies PPL-SPEC-000404
  @verifies PPL-SPEC-000405
  @verifies PPL-SPEC-000409
  @verifies PPL-SPEC-000410
  @verifies PPL-SPEC-000411
  @verifies PPL-SPEC-000422
  @verifies PPL-SPEC-000423
  @verifies PPL-SPEC-000424
*/
template <typename Row>
std::vector<Topology>
topologies() {
  if constexpr (std::is_same<Row, Grid_Generator>::value) {
    return {NECESSARILY_CLOSED};
  } else {
    return {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED};
  }
}

/*!
  @verifies PPL-SPEC-000401
  @verifies PPL-SPEC-000402
  @verifies PPL-SPEC-000403
  @verifies PPL-SPEC-000404
  @verifies PPL-SPEC-000405
*/
template <typename Row>
bool
construction_copy_states() {
  using System = Linear_System<Row>;
  for (Representation r : {DENSE, SPARSE}) {
    for (Topology topology : topologies<Row>()) {
      System empty(topology, r), sized(topology, dimension_type(4), r);
      if (!matches(empty, {}, 0, topology, r, 0) ||
          !matches(sized, {}, 0, topology, r, 4) || !empty.is_sorted() ||
          !sized.is_sorted()) {
        return false;
      }
      for (dimension_type boundary = 0; boundary <= 4; ++boundary) {
        const Labels values = {3, 1, 4, 2};
        System source = system_from<Row>(values, boundary, r, topology);
        System copy(source), full(source, typename System::With_Pending());
        const Representation other = r == DENSE ? SPARSE : DENSE;
        System converted(source, other),
          converted_full(source, other, typename System::With_Pending());
        if (!matches(copy, values, 4, topology, r) || copy.is_sorted() ||
            !matches(full, values, boundary, topology, r) ||
            full.is_sorted() ||
            !matches(converted, values, 4, topology, other) ||
            !matches(converted_full, values, boundary, topology, other)) {
          return false;
        }
        System assigned(topology, other);
        if (&(assigned = source) != &assigned ||
            !matches(assigned, values, 4, topology, r)) {
          return false;
        }
        assigned.assign_with_pending(source);
        if (!matches(assigned, values, boundary, topology, r)) {
          return false;
        }
        assigned.assign_with_pending(assigned);
        if (!matches(assigned, values, boundary, topology, r)) {
          return false;
        }
        assigned = assigned;
        if (!matches(assigned, values, 4, topology, r)) {
          return false;
        }
        System rvalue(std::move(source));
        if (!matches(rvalue, values, 4, topology, r) ||
            !matches(source, values, boundary, topology, r)) {
          return false;
        }
        source.clear();
        if (!matches(full, values, boundary, topology, r) ||
            !matches(copy, values, 4, topology, r)) {
          return false;
        }
        full.set_representation(other);
        if (!matches(full, values, boundary, topology, other)) {
          return false;
        }
        full.m_swap(empty);
        swap(full, empty);
        full.m_swap(full);
        if (!matches(full, values, boundary, topology, other)) {
          return false;
        }
      }
      if (System::max_space_dimension() != Row::max_space_dimension()) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks system owners and explicit pending copy policy.
    @verifies PPL-SPEC-000401 Checks common row metadata and processed/pending
   partitions.
    @verifies PPL-SPEC-000402 Checks empty topology/storage/dimension
   construction.
    @verifies PPL-SPEC-000403 Checks every pending-aware and ordinary copy
   form.
    @verifies PPL-SPEC-000404 Checks ordinary/full/self/rvalue assignment and
   swaps.
    @verifies PPL-SPEC-000405 Checks storage conversion preserves rows and
   state.
*/
bool
constructors_copies_assignments_and_storage() {
  return construction_copy_states<Constraint>() &&
         construction_copy_states<Generator>() &&
         construction_copy_states<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000406
  @verifies PPL-SPEC-000407
  @verifies PPL-SPEC-000408
*/
template <typename Row>
bool
boundary_and_iterator_states() {
  for (Representation r : {DENSE, SPARSE}) {
    Linear_System<Row> system = system_from<Row>({3, 1, 4, 2}, 2, r);
    const Linear_System<Row>& view = system;
    static_assert(std::is_const<typename std::remove_reference<
                    decltype(*system.begin())>::type>::value,
                  "Linear_System traversal must expose const rows");
    if (std::distance(view.begin(), view.end()) != 4 ||
        &*system.begin() != &system[0] || &*view.begin() != &view[0]) {
      return false;
    }
    auto i = system.begin();
    auto old = i++;
    if (row_label(*old) != 3 || row_label(*i) != 1 || &++i != &i ||
        row_label(*i) != 4) {
      return false;
    }
    Labels reversed;
    for (auto x = std::make_reverse_iterator(view.end());
         x != std::make_reverse_iterator(view.begin()); ++x) {
      reversed.push_back(row_label(*x));
    }
    if (reversed != Labels({2, 4, 1, 3})) {
      return false;
    }
    for (dimension_type boundary = 0; boundary <= 4; ++boundary) {
      system.set_index_first_pending_row(boundary);
      if (!matches(system, {3, 1, 4, 2}, boundary, NECESSARILY_CLOSED, r)) {
        return false;
      }
    }
    system.unset_pending_rows();
    if (system.num_pending_rows() != 0) {
      return false;
    }
    system.set_index_first_pending_row(1);
    system.set_sorted(true);
    if (!system.is_sorted() || !system.check_sorted()) {
      return false;
    }
    system.set_sorted(false);
    if (system.is_sorted()) {
      return false;
    }
    system.set_index_first_pending_row(0);
    system.set_sorted(true);
    if (!system.is_sorted() || !system.check_sorted()) {
      return false;
    }
    Linear_System<Row> count(NECESSARILY_CLOSED, r);
    if constexpr (std::is_same<Row, Constraint>::value) {
      count.insert(Variable(0) == 0);
      count.insert(Variable(1) >= 0);
    } else if constexpr (std::is_same<Row, Generator>::value) {
      count.insert(line(Variable(0)));
      count.insert(point(Variable(1)));
    } else {
      count.insert(grid_line(Variable(0)));
      count.insert(grid_point(Variable(1)));
    }
    if (count.num_lines_or_equalities() != 1) {
      return false;
    }
  }
  return true;
}

/*! Checks read-only traversal and bookkeeping setters.
    @verifies PPL-SPEC-000406 Checks exact row sequence, borrowed addresses
   and kind counts.
    @verifies PPL-SPEC-000407 Checks every pending boundary and status-only
   changes.
    @verifies PPL-SPEC-000408 Checks true/false certificate meaning on short
   prefixes.
*/
bool
row_views_pending_boundaries_and_certificates() {
  return boundary_and_iterator_states<Constraint>() &&
         boundary_and_iterator_states<Generator>() &&
         boundary_and_iterator_states<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000409
  @verifies PPL-SPEC-000410
  @verifies PPL-SPEC-000411
*/
template <typename Row>
bool
insertion_states() {
  using System = Linear_System<Row>;
  for (Representation r : {DENSE, SPARSE}) {
    for (Topology topology : topologies<Row>()) {
      System target(topology, r);
      const Row source = make_row<Row>(2, r, topology);
      target.insert(source);
      target.insert(target[0]);
      if (!matches(target, {2, 2}, 2, topology, r) || !target.is_sorted()) {
        return false;
      }
      target.set_space_dimension(4);
      Row recycled = make_row<Row>(3, r, topology);
      target.insert(recycled, Recycle_Input());
      if (!matches(target, {2, 2, 3}, 3, topology, r, 4)) {
        return false;
      }
      target.insert_pending(target[0]);
      Row pending = make_row<Row>(1, r, topology);
      target.insert_pending(pending, Recycle_Input());
      if (!matches(target, {2, 2, 3, 2, 1}, 3, topology, r, 4)) {
        return false;
      }
      System donor = system_from<Row>({4, 5}, 1, r, topology);
      donor.set_space_dimension(4);
      target.insert_pending(donor);
      if (!matches(target, {2, 2, 3, 2, 1, 4, 5}, 3, topology, r, 4) ||
          !matches(donor, {4, 5}, 1, topology, r, 4)) {
        return false;
      }
      target.insert_pending(donor, Recycle_Input());
      if (!matches(target, {2, 2, 3, 2, 1, 4, 5, 4, 5}, 3, topology, r, 4) ||
          !matches(donor, {}, 0, topology, r, 0)) {
        return false;
      }
      System processed = system_from<Row>({1, 2}, 2, r, topology);
      System other = system_from<Row>({3, 4}, 1, r, topology);
      processed.insert(other);
      if (!matches(processed, {1, 2, 3, 4}, 4, topology, r) ||
          !matches(other, {3, 4}, 1, topology, r)) {
        return false;
      }
      processed.insert(processed);
      if (!matches(processed, {1, 2, 3, 4, 1, 2, 3, 4}, 8, topology, r)) {
        return false;
      }
      processed.clear();
      processed.set_space_dimension(2);
      processed.insert(other, Recycle_Input());
      if (!matches(processed, {3, 4}, 2, topology, r) ||
          !matches(other, {}, 0, topology, r, 0)) {
        return false;
      }
      System self_pending = system_from<Row>({1, 2}, 1, r, topology);
      self_pending.insert_pending(self_pending);
      if (!matches(self_pending, {1, 2, 1, 2}, 1, topology, r)) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks captured row arguments and whole-system ownership policies.
    @verifies PPL-SPEC-000409 Checks copied, borrowed and recycled processed
   rows.
    @verifies PPL-SPEC-000410 Checks pending appends preserve the processed
   boundary.
    @verifies PPL-SPEC-000411 Checks system copy/self-copy/recycle order and
   source reset.
*/
bool
row_and_system_insertion_policies() {
  return insertion_states<Constraint>() && insertion_states<Generator>() &&
         insertion_states<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000412
  @verifies PPL-SPEC-000413
*/
template <typename Row>
bool
indexed_removal_states() {
  const Labels original = {0, 1, 2, 3, 4};
  for (Representation r : {DENSE, SPARSE}) {
    for (dimension_type boundary = 0; boundary <= original.size();
         ++boundary) {
      for (unsigned mask = 0; mask != (1U << original.size()); ++mask) {
        auto system = system_from<Row>(original, boundary, r);
        std::vector<dimension_type> selected;
        Labels expected;
        dimension_type removed_processed = 0;
        for (dimension_type i = 0; i < original.size(); ++i) {
          if (mask & (1U << i)) {
            selected.push_back(i);
            removed_processed += i < boundary;
          } else {
            expected.push_back(original[i]);
          }
        }
        system.remove_rows(selected);
        if (!matches(system, expected, boundary - removed_processed,
                     NECESSARILY_CLOSED, r)) {
          return false;
        }
      }
      for (dimension_type n = 0; n <= original.size(); ++n) {
        auto system = system_from<Row>(original, boundary, r);
        Labels expected(original.begin(), original.end() - n);
        system.remove_trailing_rows(n);
        if (!matches(system, expected,
                     std::min(boundary, dimension_type(expected.size())),
                     NECESSARILY_CLOSED, r)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! Checks stable removal through both pending classes.
    @verifies PPL-SPEC-000412 Checks exact trailing removal and pending
   boundary truncation.
    @verifies PPL-SPEC-000413 Checks every ordered index subset and survivor
   sequence.
*/
bool
stable_row_removal_and_pending_status() {
  return indexed_removal_states<Constraint>() &&
         indexed_removal_states<Generator>() &&
         indexed_removal_states<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000414
  @verifies PPL-SPEC-000415
*/
template <typename Row>
std::vector<mpq_class>
coordinate_vector(const Row& row) {
  std::vector<mpq_class> result;
  for (dimension_type i = 0; i < row.space_dimension(); ++i) {
    std::ostringstream numerator;
    numerator << row.coefficient(Variable(i));
    mpq_class value(mpz_class(numerator.str()));
    if constexpr (!std::is_same<Row, Constraint>::value) {
      std::ostringstream denominator;
      denominator << row.divisor();
      value /= mpz_class(denominator.str());
    }
    result.push_back(value);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000414
  @verifies PPL-SPEC-000415
*/
template <typename Row>
bool
coordinate_states() {
  const Variable x(0), y(1), z(2);
  for (Representation r : {DENSE, SPARSE}) {
    auto system = system_from<Row>({2, 3}, 1, r);
    system.set_space_dimension(4);
    std::vector<std::vector<mpq_class>> expected;
    for (const Row& row : system) {
      expected.push_back(coordinate_vector(row));
    }
    system.swap_space_dimensions(x, y);
    for (auto& v : expected) {
      std::swap(v[0], v[1]);
    }
    if (system.is_sorted()) {
      return false;
    }
    for (dimension_type i = 0; i < system.num_rows(); ++i) {
      if (coordinate_vector(system[i]) != expected[i]) {
        return false;
      }
    }
    system.permute_space_dimensions({x, y, z});
    for (auto& v : expected) {
      const auto old = v;
      v[1] = old[0];
      v[2] = old[1];
      v[0] = old[2];
    }
    system.permute_space_dimensions({});
    system.permute_space_dimensions({x});
    for (dimension_type i = 0; i < system.num_rows(); ++i) {
      if (coordinate_vector(system[i]) != expected[i]) {
        return false;
      }
    }
    system.shift_space_dimensions(y, 2);
    for (auto& v : expected) {
      v.insert(v.begin() + 1, 2, mpq_class(0));
    }
    if (system.space_dimension() != 6 || system.first_pending_row() != 1) {
      return false;
    }
    for (dimension_type i = 0; i < system.num_rows(); ++i) {
      if (coordinate_vector(system[i]) != expected[i]) {
        return false;
      }
    }
    system.shift_space_dimensions(Variable(6), 0);
    system.remove_space_dimensions(Variables_Set());
    system.remove_space_dimensions(Variables_Set(Variable(3)));
    for (auto& v : expected) {
      v.erase(v.begin() + 3);
    }
    if (system.space_dimension() != 5 || system.first_pending_row() != 1) {
      return false;
    }
    for (dimension_type i = 0; i < system.num_rows(); ++i) {
      if (coordinate_vector(system[i]) != expected[i]) {
        return false;
      }
    }
    system.set_space_dimension(2);
    for (auto& v : expected) {
      v.resize(2);
    }
    for (dimension_type i = 0; i < system.num_rows(); ++i) {
      if (coordinate_vector(system[i]) != expected[i]) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks shared variable renumbering from independent coefficient tuples.
    @verifies PPL-SPEC-000414 Checks common dimensions, extension/truncation
   and coordinate removal.
    @verifies PPL-SPEC-000415 Checks swap/cycle/zero-insertion correspondence
   and pending status.
*/
bool
shared_coordinate_transformations() {
  return coordinate_states<Constraint>() && coordinate_states<Generator>() &&
         coordinate_states<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000416
  @verifies PPL-SPEC-000417
*/
template <typename Row>
bool
topology_states() {
  for (Representation r : {DENSE, SPARSE}) {
    auto system = system_from<Row>({1, 3}, 1, r);
    system.set_not_necessarily_closed();
    if (!matches(system, {1, 3}, 1, NOT_NECESSARILY_CLOSED, r) ||
        system.is_necessarily_closed()) {
      return false;
    }
    system.set_topology(NOT_NECESSARILY_CLOSED);
    system.mark_as_necessarily_closed();
    if (!matches(system, {1, 3}, 1, NECESSARILY_CLOSED, r, 3)) {
      return false;
    }
    system.mark_as_not_necessarily_closed();
    if (!matches(system, {1, 3}, 1, NOT_NECESSARILY_CLOSED, r)) {
      return false;
    }
    system.set_necessarily_closed();
    if (!matches(system, {1, 3}, 1, NECESSARILY_CLOSED, r) ||
        !system.is_necessarily_closed()) {
      return false;
    }
  }
  return true;
}

/*! Checks layout conversion and coordinate/epsilon reinterpretation.
    @verifies PPL-SPEC-000416 Checks ordinary coordinate/divisor preservation
   and point-kind effects.
    @verifies PPL-SPEC-000417 Checks reversible epsilon-column
   reinterpretation.
*/
bool
topology_layouts_and_epsilon_reinterpretation() {
  if (!topology_states<Constraint>() || !topology_states<Generator>()) {
    return false;
  }
  const Variable x(0), y(1), z(2);
  for (Representation r : {DENSE, SPARSE}) {
    Linear_System<Constraint> strict(NOT_NECESSARILY_CLOSED, r);
    strict.insert(x + y > 2);
    strict.mark_as_necessarily_closed();
    if (strict.space_dimension() != 3 || strict[0].coefficient(z) != -1 ||
        !strict[0].is_nonstrict_inequality()) {
      return false;
    }
    strict.mark_as_not_necessarily_closed();
    if (strict.space_dimension() != 2 || !strict[0].is_strict_inequality()) {
      return false;
    }
    strict.set_necessarily_closed();
    if (!strict[0].is_nonstrict_inequality() ||
        strict[0].inhomogeneous_term() != -2 ||
        strict[0].coefficient(x) != 1 || strict[0].coefficient(y) != 1) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000418
*/
template <typename Row>
bool
normalization_states() {
  const Variable x(0), y(1);
  for (Representation r : {DENSE, SPARSE}) {
    auto make = [](const Linear_Expression& e) -> Row {
      if constexpr (std::is_same<Row, Constraint>::value) {
        return e >= 0;
      } else if constexpr (std::is_same<Row, Generator>::value) {
        return line(e);
      } else {
        return grid_line(e);
      }
    };
    Linear_System<Row> system(NECESSARILY_CLOSED, r);
    system.insert(make(2 * x + 3 * y));
    system.insert_pending(make(4 * x + 3 * y));
    system.set_sorted(false);
    system.set_space_dimension(1);
    if constexpr (std::is_same<Row, Grid_Generator>::value) {
      if (system[0].coefficient(x) != 2 || system[1].coefficient(x) != 4) {
        return false;
      }
    } else if (system[0].coefficient(x) != 1 ||
               system[1].coefficient(x) != 1) {
      return false;
    }
    system.strong_normalize();
    if (system[0].coefficient(x) != 1 || system[1].coefficient(x) != 1 ||
        system.first_pending_row() != 1 || system.is_sorted()) {
      return false;
    }
    system.sign_normalize();
    system.strong_normalize();
    if (system[0].coefficient(x) != 1 || system[1].coefficient(x) != 1 ||
        !system[0].OK() || !system[1].OK()) {
      return false;
    }
    system.remove_trailing_rows(1);
    system.sign_normalize();
    if (!system.is_sorted()) {
      return false;
    }
  }
  return true;
}

/*! Checks normalization of nonprimitive internal rows, including pending
   rows.
    @verifies PPL-SPEC-000418 Checks positive-GCD normalization and
   certificate policy.
*/
bool
normalization_and_order_certificates() {
  return normalization_states<Constraint>() &&
         normalization_states<Generator>() &&
         normalization_states<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
  @verifies PPL-SPEC-000421
  @verifies PPL-SPEC-000423
*/
template <typename Row>
Labels
ordered(Labels input) {
  if constexpr (std::is_same<Row, Constraint>::value) {
    std::sort(input.begin(), input.end(), std::greater<int>());
  } else {
    std::sort(input.begin(), input.end());
  }
  input.erase(std::unique(input.begin(), input.end()), input.end());
  return input;
}

/*!
  @verifies PPL-SPEC-000419
  @verifies PPL-SPEC-000420
  @verifies PPL-SPEC-000421
*/
template <typename Row>
bool
sorting_and_merging_states() {
  using System = Linear_System<Row>;
  for (Representation r : {DENSE, SPARSE}) {
    const Labels original = {3, 1, 4, 1, 2};
    for (dimension_type boundary = 0; boundary <= original.size();
         ++boundary) {
      auto full = system_from<Row>(original, boundary, r);
      Labels prefix =
        ordered<Row>(Labels(original.begin(), original.begin() + boundary));
      Labels expected = prefix;
      expected.insert(expected.end(), original.begin() + boundary,
                      original.end());
      full.sort_rows();
      if (!matches(full, expected, prefix.size(), NECESSARILY_CLOSED, r) ||
          !full.is_sorted()) {
        return false;
      }
      for (dimension_type first = 0; first <= original.size(); ++first) {
        for (dimension_type last = first; last <= original.size(); ++last) {
          if (first < boundary && last > boundary) {
            continue;
          }
          auto window = system_from<Row>(original, boundary, r);
          Labels middle = ordered<Row>(
            Labels(original.begin() + first, original.begin() + last));
          Labels result(original.begin(), original.begin() + first);
          result.insert(result.end(), middle.begin(), middle.end());
          result.insert(result.end(), original.begin() + last,
                        original.end());
          const dimension_type new_boundary =
            last <= boundary ? boundary - (last - first) + middle.size()
                             : boundary;
          window.sort_rows(first, last);
          if (!matches(window, result, new_boundary, NECESSARILY_CLOSED, r)) {
            return false;
          }
        }
      }
    }
    Labels prefix = ordered<Row>({1, 3, 5});
    Labels both = prefix;
    both.insert(both.end(), {3, 2, 2, 5, 4});
    auto pending = system_from<Row>(both, prefix.size(), r);
    pending.set_sorted(true);
    pending.sort_pending_and_remove_duplicates();
    Labels wanted = prefix;
    const Labels tail = ordered<Row>({2, 4});
    wanted.insert(wanted.end(), tail.begin(), tail.end());
    if (!matches(pending, wanted, prefix.size(), NECESSARILY_CLOSED, r) ||
        !pending.is_sorted()) {
      return false;
    }
    auto target = system_from<Row>(ordered<Row>({1, 3, 5}), 3, r);
    target.set_sorted(true);
    auto source = system_from<Row>(ordered<Row>({2, 3, 4}), 3, r);
    source.set_sorted(true);
    target.set_space_dimension(4);
    target.merge_rows_assign(source);
    if (!matches(target, ordered<Row>({1, 2, 3, 4, 5}), 5, NECESSARILY_CLOSED,
                 r, 4) ||
        !matches(source, ordered<Row>({2, 3, 4}), 3, NECESSARILY_CLOSED, r)) {
      return false;
    }
    target.merge_rows_assign(target);
    if (!matches(target, ordered<Row>({1, 2, 3, 4, 5}), 5, NECESSARILY_CLOSED,
                 r, 4)) {
      return false;
    }
    System empty(NECESSARILY_CLOSED, dimension_type(2), r);
    empty.merge_rows_assign(source);
    if (!matches(empty, ordered<Row>({2, 3, 4}), 3, NECESSARILY_CLOSED, r)) {
      return false;
    }
  }
  return true;
}

/*! Checks sort/duplicate/merge results against independent integer labels.
    @verifies PPL-SPEC-000419 Checks every single-status sort window and
   outside survivors.
    @verifies PPL-SPEC-000420 Checks pending-label deduplication against the
   sorted prefix.
    @verifies PPL-SPEC-000421 Checks sorted unions, dimension extension, empty
   and self merge.
*/
bool
sorting_pending_cleanup_and_merging() {
  return sorting_and_merging_states<Constraint>() &&
         sorting_and_merging_states<Generator>() &&
         sorting_and_merging_states<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000422
  @verifies PPL-SPEC-000423
  @verifies PPL-SPEC-000424
*/
template <typename Row>
bool
reload_and_equality_states() {
  using System = Linear_System<Row>;
  for (Representation r : {DENSE, SPARSE}) {
    for (Topology topology : topologies<Row>()) {
      for (dimension_type boundary = 0; boundary <= 3; ++boundary) {
        auto source = system_from<Row>({2, 1, 3}, boundary, r, topology);
        System full(source, typename System::With_Pending());
        if (!(source == full) || source != full) {
          return false;
        }
        full.set_representation(r == DENSE ? SPARSE : DENSE);
        if (source != full) {
          return false;
        }
        full.set_index_first_pending_row(boundary == 3 ? 2 : 3);
        if (source == full) {
          return false;
        }
        std::ostringstream output;
        source.ascii_dump(output);
        System restored(NECESSARILY_CLOSED, DENSE);
        std::istringstream input(output.str() + "tail");
        if (!restored.ascii_load(input) ||
            !matches(restored, {2, 1, 3}, boundary, topology, r) ||
            restored != source) {
          return false;
        }
        std::string tail;
        if (!(input >> tail) || tail != "tail") {
          return false;
        }
        restored.clear();
        if (!matches(restored, {}, 0, topology, r, 0) ||
            !restored.is_sorted()) {
          return false;
        }
      }
    }
  }
  for (const char* invalid :
       {"", "wrong", "topology nonsense",
        "topology NECESSARILY_CLOSED\n1 wrong 2",
        "topology NECESSARILY_CLOSED\n1 x",
        "topology NECESSARILY_CLOSED\n0 x 2 wrong",
        "topology NECESSARILY_CLOSED\n0 x 2 SPARSE wrong"}) {
    System target(NECESSARILY_CLOSED, DENSE);
    std::istringstream input(invalid);
    if (target.ascii_load(input)) {
      return false;
    }
    target.clear();
  }
  System closed(NECESSARILY_CLOSED, dimension_type(3), DENSE);
  if constexpr (!std::is_same<Row, Grid_Generator>::value) {
    System nnc(NOT_NECESSARILY_CLOSED, dimension_type(3), SPARSE);
    if (closed != nnc) {
      return false;
    }
  }
  return true;
}

/*! Checks sequence/pending equality and exact metadata round trips.
    @verifies PPL-SPEC-000422 Checks equality scope across storage and empty
   topologies.
    @verifies PPL-SPEC-000423 Checks compatible ASCII metadata/row restoration
   and ordinary rejection.
    @verifies PPL-SPEC-000424 Checks clear retains topology/storage and resets
   processing state.
*/
bool
equality_ascii_metadata_and_clear() {
  return reload_and_equality_states<Constraint>() &&
         reload_and_equality_states<Generator>() &&
         reload_and_equality_states<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000401
  @verifies PPL-SPEC-000403
  @verifies PPL-SPEC-000404
  @verifies PPL-SPEC-000424
*/
template <typename Row>
bool
accounting_and_failure_states() {
  auto source = system_from<Row>({3, 1, 4}, 1, SPARSE);
  auto target = system_from<Row>({2, 5}, 0, DENSE);
  memory_size_type expected = source.rows.capacity() * sizeof(Row);
  for (const Row& row : source) {
    expected += row.external_memory_in_bytes();
  }
  if (source.external_memory_in_bytes() != expected ||
      source.total_memory_in_bytes() != sizeof(source) + expected) {
    return false;
  }
  const long before = Test_Allocation::observed_outstanding();
  for (unsigned operation = 0; operation != 4; ++operation) {
    bool caught = false;
    Test_Allocation::countdown = 0;
    try {
      if (operation == 0) {
        Linear_System<Row> incomplete(source);
      } else if (operation == 1) {
        Linear_System<Row> incomplete(
          source, typename Linear_System<Row>::With_Pending());
      } else if (operation == 2) {
        target = source;
      } else {
        target.assign_with_pending(source);
      }
    } catch (const std::bad_alloc&) {
      caught = true;
    } catch (...) {
      Test_Allocation::countdown = -1;
      throw;
    }
    const long consumed = Test_Allocation::observed_countdown();
    Test_Allocation::countdown = -1;
    if (!caught || consumed != -1 ||
        Test_Allocation::observed_outstanding() != before ||
        !matches(source, {3, 1, 4}, 1, NECESSARILY_CLOSED, SPARSE) ||
        !matches(target, {2, 5}, 0, NECESSARILY_CLOSED, DENSE)) {
      return false;
    }
  }
  return true;
}

/*! Checks owned backing allocations and const storage accounting.
    @verifies PPL-SPEC-000401 Checks failed incomplete-owner cleanup without
   modifying sources.
    @verifies PPL-SPEC-000403 Checks ordinary/full copy allocation failure.
    @verifies PPL-SPEC-000404 Checks replacement-copy failure preserves
   assignment targets.
    @verifies PPL-SPEC-000424 Checks two-level accounting without metadata
   mutation.
*/
bool
allocation_failure_and_memory_accounting() {
  return accounting_and_failure_states<Constraint>() &&
         accounting_and_failure_states<Generator>() &&
         accounting_and_failure_states<Grid_Generator>();
}

/*!
  @verifies PPL-SPEC-000423
*/
bool
replace_serialized_field(std::string& text, const std::string& before,
                         const std::string& after) {
  const auto offset = text.find(before);
  if (offset == std::string::npos) {
    return false;
  }
  text.replace(offset, before.size(), after);
  return true;
}

/*!
  @verifies PPL-SPEC-000423
*/
template <typename System>
std::string
serialized_system(const System& system) {
  std::ostringstream output;
  system.ascii_dump(output);
  return output.str();
}

/*!
  @verifies PPL-SPEC-000423
*/
template <typename Row>
bool
consistent_system_reload(const std::string& text, const Labels& sequence,
                         dimension_type boundary, Topology topology,
                         Representation storage, dimension_type dimension,
                         bool certificate) {
  auto target = system_from<Row>({6}, 0, storage == DENSE ? SPARSE : DENSE);
  std::istringstream input(text + " tail");
  if (!target.ascii_load(input) ||
      !matches(target, sequence, boundary, topology, storage, dimension) ||
      target.is_sorted() != certificate) {
    return false;
  }
  std::string tail;
  return (input >> tail) && tail == "tail";
}

/*!
  @verifies PPL-SPEC-000423
*/
template <typename Row>
bool
inconsistent_system_reload(std::string text) {
  auto target = system_from<Row>({6}, 0, SPARSE);
  std::istringstream input(text);
  return !target.ascii_load(input);
}

/*!
  @verifies PPL-SPEC-000423
*/
template <typename Row>
bool
system_reload_metadata_type() {
  const Labels order = ordered<Row>({1, 2, 3});
  for (Representation storage : {DENSE, SPARSE}) {
    for (Topology topology : topologies<Row>()) {
      for (dimension_type boundary = 0; boundary <= 3; ++boundary) {
        Labels sequence = order;
        if (boundary < 3) {
          std::swap(sequence[boundary == 2 ? 1 : 0], sequence[2]);
        }
        for (bool certificate : {false, true}) {
          auto source =
            system_from<Row>(sequence, boundary, storage, topology);
          source.set_space_dimension(3);
          source.set_sorted(certificate);
          const std::string text = serialized_system(source);
          if (!consistent_system_reload<Row>(text, sequence, boundary,
                                             topology, storage, 3,
                                             certificate) ||
              !matches(source, sequence, boundary, topology, storage, 3)) {
            return false;
          }
        }
      }
      for (dimension_type dimension :
           {dimension_type(0), dimension_type(3)}) {
        for (bool certificate : {false, true}) {
          Linear_System<Row> source(topology, dimension, storage);
          source.set_sorted(certificate);
          if (!consistent_system_reload<Row>(serialized_system(source), {}, 0,
                                             topology, storage, dimension,
                                             certificate)) {
            return false;
          }
        }
      }
      auto source = system_from<Row>(order, 3, storage, topology);
      source.set_space_dimension(3);
      source.set_sorted(true);
      const std::string valid = serialized_system(source);
      const std::pair<std::string, std::string> wrong_fields[]{
        {"index_first_pending 3", "index_first_pending 4"},
        {"3 x 3", "3 x 2"},
        {"3 x 3", "3 x 4"},
        {topology == NECESSARILY_CLOSED ? "topology NECESSARILY_CLOSED"
                                        : "topology NOT_NECESSARILY_CLOSED",
         topology == NECESSARILY_CLOSED ? "topology NOT_NECESSARILY_CLOSED"
                                        : "topology NECESSARILY_CLOSED"}};
      for (const auto& fields : wrong_fields) {
        std::string text = valid;
        if (!replace_serialized_field(text, fields.first, fields.second) ||
            !inconsistent_system_reload<Row>(text)) {
          return false;
        }
      }
      auto empty = Linear_System<Row>(topology, dimension_type(3), storage);
      std::string text = serialized_system(empty);
      if (!replace_serialized_field(text, "index_first_pending 0",
                                    "index_first_pending 1") ||
          !inconsistent_system_reload<Row>(text)) {
        return false;
      }
      const Labels inverted{order[2], order[0], order[1]};
      for (dimension_type boundary = 0; boundary <= 3; ++boundary) {
        auto unordered =
          system_from<Row>(inverted, boundary, storage, topology);
        unordered.set_space_dimension(3);
        unordered.set_sorted(false);
        text = serialized_system(unordered);
        if (!replace_serialized_field(text, "(not_sorted)", "(sorted)")) {
          return false;
        }
        if (boundary < 2) {
          if (!consistent_system_reload<Row>(text, inverted, boundary,
                                             topology, storage, 3, true)) {
            return false;
          }
        } else if (!inconsistent_system_reload<Row>(text)) {
          return false;
        }
      }
      std::ostringstream truncated;
      truncated << "topology "
                << (topology == NECESSARILY_CLOSED ? "NECESSARILY_CLOSED"
                                                   : "NOT_NECESSARILY_CLOSED")
                << "\n2 x 3 ";
      Parma_Polyhedra_Library::ascii_dump(truncated, storage);
      truncated << " (not_sorted)\nindex_first_pending 2\n";
      source[0].ascii_dump(truncated);
      if (!inconsistent_system_reload<Row>(truncated.str())) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000423 Checks incompatible metadata and false sorted
    prefix claims, empty/all-pending reloads, unordered pending tails, source
    fields and successful trailing-input preservation across row types. */
bool
ascii_reload_validates_common_metadata() {
  return system_reload_metadata_type<Constraint>() &&
         system_reload_metadata_type<Generator>() &&
         system_reload_metadata_type<Grid_Generator>();
}

/*! @verifies PPL-SPEC-000589 Checks range erasure contents and valid
    return positions, including empty ranges, suffixes and the whole sequence.
*/
bool
swapping_vector_range_erase_returns_valid_iterator() {
  for (int count = 0; count <= 6; ++count) {
    for (int first = 0; first <= count; ++first) {
      for (int last = first; last <= count; ++last) {
        Swapping_Vector<int> values;
        std::vector<int> expected;
        for (int i = 0; i < count; ++i) {
          values.push_back(i);
          expected.push_back(i);
        }
        const auto actual_next
          = values.erase(values.begin() + first, values.begin() + last);
        const auto expected_next
          = expected.erase(expected.begin() + first, expected.begin() + last);
        if (values.size() != expected.size()
            || (actual_next - values.begin())
                 != (expected_next - expected.begin())) {
          return false;
        }
        for (dimension_type i = 0; i < values.size(); ++i) {
          if (values[i] != expected[i]) {
            return false;
          }
        }
      }
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-000411
*/
template <typename Row>
bool
copied_pending_sequences() {
  using System = Linear_System<Row>;
  for (Representation target_r : {DENSE, SPARSE}) {
    for (Representation source_r : {DENSE, SPARSE}) {
      for (Topology topology : topologies<Row>()) {
        for (dimension_type boundary = 0; boundary <= 3; ++boundary) {
          for (dimension_type count : {0U, 1U, 33U}) {
            Labels suffix;
            for (dimension_type i = 0; i < count; ++i) {
              suffix.push_back(i % 8);
            }
            for (dimension_type source_boundary : {dimension_type(0), count}) {
              for (bool certified : {false, true}) {
                System target = system_from<Row>({2, 2, 2}, boundary,
                                                  target_r, topology);
                target.set_sorted(certified);
                const System source = system_from<Row>(suffix, source_boundary,
                                                        source_r, topology);
                std::ostringstream before, after;
                source.ascii_dump(before);
                target.insert_pending(source);
                source.ascii_dump(after);
                Labels expected = {2, 2, 2};
                expected.insert(expected.end(), suffix.begin(), suffix.end());
                if (!matches(target, expected, boundary, topology, target_r) ||
                    target.is_sorted() != certified ||
                    before.str() != after.str() ||
                    !matches(source, suffix, source_boundary, topology, source_r)) {
                  return false;
                }
              }
            }
          }
        }
        // The captured prefix must survive repeated vector relocations.
        Labels input;
        for (unsigned i = 0; i < 65; ++i) {
          input.push_back(i % 8);
        }
        System self = system_from<Row>(input, 3, target_r, topology);
        self.insert_pending(self);
        Labels doubled = input;
        doubled.insert(doubled.end(), input.begin(), input.end());
        if (!matches(self, doubled, 3, topology, target_r) || self.is_sorted()) {
          return false;
        }
        System empty(topology, dimension_type(2), target_r);
        empty.insert_pending(empty);
        if (!matches(empty, {}, 0, topology, target_r) || !empty.is_sorted()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! Checks entry-sequence copying across storage layouts and self-relocation.
    @verifies PPL-SPEC-000411 Checks every target pending boundary, source
    preservation, empty input and self-copy of a multi-allocation prefix.
*/
bool
pending_copy_preserves_entry_sequences_and_metadata() {
  return copied_pending_sequences<Constraint>() &&
         copied_pending_sequences<Generator>() &&
         copied_pending_sequences<Grid_Generator>();
}


/*!
  @verifies PPL-SPEC-000423
*/
template <typename Row>
bool
linear_system_dimension_limits() {
  using System = Linear_System<Row>;
  const dimension_type maximum = System::max_space_dimension();
  if (maximum >= not_a_dimension()) {
    return false;
  }
  for (Topology topology : {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED}) {
    if constexpr (std::is_same_v<Row, Grid_Generator>) {
      if (topology == NOT_NECESSARILY_CLOSED) {
        continue;
      }
    }
    for (Representation source : {DENSE, SPARSE}) {
      const System empty(topology, source);
      std::ostringstream header;
      empty.ascii_dump(header);
      const std::string framed = header.str();
      const auto first = framed.find(" x ") + 3;
      const auto last = framed.find_first_not_of("0123456789", first);
      System original(topology, source);
      original.insert(make_row<Row>(1, source, topology));
      std::ostringstream valid;
      original.ascii_dump(valid);
      for (Representation target : {DENSE, SPARSE}) {
        for (dimension_type dimension : {dimension_type(0), dimension_type(1),
                                        dimension_type(3), maximum, maximum + 1,
                                        not_a_dimension()}) {
          std::string record = framed;
          record.replace(first, last - first, std::to_string(dimension));
          System value(topology, target);
          std::istringstream input(record + " END");
          const bool loaded = value.ascii_load(input);
          if (loaded != (dimension <= maximum)) {
            return false;
          }
          std::string suffix;
          if (loaded && (!value.OK() || value.space_dimension() != dimension
                         || value.representation() != source
                         || value.topology() != topology
                         || !value.has_no_rows()
                         || !(input >> suffix) || suffix != "END")) {
            return false;
          }
          std::istringstream replacement(valid.str() + " END");
          if (!value.ascii_load(replacement) || !value.OK()
              || !(replacement >> suffix) || suffix != "END") {
            return false;
          }
          std::ostringstream restored;
          value.ascii_dump(restored);
          if (restored.str() != valid.str()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000423 */
bool
linear_system_reload_checks_dimension_limits() {
  return linear_system_dimension_limits<Constraint>()
    && linear_system_dimension_limits<Generator>()
    && linear_system_dimension_limits<Grid_Generator>();
}

} // namespace

BEGIN_MAIN
DO_TEST(constructors_copies_assignments_and_storage);
DO_TEST(row_views_pending_boundaries_and_certificates);
DO_TEST(row_and_system_insertion_policies);
DO_TEST(stable_row_removal_and_pending_status);
DO_TEST(swapping_vector_range_erase_returns_valid_iterator);
DO_TEST(shared_coordinate_transformations);
DO_TEST(topology_layouts_and_epsilon_reinterpretation);
DO_TEST(normalization_and_order_certificates);
DO_TEST(sorting_pending_cleanup_and_merging);
DO_TEST(equality_ascii_metadata_and_clear);
DO_TEST(allocation_failure_and_memory_accounting);
DO_TEST(ascii_reload_validates_common_metadata);
DO_TEST(pending_copy_preserves_entry_sequences_and_metadata);
DO_TEST(linear_system_reload_checks_dimension_limits);
END_MAIN

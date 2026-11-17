/* Consuming insertion interfaces and ownership contracts.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.
The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details. You should have received a copy of the GNU Affero General
Public License along with the PPL. If not, see <https://www.gnu.org/licenses/>.
*/
#include "ppl_test.hh"
#include <algorithm>
#include <iterator>
#include <sstream>
#include <utility>

namespace {
template <class System, class Source>
concept Consuming_Insertion = requires {
  static_cast<void (System::*)(Source&&)>(&System::insert);
};

template <class System, class Source>
concept Tag_Insertion = requires(System& system, Source& source) {
  system.insert(source, Recycle_Input());
};

static_assert(Consuming_Insertion<Constraint_System, Constraint>);
static_assert(Consuming_Insertion<Generator_System, Generator>);
static_assert(Consuming_Insertion<Congruence_System, Congruence>);
static_assert(Consuming_Insertion<Congruence_System, Congruence_System>);
static_assert(Consuming_Insertion<Grid_Generator_System, Grid_Generator>);
static_assert(Consuming_Insertion<Grid_Generator_System, Grid_Generator_System>);
static_assert(!Tag_Insertion<Constraint_System, Constraint>);
static_assert(!Tag_Insertion<Generator_System, Generator>);
static_assert(!Tag_Insertion<Congruence_System, Congruence>);
static_assert(!Tag_Insertion<Congruence_System, Congruence_System>);
static_assert(!Tag_Insertion<Grid_Generator_System, Grid_Generator>);
static_assert(!Tag_Insertion<Grid_Generator_System, Grid_Generator_System>);

/*!
  @verifies PPL-SPEC-000116
  @verifies PPL-SPEC-000158
  @verifies PPL-SPEC-000197
  @verifies PPL-SPEC-000237
*/
template <class Value>
std::string fingerprint(const Value& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-000116
  @verifies PPL-SPEC-000158
  @verifies PPL-SPEC-000197
  @verifies PPL-SPEC-000237
*/
template <class System, class Row>
bool row_case(const Row& original, Representation representation) {
  System expected(representation);
  Row lvalue(original);
  const std::string before = fingerprint(lvalue);
  expected.insert(lvalue);
  if (fingerprint(lvalue) != before) {
    return false;
  }
  System actual = [&]() {
    System result(representation);
    Row donor(original);
    result.insert(std::move(donor));
    if (!donor.OK()) {
      throw std::runtime_error("invalid insertion donor");
    }
    donor = original;
    return result;
  }();
  if (!actual.OK() || actual != expected
      || actual.space_dimension() != expected.space_dimension()) {
    return false;
  }
  System const_rvalue(representation);
  const Row preserved(original);
  const std::string const_before = fingerprint(preserved);
  const_rvalue.insert(std::move(preserved));
  return fingerprint(preserved) == const_before
    && const_rvalue.OK() && const_rvalue == expected;
}

/*! @verifies PPL-SPEC-000116
    @verifies PPL-SPEC-000158
    @verifies PPL-SPEC-000197
    @verifies PPL-SPEC-000237 */
bool consuming_rows_and_preserving_sources() {
  const Variable a(0), b(1);
  for (Representation source : {DENSE, SPARSE}) {
    Constraint_System constraints(source);
    constraints.insert(a >= 0);
    constraints.insert(b > 1);
    constraints.insert(a + b == 2);
    Generator_System generators(source);
    generators.insert(point(a + 2*b, 2));
    generators.insert(ray(a));
    generators.insert(closure_point(b));
    Congruence_System congruences(source);
    congruences.insert((2*a %= 1) / 3);
    congruences.insert(b == 1);
    Grid_Generator_System grid_generators(source);
    grid_generators.insert(grid_point(a + 2*b, 3));
    grid_generators.insert(parameter(a - b, 2));
    grid_generators.insert(grid_line(a + b));
    for (Representation target : {DENSE, SPARSE}) {
      for (const auto& row : constraints) {
        if (!row_case<Constraint_System>(row, target)) return false;
      }
      for (const auto& row : generators) {
        if (!row_case<Generator_System>(row, target)) return false;
      }
      for (const auto& row : congruences) {
        if (!row_case<Congruence_System>(row, target)) return false;
      }
      for (const auto& row : grid_generators) {
        if (!row_case<Grid_Generator_System>(row, target)) return false;
      }
      Grid_Generator zero = parameter(0*a);
      zero.set_space_dimension(2);
      if (!row_case<Grid_Generator_System>(zero, target)) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000116 */
bool consuming_constraint_topology_and_alignment() {
  const Variable a(0), b(1);
  for (Representation source : {DENSE, SPARSE}) {
    for (Representation target : {DENSE, SPARSE}) {
      for (dimension_type source_dim : {2, 8}) {
        for (dimension_type target_dim : {0, 2, 12}) {
          for (bool nnc_target : {false, true}) {
            for (Constraint original : {a + 2*b >= 1,
                                        a + 2*b > 1, a + 2*b == 1}) {
              original.set_representation(source);
              original.set_space_dimension(source_dim);
              Constraint_System actual(target);
              actual.set_space_dimension(target_dim);
              if (nnc_target) actual.insert(a > -2);
              Constraint_System expected(actual);
              expected.insert(std::as_const(original));
              actual.insert(std::move(original));
              if (!actual.OK() || actual != expected
                  || actual.space_dimension() != expected.space_dimension()
                  || !original.OK()) return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000158
  @verifies PPL-SPEC-000237
*/
template <class System>
bool system_case(const System& original, Representation representation) {
  System expected(representation);
  for (const auto& row : original) expected.insert(row);
  System actual = [&]() {
    System result(representation);
    System donor(original);
    result.insert(std::move(donor));
    if (!donor.OK() || !donor.empty() || donor.space_dimension() != 0) {
      throw std::runtime_error("uncleared system donor");
    }
    donor = original;
    return result;
  }();
  return actual.OK() && actual == expected
    && actual.space_dimension() == expected.space_dimension();
}

/*! @verifies PPL-SPEC-000158
    @verifies PPL-SPEC-000237 */
bool consuming_systems_and_const_copies() {
  const Variable a(0), b(1);
  for (Representation source : {DENSE, SPARSE}) {
    Congruence_System cgs(source);
    cgs.insert((2*a %= 1) / 3);
    cgs.insert(b == 1);
    Grid_Generator_System gs(source);
    gs.insert(grid_point(a + b, 2));
    gs.insert(parameter(a - b, 3));
    gs.insert(grid_line(a));
    for (Representation target : {DENSE, SPARSE}) {
      if (!system_case(cgs, target) || !system_case(gs, target)) return false;
      const Congruence_System preserved(cgs);
      const std::string before = fingerprint(preserved);
      Congruence_System copied(target);
      copied.insert(std::move(preserved));
      if (fingerprint(preserved) != before || copied != cgs) return false;
    }
    const std::ptrdiff_t n = std::distance(cgs.begin(), cgs.end());
    const Congruence_System& self = cgs;
    cgs.insert(std::move(self));
    if (std::distance(cgs.begin(), cgs.end()) != 2*n || !cgs.OK()) return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-000158
    @verifies PPL-SPEC-000237 */
bool empty_consumed_systems_retain_ambient_dimension() {
  const Variable a(0);
  for (Representation source_rep : {DENSE, SPARSE}) {
    for (Representation target_rep : {DENSE, SPARSE}) {
      for (dimension_type source_dim : {0, 2, 12}) {
        for (dimension_type target_dim : {0, 2, 8}) {
          const dimension_type expected_dim = std::max(source_dim, target_dim);
          Congruence_System source(source_rep), target(target_rep);
          source.set_space_dimension(source_dim);
          target.set_space_dimension(target_dim);
          if (target_dim != 0) target.insert(a == 1);
          Congruence_System expected(target);
          expected.set_space_dimension(expected_dim);
          target.insert(std::move(source));
          if (!source.OK() || !source.empty() || source.space_dimension() != 0
              || !target.OK() || target != expected
              || target.space_dimension() != expected_dim) return false;
          Grid_Generator_System gg_source(source_rep), gg_target(target_rep);
          const auto extend = [&](Grid_Generator_System& system,
                                  dimension_type dimension) {
            if (dimension != 0) {
              Grid_Generator extent = parameter(0*a);
              extent.set_space_dimension(dimension);
              system.insert(std::move(extent));
            }
          };
          extend(gg_source, source_dim);
          if (target_dim != 0) gg_target.insert(grid_point(a));
          extend(gg_target, target_dim);
          Grid_Generator_System gg_expected(gg_target);
          extend(gg_expected, expected_dim);
          gg_target.insert(std::move(gg_source));
          if (!gg_source.OK() || !gg_source.empty()
              || gg_source.space_dimension() != 0 || !gg_target.OK()
              || gg_target != gg_expected
              || gg_target.space_dimension() != expected_dim) return false;
        }
      }
    }
  }
  return true;
}
} // namespace
BEGIN_MAIN
  DO_TEST(consuming_rows_and_preserving_sources);
  DO_TEST(consuming_systems_and_const_copies);
  DO_TEST(consuming_constraint_topology_and_alignment);
  DO_TEST(empty_consumed_systems_retain_ambient_dimension);
END_MAIN

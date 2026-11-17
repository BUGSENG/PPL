/* gridpersistencespec1.cc checks for rational-grid text and ownership.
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
#include "gridpersistenceoracle.hh"
#include "boxallocationfixture.hh"

namespace Parma_Polyhedra_Library {

struct Grid_Status_Test_Access {
  /*!
    @verifies PPL-SPEC-001263
  */
  static const void*
  kinds_address(const Grid& value) {
    return value.dim_kinds.data();
  }

  /*!
    @verifies PPL-SPEC-001263
  */
  static memory_size_type
  components(const Grid& value) {
    return value.con_sys.external_memory_in_bytes() +
           value.gen_sys.external_memory_in_bytes();
  }

  /*!
    @verifies PPL-SPEC-001263
  */
  static void
  reserve_kinds(Grid& value) {
    value.dim_kinds.reserve(79);
  }

  /*!
    @verifies PPL-SPEC-001264
  */
  static void
  remove_point(Grid& value) {
    value.gen_sys = Grid_Generator_System(2);
    value.clear_generators_minimized();
  }

  /*!
    @verifies PPL-SPEC-001264
  */
  static void
  owned_checker_counterexample(Grid& value, unsigned kind) {
    switch (kind) {
    case 0:
      value.space_dim = Grid::max_space_dimension() + 1;
      break;
    case 1:
      value.status.set_empty();
      value.status.set_c_up_to_date();
      break;
    case 2:
      value = Grid(2, EMPTY);
      value.con_sys = Congruence_System(3);
      break;
    case 3: {
      value = Grid(2, EMPTY);
      const Grid universe_grid(2);
      value.gen_sys = universe_grid.grid_generators();
      break;
    }
    case 4: {
      value = Grid();
      const Grid empty_grid(0, EMPTY);
      value.con_sys = empty_grid.congruences();
      break;
    }
    case 5:
      value.con_sys = Congruence_System(1);
      break;
    case 6: {
      const Grid universe_grid(1);
      value.gen_sys = universe_grid.grid_generators();
      break;
    }
    case 7:
      value.dim_kinds.clear();
      break;
    case 8: {
      Grid_Generator_System points;
      points.insert(grid_point(0 * Variable(1)));
      points.insert(grid_point(Variable(0) + 0 * Variable(1)));
      points.insert(grid_point(Variable(1)));
      value.gen_sys = points;
      break;
    }
    case 10: {
      value = Grid(2, EMPTY);
      const Grid empty_grid(1, EMPTY);
      value.gen_sys = empty_grid.grid_generators();
      break;
    }
    case 11:
      value = Grid(2, EMPTY);
      [[fallthrough]];
    case 9: {
      const Grid empty_grid(2, EMPTY);
      auto data = Grid_Persistence_Oracle::system_dump(
        empty_grid.grid_generators());
      data.replace(data.find("not_sorted"), 10, "sorted");
      std::istringstream input(data);
      value.gen_sys.ascii_load(input);
      value.clear_generators_minimized();
      break;
    }
    }
  }

  /*!
    @verifies PPL-SPEC-001264
  */
  static void
  replace_generators(Grid& value, const Grid& other) {
    value.gen_sys = other.gen_sys;
    value.clear_generators_minimized();
  }
};
} // namespace Parma_Polyhedra_Library

namespace {

namespace O = Grid_Persistence_Oracle;
namespace V = Grid_Value_Oracle;

/*! @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262
 * @verifies PPL-SPEC-001264 */
bool
literal_round_trips_preserve_all_grid_values() {
  for (const auto& model : V::models()) {
    for (bool generators : {false, true}) {
      for (unsigned history = 0; history < 5; ++history) {
        for (auto storage : {DENSE, SPARSE}) {
          auto rows = V::congruences(model);
          rows.set_representation(storage);
          auto points = V::generators(model);
          points.set_representation(storage);
          const Grid source = generators ? Grid(points) : Grid(rows);
          if (history == 1) {
            source.congruences();
          }
          if (history == 2) {
            source.minimized_congruences();
          }
          if (history == 3) {
            source.grid_generators();
          }
          if (history == 4) {
            source.minimized_grid_generators();
          }
          const auto data = O::dump(source);
          if (O::dump(source) != data) {
            return false;
          }
          Grid restored(4, UNIVERSE);
          std::istringstream in(data + " trailer");
          if (!restored.ascii_load(in) || !restored.OK() ||
              restored.OK(true) == model.empty ||
              !V::classify(restored, model) || !V::views(restored, model)) {
            return false;
          }
          std::string trailer;
          if (!(in >> trailer) || trailer != "trailer") {
            return false;
          }
          for (std::size_t length = 0; length < data.find("dimension_kinds");
               ++length) {
            Grid incomplete(1, EMPTY);
            std::istringstream prefix(data.substr(0, length));
            if (incomplete.ascii_load(prefix)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001262
 * @verifies PPL-SPEC-001264 */
bool
incompatible_owned_records_are_rejected() {
  bool result = true;
  for (const auto& [name, data] : O::invalid_records()) {
    Grid target;
    std::istringstream in(data);
    if (target.ascii_load(in)) {
      nout << "Accepted " << name << '\n';
      result = false;
    }
  }
  return result;
}

/*! @verifies PPL-SPEC-000160
 * @verifies PPL-SPEC-000240
 * @verifies PPL-SPEC-001262 */
bool
nested_systems_reject_incompatible_encoded_state() {
  bool result = true;
  const Variable x(0);
  Congruence_System malformed_header;
  std::istringstream wrong_separator("0 y 2 SPARSE\n");
  if (malformed_header.ascii_load(wrong_separator)) {
    result = false;
  }
  auto rows = O::system_dump(Congruence_System((x %= 0) / 2));
  rows.replace(0, 5, "1 x 2");
  Congruence_System loaded_rows;
  std::istringstream row_input(rows);
  if (loaded_rows.ascii_load(row_input)) {
    nout << "Accepted row dimension mismatch\n";
    result = false;
  }
  const Grid empty_grid(2, EMPTY);
  auto gs = O::system_dump(empty_grid.grid_generators());
  for (bool topology : {false, true}) {
    auto malformed = gs;
    if (topology) {
      malformed.replace(malformed.find("NECESSARILY_CLOSED"), 18,
                        "NOT_NECESSARILY_CLOSED");
    } else {
      malformed.replace(malformed.find("not_sorted"), 10, "sorted");
    }
    Grid_Generator_System loaded;
    std::istringstream in(malformed);
    if (loaded.ascii_load(in)) {
      nout << "Accepted generator system state " << topology << '\n';
      result = false;
    }
  }
  return result;
}

/*! @verifies PPL-SPEC-001264 */
bool
checker_recognizes_owned_counterexamples() {
  const Variable x(0);
  bool valid = true;
  for (unsigned kind = 0; kind < 12; ++kind) {
    Grid invalid(2);
    Grid_Status_Test_Access::owned_checker_counterexample(invalid, kind);
    if (invalid.OK()) {
      nout << "Checker accepted owned counterexample " << kind << '\n';
      valid = false;
    }
  }
  {
    Grid missing(2);
    Grid_Status_Test_Access::remove_point(missing);
    if (missing.OK()) {
      nout << "Checker accepted no supporting point\n";
      valid = false;
    }
  }
  for (unsigned kind = 0; kind < 2; ++kind) {
    Grid left(2), right(2);
    if (kind == 0) {
      left.add_congruence((x == 0) / 0);
      right.add_congruence((x == 1) / 0);
    } else {
      left.add_congruence((x %= 0) / 2);
      right.add_congruence((x %= 0) / 4);
    }
    left.minimized_grid_generators();
    right.minimized_grid_generators();
    Grid_Status_Test_Access::replace_generators(left, right);
    if (left.OK()) {
      nout << "Checker accepted different descriptions " << kind << '\n';
      valid = false;
    }
  }
  return valid;
}

/*! @verifies PPL-SPEC-001263 */
bool
dimension_kind_allocations_are_counted_including_spare_capacity() {
  bool valid = true;
  for (unsigned n : {0, 1, 3, 9}) {
    for (bool spare : {false, true}) {
      Box_Allocation::Observe observation;
      Grid value(n);
      value.minimized_grid_generators();
      value.minimized_congruences();
      if (spare) {
        Grid_Status_Test_Access::reserve_kinds(value);
      }
      const auto check = [&]() {
        const void* address = Grid_Status_Test_Access::kinds_address(value);
        std::size_t bytes = 0;
        for (const auto& entry : Box_Allocation::entries) {
          if (entry.address == address) {
            bytes = entry.bytes;
          }
        }
        const auto before = O::dump(value);
        Box_Allocation::fail_after = 0;
        memory_size_type external = 0, total = 0;
        try {
          external = value.external_memory_in_bytes();
          total = value.total_memory_in_bytes();
        } catch (...) {
          Box_Allocation::fail_after = -1;
          return false;
        }
        Box_Allocation::fail_after = -1;
        if (external != Grid_Status_Test_Access::components(value) + bytes ||
            total != sizeof(Grid) + external || O::dump(value) != before) {
          nout << "Memory dimension " << value.space_dimension()
               << " vector bytes " << bytes << '\n';
          return false;
        }
        return !Box_Allocation::exhausted;
      };
      valid = check() && valid;
      if (n > 1) {
        value.remove_higher_space_dimensions(1);
        valid = check() && valid;
      }
    }
  }
  return valid;
}

/*! @verifies PPL-SPEC-001260
 * @verifies PPL-SPEC-001261 */
bool
stream_identity_and_stderr_export() {
  using namespace IO_Operators;
  for (unsigned n : {0, 2}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      Grid value(n, kind);
      std::ostringstream out;
      if (&(out << value) != &out ||
          out.str() != (kind == EMPTY ? "false" : "true")) {
        return false;
      }
      std::ostringstream captured;

      struct Restore {
        std::streambuf* old;

        ~Restore() {
          std::cerr.rdbuf(old);
        }
      } restore{std::cerr.rdbuf(captured.rdbuf())};

      value.ascii_dump();
      if (captured.str() != O::dump(value)) {
        return false;
      }
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(literal_round_trips_preserve_all_grid_values);
DO_TEST(incompatible_owned_records_are_rejected);
DO_TEST(nested_systems_reject_incompatible_encoded_state);
DO_TEST(checker_recognizes_owned_counterexamples);
DO_TEST(dimension_kind_allocations_are_counted_including_spare_capacity);
DO_TEST(stream_identity_and_stderr_export);
END_MAIN

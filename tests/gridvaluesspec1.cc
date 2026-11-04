/* gridvaluesspec1 checks for rational-grid values.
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include "gridvalueoracle.hh"
#include <type_traits>

namespace {

namespace O = Grid_Value_Oracle;

/*! @verifies PPL-SPEC-001241
 * @verifies PPL-SPEC-001242
 * @verifies PPL-SPEC-001248
 * @verifies PPL-SPEC-001249 */
bool
distinguished_values_and_dimensions() {
  static_assert(std::is_same_v<Grid::coefficient_type, Coefficient>);
  if (Grid::max_space_dimension() == 0) {
    return false;
  }
  const Grid default_value;
  if (!default_value.is_universe() || default_value.space_dimension() != 0) {
    return false;
  }
  for (unsigned n : {0, 1, 3}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      const Grid value(n, kind);
      if (value.space_dimension() != n ||
          value.affine_dimension() != (kind == EMPTY ? 0 : n) ||
          value.is_empty() != (kind == EMPTY) ||
          value.is_universe() != (kind == UNIVERSE) ||
          value.is_bounded() != (kind == EMPTY || n == 0) ||
          value.is_discrete() != (kind == EMPTY || n == 0) ||
          value.contains_integer_point() != (kind == UNIVERSE)) {
        return false;
      }
      try {
        (void)value.constrains(Variable(n));
        return false;
      } catch (const std::invalid_argument&) {
      }
    }
  }
  for (auto n : {Grid::max_space_dimension() + 1, not_a_dimension()}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      try {
        const Grid rejected(n, kind);
        return false;
      } catch (const std::length_error&) {
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001241
 * @verifies PPL-SPEC-001245
 * @verifies PPL-SPEC-001246
 * @verifies PPL-SPEC-001248
 * @verifies PPL-SPEC-001249
 * @verifies PPL-SPEC-001250 */
bool
independent_values_and_dual_views() {
  unsigned index = 0;
  for (const auto& model : O::models()) {
    const auto cgs = O::congruences(model);
    const auto before = O::record(cgs);
    for (unsigned history = 0; history < 5; ++history) {
      Grid from_rows(cgs);
      if (history == 1) {
        from_rows.congruences();
      }
      if (history == 2) {
        from_rows.minimized_congruences();
      }
      if (history == 3) {
        from_rows.grid_generators();
      }
      if (history == 4) {
        from_rows.minimized_grid_generators();
      }
      if (!O::classify(from_rows, model) || !O::views(from_rows, model)) {
        nout << "Congruence model " << index << " history " << history
             << '\n';
        return false;
      }
    }
    auto consumed = cgs;
    const Grid recycled(consumed, Recycle_Input());
    if (!O::classify(recycled, model) || !O::views(recycled, model) ||
        O::record(cgs) != before) {
      return false;
    }
    std::vector<unsigned> order(model.generators.size());
    std::iota(order.begin(), order.end(), 0);
    do {
      const auto gs = O::generators(model, order);
      const auto saved = O::record(gs);
      for (unsigned history = 0; history < 5; ++history) {
        Grid value(gs);
        if (history == 1) {
          value.congruences();
        }
        if (history == 2) {
          value.minimized_congruences();
        }
        if (history == 3) {
          value.grid_generators();
        }
        if (history == 4) {
          value.minimized_grid_generators();
        }
        if (!O::classify(value, model) || !O::views(value, model)) {
          nout << "Generator model " << index << " history " << history
               << '\n';
          return false;
        }
      }
      auto input = gs;
      const Grid value(input, Recycle_Input());
      if (!O::classify(value, model) || !O::views(value, model) ||
          O::record(gs) != saved) {
        return false;
      }
    } while (std::next_permutation(order.begin(), order.end()));
    ++index;
  }
  return true;
}

/*! @verifies PPL-SPEC-001248
 * @verifies PPL-SPEC-001249 */
bool
cold_classification_queries() {
  for (const auto& model : O::models()) {
    for (bool from_generators : {false, true}) {
      for (unsigned history = 0; history < 3; ++history) {
        const unsigned affine =
          model.empty ? 0 : O::rank(O::directions(model), model.n);
        for (unsigned query = 0; query < 7; ++query) {
          const Grid value = from_generators ? Grid(O::generators(model))
                                             : Grid(O::congruences(model));
          if (history == 1) {
            value.minimized_grid_generators();
          }
          if (history == 2) {
            value.minimized_congruences();
          }
          switch (query) {
          case 0:
            if (value.is_empty() != model.empty) {
              return false;
            }
            break;
          case 1:
            if (value.is_universe() != model.universe) {
              return false;
            }
            break;
          case 2:
            if (value.is_bounded() != (model.empty || affine == 0)) {
              return false;
            }
            break;
          case 3:
            if (value.is_discrete() != model.discrete) {
              return false;
            }
            break;
          case 4:
            if (value.contains_integer_point() != model.integer_point) {
              return false;
            }
            break;
          case 5:
            if (value.affine_dimension() != affine) {
              return false;
            }
            break;
          case 6:
            if (!value.is_topologically_closed()) {
              return false;
            }
            break;
          }
          if (!value.OK()) {
            return false;
          }
        }
        const auto lines = O::directions(model, true);
        const unsigned line_rank = O::rank(lines, model.n);
        for (unsigned i = 0; i < model.n; ++i) {
          const Grid value = from_generators ? Grid(O::generators(model))
                                             : Grid(O::congruences(model));
          if (history == 1) {
            value.minimized_grid_generators();
          }
          if (history == 2) {
            value.minimized_congruences();
          }
          auto with_axis = lines;
          O::Vector axis(model.n);
          axis[i] = 1;
          with_axis.push_back(axis);
          if (value.constrains(Variable(i)) !=
                (model.empty || O::rank(with_axis, model.n) != line_rank) ||
              !value.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001249 */
bool
generator_order_discreteness() {
  const Variable x(0), y(1);
  for (bool periodic : {false, true}) {
    for (bool recycle : {false, true}) {
      Grid_Generator_System input;
      input.insert(grid_line(x));
      input.insert(grid_point(0 * (periodic ? y : x)));
      if (periodic) {
        input.insert(parameter(y));
      }
      const Grid value = recycle ? Grid(input, Recycle_Input()) : Grid(input);
      if (value.is_bounded() || value.is_discrete()) {
        return false;
      }
      value.minimized_grid_generators();
      if (value.is_discrete() || !value.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001245
 * @verifies PPL-SPEC-001249 */
bool
cold_constant_congruences() {
  for (unsigned n : {1, 2, 8}) {
    for (bool proper : {false, true}) {
      for (bool recycle : {false, true}) {
        Congruence_System rows;
        rows.set_space_dimension(n);
        rows.insert((Linear_Expression(0) %= 1) / (proper ? 2 : 0));
        const Grid value = recycle ? Grid(rows, Recycle_Input()) : Grid(rows);
        if (value.is_universe() || !value.is_empty() || value.is_universe() ||
            !value.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001243
 * @verifies PPL-SPEC-001250 */
bool
copied_empty_descriptions() {
  for (unsigned n : {0, 1, 2, 3}) {
    const Grid source(n, EMPTY);
    for (auto complexity :
         {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
      const Grid copy(source, complexity);
      if (!copy.is_empty() || copy.space_dimension() != n ||
          copy.congruences().space_dimension() != n ||
          !Grid(copy.congruences()).is_empty() ||
          !Grid(copy.minimized_congruences()).is_empty() ||
          !Grid(copy.grid_generators()).is_empty() ||
          !Grid(copy.minimized_grid_generators()).is_empty()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001241
 * @verifies PPL-SPEC-001243
 * @verifies PPL-SPEC-001244
 * @verifies PPL-SPEC-001250 */
bool
independent_ownership_and_exchange() {
  const auto models = O::models();
  for (const auto& model : models) {
    for (bool generated : {false, true}) {
      for (unsigned history = 0; history < 4; ++history) {
        Grid source = generated ? Grid(O::generators(model))
                                : Grid(O::congruences(model));
        if (history & 1) {
          source.minimized_congruences();
        }
        if (history & 2) {
          source.minimized_grid_generators();
        }
        for (auto complexity :
             {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
          Grid copy(source, complexity), assigned(4, EMPTY);
          if (&(assigned = copy) != &assigned) {
            nout << "Ownership model " << (&model - models.data())
                 << " history " << history << " check 1\n";
            return false;
          }
          const Grid* alias = &assigned;
          assigned = *alias;
          Congruence_System rows = source.congruences();
          Grid_Generator_System gs = source.grid_generators();
          source = Grid(model.n, EMPTY);
          if (!O::views(copy, model) || !O::views(assigned, model) ||
              !O::views(Grid(rows), model) || !O::views(Grid(gs), model)) {
            nout << "Ownership model " << (&model - models.data())
                 << " history " << history << " check 2\n";
            return false;
          }
          assigned = Grid(4, UNIVERSE);
          copy.m_swap(assigned);
          if (copy.space_dimension() != 4 || !copy.is_universe() ||
              !O::views(assigned, model)) {
            nout << "Ownership model " << (&model - models.data())
                 << " history " << history << " check 3\n";
            return false;
          }
          using Parma_Polyhedra_Library::swap;
          swap(copy, assigned);
          copy.m_swap(copy);
          swap(copy, copy);
          if (!O::views(copy, model) || assigned.space_dimension() != 4 ||
              !assigned.is_universe()) {
            nout << "Ownership model " << (&model - models.data())
                 << " history " << history << " check 4\n";
            return false;
          }
          source = generated ? Grid(O::generators(model))
                             : Grid(O::congruences(model));
        }
        Grid survivor;
        {
          const Grid local(source);
          survivor = local;
        }
        if (!O::views(survivor, model)) {
          nout << "Ownership model " << (&model - models.data())
               << " history " << history << " check 5\n";
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001248
 * @verifies PPL-SPEC-001249
 * @verifies PPL-SPEC-001250 */
bool
reloaded_dual_descriptions() {
  for (const auto& model : O::models()) {
    for (bool minimize_rows : {false, true}) {
      const Grid source(O::congruences(model));
      source.minimized_congruences();
      source.minimized_grid_generators();
      std::istringstream record(O::record(source));
      const Grid value = [&record]() {
        Grid loaded;
        if (!loaded.ascii_load(record) || !loaded.OK()) {
          throw std::logic_error(
            "Invalid reloaded dual-description fixture.");
        }
        return loaded;
      }();
      if (minimize_rows) {
        value.minimized_congruences();
      }
      const unsigned expected =
        model.empty ? 0 : O::rank(O::directions(model), model.n);
      if (value.affine_dimension() != expected || !O::views(value, model)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001245
 * @verifies PPL-SPEC-001246
 * @verifies PPL-SPEC-001247 */
bool
descriptor_edge_cases() {
  const Variable x(0), y(1);
  const auto oversized = Grid::max_space_dimension() + 1;
  for (bool recycle : {false, true}) {
    if (oversized <= Congruence_System::max_space_dimension()) {
      Congruence_System too_large;
      too_large.set_space_dimension(oversized);
      try {
        const Grid rejected =
          recycle ? Grid(too_large, Recycle_Input()) : Grid(too_large);
        return false;
      } catch (const std::length_error&) {
      }
    }
    if (oversized <= Constraint_System::max_space_dimension()) {
      Constraint_System too_large;
      too_large.set_space_dimension(oversized);
      try {
        const Grid rejected =
          recycle ? Grid(too_large, Recycle_Input()) : Grid(too_large);
        return false;
      } catch (const std::length_error&) {
      }
    }
    Constraint_System cs;
    cs.insert(2 * x - y == 1);
    cs.insert(4 * x - 2 * y == 2);
    cs.set_space_dimension(3);
    const auto saved = O::record(cs);
    const Grid affine = recycle ? Grid(cs, Recycle_Input()) : Grid(cs);
    const O::Model model{
      3,
      {{{2, -1, 0}, 1, 0}},
      {{'P', {1, 0, 0}, 2}, {'L', {1, 2, 0}, 1}, {'L', {0, 0, 1}, 1}},
      false,
      false,
      false,
      true};
    if (!O::classify(affine, model) || !O::views(affine, model)) {
      return false;
    }
    if (!recycle && O::record(cs) != saved) {
      return false;
    }
    for (bool strict : {false, true}) {
      Constraint_System unsupported;
      unsupported.insert(strict ? x > 0 : x >= 0);
      try {
        const Grid rejected =
          recycle ? Grid(unsupported, Recycle_Input()) : Grid(unsupported);
        return false;
      } catch (const std::invalid_argument&) {
      }
    }
    for (int a : {-1, 0, 1}) {
      for (unsigned relation = 0; relation < 3; ++relation) {
        Constraint_System constants;
        const Linear_Expression e(a);
        constants.insert(relation == 0   ? e == 0
                         : relation == 1 ? e >= 0
                                         : e > 0);
        const Grid zero =
          recycle ? Grid(constants, Recycle_Input()) : Grid(constants);
        const bool truth = relation == 0   ? a == 0
                           : relation == 1 ? a >= 0
                                           : a > 0;
        if (zero.space_dimension() != 0 || zero.is_empty() == truth ||
            zero.is_universe() != truth) {
          return false;
        }
      }
    }
    Constraint_System contradictory;
    contradictory.insert(x == 0);
    contradictory.insert(x == 1);
    const Grid empty =
      recycle ? Grid(contradictory, Recycle_Input()) : Grid(contradictory);
    if (!empty.is_empty() || empty.space_dimension() != 1) {
      return false;
    }
    for (unsigned dimension : {0, 3}) {
      Constraint_System free;
      free.set_space_dimension(dimension);
      const Grid universe =
        recycle ? Grid(free, Recycle_Input()) : Grid(free);
      if (!universe.is_universe() ||
          universe.space_dimension() != dimension) {
        return false;
      }
    }
    for (bool line : {false, true}) {
      Grid_Generator_System missing_point;
      missing_point.insert(line ? grid_line(x) : parameter(x));
      try {
        const Grid rejected = recycle ? Grid(missing_point, Recycle_Input())
                                      : Grid(missing_point);
        return false;
      } catch (const std::invalid_argument&) {
      }
    }
  }
  return Grid::can_recycle_congruence_systems() &&
         Grid::can_recycle_constraint_systems();
}

/*! @verifies PPL-SPEC-001247
 * @verifies PPL-SPEC-001278 */
bool
recycled_equalities_handle_nnc_storage_and_free_dimensions() {
  const Variable x(0), y(1), z(2);
  Grid_Generator_System expected_rows(5);
  expected_rows.insert(grid_point(3 * x + 4 * z, 6));
  expected_rows.insert(grid_line(x + 2 * y));
  expected_rows.insert(grid_line(Variable(3)));
  expected_rows.insert(grid_line(Variable(4)));
  const Grid expected(expected_rows);
  for (auto representation : {DENSE, SPARSE}) {
    for (bool nnc : {false, true}) {
      for (bool construct : {false, true}) {
        Constraint_System equalities(representation);
        equalities.insert(2 * x - y == 1);
        equalities.insert(3 * z == 2);
        // The NNC description also contains hidden epsilon coordinates
        // and tautological internal inequalities skipped by iteration.
        const NNC_Polyhedron ph(equalities);
        Constraint_System donor(nnc ? ph.constraints() : equalities,
                                representation);
        donor.set_space_dimension(construct ? 5 : 3);
        Grid value = construct ? Grid(donor, Recycle_Input()) : Grid(5);
        if (!construct) {
          value.add_recycled_constraints(donor);
        }
        if (!value.OK() || value.space_dimension() != 5
            || value != expected) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001656
 * @verifies PPL-SPEC-001245 */
bool
common_modulus_normalization_preserves_grids() {
  const Variable x(0), y(1), z(2);
  for (auto representation : {DENSE, SPARSE}) {
    for (unsigned pattern = 0; pattern != 8; ++pattern) {
      Congruence_System rows(3, representation);
      unsigned periods[3] = {1, 1, 1};
      bool constrained[3] = {false, false, false};
      bool equality[3] = {false, false, false};
      for (unsigned i = 0; i != (pattern == 0 ? 0 : 8); ++i) {
        const unsigned coordinate = i % 3;
        const unsigned modulus = pattern == 1 ? 0 : pattern == 2 ? 6
          : pattern == 3 ? (i % 2 ? 3 : 6)
          : pattern == 4 ? (i % 2 ? 2 : 3)
          : pattern == 5 ? (i == 0 || i == 7 ? 0 : 6)
          : pattern == 6 ? (i == 3 ? 0 : 1) : (i % 2 ? 5 : 6);
        rows.insert(Congruence((Variable(coordinate) %= 0) / modulus,
                               representation));
        constrained[coordinate] = true;
        if (modulus == 0) {
          equality[coordinate] = true;
        }
        else {
          // Compute the small independent period by divisibility, not
          // through the library's LCM or normalization helpers.
          const unsigned previous = periods[coordinate];
          while (periods[coordinate] % modulus != 0) {
            periods[coordinate] += previous;
          }
        }
      }
      std::ostringstream before;
      rows.ascii_dump(before);
      Grid_Generator_System generators(3);
      generators.insert(grid_point());
      for (unsigned i = 0; i != 3; ++i) {
        if (!constrained[i]) {
          generators.insert(grid_line(Variable(i)));
        }
        else if (!equality[i]) {
          generators.insert(parameter(periods[i] * Variable(i)));
        }
      }
      const Grid expected(generators);
      for (bool recycle : {false, true}) {
        Congruence_System donor(rows);
        Grid value = recycle ? Grid(donor, Recycle_Input()) : Grid(donor);
        std::ostringstream after;
        rows.ascii_dump(after);
        if (!value.OK() || value.space_dimension() != 3 || value != expected
            || after.str() != before.str()) {
          return false;
        }
        // Re-enter normalization through the dual-description machinery.
        value.add_congruence((x %= 0) / 1);
        if (constrained[0] && value != expected) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001656
 * @verifies PPL-SPEC-001245 */
bool
large_common_moduli_preserve_periods() {
#ifdef PPL_GMP_INTEGERS
  const Variable x(0), y(1), z(2);
  for (auto representation : {DENSE, SPARSE}) {
    for (unsigned bits : {512U, 2048U, 8192U}) {
      const mpz_class base = (mpz_class(1) << bits) + 17;
      for (bool mixed : {false, true}) {
        Congruence_System rows(3, representation);
        for (unsigned i = 0; i != 8; ++i) {
          rows.insert(Congruence((x %= 0) / (mixed && i % 2 ? 3 * base : base),
                                 representation));
        }
        Grid_Generator_System generators(3);
        generators.insert(grid_point());
        generators.insert(parameter((mixed ? 3 * base : base) * x));
        generators.insert(grid_line(y));
        generators.insert(grid_line(z));
        const Grid expected(generators);
        std::ostringstream before;
        rows.ascii_dump(before);
        Grid value(rows);
        (void)value.minimized_congruences();
        std::ostringstream after;
        rows.ascii_dump(after);
        if (!value.OK() || value != expected || after.str() != before.str()) {
          return false;
        }
      }
    }
  }
#endif
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(distinguished_values_and_dimensions);
DO_TEST(cold_classification_queries);
DO_TEST(generator_order_discreteness);
DO_TEST(cold_constant_congruences);
DO_TEST(copied_empty_descriptions);
DO_TEST(independent_values_and_dual_views);
DO_TEST(independent_ownership_and_exchange);
DO_TEST(reloaded_dual_descriptions);
DO_TEST(descriptor_edge_cases);
DO_TEST(recycled_equalities_handle_nnc_storage_and_free_dimensions);
DO_TEST(common_modulus_normalization_preserves_grids);
DO_TEST(large_common_moduli_preserve_periods);
END_MAIN

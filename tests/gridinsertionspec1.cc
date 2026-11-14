/* Bulk generator-insertion checks for rational grids.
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
#include <utility>
#include "gridinsertionoracle.hh"

namespace {

namespace O = Grid_Insertion_Oracle;
namespace V = Grid_Value_Oracle;
namespace R = Grid_Relation_Oracle;

/*! @verifies PPL-SPEC-001271
 * @verifies PPL-SPEC-001272 */
bool
literal_cosets_control_bulk_generator_insertion() {
  const std::vector<O::Factor> bases{
    {'E', 0, 0},
    {'P', V::fraction(1, 2), 0},
    {'Z', 0, 2},
    {'Z', V::fraction(1, 2), V::fraction(3, 2)},
    {'R', 0, 0}};
  for (const auto& base : bases) {
    for (const auto& input : O::inputs()) {
      for (bool coupled : {false, true}) {
        for (unsigned history = 0; history < 6; ++history) {
          for (auto storage : {DENSE, SPARSE}) {
            for (bool recycled : {false, true}) {
              Grid value = R::value({base, {'P', O::fixed_ordinate(), 0}},
                                    coupled, history);
              auto gs = O::generators(input, coupled, storage);
              const auto saved = V::record(gs);
              bool expected_rejection = false;
              O::Factor expected{};
              try {
                expected = O::inserted(base, input);
              } catch (const std::invalid_argument&) {
                expected_rejection = true;
              }
              bool rejected = false;
              try {
                if (recycled) {
                  value.add_recycled_grid_generators(gs);
                } else {
                  value.add_grid_generators(gs);
                }
              } catch (const std::invalid_argument&) {
                rejected = true;
              }
              if (rejected != expected_rejection ||
                  (!recycled && V::record(gs) != saved) ||
                  (!rejected && !O::observes(value, expected, coupled))) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001271
 * @verifies PPL-SPEC-001272 */
bool
pending_contradictions_use_empty_insertion_rules() {
  const Variable x(0), y(1);
  for (bool constant : {false, true}) {
    for (int modulus : {2, 3, 5}) {
      for (unsigned kind = 0; kind < 5; ++kind) {
        for (bool recycled : {false, true}) {
          for (auto storage : {DENSE, SPARSE}) {
            Congruence_System rows;
            rows.set_space_dimension(2);
            if (constant) {
              rows.insert((Linear_Expression(0) %= 1) / modulus);
            } else {
              rows.insert((x %= 0) / modulus);
              rows.insert((x %= 1) / modulus);
            }
            Grid value(rows);
            Grid_Generator_System input(dimension_type(2), storage);
            if (kind == 0 || kind == 3) {
              input.insert(grid_point(x + 3 * y, 2));
            }
            if (kind == 1 || kind == 3) {
              input.insert(parameter(3 * x + 0 * y, 2));
            }
            if (kind == 2) {
              input.insert(grid_line(y));
            }
            const auto saved = V::record(input);
            bool rejected = false;
            try {
              if (recycled) {
                value.add_recycled_grid_generators(input);
              } else {
                value.add_grid_generators(input);
              }
            } catch (const std::invalid_argument&) {
              rejected = true;
            }
            if (rejected != (kind == 1 || kind == 2) ||
                (!recycled && V::record(input) != saved)) {
              return false;
            }
            if (rejected) {
              continue;
            }
            Congruence_System expected;
            expected.set_space_dimension(2);
            if (kind == 4) {
              expected.insert((Linear_Expression(0) %= 1) / 0);
            } else {
              expected.insert((2 * x %= 1) / (kind == 3 ? 3 : 0));
              expected.insert((2 * y == 3) / 0);
            }
            if (!value.OK() || value != Grid(expected) ||
                value.space_dimension() != 2) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001271
 * @verifies PPL-SPEC-001272 */
bool
dimensions_zero_spaces_and_lower_dimensional_rows() {
  const Variable x(0), y(1);
  for (bool recycled : {false, true}) {
    for (auto state : {EMPTY, UNIVERSE}) {
      Grid zero(0, state);
      Grid_Generator_System empty;
      if (recycled) {
        zero.add_recycled_grid_generators(empty);
      } else {
        zero.add_grid_generators(empty);
      }
      if (zero != Grid(0, state)) {
        return false;
      }
      Grid_Generator_System point_system(grid_point());
      if (recycled) {
        zero.add_recycled_grid_generators(point_system);
      } else {
        zero.add_grid_generators(point_system);
      }
      if (zero != Grid() || !zero.OK()) {
        return false;
      }
      for (bool populated : {false, true}) {
        Grid value(1, state);
        Grid_Generator_System oversized(dimension_type(2));
        if (populated) {
          oversized.insert(grid_point(y));
        }
        const auto saved = V::record(value);
        bool rejected = false;
        try {
          if (recycled) {
            value.add_recycled_grid_generators(oversized);
          } else {
            value.add_grid_generators(oversized);
          }
        } catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (!rejected || V::record(value) != saved) {
          return false;
        }
      }
      Grid low(3, EMPTY);
      Grid_Generator_System short_rows;
      short_rows.insert(grid_point(x, 2));
      short_rows.insert(parameter(3 * x, 2));
      if (recycled) {
        low.add_recycled_grid_generators(short_rows);
      } else {
        low.add_grid_generators(short_rows);
      }
      Congruence_System expected;
      expected.set_space_dimension(3);
      expected.insert((2 * x %= 1) / 3);
      expected.insert((y == 0) / 0);
      expected.insert((Variable(2) == 0) / 0);
      if (low.space_dimension() != 3 || low != Grid(expected) || !low.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001271
 * @verifies PPL-SPEC-001272 */
bool
zero_dimensional_origin_joins_an_integer_lattice() {
  const Variable x(0), y(1);
  for (bool recycled : {false, true}) {
    Grid value(Grid_Generator_System(grid_point(x + 0 * y)));
    Grid_Generator_System origin(grid_point());
    if (recycled) {
      value.add_recycled_grid_generators(origin);
    } else {
      value.add_grid_generators(origin);
    }
    Congruence_System expected;
    expected.set_space_dimension(2);
    expected.insert((x %= 0) / 1);
    expected.insert((y == 0) / 0);
    if (value != Grid(expected) || !value.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001271
 * @verifies PPL-SPEC-001272 */
bool
zero_dimensional_origins_preserve_fractional_periods() {
  const Variable x(0), y(1);
  std::vector<int> divisors{1, 2, 3, 5};
#if PPL_GMP_INTEGERS
  divisors.push_back(257);
#endif
  for (unsigned state = 0; state < 3; ++state) {
    for (int den : divisors) {
      for (unsigned history = 0; history < 3; ++history) {
        for (bool recycled : {false, true}) {
          for (auto storage : {DENSE, SPARSE}) {
            Grid_Generator_System rows(dimension_type(2), storage);
            rows.insert(grid_point(x + (state == 1 ? 1 : 0) * y, den));
            if (state == 1) {
              rows.insert(parameter(3 * x + 0 * y, den));
            }
            if (state == 2) {
              rows.insert(grid_line(y));
            }
            Grid value(rows);
            if (history == 1) {
              value.minimized_congruences();
            }
            if (history == 2) {
              value.minimized_grid_generators();
            }
            Grid_Generator_System origin(dimension_type(0), storage);
            origin.insert(grid_point());
            const auto saved = V::record(origin);
            if (recycled) {
              value.add_recycled_grid_generators(origin);
            } else {
              value.add_grid_generators(origin);
            }
            Congruence_System expected;
            expected.set_space_dimension(2);
            if (state == 1) {
              expected.insert((den* y %= 0) / 1);
              expected.insert((den* x - den* y %= 0) / 3);
            } else {
              expected.insert((den* x %= 0) / 1);
              if (state == 0) {
                expected.insert((y == 0) / 0);
              }
            }
            if (value != Grid(expected) || !value.OK() ||
                value.space_dimension() != 2 ||
                (!recycled && V::record(origin) != saved)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001271 */
bool
copied_borrowed_generator_views_are_idempotent() {
  for (const auto& model : V::models()) {
    for (unsigned history = 0; history < 3; ++history) {
      Grid value(V::congruences(model));
      if (history == 1) {
        value.minimized_congruences();
      }
      if (history == 2) {
        value.minimized_grid_generators();
      }
      const Grid expected(value);
      value.add_grid_generators(value.grid_generators());
      if (value != expected || value.space_dimension() != model.n ||
          !value.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001271 */
bool
copied_generators_preserve_divisors_and_zero_extended_coordinates() {
  const Variable x(0), y(1);
  for (dimension_type n : {3, 6}) {
    for (dimension_type input_dimension : {2, 3}) {
      for (auto target : {DENSE, SPARSE}) {
        for (auto source : {DENSE, SPARSE}) {
          Grid_Generator_System initial(n, target);
          for (dimension_type i = 2; i < n; ++i) {
            initial.insert(grid_line(Variable(i)));
          }
          initial.insert(parameter(x - y, 2));
          initial.insert(grid_point(x + 2*y, 2));
          Grid value(std::move(initial));
          Grid_Generator_System input(input_dimension, source);
          input.insert(grid_line(y));
          input.insert(parameter(x + 3*y, 2));
          input.insert(grid_point(2*x - y, 3));
          input.insert(grid_point(x + 2*y, 6));
          const auto saved = V::record(input);
          Congruence_System rows(n);
          rows.insert((6*x %= 0) / 1);
          const Grid expected(rows);
          // The first insertion changes divisor 2 to 6; repetition keeps 6.
          for (unsigned repeat = 0; repeat != 2; ++repeat) {
            value.add_grid_generators(input);
            if (!value.OK() || value != expected
                || value.space_dimension() != n || V::record(input) != saved) {
              return false;
            }
            const auto& actual = value.grid_generators();
            Coefficient divisor = 0;
            for (const auto& generator : actual) {
              if (generator.space_dimension() != n) {
                return false;
              }
              if (generator.is_point() || generator.is_parameter()) {
                if (divisor == 0) {
                  divisor = generator.divisor();
                } else if (divisor != generator.divisor()) {
                  return false;
                }
              }
            }
          }
          Grid_Generator_System lines(input_dimension, source);
          lines.insert(grid_line(x));
          value.add_grid_generators(lines);
          if (!value.is_universe() || !value.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(literal_cosets_control_bulk_generator_insertion);
DO_TEST(pending_contradictions_use_empty_insertion_rules);
DO_TEST(dimensions_zero_spaces_and_lower_dimensional_rows);
DO_TEST(zero_dimensional_origin_joins_an_integer_lattice);
DO_TEST(zero_dimensional_origins_preserve_fractional_periods);
DO_TEST(copied_borrowed_generator_views_are_idempotent);
  DO_TEST(copied_generators_preserve_divisors_and_zero_extended_coordinates);
END_MAIN

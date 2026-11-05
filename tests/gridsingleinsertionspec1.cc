/* Single generator-insertion checks for rational grids.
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
#include "gridinsertionoracle.hh"

namespace {

namespace O = Grid_Insertion_Oracle;
namespace V = Grid_Value_Oracle;
namespace R = Grid_Relation_Oracle;

/*! @verifies PPL-SPEC-001273 */
bool
single_generators_follow_independent_coset_calculations() {
  const std::vector<O::Factor> bases{
    {'E', 0, 0},
    {'P', V::fraction(1, 2), 0},
    {'Z', 0, 2},
    {'Z', V::fraction(1, 2), V::fraction(3, 2)},
    {'R', 0, 0}};
  const std::vector<O::Input> inputs{{'P', V::fraction(-1, 3)},
                                     {'P', 0},
                                     {'Q', V::fraction(2, 3)},
                                     {'Q', 0},
                                     {'L', 1}};
  for (const auto& base : bases) {
    for (const auto& input : inputs) {
      for (bool coupled : {false, true}) {
        for (unsigned history = 0; history < 6; ++history) {
          for (auto storage : {DENSE, SPARSE}) {
            Grid value =
              R::value({base, {'P', O::fixed_ordinate(), 0}}, coupled, history);
            mpz_class denominator;
            const auto coordinates = R::inverse(
              input.value, input.kind == 'P' ? O::fixed_ordinate() : O::Q(0),
              coupled);
            const auto e = R::numerators(coordinates, denominator);
            const Grid_Generator g =
              input.kind == 'P'   ? grid_point(e, R::coefficient(denominator))
              : input.kind == 'Q' ? parameter(e, R::coefficient(denominator))
                                  : grid_line(e);
            Grid_Generator supplied(g, storage);
            const auto before = V::record(supplied);
            O::Factor expected{};
            bool should_reject = false, rejected = false;
            try {
              expected = O::inserted(base, {input});
            } catch (const std::invalid_argument&) {
              should_reject = true;
            }
            try {
              value.add_grid_generator(supplied);
            } catch (const std::invalid_argument&) {
              rejected = true;
            }
            if (rejected != should_reject || V::record(supplied) != before ||
                (!rejected && !O::observes(value, expected, coupled))) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001273 */
bool
borrowed_generators_survive_receiver_storage_growth() {
  const Variable x(0), y(1);
  for (unsigned kind = 0; kind < 3; ++kind) {
    for (unsigned history = 0; history < 3; ++history) {
      for (auto storage : {DENSE, SPARSE}) {
        for (bool borrowed : {false, true}) {
          for (bool large : {false, true}) {
#if !PPL_GMP_INTEGERS
            if (large) {
              continue;
            }
#endif
            Coefficient divisor = 2;
            if (large) {
              for (unsigned i = 0; i < 129; ++i) {
                divisor *= 2;
              }
            }
            Grid_Generator_System rows(dimension_type(2), storage);
            rows.insert(grid_point(x + 3 * y, divisor));
            if (kind == 1) {
              rows.insert(parameter(2 * x, 3));
            }
            if (kind == 2) {
              rows.insert(grid_line(y));
            }
            Grid value(rows);
            if (history == 1) {
              value.minimized_congruences();
            }
            if (history == 2) {
              value.minimized_grid_generators();
            }
            const Grid expected(value);
            const auto& current = value.grid_generators();
            auto it = current.begin();
            while (it != current.end() && !(kind == 0   ? it->is_point()
                                            : kind == 1 ? it->is_parameter()
                                                        : it->is_line())) {
              ++it;
            }
            if (it == current.end()) {
              return false;
            }
            if (borrowed) {
              value.add_grid_generator(*it);
            } else {
              const Grid_Generator detached(*it);
              value.add_grid_generator(detached);
            }
            if (value != expected || value.space_dimension() != 2 ||
                !value.OK()) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001273 */
bool
dimensions_and_zero_parameters_follow_single_insertion_rules() {
  const Variable x(0), y(1);
  for (auto state : {EMPTY, UNIVERSE}) {
    for (bool zero_parameter : {false, true}) {
      Grid value(0, state);
      const Grid_Generator g = zero_parameter ? parameter() : grid_point();
      bool rejected = false;
      try {
        value.add_grid_generator(g);
      } catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (rejected != (state == EMPTY && zero_parameter) ||
          (!rejected && (value != Grid() || !value.OK()))) {
        return false;
      }
    }
  }
  for (auto state : {EMPTY, UNIVERSE}) {
    for (bool zero_parameter : {false, true}) {
      Grid value(1, state);
      const auto saved = V::record(value);
      const Grid_Generator oversized =
        zero_parameter ? parameter(0 * y) : grid_point(y);
      bool rejected = false;
      try {
        value.add_grid_generator(oversized);
      } catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (!rejected || V::record(value) != saved) {
        return false;
      }
    }
  }
  for (unsigned kind = 0; kind < 3; ++kind) {
    Grid value(3, EMPTY);
    value.add_grid_generator(grid_point(x, 2));
    if (kind == 1) {
      value.add_grid_generator(parameter(3 * x, 2));
    }
    if (kind == 2) {
      value.add_grid_generator(grid_line(x));
    }
    Congruence_System expected;
    expected.set_space_dimension(3);
    if (kind < 2) {
      expected.insert((2 * x %= 1) / (kind == 0 ? 0 : 3));
    }
    expected.insert((y == 0) / 0);
    expected.insert((Variable(2) == 0) / 0);
    if (value != Grid(expected) || value.space_dimension() != 3 ||
        !value.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001273 */
bool
latent_empty_single_insertion_requires_a_point() {
  const Variable x(0), y(1);
  for (bool constant : {false, true}) {
    for (int modulus : {2, 3, 5}) {
      for (unsigned kind = 0; kind < 4; ++kind) {
        Congruence_System rows;
        rows.set_space_dimension(2);
        if (constant) {
          rows.insert((Linear_Expression(0) %= 1) / modulus);
        } else {
          rows.insert((x %= 0) / modulus);
          rows.insert((x %= 1) / modulus);
        }
        Grid value(rows);
        const Grid_Generator supplied = kind == 0   ? grid_point(x + 3 * y, 2)
                                        : kind == 1 ? parameter(x)
                                        : kind == 2 ? grid_line(y)
                                                    : parameter(0 * y);
        const auto saved = V::record(supplied);
        bool rejected = false;
        try {
          value.add_grid_generator(supplied);
        } catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (rejected != (kind != 0) || V::record(supplied) != saved) {
          return false;
        }
        if (!rejected) {
          Congruence_System expected;
          expected.set_space_dimension(2);
          expected.insert((2 * x == 1) / 0);
          expected.insert((2 * y == 3) / 0);
          if (value != Grid(expected) || !value.OK()) {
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
DO_TEST(single_generators_follow_independent_coset_calculations);
DO_TEST(borrowed_generators_survive_receiver_storage_growth);
DO_TEST(dimensions_and_zero_parameters_follow_single_insertion_rules);
DO_TEST(latent_empty_single_insertion_requires_a_point);
END_MAIN

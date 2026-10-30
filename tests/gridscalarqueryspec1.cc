/* Affine scalar-query checks for rational grids.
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
#include "gridscalarqueryoracle.hh"

namespace {

namespace O = Grid_Scalar_Query_Oracle;
namespace V = Grid_Value_Oracle;

/*! @verifies PPL-SPEC-001265
 * @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269
 * @verifies PPL-SPEC-001270 */
bool
literal_affine_images_control_all_scalar_queries() {
  unsigned model_index = 0;
  for (const auto& model : V::models()) {
    for (const auto& a : O::objectives(model.n)) {
      for (int constant : {-7, 0, 5}) {
        for (unsigned history = 0; history < 6; ++history) {
          for (auto storage : {DENSE, SPARSE}) {
            for (unsigned form = 0; form < 7; ++form) {
              auto cgs = V::congruences(model);
              cgs.set_representation(storage);
              auto gs = V::generators(model);
              gs.set_representation(storage);
              const Grid value = history < 3 ? Grid(cgs) : Grid(gs);
              if (history % 3 == 1) {
                value.minimized_congruences();
              }
              if (history % 3 == 2) {
                value.minimized_grid_generators();
              }
              const Linear_Expression expr = V::expression(a) + constant;
              const auto saved = V::record(expr);
              const auto image = O::image(model, a, constant);
              const bool bounded =
                model.empty || (!image.continuous && image.period == 0);
              const bool expected = form < 2 ? bounded
                                    : form < 6
                                      ? !model.empty && bounded
                                      : !model.empty && !image.continuous;
              Coefficient n = 17, d = 19, vn = 23, vd = 29;
              bool attained = false;
              Generator witness = ray(Variable(model.n + 1));
              const auto old_witness = V::record(witness);
              bool result = false;
              switch (form) {
              case 0:
                result = value.bounds_from_above(expr);
                break;
              case 1:
                result = value.bounds_from_below(expr);
                break;
              case 2:
                result = value.maximize(expr, n, d, attained);
                break;
              case 3:
                result = value.minimize(expr, n, d, attained);
                break;
              case 4:
                result = value.maximize(expr, n, d, attained, witness);
                break;
              case 5:
                result = value.minimize(expr, n, d, attained, witness);
                break;
              case 6:
                result = value.frequency(expr, n, d, vn, vd);
                break;
              }
              bool correct = result == expected;
              if (form >= 2 && form < 6 && result) {
                O::Q extremum;
                correct = correct && attained &&
                          O::fraction(n, d, extremum) &&
                          extremum == image.origin;
                if (form >= 4) {
                  correct = correct &&
                            O::witness(model, a, constant, witness, extremum);
                }
              }
              if (form == 6 && result) {
                correct = correct && O::frequency(image, n, d, vn, vd);
              }
              if (!result && form >= 2) {
                correct = correct && n == 17 && d == 19 && vn == 23 &&
                          vd == 29 && !attained &&
                          V::record(witness) == old_witness;
              }
              if (!correct || V::record(expr) != saved ||
                  value.space_dimension() != model.n || value != Grid(cgs) ||
                  !value.OK()) {
                nout << "Scalar model " << model_index << " history "
                     << history << " form " << form << " constant "
                     << constant << '\n';
                return false;
              }
            }
          }
        }
      }
    }
    ++model_index;
  }
  return true;
}

/*! @verifies PPL-SPEC-001265
 * @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269
 * @verifies PPL-SPEC-001270 */
bool
excess_declared_dimension_precedes_all_shortcuts() {
  for (unsigned dimension : {0, 1, 3}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      for (bool constant : {false, true}) {
        for (unsigned form = 0; form < 7; ++form) {
          const Grid value(dimension, kind);
          Linear_Expression expr = constant
                                     ? Linear_Expression(5)
                                     : Linear_Expression(Variable(dimension));
          expr.set_space_dimension(dimension + 1);
          const auto old_expr = V::record(expr);
          Coefficient n = 17, d = 19, vn = 23, vd = 29;
          bool attained = false;
          Generator witness = ray(Variable(dimension + 1));
          const auto old_witness = V::record(witness);
          bool rejected = false;
          try {
            switch (form) {
            case 0:
              value.bounds_from_above(expr);
              break;
            case 1:
              value.bounds_from_below(expr);
              break;
            case 2:
              value.maximize(expr, n, d, attained);
              break;
            case 3:
              value.minimize(expr, n, d, attained);
              break;
            case 4:
              value.maximize(expr, n, d, attained, witness);
              break;
            case 5:
              value.minimize(expr, n, d, attained, witness);
              break;
            case 6:
              value.frequency(expr, n, d, vn, vd);
              break;
            }
          } catch (const std::invalid_argument&) {
            rejected = true;
          }
          if (!rejected || n != 17 || d != 19 || vn != 23 || vd != 29 ||
              attained || V::record(witness) != old_witness ||
              V::record(expr) != old_expr || value != Grid(dimension, kind) ||
              !value.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001270 */
bool
closest_representatives_cover_both_signs_and_half_period_ties() {
  const Variable x(0);
  for (int sign : {-1, 1}) {
    for (int numerator : {1, 2, 3, 5}) {
      for (int denominator : {2, 3, 4}) {
        Grid_Generator_System gs;
        gs.insert(grid_point(sign * numerator * x, denominator));
        gs.insert(parameter(4 * x, denominator));
        const Grid value(gs);
        V::Model model{
          1,
          {},
          {{'P', {sign * numerator}, denominator}, {'Q', {4}, denominator}},
          false,
          false,
          true,
          false};
        for (int constant : {-7, 0, 7}) {
          Coefficient n = 17, d = 19, vn = 23, vd = 29;
          if (!value.frequency(x + constant, n, d, vn, vd) ||
              !O::frequency(O::image(model, {1}, constant), n, d, vn, vd)) {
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
DO_TEST(literal_affine_images_control_all_scalar_queries);
DO_TEST(excess_declared_dimension_precedes_all_shortcuts);
DO_TEST(closest_representatives_cover_both_signs_and_half_period_ties);
END_MAIN

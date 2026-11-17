/* gridrelationsspec1.cc checks for grid comparisons and relations.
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
#include "gridrelationoracle.hh"
#include <type_traits>

namespace {

namespace O = Grid_Relation_Oracle;
namespace V = Grid_Value_Oracle;

/*! @verifies PPL-SPEC-001251
 * @verifies PPL-SPEC-001252
 * @verifies PPL-SPEC-001253
 * @verifies PPL-SPEC-001254
 * @verifies PPL-SPEC-001255 */
bool
independent_cosets_and_coupled_products() {
  static_assert(std::is_same_v<decltype(Grid().hash_code()), int32_t>);
  const auto products = O::products();
  for (bool coupled : {false, true}) {
    for (unsigned history = 0; history < 6; ++history) {
      for (unsigned i = 0; i < products.size(); ++i) {
        for (unsigned j = 0; j < products.size(); ++j) {
          const bool ab = O::contains(products[i], products[j]);
          const bool ba = O::contains(products[j], products[i]);
          const bool disjoint = !O::intersects(products[i], products[j]);
          // Each query starts with its specified cache history.
          for (bool same_history : {false, true}) {
            for (unsigned query = 0; query < 6; ++query) {
              const Grid a = O::value(products[i], coupled, history);
              const Grid b =
                O::value(products[j], coupled,
                         same_history ? history : (history + 2) % 6);
              bool result = false, expected = false;
              switch (query) {
              case 0:
                result = a == b;
                expected = ab && ba;
                break;
              case 1:
                result = a != b;
                expected = !(ab && ba);
                break;
              case 2:
                result = a.contains(b);
                expected = ab;
                break;
              case 3:
                result = a.strictly_contains(b);
                expected = ab && !ba;
                break;
              case 4:
                result = a.is_disjoint_from(b);
                expected = disjoint;
                break;
              case 5:
                result = b.is_disjoint_from(a);
                expected = disjoint;
                break;
              }
              if (result != expected || !a.OK() || !b.OK()) {
                nout << "Product pair " << i << ',' << j << " history "
                     << history << " query " << query << '\n';
                return false;
              }
              const auto hash = a.hash_code();
              if (ab && ba && hash != b.hash_code()) {
                return false;
              }
              a.minimized_congruences();
              a.minimized_grid_generators();
              if (hash != a.hash_code() ||
                  !(a == O::value(products[i], coupled, 0)) ||
                  !(b == O::value(products[j], coupled, 0))) {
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

/*! @verifies PPL-SPEC-001251
 * @verifies PPL-SPEC-001252
 * @verifies PPL-SPEC-001253
 * @verifies PPL-SPEC-001254
 * @verifies PPL-SPEC-001255 */
bool
aliases_zero_dimensions_and_rejections() {
  for (unsigned n : {0, 1, 3}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      const Grid value(n, kind);
      if (!(value == value) || value != value || !value.contains(value) ||
          value.strictly_contains(value) ||
          value.is_disjoint_from(value) != (kind == EMPTY)) {
        return false;
      }
      const Grid other(n + 1, kind);
      if (value == other || !(value != other)) {
        return false;
      }
      for (unsigned query = 0; query < 3; ++query) {
        try {
          if (query == 0) {
            value.contains(other);
          }
          if (query == 1) {
            value.strictly_contains(other);
          }
          if (query == 2) {
            value.is_disjoint_from(other);
          }
          return false;
        } catch (const std::invalid_argument&) {
        }
      }
    }
  }
  return Grid().contains(Grid(0, EMPTY)) &&
         Grid().strictly_contains(Grid(0, EMPTY)) &&
         Grid(0, EMPTY).is_disjoint_from(Grid());
}

/*!
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
inline bool
direction(const V::Model& m, const V::Vector& v, bool line) {
  if (m.empty) {
    return false;
  }
  for (const auto& row : m.rows) {
    V::Q q = V::dot(row.a, v);
    if (line || row.modulus == 0) {
      if (q != 0) {
        return false;
      }
    } else if (!O::integral(q / row.modulus)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001258
 * @verifies PPL-SPEC-001259 */
bool
literal_membership_and_direction_queries() {
  unsigned mi = 0;
  for (const auto& model : V::models()) {
    std::vector<std::vector<int>> vectors{std::vector<int>(model.n, 0),
                                          std::vector<int>(model.n, 1)};
    for (unsigned i = 0; i < model.n; ++i) {
      std::vector<int> v(model.n);
      v[i] = 1;
      vectors.push_back(v);
      v[i] = -2;
      vectors.push_back(v);
    }
    for (const auto& d : model.generators) {
      vectors.push_back(d.a);
    }
    for (const auto& v : vectors) {
      for (int divisor : {1, 2, 3}) {
        for (unsigned query = 0; query < 7; ++query) {
          for (unsigned history = 0; history < 6; ++history) {
            const Grid grid = history < 3 ? Grid(V::congruences(model))
                                          : Grid(V::generators(model));
            if (history == 1 || history == 4) {
              grid.minimized_congruences();
            }
            if (history == 2 || history == 5) {
              grid.minimized_grid_generators();
            }
            V::Vector rational;
            for (int c : v) {
              rational.push_back(V::fraction(c, divisor));
            }
            const auto e = V::expression(v);
            const bool zero = std::all_of(v.begin(), v.end(), [](int c) {
              return c == 0;
            });
            if (zero && (query == 2 || query >= 5)) {
              continue;
            }
            const bool expected =
              query == 0 || query == 3 || query == 4
                ? !model.empty && V::satisfies(model, rational)
                : direction(model, rational, query != 1);
            auto result = Poly_Gen_Relation::nothing();
            switch (query) {
            case 0:
              result = grid.relation_with(grid_point(e, divisor));
              break;
            case 1:
              result = grid.relation_with(parameter(e, divisor));
              break;
            case 2:
              result = grid.relation_with(grid_line(e));
              break;
            case 3:
              result = grid.relation_with(point(e, divisor));
              break;
            case 4:
              result = grid.relation_with(closure_point(e, divisor));
              break;
            case 5:
              result = grid.relation_with(line(e));
              break;
            case 6:
              result = grid.relation_with(ray(e));
              break;
            }
            if (result != (expected ? Poly_Gen_Relation::subsumes()
                                    : Poly_Gen_Relation::nothing()) ||
                !grid.OK() || grid.is_empty() != model.empty ||
                grid != Grid(V::congruences(model))) {
              nout << "Direction model " << mi << " query " << query
                   << " history " << history << '\n';
              return false;
            }
          }
        }
      }
    }
    ++mi;
  }
  return true;
}

/*! @verifies PPL-SPEC-001258
 * @verifies PPL-SPEC-001259 */
bool
inconsistent_rows_do_not_subsume_free_directions() {
  const Variable x(0), y(1);
  for (unsigned kind = 0; kind < 4; ++kind) {
    for (unsigned query = 0; query < 6; ++query) {
      Congruence_System rows;
      rows.set_space_dimension(2);
      if (kind < 2) {
        rows.insert((Linear_Expression(0) %= 1) / (kind == 0 ? 0 : 2));
      } else {
        rows.insert((x %= 0) / (kind == 2 ? 0 : 2));
        rows.insert((x %= 1) / (kind == 2 ? 0 : 2));
      }
      const Grid grid(rows);
      auto result = Poly_Gen_Relation::nothing();
      switch (query) {
      case 0:
        result = grid.relation_with(grid_line(y));
        break;
      case 1:
        result = grid.relation_with(parameter(y, 3));
        break;
      case 2:
        result = grid.relation_with(parameter(0 * y));
        break;
      case 3:
        result = grid.relation_with(line(y));
        break;
      case 4:
        result = grid.relation_with(ray(y));
        break;
      case 5:
        result = grid.relation_with(ray(-y));
        break;
      }
      if (result != Poly_Gen_Relation::nothing() || !grid.is_empty() ||
          !grid.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001256
 * @verifies PPL-SPEC-001257 */
bool
zero_dimensional_constant_relations() {
  const auto included = Poly_Con_Relation::is_included();
  const auto disjoint = Poly_Con_Relation::is_disjoint();
  const auto saturates = Poly_Con_Relation::saturates();
  const Grid universe, empty(0, EMPTY);
  for (int modulus : {0, 2, 3}) {
    for (int rhs : {0, 1, 3}) {
      const Congruence cg = (Linear_Expression(0) %= rhs) / modulus;
      const bool true_constant = modulus == 0 ? rhs == 0 : rhs % modulus == 0;
      if (universe.relation_with(cg) !=
            (true_constant ? included && saturates : disjoint) ||
          empty.relation_with(cg) != (included && disjoint && saturates)) {
        return false;
      }
    }
  }
  return universe.relation_with(Linear_Expression(0) > 0) ==
           (disjoint && saturates) &&
         universe.relation_with(Linear_Expression(0) >= 0) ==
           (included && saturates) &&
         universe.relation_with(Linear_Expression(1) > 0) == included &&
         universe.relation_with(Linear_Expression(-1) >= 0) == disjoint;
}

/*! @verifies PPL-SPEC-001256
 * @verifies PPL-SPEC-001257
 * @verifies PPL-SPEC-001258
 * @verifies PPL-SPEC-001259 */
bool
relation_dimensions_precede_empty_shortcuts() {
  for (unsigned n : {0, 2}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      const Grid grid(n, kind);
      const Variable outside(n);
      for (unsigned query = 0; query < 8; ++query) {
        try {
          if (query == 0) {
            grid.relation_with((outside %= 0) / 2);
          }
          if (query == 1) {
            grid.relation_with(outside > 0);
          }
          if (query == 2) {
            grid.relation_with(grid_point(outside));
          }
          if (query == 3) {
            grid.relation_with(parameter(outside));
          }
          if (query == 4) {
            grid.relation_with(grid_line(outside));
          }
          if (query == 5) {
            grid.relation_with(point(outside));
          }
          if (query == 6) {
            grid.relation_with(closure_point(outside));
          }
          if (query == 7) {
            grid.relation_with(ray(outside));
          }
          return false;
        } catch (const std::invalid_argument&) {
        }
        if (grid.is_empty() != (kind == EMPTY) ||
            grid.space_dimension() != n) {
          return false;
        }
      }
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(independent_cosets_and_coupled_products);
DO_TEST(aliases_zero_dimensions_and_rejections);
DO_TEST(literal_membership_and_direction_queries);
DO_TEST(inconsistent_rows_do_not_subsume_free_directions);
DO_TEST(zero_dimensional_constant_relations);
DO_TEST(relation_dimensions_precede_empty_shortcuts);
END_MAIN

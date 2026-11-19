/* Bounded-difference operations with independent set models.
   Copyright (C) 2001-2010 Roberto Bagnara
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
#include "bdshapeoperationoracle.hh"
#include <cstdint>

namespace {

namespace O = BD_Shape_Operation_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Hull;
using C::Linear;
/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001094
  @verifies PPL-SPEC-001095
*/
using B = BD_Shape<mpq_class>;

/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001094
  @verifies PPL-SPEC-001095
  @verifies PPL-SPEC-001097
*/
template <typename X>
std::string
record(const X& value) {
  std::ostringstream stream;
  value.ascii_dump(stream);
  return stream.str();
}

/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001094
  @verifies PPL-SPEC-001095
  @verifies PPL-SPEC-001096
  @verifies PPL-SPEC-001097
  @verifies PPL-SPEC-001098
  @verifies PPL-SPEC-001100
  @verifies PPL-SPEC-001101
*/
std::vector<std::vector<Linear>>
entries(unsigned n) {
  std::vector<std::vector<Linear>> result{{}, {{std::vector<int>(n), -1, 1}}};
  if (!n) {
    return result;
  }
  std::vector<int> x(n);
  x[0] = 1;
  auto negative = x;
  negative[0] = -1;
  result.push_back({{x, 2, 1}, {negative, 3, 1}});
  result.push_back({{x, 0, 0}});
  auto scaled = x;
  scaled[0] = 3;
  result.push_back({{scaled, -1, 0}});
  if (n > 1) {
    std::vector<int> y(n);
    y[1] = 1;
    auto neg_y = y;
    neg_y[1] = -1;
    auto difference = x;
    difference[1] = -1;
    result.push_back({{difference, -1, 0}, {y, 1, 1}, {neg_y, 2, 1}});
    result.push_back({{difference, 2, 1}, {y, 0, 1}, {negative, 2, 1}});
    result.push_back({{x, 0, 1}, {negative, 2, 1}, {y, 0, 0}});
  }
  if (n > 2) {
    std::vector<int> xy(n), yz(n), z(n);
    xy[0] = 1;
    xy[1] = -1;
    yz[1] = 1;
    yz[2] = -1;
    z[2] = -1;
    result.push_back({{xy, -1, 0}, {yz, -2, 0}, {x, 0, 1}, {z, 2, 1}});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
*/
std::vector<Linear>
descriptors(unsigned n) {
  std::vector<Linear> result;
  for (int b : {-1, 0, 1}) {
    for (unsigned relation : {0U, 1U, 2U}) {
      result.push_back({std::vector<int>(n), b, relation});
    }
  }
  for (auto normal : C::normals(n)) {
    for (int scale : {-2, 3}) {
      for (int b : {-1, 2}) {
        for (unsigned relation : {0U, 1U, 2U}) {
          auto a = normal;
          for (int& coefficient : a) {
            coefficient *= scale;
          }
          result.push_back({a, b, relation});
        }
      }
    }
  }
  if (n > 1) {
    std::vector<int> a(n);
    a[0] = a[1] = 1;
    for (unsigned relation : {0U, 1U, 2U}) {
      result.push_back({a, 1, relation});
    }
    a[1] = -2;
    result.push_back({a, -1, 0});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001092
*/
template <typename T, bool refine>
bool
constraint_descriptors() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& raw : entries(n)) {
      const Hull entry = O::conjunction<T>(n, raw);
      if (!C::constraint_coefficients_fit(entry)) {
        continue;
      }
      for (const auto& descriptor : descriptors(n)) {
        bool rejected = false;
        Hull expected = entry;
        try {
          expected = O::conjoin<T>(entry, descriptor, refine, refine);
        } catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (!C::constraint_coefficients_fit(expected)) {
          continue;
        }
        const Constraint source =
                           Box_Refinement_Oracle::constraint(descriptor),
                         saved(source);
        BD_Shape<T> result(V::constraints(n, raw));
        bool thrown = false;
        try {
          if constexpr (refine) {
            result.refine_with_constraint(source);
          } else {
            result.add_constraint(source);
          }
        } catch (const std::invalid_argument&) {
          thrown = true;
        }
        if (thrown != rejected || source != saved ||
            !C::matches(result, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001091
  @verifies PPL-SPEC-001093
*/
template <typename T, bool refine>
bool
congruence_descriptors() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& raw : entries(n)) {
      const Hull entry = O::conjunction<T>(n, raw);
      if (!C::constraint_coefficients_fit(entry)) {
        continue;
      }
      for (Linear descriptor : descriptors(n)) {
        for (unsigned modulus : {0U, 2U, 3U}) {
          if (descriptor.relation != 0) {
            continue;
          }
          bool rejected = false;
          Hull expected = entry;
          const bool constant =
            std::all_of(descriptor.a.begin(), descriptor.a.end(), [](int a) {
              return a == 0;
            });
          if (modulus != 0) {
            if (constant) {
              if (descriptor.b % int(modulus) != 0) {
                expected = {n, true, {}};
              }
            } else if (!refine) {
              rejected = true;
            }
          } else {
            try {
              expected = O::conjoin<T>(entry, descriptor, refine, false);
            } catch (const std::invalid_argument&) {
              rejected = true;
            }
          }
          if (!C::constraint_coefficients_fit(expected)) {
            continue;
          }
          const Congruence source = Box_Refinement_Oracle::congruence(
                             descriptor, modulus),
                           saved(source);
          BD_Shape<T> result(V::constraints(n, raw));
          bool thrown = false;
          try {
            if constexpr (refine) {
              result.refine_with_congruence(source);
            } else {
              result.add_congruence(source);
            }
          } catch (const std::invalid_argument&) {
            thrown = true;
          }
          if (thrown != rejected || source != saved ||
              !C::matches(result, expected)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001090 Checks exact raw descriptor admission and
 * normalized conjunction. */
bool
constraint_addition() {
  return constraint_descriptors<mpq_class, false>();
}

/*! @verifies PPL-SPEC-001091 Checks supported equalities and constant modular
 * predicates. */
bool
congruence_addition() {
  return congruence_descriptors<mpq_class, false>();
}

/*! @verifies PPL-SPEC-001092 Checks strict relaxation, ignored forms and
 * exact constant semantics. */
bool
constraint_refinement() {
  return constraint_descriptors<mpq_class, true>();
}

/*! @verifies PPL-SPEC-001093 Checks convex equality refinement and
 * proper-congruence omission. */
bool
congruence_refinement() {
  return congruence_descriptors<mpq_class, true>();
}

/*! @verifies PPL-SPEC-001090
    @verifies PPL-SPEC-001091
    @verifies PPL-SPEC-001092
    @verifies PPL-SPEC-001093 Checks system conjunction, recycling ownership,
   and explicit rejection states. */
bool
descriptor_systems_and_validation() {
  const Variable x(0), y(1), z(2);
  const std::vector<Linear> raw{
    {{1, 0}, 2, 1}, {{-1, 0}, 3, 1}, {{1, -1}, -1, 0}};
  const Hull expected = O::conjunction<mpq_class>(2, raw);
  const Constraint_System cs = V::constraints(2, raw);
  const auto cs_saved = record(cs);
  const B copied = [&] {
    B result(2);
    result.add_constraints(cs);
    return result;
  }();
  const B recycled = [&] {
    Constraint_System source(cs);
    B result(2);
    result.add_recycled_constraints(source);
    return result;
  }();
  B refined(2);
  refined.refine_with_constraints(cs);
  if (!C::matches(copied, expected) || !C::matches(recycled, expected) ||
      !C::matches(refined, expected) || record(cs) != cs_saved) {
    return false;
  }
  Congruence_System cgs(2);
  cgs.insert((x - y %= 1) / 0);
  cgs.insert((x %= 2) / 0);
  const auto cgs_saved = record(cgs);
  const Hull equalities =
    O::conjunction<mpq_class>(2, {{{1, -1}, -1, 0}, {{1, 0}, -2, 0}});
  const B cg_copy = [&] {
    B result(2);
    result.add_congruences(cgs);
    return result;
  }();
  const B cg_recycle = [&] {
    Congruence_System source(cgs);
    B result(2);
    result.add_recycled_congruences(source);
    return result;
  }();
  B cg_refined(2);
  cg_refined.refine_with_congruences(cgs);
  if (!C::matches(cg_copy, equalities) ||
      !C::matches(cg_recycle, equalities) ||
      !C::matches(cg_refined, equalities) || record(cgs) != cgs_saved) {
    return false;
  }
  Constraint_System approximate;
  approximate.insert(x > 0);
  approximate.insert(x + y <= 1);
  approximate.insert(x <= 2);
  B approximate_result(2);
  approximate_result.refine_with_constraints(approximate);
  if (!C::matches(
        approximate_result,
        O::conjunction<mpq_class>(2, {{{1, 0}, 0, 1}, {{-1, 0}, 2, 1}}))) {
    return false;
  }
  Congruence_System periodic(2);
  periodic.insert((x %= 0) / 2);
  periodic.insert((x + y %= 0) / 0);
  periodic.insert((y %= 1) / 0);
  B periodic_result(2);
  periodic_result.refine_with_congruences(periodic);
  if (!C::matches(periodic_result,
                  O::conjunction<mpq_class>(2, {{{0, 1}, -1, 0}}))) {
    return false;
  }
  for (bool empty : {false, true}) {
    for (unsigned operation = 0; operation < 8; ++operation) {
      B value(2, empty ? EMPTY : UNIVERSE);
      const Hull before{2, empty, {}};
      Constraint_System large_cs;
      large_cs.set_space_dimension(3);
      Congruence_System large_cgs(3);
      bool thrown = false;
      try {
        switch (operation) {
        case 0:
          value.add_constraint(z >= 0);
          break;
        case 1:
          value.add_constraints(large_cs);
          break;
        case 2:
          value.add_recycled_constraints(large_cs);
          break;
        case 3:
          value.add_congruence((z %= 0) / 0);
          break;
        case 4:
          value.add_congruences(large_cgs);
          break;
        case 5:
          value.add_recycled_congruences(large_cgs);
          break;
        case 6:
          value.refine_with_constraints(large_cs);
          break;
        default:
          value.refine_with_congruences(large_cgs);
          break;
        }
      } catch (const std::invalid_argument&) {
        thrown = true;
      }
      if (!thrown || !C::matches(value, before)) {
        return false;
      }
    }
  }
  Constraint_System late;
  late.insert(x >= 1);
  late.insert(x + y <= 2);
  B target(2);
  bool thrown = false;
  try {
    target.add_constraints(late);
  } catch (const std::invalid_argument&) {
    thrown = true;
  }
  if (!thrown || !target.OK()) {
    return false;
  }
  target.add_constraint(y >= 0);
  return target.OK();
}

/*! @verifies PPL-SPEC-001094
    @verifies PPL-SPEC-001095 Checks retained transitive consequences using
   independent elimination. */
bool
coordinate_forgetting() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& rows : entries(n)) {
      const Hull entry = O::conjunction<mpq_class>(n, rows);
      for (unsigned mask = 0; mask < (1U << n); ++mask) {
        Variables_Set selected;
        std::vector<unsigned> coordinates;
        for (unsigned i = 0; i < n; ++i) {
          if (mask & (1U << i)) {
            selected.insert(Variable(i));
            selected.insert(Variable(i));
            coordinates.push_back(i);
          }
        }
        const auto saved = record(selected);
        B actual(V::constraints(n, rows));
        actual.unconstrain(selected);
        if (!C::matches(actual, O::forget(entry, coordinates)) ||
            record(selected) != saved) {
          return false;
        }
        if (coordinates.size() == 1) {
          B single(V::constraints(n, rows));
          single.unconstrain(Variable(coordinates[0]));
          if (!C::matches(single, O::forget(entry, coordinates))) {
            return false;
          }
        }
      }
      for (bool set : {false, true}) {
        B actual(V::constraints(n, rows));
        bool thrown = false;
        try {
          if (set) {
            Variables_Set bad{Variable(n)};
            actual.unconstrain(bad);
          } else {
            actual.unconstrain(Variable(n));
          }
        } catch (const std::invalid_argument&) {
          thrown = true;
        }
        if (!thrown || !C::matches(actual, entry)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001096
*/
template <typename T>
bool
intersections() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& left : entries(n)) {
      for (const auto& right : entries(n)) {
        const Hull x = O::conjunction<T>(n, left),
                   y = O::conjunction<T>(n, right),
                   expected = O::intersection(x, y);
        if (!C::constraint_coefficients_fit(x) ||
            !C::constraint_coefficients_fit(y) ||
            !C::constraint_coefficients_fit(expected)) {
          continue;
        }
        BD_Shape<T> actual(V::constraints(n, left)),
          source(V::constraints(n, right));
        actual.intersection_assign(source);
        if (!C::matches(actual, expected) || !C::matches(source, y)) {
          return false;
        }
        source = BD_Shape<T>(n, EMPTY);
        if (!C::matches(actual, expected)) {
          return false;
        }
        BD_Shape<T> alias(V::constraints(n, left));
        alias.intersection_assign(alias);
        if (!C::matches(alias, x)) {
          return false;
        }
      }
    }
  }
  const std::vector<Linear> a{{{-1, 0, 0}, 0, 1}, {{0, 1, -1}, 0, 1}};
  const std::vector<Linear> b{{{0, 0, 1}, 0, 1}, {{1, -1, 0}, -1, 1}};
  const Hull expected =
    O::intersection(O::conjunction<T>(3, a), O::conjunction<T>(3, b));
  BD_Shape<T> actual(V::constraints(3, a));
  actual.intersection_assign(BD_Shape<T>(V::constraints(3, b)));
  return expected.empty && C::matches(actual, expected);
}

/*!
  @verifies PPL-SPEC-001097
*/
template <typename T>
bool
upper_bounds() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& left : entries(n)) {
      for (const auto& right : entries(n)) {
        const Hull x = O::conjunction<T>(n, left),
                   y = O::conjunction<T>(n, right),
                   expected = O::upper_bound(x, y);
        if (!C::constraint_coefficients_fit(x) ||
            !C::constraint_coefficients_fit(y) ||
            !C::constraint_coefficients_fit(expected)) {
          continue;
        }
        BD_Shape<T> actual(V::constraints(n, left));
        const BD_Shape<T> source(V::constraints(n, right));
        actual.upper_bound_assign(source);
        if (!C::matches(source, y)) {
          return false;
        }
        if constexpr (std::numeric_limits<T>::is_exact) {
          if (!C::matches(actual, expected)) {
            return false;
          }
        } else if (!C::encloses(actual, expected)) {
          return false;
        }
        BD_Shape<T> alias(V::constraints(n, left));
        alias.upper_bound_assign(alias);
        if (!C::matches(alias, x)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001098
*/
template <typename T>
bool
real_exact_unions() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& left : entries(n)) {
      for (const auto& right : entries(n)) {
        const Hull x = O::conjunction<T>(n, left),
                   y = O::conjunction<T>(n, right),
                   hull = O::upper_bound(x, y);
        if (!C::constraint_coefficients_fit(x) ||
            !C::constraint_coefficients_fit(y) ||
            !C::constraint_coefficients_fit(hull)) {
          continue;
        }
        const bool expected = O::union_exact(x, y);
        BD_Shape<T> actual(V::constraints(n, left));
        const BD_Shape<T> source(V::constraints(n, right));
        const bool exact = actual.upper_bound_assign_if_exact(source);
        if (exact && !expected) {
          return false;
        }
        if constexpr (std::numeric_limits<T>::is_exact &&
                      !std::numeric_limits<T>::is_bounded) {
          if (exact != expected) {
            return false;
          }
        }
        if (!C::matches(actual, exact ? hull : x) || !C::matches(source, y)) {
          return false;
        }
        BD_Shape<T> alias(V::constraints(n, left));
        if (!alias.upper_bound_assign_if_exact(alias) ||
            !C::matches(alias, x)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001099
*/
std::vector<std::vector<Linear>>
bounded_integral_cases(unsigned n) {
  if (!n) {
    return {{}, {{{}, -1, 1}}};
  }
  std::vector<std::vector<Linear>> result{{{std::vector<int>(n), -1, 1}}};
  for (int coordinate : {0, 1, 2}) {
    std::vector<Linear> point;
    for (unsigned i = 0; i < n; ++i) {
      std::vector<int> a(n);
      a[i] = 1;
      point.push_back({a, -coordinate, 0});
    }
    result.push_back(point);
  }
  for (int shift : {-1, 0, 1}) {
    std::vector<Linear> box;
    for (unsigned i = 0; i < n; ++i) {
      std::vector<int> upper(n), lower(n);
      upper[i] = -1;
      lower[i] = 1;
      box.push_back({lower, -shift, 1});
      box.push_back({upper, shift + 2, 1});
    }
    result.push_back(box);
  }
  if (n == 2) {
    result.push_back({{{1, 0}, 0, 1},
                      {{-1, 0}, 3, 1},
                      {{0, 1}, 0, 1},
                      {{0, -1}, 2, 1},
                      {{-1, 1}, 2, 1}});
    result.push_back(
      {{{1, 0}, -3, 1}, {{-1, 0}, 6, 1}, {{0, 1}, 0, 1}, {{0, -1}, 2, 1}});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001099
*/
template <typename T>
bool
integer_exact_unions() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& left : bounded_integral_cases(n)) {
      for (const auto& right : bounded_integral_cases(n)) {
        const Hull x = O::conjunction<T>(n, left),
                   y = O::conjunction<T>(n, right),
                   hull = O::upper_bound(x, y);
        const bool expected = O::integer_union_exact(x, y);
        BD_Shape<T> actual(V::constraints(n, left));
        const BD_Shape<T> source(V::constraints(n, right));
        const bool exact = actual.integer_upper_bound_assign_if_exact(source);
        if (exact && !expected) {
          return false;
        }
        if constexpr (!std::numeric_limits<T>::is_bounded) {
          if (exact != expected) {
            return false;
          }
        }
        if (!C::matches(actual, exact ? hull : x) || !C::matches(source, y)) {
          return false;
        }
        BD_Shape<T> alias(V::constraints(n, left));
        if (!alias.integer_upper_bound_assign_if_exact(alias) ||
            !C::matches(alias, x)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001100
*/
template <typename T>
bool
differences() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& left : entries(n)) {
      for (const auto& right : entries(n)) {
        const Hull x = O::conjunction<T>(n, left),
                   y = O::conjunction<T>(n, right);
        const Hull expected = C::converted<T>(O::difference(x, y));
        if (!C::constraint_coefficients_fit(x) ||
            !C::constraint_coefficients_fit(y) ||
            !C::constraint_coefficients_fit(expected)) {
          continue;
        }
        BD_Shape<T> actual(V::constraints(n, left));
        const BD_Shape<T> source(V::constraints(n, right));
        actual.difference_assign(source);
        if (!C::matches(actual, expected) || !C::matches(source, y)) {
          return false;
        }
        BD_Shape<T> alias(V::constraints(n, left));
        alias.difference_assign(alias);
        if (!C::matches(alias, {n, true, {}})) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001101
*/
template <typename T>
bool
context_simplifications() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& left : entries(n)) {
      for (const auto& right : entries(n)) {
        const Hull x = O::conjunction<T>(n, left),
                   y = O::conjunction<T>(n, right),
                   meet = O::intersection(x, y);
        if (!C::constraint_coefficients_fit(x) ||
            !C::constraint_coefficients_fit(y)) {
          continue;
        }
        BD_Shape<T> actual(V::constraints(n, left));
        const BD_Shape<T> source(V::constraints(n, right));
        const bool possible = actual.simplify_using_context_assign(source);
        if (!actual.OK() || !C::matches(source, y) ||
            (!possible && !meet.empty)) {
          return false;
        }
        const Hull result =
          C::projected_hull(n, C::observe(actual.constraints()));
        if (!C::subset(n, C::denotation(x), C::denotation(result)) ||
            !O::equivalent(O::intersection(result, y), meet) ||
            O::minimum_constraint_count(result) >
              O::minimum_constraint_count(x)) {
          return false;
        }
        BD_Shape<T> alias(V::constraints(n, left));
        const bool alias_possible =
          alias.simplify_using_context_assign(alias);
        const Hull alias_result =
          C::projected_hull(n, C::observe(alias.constraints()));
        if (!alias.OK() || (!alias_possible && !x.empty) ||
            !O::equivalent(O::intersection(alias_result, x), x) ||
            !C::subset(n, C::denotation(x), C::denotation(alias_result)) ||
            O::minimum_constraint_count(alias_result) >
              O::minimum_constraint_count(x)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001096 Checks exact conjunction of raw operand
 * halfspaces. */
bool
shape_intersection() {
  return intersections<mpq_class>();
}

/*! @verifies PPL-SPEC-001097 Checks every exact primitive support maximum. */
bool
shape_upper_bound() {
  return upper_bounds<mpq_class>();
}

/*! @verifies PPL-SPEC-001098 Checks complete real-union decisions using
 * paired strict-complement feasibility. */
bool
shape_real_exact_union() {
  return real_exact_unions<mpq_class>();
}

/*! @verifies PPL-SPEC-001099 Checks every candidate integer valuation in
 * complete finite ranges. */
bool
shape_integer_exact_union() {
  return integer_exact_unions<mpz_class>();
}

/*! @verifies PPL-SPEC-001100 Checks least closed hulls of strict exclusion
 * alternatives. */
bool
shape_difference() {
  return differences<mpq_class>();
}

/*! @verifies PPL-SPEC-001101 Checks enlargement, contextual equality and
 * independent equation/facet counts. */
bool
shape_context_simplification() {
  return context_simplifications<mpq_class>();
}

/*! @verifies PPL-SPEC-001096
    @verifies PPL-SPEC-001097
    @verifies PPL-SPEC-001098
    @verifies PPL-SPEC-001099
    @verifies PPL-SPEC-001100
    @verifies PPL-SPEC-001101 Checks incompatible dimensions before modifying
   either operand. */
bool
binary_dimension_validation() {
  for (unsigned n : {0U, 1U, 2U}) {
    for (bool empty : {false, true}) {
      for (unsigned operation = 0; operation < 6; ++operation) {
        BD_Shape<mpz_class> actual(n, empty ? EMPTY : UNIVERSE);
        const BD_Shape<mpz_class> donor(n + 1);
        bool thrown = false;
        try {
          switch (operation) {
          case 0:
            actual.intersection_assign(donor);
            break;
          case 1:
            actual.upper_bound_assign(donor);
            break;
          case 2:
            (void)actual.upper_bound_assign_if_exact(donor);
            break;
          case 3:
            (void)actual.integer_upper_bound_assign_if_exact(donor);
            break;
          case 4:
            actual.difference_assign(donor);
            break;
          default:
            (void)actual.simplify_using_context_assign(donor);
            break;
          }
        } catch (const std::invalid_argument&) {
          thrown = true;
        }
        if (!thrown || !C::matches(actual, {n, empty, {}}) ||
            !C::matches(donor, {n + 1, false, {}})) {
          return false;
        }
      }
    }
  }
  return true;
}

// Literal controls distinguish real unions, integer unions and closures of
// strict pieces independently of any library operation result.
/*!
  \brief Check mathematical oracle controls.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001098
  @verifies PPL-SPEC-001099
  @verifies PPL-SPEC-001100
  @verifies PPL-SPEC-001101
*/
bool
mathematical_oracle_controls() {
  const Hull zero = O::conjunction<mpz_class>(1, {{{1}, 0, 0}});
  const Hull one = O::conjunction<mpz_class>(1, {{{1}, -1, 0}});
  const Hull two = O::conjunction<mpz_class>(1, {{{1}, -2, 0}});
  if (O::union_exact(zero, one) || !O::integer_union_exact(zero, one) ||
      O::integer_union_exact(zero, two)) {
    return false;
  }
  const Hull interval =
    O::conjunction<mpq_class>(1, {{{1}, 0, 1}, {{-1}, 2, 1}});
  const Hull left = O::conjunction<mpq_class>(1, {{{1}, 0, 1}, {{-1}, 1, 1}});
  const Hull right =
    O::conjunction<mpq_class>(1, {{{1}, -1, 1}, {{-1}, 2, 1}});
  if (!O::equivalent(O::difference(interval, left), right) ||
      !O::difference(interval, interval).empty) {
    return false;
  }
  const Hull square = O::conjunction<mpq_class>(
    2, {{{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}});
  const Hull diagonal = O::conjunction<mpq_class>(2, {{{1, -1}, 0, 0}});
  return O::minimum_constraint_count(square) == 4 &&
         O::minimum_constraint_count(diagonal) == 1 &&
         O::minimum_constraint_count(O::conjunction<mpq_class>(
           2, {{{1, 0}, 0, 0}, {{0, 1}, 0, 0}})) == 2 &&
         O::minimum_constraint_count({2, true, {}}) == 1 &&
         O::minimum_constraint_count({2, false, {}}) == 0;
}

/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001094
  @verifies PPL-SPEC-001095
  @verifies PPL-SPEC-001096
  @verifies PPL-SPEC-001097
  @verifies PPL-SPEC-001098
  @verifies PPL-SPEC-001099
  @verifies PPL-SPEC-001100
  @verifies PPL-SPEC-001101
*/
template <typename T>
bool
normalized_profile() {
  const std::vector<Linear> base{
    {{1, 0}, 2, 1}, {{-1, 0}, 3, 1}, {{0, 1}, 1, 1}, {{0, -1}, 2, 1}};
  const Hull entry = O::conjunction<T>(2, base);
  for (const auto& a : std::vector<std::vector<int>>{
         {3, 0}, {-3, 0}, {2, -2}, {-2, 2}, {0, 2}}) {
    for (int b : {-1, 1, 2}) {
      for (unsigned relation : {0U, 1U, 2U}) {
        for (bool refine : {false, true}) {
          const Linear raw{a, b, relation};
          Hull expected = entry;
          bool rejected = false;
          try {
            expected = O::conjoin<T>(entry, raw, refine, refine);
          } catch (const std::invalid_argument&) {
            rejected = true;
          }
          if (!C::constraint_coefficients_fit(expected)) {
            continue;
          }
          const Constraint input = Box_Refinement_Oracle::constraint(raw),
                           saved(input);
          BD_Shape<T> actual(V::constraints(2, base));
          bool thrown = false;
          try {
            if (refine) {
              actual.refine_with_constraint(input);
            } else {
              actual.add_constraint(input);
            }
          } catch (const std::invalid_argument&) {
            thrown = true;
          }
          if (thrown != rejected || !C::matches(actual, expected) ||
              input != saved) {
            return false;
          }
          if (relation == 0) {
            BD_Shape<T> cg_actual(V::constraints(2, base));
            const Congruence cg = Box_Refinement_Oracle::congruence(raw, 0);
            if (refine) {
              cg_actual.refine_with_congruence(cg);
            } else {
              cg_actual.add_congruence(cg);
            }
            if (!C::matches(cg_actual, expected)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001094
  @verifies PPL-SPEC-001095
  @verifies PPL-SPEC-001096
  @verifies PPL-SPEC-001097
  @verifies PPL-SPEC-001098
  @verifies PPL-SPEC-001099
  @verifies PPL-SPEC-001100
  @verifies PPL-SPEC-001101
*/
std::vector<std::pair<std::vector<Linear>, std::vector<Linear>>>
numerical_pairs() {
  return {
    {{{{1, 0}, 0, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 0, 1}, {{0, -1}, 2, 1}},
     {{{1, 0}, -1, 1}, {{-1, 0}, 3, 1}, {{0, 1}, 0, 1}, {{0, -1}, 2, 1}}},
    {{{{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{1, -1}, 0, 0}},
     {{{1, 0}, -1, 1}, {{-1, 0}, 2, 1}, {{1, -1}, 0, 0}}},
    {{{{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}},
     {{{1, 0}, -2, 1}, {{-1, 0}, 3, 1}, {{0, 1}, -2, 1}, {{0, -1}, 3, 1}}},
    {{{{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{2, -2}, -1, 0}},
     {{{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{2, -2}, 1, 0}}}};
}

/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001094
  @verifies PPL-SPEC-001095
  @verifies PPL-SPEC-001096
  @verifies PPL-SPEC-001097
  @verifies PPL-SPEC-001098
  @verifies PPL-SPEC-001099
  @verifies PPL-SPEC-001100
  @verifies PPL-SPEC-001101
*/
template <typename T>
bool
numerical_binary_profile() {
  for (const auto& pair : numerical_pairs()) {
    const Hull x = O::conjunction<T>(2, pair.first),
               y = O::conjunction<T>(2, pair.second);
    const Hull joined = O::upper_bound(x, y), meet = O::intersection(x, y);
    const BD_Shape<T> donor(V::constraints(2, pair.second));
    for (unsigned operation = 0; operation < 5; ++operation) {
      BD_Shape<T> actual(V::constraints(2, pair.first));
      if (operation == 0) {
        actual.intersection_assign(donor);
        if (!C::matches(actual, meet)) {
          return false;
        }
      } else if (operation == 1) {
        actual.upper_bound_assign(donor);
        if constexpr (std::numeric_limits<T>::is_exact) {
          if (!C::matches(actual, joined)) {
            return false;
          }
        } else if (!C::encloses(actual, joined)) {
          return false;
        }
      } else if (operation == 2) {
        const bool exact = actual.upper_bound_assign_if_exact(donor),
                   expected = O::union_exact(x, y);
        if (exact && !expected) {
          return false;
        }
        if constexpr (std::numeric_limits<T>::is_exact &&
                      !std::numeric_limits<T>::is_bounded) {
          if (exact != expected) {
            return false;
          }
        }
        if (!C::matches(actual, exact ? joined : x)) {
          return false;
        }
      } else if (operation == 3) {
        actual.difference_assign(donor);
        if (!C::matches(actual, C::converted<T>(O::difference(x, y)))) {
          return false;
        }
      } else {
        const bool possible = actual.simplify_using_context_assign(donor);
        const Hull result =
          C::projected_hull(2, C::observe(actual.constraints()));
        if ((!possible && !meet.empty) ||
            !O::equivalent(O::intersection(result, y), meet) ||
            !C::subset(2, C::denotation(x), C::denotation(result)) ||
            O::minimum_constraint_count(result) >
              O::minimum_constraint_count(x)) {
          return false;
        }
      }
      if (!actual.OK() || !C::matches(donor, y)) {
        return false;
      }
    }
    if constexpr (std::numeric_limits<T>::is_integer) {
      BD_Shape<T> actual(V::constraints(2, pair.first));
      const bool exact = actual.integer_upper_bound_assign_if_exact(donor),
                 expected = O::integer_union_exact(x, y);
      if (exact && !expected) {
        return false;
      }
      if constexpr (!std::numeric_limits<T>::is_bounded) {
        if (exact != expected) {
          return false;
        }
      }
      if (!C::matches(actual, exact ? joined : x)) {
        return false;
      }
    }
  }
  {
    const std::vector<Linear> rows{
      {{1, 0}, 2, 1}, {{-1, 0}, 3, 1}, {{0, 1}, 1, 1}, {{0, -1}, 2, 1}};
    const Hull entry = O::conjunction<T>(2, rows), universe{2, false, {}};
    BD_Shape<T> actual(V::constraints(2, rows));
    const BD_Shape<T> context(2);
    const bool possible = actual.simplify_using_context_assign(context);
    const Hull result =
      C::projected_hull(2, C::observe(actual.constraints()));
    if ((!possible && !entry.empty) || !actual.OK() ||
        !O::equivalent(O::intersection(result, universe), entry) ||
        !C::subset(2, C::denotation(entry), C::denotation(result)) ||
        O::minimum_constraint_count(result) >
          O::minimum_constraint_count(entry) ||
        !C::matches(context, universe)) {
      return false;
    }
  }
  const std::vector<Linear> raw{{{2, -2, 0}, -1, 0},
                                {{0, 1, -1}, -1, 0},
                                {{0, 0, 1}, 1, 1},
                                {{0, 0, -1}, 2, 1}};
  const Hull entry = O::conjunction<T>(3, raw),
             expected = O::forget(entry, {1});
  BD_Shape<T> scalar(V::constraints(3, raw)), set(V::constraints(3, raw));
  scalar.unconstrain(Variable(1));
  set.unconstrain(Variables_Set(Variable(1)));
  if (!C::matches(scalar, expected) || !C::matches(set, expected)) {
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001090
    @verifies PPL-SPEC-001091
    @verifies PPL-SPEC-001092
    @verifies PPL-SPEC-001093
    @verifies PPL-SPEC-001094
    @verifies PPL-SPEC-001095
    @verifies PPL-SPEC-001096
    @verifies PPL-SPEC-001097
    @verifies PPL-SPEC-001098
    @verifies PPL-SPEC-001099
    @verifies PPL-SPEC-001100
    @verifies PPL-SPEC-001101 Checks normalized constants and relational
   operations with finite integral boundary profiles. */
bool
integral_boundary_profiles() {
  return normalized_profile<mpz_class>() &&
         numerical_binary_profile<mpz_class>() &&
         normalized_profile<std::int8_t>() &&
         numerical_binary_profile<std::int8_t>() &&
         normalized_profile<std::int32_t>() &&
         numerical_binary_profile<std::int32_t>() &&
         normalized_profile<std::int64_t>() &&
         numerical_binary_profile<std::int64_t>();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/* @verifies PPL-SPEC-001090
   @verifies PPL-SPEC-001091
   @verifies PPL-SPEC-001092
   @verifies PPL-SPEC-001093
   @verifies PPL-SPEC-001094
   @verifies PPL-SPEC-001095
   @verifies PPL-SPEC-001096
   @verifies PPL-SPEC-001097
   @verifies PPL-SPEC-001098
   @verifies PPL-SPEC-001100
   @verifies PPL-SPEC-001101 */
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /* @verifies PPL-SPEC-001090
     @verifies PPL-SPEC-001091
     @verifies PPL-SPEC-001092
     @verifies PPL-SPEC-001093
     @verifies PPL-SPEC-001094
     @verifies PPL-SPEC-001095
     @verifies PPL-SPEC-001096
     @verifies PPL-SPEC-001097
     @verifies PPL-SPEC-001098
     @verifies PPL-SPEC-001100
     @verifies PPL-SPEC-001101 */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /* @verifies PPL-SPEC-001090
     @verifies PPL-SPEC-001091
     @verifies PPL-SPEC-001092
     @verifies PPL-SPEC-001093
     @verifies PPL-SPEC-001094
     @verifies PPL-SPEC-001095
     @verifies PPL-SPEC-001096
     @verifies PPL-SPEC-001097
     @verifies PPL-SPEC-001098
     @verifies PPL-SPEC-001100
     @verifies PPL-SPEC-001101 */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001094
  @verifies PPL-SPEC-001095
  @verifies PPL-SPEC-001096
  @verifies PPL-SPEC-001097
  @verifies PPL-SPEC-001098
  @verifies PPL-SPEC-001100
  @verifies PPL-SPEC-001101
*/
template <typename F>
bool
floating_profile() {
  Rounding_Scope rounding;
  return normalized_profile<F>() && numerical_binary_profile<F>() &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001090
    @verifies PPL-SPEC-001091
    @verifies PPL-SPEC-001092
    @verifies PPL-SPEC-001093
    @verifies PPL-SPEC-001094
    @verifies PPL-SPEC-001095
    @verifies PPL-SPEC-001096
    @verifies PPL-SPEC-001097
    @verifies PPL-SPEC-001098
    @verifies PPL-SPEC-001100
    @verifies PPL-SPEC-001101 Checks exact dyadic geometry, directed scalar
   bounds and preserved native FPU prerequisites. */
bool
native_boundary_profiles() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = floating_profile<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = floating_profile<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = floating_profile<long double>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE && PPL_GMP_INTEGERS
  {
    Rounding_Scope rounding;
    const Variable a(0), b(1), c(2);
    mpz_class h = 1;
    h <<= std::numeric_limits<double>::digits + 2;
    BD_Shape<double> context(3);
    context.add_constraint(a <= h);
    context.add_constraint(b - a <= 1);
    context.add_constraint(c - b <= -h);
    BD_Shape<double> actual(context);
    actual.add_constraint(c <= 1);
    const C::Halfspaces original{{{1, 0, 0}, mpq_class(h), false},
                                 {{-1, 1, 0}, 1, false},
                                 {{0, -1, 1}, mpq_class(-h), false}};
    const Hull entry = C::projected_hull(3, original);
    const bool possible = actual.simplify_using_context_assign(context);
    const Hull result =
      C::projected_hull(3, C::observe(actual.constraints()));
    ok = actual.OK() && (possible || entry.empty) &&
         C::matches(context, entry) &&
         C::subset(3, original, C::denotation(result)) &&
         O::equivalent(O::intersection(result, entry), entry) &&
         O::minimum_constraint_count(result) <=
           O::minimum_constraint_count(entry) &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && ok;
  }
#endif
  return ok;
}

/*! @verifies PPL-SPEC-001090
    @verifies PPL-SPEC-001091
    @verifies PPL-SPEC-001092
    @verifies PPL-SPEC-001093 Checks empty descriptor batches, constant
    contradictions and the single-descriptor refinement dimension guards. */
bool
empty_batches_and_refinement_dimensions() {
  for (unsigned n = 0; n != 3; ++n) {
    for (bool empty : {false, true}) {
      const Hull entry{n, empty, {}};
      for (unsigned operation = 0; operation != 6; ++operation) {
        B value(n, empty ? EMPTY : UNIVERSE);
        Constraint_System cs;
        cs.set_space_dimension(n);
        Congruence_System cgs(n);
        const auto c_before = record(cs), cg_before = record(cgs);
        switch (operation) {
        case 0:
          value.add_constraints(cs);
          break;
        case 1:
          value.add_recycled_constraints(cs);
          break;
        case 2:
          value.add_congruences(cgs);
          break;
        case 3:
          value.add_recycled_congruences(cgs);
          break;
        case 4:
          value.refine_with_constraints(cs);
          break;
        default:
          value.refine_with_congruences(cgs);
          break;
        }
        if (!C::matches(value, entry) ||
            (operation != 1 && record(cs) != c_before) ||
            (operation != 3 && record(cgs) != cg_before)) {
          return false;
        }
      }
      for (bool congruence : {false, true}) {
        B value(n, empty ? EMPTY : UNIVERSE);
        bool thrown = false;
        try {
          if (congruence) {
            value.refine_with_congruence((Variable(n) %= 0) / 0);
          } else {
            value.refine_with_constraint(Variable(n) >= 0);
          }
        } catch (const std::invalid_argument&) {
          thrown = true;
        }
        if (!thrown || !C::matches(value, entry)) {
          return false;
        }
      }
      for (unsigned operation = 0; operation != 6; ++operation) {
        B value(n, empty ? EMPTY : UNIVERSE);
        Constraint_System cs;
        cs.set_space_dimension(n);
        cs.insert(Linear_Expression(0) >= 0);
        cs.insert(Linear_Expression(0) > 0);
        Congruence_System cgs(n);
        cgs.insert((Linear_Expression(0) %= 1) / 2);
        const auto c_before = record(cs), cg_before = record(cgs);
        switch (operation) {
        case 0:
          value.add_constraints(cs);
          break;
        case 1:
          value.add_recycled_constraints(cs);
          break;
        case 2:
          value.add_congruences(cgs);
          break;
        case 3:
          value.add_recycled_congruences(cgs);
          break;
        case 4:
          value.refine_with_constraints(cs);
          break;
        default:
          value.refine_with_congruences(cgs);
          break;
        }
        if (!C::matches(value, {n, true, {}}) ||
            (operation != 1 && record(cs) != c_before) ||
            (operation != 3 && record(cgs) != cg_before)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001098
    @verifies PPL-SPEC-001099
    @verifies PPL-SPEC-001101 Checks lazily empty exact joins and contextual
    simplification across affine equality classes and finite storage limits.
 */
bool
residual_context_probe() {
  using Rows = std::vector<Linear>;
  const std::vector<std::pair<Rows, Rows>> cases{
    {{{{0, 1, -1}, -1, 0},
      {{1, 0, 0}, 0, 1},
      {{-1, 0, 0}, 2, 1},
      {{0, 1, 0}, 0, 1},
      {{0, -1, 0}, 3, 1}},
     {{{1, 0, 0}, -1, 1},
      {{-1, 0, 0}, 1, 1},
      {{0, 1, 0}, 2, 1},
      {{0, -1, 0}, 2, 1},
      {{0, 0, 1}, 2, 1},
      {{0, 0, -1}, 2, 1}}},
    {{{{0, 1, -1}, 1, 0}, {{1, 0, 0}, 0, 1}, {{-1, 0, 0}, 2, 1}},
     {{{1, 0, 0}, -1, 1},
      {{-1, 0, 0}, 1, 1},
      {{0, 1, 0}, 2, 1},
      {{0, -1, 0}, 2, 1},
      {{0, 0, 1}, 2, 1},
      {{0, 0, -1}, 2, 1}}},
    {{{{0, 1, -1}, -1, 0}},
     {{{0, 1, 0}, 2, 1},
      {{0, -1, 0}, 2, 1},
      {{0, 0, 1}, 2, 1},
      {{0, 0, -1}, 2, 1}}},
    {{{{0, 1, -1}, -1, 0}, {{-1, 1, 0}, 0, 1}}, {{{0, 1, -1}, -1, 0}}},
    {{{{0, 1, -1}, -1, 0},
      {{1, 0, 0}, 0, 1},
      {{-1, 0, 0}, 2, 1},
      {{0, 1, 0}, 0, 1},
      {{0, -1, 0}, 3, 1}},
     {{{1, 0, 0}, -1, 0},
      {{0, 1, 0}, -1, 1},
      {{0, -1, 0}, 2, 1},
      {{0, 0, 1}, 1, 1},
      {{0, 0, -1}, 2, 1}}},
    {{{{1, -1, 0}, -1, 0}, {{0, 0, 1}, 0, 1}}, {{{1, -1, 0}, -1, 0}}},
    {{{{0, 0, 0}, -1, 1}}, {{{1, 0, 0}, -1, 1}}},
    {{{{0, 0, 0}, -1, 1}}, {{{-1, 0, 0}, 1, 1}}},
    {{{{0, 0, 0}, -1, 1}}, {{{0, 1, -1}, -1, 1}}},
    {{{{0, 0, 0}, -1, 1}}, {}},
    {{{{1, 0, 0}, -1, 0}, {{0, 0, 1}, 0, 1}}, {{{1, 0, 0}, -1, 0}}},
  };
  for (const auto& p : cases) {
    const Hull x = O::conjunction<mpq_class>(3, p.first),
               y = O::conjunction<mpq_class>(3, p.second),
               meet = O::intersection(x, y);
    BD_Shape<mpq_class> actual(V::constraints(3, p.first));
    const BD_Shape<mpq_class> donor(V::constraints(3, p.second));
    const bool possible = actual.simplify_using_context_assign(donor);
    const Hull result =
      C::projected_hull(3, C::observe(actual.constraints()));
    if (!actual.OK() || !C::matches(donor, y) || (!possible && !meet.empty) ||
        !C::subset(3, C::denotation(x), C::denotation(result)) ||
        !O::equivalent(O::intersection(result, y), meet) ||
        O::minimum_constraint_count(result) >
          O::minimum_constraint_count(x)) {
      return false;
    }
  }
  for (unsigned operation = 0; operation != 2; ++operation) {
    const std::vector<Linear> bad{{{1}, -1, 1}, {{-1}, 0, 1}},
      good{{{1}, 0, 1}, {{-1}, 2, 1}};
    if (operation == 0) {
      BD_Shape<mpq_class> x(V::constraints(1, bad));
      const BD_Shape<mpq_class> y(V::constraints(1, good));
      if (!x.upper_bound_assign_if_exact(y) ||
          !C::matches(x, O::conjunction<mpq_class>(1, good))) {
        return false;
      }
    } else {
      BD_Shape<mpz_class> x(V::constraints(1, bad));
      const BD_Shape<mpz_class> y(V::constraints(1, good));
      if (!x.integer_upper_bound_assign_if_exact(y) ||
          !C::matches(x, O::conjunction<mpz_class>(1, good))) {
        return false;
      }
    }
  }
  for (int sign : {-1, 1}) {
    const std::vector<Linear> yrows{{{sign}, 126, 1}};
    BD_Shape<std::int8_t> x(1, EMPTY);
    const BD_Shape<std::int8_t> y(V::constraints(1, yrows));
    const bool possible = x.simplify_using_context_assign(y);
    const Hull context = O::conjunction<std::int8_t>(1, yrows),
               result = C::projected_hull(1, C::observe(x.constraints()));
    if (!x.OK() || (!possible && !O::intersection(result, context).empty) ||
        !O::intersection(result, context).empty ||
        O::minimum_constraint_count(result) > 1 || !C::matches(y, context)) {
      return false;
    }
  }
  {
    const std::vector<Linear> yrows{{{-1}, 1, 1}};
    BD_Shape<unsigned char> x(1, EMPTY);
    const BD_Shape<unsigned char> y(V::constraints(1, yrows));
    const bool possible = x.simplify_using_context_assign(y);
    const Hull context = O::conjunction<unsigned char>(1, yrows),
               result = C::projected_hull(1, C::observe(x.constraints()));
    if (!x.OK() || (!possible && !O::intersection(result, context).empty) ||
        !O::intersection(result, context).empty ||
        O::minimum_constraint_count(result) > 1 || !C::matches(y, context)) {
      return false;
    }
  }
  return true;
}

/*! Self hulls retain their cache; general joins rebuild their witnesses.
 * @verifies PPL-SPEC-001097 Checks included donors, aliases and an essential
 * upper bound whose old redundancy witness is invalidated by the join.
 */
template <typename T>
bool
join_reduction_history() {
  const Variable a(0), b(1);
  BD_Shape<T> value(2);
  value.add_constraint(a <= 2);
  value.add_constraint(b - a <= 1);
  value.minimized_constraints();
  const std::string before = record(value);
  value.upper_bound_assign(value);
  if (record(value) != before || !value.OK()) {
    return false;
  }
  const BD_Shape<T> unchanged(value);
  BD_Shape<T> inside(value);
  inside.add_constraint(a <= 1);
  value.upper_bound_assign(inside);
  if (value != unchanged
      || BD_Shape<T>(value.minimized_constraints()) != unchanged) {
    return false;
  }

  BD_Shape<T> left(2), right(2);
  left.add_constraint(a <= 0);
  left.add_constraint(b - a <= 0);
  left.minimized_constraints();
  right.add_constraint(a <= 1);
  right.add_constraint(b - a <= 1);
  right.add_constraint(b <= 1);
  left.upper_bound_assign(right);
  const BD_Shape<T> exported(left.minimized_constraints());
  return left == right && exported == right && left.OK();
}

/*!
  \brief Check join reduction cache histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001097
*/
bool
join_reduction_cache_histories() {
  bool okay = join_reduction_history<mpq_class>()
           && join_reduction_history<mpz_class>()
           && join_reduction_history<std::int64_t>();
#if PPL_SUPPORTED_DOUBLE
  okay = join_reduction_history<double>() && okay;
#endif
  return okay;
}

} // namespace

BEGIN_MAIN
DO_TEST(join_reduction_cache_histories);
DO_TEST(constraint_addition);
DO_TEST(congruence_addition);
DO_TEST(constraint_refinement);
DO_TEST(congruence_refinement);
DO_TEST(descriptor_systems_and_validation);
DO_TEST(coordinate_forgetting);
DO_TEST(shape_intersection);
DO_TEST(shape_upper_bound);
DO_TEST(shape_real_exact_union);
DO_TEST(shape_integer_exact_union);
DO_TEST(shape_difference);
DO_TEST(shape_context_simplification);
DO_TEST(binary_dimension_validation);
DO_TEST(mathematical_oracle_controls);
DO_TEST(integral_boundary_profiles);
DO_TEST(native_boundary_profiles);
DO_TEST(empty_batches_and_refinement_dimensions);
DO_TEST(residual_context_probe);
END_MAIN

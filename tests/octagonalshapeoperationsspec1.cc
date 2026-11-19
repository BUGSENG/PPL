/* Octagonal operations with independent real and integer set models.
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
#include "octagonalshapeoperationoracle.hh"
#include <cstdint>

namespace {

namespace M = Octagonal_Shape_Operation_Oracle;
namespace O = Octagonal_Shape_Value_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Linear;
using M::Hull;

/*!
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001169
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
std::vector<std::vector<Linear>>
entries(unsigned n) {
  std::vector<std::vector<Linear>> result{{}, {{std::vector<int>(n), -1, 1}}};
  if (!n) {
    return result;
  }
  std::vector<int> x(n), minus_x(n);
  x[0] = 1;
  minus_x[0] = -1;
  result.push_back({{x, 2, 1}, {minus_x, 3, 1}});
  result.push_back({{x, 0, 0}});
  auto doubled = x;
  doubled[0] = 2;
  result.push_back({{doubled, -1, 0}});
  result.push_back({{x, 0, 1}});
  result.push_back({{x, -1, 1}, {minus_x, 0, 1}});
  if (n > 1) {
    std::vector<int> y(n), sum(n), difference(n);
    y[1] = 1;
    sum[0] = sum[1] = 1;
    difference[0] = 1;
    difference[1] = -1;
    result.push_back({{sum, -1, 0}, {difference, 0, 0}});
    result.push_back({{sum, 2, 1}, {y, 0, 1}, {minus_x, 2, 1}});
    result.push_back({{difference, -1, 0}, {y, 2, 1}, {minus_x, 2, 1}});
    result.push_back({{x, 0, 1}, {minus_x, 2, 1}, {y, 0, 0}});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001169
  @verifies PPL-SPEC-001170
*/
std::vector<Linear>
descriptors(unsigned n) {
  std::vector<Linear> result;
  for (int b : {-1, 0, 1}) {
    for (unsigned relation : {0U, 1U, 2U}) {
      result.push_back({std::vector<int>(n), b, relation});
    }
  }
  for (auto normal : O::normals(n)) {
    for (int scale : {-2, 3}) {
      for (int b : {-1, 2}) {
        for (unsigned relation : {0U, 1U, 2U}) {
          auto a = normal;
          for (auto& coefficient : a) {
            coefficient *= scale;
          }
          result.push_back({a, b, relation});
        }
      }
    }
  }
  if (n > 1) {
    for (unsigned relation : {0U, 1U, 2U}) {
      result.push_back({{1, 2}, -1, relation});
    }
  }
  return result;
}

/*! @verifies PPL-SPEC-001167
    @verifies PPL-SPEC-001172
    @verifies PPL-SPEC-001173
    @verifies PPL-SPEC-001174
    @verifies PPL-SPEC-001175
    @verifies PPL-SPEC-001176 Checks independent oracle literals before
    using them to assess any octagonal operation. */
bool
oracle_controls() {
  const auto half = M::conjunction<mpz_class>(1, {{{2}, -1, 0}});
  if (half.empty || !O::member(half.bounds, {V::q(1, 2)}) ||
      O::member(half.bounds, {0}) || !M::integer_points(half).empty() ||
      M::minimum_constraint_count(half) != 1) {
    return false;
  }
  const auto third = M::conjunction<mpz_class>(1, {{{-3}, 1, 1}});
  const auto limit = C::project(1, third.bounds, {1});
  if (limit.axis.upper_infinite || limit.axis.upper != V::q(1, 2)) {
    return false;
  }
  const auto zero = M::conjunction<mpz_class>(1, {{{1}, 0, 0}});
  const auto one = M::conjunction<mpz_class>(1, {{{1}, -1, 0}});
  const auto gap = M::conjunction<mpz_class>(1, {{{1}, -2, 0}});
  if (M::union_exact(zero, one) || !M::integer_union_exact(zero, one) ||
      M::integer_union_exact(zero, gap)) {
    return false;
  }
  const auto interval =
    M::conjunction<mpq_class>(1, {{{1}, 0, 1}, {{-1}, 2, 1}});
  const auto removed = M::difference<mpq_class>(interval, zero);
  if (!M::same(removed, interval) ||
      !M::difference<mpq_class>(interval, interval).empty) {
    return false;
  }
  const auto square = M::conjunction<mpq_class>(
    2, {{{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}});
  return M::minimum_constraint_count(square) == 4 &&
         M::minimum_constraint_count(
           M::conjunction<mpq_class>(2, {{{1, 1}, -1, 0}})) == 1;
}

/*!
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001169
*/
template <class T, bool refine>
bool
constraint_cases() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& raw : entries(n)) {
      for (const auto& descriptor : descriptors(n)) {
        Octagonal_Shape<T> actual(O::constraints(n, raw));
        const auto entry = M::observe(actual);
        auto expected = entry;
        bool rejected = false;
        try {
          expected = M::conjoin<T>(entry, descriptor, refine, refine);
        } catch (const std::invalid_argument&) {
          rejected = true;
        }
        const Constraint source = O::constraint(descriptor), saved(source);
        bool thrown = false;
        try {
          if constexpr (refine) {
            actual.refine_with_constraint(source);
          } else {
            actual.add_constraint(source);
          }
        } catch (const std::invalid_argument&) {
          thrown = true;
        }
        if (thrown != rejected || source != saved ||
            !M::matches(actual, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001170
*/
template <class T, bool refine>
bool
congruence_cases() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& raw : entries(n)) {
      for (const auto& descriptor : descriptors(n)) {
        if (descriptor.relation != 0) {
          continue;
        }
        for (unsigned modulus : {0U, 2U, 3U}) {
          Octagonal_Shape<T> actual(O::constraints(n, raw));
          const auto entry = M::observe(actual);
          auto expected = entry;
          const bool constant =
            std::all_of(descriptor.a.begin(), descriptor.a.end(), [](int a) {
              return !a;
            });
          bool rejected = false;
          if (modulus) {
            if (constant) {
              if (descriptor.b % int(modulus)) {
                expected = {n, true, {}};
              }
            } else if (!refine) {
              rejected = true;
            }
          } else {
            try {
              expected = M::conjoin<T>(entry, descriptor, refine, false);
            } catch (const std::invalid_argument&) {
              rejected = true;
            }
          }
          const Congruence source = O::congruence(descriptor, modulus),
                           saved(source);
          bool thrown = false;
          try {
            if constexpr (refine) {
              actual.refine_with_congruence(source);
            } else {
              actual.add_congruence(source);
            }
          } catch (const std::invalid_argument&) {
            thrown = true;
          }
          if (thrown != rejected || source != saved ||
              !M::matches(actual, expected)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001167 Checks signed normalization, constant truth,
    strict and unsupported rejection and independent copying descriptors. */
bool
constraint_addition() {
  return constraint_cases<mpq_class, false>();
}

/*! @verifies PPL-SPEC-001168 Checks scaled equality conjunction,
    constant modular truth and proper-congruence rejection. */
bool
congruence_addition() {
  return congruence_cases<mpq_class, false>();
}

/*! @verifies PPL-SPEC-001169 Checks exact supported conjunction,
    strict relaxation, unsupported omission and constant truth. */
bool
constraint_refinement() {
  return constraint_cases<mpq_class, true>();
}

/*! @verifies PPL-SPEC-001170 Checks equality refinement and ignored
    periodic/unsupported forms, retaining inconsistent constants. */
bool
congruence_refinement() {
  return congruence_cases<mpq_class, true>();
}

/*!
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001169
  @verifies PPL-SPEC-001170
*/
template <class X>
std::string
record(const X& value) {
  std::ostringstream stream;
  value.ascii_dump(stream);
  return stream.str();
}

/*! @verifies PPL-SPEC-001167
    @verifies PPL-SPEC-001168
    @verifies PPL-SPEC-001169
    @verifies PPL-SPEC-001170 Checks every copying/recycling system form,
    late rejection, ignored rows, strict relaxation and source ownership. */
bool
descriptor_systems() {
  const Variable x(0), y(1);
  const std::vector<Linear> raw{
    {{1, 1}, -1, 0}, {{1, -1}, 2, 1}, {{-1, 0}, 3, 1}};
  const auto expected = M::conjunction<mpq_class>(2, raw);
  const auto input = O::constraints(2, raw);
  const auto saved = record(input);
  for (unsigned form = 0; form < 3; ++form) {
    Octagonal_Shape<mpq_class> value(2);
    if (form == 0) {
      value.add_constraints(input);
    } else if (form == 1) {
      Constraint_System recycled(input);
      value.add_recycled_constraints(recycled);
    } else {
      value.refine_with_constraints(input);
    }
    if (!M::matches(value, expected) || record(input) != saved) {
      return false;
    }
  }
  Congruence_System equalities(2);
  equalities.insert((x + y %= 1) / 0);
  equalities.insert((x - y %= 0) / 0);
  const auto equality_saved = record(equalities);
  const auto point =
    M::conjunction<mpq_class>(2, {{{1, 1}, -1, 0}, {{1, -1}, 0, 0}});
  for (unsigned form = 0; form < 3; ++form) {
    Octagonal_Shape<mpq_class> value(2);
    if (form == 0) {
      value.add_congruences(equalities);
    } else if (form == 1) {
      Congruence_System recycled(equalities);
      value.add_recycled_congruences(recycled);
    } else {
      value.refine_with_congruences(equalities);
    }
    if (!M::matches(value, point) || record(equalities) != equality_saved) {
      return false;
    }
  }
  Constraint_System approximate;
  approximate.insert(x + y > 0);
  approximate.insert(x + 2 * y <= 1);
  approximate.insert(x <= 2);
  Octagonal_Shape<mpq_class> refined(2);
  refined.refine_with_constraints(approximate);
  if (!M::matches(refined, M::conjunction<mpq_class>(
                             2, {{{1, 1}, 0, 1}, {{-1, 0}, 2, 1}}))) {
    return false;
  }
  Congruence_System mixed(2);
  mixed.insert((x %= 0) / 2);
  mixed.insert((x + 2 * y %= 1) / 0);
  mixed.insert((x + y %= 1) / 0);
  Octagonal_Shape<mpq_class> periodic(2);
  periodic.refine_with_congruences(mixed);
  if (!M::matches(periodic,
                  M::conjunction<mpq_class>(2, {{{1, 1}, -1, 0}}))) {
    return false;
  }
  Constraint_System rejected;
  rejected.insert(x >= 1);
  rejected.insert(x + 2 * y <= 3);
  const auto rejected_saved = record(rejected);
  for (bool recycle : {false, true}) {
    Octagonal_Shape<mpq_class> value(2);
    bool thrown = false;
    try {
      if (recycle) {
        Constraint_System donor(rejected);
        value.add_recycled_constraints(donor);
      } else {
        value.add_constraints(rejected);
      }
    } catch (const std::invalid_argument&) {
      thrown = true;
    }
    if (!thrown || record(rejected) != rejected_saved) {
      return false;
    }
  }
  Congruence_System rejected_cgs(2);
  rejected_cgs.insert((x %= 1) / 0);
  rejected_cgs.insert((x + y %= 0) / 2);
  const auto rejected_cgs_saved = record(rejected_cgs);
  for (bool recycle : {false, true}) {
    Octagonal_Shape<mpq_class> value(2);
    bool thrown = false;
    try {
      if (recycle) {
        Congruence_System donor(rejected_cgs);
        value.add_recycled_congruences(donor);
      } else {
        value.add_congruences(rejected_cgs);
      }
    } catch (const std::invalid_argument&) {
      thrown = true;
    }
    if (!thrown || record(rejected_cgs) != rejected_cgs_saved) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001169
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
enum Operation {
  INTERSECTION,
  JOIN,
  EXACT_JOIN,
  DIFFERENCE,
  CONTEXT
};

/*!
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001169
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class T>
bool
pair_case(unsigned n, const std::vector<Linear>& left,
          const std::vector<Linear>& right, Operation operation,
          bool alias = false) {
  Octagonal_Shape<T> actual(O::constraints(n, left));
  Octagonal_Shape<T> source(O::constraints(n, right));
  const auto entry = M::observe(actual);
  const auto distinct = M::observe(source);
  const auto other = alias ? entry : distinct;
  const auto& argument = alias ? actual : source;
  bool returned = true;
  switch (operation) {
  case INTERSECTION:
    actual.intersection_assign(argument);
    break;
  case JOIN:
    actual.upper_bound_assign(argument);
    break;
  case EXACT_JOIN:
    returned = actual.upper_bound_assign_if_exact(argument);
    break;
  case DIFFERENCE:
    actual.difference_assign(argument);
    break;
  case CONTEXT:
    returned = actual.simplify_using_context_assign(argument);
    break;
  }
  if (!actual.OK() || actual.space_dimension() != n ||
      !M::matches(source, distinct)) {
    return false;
  }
  const auto result = M::observe(actual);
  switch (operation) {
  case INTERSECTION:
    return M::same(result, M::intersection(entry, other));
  case JOIN:
    if (!M::subset(entry, result) || !M::subset(other, result)) {
      return false;
    }
    if constexpr (std::is_same_v<T, mpq_class>) {
      return M::same(result, M::upper_bound(entry, other));
    } else {
      return !(alias || entry.empty || other.empty || entry.bounds.empty() ||
               other.bounds.empty()) ||
             M::same(result, M::upper_bound(entry, other));
    }
  case EXACT_JOIN: {
    const bool exact = M::union_exact(entry, other);
    if constexpr (std::is_same_v<T, mpq_class>) {
      if (returned != exact) {
        return false;
      }
    }
    return returned ? exact && M::same(result, M::upper_bound(entry, other))
                    : M::same(result, entry);
  }
  case DIFFERENCE:
    return M::same(result, M::difference<T>(entry, other));
  case CONTEXT: {
    const auto target = M::intersection(entry, other);
    return M::same(M::intersection(result, other), target) &&
           M::minimum_constraint_count(result) <=
             M::minimum_constraint_count(entry) &&
           (returned || target.empty);
  }
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class T>
bool
pairs(Operation operation) {
  for (unsigned n = 0; n <= 2; ++n) {
    for (const auto& left : entries(n)) {
      for (const auto& right : entries(n)) {
        if (!pair_case<T>(n, left, right, operation)) {
          return false;
        }
      }
      if (!pair_case<T>(n, left, {}, operation, true)) {
        return false;
      }
    }
  }
  const std::vector<Linear> left{
    {{1, 1, 0}, -1, 0}, {{0, 1, -1}, 0, 0}, {{1, 0, 0}, 1, 1}};
  const std::vector<Linear> right{{{1, 0, -1}, -1, 1}, {{0, -1, -1}, 2, 1}};
  return pair_case<T>(3, left, right, operation) &&
         pair_case<T>(3, right, left, operation);
}

/*! @verifies PPL-SPEC-001171 Checks exact real conjunction, all signs,
    correlated and half-integral inputs, identities and aliases. */
bool
exact_intersection() {
  return pairs<mpq_class>(INTERSECTION);
}

/*! @verifies PPL-SPEC-001172 Checks primitive support maxima of complete
    relational entry sets, lower dimensions, empty values and aliases. */
bool
ordinary_join() {
  return pairs<mpq_class>(JOIN);
}

/*! @verifies PPL-SPEC-001173 Checks every strict-complement gap and the
    complete rational exactness Boolean, including false preservation. */
bool
real_exact_join() {
  return pairs<mpq_class>(EXACT_JOIN);
}

/*! @verifies PPL-SPEC-001175 Checks strict complements before closure,
    exact-empty pieces, signed support extrema and closed result boundaries.
 */
bool
closed_difference() {
  return pairs<mpq_class>(DIFFERENCE);
}

/*! @verifies PPL-SPEC-001176 Checks exact meet preservation and independent
    minimum affine/facet counts, with identity permitted. */
bool
context_simplification() {
  return pairs<mpq_class>(CONTEXT);
}

/*!
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class T>
bool
integer_pair(const std::vector<Linear>& left,
             const std::vector<Linear>& right, unsigned n,
             bool alias = false) {
  Octagonal_Shape<T> actual(O::constraints(n, left));
  const Octagonal_Shape<T> source(O::constraints(n, right));
  const auto entry = M::observe(actual), distinct = M::observe(source);
  const auto other = alias ? entry : distinct;
  const bool expected = M::integer_union_exact(entry, other);
  const auto hull = M::integer_union_hull(entry, other);
  const bool returned =
    actual.integer_upper_bound_assign_if_exact(alias ? actual : source);
  return returned == expected && actual.OK() &&
         actual.space_dimension() == n && M::matches(source, distinct) &&
         M::matches(actual, returned ? hull : entry);
}

/*!
  @verifies PPL-SPEC-001174
*/
template <class T>
bool
integer_join_cases() {
  for (unsigned n = 0; n <= 2; ++n) {
    std::vector<std::vector<Linear>> bounded;
    for (const auto& raw : entries(n)) {
      const auto model = M::conjunction<T>(n, raw);
      if (model.empty || O::bounded(n, model.bounds)) {
        bounded.push_back(raw);
      }
    }
    for (const auto& left : bounded) {
      for (const auto& right : bounded) {
        if (!integer_pair<T>(left, right, n)) {
          return false;
        }
      }
      if (!integer_pair<T>(left, {}, n, true)) {
        return false;
      }
    }
  }
  const std::vector<Linear> zero{{{1}, 0, 0}}, one{{{1}, -1, 0}},
    two{{{1}, -2, 0}};
  if (!integer_pair<T>(zero, one, 1) || !integer_pair<T>(zero, two, 1)) {
    return false;
  }
  for (int gap : {1, 2}) {
    Octagonal_Shape<T> positive(O::constraints(1, {{{1}, 0, 1}}));
    const Octagonal_Shape<T> negative(O::constraints(1, {{{-1}, -gap, 1}}));
    const auto before = M::observe(positive), other = M::observe(negative);
    const bool returned =
      positive.integer_upper_bound_assign_if_exact(negative);
    if (returned != (gap == 1) || !M::matches(negative, other) ||
        !M::matches(positive, returned ? Hull{1, false, {}} : before)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001174 Checks whole bounded integer valuation sets,
    least integer hulls, half-integral states, real/integer distinctions,
    analytic unbounded lattice unions and false preservation. */
bool
integer_exact_join() {
  return integer_join_cases<mpz_class>() &&
         integer_join_cases<std::int8_t>() &&
         integer_join_cases<std::int32_t>();
}

/*! @verifies PPL-SPEC-001167
    @verifies PPL-SPEC-001168
    @verifies PPL-SPEC-001169
    @verifies PPL-SPEC-001170
    @verifies PPL-SPEC-001171
    @verifies PPL-SPEC-001172
    @verifies PPL-SPEC-001173
    @verifies PPL-SPEC-001174
    @verifies PPL-SPEC-001175
    @verifies PPL-SPEC-001176 Checks actual singular/system and binary
    dimension guards on empty and nonempty receivers before mutation. */
bool
dimension_validation() {
  for (unsigned n : {0U, 2U}) {
    for (bool empty : {false, true}) {
      for (unsigned form = 0; form < 10; ++form) {
        Octagonal_Shape<mpq_class> actual(n, empty ? EMPTY : UNIVERSE);
        const auto entry = M::observe(actual);
        const Variable large(n);
        const Constraint c = large >= 0;
        const Congruence cg = (large %= 0) / 0;
        Constraint_System cs;
        cs.set_space_dimension(n + 1);
        Congruence_System cgs(n + 1);
        bool thrown = false;
        try {
          switch (form) {
          case 0:
            actual.add_constraint(c);
            break;
          case 1:
            actual.add_constraints(cs);
            break;
          case 2:
            actual.add_recycled_constraints(cs);
            break;
          case 3:
            actual.add_congruence(cg);
            break;
          case 4:
            actual.add_congruences(cgs);
            break;
          case 5:
            actual.add_recycled_congruences(cgs);
            break;
          case 6:
            actual.refine_with_constraint(c);
            break;
          case 7:
            actual.refine_with_constraints(cs);
            break;
          case 8:
            actual.refine_with_congruence(cg);
            break;
          default:
            actual.refine_with_congruences(cgs);
            break;
          }
        } catch (const std::invalid_argument&) {
          thrown = true;
        }
        if (!thrown || !M::matches(actual, entry)) {
          return false;
        }
      }
      for (unsigned form = 0; form < 6; ++form) {
        Octagonal_Shape<mpz_class> actual(n, empty ? EMPTY : UNIVERSE);
        const Octagonal_Shape<mpz_class> source(n + 1);
        const auto entry = M::observe(actual), other = M::observe(source);
        bool thrown = false;
        try {
          switch (form) {
          case 0:
            actual.intersection_assign(source);
            break;
          case 1:
            actual.upper_bound_assign(source);
            break;
          case 2:
            (void)actual.upper_bound_assign_if_exact(source);
            break;
          case 3:
            (void)actual.integer_upper_bound_assign_if_exact(source);
            break;
          case 4:
            actual.difference_assign(source);
            break;
          default:
            actual.simplify_using_context_assign(source);
            break;
          }
        } catch (const std::invalid_argument&) {
          thrown = true;
        }
        if (!thrown || !M::matches(actual, entry) ||
            !M::matches(source, other)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001169
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class T>
bool
scaled_profile() {
  for (unsigned n : {1U, 2U}) {
    for (auto a : O::normals(n)) {
      for (int scale : {-3, 2, 5}) {
        for (int b : {-2, -1, 0, 1, 2}) {
          for (unsigned relation : {0U, 1U}) {
            for (auto& value : a) {
              value *= scale;
            }
            const Linear raw{a, b, relation};
            for (bool refine : {false, true}) {
              Octagonal_Shape<T> actual(n);
              const auto expected = M::conjoin<T>(M::observe(actual), raw);
              const auto source = O::constraint(raw);
              if (refine) {
                actual.refine_with_constraint(source);
              } else {
                actual.add_constraint(source);
              }
              if (!M::matches(actual, expected)) {
                return false;
              }
            }
            if (relation == 0) {
              const Congruence source = O::congruence(raw, 0), saved(source);
              for (bool refine : {false, true}) {
                Octagonal_Shape<T> actual(n);
                const auto expected = M::conjoin<T>(M::observe(actual), raw);
                if (refine) {
                  actual.refine_with_congruence(source);
                } else {
                  actual.add_congruence(source);
                }
                if (source != saved || !M::matches(actual, expected)) {
                  return false;
                }
              }
            }
            for (auto& value : a) {
              value /= scale;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001169
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class T>
bool
numerical_pairs() {
  const std::vector<std::pair<std::vector<Linear>, std::vector<Linear>>>
    cases{{{{{1, 0}, 2, 1}, {{-1, 0}, 3, 1}, {{0, 1}, 1, 1}, {{0, -1}, 2, 1}},
           {}},
          {{{{1, 1}, -1, 0}, {{1, -1}, 0, 0}},
           {{{1, 1}, -2, 0}, {{1, -1}, 0, 0}}},
          {{{{1, 1}, 2, 1}, {{-1, -1}, 1, 1}, {{1, -1}, 0, 0}},
           {{{1, -1}, 0, 0}, {{1, 0}, 0, 1}}},
          {{{{1, 0}, 0, 1}, {{-2, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 1, 1}},
           {{{1, 0}, 0, 0}}}};
  for (const auto& pair : cases) {
    for (Operation operation :
         {INTERSECTION, JOIN, EXACT_JOIN, DIFFERENCE, CONTEXT}) {
      if (!pair_case<T>(2, pair.first, pair.second, operation) ||
          !pair_case<T>(2, pair.second, pair.first, operation) ||
          !pair_case<T>(2, pair.first, {}, operation, true)) {
        return false;
      }
    }
  }
  return scaled_profile<T>();
}

/*! @verifies PPL-SPEC-001167
    @verifies PPL-SPEC-001168
    @verifies PPL-SPEC-001169
    @verifies PPL-SPEC-001170
    @verifies PPL-SPEC-001171
    @verifies PPL-SPEC-001172
    @verifies PPL-SPEC-001173
    @verifies PPL-SPEC-001175
    @verifies PPL-SPEC-001176 Checks real half-integral values under integral
    storage and exact/inexact normalized bounds without integer-carrier
   inference. */
bool
integral_profiles() {
  return numerical_pairs<mpz_class>() && numerical_pairs<std::int8_t>() &&
         numerical_pairs<std::int32_t>();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/* @verifies PPL-SPEC-001167
   @verifies PPL-SPEC-001168
   @verifies PPL-SPEC-001169
   @verifies PPL-SPEC-001170
   @verifies PPL-SPEC-001171
   @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001173
   @verifies PPL-SPEC-001174
   @verifies PPL-SPEC-001175
   @verifies PPL-SPEC-001176 */
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /* @verifies PPL-SPEC-001167
     @verifies PPL-SPEC-001168
     @verifies PPL-SPEC-001169
     @verifies PPL-SPEC-001170
     @verifies PPL-SPEC-001171
     @verifies PPL-SPEC-001172
     @verifies PPL-SPEC-001173
     @verifies PPL-SPEC-001174
     @verifies PPL-SPEC-001175
     @verifies PPL-SPEC-001176 */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /* @verifies PPL-SPEC-001167
     @verifies PPL-SPEC-001168
     @verifies PPL-SPEC-001169
     @verifies PPL-SPEC-001170
     @verifies PPL-SPEC-001171
     @verifies PPL-SPEC-001172
     @verifies PPL-SPEC-001173
     @verifies PPL-SPEC-001174
     @verifies PPL-SPEC-001175
     @verifies PPL-SPEC-001176 */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001169
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class F>
bool
native_profile() {
  Rounding_Scope rounding;
  return numerical_pairs<F>() &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001167
    @verifies PPL-SPEC-001168
    @verifies PPL-SPEC-001169
    @verifies PPL-SPEC-001170
    @verifies PPL-SPEC-001171
    @verifies PPL-SPEC-001172
    @verifies PPL-SPEC-001173
    @verifies PPL-SPEC-001175
    @verifies PPL-SPEC-001176 Checks all configured native formats under
    caller-owned saved/restored upward FPU rounding. */
bool
native_profiles() {
#if PPL_SUPPORTED_FLOAT
  if (!native_profile<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!native_profile<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!native_profile<long double>()) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-001171
    @verifies PPL-SPEC-001172
    @verifies PPL-SPEC-001173
    @verifies PPL-SPEC-001174
    @verifies PPL-SPEC-001175
    @verifies PPL-SPEC-001176 Checks independent result ownership after
    distinct source mutation and destruction. */
bool
source_lifetime() {
  const std::vector<Linear> left{
    {{1, 1}, 0, 1}, {{-1, -1}, 2, 1}, {{1, -1}, 0, 0}};
  const std::vector<Linear> right{
    {{1, 0}, -1, 1}, {{-1, 0}, 2, 1}, {{0, 1}, -1, 1}, {{0, -1}, 2, 1}};
  for (Operation operation :
       {INTERSECTION, JOIN, EXACT_JOIN, DIFFERENCE, CONTEXT}) {
    Octagonal_Shape<mpq_class> result(O::constraints(2, left));
    Hull saved;
    {
      Octagonal_Shape<mpq_class> source(O::constraints(2, right));
      switch (operation) {
      case INTERSECTION:
        result.intersection_assign(source);
        break;
      case JOIN:
        result.upper_bound_assign(source);
        break;
      case EXACT_JOIN:
        // Either outcome is valid here: this checks independent ownership.
        (void)result.upper_bound_assign_if_exact(source);
        break;
      case DIFFERENCE:
        result.difference_assign(source);
        break;
      case CONTEXT:
        result.simplify_using_context_assign(source);
        break;
      }
      saved = M::observe(result);
      source = Octagonal_Shape<mpq_class>(2, EMPTY);
    }
    if (!M::matches(result, saved)) {
      return false;
    }
  }
  Octagonal_Shape<mpz_class> result(O::constraints(1, {{{1}, 0, 0}}));
  {
    Octagonal_Shape<mpz_class> source(O::constraints(1, {{{1}, -1, 0}}));
    if (!result.integer_upper_bound_assign_if_exact(source)) {
      return false;
    }
    source = Octagonal_Shape<mpz_class>(1, EMPTY);
  }
  return M::matches(
    result, M::conjunction<mpz_class>(1, {{{1}, 0, 1}, {{-1}, 1, 1}}));
}

/*!
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class T>
bool
context_residual_for_type() {
  const std::vector<Linear> triangle{{{1, 0}, 0, 1},
                                     {{-2, 0}, 1, 1},
                                     {{0, 1}, 0, 1},
                                     {{0, -1}, 1, 1},
                                     {{1, -1}, 0, 1}};
  const std::vector<Linear> square{
    {{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 2, 1}};
  return pair_case<T>(2, triangle, square, CONTEXT) &&
         pair_case<T>(2, square, triangle, CONTEXT);
}

/*!
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
bool
context_residual_probe() {
  if (!context_residual_for_type<mpz_class>() ||
      !context_residual_for_type<std::int8_t>() ||
      !context_residual_for_type<std::int32_t>()) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope rounding;
#if PPL_SUPPORTED_FLOAT
  if (!context_residual_for_type<float>() ||
      fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!context_residual_for_type<double>() ||
      fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!context_residual_for_type<long double>() ||
      fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    return false;
  }
#endif
#endif
  Octagonal_Shape<std::int8_t> empty(1, EMPTY);
  const Octagonal_Shape<std::int8_t> source(
    O::constraints(1, {{{-1}, 63, 1}}));
  const auto entry = M::observe(empty), other = M::observe(source);
  const bool returned = empty.simplify_using_context_assign(source);
  const auto result = M::observe(empty),
             target = M::intersection(entry, other);
  return empty.OK() && M::matches(source, other) &&
         M::same(M::intersection(result, other), target) &&
         M::minimum_constraint_count(result) <=
           M::minimum_constraint_count(entry) &&
         (returned || target.empty);
}

/*!
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class T>
bool
weighted_residual_for_type() {
  const std::vector<Linear> cover_left{{{1, -1}, 3, 1}, {{1, 1}, 1, 1}};
  const std::vector<Linear> cover_right{{{1, -1}, 3, 1}, {{-1, -1}, 0, 1}};
  if (!pair_case<T>(2, cover_left, cover_right, EXACT_JOIN) ||
      !pair_case<T>(2, cover_right, cover_left, EXACT_JOIN)) {
    return false;
  }
  const std::vector<Linear> tiny_left{{{1, 0}, 0, 1}, {{1, -1}, 0, 1}};
  const std::vector<Linear> tiny_right{{{1, 0}, 0, 1}, {{0, 1}, 1, 1}};
  if (!pair_case<T>(2, tiny_left, tiny_right, EXACT_JOIN) ||
      !pair_case<T>(2, tiny_right, tiny_left, EXACT_JOIN)) {
    return false;
  }
  const std::vector<std::vector<Linear>> frames{
    {{{0, 1, 0, -1}, 0, 1}, {{0, 0, -1, -1}, 0, 1}, {{1, 0, 0, 0}, 0, 1}},
    {{{1, 0, -1, 0}, 0, 1}, {{1, 1, 0, 0}, 0, 1}, {{0, 0, 0, -1}, 0, 1}},
    {{{0, 1, 0, -1}, 0, 1}, {{1, 1, 0, 0}, 0, 1}, {{0, 0, -1, 0}, 0, 1}}};
  for (const auto& frame : frames) {
    auto left = frame, right = frame;
    left.push_back({{1, 0, 0, -1}, 0, 1});
    right.push_back({{0, 1, -1, 0}, 0, 1});
    if (!pair_case<T>(4, left, right, EXACT_JOIN) ||
        !pair_case<T>(4, right, left, EXACT_JOIN)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
bool
weighted_residual_probe() {
  if (!weighted_residual_for_type<std::int8_t>() ||
      !weighted_residual_for_type<std::int32_t>()) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding_Scope rounding;
#if PPL_SUPPORTED_FLOAT
  if (!weighted_residual_for_type<float>() ||
      fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!weighted_residual_for_type<double>() ||
      fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!weighted_residual_for_type<long double>() ||
      fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    return false;
  }
#endif
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class T>
bool
integer_residual_for_type() {
  const std::vector<Linear> left{{{1}, 0, 1}, {{-2}, 3, 1}};
  const std::vector<Linear> right{{{1}, -2, 1}, {{-2}, 5, 1}};
  return integer_pair<T>(left, right, 1) && integer_pair<T>(right, left, 1) &&
         integer_pair<T>(left, {}, 1, true);
}

/*!
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
bool
integer_residual_probe() {
  return integer_residual_for_type<mpz_class>() &&
         integer_residual_for_type<std::int8_t>() &&
         integer_residual_for_type<std::int32_t>();
}

/*!
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
bool
dimension_residual_probe() {
  for (unsigned source_dimension : {0U, 1U}) {
    for (bool receiver_empty : {false, true}) {
      for (bool source_empty : {false, true}) {
        for (unsigned form = 0; form < 6; ++form) {
          Octagonal_Shape<mpz_class> actual(2, receiver_empty ? EMPTY
                                                              : UNIVERSE);
          const Octagonal_Shape<mpz_class> source(
            source_dimension, source_empty ? EMPTY : UNIVERSE);
          const auto entry = M::observe(actual), other = M::observe(source);
          bool rejected = false;
          try {
            switch (form) {
            case 0:
              actual.intersection_assign(source);
              break;
            case 1:
              actual.upper_bound_assign(source);
              break;
            case 2:
              (void)actual.upper_bound_assign_if_exact(source);
              break;
            case 3:
              (void)actual.integer_upper_bound_assign_if_exact(source);
              break;
            case 4:
              actual.difference_assign(source);
              break;
            default:
              actual.simplify_using_context_assign(source);
              break;
            }
          } catch (const std::invalid_argument&) {
            rejected = true;
          }
          if (!rejected || !M::matches(actual, entry) ||
              !M::matches(source, other)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
bool
dimension_type_states() {
  for (unsigned n : {0U, 2U}) {
    for (bool empty : {false, true}) {
      for (int b : {0, 1}) {
        for (bool refine : {false, true}) {
          const Congruence cg =
            O::congruence({std::vector<int>(n + 1), b, 0}, 2);
          const Congruence saved(cg);
          if (cg.space_dimension() != n + 1 || !cg.is_proper_congruence()) {
            return false;
          }
          Octagonal_Shape<mpq_class> actual(n, empty ? EMPTY : UNIVERSE);
          const auto entry = M::observe(actual);
          bool thrown = false;
          try {
            if (refine) {
              actual.refine_with_congruence(cg);
            } else {
              actual.add_congruence(cg);
            }
          } catch (const std::invalid_argument&) {
            thrown = true;
          }
          if (!thrown || cg != saved || !M::matches(actual, entry)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}
#if PPL_GMP_INTEGERS &&                                                      \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
/*!
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class T>
bool
native_affine_context_for_type() {
  mpz_class h = 1;
  h <<= std::numeric_limits<T>::digits + 2;
  Variable x(0), y(1), z(2);
  Octagonal_Shape<T> actual(3);
  actual.add_constraint(x - y == -1);
  actual.add_constraint(y - z == 0);
  Octagonal_Shape<T> context(3);
  context.add_constraint(z >= -h - 1);
  const auto entry =
    M::conjunction<mpq_class>(3, {{{1, -1, 0}, 1, 0}, {{0, 1, -1}, 0, 0}});
  const mpq_class bound = C::upper_bound<T>(mpq_class(2 * (h + 1))) / 2;
  const auto other = M::from_rows(3, {{{0, 0, -1}, bound, false}});
  if (!M::matches(actual, entry) || !M::matches(context, other)) {
    return false;
  }
  const bool returned = actual.simplify_using_context_assign(context);
  const auto result = M::observe(actual);
  const auto target = M::intersection(entry, other);
  return actual.OK() && actual.space_dimension() == 3 &&
         M::matches(context, other) &&
         M::same(M::intersection(result, other), target) &&
         M::minimum_constraint_count(result) <=
           M::minimum_constraint_count(entry) &&
         (returned || target.empty);
}
#endif
/*!
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
bool
native_affine_contexts() {
#if PPL_GMP_INTEGERS &&                                                      \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
  Rounding_Scope rounding;
#if PPL_SUPPORTED_FLOAT
  if (!native_affine_context_for_type<float>() ||
      fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!native_affine_context_for_type<double>() ||
      fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!native_affine_context_for_type<long double>() ||
      fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    return false;
  }
#endif
#endif
  return true;
}

/*! @verifies PPL-SPEC-001168
    @verifies PPL-SPEC-001170
    @verifies PPL-SPEC-001171
    @verifies PPL-SPEC-001172
    @verifies PPL-SPEC-001173
    @verifies PPL-SPEC-001174
    @verifies PPL-SPEC-001175
    @verifies PPL-SPEC-001176 Checks proper-constant dimension validation,
    both binary mismatch directions, rounded context states and exactness
    certificates without requiring optional progress. */
bool
consolidated_type_states() {
  return dimension_type_states() && dimension_residual_probe() &&
         context_residual_probe() && weighted_residual_probe() &&
         integer_residual_probe() && native_affine_contexts();
}

} // namespace

BEGIN_MAIN
DO_TEST(oracle_controls);
DO_TEST(constraint_addition);
DO_TEST(congruence_addition);
DO_TEST(constraint_refinement);
DO_TEST(congruence_refinement);
DO_TEST(descriptor_systems);
DO_TEST(exact_intersection);
DO_TEST(ordinary_join);
DO_TEST(real_exact_join);
DO_TEST(integer_exact_join);
DO_TEST(closed_difference);
DO_TEST(context_simplification);
DO_TEST(dimension_validation);
DO_TEST(integral_profiles);
DO_TEST(native_profiles);
DO_TEST(source_lifetime);
DO_TEST(consolidated_type_states);
END_MAIN

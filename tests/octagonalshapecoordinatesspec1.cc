/* Octagonal coordinate transformations with independent rational models.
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
#include "octagonalshapecoordinateoracle.hh"
#include <cstdint>
#include <limits>
#include <type_traits>

namespace {

namespace M = Octagonal_Shape_Coordinate_Oracle;
namespace O = Octagonal_Shape_Value_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
using M::Set;
using C::Linear;

/*!
  @verifies PPL-SPEC-001198
  @verifies PPL-SPEC-001199
  @verifies PPL-SPEC-001200
  @verifies PPL-SPEC-001201
  @verifies PPL-SPEC-001202
  @verifies PPL-SPEC-001203
  @verifies PPL-SPEC-001204
  @verifies PPL-SPEC-001205
*/
std::vector<std::vector<Linear>>
entries(unsigned n) {
  std::vector<std::vector<Linear>> result{{}, {{std::vector<int>(n), -1, 1}}};
  if (!n) {
    return result;
  }
  std::vector<int> x(n), negative_x(n);
  x[0] = 1;
  negative_x[0] = -1;
  result.push_back({{x, 0, 1}, {negative_x, 2, 1}});
  result.push_back({{x, -1, 0}});
  result.push_back({{x, -1, 1}, {negative_x, 0, 1}});
  auto doubled = x;
  doubled[0] = 2;
  result.push_back({{doubled, -1, 0}});
  if (n > 1) {
    std::vector<int> y(n), sum(n), difference(n);
    y[1] = 1;
    sum[0] = sum[1] = 1;
    difference[0] = 1;
    difference[1] = -1;
    result.push_back({{sum, -1, 0}, {difference, 0, 0}});
    result.push_back({{sum, 2, 1}, {y, 0, 1}, {negative_x, 2, 1}});
    result.push_back({{difference, -1, 0}, {y, 2, 1}, {negative_x, 2, 1}});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001198
  @verifies PPL-SPEC-001199
  @verifies PPL-SPEC-001200
  @verifies PPL-SPEC-001201
  @verifies PPL-SPEC-001202
  @verifies PPL-SPEC-001203
  @verifies PPL-SPEC-001204
  @verifies PPL-SPEC-001205
*/
template <typename T>
Octagonal_Shape<T>
make(unsigned n, const std::vector<Linear>& rows, unsigned cache) {
  Octagonal_Shape<T> value(O::constraints(n, rows));
  if (cache == 1) {
    (void)value.constraints();
  } else if (cache == 2) {
    (void)value.minimized_constraints();
  }
  return value;
}

/*!
  @verifies PPL-SPEC-001200
  @verifies PPL-SPEC-001204
  @verifies PPL-SPEC-001205
*/
template <typename T>
std::string
record(const T& value) {
  std::ostringstream text;
  value.ascii_dump(text);
  return text.str();
}

/*!
  @verifies PPL-SPEC-001200
  @verifies PPL-SPEC-001202
  @verifies PPL-SPEC-001203
  @verifies PPL-SPEC-001204
  @verifies PPL-SPEC-001205
*/
std::vector<unsigned>
retained(unsigned n, unsigned removed) {
  std::vector<unsigned> order;
  for (unsigned i = 0; i != n; ++i) {
    if (!(removed & (1U << i))) {
      order.push_back(i);
    }
  }
  return order;
}

/*!
  @verifies PPL-SPEC-001200
  @verifies PPL-SPEC-001202
  @verifies PPL-SPEC-001203
  @verifies PPL-SPEC-001204
  @verifies PPL-SPEC-001205
*/
Variables_Set
selection(unsigned n, unsigned mask) {
  Variables_Set vars;
  for (unsigned i = 0; i != n; ++i) {
    if (mask & (1U << i)) {
      vars.insert(Variable(i));
    }
  }
  return vars;
}

/*! @verifies PPL-SPEC-001198 */
template <typename T>
bool
free_extensions() {
  for (unsigned n = 0; n != 3; ++n) {
    for (const auto& rows : entries(n)) {
      for (unsigned cache = 0; cache != 3; ++cache) {
        for (unsigned count = 0; count != 3; ++count) {
          auto value = make<T>(n, rows, cache);
          value.add_space_dimensions_and_embed(count);
          if (!M::matches(value,
                          M::lift(M::model<T>(n, rows), count, false))) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001199 */
template <typename T>
bool
zero_extensions() {
  for (unsigned n = 0; n != 3; ++n) {
    for (const auto& rows : entries(n)) {
      for (unsigned cache = 0; cache != 3; ++cache) {
        for (unsigned count = 0; count != 3; ++count) {
          auto value = make<T>(n, rows, cache);
          value.add_space_dimensions_and_project(count);
          if (!M::matches(value,
                          M::lift(M::model<T>(n, rows), count, true))) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001200 */
template <typename T>
bool
selected_projections() {
  for (unsigned n = 0; n != 3; ++n) {
    for (const auto& rows : entries(n)) {
      for (unsigned cache = 0; cache != 3; ++cache) {
        for (unsigned mask = 0; mask != (1U << n); ++mask) {
          auto value = make<T>(n, rows, cache);
          const auto vars = selection(n, mask);
          const auto before = record(vars);
          value.remove_space_dimensions(vars);
          if (!M::matches(value,
                          M::project(M::model<T>(n, rows), retained(n, mask)),
                          std::is_same<T, mpq_class>::value) ||
              record(vars) != before) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001201 */
template <typename T>
bool
suffix_projections() {
  for (unsigned n = 0; n != 3; ++n) {
    for (const auto& rows : entries(n)) {
      for (unsigned cache = 0; cache != 3; ++cache) {
        for (unsigned remaining = 0; remaining <= n; ++remaining) {
          auto value = make<T>(n, rows, cache);
          value.remove_higher_space_dimensions(remaining);
          std::vector<unsigned> order;
          for (unsigned i = 0; i != remaining; ++i) {
            order.push_back(i);
          }
          if (!M::matches(value, M::project(M::model<T>(n, rows), order),
                          std::is_same<T, mpq_class>::value)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001202
*/
struct Mapping {
  std::vector<unsigned> inverse;
  mutable std::vector<char> queries;

  /*!
    @verifies PPL-SPEC-001202
  */
  bool
  has_empty_codomain() const {
    queries.push_back('E');
    return inverse.empty();
  }

  /*!
    @verifies PPL-SPEC-001202
  */
  dimension_type
  max_in_codomain() const {
    queries.push_back('X');
    return inverse.size() - 1;
  }

  /*!
    @verifies PPL-SPEC-001202
  */
  bool
  maps(dimension_type i, dimension_type& j) const {
    queries.push_back('M');
    const auto p = std::find(inverse.begin(), inverse.end(), i);
    if (p == inverse.end()) {
      return false;
    }
    j = p - inverse.begin();
    return true;
  }

  /*!
    @verifies PPL-SPEC-001202
  */
  bool
  protocol(unsigned n) const {
    if (!n) {
      return queries.empty();
    }
    if (queries.empty() || queries[0] != 'E') {
      return false;
    }
    if (inverse.empty()) {
      return queries.size() == 1;
    }
    return queries.size() >= 2 && queries[1] == 'X' &&
           std::all_of(queries.begin() + 2, queries.end(), [](char c) {
             return c == 'M';
           });
  }
};

/*! @verifies PPL-SPEC-001202 */
template <typename T>
bool
injective_mappings() {
  for (unsigned n = 0; n != 3; ++n) {
    for (const auto& rows : entries(n)) {
      for (unsigned removed = 0; removed != (1U << n); ++removed) {
        auto order = retained(n, removed);
        do {
          for (unsigned cache = 0; cache != 3; ++cache) {
            auto value = make<T>(n, rows, cache);
            Mapping mapping{order, {}};
            value.map_space_dimensions(mapping);
            if (!M::matches(value, M::project(M::model<T>(n, rows), order),
                            std::is_same<T, mpq_class>::value) ||
                mapping.inverse != order || !mapping.protocol(n)) {
              return false;
            }
          }
        } while (std::next_permutation(order.begin(), order.end()));
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001203 */
template <typename T>
bool
independent_fiber_expansion() {
  for (unsigned n = 1; n != 3; ++n) {
    for (const auto& rows : entries(n)) {
      for (unsigned axis = 0; axis != n; ++axis) {
        for (unsigned count = 0; count != 3; ++count) {
          for (unsigned cache = 0; cache != 3; ++cache) {
            auto value = make<T>(n, rows, cache);
            value.expand_space_dimension(Variable(axis), count);
            if (!M::matches(value,
                            M::expanded(M::model<T>(n, rows), axis, count))) {
              return false;
            }
          }
        }
      }
    }
  }
  auto independent = make<T>(1, {{{1}, 0, 1}, {{-1}, 2, 1}}, 0);
  independent.expand_space_dimension(Variable(0), 2);
  const auto observed = O::observe(independent);
  return O::member(observed.rows, {0, 1, 2}) &&
         O::member(observed.rows, {2, 0, 1}) &&
         !O::member(observed.rows, {0, 3, 1});
}

/*! @verifies PPL-SPEC-001204 */
template <typename T>
bool
alternative_folding() {
  for (unsigned n = 1; n != 3; ++n) {
    for (const auto& rows : entries(n)) {
      for (unsigned dest = 0; dest != n; ++dest) {
        for (unsigned mask = 0; mask != (1U << n); ++mask) {
          if (!(mask & (1U << dest))) {
            for (unsigned cache = 0; cache != 3; ++cache) {
              auto value = make<T>(n, rows, cache);
              const auto vars = selection(n, mask);
              const auto before = record(vars);
              std::vector<unsigned> removed;
              for (unsigned i = 0; i != n; ++i) {
                if (mask & (1U << i)) {
                  removed.push_back(i);
                }
              }
              value.fold_space_dimensions(vars, Variable(dest));
              if (!M::matches(value,
                              M::folded(M::model<T>(n, rows), removed, dest),
                              std::is_same<T, mpq_class>::value) ||
                  record(vars) != before) {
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

/*! @verifies PPL-SPEC-001205 */
template <typename T>
bool
cylindrifications() {
  for (unsigned n = 0; n != 3; ++n) {
    for (const auto& rows : entries(n)) {
      for (unsigned cache = 0; cache != 3; ++cache) {
        for (unsigned mask = 0; mask != (1U << n); ++mask) {
          const auto vars = selection(n, mask);
          const auto before = record(vars);
          auto value = make<T>(n, rows, cache);
          value.unconstrain(vars);
          const auto expected =
            M::forget(M::model<T>(n, rows), retained(n, mask));
          if (!M::matches(value, expected,
                          std::is_same<T, mpq_class>::value) ||
              record(vars) != before) {
            return false;
          }
          if (vars.size() == 1) {
            auto single = make<T>(n, rows, cache);
            single.unconstrain(Variable(*vars.begin()));
            if (!M::matches(single, expected,
                            std::is_same<T, mpq_class>::value)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

template <typename T>
bool
validation_precedes_mutation();

/* @verifies PPL-SPEC-001198
   @verifies PPL-SPEC-001199
   @verifies PPL-SPEC-001200
   @verifies PPL-SPEC-001201
   @verifies PPL-SPEC-001202
   @verifies PPL-SPEC-001203
   @verifies PPL-SPEC-001204
   @verifies PPL-SPEC-001205 */
template <typename T>
bool
profile() {
  return free_extensions<T>() && zero_extensions<T>() &&
         selected_projections<T>() && suffix_projections<T>() &&
         injective_mappings<T>() && independent_fiber_expansion<T>() &&
         alternative_folding<T>() && cylindrifications<T>() &&
         validation_precedes_mutation<T>();
}

/*!
  \brief Check rational profile.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001198
  @verifies PPL-SPEC-001199
  @verifies PPL-SPEC-001200
  @verifies PPL-SPEC-001201
  @verifies PPL-SPEC-001202
  @verifies PPL-SPEC-001203
  @verifies PPL-SPEC-001204
  @verifies PPL-SPEC-001205
*/
bool
rational_profile() {
  return profile<mpq_class>();
}

/*!
  \brief Check integer profiles.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001198
  @verifies PPL-SPEC-001199
  @verifies PPL-SPEC-001200
  @verifies PPL-SPEC-001201
  @verifies PPL-SPEC-001202
  @verifies PPL-SPEC-001203
  @verifies PPL-SPEC-001204
  @verifies PPL-SPEC-001205
*/
bool
integer_profiles() {
  return profile<mpz_class>() && profile<signed char>() &&
         profile<std::int32_t>();
}

/*!
  \brief Check floating profiles.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001198
  @verifies PPL-SPEC-001199
  @verifies PPL-SPEC-001200
  @verifies PPL-SPEC-001201
  @verifies PPL-SPEC-001202
  @verifies PPL-SPEC-001203
  @verifies PPL-SPEC-001204
  @verifies PPL-SPEC-001205
*/
bool
floating_profiles() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const auto saved = fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));
#if PPL_SUPPORTED_FLOAT
  okay = profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = profile<long double>() && okay;
#endif
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
  fpu_restore_rounding_direction(saved);
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001200
    @verifies PPL-SPEC-001202
    @verifies PPL-SPEC-001203
    @verifies PPL-SPEC-001204
    @verifies PPL-SPEC-001205 */
bool
three_coordinate_correlations() {
  const std::vector<std::vector<Linear>> systems{
    {{{1, 1, 0}, -1, 0}, {{0, 1, -1}, 2, 0}, {{0, 0, 1}, 0, 1}},
    {{{1, -1, 0}, 0, 1}, {{0, 1, 1}, -2, 1}, {{-1, 0, -1}, 1, 1}},
    {{{1, 1, 0}, 0, 1}, {{0, 1, 1}, 0, 1}, {{-1, 0, -1}, -1, 1}}};
  for (const auto& rows : systems) {
    for (unsigned cache = 0; cache != 3; ++cache) {
      const Set entry = M::model<mpq_class>(3, rows);
      for (unsigned mask = 0; mask != 8; ++mask) {
        const auto vars = selection(3, mask);
        const auto order = retained(3, mask);
        auto projected = make<mpq_class>(3, rows, cache);
        projected.remove_space_dimensions(vars);
        if (!M::matches(projected, M::project(entry, order))) {
          return false;
        }
        auto forgotten = make<mpq_class>(3, rows, cache);
        forgotten.unconstrain(vars);
        if (!M::matches(forgotten, M::forget(entry, order))) {
          return false;
        }
        auto reversed = order;
        std::reverse(reversed.begin(), reversed.end());
        Mapping mapping{reversed, {}};
        auto remapped = make<mpq_class>(3, rows, cache);
        remapped.map_space_dimensions(mapping);
        if (!M::matches(remapped, M::project(entry, reversed)) ||
            !mapping.protocol(3)) {
          return false;
        }
      }
      for (unsigned dest = 0; dest != 3; ++dest) {
        const auto vars = selection(3, 7U ^ (1U << dest));
        auto folded = make<mpq_class>(3, rows, cache);
        folded.fold_space_dimensions(vars, Variable(dest));
        if (!M::matches(folded,
                        M::folded(entry, retained(3, 1U << dest), dest))) {
          return false;
        }
        auto expanded = make<mpq_class>(3, rows, cache);
        expanded.expand_space_dimension(Variable(dest), 2);
        if (!M::matches(expanded, M::expanded(entry, dest, 2))) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001198
    @verifies PPL-SPEC-001199
    @verifies PPL-SPEC-001200
    @verifies PPL-SPEC-001201
    @verifies PPL-SPEC-001203
    @verifies PPL-SPEC-001204
    @verifies PPL-SPEC-001205 */
template <typename T>
bool
validation_precedes_mutation() {
  using Shape = Octagonal_Shape<T>;
  for (bool empty : {false, true}) {
    for (unsigned operation = 0; operation != 11; ++operation) {
      Shape value(2, empty ? EMPTY : UNIVERSE);
      const Set entry{2, O::observe(value).rows};
      bool rejected = false;
      try {
        Variables_Set vars;
        const Variable outside(2), inside(0);
        switch (operation) {
        case 0:
          vars.insert(outside);
          value.remove_space_dimensions(vars);
          break;
        case 1:
          value.remove_higher_space_dimensions(3);
          break;
        case 2:
          value.expand_space_dimension(outside, 0);
          break;
        case 3:
          value.expand_space_dimension(outside, 1);
          break;
        case 4:
          value.fold_space_dimensions(vars, outside);
          break;
        case 5:
          vars.insert(outside);
          value.fold_space_dimensions(vars, inside);
          break;
        case 6:
          vars.insert(inside);
          value.fold_space_dimensions(vars, inside);
          break;
        case 7:
          value.unconstrain(outside);
          break;
        case 8:
          vars.insert(outside);
          value.unconstrain(vars);
          break;
        case 9:
          value.add_space_dimensions_and_embed(
            std::numeric_limits<dimension_type>::max());
          break;
        default:
          value.add_space_dimensions_and_project(
            std::numeric_limits<dimension_type>::max());
          break;
        }
      } catch (const std::invalid_argument&) {
        rejected = operation < 9;
      } catch (const std::length_error&) {
        rejected = operation >= 9;
      }
      if (!rejected || !M::matches(value, entry)) {
        return false;
      }
    }
  }
  for (bool empty : {false, true}) {
    Shape value(2, empty ? EMPTY : UNIVERSE);
    const Set entry{2, O::observe(value).rows};
    bool rejected = false;
    try {
      value.expand_space_dimension(Variable(0), Shape::max_space_dimension());
    } catch (const std::length_error&) {
      rejected = true;
    }
    if (!rejected || !M::matches(value, entry)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001202
*/
struct Mapping_Failure {};

/*!
  @verifies PPL-SPEC-001202
*/
struct Throwing_Mapping : Mapping {
  unsigned stage;
  unsigned throw_at;
  mutable unsigned calls = 0;

  /*!
    @verifies PPL-SPEC-001202
  */
  bool
  has_empty_codomain() const {
    if (stage == 0) {
      throw Mapping_Failure();
    }
    return Mapping::has_empty_codomain();
  }

  /*!
    @verifies PPL-SPEC-001202
  */
  dimension_type
  max_in_codomain() const {
    if (stage == 1) {
      throw Mapping_Failure();
    }
    return Mapping::max_in_codomain();
  }

  /*!
    @verifies PPL-SPEC-001202
  */
  bool
  maps(dimension_type i, dimension_type& j) const {
    if (stage == 2 && calls++ == throw_at) {
      throw Mapping_Failure();
    }
    return Mapping::maps(i, j);
  }
};

/*! @verifies PPL-SPEC-001202 */
bool
mapping_exception_cleanup_and_retry() {
  const std::vector<Linear> rows{{{1, 1, 0}, -1, 0}, {{0, 1, -1}, 2, 0}};
  const auto original = make<mpq_class>(3, rows, 0);
  for (unsigned stage = 0; stage != 3; ++stage) {
    for (unsigned failure = 0; failure != (stage == 2 ? 4U : 1U); ++failure) {
      auto value = original;
      Throwing_Mapping mapping{{{2, 0, 1}, {}}, stage, failure, 0};
      bool propagated = false;
      try {
        value.map_space_dimensions(mapping);
      } catch (const Mapping_Failure&) {
        propagated = true;
      }
      if (!propagated ||
          mapping.inverse != std::vector<unsigned>({2, 0, 1})) {
        return false;
      }
      if (stage < 2 && !M::matches(value, M::model<mpq_class>(3, rows))) {
        return false;
      }
      value = original;
      Mapping recovery{{2, 0, 1}, {}};
      value.map_space_dimensions(recovery);
      if (!M::matches(value,
                      M::project(M::model<mpq_class>(3, rows), {2, 0, 1}))) {
        return false;
      }
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(rational_profile);
DO_TEST(integer_profiles);
DO_TEST(floating_profiles);
DO_TEST(three_coordinate_correlations);
DO_TEST(mapping_exception_cleanup_and_retry);
END_MAIN

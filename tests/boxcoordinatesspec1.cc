/* Box coordinate transformations against independent factor-index models.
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

#include "checked_test_conversions.hh"
#include "ppl_test.hh"
#include <algorithm>
#include <functional>
#include <stdexcept>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000961
  @verifies PPL-SPEC-000968
*/
struct Axis {
  int lower, upper;
  bool lower_open, upper_open, lower_infinite, upper_infinite, empty;
};

/*!
  @verifies PPL-SPEC-000961
  @verifies PPL-SPEC-000962
  @verifies PPL-SPEC-000963
  @verifies PPL-SPEC-000964
  @verifies PPL-SPEC-000965
  @verifies PPL-SPEC-000966
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-000968
*/
const Axis full{0, 0, true, true, true, true, false};
/*!
  @verifies PPL-SPEC-000961
  @verifies PPL-SPEC-000962
  @verifies PPL-SPEC-000963
  @verifies PPL-SPEC-000964
  @verifies PPL-SPEC-000965
  @verifies PPL-SPEC-000966
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-000968
*/
const Axis zero{0, 0, false, false, false, false, false};
/*!
  @verifies PPL-SPEC-000961
  @verifies PPL-SPEC-000962
  @verifies PPL-SPEC-000963
  @verifies PPL-SPEC-000964
  @verifies PPL-SPEC-000965
  @verifies PPL-SPEC-000966
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-000968
*/
const Axis alphabet[] = {full,
                         zero,
                         {-2, 1, false, false, false, false, false},
                         {-1, 2, true, false, false, false, false},
                         {0, 0, true, true, true, true, true},
                         {0, 1, true, true, true, false, false},
                         {-1, 0, false, true, false, true, false},
                         {-2, 1, false, true, false, false, false}};

/*!
  @verifies PPL-SPEC-000961
  @verifies PPL-SPEC-000962
  @verifies PPL-SPEC-000963
  @verifies PPL-SPEC-000964
  @verifies PPL-SPEC-000965
  @verifies PPL-SPEC-000966
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-000968
*/
struct Model {
  std::vector<Axis> factors;
  bool empty;
};

/*!
  @verifies PPL-SPEC-000961
  @verifies PPL-SPEC-000962
  @verifies PPL-SPEC-000963
  @verifies PPL-SPEC-000964
  @verifies PPL-SPEC-000965
  @verifies PPL-SPEC-000966
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-000968
*/
Rational_Interval
interval(const Axis& a) {
  Rational_Interval x(a.empty ? EMPTY : UNIVERSE);
  if (!a.empty) {
    if (!a.lower_infinite) {
      x.add_constraint(i_constraint(
        a.lower_open ? GREATER_THAN : GREATER_OR_EQUAL, a.lower));
    }
    if (!a.upper_infinite) {
      x.add_constraint(
        i_constraint(a.upper_open ? LESS_THAN : LESS_OR_EQUAL, a.upper));
    }
  }
  return x;
}

/*!
  @verifies PPL-SPEC-000961
  @verifies PPL-SPEC-000962
  @verifies PPL-SPEC-000963
  @verifies PPL-SPEC-000964
  @verifies PPL-SPEC-000965
  @verifies PPL-SPEC-000966
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-000968
*/
Rational_Box
box(const Model& m) {
  if (m.factors.empty()) {
    return Rational_Box(0, m.empty ? EMPTY : UNIVERSE);
  }
  Rational_Box result(m.factors.size());
  // Install nonempty factors before the one that makes the product empty.
  for (unsigned i = 0; i < m.factors.size(); ++i) {
    if (!m.factors[i].empty) {
      result.set_interval(Variable(i), interval(m.factors[i]));
    }
  }
  for (unsigned i = 0; i < m.factors.size(); ++i) {
    if (m.factors[i].empty) {
      result.set_interval(Variable(i), Rational_Interval(EMPTY));
      break;
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000961
  @verifies PPL-SPEC-000962
  @verifies PPL-SPEC-000963
  @verifies PPL-SPEC-000964
  @verifies PPL-SPEC-000965
  @verifies PPL-SPEC-000966
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-000968
*/
bool
matches(const Rational_Box& x, const Model& m) {
  if (!x.OK() || x.space_dimension() != m.factors.size() ||
      x.is_empty() != m.empty) {
    return false;
  }
  if (m.empty) {
    return true;
  }
  for (unsigned i = 0; i < m.factors.size(); ++i) {
    const Axis& a = m.factors[i];
    const Rational_Interval& v = x.get_interval(Variable(i));
    if (v.is_empty() || v.lower_is_boundary_infinity() != a.lower_infinite ||
        v.upper_is_boundary_infinity() != a.upper_infinite) {
      return false;
    }
    if (!a.lower_infinite &&
        (v.lower() != a.lower || v.lower_is_open() != a.lower_open)) {
      return false;
    }
    if (!a.upper_infinite &&
        (v.upper() != a.upper || v.upper_is_open() != a.upper_open)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000961
  @verifies PPL-SPEC-000962
  @verifies PPL-SPEC-000963
  @verifies PPL-SPEC-000964
  @verifies PPL-SPEC-000965
  @verifies PPL-SPEC-000966
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-000968
*/
std::vector<Model>
cases(unsigned maximum) {
  std::vector<Model> result{{{}, false}, {{}, true}};
  constexpr unsigned radix = sizeof(alphabet) / sizeof(alphabet[0]);
  unsigned count = 1;
  for (unsigned n = 1; n <= maximum; ++n) {
    count *= radix;
    for (unsigned k = 0; k < count; ++k) {
      Model m{{}, false};
      unsigned key = k;
      for (unsigned i = 0; i < n; ++i, key /= radix) {
        m.factors.push_back(alphabet[key % radix]);
        m.empty |= alphabet[key % radix].empty;
      }
      result.push_back(m);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000961
  @verifies PPL-SPEC-000962
  @verifies PPL-SPEC-000963
  @verifies PPL-SPEC-000964
  @verifies PPL-SPEC-000965
  @verifies PPL-SPEC-000966
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-000968
*/
Variables_Set
selected(unsigned mask, unsigned n) {
  Variables_Set vars;
  for (unsigned i = 0; i < n; ++i) {
    if (mask & (1U << i)) {
      vars.insert(Variable(i));
    }
  }
  return vars;
}

/*!
  @verifies PPL-SPEC-000964
  @verifies PPL-SPEC-000968
*/
Model
projected(const Model& input, unsigned removed) {
  Model result{{}, input.empty};
  for (unsigned i = 0; i < input.factors.size(); ++i) {
    if (!(removed & (1U << i))) {
      result.factors.push_back(input.factors[i]);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000968
*/
Axis
hull(Axis x, const Axis& y) {
  if (x.empty) {
    return y;
  }
  if (y.empty) {
    return x;
  }
  if (y.lower_infinite || (!x.lower_infinite && y.lower < x.lower)) {
    x.lower = y.lower;
    x.lower_open = y.lower_open;
    x.lower_infinite = y.lower_infinite;
  } else if (!x.lower_infinite && y.lower == x.lower) {
    x.lower_open &= y.lower_open;
  }
  if (y.upper_infinite || (!x.upper_infinite && y.upper > x.upper)) {
    x.upper = y.upper;
    x.upper_open = y.upper_open;
    x.upper_infinite = y.upper_infinite;
  } else if (!x.upper_infinite && y.upper == x.upper) {
    x.upper_open &= y.upper_open;
  }
  return x;
}

/*! @verifies PPL-SPEC-000961 */
bool
forgetting() {
  for (const Model& m : cases(3)) {
    const unsigned n = PPL_Test::checked_integer_cast<unsigned>(m.factors.size());
    for (unsigned mask = 0; mask < (1U << n); ++mask) {
      Model expected = m;
      for (unsigned i = 0; i < n; ++i) {
        if (mask & (1U << i)) {
          expected.factors[i] = full;
        }
      }
      for (bool classified : {false, true}) {
        Rational_Box x = box(m), singles = box(m);
        if (classified &&
            (x.is_empty() != m.empty || singles.is_empty() != m.empty)) {
          return false;
        }
        x.unconstrain(selected(mask, n));
        if (!matches(x, expected)) {
          return false;
        }
        for (unsigned i = 0; i < n; ++i) {
          if (mask & (1U << i)) {
            singles.unconstrain(Variable(i));
          }
        }
        if (!matches(singles, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000962 */
bool
extensions() {
  for (const Model& m : cases(3)) {
    for (unsigned added = 0; added <= 3; ++added) {
      Model embedded = m, zero_fixed = m;
      embedded.factors.insert(embedded.factors.end(), added, full);
      zero_fixed.factors.insert(zero_fixed.factors.end(), added, zero);
      Rational_Box x = box(m), y = box(m);
      x.add_space_dimensions_and_embed(added);
      y.add_space_dimensions_and_project(added);
      if (!matches(x, embedded) || !matches(y, zero_fixed)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000963 */
bool
concatenation() {
  const std::vector<Model> models = cases(2);
  for (const Model& a : models) {
    for (const Model& b : models) {
      for (unsigned classified = 0; classified < 4; ++classified) {
        Rational_Box x = box(a), y = box(b);
        Model expected = a;
        if (((classified & 1) && x.is_empty() != a.empty) ||
            ((classified & 2) && y.is_empty() != b.empty)) {
          return false;
        }
        expected.factors.insert(expected.factors.end(), b.factors.begin(),
                                b.factors.end());
        expected.empty |= b.empty;
        x.concatenate_assign(y);
        if (!matches(x, expected) || !matches(y, b)) {
          return false;
        }
      }
    }
  }
  for (const Model& a : models) {
    for (bool classified : {false, true}) {
      Rational_Box x = box(a);
      Model expected = a;
      if (classified && x.is_empty() != a.empty) {
        return false;
      }
      expected.factors.insert(expected.factors.end(), a.factors.begin(),
                              a.factors.end());
      x.concatenate_assign(x);
      if (!matches(x, expected)) {
        return false;
      }
    }
  }
  Model original{{alphabet[2]}, false};
  Rational_Box x = box(original);
  x.concatenate_assign(x);
  x.set_interval(Variable(0), Rational_Interval(7));
  return x.get_interval(Variable(1)) == interval(alphabet[2]);
}

/*! @verifies PPL-SPEC-000964 */
bool
selected_projection() {
  for (const Model& m : cases(3)) {
    const unsigned n = PPL_Test::checked_integer_cast<unsigned>(m.factors.size());
    for (unsigned mask = 0; mask < (1U << n); ++mask) {
      Rational_Box x = box(m);
      x.remove_space_dimensions(selected(mask, n));
      if (!matches(x, projected(m, mask))) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000965 */
bool
higher_projection() {
  for (const Model& m : cases(3)) {
    for (unsigned d = 0; d <= m.factors.size(); ++d) {
      for (bool classified : {false, true}) {
        Rational_Box x = box(m);
        if (classified && x.is_empty() != m.empty) {
          return false;
        }
        x.remove_higher_space_dimensions(d);
        Model expected = m;
        expected.factors.resize(d);
        if (!matches(x, expected)) {
          return false;
        }
      }
    }
  }
  // A retained empty factor also detects emptiness after truncation.
  for (unsigned d : {1U, 2U}) {
    Model m{{alphabet[4], alphabet[2], alphabet[3]}, true};
    Rational_Box x = box(m);
    x.remove_higher_space_dimensions(d);
    m.factors.resize(d);
    if (!matches(x, m)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000965
    @verifies PPL-SPEC-000966 */
bool
lazy_empty_projection_without_prior_observation() {
  for (unsigned n = 1; n <= 4; ++n) {
    for (unsigned empty = 0; empty < n; ++empty) {
      for (bool classified : {false, true}) {
        for (unsigned operation = 0; operation != 2; ++operation) {
          for (unsigned d = 0; d <= (operation == 0 ? n : 0); ++d) {
            Rational_Box value(n);
            for (unsigned i = 0; i < n; ++i) {
              Rational_Interval factor(i + 1);
              factor.join_assign(i + 2);
              value.set_interval(Variable(i), factor);
            }
            value.set_interval(Variable(empty), Rational_Interval(EMPTY));
            if (classified && !value.is_empty()) {
              return false;
            }
            if (operation == 0) {
              value.remove_higher_space_dimensions(d);
            } else {
              const Partial_Function empty_mapping;
              value.map_space_dimensions(empty_mapping);
            }
            if (value.space_dimension() != d || !value.is_empty() ||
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

/*! @verifies PPL-SPEC-000965
    @verifies PPL-SPEC-000966 */
bool
projection_cache_and_argument_boundaries() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      for (bool stale : {false, true}) {
        for (unsigned operation = 0; operation != 3; ++operation) {
          Rational_Box value(n, kind);
          Model expected{std::vector<Axis>(n, full), kind == EMPTY};
          if (stale && n != 0) {
            value = Rational_Box(n);
            if (kind == EMPTY) {
              value.set_interval(Variable(n - 1), Rational_Interval(EMPTY));
            } else {
              Rational_Interval factor(-2);
              factor.join_assign(4);
              value.set_interval(Variable(n - 1), factor);
              expected.factors[n - 1] = {-2,    4,     false, false,
                                         false, false, false};
            }
          }
          if (operation == 0) {
            value.remove_higher_space_dimensions(n);
          } else if (operation == 1) {
            bool rejected = false;
            try {
              value.remove_higher_space_dimensions(n + 1);
            } catch (const std::invalid_argument&) {
              rejected = true;
            }
            if (!rejected) {
              return false;
            }
          } else {
            const Partial_Function empty_mapping;
            value.map_space_dimensions(empty_mapping);
            expected.factors.clear();
          }
          if (!matches(value, expected)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000966
*/
struct Mapping {
  std::vector<int> image;
  mutable unsigned phase = 0, calls = 0;
  mutable bool valid = true;

  /*!
    @verifies PPL-SPEC-000966
  */
  bool
  has_empty_codomain() const {
    valid &= phase == 0;
    phase = 1;
    ++calls;
    return std::all_of(image.begin(), image.end(), [](int i) {
      return i < 0;
    });
  }

  /*!
    @verifies PPL-SPEC-000966
  */
  dimension_type
  max_in_codomain() const {
    valid &= phase == 1;
    phase = 2;
    ++calls;
    return *std::max_element(image.begin(), image.end());
  }

  /*!
    @verifies PPL-SPEC-000966
  */
  bool
  maps(dimension_type i, dimension_type& j) const {
    valid &= phase == 2 && i < image.size();
    ++calls;
    if (image[i] < 0) {
      return false;
    }
    j = image[i];
    return true;
  }
};

/*! @verifies PPL-SPEC-000966 */
bool
remapping() {
  for (const Model& m : cases(3)) {
    const unsigned n = PPL_Test::checked_integer_cast<unsigned>(m.factors.size());
    for (unsigned kept = 0; kept < (1U << n); ++kept) {
      std::vector<unsigned> order;
      for (unsigned i = 0; i < n; ++i) {
        if (kept & (1U << i)) {
          order.push_back(i);
        }
      }
      do {
        Mapping map{std::vector<int>(n, -1)};
        Partial_Function pfunc;
        Model expected{{}, m.empty};
        for (unsigned j = 0; j < order.size(); ++j) {
          map.image[order[j]] = j;
          pfunc.insert(order[j], j);
          expected.factors.push_back(m.factors[order[j]]);
        }
        Rational_Box x = box(m), y = box(m);
        x.map_space_dimensions(map);
        y.map_space_dimensions(pfunc);
        if (!matches(x, expected) || !matches(y, expected) || !map.valid) {
          return false;
        }
        if (n == 0 && map.calls != 0) {
          return false;
        }
        if (n != 0 && kept == 0 && map.calls != 1) {
          return false;
        }
      } while (std::next_permutation(order.begin(), order.end()));
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000967 */
bool
expansion() {
  for (const Model& m : cases(3)) {
    for (unsigned v = 0; v < m.factors.size(); ++v) {
      for (unsigned added = 0; added <= 3; ++added) {
        Model expected = m;
        expected.factors.insert(expected.factors.end(), added, m.factors[v]);
        Rational_Box x = box(m);
        x.expand_space_dimension(Variable(v), added);
        if (!matches(x, expected)) {
          return false;
        }
      }
    }
  }
  Model m{{alphabet[2]}, false};
  Rational_Box x = box(m);
  x.expand_space_dimension(Variable(0), 2);
  x.set_interval(Variable(1), Rational_Interval(7));
  return x.get_interval(Variable(0)) == interval(alphabet[2]) &&
         x.get_interval(Variable(2)) == interval(alphabet[2]);
}

/*! @verifies PPL-SPEC-000968 */
bool
folding() {
  for (const Model& m : cases(3)) {
    const unsigned n = PPL_Test::checked_integer_cast<unsigned>(m.factors.size());
    for (unsigned dest = 0; dest < n; ++dest) {
      for (unsigned mask = 0; mask < (1U << n); ++mask) {
        if (mask & (1U << dest)) {
          continue;
        }
        Model expected = m;
        for (unsigned i = 0; i < n; ++i) {
          if (mask & (1U << i)) {
            expected.factors[dest] =
              hull(expected.factors[dest], m.factors[i]);
          }
        }
        expected = projected(expected, mask);
        Rational_Box x = box(m);
        x.fold_space_dimensions(selected(mask, n), Variable(dest));
        if (!matches(x, expected)) {
          return false;
        }
      }
    }
  }
  // Tied extrema preserve a closed endpoint supplied by either alternative.
  const Axis open{-2, 1, true, true, false, false, false};
  const Axis lower_open{-2, 1, true, false, false, false, false};
  for (const Model& ties :
       std::vector<Model>{{{open, alphabet[2]}, false},
                          {{alphabet[2], open}, false},
                          {{lower_open, alphabet[7]}, false},
                          {{alphabet[7], lower_open}, false}}) {
    Rational_Box x = box(ties);
    x.fold_space_dimensions(selected(2, 2), Variable(0));
    if (!matches(x, Model{{alphabet[2]}, false})) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000961
    @verifies PPL-SPEC-000962
    @verifies PPL-SPEC-000963
    @verifies PPL-SPEC-000964
    @verifies PPL-SPEC-000965
    @verifies PPL-SPEC-000966
    @verifies PPL-SPEC-000967
    @verifies PPL-SPEC-000968 Checks a closed integer-endpoint profile against
   literal factor sequences. */
bool
closed_profile_coordinate_history() {
  using Closed_Box = Box<Integer_Interval>;
  auto check = [](const Closed_Box& value,
                  std::initializer_list<Axis> expected) {
    if (!value.OK() || value.is_empty() ||
        value.space_dimension() != expected.size() ||
        !value.is_topologically_closed()) {
      return false;
    }
    unsigned index = 0;
    for (const Axis& a : expected) {
      const auto& factor = value.get_interval(Variable(index++));
      if (factor.is_empty() ||
          factor.lower_is_boundary_infinity() != a.lower_infinite ||
          factor.upper_is_boundary_infinity() != a.upper_infinite) {
        return false;
      }
      if (!a.lower_infinite && (factor.lower() != a.lower ||
                                factor.lower_is_open() != a.lower_open)) {
        return false;
      }
      if (!a.upper_infinite && (factor.upper() != a.upper ||
                                factor.upper_is_open() != a.upper_open)) {
        return false;
      }
    }
    return true;
  };
  const Axis bounded = alphabet[2],
             seven{7, 7, false, false, false, false, false};
  const Axis wide{-2, 7, false, false, false, false, false};
  Integer_Interval donor(-2);
  donor.join_assign(1);
  Closed_Box value(2);
  value.set_interval(Variable(0), donor);
  value.set_interval(Variable(1), Integer_Interval(7));
  if (!check(value, {bounded, seven})) {
    return false;
  }
  value.add_space_dimensions_and_embed(1);
  if (!check(value, {bounded, seven, full})) {
    return false;
  }
  value.add_space_dimensions_and_project(1);
  if (!check(value, {bounded, seven, full, zero})) {
    return false;
  }
  value.unconstrain(Variable(1));
  if (!check(value, {bounded, full, full, zero})) {
    return false;
  }
  value.remove_space_dimensions(selected(6, 4));
  if (!check(value, {bounded, zero})) {
    return false;
  }
  value.expand_space_dimension(Variable(0), 2);
  if (!check(value, {bounded, zero, bounded, bounded})) {
    return false;
  }
  value.set_interval(Variable(2), Integer_Interval(7));
  if (!check(value, {bounded, zero, seven, bounded})) {
    return false;
  }
  value.fold_space_dimensions(selected(12, 4), Variable(0));
  if (!check(value, {wide, zero})) {
    return false;
  }
  Partial_Function mapping;
  mapping.insert(0, 1);
  mapping.insert(1, 0);
  value.map_space_dimensions(mapping);
  if (!check(value, {zero, wide})) {
    return false;
  }
  value.concatenate_assign(value);
  if (!check(value, {zero, wide, zero, wide})) {
    return false;
  }
  value.remove_higher_space_dimensions(3);
  if (!check(value, {zero, wide, zero})) {
    return false;
  }
  value.unconstrain(selected(2, 3));
  if (!check(value, {zero, full, zero}) || donor.lower() != -2 ||
      donor.upper() != 1) {
    return false;
  }
  Closed_Box empty(2, EMPTY);
  empty.remove_space_dimensions(selected(3, 2));
  return empty.space_dimension() == 0 && empty.is_empty();
}

/*!
  @verifies PPL-SPEC-000961
  @verifies PPL-SPEC-000962
  @verifies PPL-SPEC-000964
  @verifies PPL-SPEC-000965
  @verifies PPL-SPEC-000967
  @verifies PPL-SPEC-000968
*/
template <typename Exception, typename Operation>
bool
rejects(Rational_Box x, Operation operation) {
  const Rational_Box original = x;
  try {
    operation(x);
  } catch (const Exception&) {
    return x == original;
  }
  return false;
}

/*! @verifies PPL-SPEC-000961
    @verifies PPL-SPEC-000962
    @verifies PPL-SPEC-000964
    @verifies PPL-SPEC-000965
    @verifies PPL-SPEC-000967
    @verifies PPL-SPEC-000968 */
bool
rejected_arguments() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Rational_Box x(n, kind);
      const Variables_Set bad{Variable(n)};
      if (!rejects<std::invalid_argument>(x,
                                          [=](Rational_Box& y) {
                                            y.unconstrain(Variable(n));
                                          }) ||
          !rejects<std::invalid_argument>(x,
                                          [&](Rational_Box& y) {
                                            y.unconstrain(bad);
                                          }) ||
          !rejects<std::invalid_argument>(x,
                                          [&](Rational_Box& y) {
                                            y.remove_space_dimensions(bad);
                                          }) ||
          !rejects<std::invalid_argument>(x,
                                          [=](Rational_Box& y) {
                                            y.remove_higher_space_dimensions(
                                              n + 1);
                                          }) ||
          !rejects<std::invalid_argument>(x,
                                          [=](Rational_Box& y) {
                                            y.expand_space_dimension(
                                              Variable(n), 0);
                                          }) ||
          !rejects<std::invalid_argument>(x, [=](Rational_Box& y) {
            y.fold_space_dimensions(Variables_Set(), Variable(n));
          })) {
        return false;
      }
      if (n != 0) {
        const Variables_Set self(Variable(0));
        if (!rejects<std::invalid_argument>(x,
                                            [&](Rational_Box& y) {
                                              y.fold_space_dimensions(
                                                self, Variable(0));
                                            }) ||
            !rejects<std::invalid_argument>(x, [&](Rational_Box& y) {
              y.fold_space_dimensions(bad, Variable(0));
            })) {
          return false;
        }
        const dimension_type too_many =
          Rational_Box::max_space_dimension() - n + 1;
        if (!rejects<std::length_error>(x,
                                        [=](Rational_Box& y) {
                                          y.add_space_dimensions_and_embed(
                                            too_many);
                                        }) ||
            !rejects<std::length_error>(x,
                                        [=](Rational_Box& y) {
                                          y.add_space_dimensions_and_project(
                                            too_many);
                                        }) ||
            !rejects<std::length_error>(x, [=](Rational_Box& y) {
              y.expand_space_dimension(Variable(0), too_many);
            })) {
          return false;
        }
      }
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(forgetting);
DO_TEST(extensions);
DO_TEST(concatenation);
DO_TEST(selected_projection);
DO_TEST(higher_projection);
DO_TEST(lazy_empty_projection_without_prior_observation);
DO_TEST(projection_cache_and_argument_boundaries);
DO_TEST(remapping);
DO_TEST(expansion);
DO_TEST(folding);
DO_TEST(closed_profile_coordinate_history);
DO_TEST(rejected_arguments);
END_MAIN

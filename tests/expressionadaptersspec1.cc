/* Testing borrowed affine-expression views.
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
#include <vector>
#include <array>
#include <set>
#include <type_traits>
#include <utility>

namespace {

// Public expression views use bare coefficient slot zero for the constant.
// These oracles operate on literal small integer vectors, independently of
// the adapted expression's query implementation and storage representation.
/*!
  @verifies PPL-SPEC-001566
  @verifies PPL-SPEC-001567
  @verifies PPL-SPEC-001568
  @verifies PPL-SPEC-001569
  @verifies PPL-SPEC-001570
*/
using Adapter_Literal_Row = std::vector<int>;

/*!
  @verifies PPL-SPEC-001566
  @verifies PPL-SPEC-001567
  @verifies PPL-SPEC-001568
  @verifies PPL-SPEC-001569
  @verifies PPL-SPEC-001570
*/
Linear_Expression
adapter_literal_expression(const Adapter_Literal_Row& row,
                           Representation rep) {
  Linear_Expression result(Coefficient(row.at(0)), rep);
  result.set_space_dimension(row.size() - 1);
  for (dimension_type i = 1; i != row.size(); ++i) {
    result.set_coefficient(Variable(i - 1), Coefficient(row.at(i)));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001566
  @verifies PPL-SPEC-001567
  @verifies PPL-SPEC-001568
  @verifies PPL-SPEC-001569
  @verifies PPL-SPEC-001570
*/
int
adapter_literal_gcd(int a, int b) {
  if (a < 0) {
    a = -a;
  }
  if (b < 0) {
    b = -b;
  }
  while (b != 0) {
    const int remainder = a % b;
    a = b;
    b = remainder;
  }
  return a;
}

/*!
  @verifies PPL-SPEC-001566
  @verifies PPL-SPEC-001567
  @verifies PPL-SPEC-001568
  @verifies PPL-SPEC-001569
  @verifies PPL-SPEC-001570
*/
template <typename Adapter>
bool
adapter_matches_literal_queries(const Adapter& view,
                                const Adapter_Literal_Row& row,
                                Representation rep) {
  const dimension_type size = row.size();
  if (view.space_dimension() + 1 != size || view.representation() != rep ||
      view.inhomogeneous_term() != row.at(0)) {
    return false;
  }
  bool zero = true, homogeneous_zero = true;
  dimension_type last = 0;
  for (dimension_type i = 0; i != size; ++i) {
    if (view.get(i) != row.at(i)) {
      return false;
    }
    if (row.at(i) != 0) {
      zero = false;
      last = i;
      if (i != 0) {
        homogeneous_zero = false;
      }
    }
    if (i != 0 && (view.get(Variable(i - 1)) != row.at(i) ||
                   view.coefficient(Variable(i - 1)) != row.at(i))) {
      return false;
    }
  }
  if (view.is_zero() != zero ||
      view.all_homogeneous_terms_are_zero() != homogeneous_zero ||
      view.last_nonzero() != last) {
    return false;
  }
  for (dimension_type first = 0; first <= size; ++first) {
    for (dimension_type end = first; end <= size; ++end) {
      dimension_type zeroes = 0, first_nonzero = end, last_nonzero = end;
      int gcd = 0;
      for (dimension_type i = first; i != end; ++i) {
        if (row.at(i) == 0) {
          ++zeroes;
        } else {
          if (first_nonzero == end) {
            first_nonzero = i;
          }
          last_nonzero = i;
          gcd = adapter_literal_gcd(gcd, row.at(i));
        }
      }
      if (view.all_zeroes(first, end) != (zeroes == end - first) ||
          view.num_zeroes(first, end) != zeroes ||
          view.gcd(first, end) != gcd ||
          view.first_nonzero(first, end) != first_nonzero ||
          view.last_nonzero(first, end) != last_nonzero) {
        return false;
      }
      // Alternate variable masks include/exclude real nonzero support.
      for (unsigned parity : {0U, 1U}) {
        Variables_Set ignored;
        bool all_unignored_zero = true;
        for (dimension_type i = 1; i != size; ++i) {
          if ((i - 1) % 2 == parity) {
            ignored.insert(Variable(i - 1));
          }
        }
        for (dimension_type i = first; i != end; ++i) {
          if ((i == 0 || (i - 1) % 2 != parity) && row.at(i) != 0) {
            all_unignored_zero = false;
          }
        }
        if (view.all_zeroes_except(ignored, first, end) !=
            all_unignored_zero) {
          return false;
        }
      }
    }
  }
  Variables_Set zeros, nonzeros;
  for (dimension_type i = 1; i != size; ++i) {
    (row.at(i) == 0 ? zeros : nonzeros).insert(Variable(i - 1));
  }
  return view.all_zeroes(zeros) &&
         view.all_zeroes(nonzeros) == homogeneous_zero;
}

/*!
  @verifies PPL-SPEC-001566
  @verifies PPL-SPEC-001567
  @verifies PPL-SPEC-001568
  @verifies PPL-SPEC-001569
  @verifies PPL-SPEC-001570
*/
template <typename Adapter>
bool
adapter_exports_literal_copies(const Adapter& view,
                               const Adapter_Literal_Row& row) {
  Dense_Row dense(9);
  Sparse_Row sparse(9);
  dense[8] = 97;
  sparse[8] = -97;
  view.get_row(dense);
  view.get_row(sparse);
  if (!dense.OK() || !sparse.OK() || dense.size() != row.size() ||
      sparse.size() != row.size()) {
    return false;
  }
  for (dimension_type i = 0; i != row.size(); ++i) {
    if (dense.get(i) != row.at(i) || sparse.get(i) != row.at(i)) {
      return false;
    }
  }
  dense[0] += 11;
  sparse[0] -= 11;
  return view.inhomogeneous_term() == row.at(0);
}

/*!
  @verifies PPL-SPEC-001567
  @verifies PPL-SPEC-001568
  @verifies PPL-SPEC-001569
  @verifies PPL-SPEC-001570
*/
template <typename Adapter>
bool
adapter_matches_literal_comparisons(const Adapter& view,
                                    const Adapter_Literal_Row& row,
                                    Representation other_rep) {
  const Linear_Expression same = adapter_literal_expression(row, other_rep);
  Linear_Expression different(same);
  different.set_coefficient(Variable(0), same.coefficient(Variable(0)) + 1);
  if (!view.is_equal_to(same) || view.is_equal_to(different)) {
    return false;
  }
  Adapter_Literal_Row scaled(row);
  for (int& value : scaled) {
    value *= -2;
  }
  const Linear_Expression twice =
    adapter_literal_expression(scaled, other_rep);
  const dimension_type size = row.size();
  for (dimension_type first = 0; first <= size; ++first) {
    for (dimension_type end = first; end <= size; ++end) {
      const bool different_slot_is_present = first <= 1 && 1 < end;
      if (!view.is_equal_to(same, first, end) ||
          view.is_equal_to(different, first, end) ==
            different_slot_is_present ||
          !view.is_equal_to(twice, Coefficient(-2), Coefficient(1), first,
                            end) ||
          !view.is_equal_to(different, Coefficient(0), Coefficient(0), first,
                            end)) {
        return false;
      }
    }
  }
  Linear_Expression larger(same);
  larger.set_space_dimension(size);
  return !view.is_equal_to(larger);
}

/*! @verifies PPL-SPEC-001567
    @verifies PPL-SPEC-001568 */
bool
transparent_adapter_literal_ranges(Representation rep) {
  for (const Adapter_Literal_Row& row : {Adapter_Literal_Row{0},
                                         {13},
                                         {0, 0, 0, 0},
                                         {18, 0, -12, 0, 30, 0},
                                         {0, -6, 0, 15, 0, -21}}) {
    const Linear_Expression raw = adapter_literal_expression(row, rep);
    const Expression_Adapter_Transparent<Linear_Expression> view(raw);
    if (!adapter_matches_literal_queries(view, row, rep) || !raw.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001568 */
bool
transparent_adapter_literal_comparisons(Representation rep) {
  const Adapter_Literal_Row row = {18, 0, -12, 0, 30, 0};
  const Linear_Expression raw = adapter_literal_expression(row, rep);
  const Expression_Adapter_Transparent<Linear_Expression> view(raw);
  for (Representation other : {DENSE, SPARSE}) {
    if (!adapter_matches_literal_comparisons(view, row, other)) {
      return false;
    }
    Linear_Expression overlap =
      adapter_literal_expression({0, 7, 0, 5, 0, 3}, other);
    for (dimension_type first = 0; first <= 5; ++first) {
      for (dimension_type end = first; end <= 5; ++end) {
        if (view.have_a_common_variable(overlap, Variable(first),
                                        Variable(end))) {
          return false;
        }
      }
    }
    overlap.set_coefficient(Variable(1), 4);
    for (dimension_type first = 0; first <= 5; ++first) {
      for (dimension_type end = first; end <= 5; ++end) {
        if (view.have_a_common_variable(overlap, Variable(first),
                                        Variable(end)) !=
            (first <= 1 && 1 < end)) {
          return false;
        }
      }
    }
  }
  return raw.OK();
}

/*! @verifies PPL-SPEC-001566
    @verifies PPL-SPEC-001567 */
bool
transparent_adapter_live_rows(Representation rep) {
  Linear_Expression raw =
    adapter_literal_expression({18, 0, -12, 0, 30, 0}, rep);
  const Expression_Adapter_Transparent<Linear_Expression> view(raw);
  const Linear_Expression owned(view);
  if (!adapter_exports_literal_copies(view, {18, 0, -12, 0, 30, 0})) {
    return false;
  }
  raw.set_inhomogeneous_term(-7);
  raw.set_coefficient(Variable(1), 0);
  raw.set_coefficient(Variable(4), 9);
  if (!adapter_matches_literal_queries(view, {-7, 0, 0, 0, 30, 9}, rep) ||
      !adapter_exports_literal_copies(view, {-7, 0, 0, 0, 30, 9})) {
    return false;
  }
  raw.set_space_dimension(0);
  if (!adapter_matches_literal_queries(view, {-7}, rep) ||
      !adapter_exports_literal_copies(view, {-7})) {
    return false;
  }
  raw.set_space_dimension(3);
  return adapter_matches_literal_queries(view, {-7, 0, 0, 0}, rep) &&
         adapter_exports_literal_copies(view, {-7, 0, 0, 0}) &&
         owned.is_equal_to(
           adapter_literal_expression({18, 0, -12, 0, 30, 0}, rep)) &&
         raw.OK() && owned.OK();
}

/*! @verifies PPL-SPEC-001568
    @verifies PPL-SPEC-001569 */
bool
hidden_inhomogeneous_literal_ranges(Representation rep) {
  for (const Adapter_Literal_Row& row : {Adapter_Literal_Row{0},
                                         {13},
                                         {18, 0, 0, 0},
                                         {18, 0, -12, 0, 30, 0},
                                         {-7, -6, 0, 15, 0, -21}}) {
    const Linear_Expression raw = adapter_literal_expression(row, rep);
    const Expression_Hide_Inhomo<Linear_Expression> view(raw);
    Adapter_Literal_Row expected(row);
    expected.at(0) = 0;
    if (!adapter_matches_literal_queries(view, expected, rep) || !raw.OK()) {
      return false;
    }
  }
  const Linear_Expression raw =
    adapter_literal_expression({18, 0, -12, 0, 30, 0}, rep);
  const Expression_Hide_Inhomo<Linear_Expression> view(raw);
  for (Representation other : {DENSE, SPARSE}) {
    if (!adapter_matches_literal_comparisons(view, {0, 0, -12, 0, 30, 0},
                                             other) ||
        view.is_equal_to(raw)) {
      return false;
    }
  }
  return raw.OK();
}

/*! @verifies PPL-SPEC-001566
    @verifies PPL-SPEC-001567
    @verifies PPL-SPEC-001568
    @verifies PPL-SPEC-001569 */
bool
hidden_inhomogeneous_filters_and_rows(Representation rep) {
  Linear_Expression raw =
    adapter_literal_expression({18, 0, -12, 0, 30, 0}, rep);
  const Expression_Hide_Inhomo<Linear_Expression> view(raw);
  const std::array<std::set<dimension_type>, 4> inputs = {
    {{}, {0, 2, 4}, {1, 2, 3, 4, 5}, {0, 1, 2, 3, 4, 5}}};
  const std::array<std::set<dimension_type>, 4> expected = {
    {{}, {0}, {1, 3, 5}, {0, 1, 3, 5}}};
  for (std::size_t i = 0; i != inputs.size(); ++i) {
    auto selected = inputs.at(i);
    view.has_a_free_dimension_helper(selected);
    if (selected != expected.at(i)) {
      return false;
    }
  }
  const Linear_Expression owned(view);
  if (!adapter_exports_literal_copies(view, {0, 0, -12, 0, 30, 0})) {
    return false;
  }
  raw.set_inhomogeneous_term(-99);
  raw.set_coefficient(Variable(1), 0);
  raw.set_coefficient(Variable(4), 27);
  return adapter_matches_literal_queries(view, {0, 0, 0, 0, 30, 27}, rep) &&
         adapter_exports_literal_copies(view, {0, 0, 0, 0, 30, 27}) &&
         owned.is_equal_to(
           adapter_literal_expression({0, 0, -12, 0, 30, 0}, rep)) &&
         raw.inhomogeneous_term() == -99 && raw.OK() && owned.OK();
}

/*! @verifies PPL-SPEC-001567
    @verifies PPL-SPEC-001568
    @verifies PPL-SPEC-001570 */
bool
hidden_last_literal_rows(Representation rep) {
  for (bool hide : {false, true}) {
    for (const Adapter_Literal_Row& row : {Adapter_Literal_Row{0, -17, 17},
                                           {13, 0},
                                           {18, 0, -12, 0, 30, 17},
                                           {0, 0, -12, 0, 0, -17}}) {
      const Linear_Expression raw = adapter_literal_expression(row, rep);
      const Expression_Hide_Last<Linear_Expression> view(raw, hide);
      Adapter_Literal_Row expected(row);
      if (hide) {
        expected.pop_back();
      }
      if (!adapter_matches_literal_queries(view, expected, rep) ||
          !adapter_exports_literal_copies(view, expected) || !raw.OK()) {
        return false;
      }
      if (expected.size() > 1) {
        for (Representation other : {DENSE, SPARSE}) {
          if (!adapter_matches_literal_comparisons(view, expected, other)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001566
    @verifies PPL-SPEC-001567
    @verifies PPL-SPEC-001570 */
bool
hidden_last_borrowed_dimensions(Representation rep) {
  Linear_Expression raw =
    adapter_literal_expression({18, 0, -12, 0, 30, 17}, rep);
  const Expression_Hide_Last<Linear_Expression> view(raw, true);
  raw.set_coefficient(Variable(4), -99);
  if (!adapter_matches_literal_queries(view, {18, 0, -12, 0, 30}, rep)) {
    return false;
  }
  raw.set_space_dimension(7);
  // The formerly hidden slot becomes a visible variable after dimension
  // growth.
  if (!adapter_matches_literal_queries(view, {18, 0, -12, 0, 30, -99, 0},
                                       rep) ||
      !adapter_exports_literal_copies(view, {18, 0, -12, 0, 30, -99, 0})) {
    return false;
  }
  raw.set_space_dimension(1);
  if (!adapter_matches_literal_queries(view, {18}, rep)) {
    return false;
  }
  raw.set_inhomogeneous_term(0);
  // The whole-row query uses zero; range searches use their end sentinel.
  return view.is_zero() && view.all_homogeneous_terms_are_zero() &&
         view.last_nonzero() == 0 && view.all_zeroes(0, 1) &&
         view.num_zeroes(0, 1) == 1 && view.gcd(0, 1) == 0 &&
         view.first_nonzero(0, 1) == 1 && view.last_nonzero(0, 1) == 1 &&
         adapter_exports_literal_copies(view, {0}) && raw.OK();
}

/*! @verifies PPL-SPEC-001567
    @verifies PPL-SPEC-001568
    @verifies PPL-SPEC-001569
    @verifies PPL-SPEC-001570 */
bool
composed_generator_views_literal_payloads(Representation rep) {
  const Variable A(0), B(1), C(2);
  Linear_Expression numerator(6 * A - 9 * C);
  numerator.set_representation(rep);
  const Generator p = point(numerator, 5, rep);
  const Grid_Generator gp = grid_point(numerator, 5, rep);
  const Grid_Generator step = parameter(numerator, 5, rep);
  const Adapter_Literal_Row expected = {0, 6, 0, -9};
  for (Representation other : {DENSE, SPARSE}) {
    if (!adapter_matches_literal_queries(p.expression(), expected, rep) ||
        !adapter_matches_literal_queries(gp.expression(), expected, rep) ||
        !adapter_matches_literal_queries(step.expression(), expected, rep) ||
        !adapter_matches_literal_comparisons(p.expression(), expected,
                                             other) ||
        !adapter_matches_literal_comparisons(gp.expression(), expected,
                                             other) ||
        !adapter_matches_literal_comparisons(step.expression(), expected,
                                             other)) {
      return false;
    }
  }
  return adapter_exports_literal_copies(p.expression(), expected) &&
         adapter_exports_literal_copies(gp.expression(), expected) &&
         adapter_exports_literal_copies(step.expression(), expected) &&
         p.divisor() == 5 && gp.divisor() == 5 && step.divisor() == 5 &&
         p.coefficient(B) == 0 && p.OK() && gp.OK() && step.OK();
}

#define ADAPTER_LITERAL_GROUPS(prefix, rep)                                  \
/*! @verifies PPL-SPEC-001567
    @verifies PPL-SPEC-001568 */ \
  bool prefix##_transparent_adapter_literal_ranges() {                       \
    return transparent_adapter_literal_ranges(rep);                          \
  }                                                                          \
/*! @verifies PPL-SPEC-001568 */ \
  bool prefix##_transparent_adapter_literal_comparisons() {                  \
    return transparent_adapter_literal_comparisons(rep);                     \
  }                                                                          \
/*! @verifies PPL-SPEC-001566
    @verifies PPL-SPEC-001567 */ \
  bool prefix##_transparent_adapter_live_rows() {                            \
    return transparent_adapter_live_rows(rep);                               \
  }                                                                          \
/*! @verifies PPL-SPEC-001568
    @verifies PPL-SPEC-001569 */ \
  bool prefix##_hidden_inhomogeneous_literal_ranges() {                      \
    return hidden_inhomogeneous_literal_ranges(rep);                         \
  }                                                                          \
/*! @verifies PPL-SPEC-001566
    @verifies PPL-SPEC-001567
    @verifies PPL-SPEC-001568
    @verifies PPL-SPEC-001569 */ \
  bool prefix##_hidden_inhomogeneous_filters_and_rows() {                    \
    return hidden_inhomogeneous_filters_and_rows(rep);                       \
  }                                                                          \
/*! @verifies PPL-SPEC-001567
    @verifies PPL-SPEC-001568
    @verifies PPL-SPEC-001570 */ \
  bool prefix##_hidden_last_literal_rows() {                                 \
    return hidden_last_literal_rows(rep);                                    \
  }                                                                          \
/*! @verifies PPL-SPEC-001566
    @verifies PPL-SPEC-001567
    @verifies PPL-SPEC-001570 */ \
  bool prefix##_hidden_last_borrowed_dimensions() {                          \
    return hidden_last_borrowed_dimensions(rep);                             \
  }                                                                          \
/*! @verifies PPL-SPEC-001567
    @verifies PPL-SPEC-001568
    @verifies PPL-SPEC-001569
    @verifies PPL-SPEC-001570 */ \
  bool prefix##_composed_generator_views_literal_payloads() {                \
    return composed_generator_views_literal_payloads(rep);                   \
  }

ADAPTER_LITERAL_GROUPS(dense, DENSE)
ADAPTER_LITERAL_GROUPS(sparse, SPARSE)
#undef ADAPTER_LITERAL_GROUPS

// Enumerate ordered support independently of the adapter's iterators.
/*!
  @verifies PPL-SPEC-001566
  @verifies PPL-SPEC-001567
  @verifies PPL-SPEC-001569
  @verifies PPL-SPEC-001570
*/
template <typename View>
bool
literal_iteration(const View& view, const Adapter_Literal_Row& row) {
  auto cursor = view.begin();
  for (dimension_type i = 1; i < row.size(); ++i) {
    if (row.at(i) == 0) {
      continue;
    }
    if (cursor == view.end() || cursor.variable().id() != i - 1 ||
        *cursor != row.at(i)) {
      return false;
    }
    ++cursor;
  }
  if (cursor != view.end()) {
    return false;
  }
  for (dimension_type v = 0; v < row.size(); ++v) {
    dimension_type i = v + 1;
    while (i < row.size() && row.at(i) == 0) {
      ++i;
    }
    const auto bound = view.lower_bound(Variable(v));
    if (i == row.size()) {
      if (bound != view.end()) {
        return false;
      }
    } else if (bound == view.end() || bound.variable().id() != i - 1 ||
               *bound != row.at(i)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001566
    @verifies PPL-SPEC-001567
    @verifies PPL-SPEC-001569
    @verifies PPL-SPEC-001570 */
bool
borrowed_copies_and_visible_iterators() {
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression raw = adapter_literal_expression({7, 0, -3, 0, 5}, rep);
    const Expression_Adapter_Transparent<Linear_Expression> full(raw);
    const auto full_copy(full);
    const Expression_Hide_Inhomo<Linear_Expression> homogeneous(raw);
    const Expression_Hide_Last<Expression_Hide_Inhomo<Linear_Expression>>
      prefix(raw, true);
    const Expression_Hide_Last<Expression_Hide_Inhomo<Linear_Expression>>
      whole(raw, false);
    const Expression_Hide_Last<Linear_Expression> affine_whole(raw, false);
    if (&full.inner() != &raw || &homogeneous.inner() != &raw ||
        &prefix.inner().inner() != &raw ||
        !literal_iteration(full, {7, 0, -3, 0, 5}) ||
        !literal_iteration(full_copy, {7, 0, -3, 0, 5}) ||
        !literal_iteration(homogeneous, {0, 0, -3, 0, 5}) ||
        !literal_iteration(prefix, {0, 0, -3, 0}) ||
        !literal_iteration(whole, {0, 0, -3, 0, 5}) ||
        !literal_iteration(affine_whole, {7, 0, -3, 0, 5})) {
      return false;
    }
    raw.set_coefficient(Variable(0), 11);
    raw.set_representation(rep == DENSE ? SPARSE : DENSE);
    if (!literal_iteration(full_copy, {7, 11, -3, 0, 5}) ||
        !literal_iteration(prefix, {0, 11, -3, 0}) ||
        full_copy.representation() == rep) {
      return false;
    }
    raw.set_space_dimension(1);
    if (!literal_iteration(prefix, {0}) || prefix.begin() != prefix.end()) {
      return false;
    }
    raw.set_space_dimension(0);
    if (!literal_iteration(full, {7}) ||
        !literal_iteration(homogeneous, {0})) {
      return false;
    }
    // The hidden-last view is deliberately not used after this zero resize.
  }
  return true;
}

/*! @verifies PPL-SPEC-001570 */
bool
homogeneous_comparison_matches_literal_lexicographic_order() {
  const std::vector<Adapter_Literal_Row> rows = {
    {0, 0},     {19, 0},   {0, 0, 0, 0}, {0, -3},   {0, 5},
    {0, 0, -2}, {0, 0, 7}, {0, 3, -4},   {0, 3, 8}, {0, 3, 0, -9}};
  for (Representation xr : {DENSE, SPARSE}) {
    for (Representation yr : {DENSE, SPARSE}) {
      for (const auto& x : rows) {
        for (const auto& y : rows) {
          int expected = 0;
          for (dimension_type i = 1; i < std::max(x.size(), y.size()); ++i) {
            const int a = i < x.size() ? x.at(i) : 0;
            const int b = i < y.size() ? y.at(i) : 0;
            if (a != b) {
              expected = a < b ? -2 : 2;
              break;
            }
          }
          // Arbitrary hidden coefficients and differing constants are
          // ignored.
          auto xx = x, yy = y;
          xx.push_back(47);
          yy.push_back(-53);
          const Linear_Expression rx = adapter_literal_expression(xx, xr);
          const Linear_Expression ry = adapter_literal_expression(yy, yr);
          const Expression_Hide_Last<Linear_Expression> vx(rx, true),
            vy(ry, true);
          if (compare(vx, vy) != expected || compare(vy, vx) != -expected) {
            return false;
          }
          const Linear_Expression ux = adapter_literal_expression(x, xr);
          const Linear_Expression uy = adapter_literal_expression(y, yr);
          if (compare(Expression_Hide_Last<Linear_Expression>(ux, false),
                      Expression_Hide_Last<Linear_Expression>(uy, false)) !=
              expected) {
            return false;
          }
        }
      }
    }
  }
  return true;
}


template <typename T>
concept Has_Borrowed_Expression = requires(T&& value) {
  std::forward<T>(value).expression();
};
template <typename T>
concept Has_Borrowed_Coefficient = requires(T&& value) {
  std::forward<T>(value).coefficient(Variable(0));
};
template <typename T>
concept Has_Borrowed_Constant = requires(T&& value) {
  std::forward<T>(value).inhomogeneous_term();
};
template <typename T>
concept Has_Borrowed_Divisor = requires(T&& value) {
  std::forward<T>(value).divisor();
};
template <typename T>
concept Has_Expression_Lower_Bound = requires(T&& value) {
  std::forward<T>(value).lower_bound(Variable(0));
};
template <typename T>
concept Has_Minimized_Constraints = requires(T&& value) {
  std::forward<T>(value).minimized_constraints();
};
template <typename T>
concept Has_Minimized_Generators = requires(T&& value) {
  std::forward<T>(value).minimized_generators();
};
template <typename T>
concept Has_Minimized_Congruences = requires(T&& value) {
  std::forward<T>(value).minimized_congruences();
};
template <typename T>
concept Has_Expression_Begin = requires(T&& value) {
  std::forward<T>(value).begin();
};

template <typename T>
constexpr bool owner_expression_is_borrowed_from_lvalues =
  Has_Borrowed_Expression<T&> && Has_Borrowed_Expression<const T&>
  && !Has_Borrowed_Expression<T> && !Has_Borrowed_Expression<const T>;

template <typename T>
constexpr bool owner_coefficient_is_borrowed_from_lvalues =
  Has_Borrowed_Coefficient<T&> && Has_Borrowed_Coefficient<const T&>
  && !Has_Borrowed_Coefficient<T> && !Has_Borrowed_Coefficient<const T>;

/*! Checks owner lifetime restrictions while admitting temporary views.
    @verifies PPL-SPEC-001566
    @verifies PPL-SPEC-001567
    @verifies PPL-SPEC-000076
    @verifies PPL-SPEC-000081
    @verifies PPL-SPEC-000107
    @verifies PPL-SPEC-000147
    @verifies PPL-SPEC-000190
    @verifies PPL-SPEC-000229
    @verifies PPL-SPEC-001250
    @verifies PPL-SPEC-001327
    @verifies PPL-SPEC-000926
*/
bool
borrowed_access_requires_a_live_lvalue_owner() {
  static_assert(owner_expression_is_borrowed_from_lvalues<Constraint>);
  static_assert(owner_expression_is_borrowed_from_lvalues<Congruence>);
  static_assert(owner_expression_is_borrowed_from_lvalues<Generator>);
  static_assert(owner_expression_is_borrowed_from_lvalues<Grid_Generator>);
  static_assert(owner_coefficient_is_borrowed_from_lvalues<Constraint>);
  static_assert(owner_coefficient_is_borrowed_from_lvalues<Congruence>);
  static_assert(owner_coefficient_is_borrowed_from_lvalues<Generator>);
  static_assert(owner_coefficient_is_borrowed_from_lvalues<Grid_Generator>);
  static_assert(owner_coefficient_is_borrowed_from_lvalues<Linear_Expression>);
  static_assert(owner_coefficient_is_borrowed_from_lvalues<
                  Linear_Form<Rational_Interval>>);
  static_assert(Has_Borrowed_Constant<const Linear_Expression&>);
  static_assert(!Has_Borrowed_Constant<Linear_Expression>);
  static_assert(!Has_Borrowed_Constant<const Linear_Expression>);
  static_assert(!Has_Borrowed_Constant<Constraint>);
  static_assert(!Has_Borrowed_Constant<Congruence>);
  static_assert(!Has_Borrowed_Constant<Linear_Form<Rational_Interval>>);
  static_assert(Has_Borrowed_Divisor<const Generator&>);
  static_assert(Has_Borrowed_Divisor<const Grid_Generator&>);
  static_assert(!Has_Borrowed_Divisor<Generator>);
  static_assert(!Has_Borrowed_Divisor<const Generator>);
  static_assert(!Has_Borrowed_Divisor<Grid_Generator>);
  static_assert(!Has_Borrowed_Divisor<const Grid_Generator>);
  static_assert(Has_Expression_Lower_Bound<const Linear_Expression&>);
  static_assert(!Has_Expression_Lower_Bound<Linear_Expression>);
  static_assert(!Has_Expression_Lower_Bound<const Linear_Expression>);
  using Full = Expression_Adapter_Transparent<Linear_Expression>;
  using Homogeneous = Expression_Hide_Inhomo<Linear_Expression>;
  using Hidden = Expression_Hide_Last<Linear_Expression>;
  static_assert(std::is_constructible_v<Full, const Linear_Expression&>);
  static_assert(!std::is_constructible_v<Full, Linear_Expression&&>);
  static_assert(!std::is_constructible_v<Full, const Linear_Expression&&>);
  static_assert(!std::is_constructible_v<Homogeneous, Linear_Expression&&>);
  static_assert(!std::is_constructible_v<Hidden, Linear_Expression&&, bool>);
  static_assert(Has_Borrowed_Coefficient<Full>);
  static_assert(Has_Borrowed_Coefficient<Homogeneous>);
  static_assert(Has_Borrowed_Coefficient<Hidden>);
  static_assert(Has_Minimized_Constraints<const C_Polyhedron&>);
  static_assert(!Has_Minimized_Constraints<C_Polyhedron>);
  static_assert(!Has_Minimized_Generators<NNC_Polyhedron>);
  static_assert(!Has_Minimized_Congruences<Grid>);
  // Grid extraction returns an independent value, so rvalues remain admitted.
  static_assert(Has_Minimized_Constraints<Grid>);
  static_assert(Has_Expression_Begin<const Linear_Expression&>);
  static_assert(!Has_Expression_Begin<Linear_Expression>);
  const Variable A(0);
  const Constraint constraint = A >= 0;
  if (constraint.expression().coefficient(A) != 1 ||
      constraint.expression().inhomogeneous_term() != 0) {
    return false;
  }
  // Range-for keeps its temporary owner alive and calls begin on an lvalue.
  Coefficient sum = 0;
  for (const auto& coefficient : Linear_Expression(2*A + 3)) {
    sum += coefficient;
  }
  return sum == 2;
}

} // namespace

BEGIN_MAIN
DO_TEST(dense_transparent_adapter_literal_ranges);
DO_TEST(dense_transparent_adapter_literal_comparisons);
DO_TEST(dense_transparent_adapter_live_rows);
DO_TEST(dense_hidden_inhomogeneous_literal_ranges);
DO_TEST(dense_hidden_inhomogeneous_filters_and_rows);
DO_TEST(dense_hidden_last_literal_rows);
DO_TEST(dense_hidden_last_borrowed_dimensions);
DO_TEST(dense_composed_generator_views_literal_payloads);
DO_TEST(sparse_transparent_adapter_literal_ranges);
DO_TEST(sparse_transparent_adapter_literal_comparisons);
DO_TEST(sparse_transparent_adapter_live_rows);
DO_TEST(sparse_hidden_inhomogeneous_literal_ranges);
DO_TEST(sparse_hidden_inhomogeneous_filters_and_rows);
DO_TEST(sparse_hidden_last_literal_rows);
DO_TEST(sparse_hidden_last_borrowed_dimensions);
DO_TEST(sparse_composed_generator_views_literal_payloads);
DO_TEST(borrowed_copies_and_visible_iterators);
DO_TEST(borrowed_access_requires_a_live_lvalue_owner);
DO_TEST(homogeneous_comparison_matches_literal_lexicographic_order);
END_MAIN

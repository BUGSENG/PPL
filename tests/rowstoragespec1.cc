/* Internal coefficient-row contracts.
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
#include <algorithm>
#include <array>
#include <concepts>
#include <iterator>
#include <limits>
#include <numeric>
#include <ranges>
#include <sstream>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000286
  @verifies PPL-SPEC-000293
  @verifies PPL-SPEC-000294
  @verifies PPL-SPEC-000296
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000298
  @verifies PPL-SPEC-000302
  @verifies PPL-SPEC-000303
*/
using Values = std::vector<long>;

/*!
  @verifies PPL-SPEC-000293
  @verifies PPL-SPEC-000294
  @verifies PPL-SPEC-000296
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000298
  @verifies PPL-SPEC-000302
*/
template <typename Row>
Row
row_from(const Values& values) {
  Row row(values.size());
  for (dimension_type i = 0; i != row.size(); ++i) {
    if (values[i] != 0) {
      row.insert(i, Coefficient(values[i]));
    }
  }
  return row;
}

/*!
  @verifies PPL-SPEC-000286
  @verifies PPL-SPEC-000293
  @verifies PPL-SPEC-000294
  @verifies PPL-SPEC-000296
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000298
  @verifies PPL-SPEC-000302
  @verifies PPL-SPEC-000303
*/
template <typename Row>
bool
matches(const Row& row, const Values& values) {
  if (!row.OK() || row.size() != values.size()) {
    return false;
  }
  for (dimension_type i = 0; i != row.size(); ++i) {
    if (row.get(i) != values[i] || row[i] != values[i]) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000284
  @verifies PPL-SPEC-000285
  @verifies PPL-SPEC-000286
  @verifies PPL-SPEC-000287
  @verifies PPL-SPEC-000288
*/
Values
prefix(const Values& values, std::size_t size) {
  Values result(size, 0);
  std::copy_n(values.begin(), std::min(size, values.size()), result.begin());
  return result;
}

/*!
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000298
  @verifies PPL-SPEC-000299
*/
Values
combination(const Values& left, const Values& right, long c1, long c2,
            std::size_t start, std::size_t end) {
  Values result(left);
  for (std::size_t i = start; i != end; ++i) {
    result[i] = c1 * left[i] + c2 * (i < right.size() ? right[i] : 0);
  }
  return result;
}

/*! Checks raw row sizes, zeroes and storage limits.
    @verifies PPL-SPEC-000281 Checks raw empty/vector meaning without affine
   fields.
    @verifies PPL-SPEC-000282 Checks dense zero construction and reserved
   slots.
    @verifies PPL-SPEC-000283 Checks sparse logical size versus stored count.
*/
bool
zero_construction_and_extent() {
  Dense_Row dense;
  Sparse_Row sparse;
  if (!matches(dense, {}) || !matches(sparse, {}) ||
      dense.begin() != dense.end() || sparse.begin() != sparse.end()) {
    return false;
  }
  for (dimension_type size :
       {dimension_type(0), dimension_type(1), dimension_type(7)}) {
    Dense_Row d(size, size + 4);
    Sparse_Row s(size, 0);
    if (!matches(d, Values(size)) || !matches(s, Values(size)) ||
        s.num_stored_elements() != 0 || s.begin() != s.end()) {
      return false;
    }
    const memory_size_type expected = (size + 4) * sizeof(Coefficient);
    if (d.external_memory_in_bytes() != expected) {
      return false;
    }
  }
  const dimension_type extent = Sparse_Row::max_size() + 2;
  Sparse_Row logically_large(extent);
  return Dense_Row::max_size() ==
           std::numeric_limits<std::size_t>::max() / sizeof(Coefficient) &&
         Sparse_Row::max_size() == CO_Tree::max_size() &&
         logically_large.size() == extent &&
         logically_large.num_stored_elements() == 0 &&
         logically_large.get(extent - 1) == 0 && logically_large.OK();
}

/*! Checks that standard range distances count stored positions.
    @verifies PPL-SPEC-000283 Checks sparse range distances independently of
   logical width, including explicit zeroes and empty support.
*/
bool
sparse_range_distances_count_stored_entries() {
  static_assert(!std::ranges::sized_range<Sparse_Row>);
  static_assert(!std::ranges::sized_range<const Sparse_Row>);
  Sparse_Row row(8);
  const auto matches_count = [&row](dimension_type count) {
    return row.size() == 8 && row.num_stored_elements() == count
      && std::ranges::empty(std::as_const(row)) == (count == 0)
      && std::ranges::distance(row) == static_cast<std::ptrdiff_t>(count)
      && std::ranges::distance(std::as_const(row))
           == static_cast<std::ptrdiff_t>(count);
  };
  if (!matches_count(0)) {
    return false;
  }
  row.insert(2, Coefficient(3));
  row.insert(7, Coefficient(4));
  if (!matches_count(2)) {
    return false;
  }
  row.insert(5, Coefficient(0));
  if (!matches_count(3)) {
    return false;
  }
  row.reset(2);
  return matches_count(2);
}

/*! Checks owning copies and exact storage conversion.
    @verifies PPL-SPEC-000284 Checks sized/capacity/cross-storage copy
   independence.
    @verifies PPL-SPEC-000285 Checks assignments and value-preserving owner
   swaps.
*/
bool
copies_assignments_and_row_swaps() {
  const Values values = {2, 0, -3, 0, 5};
  Dense_Row d = row_from<Dense_Row>(values);
  Sparse_Row s = row_from<Sparse_Row>(values);
  s.insert(1, Coefficient(0));
  Dense_Row dc(d), dc_capacity(d, 9), from_sparse(s);
  Sparse_Row sc(s), sc_capacity(s, 0), from_dense(d);
  for (dimension_type n = 0; n != 8; ++n) {
    Dense_Row dd(d, n, n + 2), ds(s, n, n + 2);
    Sparse_Row sd(d, n, n + 2), ss(s, n, n + 2);
    const Values expected = prefix(values, n);
    if (!matches(dd, expected) || !matches(ds, expected) ||
        !matches(sd, expected) || !matches(ss, expected)) {
      return false;
    }
  }
  d[0] = -7;
  s.insert(4, Coefficient(-6));
  if (!matches(dc, values) || !matches(dc_capacity, values) ||
      !matches(from_sparse, values) || !matches(sc, values) ||
      !matches(sc_capacity, values) || !matches(from_dense, values)) {
    return false;
  }
  Dense_Row assigned(1);
  Sparse_Row sparse_assigned(2);
  if (&(assigned = sc) != &assigned ||
      &(sparse_assigned = dc) != &sparse_assigned ||
      !matches(assigned, values) || !matches(sparse_assigned, values)) {
    return false;
  }
  if (&(assigned = assigned) != &assigned ||
      &(sparse_assigned = sparse_assigned) != &sparse_assigned) {
    return false;
  }
  Dense_Row rvalue_dense(std::move(std::as_const(dc)));
  Sparse_Row rvalue_sparse(std::move(std::as_const(sc)));
  if (!matches(dc, values) || !matches(sc, values) ||
      !matches(rvalue_dense, values) || !matches(rvalue_sparse, values)) {
    return false;
  }
  Dense_Row other_dense = row_from<Dense_Row>({-1, 4});
  Sparse_Row other_sparse = row_from<Sparse_Row>({6, 0, -2});
  swap(assigned, other_dense);
  swap(sparse_assigned, other_sparse);
  if (!matches(assigned, {-1, 4}) || !matches(other_dense, values) ||
      !matches(sparse_assigned, {6, 0, -2}) ||
      !matches(other_sparse, values)) {
    return false;
  }
  swap(assigned, sparse_assigned);
  if (!matches(assigned, {6, 0, -2}) || !matches(sparse_assigned, {-1, 4})) {
    return false;
  }
  swap(sparse_assigned, assigned);
  assigned.m_swap(assigned);
  sparse_assigned.m_swap(sparse_assigned);
  std::vector<Dense_Row> rows;
  rows.push_back(assigned);
  rows.push_back(other_dense);
  iter_swap(rows.begin(), rows.begin() + 1);
  return matches(assigned, {-1, 4}) && matches(sparse_assigned, {6, 0, -2}) &&
         matches(rows[0], values) && matches(rows[1], {-1, 4});
}

/*! Checks growth/shrink value retention and borrowed coefficient access.
    @verifies PPL-SPEC-000286 Checks dense resizing, capacity reuse and zero
   regrowth.
    @verifies PPL-SPEC-000287 Checks sparse resize erasure and implicit zero
   growth.
    @verifies PPL-SPEC-000288 Checks const reads and owner-borrowed mutable
   slots.
*/
bool
resizing_and_indexed_values() {
  const Values original = {2, 0, -3, 4, 0};
  for (dimension_type n = 0; n != 8; ++n) {
    Dense_Row d = row_from<Dense_Row>(original);
    Sparse_Row s = row_from<Sparse_Row>(original);
    s.insert(4, Coefficient(0));
    d.resize(n, 10);
    s.resize(n);
    Values expected = prefix(original, n);
    if (!matches(d, expected) || !matches(s, expected)) {
      return false;
    }
    const Coefficient* const stable = n ? &d[0] : nullptr;
    d.expand_within_capacity(9);
    s.expand_within_capacity(9);
    expected.resize(9, 0);
    if (!matches(d, expected) || !matches(s, expected) ||
        (n && &d[0] != stable)) {
      return false;
    }
    d.shrink(0);
    s.shrink(0);
    d.expand_within_capacity(3);
    s.expand_within_capacity(3);
    if (!matches(d, {0, 0, 0}) || !matches(s, {0, 0, 0}) ||
        s.num_stored_elements() != 0) {
      return false;
    }
    Coefficient& borrowed = d[1];
    borrowed = 7;
    const Sparse_Row& const_sparse = s;
    if (const_sparse[2] != 0 || const_sparse.get(1) != 0 ||
        s.num_stored_elements() != 0) {
      return false;
    }
    Coefficient& sparse_borrowed = s[1];
    sparse_borrowed = -7;
    if (&borrowed != &d[1] || &sparse_borrowed != &s[1] ||
        !matches(d, {0, 7, 0}) || !matches(s, {0, -7, 0}) ||
        s.num_stored_elements() != 1) {
      return false;
    }
    d.resize(0, 0);
    if (d.external_memory_in_bytes() != 0 || !matches(d, {})) {
      return false;
    }
  }
  return true;
}

/*! Checks position and stored-support traversal.
    @verifies PPL-SPEC-000289 Checks dense bidirectional and const iterator
   semantics.
    @verifies PPL-SPEC-000290 Checks sparse stored zeroes and row-owned end
   sentinels.
*/
bool
iterator_sequences_and_cached_ends() {
  Dense_Row d = row_from<Dense_Row>({2, 0, -3, 0, 5});
  Dense_Row::iterator unbound;
  Dense_Row::const_iterator const_unbound;
  if (!unbound.OK() || !const_unbound.OK()) {
    return false;
  }
  unbound = d.begin();
  const_unbound = unbound;
  if (const_unbound.index() != 0 || *const_unbound != 2) {
    return false;
  }
  auto i = d.begin();
  auto old = i++;
  if (old.index() != 0 || i.index() != 1 || &++i != &i || i.index() != 2) {
    return false;
  }
  old = i--;
  if (old.index() != 2 || i.index() != 1 || &--i != &i || i.index() != 0) {
    return false;
  }
  *i = -4;
  const Dense_Row& const_dense = d;
  const Values expected = {-4, 0, -3, 0, 5};
  dimension_type at = 0;
  for (auto c = const_dense.begin(); c != const_dense.end(); ++c, ++at) {
    if (c.index() != at || *c != expected[at]) {
      return false;
    }
  }
  if (at != d.size() || d.end().index() != d.size() ||
      std::distance(const_dense.begin(), const_dense.end()) != 5) {
    return false;
  }
  at = d.size();
  for (auto r = std::make_reverse_iterator(const_dense.end());
       r != std::make_reverse_iterator(const_dense.begin()); ++r) {
    if (*r != expected[--at]) {
      return false;
    }
  }
  Sparse_Row s = row_from<Sparse_Row>({0, 2, 0, -3, 0, 5});
  s.insert(2, Coefficient(0));
  const std::vector<dimension_type> keys = {1, 2, 3, 5};
  const auto& mutable_end = s.end();
  const Sparse_Row& const_sparse = s;
  const auto& const_end = const_sparse.cend();
  at = 0;
  for (auto c = const_sparse.cbegin(); c != const_end; ++c, ++at) {
    if (at >= keys.size() || c.index() != keys[at] || *c != s.get(keys[at])) {
      return false;
    }
  }
  if (at != keys.size()) {
    return false;
  }
  auto last = s.end();
  --last;
  if (last.index() != 5 || *last != 5) {
    return false;
  }
  s.insert(0, Coefficient(7));
  if (mutable_end != s.end() || const_end != const_sparse.cend()) {
    return false;
  }
  s.reset(1);
  s.clear();
  if (s.begin() != mutable_end || const_sparse.cbegin() != const_end) {
    return false;
  }
  Sparse_Row other = row_from<Sparse_Row>({4, 0, -2});
  s.m_swap(other);
  return mutable_end == s.end() && const_end == const_sparse.cend() &&
         s.begin() != mutable_end && other.begin() == other.end();
}

/*! Checks hint-independent searches and captured scalar insertion.
    @verifies PPL-SPEC-000291 Checks every key/hint combination without zero
   insertion.
    @verifies PPL-SPEC-000292 Checks borrowed-entry insertion through sparse
   growth.
*/
bool
searches_hints_and_aliased_insertions() {
  Dense_Row d = row_from<Dense_Row>({0, 2, 0, -3, 0, 5});
  Sparse_Row s = row_from<Sparse_Row>({0, 2, 0, -3, 0, 5});
  s.insert(2, Coefficient(0));
  const std::vector<dimension_type> keys = {1, 2, 3, 5};
  for (dimension_type index = 0; index <= d.size(); ++index) {
    const auto found = std::lower_bound(keys.begin(), keys.end(), index);
    const dimension_type expected = found == keys.end() ? s.size() : *found;
    const Dense_Row& cd = d;
    const Sparse_Row& cs = s;
    for (dimension_type hint = 0; hint <= d.size(); ++hint) {
      auto di = d.lower_bound(d.lower_bound(hint), index);
      auto dc = cd.lower_bound(cd.lower_bound(hint), index);
      auto si = s.lower_bound(s.lower_bound(hint), index);
      auto sc = cs.lower_bound(cs.lower_bound(hint), index);
      if (di.index() != index || dc.index() != index ||
          (si == s.end() ? s.size() : si.index()) != expected ||
          (sc == cs.end() ? cs.size() : sc.index()) != expected) {
        return false;
      }
      if (index < d.size()) {
        if (d.find(d.lower_bound(hint), index).index() != index ||
            cd.find(cd.lower_bound(hint), index).index() != index) {
          return false;
        }
        const bool stored =
          std::binary_search(keys.begin(), keys.end(), index);
        auto sm = s.find(s.lower_bound(hint), index);
        auto so = cs.find(cs.lower_bound(hint), index);
        if ((sm != s.end()) != stored || (so != cs.end()) != stored ||
            (stored && (sm.index() != index || so.index() != index))) {
          return false;
        }
      }
    }
  }
  if (s.num_stored_elements() != 4) {
    return false;
  }
  d.insert(d.begin(), 0, d[5]);
  d.insert(4, d[3]);
  if (!matches(d, {5, 2, 0, -3, -3, 5})) {
    return false;
  }
  for (dimension_type index = 0; index != 20; ++index) {
    Sparse_Row target(24);
    target.insert(22, Coefficient(7));
    for (dimension_type k = 0; k != index; ++k) {
      target.insert(k, Coefficient(k % 3 + 1));
    }
    const Coefficient& borrowed = target.get(22);
    auto inserted = index % 2 ? target.insert(index, borrowed)
                              : target.insert(target.end(), index, borrowed);
    if (inserted.index() != index || *inserted != 7 || target.get(22) != 7) {
      return false;
    }
    const dimension_type stored = target.num_stored_elements();
    target.insert(target.begin(), index, target.get(index));
    if (target.num_stored_elements() != stored || target.get(index) != 7) {
      return false;
    }
    target.insert(index);
    if (target.get(index) != 7) {
      return false;
    }
  }
  return true;
}

/*! Checks all reset windows and clear size preservation.
    @verifies PPL-SPEC-000293 Checks indexed/iterator/range/suffix reset
   semantics.
*/
bool
reset_windows_and_successors() {
  const Values input = {2, 0, -3, 4, 0, -5};
  for (dimension_type first = 0; first <= input.size(); ++first) {
    for (dimension_type last = first; last <= input.size(); ++last) {
      Dense_Row d = row_from<Dense_Row>(input);
      Sparse_Row s = row_from<Sparse_Row>(input);
      s.insert(1, Coefficient(0));
      Values expected = input;
      std::fill(expected.begin() + first, expected.begin() + last, 0);
      d.reset(first, last);
      auto returned = s.reset(s.lower_bound(first), s.lower_bound(last));
      auto wanted = s.lower_bound(last);
      if (!matches(d, expected) || !matches(s, expected) ||
          returned != wanted) {
        return false;
      }
    }
  }
  for (dimension_type i = 0; i != input.size(); ++i) {
    Dense_Row d = row_from<Dense_Row>(input);
    Sparse_Row s = row_from<Sparse_Row>(input);
    Values expected = input;
    expected[i] = 0;
    auto next = d.reset(d.find(i));
    s.reset(i);
    if (next.index() != i + 1 || !matches(d, expected) ||
        !matches(s, expected)) {
      return false;
    }
    s = row_from<Sparse_Row>(input);
    s.reset_after(i);
    std::fill(expected.begin() + i, expected.end(), 0);
    if (!matches(s, expected)) {
      return false;
    }
  }
  Dense_Row d = row_from<Dense_Row>(input);
  Sparse_Row s = row_from<Sparse_Row>(input);
  d.clear();
  s.clear();
  return matches(d, Values(input.size())) &&
         matches(s, Values(input.size())) && s.num_stored_elements() == 0;
}

/*! Checks raw coordinate renumbering and coefficient exchange.
    @verifies PPL-SPEC-000294 Checks all insertion/deletion coordinate
   associations.
    @verifies PPL-SPEC-000295 Checks indexed/iterator swaps and fast sparse
   relocation.
*/
bool
shifts_deletions_and_coefficient_swaps() {
  const Values input = {2, 0, -3, 0, 5};
  for (dimension_type at = 0; at <= input.size(); ++at) {
    for (dimension_type n = 0; n != 4; ++n) {
      Dense_Row d = row_from<Dense_Row>(input);
      d.resize(d.size(), 12);
      Sparse_Row s = row_from<Sparse_Row>(input);
      auto watched = s.find(4);
      d.add_zeroes_and_shift(n, at);
      s.add_zeroes_and_shift(n, at);
      Values expected = input;
      expected.insert(expected.begin() + at, n, 0);
      if (!matches(d, expected) || !matches(s, expected) || *watched != 5 ||
          watched.index() != (4 >= at ? 4 + n : 4)) {
        return false;
      }
      for (dimension_type erased = 0; erased < expected.size(); ++erased) {
        Dense_Row dd(d);
        Sparse_Row ss(s);
        Values remaining = expected;
        remaining.erase(remaining.begin() + erased);
        dd.delete_element_and_shift(erased);
        ss.delete_element_and_shift(erased);
        if (!matches(dd, remaining) || !matches(ss, remaining)) {
          return false;
        }
      }
    }
  }
  for (dimension_type i = 0; i < input.size(); ++i) {
    for (dimension_type j = 0; j < input.size(); ++j) {
      Dense_Row d = row_from<Dense_Row>(input);
      Sparse_Row s = row_from<Sparse_Row>(input);
      Values expected = input;
      std::swap(expected[i], expected[j]);
      d.swap_coefficients(i, j);
      s.swap_coefficients(i, j);
      if (!matches(d, expected) || !matches(s, expected)) {
        return false;
      }
      d.swap_coefficients(d.find(i), d.find(j));
      if (!matches(d, input)) {
        return false;
      }
    }
  }
  Sparse_Row s = row_from<Sparse_Row>({0, 0, -3, 0, 5});
  auto moved = s.find(2);
  s.fast_swap(1, moved);
  if (moved.index() != 1 || *moved != -3 || !matches(s, {0, -3, 0, 0, 5})) {
    return false;
  }
  s.swap_coefficients(s.find(1), s.find(4));
  return matches(s, {0, 5, 0, 0, -3});
}

/*! Checks positive-GCD normalization without reversing sign.
    @verifies PPL-SPEC-000296 Checks independent raw-vector GCD quotients.
*/
bool
normalization_matches_integer_gcd() {
  const std::vector<Values> cases = {
    {},      {0},       {0, 0, 0}, {-6, 0, 9}, {0, -12, -18, 0},
    {-1, 0}, {6, 4, 3}, {0, 7, 0}};
  for (const Values& input : cases) {
    long gcd = 0;
    for (long value : input) {
      gcd = std::gcd(gcd, value);
    }
    Values expected = input;
    if (gcd) {
      for (long& value : expected) {
        value /= gcd;
      }
    }
    Dense_Row d = row_from<Dense_Row>(input);
    Sparse_Row s = row_from<Sparse_Row>(input);
    if (!input.empty()) {
      s.insert(0, Coefficient(input[0]));
    }
    d.normalize();
    s.normalize();
    if (!matches(d, expected) || !matches(s, expected)) {
      return false;
    }
    d.normalize();
    s.normalize();
    if (!matches(d, expected) || !matches(s, expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000297
*/
struct Keep {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient&) const {
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Product {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& a, const Coefficient& b) const {
    a *= b;
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Zero {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& a) const {
    a = 0;
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Sum {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& a, const Coefficient& b) const {
    a += b;
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Difference {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& a, const Coefficient& b) const {
    a -= b;
  }
};

/* @verifies PPL-SPEC-000297 */
struct Negate {
  /* @verifies PPL-SPEC-000297 */
  void
  operator()(Coefficient& a) const {
    neg_assign(a);
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Copy {
  /*! \brief
    Copy a coefficient through the row-copy callback.

    \param[out] a
    Destination coefficient.

    \param b
    Source coefficient to assign.

    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& a, const Coefficient& b) const {
    a = b;
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Copy_Negated {
  /*!
    @verifies PPL-SPEC-000297
  */
  void
  operator()(Coefficient& a, const Coefficient& b) const {
    neg_assign(a, b);
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
template <typename Row>
bool
callback_vectors() {
  const Values left = {2, 0, -3, 0, 5, 0}, right = {0, 4, 3, 0, -2, 6};
  Row a = row_from<Row>(left), b = row_from<Row>(right);
  Values expected(left.size());
  for (std::size_t i = 0; i < left.size(); ++i) {
    expected[i] = left[i] * right[i];
  }
  a.combine_needs_first(b, Zero(), Product());
  if (!matches(a, expected) || !matches(b, right)) {
    return false;
  }
  a = row_from<Row>(left);
  a.combine_needs_second(b, Sum(), Copy());
  if (!matches(a, combination(left, right, 1, 1, 0, left.size()))) {
    return false;
  }
  a = row_from<Row>(left);
  a.combine(b, Keep(), Difference(), Copy_Negated());
  if (!matches(a, combination(left, right, 1, -1, 0, left.size()))) {
    return false;
  }
  a = row_from<Row>(left);
  a.combine_needs_first(a, Zero(), Product());
  for (std::size_t i = 0; i < left.size(); ++i) {
    expected[i] = left[i] * left[i];
  }
  if (!matches(a, expected)) {
    return false;
  }
  a = row_from<Row>(left);
  a.combine(a, Keep(), Difference(), Copy_Negated());
  if (!matches(a, Values(left.size()))) {
    return false;
  }
  a = row_from<Row>(left);
  a.combine_needs_second(a, Sum(), Copy());
  return matches(a, combination(left, left, 1, 1, 0, left.size()));
}

/*! Checks pointwise callback algebra independent of sparse support.
    @verifies PPL-SPEC-000297 Checks products, sums, differences and supported
   self histories.
*/
bool
callback_combinations_match_vectors() {
  return callback_vectors<Dense_Row>() && callback_vectors<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-000298
  @verifies PPL-SPEC-000299
*/
template <typename Left, typename Right>
bool
linear_combination_vectors() {
  const Values left = {2, 0, -3, 5, 0, 1}, right = {0, 4, 3, 0, -2, 6};
  for (const auto& scalars :
       std::array<std::pair<long, long>, 8>{{{1, 1},
                                             {1, -1},
                                             {1, 3},
                                             {2, 1},
                                             {2, -1},
                                             {-2, 3},
                                             {-1, -2},
                                             {3, -2}}}) {
    const Coefficient c1(scalars.first), c2(scalars.second);
    Left a = row_from<Left>(left);
    const Right b = row_from<Right>(right);
    linear_combine(a, b, c1, c2);
    if (!matches(a, combination(left, right, scalars.first, scalars.second, 0,
                                left.size())) ||
        !matches(b, right)) {
      return false;
    }
    for (dimension_type start = 0; start <= left.size(); ++start) {
      for (dimension_type end = start; end <= left.size(); ++end) {
        Left ranged = row_from<Left>(left);
        linear_combine(ranged, b, c1, c2, start, end);
        if (!matches(ranged, combination(left, right, scalars.first,
                                         scalars.second, start, end)) ||
            !matches(b, right)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! Checks whole and windowed exact row arithmetic.
    @verifies PPL-SPEC-000298 Checks four storage pairings and scalar
   optimization cases.
    @verifies PPL-SPEC-000299 Checks every half-open window and unchanged
   outer values.
*/
bool
linear_combinations_match_independent_vectors() {
  if (!linear_combination_vectors<Dense_Row, Dense_Row>() ||
      !linear_combination_vectors<Dense_Row, Sparse_Row>() ||
      !linear_combination_vectors<Sparse_Row, Dense_Row>() ||
      !linear_combination_vectors<Sparse_Row, Sparse_Row>()) {
    return false;
  }
  const Values left = {1, 0, -2, 7}, right = {2, 3};
  Dense_Row d = row_from<Dense_Row>(left);
  Sparse_Row s = row_from<Sparse_Row>(left);
  Dense_Row dd = row_from<Dense_Row>(right);
  Sparse_Row ss = row_from<Sparse_Row>(right);
  linear_combine(d, ss, Coefficient(1), Coefficient(3));
  linear_combine(s, dd, Coefficient(1), Coefficient(3));
  const Values expected = combination(left, right, 1, 3, 0, left.size());
  if (!matches(d, expected) || !matches(s, expected)) {
    return false;
  }
  Dense_Row self = row_from<Dense_Row>(left);
  self.linear_combine(self, Coefficient(1), Coefficient(3));
  if (!matches(self, combination(left, left, 1, 3, 0, left.size()))) {
    return false;
  }
  Dense_Row de;
  Sparse_Row se;
  Dense_Row de2;
  Sparse_Row se2;
  de.linear_combine(de2, Coefficient(2), Coefficient(3));
  se.linear_combine(se2, Coefficient(2), Coefficient(3));
  return matches(de, {}) && matches(se, {});
}

/*! Checks coefficient-vector equality and reloadable row formats.
    @verifies PPL-SPEC-000300 Checks sizes, storage pairings and explicit zero
   equality.
    @verifies PPL-SPEC-000301 Checks dense ASCII replacement and
   malformed-token outcomes.
    @verifies PPL-SPEC-000302 Checks sparse stored-entry round trips and
   ordinary malformed tokens.
*/
bool
equality_and_ascii_round_trips() {
  const std::vector<Values> cases = {{}, {0}, {2, 0, -3, 0, 5}, {0, 0, 0}};
  for (const Values& values : cases) {
    Dense_Row d = row_from<Dense_Row>(values);
    Sparse_Row s = row_from<Sparse_Row>(values);
    if (!values.empty()) {
      s.insert(0, Coefficient(values[0]));
    }
    Dense_Row roomy(d, d.size() + 3);
    if (!(d == roomy) || d != roomy || !(d == s) || !(s == d) || d != s ||
        s != d) {
      return false;
    }
    Dense_Row extended(d, d.size() + 1, d.size() + 2);
    if (extended == d || !(extended != s) || s == extended) {
      return false;
    }
    std::ostringstream dense_data, sparse_data;
    d.ascii_dump(dense_data);
    s.ascii_dump(sparse_data);
    Dense_Row loaded_d(7);
    Sparse_Row loaded_s(7);
    std::istringstream dense_input(dense_data.str() + "tail"),
      sparse_input(sparse_data.str() + "tail");
    if (!loaded_d.ascii_load(dense_input) ||
        !loaded_s.ascii_load(sparse_input) || !matches(loaded_d, values) ||
        !matches(loaded_s, values) ||
        loaded_s.num_stored_elements() != s.num_stored_elements()) {
      return false;
    }
    std::string tail;
    if (!(dense_input >> tail) || tail != "tail" || !(sparse_input >> tail) ||
        tail != "tail") {
      return false;
    }
    std::ostringstream repeated_d, repeated_s;
    loaded_d.ascii_dump(repeated_d);
    loaded_s.ascii_dump(repeated_s);
    if (repeated_d.str() != dense_data.str() ||
        repeated_s.str() != sparse_data.str()) {
      return false;
    }
  }
  for (const char* invalid :
       {"", "wrong 2 1 2", "size", "size 2 1", "size 1 nope", "size -0"}) {
    Dense_Row d;
    std::istringstream input(invalid);
    if (d.ascii_load(input)) {
      return false;
    }
    std::istringstream retry("size 2 0 -3 trailing");
    if (!d.ascii_load(retry) || !matches(d, {0, -3})) {
      return false;
    }
  }
  for (const char* invalid :
       {"", "wrong 2", "size", "size 2 wrong 0", "size 2 elements",
        "size 2 elements 1 [", "size 2 elements 1 [ 1 wrong 2",
        "size 2 elements 1 [ 1 ]= nope",
        "size 2 elements 2 [ 1 ]= 2 [ 1 ]= 3"}) {
    Sparse_Row s;
    std::istringstream input(invalid);
    if (s.ascii_load(input)) {
      return false;
    }
    std::istringstream retry("size 2 elements 1 [ 1 ]= -3 trailing");
    if (!s.ascii_load(retry) || !matches(s, {0, -3})) {
      return false;
    }
  }
  return true;
}

/*! Checks structural and memory accounting observations.
    @verifies PPL-SPEC-000303 Checks accounting identities and current-storage
   arguments.
*/
bool
invariants_and_memory_accounting() {
  Dense_Row d(3, 8);
  d[0] = 2;
  d[2] = -3;
  Sparse_Row s(d);
  const Values expected = {2, 0, -3};
  memory_size_type limbs = 0;
  for (dimension_type i = 0; i < d.size(); ++i) {
    limbs += external_memory_in_bytes(d[i]);
  }
  if (!d.OK(3) ||
      d.external_memory_in_bytes() != 8 * sizeof(Coefficient) + limbs) {
    return false;
  }
  for (dimension_type alleged :
       {dimension_type(0), dimension_type(3), dimension_type(20)}) {
    if (d.external_memory_in_bytes(alleged) != d.external_memory_in_bytes() ||
        d.total_memory_in_bytes(alleged) != d.total_memory_in_bytes() ||
        s.external_memory_in_bytes(alleged) != s.external_memory_in_bytes() ||
        s.total_memory_in_bytes(alleged) != s.total_memory_in_bytes() ||
        !s.OK(alleged)) {
      return false;
    }
  }
  return d.total_memory_in_bytes() ==
           sizeof(d) + d.external_memory_in_bytes() &&
         s.total_memory_in_bytes() ==
           sizeof(s) + s.external_memory_in_bytes() &&
         matches(d, expected) && matches(s, expected);
}

/*! @verifies PPL-SPEC-000302 Checks sparse key bounds, zero extents and
    stored-zero/last-key controls without requiring failed-load rollback. */
bool
sparse_reload_rejects_keys_outside_extent() {
  for (const char* record :
       {"size 1 elements 1 [ 1 ]= 7", "size 1 elements 1 [ 2 ]= 7",
        "size 0 elements 1 [ 0 ]= 7",
        "size 2 elements 2 [ 0 ]= -3 [ 2 ]= 7"}) {
    Sparse_Row target = row_from<Sparse_Row>({2, 0, -1});
    std::istringstream input(record);
    if (target.ascii_load(input)) {
      return false;
    }
  }
  for (dimension_type dimension : {dimension_type(0), dimension_type(3)}) {
    Sparse_Row target = row_from<Sparse_Row>({2, 0, -1});
    std::istringstream input("size " + std::to_string(dimension) +
                             " elements 0 trailing");
    std::string trailing;
    if (!target.ascii_load(input) || !matches(target, Values(dimension, 0)) ||
        target.num_stored_elements() != 0 || !(input >> trailing) ||
        trailing != "trailing") {
      return false;
    }
  }
  Sparse_Row target = row_from<Sparse_Row>({2, 0, -1});
  std::istringstream input("size 3 elements 2 [ 0 ]= 0 [ 2 ]= -3 trailing");
  std::string trailing;
  return target.ascii_load(input) && matches(target, {0, 0, -3}) &&
         target.num_stored_elements() == 2 && (input >> trailing) &&
         trailing == "trailing";
}

/*! @verifies PPL-SPEC-000298 Checks dense self combinations use entry values.
    @verifies PPL-SPEC-000299 Checks self windows and untouched outer entries.
 */
bool
dense_self_combinations_preserve_entry_values() {
  const Values entry{5, 0, -2, 3};
  for (const auto& factors : std::array<std::pair<long, long>, 7>{
         {{2, 1}, {2, -1}, {2, 3}, {-2, 3}, {1, 1}, {1, -1}, {1, 3}}}) {
    const Coefficient first(factors.first), second(factors.second);
    Dense_Row whole = row_from<Dense_Row>(entry);
    whole.linear_combine(whole, first, second);
    if (!matches(whole, combination(entry, entry, factors.first,
                                    factors.second, 0, entry.size()))) {
      return false;
    }
    for (const auto& window :
         std::array<std::pair<dimension_type, dimension_type>, 3>{
           {{0, 4}, {1, 3}, {2, 2}}}) {
      Dense_Row result = row_from<Dense_Row>(entry);
      linear_combine(result, result, first, second, window.first,
                     window.second);
      if (!matches(result,
                   combination(entry, entry, factors.first, factors.second,
                               window.first, window.second))) {
        return false;
      }
    }
  }
  Dense_Row empty;
  empty.linear_combine(empty, Coefficient(2), Coefficient(3));
  return matches(empty, {});
}

/*! @verifies PPL-SPEC-000298 Checks shorter dense donors have a zero tail,
    while stored sparse target entries in that tail are still scaled. */
bool
mixed_short_donors_scale_sparse_tails() {
  const Values entry{1, 0, -2, 7, 0};
  for (const Values& donor :
       {Values{}, Values{2, 3}, Values{2, 3, 0, -1, 0}}) {
    const Dense_Row source = row_from<Dense_Row>(donor);
    for (long factor : {1, 2, -2}) {
      Sparse_Row result = row_from<Sparse_Row>(entry);
      result.insert(4, Coefficient(0));
      linear_combine(result, source, Coefficient(factor), Coefficient(3));
      if (!matches(result,
                   combination(entry, donor, factor, 3, 0, entry.size())) ||
          !matches(source, donor)) {
        return false;
      }
    }
  }
  Sparse_Row empty;
  const Dense_Row donor;
  linear_combine(empty, donor, Coefficient(2), Coefficient(3));
  return matches(empty, {}) && matches(donor, {});
}

/*! @verifies PPL-SPEC-000297 Checks self cancellation visits every initial
    sparse entry without depending on whether result zeroes remain stored. */
bool
sparse_second_callbacks_preserve_self_entries() {
  for (const Values& entry : {Values{}, Values{0, 1, 0, 0, 2}, Values{3}}) {
    Sparse_Row result = row_from<Sparse_Row>(entry);
    if (!entry.empty()) {
      result.insert(0, Coefficient(entry[0]));
    }
    result.combine_needs_second(result, Difference(), Copy_Negated());
    if (!matches(result, Values(entry.size(), 0))) {
      return false;
    }
    result = row_from<Sparse_Row>(entry);
    result.combine_needs_second(result, Sum(), Copy());
    if (!matches(result, combination(entry, entry, 1, 1, 0, entry.size()))) {
      return false;
    }
  }
  const Values left{1, 0, 2, 0}, right{0, 3, 2, -1};
  Sparse_Row result = row_from<Sparse_Row>(left);
  const Sparse_Row source = row_from<Sparse_Row>(right);
  result.combine_needs_second(source, Difference(), Copy_Negated());
  return matches(result, combination(left, right, 1, -1, 0, left.size())) &&
         matches(source, right);
}


/*!
  @verifies PPL-SPEC-000294
*/
bool
bulk_coordinate_removal_matches_vector_erasure() {
  const Values values = {-128, 0, -1, 0, 127, 3, -7};
  for (dimension_type size = 0; size <= values.size(); ++size) {
    const Values input(values.begin(), values.begin() + size);
    for (unsigned mask = 0; mask < (1U << size); ++mask) {
      std::vector<dimension_type> map(size, not_a_dimension()), kept;
      Values expected(input);
      for (dimension_type i = size; i-- > 0;) {
        if (mask & (1U << i)) expected.erase(expected.begin() + i);
      }
      for (dimension_type i = 0; i < size; ++i) {
        if (!(mask & (1U << i))) {
          map[i] = kept.size();
          kept.push_back(i);
        }
      }
      for (bool stored_zeroes : {false, true}) {
        Dense_Row dense = row_from<Dense_Row>(input);
        dense.resize(size, size + 17);
        const auto* address = size == 0 ? nullptr : &dense[0];
        Sparse_Row sparse = row_from<Sparse_Row>(input);
        if (stored_zeroes) {
          for (dimension_type i = 0; i < size; ++i) {
            if (input[i] == 0) sparse.insert(i, Coefficient(0));
          }
        }
        std::vector<dimension_type> stored;
        for (dimension_type i = 0; i < kept.size(); ++i) {
          if (sparse.find(kept[i]) != sparse.end()) stored.push_back(i);
        }
        dense.erase_and_reindex(map, expected.size());
        sparse.erase_and_reindex(map, expected.size());
        if (!matches(dense, expected) || !matches(sparse, expected)
            || sparse.num_stored_elements() != stored.size()) return false;
        auto e = sparse.begin();
        for (auto i : stored) {
          if (e == sparse.end() || e.index() != i || *e != expected[i])
            return false;
          ++e;
        }
        if (e != sparse.end()) return false;
        dense.resize(size);
        Values grown(expected);
        grown.resize(size, 0);
        if (!matches(dense, grown)
            || (size != 0 && &dense[0] != address)) return false;
      }
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-000298
*/
bool dense_sparse_equal_extent_combinations() {
  for (const Values& left : {Values{}, Values{1, 0, -2, 3, 0}}) {
    const Values right = left.empty() ? Values{} : Values{0, 4, 0, -1, 0};
    for (long a : {-2, 1, 2}) for (long b : {-1, 1, 3}) {
      Dense_Row result = row_from<Dense_Row>(left);
      const Sparse_Row source = row_from<Sparse_Row>(right);
      linear_combine(result, source, Coefficient(a), Coefficient(b));
      if (!matches(result, combination(left, right, a, b, 0, left.size()))
          || !matches(source, right)) return false;
    }
  }
  return true;
}

/*! Checks amortized growth without losing values or retaining removed ones.
    @verifies PPL-SPEC-000286 Checks bounded spare capacity, few backing
   replacements, reserved-pointer stability and exact capacity requests.
*/
bool
dense_growth_amortizes_repeated_expansion() {
  const auto backing_capacity = [](const Dense_Row& value) {
    auto bytes = value.external_memory_in_bytes();
    for (dimension_type i = 0; i != value.size(); ++i) {
      bytes -= external_memory_in_bytes(value[i]);
    }
    return bytes / sizeof(Coefficient);
  };
  Dense_Row row;
  Values expected;
  unsigned replacements = 0;
  for (dimension_type size = 1; size <= 1025; ++size) {
    const auto old_capacity = backing_capacity(row);
    const Coefficient* const old_address = row.size() ? &row[0] : nullptr;
    row.resize(size);
    const auto capacity = backing_capacity(row);
    expected.push_back(0);
    if (!matches(row, expected) || capacity < size
        || capacity > size + size/2
        || (size <= old_capacity && &row[0] != old_address)) {
      return false;
    }
    replacements += capacity != old_capacity;
    expected.back() = static_cast<long>(size % 7) - 3;
    row[size - 1] = expected.back();
  }
  // A linear number of allocations would defeat the purpose of spare storage.
  if (replacements >= 32 || !matches(Dense_Row(row), expected)) {
    return false;
  }
  const auto retained_capacity = backing_capacity(row);
  row.shrink(0);
  row.resize(17);
  if (!matches(row, Values(17))
      || backing_capacity(row) != retained_capacity) {
    return false;
  }
  row.resize(17, 17);
  if (row.external_memory_in_bytes() != 17 * sizeof(Coefficient)) {
    return false;
  }
  row.resize(4097);
  return matches(row, Values(4097))
    && row.external_memory_in_bytes() == 4097 * sizeof(Coefficient);
}


template <typename T>
concept Has_Cached_End = requires(T&& row) {
  std::forward<T>(row).end();
};

template <typename T>
concept Has_Cached_Cend = requires(T&& row) {
  std::forward<T>(row).cend();
};

template <typename T>
concept Has_Stored_Entries = requires(T&& row) {
  std::forward<T>(row).stored_entries();
};

/*! Checks stored-entry ranges independently of logical extent.
    @verifies PPL-SPEC-000290
    @verifies PPL-SPEC-000607
*/
bool
stored_entry_views_follow_the_live_row() {
  static_assert(Has_Cached_End<Sparse_Row&>);
  static_assert(Has_Cached_End<const Sparse_Row&>);
  static_assert(!Has_Cached_End<Sparse_Row>);
  static_assert(!Has_Cached_End<const Sparse_Row>);
  static_assert(Has_Cached_Cend<Sparse_Row&>);
  static_assert(Has_Cached_Cend<const Sparse_Row&>);
  static_assert(!Has_Cached_Cend<Sparse_Row>);
  static_assert(!Has_Cached_Cend<const Sparse_Row>);
  static_assert(std::is_same_v<decltype(std::declval<Sparse_Row&>().end()),
                               const Sparse_Row::iterator&>);
  static_assert(std::is_same_v<decltype(std::declval<const Sparse_Row&>().cend()),
                               const Sparse_Row::const_iterator&>);
  using View = decltype(std::declval<Sparse_Row&>().stored_entries());
  using Read_Only = decltype(std::declval<const Sparse_Row&>().stored_entries());
  static_assert(std::ranges::view<View>);
  static_assert(std::ranges::view<Read_Only>);
  static_assert(std::ranges::sized_range<View>);
  static_assert(std::ranges::sized_range<Read_Only>);
  static_assert(std::ranges::bidirectional_range<View>);
  static_assert(std::ranges::bidirectional_range<Read_Only>);
  static_assert(std::ranges::borrowed_range<View>);
  static_assert(std::ranges::borrowed_range<Read_Only>);
  static_assert(std::is_same_v<std::ranges::range_reference_t<const View>,
                               Coefficient&>);
  static_assert(!std::indirectly_writable<Read_Only::iterator, Coefficient>);
  static_assert(Has_Stored_Entries<Sparse_Row&>);
  static_assert(Has_Stored_Entries<const Sparse_Row&>);
  static_assert(!Has_Stored_Entries<Sparse_Row>);
  static_assert(!Has_Stored_Entries<const Sparse_Row>);
  static_assert(!std::is_constructible_v<Read_Only, Sparse_Row&&>);
  static_assert(std::is_same_v<decltype(std::ranges::find(
                               std::declval<View>(), Coefficient(0))),
                               Sparse_Row::iterator>);
  Sparse_Row row(8);
  const auto view = row.stored_entries();
  const auto read_only = std::as_const(row).stored_entries();
  auto copied = view;
  if (!view.empty() || !read_only.empty() || view.size() != 0 ||
      std::ranges::distance(view) != 0 || row.size() != 8) {
    return false;
  }
  row.insert(2, Coefficient(3));
  row.insert(5, Coefficient(0));
  row.insert(7, Coefficient(4));
  if (view.size() != 3 || read_only.size() != 3 ||
      std::ranges::distance(view) != 3 ||
      std::ranges::distance(read_only) != 3 || row.size() != 8 ||
      std::addressof(*copied.begin()) != std::addressof(*view.begin())) {
    return false;
  }
  const Sparse_Row::iterator first = view.begin();
  *first = Coefficient(6);
  if (row.get(2) != 6 || *read_only.begin() != 6 || view.size() != 3) {
    return false;
  }
  const auto zero = std::ranges::find(row.stored_entries(), Coefficient(0));
  if (zero == view.end() || zero.index() != 5) {
    return false;
  }
  const std::array<int, 3> expected{4, 0, 6};
  unsigned i = 0;
  for (const auto& coefficient : std::views::reverse(view)) {
    if (i == expected.size() || coefficient != expected[i++]) {
      return false;
    }
  }
  if (i != expected.size()) {
    return false;
  }
  std::ranges::fill(view, Coefficient(2));
  if (row.get(2) != 2 || row.get(5) != 2 || row.get(7) != 2 ||
      row.num_stored_elements() != 3 || row.size() != 8) {
    return false;
  }
  row.resize(12);
  row.insert(11, Coefficient(5));
  if (copied.size() != 4 || read_only.size() != 4 || row.size() != 12) {
    return false;
  }
  Sparse_Row other(2);
  other.insert(1, Coefficient(7));
  row.m_swap(other);
  if (view.size() != 1 || view.begin().index() != 1 ||
      *view.begin() != 7 || row.size() != 2) {
    return false;
  }
  row.resize(0);
  return view.empty() && read_only.empty() && view.begin() == view.end()
    && view.size() == 0 && std::ranges::distance(view) == 0;
}


/*! Tests whether a forwarded owner permits begin().
    \tparam T Owner expression type, including cv/ref qualification.
*/
template <typename T>
concept Begins = requires(T&& owner) { std::forward<T>(owner).begin(); };
/*! Tests whether a forwarded owner permits end().
    \tparam T Owner expression type, including cv/ref qualification.
*/
template <typename T>
concept Ends = requires(T&& owner) { std::forward<T>(owner).end(); };
/*! Tests whether a forwarded owner permits coefficient subscripting.
    \tparam T Owner expression type, including cv/ref qualification.
*/
template <typename T>
concept Subscripts = requires(T&& owner) { std::forward<T>(owner)[0]; };
/*! Tests whether a forwarded owner permits get(0).
    \tparam T Owner expression type, including cv/ref qualification.
*/
template <typename T>
concept Gets = requires(T&& owner) { std::forward<T>(owner).get(0); };
/*! Tests whether a forwarded owner permits find(0).
    \tparam T Owner expression type, including cv/ref qualification.
*/
template <typename T>
concept Finds = requires(T&& owner) { std::forward<T>(owner).find(0); };
/*! Tests whether a forwarded owner permits lower_bound(0).
    \tparam T Owner expression type, including cv/ref qualification.
*/
template <typename T>
concept Lower_Bounds = requires(T&& owner) { std::forward<T>(owner).lower_bound(0); };
/*! Tests whether a forwarded owner permits inserting a coefficient.
    \tparam T Owner expression type, including cv/ref qualification.
*/
template <typename T>
concept Inserts = requires(T&& owner) {
  std::forward<T>(owner).insert(0, Coefficient(1));
};
/*! Tests whether a forwarded owner permits back().
    \tparam T Owner expression type, including cv/ref qualification.
*/
template <typename T>
concept Backs = requires(T&& owner) { std::forward<T>(owner).back(); };
/*! Tests whether a forwarded owner permits row_begin().
    \tparam T Owner expression type, including cv/ref qualification.
*/
template <typename T>
concept Row_Begins = requires(T&& owner) { std::forward<T>(owner).row_begin(); };
/*! Tests whether a forwarded owner permits element_begin().
    \tparam T Owner expression type, including cv/ref qualification.
*/
template <typename T>
concept Element_Begins = requires(T&& owner) {
  std::forward<T>(owner).element_begin();
};

/*!
  @verifies PPL-SPEC-000289
  @verifies PPL-SPEC-000290
  @verifies PPL-SPEC-000609
  @verifies PPL-SPEC-000406
  @verifies PPL-SPEC-000584
  @verifies PPL-SPEC-000655
  @verifies PPL-SPEC-000757
*/
template <typename Owner>
consteval bool
rejects_temporary_traversal() {
  return Begins<Owner&> && Begins<const Owner&> &&
         Ends<Owner&> && Ends<const Owner&> &&
         !Begins<Owner> && !Begins<const Owner> &&
         !Ends<Owner> && !Ends<const Owner>;
}

/*!
  @verifies PPL-SPEC-000288
  @verifies PPL-SPEC-000372
  @verifies PPL-SPEC-000406
  @verifies PPL-SPEC-000464
  @verifies PPL-SPEC-000584
  @verifies PPL-SPEC-000655
  @verifies PPL-SPEC-000758
  @verifies PPL-SPEC-000779
*/
template <typename Owner>
consteval bool
rejects_temporary_subscript() {
  return Subscripts<Owner&> && Subscripts<const Owner&> &&
         !Subscripts<Owner> && !Subscripts<const Owner>;
}

/*! Checks lvalue borrowing, rejects temporary owners and retains safe values.
    @verifies PPL-SPEC-000288
    @verifies PPL-SPEC-000289
    @verifies PPL-SPEC-000290
    @verifies PPL-SPEC-000291
    @verifies PPL-SPEC-000292
    @verifies PPL-SPEC-000293
    @verifies PPL-SPEC-000372
    @verifies PPL-SPEC-000406
    @verifies PPL-SPEC-000464
    @verifies PPL-SPEC-000584
    @verifies PPL-SPEC-000588
    @verifies PPL-SPEC-000589
    @verifies PPL-SPEC-000609
    @verifies PPL-SPEC-000610
    @verifies PPL-SPEC-000611
    @verifies PPL-SPEC-000612
    @verifies PPL-SPEC-000615
    @verifies PPL-SPEC-000616
    @verifies PPL-SPEC-000617
    @verifies PPL-SPEC-000618
    @verifies PPL-SPEC-000619
    @verifies PPL-SPEC-000620
    @verifies PPL-SPEC-000655
    @verifies PPL-SPEC-000757
    @verifies PPL-SPEC-000758
    @verifies PPL-SPEC-000779
    @verifies PPL-SPEC-000780
    @verifies PPL-SPEC-000785
    @verifies PPL-SPEC-000786
*/

bool
storage_owner_borrowing_contracts() {
  using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
  using Vector = Swapping_Vector<Coefficient>;
  using Rectangular = Matrix<Dense_Row>;
  using Sparse_Rectangular = Matrix<Sparse_Row>;
  using Bounded_Difference = DB_Matrix<Number>;
  using Octagonal = OR_Matrix<Number>;
  using System = Linear_System<Constraint>;
  constexpr bool scalar_value =
    !std::is_reference_v<Coefficient_traits::const_reference>;
  static_assert(rejects_temporary_traversal<Dense_Row>());
  static_assert(rejects_temporary_traversal<Sparse_Row>());
  static_assert(rejects_temporary_traversal<CO_Tree>());
  static_assert(rejects_temporary_traversal<DB_Row<Number>>());
  static_assert(rejects_temporary_traversal<Vector>());
  static_assert(rejects_temporary_traversal<Rectangular>());
  static_assert(rejects_temporary_traversal<Sparse_Rectangular>());
  static_assert(rejects_temporary_traversal<Bounded_Difference>());
  static_assert(rejects_temporary_traversal<System>());
  static_assert(rejects_temporary_subscript<DB_Row<Number>>());
  static_assert(rejects_temporary_subscript<Vector>());
  static_assert(rejects_temporary_subscript<Rectangular>());
  static_assert(rejects_temporary_subscript<Bounded_Difference>());
  static_assert(rejects_temporary_subscript<Octagonal>());
  static_assert(rejects_temporary_subscript<Bit_Matrix>());
  static_assert(rejects_temporary_subscript<System>());
  static_assert(!Subscripts<Dense_Row> && !Subscripts<Sparse_Row>);
  static_assert(Subscripts<const Dense_Row> == scalar_value);
  static_assert(Subscripts<const Sparse_Row> == scalar_value);
  static_assert(Gets<Dense_Row> == scalar_value);
  static_assert(Gets<const Dense_Row> == scalar_value);
  static_assert(Gets<Sparse_Row> == scalar_value);
  static_assert(Gets<const Sparse_Row> == scalar_value);
  static_assert(Finds<Dense_Row&> && Finds<const Dense_Row&>);
  static_assert(!Finds<Dense_Row> && !Finds<const Dense_Row>);
  static_assert(Finds<Sparse_Row&> && Finds<const Sparse_Row&>);
  static_assert(!Finds<Sparse_Row> && !Finds<const Sparse_Row>);
  static_assert(Lower_Bounds<Dense_Row&> && !Lower_Bounds<Dense_Row>);
  static_assert(Lower_Bounds<Sparse_Row&> && !Lower_Bounds<Sparse_Row>);
  static_assert(Inserts<Dense_Row&> && !Inserts<Dense_Row>);
  static_assert(Inserts<Sparse_Row&> && !Inserts<Sparse_Row>);
  static_assert(Inserts<CO_Tree&> && !Inserts<CO_Tree>);
  static_assert(Backs<Vector&> && Backs<const Vector&>);
  static_assert(!Backs<Vector> && !Backs<const Vector>);
  static_assert(Row_Begins<Octagonal&> && Row_Begins<const Octagonal&>);
  static_assert(!Row_Begins<Octagonal> && !Row_Begins<const Octagonal>);
  static_assert(Element_Begins<Octagonal&> &&
                Element_Begins<const Octagonal&>);
  static_assert(!Element_Begins<Octagonal> && !Element_Begins<const Octagonal>);
  static_assert(std::is_constructible_v<Dense_Row::const_iterator,
                                        const Dense_Row&, dimension_type>);
  static_assert(!std::is_constructible_v<Dense_Row::const_iterator,
                                         Dense_Row&&, dimension_type>);
  static_assert(!std::is_constructible_v<Dense_Row::const_iterator,
                                         const Dense_Row&&, dimension_type>);
  static_assert(std::is_constructible_v<CO_Tree::const_iterator, const CO_Tree&>);
  static_assert(!std::is_constructible_v<CO_Tree::const_iterator, CO_Tree&&>);
  static_assert(!std::is_constructible_v<CO_Tree::const_iterator,
                                         const CO_Tree&&, dimension_type>);
  static_assert(std::is_constructible_v<Octagonal::const_row_iterator,
                                        const Number&>);
  static_assert(!std::is_constructible_v<Octagonal::const_row_iterator,
                                         Number&&>);
  using Row_View = decltype(std::declval<Octagonal&>()[0]);
  using Const_Row_View = decltype(std::declval<const Octagonal&>()[0]);
  static_assert(Subscripts<Row_View> && Subscripts<Const_Row_View>);
  static_assert(Begins<decltype(std::declval<Sparse_Row&>().stored_entries())>);
  static_assert(requires(Dense_Row& row) { *row.begin(); });
  static_assert(requires(CO_Tree& tree) { *tree.begin(); });
  return true;
}

/*! @verifies PPL-SPEC-000288
    @verifies PPL-SPEC-000289
    @verifies PPL-SPEC-000290
    @verifies PPL-SPEC-000372
    @verifies PPL-SPEC-000406
    @verifies PPL-SPEC-000464
    @verifies PPL-SPEC-000584
    @verifies PPL-SPEC-000655
    @verifies PPL-SPEC-000758
    @verifies PPL-SPEC-000779
    @verifies PPL-SPEC-000785
*/
bool
lvalue_storage_and_temporary_views_retain_identity() {
  using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
  Dense_Row dense(2);
  Sparse_Row sparse(2);
  dense.insert(0, Coefficient(3));
  sparse.insert(0, Coefficient(3));
  if (&dense[0] != &*dense.begin() || &sparse[0] != &*sparse.begin() ||
      &*sparse.stored_entries().begin() != &sparse[0]) {
    return false;
  }
  Swapping_Vector<Coefficient> vector(1);
  Matrix<Dense_Row> rectangular(1, 2);
  DB_Matrix<Number> bounded(2);
  OR_Matrix<Number> octagonal(1);
  auto row = octagonal[0];
  octagonal[0][0] = Number(7, ROUND_NOT_NEEDED);
  auto position = octagonal.row_begin();
  if (&vector[0] != &vector.back() || &vector[0] != &*vector.begin() ||
      &rectangular[0] != &*rectangular.begin() ||
      &bounded[0] != &*bounded.begin() || &row[0] != &octagonal[0][0] ||
      &(*position)[0] != &row[0] || row[0] != Number(7, ROUND_NOT_NEEDED)) {
    return false;
  }
  Bit_Matrix bits(1, 2);
  bits[0].set(1);
  Linear_System<Constraint> system(NECESSARILY_CLOSED, DENSE);
  system.insert(Variable(0) >= 0);
  return bits[0][1] && &system[0] == &*system.begin();
}

} // namespace

BEGIN_MAIN
DO_TEST(storage_owner_borrowing_contracts);
DO_TEST(lvalue_storage_and_temporary_views_retain_identity);
  DO_TEST(dense_growth_amortizes_repeated_expansion);
DO_TEST(bulk_coordinate_removal_matches_vector_erasure);
DO_TEST(zero_construction_and_extent);
DO_TEST(sparse_range_distances_count_stored_entries);
DO_TEST(stored_entry_views_follow_the_live_row);
DO_TEST(copies_assignments_and_row_swaps);
DO_TEST(resizing_and_indexed_values);
DO_TEST(iterator_sequences_and_cached_ends);
DO_TEST(searches_hints_and_aliased_insertions);
DO_TEST(reset_windows_and_successors);
DO_TEST(shifts_deletions_and_coefficient_swaps);
DO_TEST(normalization_matches_integer_gcd);
DO_TEST(callback_combinations_match_vectors);
DO_TEST(linear_combinations_match_independent_vectors);
DO_TEST(equality_and_ascii_round_trips);
DO_TEST(invariants_and_memory_accounting);
DO_TEST(sparse_reload_rejects_keys_outside_extent);
DO_TEST(dense_self_combinations_preserve_entry_values);
DO_TEST(mixed_short_donors_scale_sparse_tails);
DO_TEST(sparse_second_callbacks_preserve_self_entries);
  DO_TEST(dense_sparse_equal_extent_combinations);
END_MAIN

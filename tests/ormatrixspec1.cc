/* Internal octagonal matrix ownership and physical row contracts.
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
#include "OR_Matrix_defs.hh"
#include "throw_on_allocation.hh"
#include <vector>
#include <type_traits>
#include <utility>
#include <limits>
#include <stdexcept>

namespace {

/*!
  \brief Check octagonal physical row values and controlled element lifetime
    failures.
  @verifies PPL-SPEC-000771
  @verifies PPL-SPEC-000775
  @verifies PPL-SPEC-000790
*/
using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000774
*/
using Integer = Checked_Number<mpz_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000774
*/
using Matrix = OR_Matrix<Number>;
/*!
  \brief Check octagonal physical row values and controlled element lifetime
    failures.
  @verifies PPL-SPEC-000771
  @verifies PPL-SPEC-000775
  @verifies PPL-SPEC-000790
*/
using Array = std::vector<std::vector<int>>;

// Ragged independent coordinates deliberately use no OR_Matrix size helper.
/*!
  @verifies PPL-SPEC-000774
*/
dimension_type
width(dimension_type row) {
  return 2 * (row / 2 + 1);
}

/*!
  \brief Check octagonal physical row values and controlled element lifetime
    failures.
  \param n Independent integer input or reference-case size.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000771
  @verifies PPL-SPEC-000775
  @verifies PPL-SPEC-000790
*/
Array
literal(dimension_type n) {
  Array a(2 * n);
  for (dimension_type r = 0; r < 2 * n; ++r) {
    a[r].resize(width(r));
    for (dimension_type c = 0; c < a[r].size(); ++c) {
      a[r][c] = static_cast<int>((17 * r + 11 * c) % 101) - 50;
    }
  }
  return a;
}

/*!
  \brief Check octagonal physical row values and controlled element lifetime
    failures.
  \param m Second size or coefficient in the independent model.
  \param a First exact input of the independent arithmetic model.
  @verifies PPL-SPEC-000771
  @verifies PPL-SPEC-000775
  @verifies PPL-SPEC-000790
*/
void
fill(Matrix& m, const Array& a) {
  for (dimension_type r = 0; r < a.size(); ++r) {
    for (dimension_type c = 0; c < a[r].size(); ++c) {
      assign_r(m[r][c], a[r][c], ROUND_NOT_NEEDED);
    }
  }
}

/*!
  \brief Check octagonal physical row values and controlled element lifetime
    failures.
  \param m Second size or coefficient in the independent model.
  \param a First exact input of the independent arithmetic model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000771
  @verifies PPL-SPEC-000775
  @verifies PPL-SPEC-000790
*/
bool
matches(const Matrix& m, const Array& a) {
  if (!m.OK() || m.num_rows() != a.size() ||
      m.space_dimension() != a.size() / 2) {
    return false;
  }
  for (dimension_type r = 0; r < a.size(); ++r) {
    for (dimension_type c = 0; c < a[r].size(); ++c) {
      if (m[r][c] != a[r][c]) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000771
  @verifies PPL-SPEC-000772
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000775
  @verifies PPL-SPEC-000777
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000788
  @verifies PPL-SPEC-000789
  @verifies PPL-SPEC-000790
*/
bool
infinite(const Matrix& m, dimension_type first = 0) {
  for (dimension_type r = first; r < m.num_rows(); ++r) {
    for (dimension_type c = 0; c < width(r); ++c) {
      if (!is_plus_infinity(m[r][c])) {
        return false;
      }
    }
  }
  return m.OK();
}

/*! @verifies PPL-SPEC-000771
    @verifies PPL-SPEC-000772
    @verifies PPL-SPEC-000773
    @verifies PPL-SPEC-000775
    @verifies PPL-SPEC-000777
*/
bool
construction_copy_assignment_and_coordinate_equality() {
  static_assert(!std::is_default_constructible<Matrix>::value);
  const dimension_type max_rows = Matrix::max_num_rows();
  const mpz_class rows(max_rows);
  const mpz_class n = rows / 2;
  if (max_rows % 2 || rows == 0 ||
      2 * n * (n + 1) > mpz_class(DB_Row<Number>::max_size())) {
    return false;
  }
  for (dimension_type dim = 0; dim <= 6; ++dim) {
    Matrix m(dim);
    if (m.space_dimension() != dim || m.num_rows() != 2 * dim ||
        !infinite(m)) {
      return false;
    }
    const Array a = literal(dim);
    fill(m, a);
    const Matrix saved(m);
    const Matrix rvalue_copy(std::move(m));
    if (!matches(saved, a) || !matches(m, a) || !matches(rvalue_copy, a)) {
      return false;
    }
    for (dimension_type r = 0; r < 2 * dim; ++r) {
      if (Matrix::row_size(r) != a[r].size()) {
        return false;
      }
      for (dimension_type c = 0; c < a[r].size(); ++c) {
        if (&m[r][c] == &saved[r][c] || &m[r][c] == &rvalue_copy[r][c]) {
          return false;
        }
        assign_r(m[r][c], a[r][c] + 1, ROUND_NOT_NEEDED);
        if (m == saved || !(m != saved)) {
          return false;
        }
        assign_r(m[r][c], a[r][c], ROUND_NOT_NEEDED);
      }
    }
    if (Matrix::row_size(2 * dim) != 2 * (dim + 1)) {
      return false;
    }
    const Matrix& self = m;
    if (&(m = self) != &m || !matches(m, a)) {
      return false;
    }
    for (dimension_type target_dim = 0; target_dim <= 6; ++target_dim) {
      Matrix target(target_dim);
      if ((target == saved) != (target_dim == 0 && dim == 0)) {
        return false;
      }
      if (&(target = m) != &target || !matches(target, a)) {
        return false;
      }
      target = std::move(m);
      if (!matches(target, a) || !matches(m, a)) {
        return false;
      }
    }
    if (m != saved || !(m == saved)) {
      return false;
    }
  }
  Matrix survivor(0);
  {
    Matrix source(3);
    fill(source, literal(3));
    survivor = source;
  }
  if (!matches(survivor, literal(3))) {
    return false;
  }
  mpz_class numerator = 1;
  numerator <<= 1537;
  numerator += 29;
  mpq_class large(numerator, mpz_class(127));
  large.canonicalize();
  Matrix multi_limb(1);
  assign_r(multi_limb[1][1], large, ROUND_NOT_NEEDED);
  Matrix large_copy(multi_limb), large_assigned(0);
  large_assigned = multi_limb;
  assign_r(multi_limb[1][1], 0, ROUND_NOT_NEEDED);
  return large_copy[1][1] == large && large_assigned[1][1] == large &&
         &large_copy[1][1] != &large_assigned[1][1];
}

/*! @verifies PPL-SPEC-000774 */
bool
upward_conversion_matches_independent_signed_ceilings() {
  for (dimension_type dim = 0; dim <= 5; ++dim) {
    Matrix source(dim);
    for (dimension_type r = 0; r < 2 * dim; ++r) {
      for (dimension_type c = 0; c < width(r); ++c) {
        const int numerator = static_cast<int>((r * 19 + c * 7) % 63) - 31;
        const unsigned denominator = 1 + (r + 3 * c) % 11;
        mpq_class q(numerator, denominator);
        q.canonicalize();
        assign_r(source[r][c], q, ROUND_NOT_NEEDED);
      }
    }
    const Matrix saved(source);
    OR_Matrix<Integer> rounded(source);
    if (!rounded.OK() || rounded.space_dimension() != dim ||
        source != saved) {
      return false;
    }
    for (dimension_type r = 0; r < 2 * dim; ++r) {
      for (dimension_type c = 0; c < width(r); ++c) {
        mpz_class z;
        const auto row = source[r];
        const mpq_class& q = row[c].raw_value();
        mpz_cdiv_q(z.get_mpz_t(), q.get_num_mpz_t(), q.get_den_mpz_t());
        if (rounded[r][c] != z) {
          return false;
        }
      }
    }
    Matrix exact(rounded);
    for (dimension_type r = 0; r < 2 * dim; ++r) {
      for (dimension_type c = 0; c < width(r); ++c) {
        if (exact[r][c] != raw_value(rounded[r][c])) {
          return false;
        }
      }
    }
    Matrix infinities(dim);
    OR_Matrix<Integer> extended(infinities);
    for (auto i = extended.element_begin(), end = extended.element_end();
         i != end; ++i) {
      if (!is_plus_infinity(*i)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000776
    @verifies PPL-SPEC-000778
    @verifies PPL-SPEC-000779
    @verifies PPL-SPEC-000786
*/
bool
row_values_flat_addresses_and_owner_swap() {
  using Row = Matrix::row_reference_type;
  using Const_Row = Matrix::const_row_reference_type;
  static_assert(
    std::is_same<decltype(std::declval<const Row&>()[0]), Number&>::value);
  static_assert(std::is_same<decltype(std::declval<const Const_Row&>()[0]),
                             const Number&>::value);
  Matrix m(4), other(2), empty(0);
  Array a = literal(4), b = literal(2);
  fill(m, a);
  fill(other, b);
  const Matrix& cm = m;
  auto flat = m.element_begin();
  auto const_flat = cm.element_begin();
  for (dimension_type r = 0; r < m.num_rows(); ++r) {
    Row bound;
    bound = m[r];
    Row copied(bound);
    Const_Row converted(copied), assigned;
    assigned = copied;
    const Row writable(copied);
    for (dimension_type c = 0; c < width(r); ++c, ++flat, ++const_flat) {
      if (&bound[c] != &*flat || &converted[c] != &*const_flat ||
          &assigned[c] != &m[r][c] || &writable[c] != &m[r][c]) {
        return false;
      }
      assign_r(writable[c], a[r][c], ROUND_NOT_NEEDED);
    }
  }
  if (flat != m.element_end() || const_flat != cm.element_end() ||
      flat - m.element_begin() != 40) {
    return false;
  }
  Row retained = m[3];
  const Number* first = &m[0][0];
  const Number* other_first = &other[0][0];
  const long allocations = Test_Allocation::outstanding;
  Test_Allocation::countdown = 0;
  try {
    m.m_swap(other);
    swap(m, m);
    swap(other, empty);
  } catch (...) {
    Test_Allocation::countdown = -1;
    return false;
  }
  Test_Allocation::countdown = -1;
  if (Test_Allocation::outstanding != allocations || !matches(m, b) ||
      !matches(empty, a) || other.space_dimension() != 0 ||
      &empty[0][0] != first || &m[0][0] != other_first ||
      &retained[0] != &empty[3][0]) {
    return false;
  }
  assign_r(retained[1], 17, ROUND_NOT_NEEDED);
  a[3][1] = 17;
  return matches(empty, a) && other.element_begin() == other.element_end();
}

/*!
  @verifies PPL-SPEC-000780
  @verifies PPL-SPEC-000781
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000783
  @verifies PPL-SPEC-000784
  @verifies PPL-SPEC-000785
*/
template <typename Cursor>
bool
live_cursor_values(const Cursor& cursor, const Array& a, long index) {
  if (index == static_cast<long>(a.size())) {
    return true;
  }
  const auto& row = *cursor;
  for (dimension_type column = 0; column < a[index].size(); ++column) {
    if (row[column] != a[index][column]) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000780
  @verifies PPL-SPEC-000781
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000783
  @verifies PPL-SPEC-000784
  @verifies PPL-SPEC-000785
*/
template <typename Cursor>
bool
cursor_pairs(const Cursor& begin, const Cursor& end, const Array& a) {
  const long rows = static_cast<long>(a.size());
  for (long i = 0; i <= rows; ++i) {
    Cursor first = begin + i;
    if (first.index() != static_cast<dimension_type>(i) ||
        first.row_size() != width(i)) {
      return false;
    }
    for (long j = 0; j <= rows; ++j) {
      const Cursor second = begin + j;
      if ((first == second) != (i == j) || (first != second) != (i != j) ||
          (first < second) != (i < j) || (first <= second) != (i <= j) ||
          (first > second) != (i > j) || (first >= second) != (i >= j) ||
          first - second != i - j) {
        return false;
      }
      const long offset = j - i;
      Cursor changed = first;
      if (&(changed += offset) != &changed || changed != second ||
          !live_cursor_values(changed, a, j)) {
        return false;
      }
      changed = first;
      if (&(changed -= (-offset)) != &changed || changed != second ||
          !live_cursor_values(changed, a, j)) {
        return false;
      }
      if (first + offset != second || first - (-offset) != second ||
          !live_cursor_values(first + offset, a, j) ||
          !live_cursor_values(first - (-offset), a, j)) {
        return false;
      }
      if (j >= i) {
        const unsigned positive = static_cast<unsigned>(offset);
        changed = first;
        if (&(changed += positive) != &changed || changed != second ||
            first + positive != second ||
            !live_cursor_values(changed, a, j) ||
            !live_cursor_values(first + positive, a, j)) {
          return false;
        }
      }
      if (j < rows) {
        const auto by_value = first[offset];
        for (dimension_type c = 0; c < a[j].size(); ++c) {
          if (by_value[c] != a[j][c]) {
            return false;
          }
        }
      }
    }
    if (i < rows) {
      const auto& borrowed = *first;
      if (&borrowed != first.operator->()) {
        return false;
      }
      for (dimension_type c = 0; c < a[i].size(); ++c) {
        if (borrowed[c] != a[i][c]) {
          return false;
        }
      }
      Cursor incremented = first;
      const Cursor old = incremented++;
      if (old != first || incremented != begin + (i + 1) ||
          !live_cursor_values(old, a, i) ||
          !live_cursor_values(incremented, a, i + 1)) {
        return false;
      }
      if (&(++first) != &first ||
          first.index() != static_cast<dimension_type>(i + 1) ||
          !live_cursor_values(first, a, i + 1)) {
        return false;
      }
    }
    first = begin + i;
    if (i > 0) {
      Cursor decremented = first;
      const Cursor old = decremented--;
      if (old != first || decremented != begin + (i - 1) ||
          !live_cursor_values(old, a, i) ||
          !live_cursor_values(decremented, a, i - 1)) {
        return false;
      }
      if (&(--first) != &first ||
          first.index() != static_cast<dimension_type>(i - 1) ||
          !live_cursor_values(first, a, i - 1)) {
        return false;
      }
    }
  }
  return end - begin == rows && begin - end == -rows;
}

/*! @verifies PPL-SPEC-000780
    @verifies PPL-SPEC-000781
    @verifies PPL-SPEC-000782
    @verifies PPL-SPEC-000783
    @verifies PPL-SPEC-000784
    @verifies PPL-SPEC-000785
*/
bool
all_row_cursor_positions_and_independent_caches() {
  using Cursor = Matrix::row_iterator;
  using Const_Cursor = Matrix::const_row_iterator;
  static_assert(std::is_same<typename Cursor::difference_type, long>::value);
  static_assert(std::is_same<typename Cursor::value_type,
                             Matrix::row_reference_type>::value);
  static_assert(std::is_same<typename Cursor::reference,
                             const Matrix::row_reference_type&>::value);
  static_assert(std::is_same<typename Cursor::pointer,
                             const Matrix::row_reference_type*>::value);
  static_assert(std::is_same<typename Cursor::iterator_category,
                             std::random_access_iterator_tag>::value);
  Matrix empty(0);
  const Matrix& const_empty = empty;
  if (const_empty.row_begin() != const_empty.row_end() ||
      const_empty.row_begin().index() != 0 ||
      const_empty.row_end().index() != 0 ||
      const_empty.row_end().row_size() != 2) {
    return false;
  }
  Cursor endpoint(dimension_type(0));
  Const_Cursor ce(endpoint);
  if (empty.row_begin() != empty.row_end() || ce.index() != 0 ||
      ce.row_size() != 2 || ce - ce != 0) {
    return false;
  }
  for (dimension_type dim = 1; dim <= 5; ++dim) {
    Matrix m(dim);
    const Array a = literal(dim);
    fill(m, a);
    const Matrix& cm = m;
    if (!cursor_pairs(m.row_begin(), m.row_end(), a) ||
        !cursor_pairs(cm.row_begin(), cm.row_end(), a)) {
      return false;
    }
    Cursor explicit_begin(m[0][0]);
    if (explicit_begin != m.row_begin()) {
      return false;
    }
    Cursor count_only(m.num_rows());
    if (count_only != m.row_end() || count_only.index() != m.num_rows() ||
        count_only.row_size() != width(m.num_rows())) {
      return false;
    }
    for (dimension_type r = 0; r < m.num_rows(); ++r) {
      Cursor current = m.row_begin() + r;
      Const_Cursor converted(current), assigned(dimension_type(0));
      assigned = current;
      if (converted.index() != r || assigned.index() != r) {
        return false;
      }
      const auto saved = *current;
      const auto indexed = current[0L];
      const Cursor independent(current);
      ++current;
      for (dimension_type c = 0; c < width(r); ++c) {
        if (saved[c] != a[r][c] || indexed[c] != a[r][c] ||
            (*independent)[c] != a[r][c] || (*assigned)[c] != a[r][c]) {
          return false;
        }
      }
    }
    const auto from_temporary = *(m.row_begin() + 1L);
    if (&from_temporary[0] != &m[1][0]) {
      return false;
    }
    Matrix::row_reference_type from_dead_cursor;
    {
      Cursor local = m.row_end() - 1L;
      from_dead_cursor = *local;
    }
    if (&from_dead_cursor[0] != &m[m.num_rows() - 1][0] || !matches(m, a)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000771
    @verifies PPL-SPEC-000787
    @verifies PPL-SPEC-000788
    @verifies PPL-SPEC-000789
*/
bool
growth_shrink_clear_and_discarding_resize_histories() {
  for (dimension_type start = 0; start <= 5; ++start) {
    Matrix m(start);
    Array a = literal(start);
    fill(m, a);
    const Matrix independent(m);
    const Number* old_first = start ? &m[0][0] : nullptr;
    m.grow(start);
    m.resize_no_copy(start);
    m.shrink(start);
    if (!matches(m, a) || (start && &m[0][0] != old_first)) {
      return false;
    }
    for (dimension_type next : {start + 1, start + 3, start + 7}) {
      m.grow(next);
      if (m.space_dimension() != next || !infinite(m, a.size())) {
        return false;
      }
      for (dimension_type r = 0; r < a.size(); ++r) {
        for (dimension_type c = 0; c < a[r].size(); ++c) {
          if (m[r][c] != a[r][c]) {
            return false;
          }
        }
      }
      a = literal(next);
      fill(m, a);
    }
    for (dimension_type next = start + 6;; --next) {
      old_first = next ? &m[0][0] : nullptr;
      m.shrink(next);
      a.resize(2 * next);
      if (!matches(m, a) || (next && &m[0][0] != old_first)) {
        return false;
      }
      if (next == 0) {
        break;
      }
    }
    m.grow(start + 4);
    if (!infinite(m)) {
      return false;
    }
    m.resize_no_copy(start + 2);
    if (m.space_dimension() != start + 2 || !m.OK()) {
      return false;
    }
    m.resize_no_copy(start + 3);
    if (!infinite(m, 2 * (start + 2))) {
      return false;
    }
    m.resize_no_copy(start + 10);
    if (!infinite(m, 2 * (start + 3))) {
      return false;
    }
    fill(m, literal(start + 10));
    m.clear();
    m.clear();
    if (m.space_dimension() != 0 || m.num_rows() != 0 || !m.OK() ||
        m.row_begin() != m.row_end() ||
        m.element_begin() != m.element_end()) {
      return false;
    }
    m.grow(start + 1);
    if (!infinite(m) || !matches(independent, literal(start))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check octagonal physical row values and controlled element lifetime
    failures.
  @verifies PPL-SPEC-000771
  @verifies PPL-SPEC-000775
  @verifies PPL-SPEC-000790
*/
class Tracked : public Checked_Number<int, Extended_Number_Policy> {
  using Base = Checked_Number<int, Extended_Number_Policy>;

  /*!
    \brief Check octagonal physical row values and controlled element
      lifetime failures.
    \param limit Independent size, allocation or exponent limit.
    @verifies PPL-SPEC-000771
    @verifies PPL-SPEC-000775
    @verifies PPL-SPEC-000790
  */
  static void
  tick(int& limit) {
    if (limit == 0) {
      throw std::runtime_error("tracked coefficient failure");
    }
    if (limit > 0) {
      --limit;
    }
  }

public:
  static int alive, initializations, copies, assignments;

  /*!
    \brief Check octagonal physical row values and controlled element
      lifetime failures.
    @verifies PPL-SPEC-000771
    @verifies PPL-SPEC-000775
    @verifies PPL-SPEC-000790
  */
  Tracked() : Base() {
    ++alive;
  }

  /*!
    \brief Check octagonal physical row values and controlled element
      lifetime failures.
    \param infinity Independent infinity classification or sign.
    \param dir Rounding request passed to the numerical operation.
    @verifies PPL-SPEC-000771
    @verifies PPL-SPEC-000775
    @verifies PPL-SPEC-000790
  */
  Tracked(const Plus_Infinity& infinity, Rounding_Dir dir)
    : Base(infinity, dir) {
    tick(initializations);
    ++alive;
  }

  /*!
    \brief Check octagonal physical row values and controlled element
      lifetime failures.
    \param other Second independently retained input value.
    @verifies PPL-SPEC-000771
    @verifies PPL-SPEC-000775
    @verifies PPL-SPEC-000790
  */
  Tracked(const Tracked& other) : Base(static_cast<const Base&>(other)) {
    tick(copies);
    ++alive;
  }

  /*!
    \brief Check octagonal physical row values and controlled element
      lifetime failures.
    \param other Second independently retained input value.
    \return Reference to the assigned control object.
    @verifies PPL-SPEC-000771
    @verifies PPL-SPEC-000775
    @verifies PPL-SPEC-000790
  */
  Tracked&
  operator=(const Tracked& other) {
    tick(copies);
    tick(assignments);
    assign_r(static_cast<Base&>(*this), static_cast<const Base&>(other),
             ROUND_NOT_NEEDED);
    return *this;
  }

  /*!
    \brief Check octagonal physical row values and controlled element
      lifetime failures.
    @verifies PPL-SPEC-000771
    @verifies PPL-SPEC-000775
    @verifies PPL-SPEC-000790
  */
  ~Tracked() {
    --alive;
  }

  /*!
    @verifies PPL-SPEC-000772
    @verifies PPL-SPEC-000773
    @verifies PPL-SPEC-000775
    @verifies PPL-SPEC-000776
    @verifies PPL-SPEC-000790
  */
  friend Result
  assign_r(Tracked& to, const Plus_Infinity& infinity, Rounding_Dir dir) {
    tick(initializations);
    return Parma_Polyhedra_Library::assign_r(static_cast<Base&>(to), infinity,
                                             dir);
  }
};

int Tracked::alive = 0;
int Tracked::initializations = -1;
int Tracked::copies = -1;
int Tracked::assignments = -1;
/*!
  @verifies PPL-SPEC-000772
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000775
  @verifies PPL-SPEC-000776
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000789
  @verifies PPL-SPEC-000790
*/
using Tracked_Matrix = OR_Matrix<Tracked>;

/*!
  @verifies PPL-SPEC-000772
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000775
  @verifies PPL-SPEC-000776
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000789
  @verifies PPL-SPEC-000790
*/
void
fill_tracked(Tracked_Matrix& m, int value) {
  for (auto i = m.element_begin(), end = m.element_end(); i != end; ++i) {
    assign_r(static_cast<Checked_Number<int, Extended_Number_Policy>&>(*i),
             value, ROUND_NOT_NEEDED);
  }
}

/*!
  @verifies PPL-SPEC-000772
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000775
  @verifies PPL-SPEC-000776
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000789
  @verifies PPL-SPEC-000790
*/
bool
tracked_values(const Tracked_Matrix& m, dimension_type n, int value) {
  if (!m.OK() || m.space_dimension() != n) {
    return false;
  }
  for (auto i = m.element_begin(), end = m.element_end(); i != end; ++i) {
    if (static_cast<const Checked_Number<int, Extended_Number_Policy>&>(*i) !=
        value) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000772
    @verifies PPL-SPEC-000773
    @verifies PPL-SPEC-000775
    @verifies PPL-SPEC-000776
    @verifies PPL-SPEC-000790
*/
bool
tracked_ownership_preparation_failures_and_retry() {
  {
    Tracked scalar(PLUS_INFINITY, ROUND_NOT_NEEDED);
    assign_r(scalar, PLUS_INFINITY, ROUND_NOT_NEEDED);
    if (!is_plus_infinity(scalar)) {
      return false;
    }
  }
  const int initially_alive = Tracked::alive;
  for (int step = 0; step < 24; ++step) {
    const long before = Test_Allocation::outstanding;
    Tracked::initializations = step;
    bool caught = false;
    try {
      Tracked_Matrix incomplete(3);
    } catch (const std::runtime_error&) {
      caught = true;
    }
    Tracked::initializations = -1;
    if (!caught || Tracked::alive != initially_alive ||
        Test_Allocation::outstanding != before) {
      return false;
    }
  }
  {
    Tracked_Matrix source(2), target(1);
    fill_tracked(source, 17);
    fill_tracked(target, -9);
    const int alive = Tracked::alive;
    for (int step = 0; step < 12; ++step) {
      const long before = Test_Allocation::outstanding;
      Tracked::copies = step;
      bool caught = false;
      try {
        Tracked_Matrix failed(source);
      } catch (const std::runtime_error&) {
        caught = true;
      }
      Tracked::copies = -1;
      if (!caught || Tracked::alive != alive ||
          Test_Allocation::outstanding != before ||
          !tracked_values(source, 2, 17)) {
        return false;
      }
      Tracked::copies = step;
      caught = false;
      try {
        target = source;
      } catch (const std::runtime_error&) {
        caught = true;
      }
      Tracked::copies = -1;
      if (!caught || Tracked::alive != alive ||
          Test_Allocation::outstanding != before ||
          !tracked_values(source, 2, 17) || !tracked_values(target, 1, -9)) {
        return false;
      }
    }
    target = source;
    if (!tracked_values(target, 2, 17)) {
      return false;
    }
    Tracked::copies = 0;
    Tracked::assignments = 0;
    Test_Allocation::countdown = 0;
    try {
      source.m_swap(target);
      swap(source, source);
    } catch (...) {
      Tracked::copies = -1;
      Tracked::assignments = -1;
      Test_Allocation::countdown = -1;
      return false;
    }
    Tracked::copies = -1;
    Tracked::assignments = -1;
    Test_Allocation::countdown = -1;
  }
  return Tracked::alive == initially_alive;
}

/*! @verifies PPL-SPEC-000775
    @verifies PPL-SPEC-000787
    @verifies PPL-SPEC-000789
    @verifies PPL-SPEC-000790
*/
bool
allocation_failure_preserves_old_values_and_partial_extension_is_replaceable() {
  for (unsigned operation = 0; operation < 6; ++operation) {
    Matrix source(3), target(1);
    fill(source, literal(3));
    fill(target, literal(1));
    const long before = Test_Allocation::outstanding;
    bool caught = false;
    Test_Allocation::countdown = 0;
    try {
      if (operation == 0) {
        Matrix failed(source);
      } else if (operation == 1) {
        target = source;
      } else if (operation == 2) {
        target.grow(6);
      } else if (operation == 3) {
        target.resize_no_copy(6);
      } else if (operation == 4) {
        Matrix failed(6);
      } else {
        OR_Matrix<Integer> failed(source);
      }
    } catch (const std::bad_alloc&) {
      caught = true;
    }
    Test_Allocation::countdown = -1;
    if (!caught || Test_Allocation::outstanding != before ||
        !matches(source, literal(3)) || !matches(target, literal(1))) {
      return false;
    }
    if (operation == 1) {
      target = source;
      if (!matches(target, literal(3))) {
        return false;
      }
    } else if (operation == 2) {
      target.grow(6);
      if (!infinite(target, 2)) {
        return false;
      }
    } else if (operation == 3) {
      target.resize_no_copy(6);
      if (!infinite(target, 2)) {
        return false;
      }
    }
  }
  const int initially_alive = Tracked::alive;
  for (bool no_copy : {false, true}) {
    for (int step = 0; step < 20; ++step) {
      Tracked_Matrix m(4), replacement(1);
      fill_tracked(replacement, 23);
      m.shrink(1);
      Tracked::initializations = step;
      bool caught = false;
      try {
        if (no_copy) {
          m.resize_no_copy(3);
        } else {
          m.grow(3);
        }
      } catch (const std::runtime_error&) {
        caught = true;
      }
      Tracked::initializations = -1;
      // A failed in-place extension has no ordinary matrix-value promise.
      // Replace it completely before asking for shape or coefficient values.
      if (!caught) {
        return false;
      }
      m = replacement;
      if (!tracked_values(m, 1, 23) || !tracked_values(replacement, 1, 23)) {
        return false;
      }
      m.clear();
      if (!m.OK() || m.space_dimension() != 0) {
        return false;
      }
    }
  }
  for (bool no_copy : {false, true}) {
    for (int step = 0; step < 24; ++step) {
      Tracked_Matrix m(1), replacement(1);
      fill_tracked(m, 17);
      fill_tracked(replacement, 23);
      const int alive = Tracked::alive;
      const long before = Test_Allocation::outstanding;
      Tracked::initializations = step;
      bool caught = false;
      try {
        if (no_copy) {
          m.resize_no_copy(3);
        } else {
          m.grow(3);
        }
      } catch (const std::runtime_error&) {
        caught = true;
      }
      Tracked::initializations = -1;
      if (!caught || Tracked::alive != alive ||
          Test_Allocation::outstanding != before ||
          !tracked_values(m, 1, 17)) {
        return false;
      }
      m = replacement;
      if (!tracked_values(m, 1, 23)) {
        return false;
      }
    }
  }
  for (int step = 0; step < 4; ++step) {
    Tracked_Matrix m(1), replacement(1);
    fill_tracked(m, 17);
    fill_tracked(replacement, 23);
    const int alive = Tracked::alive;
    const long before = Test_Allocation::outstanding;
    Tracked::assignments = step;
    bool caught = false;
    try {
      m.grow(3);
    } catch (const std::runtime_error&) {
      caught = true;
    }
    Tracked::assignments = -1;
    if (!caught || Tracked::alive != alive ||
        Test_Allocation::outstanding != before) {
      return false;
    }
    m = replacement;
    if (!tracked_values(m, 1, 23)) {
      return false;
    }
  }
  return Tracked::alive == initially_alive;
}
} // namespace

BEGIN_MAIN
DO_TEST(construction_copy_assignment_and_coordinate_equality);
DO_TEST(upward_conversion_matches_independent_signed_ceilings);
DO_TEST(row_values_flat_addresses_and_owner_swap);
DO_TEST(all_row_cursor_positions_and_independent_caches);
DO_TEST(growth_shrink_clear_and_discarding_resize_histories);
DO_TEST(tracked_ownership_preparation_failures_and_retry);
DO_TEST(
  allocation_failure_preserves_old_values_and_partial_extension_is_replaceable);
END_MAIN

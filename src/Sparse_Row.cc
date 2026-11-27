/* Sparse_Row class implementation (non-inline functions).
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

#include "ppl-config.h"
#include <ranges>
#include "Sparse_Row_defs.hh"
#include "Dense_Row_defs.hh"
#include <type_traits>

namespace PPL = Parma_Polyhedra_Library;

namespace {

/*! \brief Enumerates nonzero coefficients of a borrowed dense prefix.

  The source must remain live and unchanged while the bulk tree constructor
  consumes the previously counted nonzero entries. idx == sz is the end;
  dereference and index() require idx < sz.

  @satisfies PPL-SPEC-000284
*/
class Sparse_Row_from_Dense_Row_helper_iterator {
public:
  /*! \brief Binds r and selects the first nonzero slot below size.

    @satisfies PPL-SPEC-000284
  */
  Sparse_Row_from_Dense_Row_helper_iterator(const PPL::Dense_Row& r,
                                            PPL::dimension_type size)
    : row(r), sz(size), idx(0) {
    if ((sz != 0) && (row[0] == 0)) {
      ++(*this);
    }
  }

  /*! \brief Advances to the next nonzero slot or the prefix end.

    @satisfies PPL-SPEC-000284
  */
  Sparse_Row_from_Dense_Row_helper_iterator& operator++() & {
    PPL_ASSERT(idx < sz);
    ++idx;
    while ((idx < sz) && (row[idx] == 0)) {
      ++idx;
    }
    return *this;
  }

  /*!
    @satisfies PPL-SPEC-000284 */
  PPL::Coefficient_traits::const_reference
  operator*() const {
    PPL_ASSERT(idx < sz);
    return row[idx];
  }

  /*!
    @satisfies PPL-SPEC-000284 */
  PPL::dimension_type
  index() const {
    PPL_ASSERT(idx < sz);
    return idx;
  }

private:
  const PPL::Dense_Row& row;
  PPL::dimension_type sz;
  PPL::dimension_type idx;
};

/*! \brief Counts nonzero coefficients in row[0,sz).

  sz must not exceed row.size(); the result sizes the bulk tree input.

  @satisfies PPL-SPEC-000284
*/
PPL::dimension_type
Sparse_Row_from_Dense_Row_helper_function(const PPL::Dense_Row& row,
                                          PPL::dimension_type sz) {
  PPL::dimension_type count = 0;
  for (PPL::dimension_type i = sz; i-- > 0; ) {
    if (row[i] != 0) {
      ++count;
    }
  }
  return count;
}

} // namespace

PPL::Sparse_Row::Sparse_Row(const PPL::Dense_Row& row)
  : tree(Sparse_Row_from_Dense_Row_helper_iterator(row, row.size()),
         Sparse_Row_from_Dense_Row_helper_function(row, row.size())),
    size_(row.size()) {
  PPL_ASSERT(OK());
}

PPL::Sparse_Row::Sparse_Row(const Dense_Row& row, dimension_type sz,
                            dimension_type capacity)
  : tree(Sparse_Row_from_Dense_Row_helper_iterator
         (row, (row.size() < sz) ? row.size() : sz),
         Sparse_Row_from_Dense_Row_helper_function
         (row, (row.size() < sz) ? row.size() : sz)),
    size_(sz) {
  (void)capacity;
  PPL_ASSERT(OK());
}

PPL::Sparse_Row&
PPL::Sparse_Row::operator=(const PPL::Dense_Row& row) & {
  Sparse_Row tmp(row);
  swap(*this, tmp);
  PPL_ASSERT(OK());

  return *this;
}

void
PPL::Sparse_Row::swap_coefficients(dimension_type i, dimension_type j) {
  PPL_ASSERT(i < size_);
  PPL_ASSERT(j < size_);

  if (tree.empty()) {
    return;
  }

  using std::swap;

  iterator itr_i = tree.bisect(i);
  iterator itr_j = tree.bisect(j);
  if (itr_i.index() == i) {
    if (itr_j.index() == j) {
      // Both elements are in the tree.
      swap(*itr_i, *itr_j);
    }
    else {
      // i is in the tree, j is not.
      PPL_DIRTY_TEMP_COEFFICIENT(tmp);
      swap(*itr_i, tmp);
      (void) tree.erase(itr_i);
      // Now both iterators have been invalidated.
      itr_j = tree.insert(j);
      swap(*itr_j, tmp);
    }
  }
  else {
    if (itr_j.index() == j) {
      // j is in the tree, i is not.
      PPL_DIRTY_TEMP_COEFFICIENT(tmp);
      swap(*itr_j, tmp);
      // Now both iterators have been invalidated.
      (void) tree.erase(itr_j);
      itr_i = tree.insert(i);
      swap(*itr_i, tmp);
    }
    else {
      // Do nothing, elements are both non-stored zeroes.
    }
  }
}

PPL::Sparse_Row::iterator
PPL::Sparse_Row::reset(iterator first, iterator last) & {
  if (first == last) {
    return first;
  }

  PPL_ASSERT(first != end());
  --last;
  const dimension_type j = last.index();
  PPL_ASSERT(first.index() <= j);
  // We can't just compare first and last at each iteration, because last will
  // be invalidated by the first erase.
  while (first.index() < j) {
    first = reset(first);
  }

  first = reset(first);

  PPL_ASSERT(OK());
  return first;
}

void
PPL::Sparse_Row::reset_after(dimension_type i) {
  PPL_ASSERT(i < size_);

  iterator itr = lower_bound(i);
  // This is a const reference to an internal iterator, that is kept valid.
  // If we just stored a copy, that would be invalidated by the calls to
  // reset().
  const iterator& itr_end = end();

  while (itr != itr_end) {
    itr = reset(itr);
  }

  PPL_ASSERT(OK());
}

void
PPL::Sparse_Row::normalize() {
  // Compute the GCD of all the coefficients.
  PPL_DIRTY_TEMP_COEFFICIENT(gcd);
  const_iterator i = begin();
  const const_iterator i_end = end();
  for ( ; i != i_end; ++i) {
    Coefficient_traits::const_reference x_i = *i;
    if (const int x_i_sign = sgn(x_i); x_i_sign != 0) {
      gcd = x_i;
      if (x_i_sign < 0) {
        neg_assign(gcd);
      }
      goto compute_gcd;
    }
  }
  // We reach this point only if all the coefficients were zero.
  return;

 compute_gcd:
  if (gcd == 1) {
    return;
  }
  for (++i; i != i_end; ++i) {
    Coefficient_traits::const_reference x_i = *i;
    if (x_i != 0) {
      // Note: we use the ternary version instead of a more concise
      // gcd_assign(gcd, x_i) to take advantage of the fact that
      // `gcd' will decrease very rapidly (see D. Knuth, The Art of
      // Computer Programming, second edition, Section 4.5.2,
      // Algorithm C, and the discussion following it).  Our
      // implementation of gcd_assign(x, y, z) for checked numbers is
      // optimized for the case where `z' is smaller than `y', so that
      // on checked numbers we gain.  On the other hand, for the
      // implementation of gcd_assign(x, y, z) on GMP's unbounded
      // integers we cannot make any assumption, so here we draw.
      // Overall, we win.
      gcd_assign(gcd, x_i, gcd);
      if (gcd == 1) {
        return;
      }
    }
  }
  // Divide the coefficients by the GCD.
  for (auto& x_j : *this) {
    exact_div_assign(x_j, x_j, gcd);
  }

  PPL_ASSERT(OK());
}

namespace {

// The proved specialization is private to simplex row arithmetic. Its
// caller bounds each individual product and their sum before choosing it.
// The ordinary specialization retains the configured coefficient policy.
/*!
  \brief Implements exact whole-row or selected-window coefficient
    combinations, including sparse support merging and alias-safe source use.
  \tparam Proven Compile-time value selecting this operation or
    representation.
  \param value Coefficient updated in place.
  \param factor Scalar multiplier for the coefficient product.
  @satisfies PPL-SPEC-000298
  @satisfies PPL-SPEC-000299
*/
template <bool Proven>
#if defined(__GNUC__) || defined(__clang__)
__attribute__((always_inline))
#endif
inline void
multiply_row_entry(PPL::Coefficient& value,
                     PPL::Coefficient_traits::const_reference factor) {
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  if constexpr (Proven) {
    using Native = std::remove_cvref_t<decltype(value.raw_value())>;
    value.raw_value()
      = static_cast<Native>(value.raw_value() * factor.raw_value());
  }
  else
#endif
    value *= factor;
}

/*!
  \brief Implements exact whole-row or selected-window coefficient
    combinations, including sparse support merging and alias-safe source use.
  \tparam Proven Compile-time value selecting this operation or
    representation.
  \param value Coefficient updated in place.
  \param other Coefficient of the source row.
  \param factor Scalar multiplier for the coefficient product.
  @satisfies PPL-SPEC-000298
  @satisfies PPL-SPEC-000299
*/
template <bool Proven>
#if defined(__GNUC__) || defined(__clang__)
__attribute__((always_inline))
#endif
inline void
add_row_product(PPL::Coefficient& value,
                  PPL::Coefficient_traits::const_reference other,
                  PPL::Coefficient_traits::const_reference factor) {
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  if constexpr (Proven) {
    using Native = std::remove_cvref_t<decltype(value.raw_value())>;
    value.raw_value() = static_cast<Native>(value.raw_value()
                                           + other.raw_value()
                                               * factor.raw_value());
  }
  else
#endif
    PPL::add_mul_assign(value, other, factor);
}

/*! \brief Merges two stored supports into scaled coefficient sums.

  Both rows and the independent scalars must remain live and unchanged.
  The current key is the least unconsumed key of either input; from_i and
  from_j record which cursors contributed, so increment consumes each key
  once. Zero sums remain in this construction stream and are removed from
  the completed tree. The consumer must know the union's entry count:
  dereference and index() are unavailable after both inputs are exhausted.

  @satisfies PPL-SPEC-000298
*/
template <bool Proven>
class sparse_row_linear_combine_helper_iterator {
public:
  /*!
    @satisfies PPL-SPEC-000298 */
  sparse_row_linear_combine_helper_iterator(
    const PPL::Sparse_Row& x, const PPL::Sparse_Row& y,
    PPL::Coefficient_traits::const_reference coeff1_1,
    PPL::Coefficient_traits::const_reference coeff2_1)
    : coeff1(coeff1_1), coeff2(coeff2_1) {
    i = x.begin();
    i_end = x.end();
    j = y.begin();
    j_end = y.end();
    update_current_data();
  }

  /*! \brief Consumes the contributing keys and prepares their successor.

    @satisfies PPL-SPEC-000298
  */
  void operator++() {
    if (from_i) {
      ++i;
    }
    if (from_j) {
      ++j;
    }
    update_current_data();
  }

  /*!
    @satisfies PPL-SPEC-000298 */
  PPL::Coefficient_traits::const_reference operator*() & {
    return current_value;
  }

  /*!
    @satisfies PPL-SPEC-000298 */
  PPL::dimension_type index() {
    return current_index;
  }

private:
  /*! \brief Selects the least pending key and caches its scaled sum.

    @satisfies PPL-SPEC-000298
  */
  void update_current_data() {
    if (i == i_end) {
      if (j == j_end) {
        return;
      }
      else {
        // i == i_end, j != j_end, so use j.
        current_index = j.index();
        current_value = *j;
        multiply_row_entry<Proven>(current_value, coeff2);
        from_i = false;
        from_j = true;
      }
    }
    else {
      if (j == j_end) {
        // i != i_end, j == j_end, so use i.
        current_index = i.index();
        current_value = *i;
        multiply_row_entry<Proven>(current_value, coeff1);
        from_i = true;
        from_j = false;
      }
      else {
        // i != i_end and j != j_end.
        if (i.index() < j.index()) {
          // i.index() < j.index(), so use i.
          current_index = i.index();
          current_value = *i;
          multiply_row_entry<Proven>(current_value, coeff1);
          from_i = true;
          from_j = false;
        }
        else {
          if (i.index() != j.index()) {
            PPL_ASSERT(i.index() > j.index());
            // i.index() > j.index(), so use j.
            current_index = j.index();
            current_value = *j;
            multiply_row_entry<Proven>(current_value, coeff2);
            from_i = false;
            from_j = true;
          }
          else {
            // i.index() == j.index(), so use both i and j.
            current_index = i.index();
            current_value = *i;
            multiply_row_entry<Proven>(current_value, coeff1);
            add_row_product<Proven>(current_value, *j, coeff2);
            from_i = true;
            from_j = true;
          }
        }
      }
    }
    PPL_ASSERT(!from_i || i != i_end);
    PPL_ASSERT(!from_j || j != j_end);
  }

  PPL::Coefficient_traits::const_reference coeff1;
  PPL::Coefficient_traits::const_reference coeff2;
  PPL::Sparse_Row::const_iterator i;
  PPL::Sparse_Row::const_iterator i_end;
  PPL::Sparse_Row::const_iterator j;
  PPL::Sparse_Row::const_iterator j_end;
  PPL::Coefficient current_value;
  PPL::dimension_type current_index{};
  bool from_i = false;
  bool from_j = false;
};

} // namespace

/*!
  \brief Implements exact whole-row or selected-window coefficient
    combinations, including sparse support merging and alias-safe source use.
  \tparam Proven Compile-time value selecting this operation or
    representation.
  \param y Source value for the indicated operation.
  \param coeff1 Multiplier of the receiver row.
  \param coeff2 Multiplier of the source row.
  @satisfies PPL-SPEC-000298
  @satisfies PPL-SPEC-000299
*/
template <bool Proven>
#if defined(__GNUC__) || defined(__clang__)
__attribute__((always_inline))
#endif
inline void
PPL::Sparse_Row::linear_combine_impl(const Sparse_Row& y,
                                Coefficient_traits::const_reference coeff1,
                                Coefficient_traits::const_reference coeff2) {
  PPL_ASSERT(coeff1 != 0);
  PPL_ASSERT(coeff2 != 0);
  PPL_ASSERT(this != &y);

  if (coeff1 == 1) {
    // Optimize for this special case.
    iterator i = end();
    for (auto j = y.begin(), j_end = y.end(); j != j_end; ++j) {
      i = insert(i, j.index());
      add_row_product<Proven>(*i, *j, coeff2);
      if (*i == 0) {
        i = reset(i);
      }
    }
    return;
  }

  dimension_type counter = 0;
  // Count the number of elements that are stored in y but not in *this.
  {
    iterator i = begin();
    const iterator i_end = end();
    const_iterator j = y.begin();
    const const_iterator j_end = y.end();
    if (i != i_end) {
      while (j != j_end) {
        PPL_ASSERT(i != i_end);
        if (i.index() == j.index()) {
          ++i;
          ++j;
          if (i == i_end) {
            break;
          }
        }
        else {
          if (i.index() < j.index()) {
            i = lower_bound(i, j.index());
            if (i == i_end) {
              break;
            }
          }
          else {
            PPL_ASSERT(i.index() > j.index());
            ++counter;
            ++j;
          }
        }
      }
    }
    PPL_ASSERT(i == i_end || j == j_end);
    for ( ; j != j_end; ++j) {
      ++counter;
    }
  }
  // This condition is arbitrary. Changing it affects performance but not
  // correctness. The values have been tuned using some ppl_lpsol benchmarks
  // on 2 October 2010.
  // Numerator of the benchmark-derived direct-insertion threshold.
  constexpr dimension_type direct_insertion_ratio_numerator = 7;
  // Denominator of the direct-insertion threshold.
  constexpr dimension_type direct_insertion_ratio_denominator = 64;
  if ((counter == 0)
      || (counter < ((direct_insertion_ratio_numerator * size())
                    / direct_insertion_ratio_denominator))) {
    // Few insertions needed, do them directly.
    iterator i = begin();
    // This is a const reference to an internal iterator, that is kept valid.
    // If we just stored a copy, that would be invalidated by the calls to
    // reset() and insert().
    const iterator& i_end = end();
    const_iterator j = y.begin();
    const const_iterator j_end = y.end();
    while ((i != i_end) && (j != j_end)) {
      if (i.index() == j.index()) {
        multiply_row_entry<Proven>(*i, coeff1);
        add_row_product<Proven>(*i, *j, coeff2);
        if (*i == 0) {
          i = reset(i);
        }
        else {
          ++i;
        }
        ++j;
      }
      else {
        if (i.index() < j.index()) {
          multiply_row_entry<Proven>(*i, coeff1);
          ++i;
        }
        else {
          PPL_ASSERT(i.index() > j.index());
          i = insert(i, j.index(), *j);
          multiply_row_entry<Proven>(*i, coeff2);
          ++i;
          ++j;
        }
      }
    }
    PPL_ASSERT(i == i_end || j == j_end);
    for ( ; i != i_end; ++i) {
      multiply_row_entry<Proven>(*i, coeff1);
    }
    for ( ; j != j_end; ++j) {
      i = insert(i, j.index(), *j);
      multiply_row_entry<Proven>(*i, coeff2);
    }
  }
  else {
    // Too many insertions needed, a full copy is probably faster than
    // inserting all those new elements into *this.
    CO_Tree new_tree(sparse_row_linear_combine_helper_iterator<Proven>(*this, y,
                                                                coeff1,
                                                                coeff2),
                     counter + tree.size());
    tree.m_swap(new_tree);

    // Now remove stored zeroes.
    iterator i = begin();
    // Note that end() can not be called only once, because reset()
    // invalidates all iterators.
    while (i != end()) {
      if (*i == 0) {
#ifndef NDEBUG
        const dimension_type old_index = i.index();
#endif
        i = reset(i);
        PPL_ASSERT(find(old_index) == end());
      }
      else {
        ++i;
      }
    }
  }
}

void
PPL::Sparse_Row::linear_combine(const Sparse_Row& y,
                                Coefficient_traits::const_reference coeff1,
                                Coefficient_traits::const_reference coeff2) {
  linear_combine_impl<false>(y, coeff1, coeff2);
}

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
void
PPL::Sparse_Row::linear_combine_representable(
    const Sparse_Row& y, Coefficient_traits::const_reference coeff1,
    Coefficient_traits::const_reference coeff2) {
  linear_combine_impl<true>(y, coeff1, coeff2);
}
#endif

void
PPL::Sparse_Row::linear_combine(const Sparse_Row& y,
                                Coefficient_traits::const_reference c1,
                                Coefficient_traits::const_reference c2,
                                dimension_type start, dimension_type end) {
  PPL_ASSERT(c1 != 0);
  PPL_ASSERT(c2 != 0);
  PPL_ASSERT(this != &y);

  if (c1 == 1) {
    if (c2 == 1) {
      // Optimized implementation for c1==1, c2==1.
      iterator i = this->end();
      for (auto j = y.lower_bound(start),
             j_end = y.lower_bound(end); j != j_end; ++j) {
        i = insert(i, j.index());
        *i += *j;
        if (*i == 0) {
          i = reset(i);
        }
      }
      return;
    }
    if (c2 == -1) {
      // Optimized implementation for c1==1, c2==-1.
      iterator i = this->end();
      for (auto j = y.lower_bound(start),
             j_end = y.lower_bound(end); j != j_end; ++j) {
        i = insert(i, j.index());
        *i -= *j;
        if (*i == 0) {
          i = reset(i);
        }
      }
      return;
    }
    // Optimized implementation for c1==1.
    iterator i = this->end();
    for (auto j = y.lower_bound(start),
           j_end = y.lower_bound(end); j != j_end; ++j) {
      i = insert(i, j.index());
      add_mul_assign(*i, *j, c2);
      if (*i == 0) {
        i = reset(i);
      }
    }
    return;
  }

  if (c2 == 1) {
    // Optimized implementation for c2==1.
    iterator i = lower_bound(start);
    // This is a const reference to an internal iterator, that is kept valid.
    // If we just stored a copy, that would be invalidated by the calls to
    // reset() and insert().
    const iterator& i_end = this->end();
    const_iterator j = y.lower_bound(start);
    const const_iterator j_end = y.lower_bound(end);
    while ((i != i_end) && (i.index() < end) && (j != j_end)) {
      if (i.index() == j.index()) {
        (*i) *= c1;
        *i += *j;
        if (*i == 0) {
          i = reset(i);
        }
        else {
          ++i;
        }
        ++j;
      }
      else {
        if (i.index() < j.index()) {
          (*i) *= c1;
          ++i;
        }
        else {
          PPL_ASSERT(i.index() > j.index());
          i = insert(i, j.index(), *j);
          ++i;
          ++j;
        }
      }
    }
    PPL_ASSERT(i == i_end || i.index() >= end || j == j_end);
    for ( ; (i != i_end) && (i.index() < end); ++i) {
      (*i) *= c1;
    }
    for ( ; j != j_end; ++j) {
      i = insert(i, j.index(), *j);
    }
    return;
  }

  if (c2 == -1) {
    // Optimized implementation for c2==-1.
    iterator i = lower_bound(start);
    // This is a const reference to an internal iterator, that is kept valid.
    // If we just stored a copy, that would be invalidated by the calls to
    // reset() and insert().
    const iterator& i_end = this->end();
    const_iterator j = y.lower_bound(start);
    const const_iterator j_end = y.lower_bound(end);
    while ((i != i_end) && (i.index() < end) && (j != j_end)) {
      if (i.index() == j.index()) {
        (*i) *= c1;
        *i -= *j;
        if (*i == 0) {
          i = reset(i);
        }
        else {
          ++i;
        }
        ++j;
      }
      else {
        if (i.index() < j.index()) {
          (*i) *= c1;
          ++i;
        }
        else {
          PPL_ASSERT(i.index() > j.index());
          i = insert(i, j.index(), *j);
          neg_assign(*i);
          ++i;
          ++j;
        }
      }
    }
    PPL_ASSERT(i == i_end || i.index() >= end || j == j_end);
    for ( ; (i != i_end) && (i.index() < end); ++i) {
      (*i) *= c1;
    }
    for ( ; j != j_end; ++j) {
      i = insert(i, j.index(), *j);
      neg_assign(*i);
    }
    return;
  }

  iterator i = lower_bound(start);
  // This is a const reference to an internal iterator, that is kept valid.
  // If we just stored a copy, that would be invalidated by the calls to
  // reset() and insert().
  const iterator& i_end = this->end();
  const_iterator j = y.lower_bound(start);
  const const_iterator j_end = y.lower_bound(end);
  while ((i != i_end) && (i.index() < end) && (j != j_end)) {
    if (i.index() == j.index()) {
      (*i) *= c1;
      add_mul_assign(*i, *j, c2);
      if (*i == 0) {
        i = reset(i);
      }
      else {
        ++i;
      }
      ++j;
    }
    else {
      if (i.index() < j.index()) {
        (*i) *= c1;
        ++i;
      }
      else {
        PPL_ASSERT(i.index() > j.index());
        i = insert(i, j.index(), *j);
        (*i) *= c2;
        ++i;
        ++j;
      }
    }
  }
  PPL_ASSERT(i == i_end || i.index() >= end || j == j_end);
  for ( ; (i != i_end) && (i.index() < end); ++i) {
    (*i) *= c1;
  }
  for ( ; j != j_end; ++j) {
    i = insert(i, j.index(), *j);
    (*i) *= c2;
  }
}

void
PPL::Sparse_Row::ascii_dump(std::ostream& s) const {
  // Serialize the logical size separately from the occupied-entry count.
  // Emit all stored entries, including stored zeroes, in ascending key order.
  s << "size " << size_ << ' ';
  dimension_type n_elements = 0;
  for (auto i = begin(), i_end = end(); i != i_end; ++i) {
    ++n_elements;
  }
  s << "elements " << n_elements << ' ';
  for (auto i = begin(), i_end = end(); i != i_end; ++i) {
    s << "[ " << i.index() << " ]= " << *i << ' ';
  }
  s << "\n";
}

PPL_OUTPUT_DEFINITIONS_ASCII_ONLY(Sparse_Row)

/*!
  @satisfies PPL-SPEC-000302
*/
bool
PPL::Sparse_Row::ascii_load(std::istream& s) {
  // Read the serialized shape before replacing the retained coefficients.
  // A failed extraction can leave a partially loaded object; this operation
  // does not promise rollback to the previous value.
  std::string str;
  if (!(s >> str) || (str != "size")) {
    return false;
  }
  dimension_type new_size{};
  if (!Implementation::ascii_load_unsigned(s, new_size)) {
    return false;
  }

  if (!(s >> str) || (str != "elements")) {
    return false;
  }

  dimension_type n_elements{};
  if (!Implementation::ascii_load_unsigned(s, n_elements)
      || n_elements > new_size || n_elements > max_size()) {
    return false;
  }

  clear();
  size_ = new_size;
  dimension_type previous_key{};
  PPL_DIRTY_TEMP_COEFFICIENT(current_data);
  for (dimension_type i = 0; i < n_elements; ++i) {
    dimension_type current_key{};
    if (!(s >> str) || (str != "[")) {
      return false;
    }
    if (!Implementation::ascii_load_unsigned(s, current_key)
        || current_key >= size_ || (i != 0 && current_key <= previous_key)) {
      return false;
    }
    if (!(s >> str) || (str != "]=")) {
      return false;
    }
    if (!(s >> current_data)) {
      return false;
    }
    (void) tree.insert(current_key, current_data);
    previous_key = current_key;
  }
  PPL_ASSERT(OK());
  return true;
}

bool
PPL::Sparse_Row::OK() const {
  if (begin() == end()) {
    return true;
  }
  const_iterator last = end();
  --last;
  return (last.index() < size_);
}

bool
PPL::Sparse_Row::OK(dimension_type /* capacity */) const {
  return OK();
}

/*! \relates Parma_Polyhedra_Library::Sparse_Row */
bool
PPL::operator==(const Sparse_Row& x, const Sparse_Row& y) {
  // Merge the ordered coefficient streams. An index absent from one row
  // contributes zero; check unmatched tails rather than requiring identical
  // storage patterns.
  if (x.size() != y.size()) {
    return false;
  }
  Sparse_Row::const_iterator i = x.begin();
  const Sparse_Row::const_iterator i_end = x.end();
  Sparse_Row::const_iterator j = y.begin();
  const Sparse_Row::const_iterator j_end = y.end();
  while ((i != i_end) && (j != j_end)) {
    if (i.index() == j.index()) {
      if (*i != *j) {
        return false;
      }
      ++i;
      ++j;
    }
    else {
      if (i.index() < j.index()) {
        if (*i != 0) {
          return false;
        }
        ++i;
      }
      else {
        PPL_ASSERT(i.index() > j.index());
        if (*j != 0) {
          return false;
        }
        ++j;
      }
    }
  }
  for ( ; i != i_end; ++i) {
    if (*i != 0) {
      return false;
    }
  }
  for ( ; j != j_end; ++j) {
    if (*j != 0) {
      return false;
    }
  }
  return true;
}

/*! \relates Parma_Polyhedra_Library::Sparse_Row */
bool
PPL::operator!=(const Sparse_Row& x, const Sparse_Row& y) {
  return !(x == y);
}

bool
PPL::operator==(const Dense_Row& x, const Sparse_Row& y) {
  // Match dense coefficients against ordered sparse entries, treating
  // every missing sparse index as zero.
  if (x.size() != y.size()) {
    return false;
  }
  Sparse_Row::const_iterator itr = y.end();
  for (dimension_type i = 0; i < x.size(); ++i) {
    itr = y.lower_bound(itr, i);
    if ((itr != y.end()) && (itr.index() == i)) {
      if (x[i] != *itr) {
        return false;
      }
    }
    else {
      if (x[i] != 0) {
        return false;
      }
    }
  }
  return true;
}

bool
PPL::operator!=(const Dense_Row& x, const Sparse_Row& y) {
  return !(x == y);
}

bool
PPL::operator==(const Sparse_Row& x, const Dense_Row& y) {
  return y == x;
}

bool
PPL::operator!=(const Sparse_Row& x, const Dense_Row& y) {
  return !(x == y);
}

/*! Combines all target coordinates, including a shorter donor's zero tail.
    @satisfies PPL-SPEC-000298 Scales stored target entries beyond the donor.
*/
void
PPL::linear_combine(Sparse_Row& x, const Dense_Row& y,
                    Coefficient_traits::const_reference coeff1,
                    Coefficient_traits::const_reference coeff2) {
  // Combine the dense source with ordered sparse target positions.
  // Insert only nonzero contributions, erase cancellations, and use the
  // updated iterator after changes that can invalidate tree positions.
  PPL_ASSERT(x.size() >= y.size());
  PPL_ASSERT(coeff1 != 0);
  PPL_ASSERT(coeff2 != 0);

  Sparse_Row::iterator itr = x.end();

  for (dimension_type i = 0; i < y.size(); ++i) {
    itr = x.lower_bound(itr, i);
    if ((itr == x.end()) || (itr.index() != i)) {
      if (y[i] == 0) {
        continue;
      }
      itr = x.insert(itr, i, y[i]);
      (*itr) *= coeff2;
      PPL_ASSERT((*itr) != 0);
    }
    else {
      PPL_ASSERT(itr.index() == i);
      (*itr) *= coeff1;
      add_mul_assign(*itr, y[i], coeff2);
      if (*itr == 0) {
        itr = x.reset(itr);
      }
    }
  }

  if ((x.size() > y.size()) && (coeff1 != 1)) {
    for (auto& coefficient :
         std::ranges::subrange(x.lower_bound(y.size()),
                               x.end())) {
      coefficient *= coeff1;
    }
  }
}

void
PPL::linear_combine(Sparse_Row& x, const Dense_Row& y,
                    Coefficient_traits::const_reference c1,
                    Coefficient_traits::const_reference c2,
                    dimension_type start, dimension_type end) {
  // Combine the dense source with ordered sparse target positions.
  // Insert only nonzero contributions, erase cancellations, and use the
  // updated iterator after changes that can invalidate tree positions.
  PPL_ASSERT(c1 != 0);
  PPL_ASSERT(c2 != 0);
  PPL_ASSERT(start <= end);
  PPL_ASSERT(end <= x.size());
  PPL_ASSERT(end <= y.size());

  Sparse_Row::iterator itr = x.lower_bound(start);

  if (c1 == 1) {
    if (c2 == 1) {
      for (dimension_type i = start; i < end; ++i) {
        PPL_ASSERT(itr == x.end() || itr.index() + 1 >= i);
        if ((itr != x.end()) && (itr.index() < i)) {
          ++itr;
        }
        PPL_ASSERT(itr == x.end() || itr.index() >= i);
        if ((itr == x.end()) || (itr.index() != i)) {
          if (y[i] == 0) {
            continue;
          }
          itr = x.insert(itr, i, y[i]);
          PPL_ASSERT((*itr) != 0);
        }
        else {
          PPL_ASSERT(itr.index() == i);
          (*itr) += y[i];
          if (*itr == 0) {
            itr = x.reset(itr);
          }
        }
      }
      return;
    }
    if (c2 == -1) {
      for (dimension_type i = start; i < end; ++i) {
        PPL_ASSERT(itr == x.end() || itr.index() + 1 >= i);
        if ((itr != x.end()) && (itr.index() < i)) {
          ++itr;
        }
        PPL_ASSERT(itr == x.end() || itr.index() >= i);
        if ((itr == x.end()) || (itr.index() != i)) {
          if (y[i] == 0) {
            continue;
          }
          itr = x.insert(itr, i, y[i]);
          neg_assign(*itr);
          PPL_ASSERT((*itr) != 0);
        }
        else {
          PPL_ASSERT(itr.index() == i);
          (*itr) -= y[i];
          if (*itr == 0) {
            itr = x.reset(itr);
          }
        }
      }
      return;
    }
    for (dimension_type i = start; i < end; ++i) {
      PPL_ASSERT(itr == x.end() || itr.index() + 1 >= i);
      if ((itr != x.end()) && (itr.index() < i)) {
        ++itr;
      }
      PPL_ASSERT(itr == x.end() || itr.index() >= i);
      if ((itr == x.end()) || (itr.index() != i)) {
        if (y[i] == 0) {
          continue;
        }
        itr = x.insert(itr, i, y[i]);
        (*itr) *= c2;
        PPL_ASSERT((*itr) != 0);
      }
      else {
        PPL_ASSERT(itr.index() == i);
        add_mul_assign(*itr, y[i], c2);
        if (*itr == 0) {
          itr = x.reset(itr);
        }
      }
    }
    return;
  }

  if (c2 == 1) {
    for (dimension_type i = start; i < end; ++i) {
      PPL_ASSERT(itr == x.end() || itr.index() + 1 >= i);
      if ((itr != x.end()) && (itr.index() < i)) {
        ++itr;
      }
      PPL_ASSERT(itr == x.end() || itr.index() >= i);
      if ((itr == x.end()) || (itr.index() != i)) {
        if (y[i] == 0) {
          continue;
        }
        itr = x.insert(itr, i, y[i]);
        PPL_ASSERT((*itr) != 0);
      }
      else {
        PPL_ASSERT(itr.index() == i);
        (*itr) *= c1;
        (*itr) += y[i];
        if (*itr == 0) {
          itr = x.reset(itr);
        }
      }
    }
    return;
  }
  if (c2 == -1) {
    for (dimension_type i = start; i < end; ++i) {
      PPL_ASSERT(itr == x.end() || itr.index() + 1 >= i);
      if ((itr != x.end()) && (itr.index() < i)) {
        ++itr;
      }
      PPL_ASSERT(itr == x.end() || itr.index() >= i);
      if ((itr == x.end()) || (itr.index() != i)) {
        if (y[i] == 0) {
          continue;
        }
        itr = x.insert(itr, i, y[i]);
        neg_assign(*itr);
        PPL_ASSERT((*itr) != 0);
      }
      else {
        PPL_ASSERT(itr.index() == i);
        (*itr) *= c1;
        (*itr) -= y[i];
        if (*itr == 0) {
          itr = x.reset(itr);
        }
      }
    }
    return;
  }

  for (dimension_type i = start; i < end; ++i) {
    PPL_ASSERT(itr == x.end() || itr.index() + 1 >= i);
    if ((itr != x.end()) && (itr.index() < i)) {
      ++itr;
    }
    PPL_ASSERT(itr == x.end() || itr.index() >= i);
    if ((itr == x.end()) || (itr.index() != i)) {
      if (y[i] == 0) {
        continue;
      }
      itr = x.insert(itr, i, y[i]);
      (*itr) *= c2;
      PPL_ASSERT((*itr) != 0);
    }
    else {
      PPL_ASSERT(itr.index() == i);
      (*itr) *= c1;
      add_mul_assign(*itr, y[i], c2);
      if (*itr == 0) {
        itr = x.reset(itr);
      }
    }
  }
}

void
PPL::linear_combine(Dense_Row& x, const Sparse_Row& y,
                    Coefficient_traits::const_reference coeff1,
                    Coefficient_traits::const_reference coeff2) {
  // When the target scale is one, visit only stored source entries.
  // Otherwise scale every dense coefficient, adding source contributions
  // where the ordered sparse iterator has a matching index.
  PPL_ASSERT(x.size() >= y.size());
  if (coeff1 == 1) {
    for (auto i = y.begin(),
           i_end = y.end(); i != i_end; ++i) {
      add_mul_assign(x[i.index()], *i, coeff2);
    }
    return;
  }

  Sparse_Row::const_iterator itr = y.end();

  for (dimension_type i = 0; i < x.size(); ++i) {
    x[i] *= coeff1;

    itr = y.lower_bound(itr, i);

    if ((itr == y.end()) || (itr.index() != i)) {
      continue;
    }

    add_mul_assign(x[i], *itr, coeff2);
  }
}

void
PPL::linear_combine(Dense_Row& x, const Sparse_Row& y,
                    Coefficient_traits::const_reference c1,
                    Coefficient_traits::const_reference c2,
                    dimension_type start, dimension_type end) {
  // When the target scale is one, visit only stored source entries.
  // Otherwise scale every dense coefficient, adding source contributions
  // where the ordered sparse iterator has a matching index.
  PPL_ASSERT(start <= end);
  PPL_ASSERT(end <= x.size());
  PPL_ASSERT(end <= y.size());
  PPL_ASSERT(c1 != 0);
  PPL_ASSERT(c2 != 0);

  Sparse_Row::const_iterator itr = y.lower_bound(start);

  if (c1 == 1) {
    const Sparse_Row::const_iterator itr_end = y.lower_bound(end);
    if (c2 == 1) {
      for ( ; itr != itr_end; ++itr) {
        x[itr.index()] += *itr;
      }
      return;
    }
    if (c2 == -1) {
      for ( ; itr != itr_end; ++itr) {
        x[itr.index()] -= *itr;
      }
      return;
    }
    for ( ; itr != itr_end; ++itr) {
      add_mul_assign(x[itr.index()], *itr, c2);
    }
    return;
  }

  if (c2 == 1) {
    for (dimension_type i = start; i < end; ++i) {
      x[i] *= c1;

      PPL_ASSERT(itr == y.end() || itr.index() + 1 >= i);
      if ((itr != y.end()) && (itr.index() < i)) {
        ++itr;
      }
      PPL_ASSERT(itr == y.end() || itr.index() >= i);

      if ((itr == y.end()) || (itr.index() != i)) {
        continue;
      }

      x[i] += *itr;
    }
    return;
  }
  if (c2 == -1) {
    for (dimension_type i = start; i < end; ++i) {
      x[i] *= c1;

      PPL_ASSERT(itr == y.end() || itr.index() + 1 >= i);
      if ((itr != y.end()) && (itr.index() < i)) {
        ++itr;
      }
      PPL_ASSERT(itr == y.end() || itr.index() >= i);

      if ((itr == y.end()) || (itr.index() != i)) {
        continue;
      }

      x[i] -= *itr;
    }
    return;
  }

  for (dimension_type i = start; i < end; ++i) {
    x[i] *= c1;

    PPL_ASSERT(itr == y.end() || itr.index() + 1 >= i);
    if ((itr != y.end()) && (itr.index() < i)) {
      ++itr;
    }
    PPL_ASSERT(itr == y.end() || itr.index() >= i);

    if ((itr == y.end()) || (itr.index() != i)) {
      continue;
    }

    add_mul_assign(x[i], *itr, c2);
  }
}

void
PPL::linear_combine(Sparse_Row& x, const Sparse_Row& y,
                    Coefficient_traits::const_reference coeff1,
                    Coefficient_traits::const_reference coeff2) {
  x.linear_combine(y, coeff1, coeff2);
}

void
PPL::linear_combine(Sparse_Row& x, const Sparse_Row& y,
                    Coefficient_traits::const_reference c1,
                    Coefficient_traits::const_reference c2,
                    dimension_type start, dimension_type end) {
  // Apply the scaled sparse-row combination to the selected half-open
  // coordinate window through the owning row implementation.
  x.linear_combine(y, c1, c2, start, end);
}

void
PPL::swap(Sparse_Row& x, Dense_Row& y) {
  Dense_Row new_dense(x.size(), x.size());

  for (auto i = x.begin(), i_end = x.end();
       i != i_end; ++i) {
    swap(new_dense[i.index()], *i);
  }

  // NOTE: This copies the coefficients, but it could steal them.
  // Implementing a stealing-based algorithm takes a lot of time and it's
  // probably not worth it.
  Sparse_Row new_sparse(y);

  swap(new_dense, y);
  swap(new_sparse, x);
}

void
PPL::swap(Dense_Row& x, Sparse_Row& y) {
  swap(y, x);
}

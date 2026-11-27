/* Dense_Row class implementation (non-inline functions).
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
#include "Dense_Row_defs.hh"
#include "Coefficient_defs.hh"
#include "Coefficient_relocation.hh"
#include "assertions.hh"
#include "Sparse_Row_defs.hh"
#include <iostream>
#include <iomanip>
#include <memory>

namespace PPL = Parma_Polyhedra_Library;

PPL::Dense_Row::Dense_Row(const Sparse_Row& y,
                          const dimension_type sz,
                          const dimension_type capacity) {
  resize(sz, capacity);
  for (auto i = y.begin(),
         i_end = y.lower_bound(std::min(y.size(), sz)); i != i_end; ++i) {
    (*this)[i.index()] = *i;
  }
  PPL_ASSERT(OK());
}

void
PPL::Dense_Row::resize(const dimension_type new_size) {
  if (new_size <= size()) {
    shrink(new_size);
  }
  else {
    if (new_size > capacity()) {
      // Reallocation is required.
      // Storage comes from coeff_allocator, so growth must use the same
      // allocator and relocate the live coefficients before deallocation.
      // Geometric growth amortizes repeated small expansions.
      const dimension_type old_capacity = capacity();
      const dimension_type increment = old_capacity / 2;
      const dimension_type grown_capacity =
        increment > max_size() - old_capacity
        ? max_size() : old_capacity + increment;
      const dimension_type new_capacity = std::max(new_size, grown_capacity);
      Coefficient* const new_vec = impl.coeff_allocator.allocate(new_capacity);

      if (impl.vec != nullptr) {

        relocate_coefficients(new_vec, impl.vec, impl.size);

        impl.coeff_allocator.deallocate(impl.vec, impl.capacity);
      }

      impl.vec = new_vec;
      impl.capacity = new_capacity;
    }
    PPL_ASSERT(new_size <= impl.capacity);
    // Construct the additional elements.
    while (impl.size != new_size) {
      std::construct_at(impl.vec + impl.size);
      ++impl.size;
    }
  }
  PPL_ASSERT(size() == new_size);
  PPL_ASSERT(OK());
}

void
PPL::Dense_Row::resize(const dimension_type new_size,
                       const dimension_type new_capacity) {
  // Treat live size and allocated capacity separately: destroy truncated
  // objects, construct added ones and relocate retained coefficients only
  // when the capacity changes.
  PPL_ASSERT(new_size <= new_capacity);

  if (new_capacity == 0) {
    destroy();
    impl.vec = nullptr;
    impl.size = 0;
    impl.capacity = 0;

    PPL_ASSERT(size() == new_size);
    PPL_ASSERT(capacity() == new_capacity);
    PPL_ASSERT(OK());

    return;
  }

  if (new_capacity < capacity()) {

    if (new_size < size()) {
      shrink(new_size);
    }

    Coefficient* const new_vec = impl.coeff_allocator.allocate(new_capacity);

    PPL_ASSERT(impl.vec != nullptr);

    relocate_coefficients(new_vec, impl.vec, impl.size);

    impl.coeff_allocator.deallocate(impl.vec, impl.capacity);

    impl.vec = new_vec;
    impl.capacity = new_capacity;
  }
  else {
    if (new_capacity > capacity()) {

      Coefficient* const new_vec = impl.coeff_allocator.allocate(new_capacity);

      if (impl.vec != nullptr) {

        relocate_coefficients(new_vec, impl.vec, impl.size);

        impl.coeff_allocator.deallocate(impl.vec, impl.capacity);
      }

      impl.vec = new_vec;
      impl.capacity = new_capacity;
    }
  }

  // Size and capacity may change independently, or capacity may stay fixed.
  resize(new_size);

  PPL_ASSERT(size() == new_size);
  PPL_ASSERT(capacity() == new_capacity);
  PPL_ASSERT(OK());
}

void
PPL::Dense_Row::clear() {
  for (auto& coefficient : *this) {
    coefficient = 0;
  }
}

void
PPL::Dense_Row::add_zeroes_and_shift(const dimension_type n,
                                     const dimension_type i) {
  PPL_ASSERT(i <= size());
  const dimension_type new_size = size() + n;
  if (new_size > capacity()) {
    Dense_Row new_row;
    const dimension_type new_capacity = compute_capacity(new_size, max_size());
    // This may throw.
    new_row.impl.vec = new_row.impl.coeff_allocator.allocate(new_capacity);
    new_row.impl.capacity = new_capacity;

    dimension_type j = i;
    try {
      // Construct coefficients with value 0 in
      // new_row.impl.vec[i ... i + n - 1]
      for ( ; j < (i + n); ++j) {
        std::construct_at(new_row.impl.vec + j, 0);
      }
    } catch (...) {
      // Destroy the zeroes constructed so far.
      while (j != i) {
        --j;
        std::destroy_at(new_row.impl.vec + j);
      }
      // The new_row's destructor will de-allocate the memory.
      throw;
    }

    // Transfer ownership of the existing coefficients without copying limbs.
    if (impl.vec != nullptr) {
      relocate_coefficients(new_row.impl.vec, impl.vec, i);
      relocate_coefficients(new_row.impl.vec + i + n, impl.vec + i,
                            impl.size - i);
    }

    using std::swap;
    swap(impl.vec, new_row.impl.vec);
    swap(impl.capacity, new_row.impl.capacity);

    // *this now owns all coefficients, including the newly-added zeroes.
    impl.size = new_size;

    // The old vec contains only consumed coefficients.  new_row has size 0,
    // so its destructor deallocates that storage without destroying them.

  }
  else {

    if (impl.vec == nullptr) {
      return;
    }

    relocate_coefficients_right(impl.vec + i, impl.size - i, n);

    impl.size = i;
    const dimension_type target_size = impl.size + n;
    PPL_ASSERT(target_size == i + n);
    try {
      // Reconstruct the consumed source slots and construct any extra zeroes.
      while (impl.size != target_size) {
        std::construct_at(impl.vec + impl.size, 0);
        ++impl.size;
      }
      impl.size = new_size;
    } catch (...) {
      // The remaining gap contains consumed or unconstructed coefficients;
      // only the relocated coefficients in [target_size, new_size) must be
      // destroyed.  The row retains its prefix and the zeroes constructed
      // before the exception.

      // NOTE: This loop can't throw, because destructors must not throw.
      for (dimension_type j = target_size; j < new_size; ++j) {
        std::destroy_at(impl.vec + j);
      }

      throw;
    }
  }

  PPL_ASSERT(OK());
}

void
PPL::Dense_Row::expand_within_capacity(const dimension_type new_size) {
  // Construct the newly live coefficients in place without reallocating;
  // advance the live size only after each successful construction.
  PPL_ASSERT(new_size <= impl.capacity);
  PPL_ASSERT(size() <= new_size && new_size <= max_size());
  while (impl.size != new_size) {
    std::construct_at(impl.vec + impl.size);
    ++impl.size;
  }
  PPL_ASSERT(size() == new_size);
  PPL_ASSERT(OK());
}

void
PPL::Dense_Row::shrink(const dimension_type new_size) {
  PPL_ASSERT(new_size <= size());
  // Since ~Coefficient() does not throw exceptions, nothing here does.

  // We assume construction was done "forward".
  // We thus perform destruction "backward".
  while (impl.size != new_size) {
    --impl.size;
    std::destroy_at(impl.vec + impl.size);
  }

  PPL_ASSERT(size() == new_size);
  PPL_ASSERT(OK());
}

PPL::Dense_Row::Dense_Row(const Sparse_Row& row)
  : impl() {

  init(row);

  PPL_ASSERT(size() == row.size());
  PPL_ASSERT(OK());
}

/* @satisfies PPL-SPEC-000282 */
void
PPL::Dense_Row::init(const Sparse_Row& row) {
  impl.capacity = row.size();
  if (impl.capacity == 0) {
    return;
  }
  impl.vec = impl.coeff_allocator.allocate(impl.capacity);
  Sparse_Row::const_iterator itr = row.begin();
  const Sparse_Row::const_iterator itr_end = row.end();
  while (impl.size != impl.capacity) {
    // Constructs (*this)[impl.size] with row[impl.size].
    if ((itr != itr_end) && (itr.index() == impl.size)) {
      std::construct_at(impl.vec + impl.size, *itr);
      ++itr;
    }
    else {
      std::construct_at(impl.vec + impl.size);
    }
    ++impl.size;
  }
  PPL_ASSERT(size() == row.size());
  PPL_ASSERT(OK());
}

PPL::Dense_Row&
PPL::Dense_Row::operator=(const Sparse_Row& row) & {
  if (size() > row.size()) {
    // Shrink retains the coefficient allocation; overwrite the live prefix.
    shrink(row.size());
    Sparse_Row::const_iterator itr = row.begin();
    const Sparse_Row::const_iterator itr_end = row.end();
    for (dimension_type i = 0; i < impl.size; ++i) {
      // Assign the coefficients that remain after shrinking.
      if ((itr != itr_end) && (itr.index() == i)) {
        impl.vec[i] = *itr;
        ++itr;
      }
      else {
        impl.vec[i] = Coefficient_zero();
      }
    }
  }
  else {
    if (capacity() >= row.size()) {
      // size() <= row.size() <= capacity().
      Sparse_Row::const_iterator itr = row.begin();
      const Sparse_Row::const_iterator itr_end = row.end();
      for (dimension_type i = 0; i < impl.size; ++i) {
        // The following code is equivalent to (*this)[i] = row[i].
        if ((itr != itr_end) && (itr.index() == i)) {
          impl.vec[i] = *itr;
          ++itr;
        }
        else {
          impl.vec[i] = Coefficient_zero();
        }
      }
      // Construct the additional elements.
      for ( ; impl.size != row.size(); ++impl.size) {
        // Constructs (*this)[impl.size] with row[impl.size].
        if ((itr != itr_end) && (itr.index() == impl.size)) {
          std::construct_at(impl.vec + impl.size, *itr);
          ++itr;
        }
        else {
          std::construct_at(impl.vec + impl.size);
        }
      }
    }
    else {
      // Reallocation is required.  Preserve the old row if it fails.
      Dense_Row tmp(row);
      m_swap(tmp);
    }
  }
  PPL_ASSERT(size() == row.size());
  PPL_ASSERT(OK());

  return *this;
}

void
PPL::Dense_Row::normalize() {
  Dense_Row& x = *this;
  // Compute the GCD of all the coefficients.
  const dimension_type sz = size();
  dimension_type i = sz;
  PPL_DIRTY_TEMP_COEFFICIENT(gcd);
  while (i > 0) {
    Coefficient_traits::const_reference x_i = x[--i];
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
  while (i > 0) {
    Coefficient_traits::const_reference x_i = x[--i];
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
  for (dimension_type j = sz; j-- > 0; ) {
    Coefficient& x_j = x[j];
    exact_div_assign(x_j, x_j, gcd);
  }
}

void
PPL::Dense_Row::reset(const dimension_type first, const dimension_type last) {
  // Reset exactly the half-open coefficient window; the row size and
  // allocation remain available for subsequent operations.
  PPL_ASSERT(first <= last);
  PPL_ASSERT(last <= size());
  for (dimension_type i = first; i < last; ++i) {
    (*this)[i] = 0;
  }
}

void
PPL::Dense_Row::linear_combine(const Dense_Row& y,
                               Coefficient_traits::const_reference coeff1,
                               Coefficient_traits::const_reference coeff2) {
  Dense_Row& x = *this;
  PPL_ASSERT(x.size() == y.size());

  x.linear_combine(y, coeff1, coeff2, 0, x.size());
}

/*!
  Handles whole-row calls delegated to this window.
  Preserves values outside the selected window.
  @satisfies PPL-SPEC-000299
    @satisfies PPL-SPEC-000298
  */
void
PPL::Dense_Row::linear_combine(const Dense_Row& y,
                               Coefficient_traits::const_reference c1,
                               Coefficient_traits::const_reference c2,
                               const dimension_type start,
                               const dimension_type end) {
  Dense_Row& x = *this;
  PPL_ASSERT(start <= end);
  PPL_ASSERT(end <= x.size());
  PPL_ASSERT(end <= y.size());
  PPL_ASSERT(c1 != 0);
  PPL_ASSERT(c2 != 0);

  // If c1 is 1 and/or c2 is 1 or -1, we use an optimized
  // implementation.

  if (c1 == 1) {
    if (c2 == 1) {
      // Optimized implementation for c1==1, c2==1.
      for (dimension_type i = start; i < end; ++i) {
        if (y[i] != 0) {
          x[i] += y[i];
        }
      }
      return;
    }
    if (c2 == -1) {
      // Optimized implementation for c1==1, c2==-1.
      for (dimension_type i = start; i < end; ++i) {
        if (y[i] != 0) {
          x[i] -= y[i];
        }
      }
      return;
    }
    // Optimized implementation for c1==1.
    for (dimension_type i = start; i < end; ++i) {
      Coefficient& x_i = x[i];
      // Skip the multiply-add when the coefficient is zero.
      Coefficient_traits::const_reference y_i = y[i];
      if (y_i != 0) {
        add_mul_assign(x_i, y_i, c2);
      }
    }
    return;
  }

  if (this == &y) {
    if (start == end) {
      return;
    }
    PPL_DIRTY_TEMP_COEFFICIENT(original);
    for (dimension_type i = start; i < end; ++i) {
      original = x[i];
      x[i] *= c1;
      if (original != 0) {
        add_mul_assign(x[i], original, c2);
      }
    }
    return;
  }

  if (c2 == 1) {
    // Optimized implementation for c2==1.
    for (dimension_type i = start; i < end; ++i) {
      x[i] *= c1;
      if (y[i] != 0) {
        x[i] += y[i];
      }
    }
    return;
  }
  if (c2 == -1) {
    // Optimized implementation for c2==-1.
    for (dimension_type i = start; i < end; ++i) {
      x[i] *= c1;
      if (y[i] != 0) {
        x[i] -= y[i];
      }
    }
    return;
  }
  // General case.
  for (dimension_type i = start; i < end; ++i) {
    Coefficient& x_i = x[i];
    x[i] *= c1;
    // Skip the multiply-add when the coefficient is zero.
    Coefficient_traits::const_reference y_i = y[i];
    if (y_i != 0) {
      add_mul_assign(x_i, y_i, c2);
    }
  }
}

void
PPL::Dense_Row::ascii_dump(std::ostream& s) const {
  // Write the logical dimensions and coefficients in serialization order,
  // including zero positions needed to reconstruct the complete value.
  const Dense_Row& x = *this;
  const dimension_type x_size = x.size();
  s << "size " << x_size << " ";
  for (dimension_type i = 0; i < x_size; ++i) {
    s << x[i] << ' ';
  }
  s << "\n";
}

PPL_OUTPUT_DEFINITIONS_ASCII_ONLY(Dense_Row)

bool
PPL::Dense_Row::ascii_load(std::istream& s) {
  // Read the serialized shape before replacing the retained coefficients.
  // A failed extraction can leave a partially loaded object; this operation
  // does not promise rollback to the previous value.
  std::string str;
  if (!(s >> str) || (str != "size")) {
    return false;
  }
  dimension_type new_size{};
  if (!Implementation::ascii_load_unsigned(s, new_size)
      || new_size > max_size()) {
    return false;
  }

  // Grow as coefficients arrive. A truncated record does not substantiate
  // the size claimed by its header.
  resize(0);
  PPL_DIRTY_TEMP_COEFFICIENT(coefficient);
  for (dimension_type col = 0; col < new_size; ++col) {
    if (!(s >> coefficient)) {
      return false;
    }
    resize(col + 1);
    using std::swap;
    swap((*this)[col], coefficient);
  }

  return true;
}

PPL::memory_size_type
PPL::Dense_Row
::external_memory_in_bytes(const dimension_type /* capacity */) const {
  return external_memory_in_bytes();
}

PPL::memory_size_type
PPL::Dense_Row::external_memory_in_bytes() const {
  memory_size_type n = impl.capacity * sizeof(Coefficient);
  for (dimension_type i = size(); i-- > 0; ) {
    n += PPL::external_memory_in_bytes(impl.vec[i]);
  }
  return n;
}

bool
PPL::Dense_Row::OK() const {
// Check size, capacity and storage consistency. Keep testing independent
// invariants after a failure so debug builds can report all broken fields.
#ifndef NDEBUG
  using std::endl;
  using std::cerr;
#endif

  bool is_broken = false;

  if (impl.capacity > max_size()) {
#ifndef NDEBUG
    cerr << "Dense_Row capacity exceeds the maximum allowed size:" << endl
         << "is " << impl.capacity
         << ", should be less than or equal to " << max_size() << "."
         << endl;
#endif
    is_broken = true;
  }

  if (size() > max_size()) {
#ifndef NDEBUG
    cerr << "Dense_Row size exceeds the maximum allowed size:" << endl
         << "is " << size()
         << ", should be less than or equal to " << max_size() << "." << endl;
#endif
    is_broken = true;
  }

  if (impl.capacity < size()) {
#ifndef NDEBUG
    cerr << "Dense_Row is completely broken: capacity is " << impl.capacity
         << ", size is " << size() << "." << endl;
#endif
    is_broken = true;
  }

  if (capacity() == 0) {
    if (impl.vec != nullptr) {
      is_broken = true;
    }
  }
  else {
    if (impl.vec == nullptr) {
      is_broken = true;
    }
  }

  return !is_broken;
}

bool
PPL::Dense_Row::OK(const dimension_type row_size) const {
#ifndef NDEBUG
  using std::endl;
  using std::cerr;
#endif

  bool is_broken = !OK();

  // Check the declared size.
  if (size() != row_size) {
#ifndef NDEBUG
    cerr << "Dense_Row size mismatch: is " << size()
         << ", should be " << row_size << "." << endl;
#endif
    is_broken = true;
  }
  return !is_broken;
}

/*! \relates Parma_Polyhedra_Library::Dense_Row */
bool
PPL::operator==(const Dense_Row& x, const Dense_Row& y) {
  // Compare dimensions before entries; equality includes the logical shape
  // as well as the retained coefficient values.
  const dimension_type x_size = x.size();
  const dimension_type y_size = y.size();

  if (x_size != y_size) {
    return false;
  }

  for (dimension_type i = x_size; i-- > 0; ) {
    if (x[i] != y[i]) {
      return false;
    }
  }

  return true;
}

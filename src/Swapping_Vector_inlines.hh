/* Swapping_Vector class implementation: inline functions.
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

#ifndef PPL_SWAPPING_VECTOR_INLINES_HH
#define PPL_SWAPPING_VECTOR_INLINES_HH 1

#include "assertions.hh"
#include <type_traits>

namespace Parma_Polyhedra_Library {

template <typename T>
inline
Swapping_Vector<T>::Swapping_Vector()
  : impl() {
}

template <typename T>
inline
Swapping_Vector<T>::Swapping_Vector(dimension_type new_size)
  : impl() {
  // NOTE: This is not the same as constructing impl as `impl(new_size)', because
  // this implementation calls compute_capacity().
  resize(new_size);
}

template <typename T>
inline
Swapping_Vector<T>::Swapping_Vector(dimension_type new_size, const T& x)
  : impl() {
  if constexpr (requires { T(x, Container_Copy_Tag{}); }) {
    // The fill value cannot alias the new vector's storage. Construct directly
    // in the reserved array, without staging another copy of the input.
    if (new_size != 0) {
      impl.reserve(compute_capacity(new_size, max_num_rows()));
      for (dimension_type i = 0; i != new_size; ++i) {
        impl.emplace_back(x, Container_Copy_Tag{});
      }
    }
  }
  else {
    resize(new_size, x);
  }
}

template <typename T>
template <typename Arg>
  requires std::constructible_from<T, const T&, const Arg&>
inline
Swapping_Vector<T>::Swapping_Vector(const Swapping_Vector& source,
                                    const Arg& argument)
  : impl() {
  if (!source.empty()) {
    impl.reserve(compute_capacity(source.size(), max_num_rows()));
    for (const auto& element : source.impl) {
      impl.emplace_back(element, argument);
    }
  }
}

template <typename T>
inline void
Swapping_Vector<T>::clear() {
  impl.clear();
}

template <typename T>
inline void
Swapping_Vector<T>::reserve(dimension_type new_capacity) {
  if (impl.capacity() < new_capacity) {
    // A noexcept copy alone can make the move trait true. Keep the swap
    // path for such nontrivial copy-only types rather than copying owners.
    if constexpr (std::is_nothrow_move_constructible_v<T>
                  && (std::is_trivially_copyable_v<T>
                      || !std::is_nothrow_copy_constructible_v<T>)) {
      impl.reserve(compute_capacity(new_capacity, max_num_rows()));
    }
    else {
      std::vector<T> new_impl;
      new_impl.reserve(compute_capacity(new_capacity, max_num_rows()));
      new_impl.resize(impl.size());

      using std::swap;
      for (dimension_type i = impl.size(); i-- > 0; ) {
        swap(new_impl[i], impl[i]);
      }
      swap(impl, new_impl);
    }
  }
}

template <typename T>
inline void
Swapping_Vector<T>::resize(dimension_type new_size) {
  // On construction failure, remove any newly appended elements before
  // rethrowing, restoring the previous live element count.
  const dimension_type old_size = impl.size();
  try {
    reserve(new_size);
    impl.resize(new_size);
  }
  catch (...) {
    while (impl.size() > old_size) {
      impl.pop_back();
    }
    throw;
  }
}

template <typename T>
inline void
Swapping_Vector<T>::resize(dimension_type new_size, const T& x) {
  // On construction failure, remove any newly appended elements before
  // rethrowing. Copy an aliased fill value before reserve can invalidate it.
  const dimension_type old_size = impl.size();
  try {
    if (new_size > impl.capacity()) {
      const T entry_value(x);
      reserve(new_size);
      impl.resize(new_size, entry_value);
    }
    else {
      impl.resize(new_size, x);
    }
  }
  catch (...) {
    while (impl.size() > old_size) {
      impl.pop_back();
    }
    throw;
  }
}

template <typename T>
inline dimension_type
Swapping_Vector<T>::size() const {
  return impl.size();
}

template <typename T>
inline dimension_type
Swapping_Vector<T>::capacity() const {
  return impl.capacity();
}

template <typename T>
inline bool
Swapping_Vector<T>::empty() const {
  return impl.empty();
}

template <typename T>
inline void
Swapping_Vector<T>::m_swap(Swapping_Vector& v) noexcept {
  using std::swap;
  swap(impl, v.impl);
}

template <typename T>
inline T&
Swapping_Vector<T>::operator[](dimension_type i) & {
  return impl[i];
}

template <typename T>
inline const T&
Swapping_Vector<T>::operator[](dimension_type i) const & {
  return impl[i];
}

template <typename T>
inline T&
Swapping_Vector<T>::back() & {
  return impl.back();
}

template <typename T>
inline const T&
Swapping_Vector<T>::back() const & {
  return impl.back();
}

template <typename T>
inline void
Swapping_Vector<T>::push_back(const T& x) {
  // Preserve a copy of the input before growing storage because it may
  // refer to an element that reserve will relocate.
  if (impl.size() == impl.capacity()) {
    const T entry_value(x);
    reserve(size() + 1);
    impl.push_back(entry_value);
  }
  else {
    impl.push_back(x);
  }
}

template <typename T>
inline void
Swapping_Vector<T>::pop_back() {
  impl.pop_back();
}

template <typename T>
inline memory_size_type
Swapping_Vector<T>::external_memory_in_bytes() const {
  // Estimate the size of vector.
  memory_size_type n = impl.capacity() * sizeof(T);
  for (const auto& element : *this) {
    n += element.external_memory_in_bytes();
  }
  return n;
}

template <typename T>
inline typename Swapping_Vector<T>::iterator
Swapping_Vector<T>::begin() & {
  return impl.begin();
}

template <typename T>
inline typename Swapping_Vector<T>::iterator
Swapping_Vector<T>::end() & {
  return impl.end();
}

template <typename T>
inline typename Swapping_Vector<T>::const_iterator
Swapping_Vector<T>::begin() const & {
  return impl.begin();
}

template <typename T>
inline typename Swapping_Vector<T>::const_iterator
Swapping_Vector<T>::end() const & {
  return impl.end();
}

template <typename T>
inline typename Swapping_Vector<T>::iterator
Swapping_Vector<T>::erase(iterator itr) & {
  // Shift survivors by swaps to preserve their order without coefficient
  // copies, then remove the vacated suffix. Reconstruct the returned
  // iterator from its saved offset after storage changes.
  PPL_ASSERT(itr >= begin());
  PPL_ASSERT(itr < end());
  const dimension_type old_i = itr - begin();
  dimension_type i = old_i;
  ++i;
  while (i != size()) {
    swap(impl[i-1], impl[i]);
    ++i;
  }
  impl.pop_back();
  return begin() + old_i;
}

template <typename T>
inline typename Swapping_Vector<T>::iterator
Swapping_Vector<T>::erase(iterator first, iterator last) & {
  // Shift survivors by swaps to preserve their order without coefficient
  // copies, then remove the vacated suffix. Reconstruct the returned
  // iterator from its saved offset after storage changes.
  PPL_ASSERT(begin() <= first);
  PPL_ASSERT(first <= last);
  PPL_ASSERT(last <= end());
  typedef typename std::iterator_traits<iterator>::difference_type diff_t;
  const diff_t old_i = first - begin();
  const diff_t k = last - first;
  const dimension_type n = static_cast<dimension_type>(end() - last);
  using std::swap;
  for (dimension_type i = 0; i < n; ++i, ++first) {
    swap(*first, *(first + k));
  }
  (void) impl.erase(end() - k, end());
  return begin() + old_i;
}

template <typename T>
inline dimension_type
Swapping_Vector<T>::max_num_rows() {
  return impl.max_size();
}

/*! @satisfies PPL-SPEC-000590 */
template <typename T>
inline void
swap(Swapping_Vector<T>& vec1, Swapping_Vector<T>& vec2) noexcept {
  vec1.m_swap(vec2);
}

template <typename T>
inline void
Swapping_Vector<T>::reserve_consume(dimension_type new_capacity) {
  if constexpr (std::is_nothrow_constructible_v<
                  T, T&, const Container_Transfer_Tag&>) {
    if (impl.capacity() < new_capacity) {
      std::vector<T> replacement;
      replacement.reserve(compute_capacity(new_capacity, max_num_rows()));
      for (auto& element : impl) {
        replacement.emplace_back(element, Container_Transfer_Tag{});
      }
      impl.swap(replacement);
    }
  }
  else {
    reserve(new_capacity);
  }
}

template <typename T>
inline void
Swapping_Vector<T>::push_back_consume(T& x) {
  if constexpr (std::is_nothrow_constructible_v<
                  T, T&, const Container_Transfer_Tag&>) {
    reserve_consume(size() + 1);
    impl.emplace_back(x, Container_Transfer_Tag{});
  }
  else {
    resize(size() + 1);
    using std::swap;
    swap(impl.back(), x);
  }
}


} // namespace Parma_Polyhedra_Library


#endif // !defined(PPL_SWAPPING_VECTOR_INLINES_HH)

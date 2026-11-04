/* Partial_Function class implementation: inline functions.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#ifndef PPL_PARTIAL_FUNCTION_INLINES_HH
#define PPL_PARTIAL_FUNCTION_INLINES_HH 1

#include "assertions.hh"
#include <stdexcept>

namespace Parma_Polyhedra_Library {

inline
Partial_Function::Partial_Function()
  : max(0) {
}

inline Partial_Function&
Partial_Function::operator=(const Partial_Function& source) & {
  if (this != &source) {
    Partial_Function copy(source);
    m_swap(copy);
  }
  return *this;
}

inline
Partial_Function::Partial_Function(Partial_Function&& source)
  noexcept(noexcept(std::vector<dimension_type>())
#ifndef NDEBUG
           && noexcept(std::set<dimension_type>())
#endif
           )
  : max(0) {
  m_swap(source);
}

inline Partial_Function&
Partial_Function::operator=(Partial_Function&& source) & noexcept {
  if (this != &source) {
    vec.clear();
    max = 0;
#ifndef NDEBUG
    codomain.clear();
#endif
    m_swap(source);
  }
  return *this;
}

inline void
Partial_Function::m_swap(Partial_Function& y) noexcept {
  vec.swap(y.vec);
  const dimension_type old_max = max;
  max = y.max;
  y.max = old_max;
#ifndef NDEBUG
  codomain.swap(y.codomain);
#endif
}

inline bool
Partial_Function::has_empty_codomain() const {
  PPL_ASSERT(vec.empty() == codomain.empty());
  return vec.empty();
}

inline dimension_type
Partial_Function::max_in_codomain() const {
  if (has_empty_codomain()) {
    throw std::runtime_error("Partial_Function::max_in_codomain() called"
                             " when has_empty_codomain()");
  }
  PPL_ASSERT(codomain.begin() != codomain.end()
             && max == *codomain.rbegin());
  return max;
}

inline void
Partial_Function::insert(dimension_type i, dimension_type j) {
  PPL_ASSERT(i != not_a_dimension() && j != not_a_dimension());
  PPL_ASSERT(i >= vec.size() || vec[i] == not_a_dimension());
#ifndef NDEBUG
  // The partial function has to be an injective map.
  PPL_ASSERT(codomain.find(j) == codomain.end());
  const std::set<dimension_type>::iterator codomain_entry
    = codomain.insert(j).first;
#endif // #ifndef NDEBUG

  // Expand `vec' if needed.
  const dimension_type sz = vec.size();
  if (i >= sz) {
#ifndef NDEBUG
    try {
#endif
    (void) vec.insert(vec.end(), i - sz + 1, not_a_dimension());
#ifndef NDEBUG
    }
    catch (...) {
      codomain.erase(codomain_entry);
      throw;
    }
#endif
  }

  vec[i] = j;

  // Maybe update `max'.
  if (j > max) {
    max = j;
  }
  PPL_ASSERT(codomain.begin() != codomain.end()
             && max == *codomain.rbegin());
}

inline bool
Partial_Function::maps(dimension_type i, dimension_type& j) const {
  // Publish the mapped value only on success, leaving the output reference
  // unchanged for an absent domain value.
  if (i >= vec.size()) {
    return false;
  }
  const dimension_type vec_i = vec[i];
  if (vec_i == not_a_dimension()) {
    return false;
  }
  j = vec_i;
  return true;
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_PARTIAL_FUNCTION_INLINES_HH)

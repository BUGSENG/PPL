/* Bit_Row class implementation: inline functions.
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

#ifndef PPL_BIT_ROW_INLINES_HH
#define PPL_BIT_ROW_INLINES_HH 1

#include "compiler.hh"
#include "globals_defs.hh"
#include "assertions.hh"
#include <bit>

// For the declaration of ffs(3).
#if defined(PPL_HAVE_STRINGS_H)
# include <strings.h>
#elif defined(PPL_HAVE_STRING_H)
# include <string.h>
#endif

#define PPL_BITS_PER_GMP_LIMB sizeof_to_bits(std::size_t{PPL_SIZEOF_MP_LIMB_T})

namespace Parma_Polyhedra_Library {

inline
Bit_Row::Bit_Row() {
  mpz_init(vec);
}

inline
Bit_Row::Bit_Row(const Bit_Row& y) {
  mpz_init_set(vec, y.vec);
}

inline
Bit_Row::Bit_Row(const Bit_Row& y, const Bit_Row& z) {
  const mp_size_t y_size = y.vec->_mp_size;
  PPL_ASSERT(y_size >= 0);
  const mp_size_t z_size = z.vec->_mp_size;
  PPL_ASSERT(z_size >= 0);
  if (y_size < z_size) {
    PPL_ASSERT(static_cast<unsigned long>(z_size)
               <= C_Integer<unsigned long>::max / PPL_BITS_PER_GMP_LIMB);
    mpz_init2(vec, static_cast<unsigned long>(z_size) * PPL_BITS_PER_GMP_LIMB);
    union_helper(y, z);
  }
  else {
    PPL_ASSERT(static_cast<unsigned long>(y_size)
               <= C_Integer<unsigned long>::max / PPL_BITS_PER_GMP_LIMB);
    mpz_init2(vec, static_cast<unsigned long>(y_size) * PPL_BITS_PER_GMP_LIMB);
    union_helper(z, y);
  }
}

inline
Bit_Row::~Bit_Row() {
  mpz_clear(vec);
}

inline Bit_Row&
Bit_Row::operator=(const Bit_Row& y) & {
  // Copy the set value into this GMP owner. GMP can reuse existing capacity
  // and handles a source that is the target itself.
  mpz_set(vec, y.vec);
  return *this;
}

inline void
Bit_Row::set(const unsigned long k) {
  mpz_setbit(vec, k);
}

inline void
Bit_Row::clear(const unsigned long k) {
  mpz_clrbit(vec, k);
}

inline void
Bit_Row::clear_from(const unsigned long k) {
  mpz_tdiv_r_2exp(vec, vec, k);
}

inline unsigned long
Bit_Row::count_ones() const {
  const mp_size_t x_size = vec->_mp_size;
  PPL_ASSERT(x_size >= 0);
  // The low-level limb counter requires a nonempty limb range.
  return (x_size == 0) ? 0UL : mpn_popcount(vec->_mp_d, x_size);
}

inline bool
Bit_Row::empty() const {
  return vec->_mp_size == 0;
}

inline void
Bit_Row::m_swap(Bit_Row& y) noexcept {
  mpz_swap(vec, y.vec);
}

/*!
  @satisfies PPL-SPEC-001648 */
inline void
Bit_Row::shift_left(const unsigned long count) {
  PPL_ASSERT(empty() || count < C_Integer<unsigned long>::max - last());
  mpz_mul_2exp(vec, vec, count);
}

inline void
Bit_Row::clear() {
  mpz_set_ui(vec, 0UL);
}

inline memory_size_type
Bit_Row::external_memory_in_bytes() const {
  return static_cast<memory_size_type>(vec[0]._mp_alloc) * PPL_SIZEOF_MP_LIMB_T;
}

inline memory_size_type
Bit_Row::total_memory_in_bytes() const {
  return sizeof(*this) + external_memory_in_bytes();
}

inline void
Bit_Row::union_assign(const Bit_Row& x, const Bit_Row& y) {
  // Replace this row with the union while retaining sufficient existing
  // capacity. Arrange the sources by used length for union_helper, then grow
  // only if necessary. The helper reads source pointers after that growth,
  // which matters when either source aliases this row.
  const mp_size_t x_size = x.vec->_mp_size;
  PPL_ASSERT(x_size >= 0);
  const mp_size_t y_size = y.vec->_mp_size;
  PPL_ASSERT(y_size >= 0);
  if (x_size < y_size) {
    PPL_ASSERT(static_cast<unsigned long>(y_size)
               <= C_Integer<unsigned long>::max / PPL_BITS_PER_GMP_LIMB);
    if (vec->_mp_alloc < y_size) {
      mpz_realloc2(vec, static_cast<unsigned long>(y_size) * PPL_BITS_PER_GMP_LIMB);
    }
    union_helper(x, y);
  }
  else {
    PPL_ASSERT(static_cast<unsigned long>(x_size)
               <= C_Integer<unsigned long>::max / PPL_BITS_PER_GMP_LIMB);
    if (vec->_mp_alloc < x_size) {
      mpz_realloc2(vec, static_cast<unsigned long>(x_size) * PPL_BITS_PER_GMP_LIMB);
    }
    union_helper(y, x);
  }
}

inline unsigned long
Bit_Row::union_assign_and_count(const Bit_Row& x, const Bit_Row& y) {
  // Produce the union and its cardinality together. In the small-row path,
  // two cached words represent the complete result, so storing them requires
  // no subsequent counting pass over the result's allocated storage.
#if GMP_NAIL_BITS == 0
  // With no nail bits, the native words contain only value bits. The C++20
  // population counter therefore has the same meaning as GMP's limb
  // counter; other configurations use the general path below.
  const mp_size_t x_size = x.vec->_mp_size;
  const mp_size_t y_size = y.vec->_mp_size;
  PPL_ASSERT(x_size >= 0 && y_size >= 0);
  if (x_size <= 2 && y_size <= 2) {
    const auto size = (x_size < y_size) ? y.vec->_mp_size : x.vec->_mp_size;
    // Save both source values before growing storage: either may alias us.
    const mp_limb_t low = ((x_size > 0) ? x.vec->_mp_d[0] : 0)
      | ((y_size > 0) ? y.vec->_mp_d[0] : 0);
    const mp_limb_t high = ((x_size > 1) ? x.vec->_mp_d[1] : 0)
      | ((y_size > 1) ? y.vec->_mp_d[1] : 0);
    PPL_ASSERT(static_cast<unsigned long>(size)
               <= C_Integer<unsigned long>::max / PPL_BITS_PER_GMP_LIMB);
    if (vec->_mp_alloc < size) {
      mpz_realloc2(vec, static_cast<unsigned long>(size) * PPL_BITS_PER_GMP_LIMB);
    }
    if (size > 0) {
      vec->_mp_d[0] = low;
    }
    if (size > 1) {
      vec->_mp_d[1] = high;
    }
    // The highest source limb is nonzero, so the union is normalized.
    vec->_mp_size = size;
    return static_cast<unsigned long>(std::popcount(low))
      + static_cast<unsigned long>(std::popcount(high));
  }
#endif
  // Retain GMP's tuned population count for longer rows and nail builds.
  union_assign(x, y);
  return count_ones();
}

inline void
Bit_Row::intersection_assign(const Bit_Row& x, const Bit_Row& y) {
  mpz_and(vec, x.vec, y.vec);
}

inline void
Bit_Row::difference_assign(const Bit_Row& x, const Bit_Row& y) {
  PPL_DIRTY_TEMP(mpz_class, complement_y);
  mpz_com(complement_y.get_mpz_t(), y.vec);
  mpz_and(vec, x.vec, complement_y.get_mpz_t());
}

namespace Implementation {

/*!
  @satisfies PPL-SPEC-001630 */
/*! \brief
  Assuming \p u is nonzero, returns the index of the first set bit in \p u.

  \param u
  The nonzero word whose set bits are examined.
  \return
  The index of the least significant set bit of the nonzero input.
*/
inline unsigned int
first_one(const unsigned int u) {
  return ctz(u);
}

/*!
  @satisfies PPL-SPEC-001630 */
/*! \brief
  Assuming \p ul is nonzero, returns the index of the first set bit in
  \p ul.

  \param ul
  The nonzero word whose set bits are examined.
  \return
  The index of the least significant set bit of the nonzero input.
*/
inline unsigned int
first_one(const unsigned long ul) {
  return ctz(ul);
}

/*!
  @satisfies PPL-SPEC-001630 */
/*! \brief
  Assuming \p ull is nonzero, returns the index of the first set bit in
  \p ull.

  \param ull
  The nonzero word whose set bits are examined.
  \return
  The index of the least significant set bit of the nonzero input.
*/
inline unsigned int
first_one(const unsigned long long ull) {
  return ctz(ull);
}

/*!
  @satisfies PPL-SPEC-001630 */
/*! \brief
  Assuming \p u is nonzero, returns the index of the last set bit in \p u.

  \param u
  The nonzero word whose set bits are examined.
  \return
  The index of the most significant set bit of the nonzero input.
*/
inline unsigned int
last_one(const unsigned int u) {
  return static_cast<unsigned int>(sizeof_to_bits(sizeof(u)))
    - 1U - clz(u);
}

/*!
  @satisfies PPL-SPEC-001630 */
/*! \brief
  Assuming \p ul is nonzero, returns the index of the last set bit in
  \p ul.

  \param ul
  The nonzero word whose set bits are examined.
  \return
  The index of the most significant set bit of the nonzero input.
*/
inline unsigned int
last_one(const unsigned long ul) {
  return static_cast<unsigned int>(sizeof_to_bits(sizeof(ul)))
    - 1U - clz(ul);
}

/*!
  @satisfies PPL-SPEC-001630 */
/*! \brief
  Assuming \p ull is nonzero, returns the index of the last set bit in
  \p ull.

  \param ull
  The nonzero word whose set bits are examined.
  \return
  The index of the most significant set bit of the nonzero input.
*/
inline unsigned int
last_one(const unsigned long long ull) {
  return static_cast<unsigned int>(sizeof_to_bits(sizeof(ull)))
    - 1U - clz(ull);
}

} // namespace Implementation

/*! \relatesalso Bit_Row

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
@satisfies PPL-SPEC-000449
*/
inline void
swap(Bit_Row& x, Bit_Row& y) noexcept {
  x.m_swap(y);
}

/*! \relatesalso Bit_Row

  \param x
  The sequence operand.
  \param y
  The sequence operand.
*/
inline void
iter_swap(const std::vector<Bit_Row>::iterator x,
          const std::vector<Bit_Row>::iterator y) {
  swap(*x, *y);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_BIT_ROW_INLINES_HH)

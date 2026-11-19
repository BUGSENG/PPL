/* Bit_Row class implementation (non-inline functions).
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
#include "Bit_Row_defs.hh"
#include "assertions.hh"
#include "C_Integer.hh"
#include <algorithm>

namespace PPL = Parma_Polyhedra_Library;

unsigned long
PPL::Bit_Row::first() const {
  // Find the least member of this finite bit set by scanning low limbs first.
  // Zero limbs may occur inside a normalized GMP value; only a nonzero limb
  // can be passed to the helper that finds its least significant set bit.
  const mp_size_t vec_size = vec->_mp_size;
  PPL_ASSERT(vec_size >= 0);
  const mp_srcptr p = vec->_mp_d;
  for (mp_size_t li = 0; li < vec_size; ++li) {
    const mp_limb_t limb = p[li];
    if (limb != 0) {
      return (static_cast<unsigned long>(li) * PPL_BITS_PER_GMP_LIMB)
        + Implementation::first_one(limb);
      }
  }
  return C_Integer<unsigned long>::max;
}

unsigned long
PPL::Bit_Row::next(unsigned long position) const {
  if (position == C_Integer<unsigned long>::max) {
    return C_Integer<unsigned long>::max;
  }
  ++position;

  /*
    The alternative implementation using the mpz_scan1() function
    of GMP was measured to be slower that ours.  Here it is, in
    case mpz_scan1() is improved:

    <CODE>
      unsigned long r = mpz_scan1(vec, position);
      return (r == C_Integer<unsigned long>::max) ? -1 : r;
    </CODE>
  */

  const unsigned long uli = position / PPL_BITS_PER_GMP_LIMB;
  mp_size_t li = static_cast<mp_size_t>(uli);
  const mp_size_t vec_size = vec->_mp_size;
  PPL_ASSERT(vec_size >= 0);
  if (li >= vec_size) {
    return C_Integer<unsigned long>::max;
  }

  // Get the first limb.
  mp_srcptr p = vec->_mp_d + li;

  // Mask off any bits before `position' in the first limb.
  mp_limb_t limb
    = *p & ((~static_cast<mp_limb_t>(0)) << (position % PPL_BITS_PER_GMP_LIMB));

  while (true) {
    if (limb != 0) {
      return (static_cast<unsigned long>(li) * PPL_BITS_PER_GMP_LIMB)
        + Implementation::first_one(limb);
    }
    ++li;
    if (li == vec_size) {
      break;
    }
    ++p;
    limb = *p;
  }
  return C_Integer<unsigned long>::max;
}

unsigned long
PPL::Bit_Row::last() const {
  // Return the greatest member, or the absence sentinel for an empty set.
  // GMP normalization makes the highest used limb nonzero, so that limb alone
  // determines the answer and no backwards scan over zero limbs is needed.
  mp_size_t li = vec->_mp_size;
  PPL_ASSERT(li >= 0);
  if (li == 0) {
    return C_Integer<unsigned long>::max;
  }
  --li;
  const mp_srcptr p = vec->_mp_d + li;
  const mp_limb_t limb = *p;
  PPL_ASSERT(limb != 0);
  return (static_cast<unsigned long>(li) * PPL_BITS_PER_GMP_LIMB)
    + Implementation::last_one(limb);
}

unsigned long
PPL::Bit_Row::prev(unsigned long position) const {
  // Find the greatest set position strictly below the supplied upper bound.
  // Handle zero before decrementing it to avoid wraparound; the maximum
  // unsigned argument remains a valid request for the row's last member.
  if (position == 0) {
    return C_Integer<unsigned long>::max;
  }

  --position;

  const mp_size_t vec_size = vec->_mp_size;
  if (vec_size == 0) {
    return C_Integer<unsigned long>::max;
  }
  PPL_ASSERT(vec_size > 0);
  const unsigned long uli = position / PPL_BITS_PER_GMP_LIMB;
  mp_size_t li = static_cast<mp_size_t>(uli);

  mp_limb_t limb{};
  mp_srcptr p = vec->_mp_d;

  // A bound beyond the used storage admits the entire highest limb.
  // Otherwise mask out positions above the inclusive bound obtained by
  // decrementing the original strict upper bound.
  if (li >= vec_size) {
    li = vec_size - 1;
    p += li;
    limb = *p;
  }
  else {
    const mp_limb_t mask
      = (~static_cast<mp_limb_t>(0))
      >> (PPL_BITS_PER_GMP_LIMB - 1U - (position % PPL_BITS_PER_GMP_LIMB));
    p += li;
    limb = *p & mask;
  }

  // Earlier limbs need no boundary mask. Skip empty limbs until the
  // greatest remaining set bit is found or the low end is exhausted.
  while (true) {
    if (limb != 0) {
      return (static_cast<unsigned long>(li) * PPL_BITS_PER_GMP_LIMB)
        + Implementation::last_one(limb);
      }
    if (li == 0) {
      break;
    }
    --li;
    --p;
    limb = *p;
  }
  return C_Integer<unsigned long>::max;
}

bool
PPL::Bit_Row::operator[](const unsigned long k) const {
  // Test membership without extending the GMP value. Positions beyond its
  // used limbs are implicit zeroes; inside storage, split the requested
  // position into a value-limb index and an offset within that limb.
  const mp_size_t vec_size = vec->_mp_size;
  PPL_ASSERT(vec_size >= 0);

  const unsigned long i = k / static_cast<unsigned long>(GMP_NUMB_BITS);
  if (i >= static_cast<unsigned long>(vec_size)) {
    return false;
  }

  const mp_limb_t limb = *(vec->_mp_d + i);
  return ((limb >> (k % static_cast<unsigned long>(GMP_NUMB_BITS))) & 1U) != 0;
}

void
PPL::Bit_Row::set_until(unsigned long k) {
  if (k == 0) {
    return;
  }
  // Extend and normalize through GMP before filling the low limbs.  This
  // preserves higher bits and avoids a separate temporary mask allocation.
  mpz_setbit(vec, k - 1);
  const unsigned long full_limbs = k / GMP_NUMB_BITS;
  (void) std::fill_n(vec->_mp_d, full_limbs, GMP_NUMB_MASK);
  const unsigned long remaining = k % GMP_NUMB_BITS;
  if (remaining != 0) {
    vec->_mp_d[full_limbs] |= (static_cast<mp_limb_t>(1) << remaining) - 1;
  }
}

/*! \relatesalso Parma_Polyhedra_Library::Bit_Row */
int
PPL::compare(const Bit_Row& x, const Bit_Row& y) {
  // Order sets by their least differing bit position, not by their numeric
  // values. Scan from low limbs upwards so the first unequal limb contains
  // the deciding position; the row containing that bit follows the other.
  // This ordering extends inclusion but also orders incomparable sets.
  const mp_size_t x_size = x.vec->_mp_size;
  PPL_ASSERT(x_size >= 0);
  const mp_size_t y_size = y.vec->_mp_size;
  PPL_ASSERT(y_size >= 0);
  mp_size_t size = ((x_size > y_size) ? y_size : x_size);
  mp_srcptr xp = x.vec->_mp_d;
  mp_srcptr yp = y.vec->_mp_d;
  while (size > 0) {
    const mp_limb_t xl = *xp;
    const mp_limb_t yl = *yp;
    if (xl != yl) {
      // Isolate the lowest differing bit: lower positions already agree,
      // while all higher differences are irrelevant to this ordering.
      const mp_limb_t diff = xl ^ yl;
      // Intersect the difference with the complement of its predecessor.
      const mp_limb_t mask = diff & ~(diff-1);
      return ((xl & mask) != 0) ? 1 : -1;
    }
    ++xp;
    ++yp;
    --size;
  }
  // The common prefix agrees. Any extra normalized limbs contain a set
  // bit absent from the shorter row, so the longer row follows it.
  return (x_size == y_size) ? 0 : ((x_size > y_size) ? 1 : -1);
}

/*! \relatesalso Parma_Polyhedra_Library::Bit_Row */
bool
PPL::subset_or_equal(const Bit_Row& x, const Bit_Row& y) {
  // Test whether every member of x also belongs to y. Only limbs used by x
  // need checking; extra limbs in y cannot invalidate inclusion. Normalized
  // lengths provide an immediate rejection when x extends beyond y.
  mp_size_t x_size = x.vec->_mp_size;
  PPL_ASSERT(x_size >= 0);
  const mp_size_t y_size = y.vec->_mp_size;
  PPL_ASSERT(y_size >= 0);
  // A longer normalized x has a high set bit outside y's used storage.
  // This rejects inclusion independently of the lower limb values.
  if (x_size > y_size) {
    return false;
  }
  mp_srcptr xp = x.vec->_mp_d;
  mp_srcptr yp = y.vec->_mp_d;
  while (x_size > 0) {
    // A set bit outside y is a counterexample to inclusion, regardless
    // of whether y has additional members elsewhere.
    if ((*xp & ~*yp) != 0) {
      return false;
    }
    ++xp;
    ++yp;
    --x_size;
  }
  return true;
}

/*! \relatesalso Parma_Polyhedra_Library::Bit_Row */
bool
PPL::subset_or_equal(const Bit_Row& x, const Bit_Row& y,
                     bool& strict_subset) {
  // Test inclusion and, on success, report whether it is proper. The output
  // flag may be assigned before a later inclusion failure; callers may use
  // that flag as a result only when this function returns true.
  mp_size_t x_size = x.vec->_mp_size;
  PPL_ASSERT(x_size >= 0);
  const mp_size_t y_size = y.vec->_mp_size;
  PPL_ASSERT(y_size >= 0);
  // A longer normalized x has a high set bit outside y's used storage.
  // This rejects inclusion independently of the lower limb values.
  if (x_size > y_size) {
    return false;
  }
  mp_srcptr xp = x.vec->_mp_d;
  mp_srcptr yp = y.vec->_mp_d;
  strict_subset = (x_size < y_size);
  mp_limb_t xl{};
  mp_limb_t yl{};
  if (strict_subset) {
    // The extra high limbs in y already establish inequality. Continue
    // checking only that no lower limb contains a member exclusive to x.
    while (x_size > 0) {
      xl = *xp;
      yl = *yp;
      if ((xl & ~yl) != 0) {
        return false;
      }
    // Entry from the equal-length path has already checked this pair.
    // Advance once, then use the same inclusion-only loop for the suffix.
    strict_subset_next:
      ++xp;
      ++yp;
      --x_size;
    }
  }
  else {
    // Equal lengths do not establish equality: seek the first limb pair
    // that differs, rejecting an x-only bit before accepting a y-only bit
    // as the witness of proper inclusion.
    while (x_size > 0) {
      xl = *xp;
      yl = *yp;
      if (xl != yl) {
        if ((xl & ~yl) != 0) {
          return false;
        }
        strict_subset = true;
        goto strict_subset_next;
      }
      ++xp;
      ++yp;
      --x_size;
    }
  }
  return true;
}

/*! \relatesalso Parma_Polyhedra_Library::Bit_Row */
bool
PPL::strict_subset(const Bit_Row& x, const Bit_Row& y) {
  // Require both inclusion and a witness that the sets differ. Unequal
  // normalized lengths already provide the witness when x is shorter;
  // equal lengths require a differing limb as well as the subset test.
  mp_size_t x_size = x.vec->_mp_size;
  PPL_ASSERT(x_size >= 0);
  const mp_size_t y_size = y.vec->_mp_size;
  PPL_ASSERT(y_size >= 0);
  // A longer normalized x has a high set bit outside y's used storage.
  // This rejects inclusion independently of the lower limb values.
  if (x_size > y_size) {
    return false;
  }
  bool different = (x_size < y_size);
  mp_srcptr xp = x.vec->_mp_d;
  mp_srcptr yp = y.vec->_mp_d;
  while (x_size > 0) {
    const mp_limb_t xl = *xp;
    const mp_limb_t yl = *yp;
    // An x-only member disproves inclusion even after a difference has
    // been found; a y-only member establishes the additional strictness.
    if ((xl & ~yl) != 0) {
      return false;
    }
    if (!different && (xl != yl)) {
      different = true;
    }
    ++xp;
    ++yp;
    --x_size;
  }
  return different;
}

/*! \relatesalso Bit_Row */
bool
PPL::operator==(const Bit_Row& x, const Bit_Row& y) {
  // Compare normalized GMP representations of the finite sets. Different
  // used-limb counts imply different values; when the counts agree, comparing
  // all used limbs is sufficient and ignores spare allocated storage.
  const mp_size_t x_vec_size = x.vec->_mp_size;
  PPL_ASSERT(x_vec_size >= 0);
  const mp_size_t y_vec_size = y.vec->_mp_size;
  PPL_ASSERT(y_vec_size >= 0);

  if (x_vec_size != y_vec_size) {
    return false;
  }

  return mpn_cmp(x.vec->_mp_d, y.vec->_mp_d, x_vec_size) == 0;
}

/*! \relatesalso Bit_Row */
bool
PPL::operator!=(const Bit_Row& x, const Bit_Row& y) {
  // Compare normalized GMP representations of the finite sets. Different
  // used-limb counts imply different values; when the counts agree, comparing
  // all used limbs is sufficient and ignores spare allocated storage.
  const mp_size_t x_vec_size = x.vec->_mp_size;
  PPL_ASSERT(x_vec_size >= 0);
  const mp_size_t y_vec_size = y.vec->_mp_size;
  PPL_ASSERT(y_vec_size >= 0);

  if (x_vec_size != y_vec_size) {
    return true;
  }

  return mpn_cmp(x.vec->_mp_d, y.vec->_mp_d, x_vec_size) != 0;
}

bool
PPL::Bit_Row::OK() const {
  const mp_size_t vec_size = vec->_mp_size;
  const mp_size_t vec_alloc = vec->_mp_alloc;
  return (vec_size >= 0)
    && (vec_alloc >= vec_size)
    && ((vec_size == 0) || (mpz_getlimbn(vec, vec_size-1) != 0));
}

/* @satisfies PPL-SPEC-000445 */
void
PPL::Bit_Row::union_helper(const Bit_Row& y, const Bit_Row& z) {
  // Build the union in storage already large enough for z, the longer source.
  // Cache both source lengths before updating the target: either source may
  // be the target itself. The common prefix is combined before copying the
  // longer source's remaining limbs, whose counterparts in y are implicit zeroes.
  mp_size_t y_size = y.vec->_mp_size;
  mp_size_t z_size = z.vec->_mp_size;
  PPL_ASSERT(y_size <= z_size);
  PPL_ASSERT(vec->_mp_alloc >= z_size);
  vec->_mp_size = z.vec->_mp_size;
  mp_srcptr yp = y.vec->_mp_d;
  mp_srcptr zp = z.vec->_mp_d;
  mp_ptr p = vec->_mp_d;
  z_size -= y_size;
  // Read both source words before writing each destination word. Forward
  // traversal is valid even when the target owns one of the source arrays.
  while (y_size > 0) {
    *p = *yp | * zp;
    ++yp;
    ++zp;
    ++p;
    --y_size;
  }
  // The longer operand supplies the high suffix unchanged, including its
  // nonzero highest limb, so the resulting used-limb count is normalized.
  while (z_size > 0) {
    *p = *zp;
    ++zp;
    ++p;
    --z_size;
  }
}

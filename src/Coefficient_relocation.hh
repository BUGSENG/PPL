/* Consuming relocation of coefficient objects.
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

#ifndef PPL_COEFFICIENT_RELOCATION_HH
#define PPL_COEFFICIENT_RELOCATION_HH 1

#include "Coefficient_defs.hh"
#include <cstddef>
#include <cstring>

namespace Parma_Polyhedra_Library {

// Destination-only slots must be uninitialized or previously consumed
// storage.  Source-only slots are consumed: do not access or destroy their
// old values; reconstruct them or release their storage without destruction.
// Stock GMP retains the existing byte transfers.  Their C++ object-lifetime
// assumptions pose a potential portability risk; no resulting incorrect
// behavior has been reproduced.  See README.gmp-relocation.md.  Bounded
// coefficients retain their existing representation transfers as well.

#if defined(__GNUC__) && !defined(__clang__) \
  && (((__GNUC__ * 100) + __GNUC_MINOR__) >= 800)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wclass-memaccess"
#endif

namespace Implementation {

// A pointer view for the byte transfers below, retaining coefficient alignment
// without identifying the destination as a nontrivially copyable object.  No
// object of this type is constructed or accessed through the view.
/*!
  @satisfies PPL-SPEC-001640
*/
struct alignas(Coefficient) Coefficient_Relocation_Storage {
  unsigned char bytes[sizeof(Coefficient)];
};

} // namespace Implementation

/*! @satisfies PPL-SPEC-001640 */
// Transfer one coefficient to a distinct destination slot.
inline void
relocate_coefficient(Coefficient* to, Coefficient* from) noexcept {
#if defined(PPL_GMP_INTEGERS) && PPL_GMPXX_MPZ_RELOCATION
  Coefficient::relocate_into(to, from);
#else
  std::memcpy(
    reinterpret_cast<Implementation::Coefficient_Relocation_Storage*>(to),
    from, sizeof(Coefficient));
#endif
}

/*! @satisfies PPL-SPEC-001640 */
// Transfer count coefficients between disjoint ranges.  Both pointers must
// designate valid storage, even when count is zero, as required by memcpy.
inline void
relocate_coefficients(Coefficient* to, Coefficient* from,
                      std::size_t count) noexcept {
#if defined(PPL_GMP_INTEGERS) && PPL_GMPXX_MPZ_RELOCATION
  Coefficient::relocate_range(to, from, count);
#else
  std::memcpy(
    reinterpret_cast<Implementation::Coefficient_Relocation_Storage*>(to),
    from, sizeof(Coefficient) * count);
#endif
}

/*! @satisfies PPL-SPEC-001640 */
// Shift count coefficients right within one allocation, allowing overlap.
// Both ranges must fit in the allocation, even with zero count or shift.
// The pointer must designate valid storage, as required by memmove.
inline void
relocate_coefficients_right(Coefficient* from, std::size_t count,
                            std::size_t shift) noexcept {
#if defined(PPL_GMP_INTEGERS) && PPL_GMPXX_MPZ_RELOCATION
  Coefficient::relocate_shift_right(from, count, shift);
#else
  std::memmove(
    reinterpret_cast<Implementation::Coefficient_Relocation_Storage*>(
      from + shift),
    from, sizeof(Coefficient) * count);
#endif
}

#if defined(__GNUC__) && !defined(__clang__) \
  && (((__GNUC__ * 100) + __GNUC_MINOR__) >= 800)
#pragma GCC diagnostic pop
#endif

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_COEFFICIENT_RELOCATION_HH)

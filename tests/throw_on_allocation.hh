/* One-shot allocation failures for single-source test executables.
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

#ifndef PPL_throw_on_allocation_hh
#define PPL_throw_on_allocation_hh 1

#include <cstdlib>
#include <new>

namespace Test_Allocation {

/*!
  \brief A negative value disables injection; zero fails the next allocation.
  @verifies PPL-SPEC-000766
  @verifies PPL-SPEC-000790
*/
static long countdown = -1;
/*!
  \brief Difference between successful replacement allocations and nonnull
    deletions. Shared-library binding can expose only one end of a lifetime:
    this observer is not a complete count of live storage or a leak/no-leak
    certificate.
  @verifies PPL-SPEC-000766
  @verifies PPL-SPEC-000790
*/
static long outstanding = 0;

/*!
  @verifies PPL-SPEC-000367
  @verifies PPL-SPEC-000536
  @verifies PPL-SPEC-000603
  @verifies PPL-SPEC-000604
  @verifies PPL-SPEC-000623
  @verifies PPL-SPEC-000624
  @verifies PPL-SPEC-000660
  @verifies PPL-SPEC-001484
*/
inline long
observed_outstanding() {
  return static_cast<const volatile long&>(outstanding);
}

/*!
  @verifies PPL-SPEC-000009
  @verifies PPL-SPEC-000081
  @verifies PPL-SPEC-000536
  @verifies PPL-SPEC-000603
  @verifies PPL-SPEC-000624
  @verifies PPL-SPEC-000660
  @verifies PPL-SPEC-000878
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
*/
inline long
observed_countdown() {
  return static_cast<const volatile long&>(countdown);
}

// Retain nonzero lifecycle observations without assuming uniform
// interposition. The minimum and maximum describe only the nonzero raw
// deltas.
/*!
  @verifies PPL-SPEC-001484
*/
struct Balance_Observations {
  long nonzero_count = 0;
  long minimum = 0;
  long maximum = 0;

  /*!
    @verifies PPL-SPEC-001484
  */
  void
  record(long before, long after) {
    const long delta = after - before;
    if (delta == 0) {
      return;
    }
    if (nonzero_count++ == 0) {
      minimum = delta;
      maximum = delta;
    } else {
      if (delta < minimum) {
        minimum = delta;
      }
      if (delta > maximum) {
        maximum = delta;
      }
    }
  }
};
} // namespace Test_Allocation

// Keep the replacement allocation boundary visible to compiler analysis.
#if defined(__GNUC__)
__attribute__((__noinline__))
#endif
/*!
  \brief Track owned allocations and inject controlled matrix construction
    failures.
  \param size Logical number of entries in the reference object.
  \return Borrowed position, value or control object selected by this
    fixture.
  @verifies PPL-SPEC-000766
  @verifies PPL-SPEC-000790
*/
void*
operator new(std::size_t size) {
  if (Test_Allocation::countdown >= 0 && Test_Allocation::countdown-- == 0) {
    throw std::bad_alloc();
  }
  void* p = std::malloc(size != 0 ? size : 1);
  if (p == nullptr) {
    throw std::bad_alloc();
  }
  ++Test_Allocation::outstanding;
  return p;
}

// GCC can misdiagnose the matching malloc/free pair after inlining this
// replacement deallocator into library calls.
#if defined(__GNUC__)
__attribute__((__noinline__))
#endif
void
operator delete(void* p) noexcept {
  if (p != nullptr) {
    --Test_Allocation::outstanding;
  }
  std::free(p);
}

void*
operator new[](std::size_t size) {
  return ::operator new(size);
}

void
operator delete[](void* p) noexcept {
  ::operator delete(p);
}

/*!
  \brief Track owned allocations and inject controlled matrix construction
    failures.
  \param p Borrowed address of the observed allocation or placement storage.
  @verifies PPL-SPEC-000766
  @verifies PPL-SPEC-000790
*/
void
operator delete(void* p, std::size_t) noexcept {
  ::operator delete(p);
}

/*!
  \brief Track owned allocations and inject controlled matrix construction
    failures.
  \param p Borrowed address of the observed allocation or placement storage.
  @verifies PPL-SPEC-000766
  @verifies PPL-SPEC-000790
*/
void
operator delete[](void* p, std::size_t) noexcept {
  ::operator delete(p);
}

#endif // !defined(PPL_throw_on_allocation_hh)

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
  @satisfies PPL-SPEC-001736 Holds the number of allocation attempts before failure.
*/
static long countdown = -1;
/*!
  \brief Difference between successful replacement allocations and nonnull
    deletions. Shared-library binding can expose only one end of a lifetime:
    this observer is not a complete count of live storage or a leak/no-leak
    certificate.
  @satisfies PPL-SPEC-001737 Holds the balance of observed replacement events.
*/
static long outstanding = 0;

/*! \brief Reads the allocation balance through a volatile-qualified reference.
  @satisfies PPL-SPEC-001737 Returns the current observed balance.
*/
inline long
observed_outstanding() {
  return static_cast<const volatile long&>(outstanding);
}

/*! \brief Reads the failure countdown through a volatile-qualified reference.
  @satisfies PPL-SPEC-001736 Returns the current countdown.
*/
inline long
observed_countdown() {
  return static_cast<const volatile long&>(countdown);
}

/*! \brief
  Summarizes the nonzero observed balance changes without assuming uniform
  allocation interposition. The minimum and maximum describe those changes.
  @satisfies PPL-SPEC-001737 Stores the count and extrema of nonzero differences.
*/
struct Balance_Observations {
  long nonzero_count = 0;
  long minimum = 0;
  long maximum = 0;

  /*! \brief Records the observed balance change when it is nonzero.
    @satisfies PPL-SPEC-001737 Updates the summary for each nonzero difference.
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

#ifndef PPL_TEST_USE_SYSTEM_ALLOCATOR

// Keep the replacement allocation boundary visible to compiler analysis.
#if defined(__GNUC__)
__attribute__((__noinline__))
#endif
/*!
  \brief Allocates storage and counts successful allocations.
  \param size The requested byte count. A zero request allocates one byte.
  \return A pointer to the allocated storage.
  \exception std::bad_alloc The allocation failed or failure was injected.
  @satisfies PPL-SPEC-001736 Advances the countdown and injects the selected failure.
  @satisfies PPL-SPEC-001737 Counts successful replacement allocations.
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
  \brief Passes the block to the replacement deallocator.
  \param p The pointer being deallocated, which may be null.
  @satisfies PPL-SPEC-001737 Delegates sized scalar deallocation to the accounting path.
*/
void
operator delete(void* p, std::size_t) noexcept {
  ::operator delete(p);
}

/*!
  \brief Passes the block to the replacement deallocator.
  \param p The pointer being deallocated, which may be null.
  @satisfies PPL-SPEC-001737 Delegates sized array deallocation to the accounting path.
*/
void
operator delete[](void* p, std::size_t) noexcept {
  ::operator delete(p);
}

#endif // !defined(PPL_TEST_USE_SYSTEM_ALLOCATOR)

#endif // !defined(PPL_throw_on_allocation_hh)

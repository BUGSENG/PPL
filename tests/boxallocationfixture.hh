/* Executable-owned allocation-size observations for box accounting.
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

#ifndef PPL_boxallocationfixture_hh
#define PPL_boxallocationfixture_hh 1

#include <cstdlib>
#include <new>

namespace Box_Allocation {

/*!
  \brief Track box allocation ownership and controlled failure points.
  @verifies PPL-SPEC-000972
*/
struct Entry {
  void* address;
  std::size_t bytes;
};

/*!
  \brief Track box allocation ownership and controlled failure points.
  @verifies PPL-SPEC-000972
*/
static Entry entries[1024] = {};
/*!
  \brief Track box allocation ownership and controlled failure points.
  @verifies PPL-SPEC-000972
*/
static bool enabled = false;
/*!
  \brief Track box allocation ownership and controlled failure points.
  @verifies PPL-SPEC-000972
*/
static bool exhausted = false;
/*!
  \brief Track box allocation ownership and controlled failure points.
  @verifies PPL-SPEC-000971
*/
static long fail_after = -1;

/*!
  \brief Track box allocation ownership and controlled failure points.
  \param p Borrowed address of the observed allocation or placement storage.
  \param bytes Size in bytes of the observed allocation.
  @verifies PPL-SPEC-000972
*/
inline void
record(void* p, std::size_t bytes) {
  if (!enabled) {
    return;
  }
  for (auto& e : entries) {
    if (e.address == nullptr) {
      e = {p, bytes};
      return;
    }
  }
  exhausted = true;
}

/*!
  \brief Track box allocation ownership and controlled failure points.
  \param p Borrowed address of the observed allocation or placement storage.
  @verifies PPL-SPEC-000972
*/
inline void
forget(void* p) {
  for (auto& e : entries) {
    if (e.address == p) {
      e = {};
      return;
    }
  }
}

/*!
  @verifies PPL-SPEC-000794
  @verifies PPL-SPEC-000971
  @verifies PPL-SPEC-000972
  @verifies PPL-SPEC-001066
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001136
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001226
  @verifies PPL-SPEC-001229
*/
inline std::size_t
live_bytes() {
  std::size_t result = 0;
  for (const auto& e : entries) {
    if (e.address != nullptr) {
      result += e.bytes;
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000794
  @verifies PPL-SPEC-000971
  @verifies PPL-SPEC-000972
  @verifies PPL-SPEC-001066
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001136
  @verifies PPL-SPEC-001139
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001226
  @verifies PPL-SPEC-001229
  @verifies PPL-SPEC-001263
*/
struct Observe {
  /*!
    @verifies PPL-SPEC-000794
    @verifies PPL-SPEC-000971
    @verifies PPL-SPEC-000972
    @verifies PPL-SPEC-001066
    @verifies PPL-SPEC-001073
    @verifies PPL-SPEC-001136
    @verifies PPL-SPEC-001139
    @verifies PPL-SPEC-001155
    @verifies PPL-SPEC-001156
    @verifies PPL-SPEC-001226
    @verifies PPL-SPEC-001229
    @verifies PPL-SPEC-001263
  */
  Observe() {
    enabled = true;
  }

  /*!
    \brief Track box allocation ownership and controlled failure points.
    @verifies PPL-SPEC-000972
  */
  ~Observe() {
    enabled = false;
  }
};
} // namespace Box_Allocation

void*
operator new(std::size_t n) {
  if (Box_Allocation::enabled && Box_Allocation::fail_after >= 0 &&
      Box_Allocation::fail_after-- == 0) {
    Box_Allocation::fail_after = -1;
    throw std::bad_alloc();
  }
  void* p = std::malloc(n ? n : 1);
  if (!p) {
    throw std::bad_alloc();
  }
  Box_Allocation::record(p, n);
  return p;
}
#if defined(__GNUC__)
__attribute__((__noinline__))
#endif
void
operator delete(void* p) noexcept {
  if (p) {
    Box_Allocation::forget(p);
  }
  std::free(p);
}

void*
operator new[](std::size_t n) {
  return ::operator new(n);
}

void
operator delete[](void* p) noexcept {
  ::operator delete(p);
}
void
operator delete(void* p, std::size_t) noexcept {
  ::operator delete(p);
}

/*!
  \brief Track box allocation ownership and controlled failure points.
  \param p Borrowed address of the observed allocation or placement storage.
  @verifies PPL-SPEC-000972
*/
void
operator delete[](void* p, std::size_t) noexcept {
  ::operator delete(p);
}
#endif // !defined(PPL_boxallocationfixture_hh)

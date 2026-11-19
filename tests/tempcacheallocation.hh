/* Thread-safe allocation controls for temporary-cache owner tests.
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

#ifndef PPL_TEST_TEMP_CACHE_ALLOCATION_HH
#define PPL_TEST_TEMP_CACHE_ALLOCATION_HH 1

#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <new>

namespace Cache_Allocation {

/* @verifies PPL-SPEC-000901 */
inline constinit std::atomic<long> outstanding{0};
/* @verifies PPL-SPEC-000901 */
inline thread_local long countdown = -1;

/* @verifies PPL-SPEC-000901 */
inline long
live() {
  return outstanding.load(std::memory_order_relaxed);
}

/* @verifies PPL-SPEC-000901 */
struct Failure {
  long saved;

  /* @verifies PPL-SPEC-000901 */
  explicit Failure(long n) : saved(countdown) {
    countdown = n;
  }

  /* @verifies PPL-SPEC-000901 */
  ~Failure() {
    countdown = saved;
  }
};
} // namespace Cache_Allocation

/* @verifies PPL-SPEC-000901 */
void*
operator new(std::size_t n) {
  if (Cache_Allocation::countdown >= 0 &&
      Cache_Allocation::countdown-- == 0) {
    throw std::bad_alloc();
  }
  void* p = std::malloc(n ? n : 1);
  if (!p) {
    throw std::bad_alloc();
  }
  Cache_Allocation::outstanding.fetch_add(1, std::memory_order_relaxed);
  return p;
}

/* @verifies PPL-SPEC-000901 */
void
operator delete(void* p) noexcept {
  if (p) {
    Cache_Allocation::outstanding.fetch_sub(1, std::memory_order_relaxed);
  }
  std::free(p);
}

/* @verifies PPL-SPEC-000901 */
void*
operator new[](std::size_t n) {
  return ::operator new(n);
}

/* @verifies PPL-SPEC-000901 */
void
operator delete[](void* p) noexcept {
  ::operator delete(p);
}

/* @verifies PPL-SPEC-000901 */
void
operator delete(void* p, std::size_t) noexcept {
  ::operator delete(p);
}

/* @verifies PPL-SPEC-000901 */
void
operator delete[](void* p, std::size_t) noexcept {
  ::operator delete(p);
}

/* @verifies PPL-SPEC-000901 */
void*
operator new(std::size_t n, std::align_val_t requested) {
  const std::size_t alignment = static_cast<std::size_t>(requested);
  const auto maximum = std::numeric_limits<std::size_t>::max();
  if (alignment > maximum - sizeof(void*) ||
      n > maximum - (alignment - 1) - sizeof(void*)) {
    throw std::bad_alloc();
  }
  void* base = ::operator new(n + alignment - 1 + sizeof(void*));
  const std::uintptr_t start =
    reinterpret_cast<std::uintptr_t>(base) + sizeof(void*);
  const std::uintptr_t aligned = (start + alignment - 1) & ~(alignment - 1);
  void* p = reinterpret_cast<void*>(aligned);
  static_cast<void**>(p)[-1] = base;
  return p;
}

/* @verifies PPL-SPEC-000901 */
void
operator delete(void* p, std::align_val_t) noexcept {
  if (p) {
    ::operator delete(static_cast<void**>(p)[-1]);
  }
}

/* @verifies PPL-SPEC-000901 */
void
operator delete(void* p, std::size_t, std::align_val_t a) noexcept {
  ::operator delete(p, a);
}
#endif // !defined(PPL_TEST_TEMP_CACHE_ALLOCATION_HH)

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
site: http://bugseng.com/products/ppl/ . */

#ifndef PPL_throw_on_allocation_hh
#define PPL_throw_on_allocation_hh 1

#include <cstdlib>
#include <new>

namespace Test_Allocation {
// A negative value disables injection; zero fails the next allocation.
static long countdown = -1;
// Successful allocations still owned through these replacement operators.
static long outstanding = 0;
}

void*
operator new(std::size_t size) {
  if (Test_Allocation::countdown >= 0
      && Test_Allocation::countdown-- == 0) {
    throw std::bad_alloc();
  }
  void* p = std::malloc(size != 0 ? size : 1);
  if (p == nullptr)
    throw std::bad_alloc();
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
  if (p != nullptr)
    --Test_Allocation::outstanding;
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

#if __cplusplus >= 201402L
void
operator delete(void* p, std::size_t) noexcept {
  ::operator delete(p);
}

void
operator delete[](void* p, std::size_t) noexcept {
  ::operator delete(p);
}
#endif

#endif // !defined(PPL_throw_on_allocation_hh)

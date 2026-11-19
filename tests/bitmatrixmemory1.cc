/* Test bit-matrix storage against recorded allocation payloads.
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

#include "ppl_test.hh"
#include <cstdio>
#include <cstdlib>
#include <new>

namespace {

/*!
  @verifies PPL-SPEC-000473
*/
struct Allocation {
  void* address;
  std::size_t bytes;
};

/*!
  @verifies PPL-SPEC-000473
*/
Allocation allocations[16] = {};
/* @verifies PPL-SPEC-000473 */
bool recording = false;
/*!
  @verifies PPL-SPEC-000473
*/
bool recorder_exhausted = false;

/*!
  @verifies PPL-SPEC-000473
*/
struct Recording_Guard {
  /*!
    @verifies PPL-SPEC-000473
  */
  Recording_Guard() {
    recording = true;
  }

  /*! \brief
    Stop recording allocations when this observation scope ends.

    @verifies PPL-SPEC-000473
  */
  ~Recording_Guard() {
    recording = false;
  }
};

/* @verifies PPL-SPEC-000473 */
void
remember(void* p, std::size_t n) {
  if (!recording) {
    return;
  }
  for (Allocation& allocation : allocations) {
    if (allocation.address == nullptr) {
      allocation = {p, n};
      return;
    }
  }
  recorder_exhausted = true;
}

/* @verifies PPL-SPEC-000473 */
void
forget(void* p) {
  for (Allocation& allocation : allocations) {
    if (allocation.address == p) {
      allocation = {nullptr, 0};
    }
  }
}

/*!
  @verifies PPL-SPEC-000473
*/
std::size_t
active_payload() {
  std::size_t total = 0;
  for (const Allocation& allocation : allocations) {
    total += allocation.bytes;
  }
  return total;
}
} // namespace

void*
operator new(std::size_t n) {
  void* p = std::malloc(n == 0 ? 1 : n);
  if (p == nullptr) {
    throw std::bad_alloc();
  }
  remember(p, n);
  return p;
}

void
operator delete(void* p) noexcept {
  forget(p);
  std::free(p);
}

void
operator delete(void* p, std::size_t) noexcept {
  ::operator delete(p);
}

namespace {

using namespace Parma_Polyhedra_Library;

/*!
  @verifies PPL-SPEC-000473
*/
bool
check_memory(const Bit_Matrix& matrix, const char* label,
             std::size_t vector_payload = active_payload()) {
  memory_size_type limbs = 0;
  for (dimension_type i = 0; i != matrix.num_rows(); ++i) {
    limbs += matrix[i].external_memory_in_bytes();
  }
  const memory_size_type expected = vector_payload + limbs;
  const memory_size_type actual = matrix.external_memory_in_bytes();
  std::printf("%s: vector-payload=%zu limbs=%zu expected=%zu actual=%zu\n",
              label, vector_payload, static_cast<std::size_t>(limbs),
              static_cast<std::size_t>(expected),
              static_cast<std::size_t>(actual));
  return !recorder_exhausted && expected == actual &&
         matrix.total_memory_in_bytes() == sizeof(Bit_Matrix) + expected &&
         matrix.OK();
}

/*! @verifies PPL-SPEC-000473 Checks exact vector-allocation payload and
 * row-limb ownership through growth, copies, shrinkage and clear.
 */
bool
exercise_memory() {
  bool ok = true;
  // Record the actual allocation payload: no assumption that vector
  // capacity equals its requested row count or a particular growth factor.
  Recording_Guard guard;
  {
    Bit_Matrix matrix(3, 0);
    ok &= check_memory(matrix, "three empty rows");
    matrix.resize(19, 3 * GMP_NUMB_BITS);
    ok &= check_memory(matrix, "grow empty rows");
    matrix[0].set(GMP_NUMB_BITS);
    matrix[18].set(2 * GMP_NUMB_BITS + 3);
    ok &= check_memory(matrix, "with two allocated limb arrays");
    {
      const std::size_t original_payload = active_payload();
      Bit_Matrix copied(matrix);
      ok &= check_memory(copied, "independent copied vector and limbs",
                         active_payload() - original_payload);
      copied[0].clear();
      ok &= check_memory(copied, "copy mutation keeps its allocated limbs",
                         active_payload() - original_payload);
    }
    ok &= check_memory(matrix, "source survives copy destruction");
    matrix.remove_trailing_rows(17);
    ok &= check_memory(matrix, "shrink rows retaining vector capacity");
    matrix.resize(1, 0);
    ok &= check_memory(matrix, "remove every set bit");
    matrix.clear();
    ok &= check_memory(matrix, "clear releases vector storage");
  }
  return ok && active_payload() == 0 && !recorder_exhausted;
}
} // namespace

BEGIN_MAIN
DO_TEST(exercise_memory);
END_MAIN

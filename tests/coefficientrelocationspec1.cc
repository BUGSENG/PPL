/* Native coefficient lifetime and scalar adapter tests.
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
#include "Coefficient_relocation.hh"
#include <memory>
#include <new>
#include <type_traits>

namespace {

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
static_assert(std::is_trivially_move_constructible_v<Coefficient>);
static_assert(std::is_trivially_destructible_v<Coefficient>);
static_assert(!std::is_trivially_copy_constructible_v<Coefficient>);
#endif
/*!
  @verifies PPL-SPEC-001640
*/
struct Storage {
  Coefficient* data;

  /*!
    @verifies PPL-SPEC-001640
  */
  explicit Storage(std::size_t count)
    : data(static_cast<Coefficient*>(
        ::operator new(count * sizeof(Coefficient)))) {
  }

  /*! \brief
    Release the raw coefficient storage owned by this fixture.

    @verifies PPL-SPEC-001640
  */
  ~Storage() {
    ::operator delete(data);
  }

  /*!
    @verifies PPL-SPEC-001640
  */
  Storage(const Storage&) = delete;
  /*!
    @verifies PPL-SPEC-001640
  */
  Storage&
  operator=(const Storage&) = delete;
};

/*!
  @verifies PPL-SPEC-001640
*/
void
construct(Coefficient* p, long value) {
  std::construct_at(p);
  assign_r(*p, value, ROUND_NOT_NEEDED);
#if defined(PPL_GMP_INTEGERS)
  // Force independently owned limb arrays, including values larger than one
  // limb.
  *p <<= 256;
#endif
}

/*!
  @verifies PPL-SPEC-001640
*/
Coefficient
expected(long value) {
  Coefficient x;
  assign_r(x, value, ROUND_NOT_NEEDED);
#if defined(PPL_GMP_INTEGERS)
  x <<= 256;
#endif
  return x;
}

/*! @verifies PPL-SPEC-001640 */
bool
disjoint_and_reused_slots() {
  bool ok = true;
  for (std::size_t count = 0; count != 17; ++count) {
    Storage from(17), to(17);
    for (std::size_t i = 0; i != count; ++i) {
      construct(from.data + i, long(i) * 3 - 17);
    }
    relocate_coefficients(to.data, from.data, count);
    for (std::size_t i = 0; i != count; ++i) {
      ok = ok && to.data[i] == expected(long(i) * 3 - 17);
      std::destroy_at(to.data + i);
      construct(from.data + i, 5);
      ok = ok && from.data[i] == expected(5);
      std::destroy_at(from.data + i);
    }
  }
  Storage from(1), to(1);
  construct(from.data, -91);
  relocate_coefficient(to.data, from.data);
  ok = ok && *to.data == expected(-91);
  std::destroy_at(to.data);
  construct(from.data, 23);
  relocate_coefficient(to.data, from.data);
  ok = ok && *to.data == expected(23);
  std::destroy_at(to.data);
  return ok;
}

/*! @verifies PPL-SPEC-001640 */
bool
overlapping_right_shifts() {
  bool ok = true;
  for (std::size_t count = 0; count != 17; ++count) {
    for (std::size_t shift = 0; shift != 19; ++shift) {
      Storage storage(40);
      for (std::size_t i = 0; i != count; ++i) {
        construct(storage.data + i, long(i) * 7 - 23);
      }
      relocate_coefficients_right(storage.data, count, shift);
      for (std::size_t i = 0; i != count; ++i) {
        ok = ok && storage.data[shift + i] == expected(long(i) * 7 - 23);
        std::destroy_at(storage.data + shift + i);
      }
      // Only source slots outside the output range are consumed and reusable.
      for (std::size_t i = 0; i < count && i < shift; ++i) {
        construct(storage.data + i, -7);
        ok = ok && storage.data[i] == expected(-7);
        std::destroy_at(storage.data + i);
      }
    }
  }
  return ok;
}
} // namespace

BEGIN_MAIN
DO_TEST(disjoint_and_reused_slots);
DO_TEST(overlapping_right_shifts);
END_MAIN

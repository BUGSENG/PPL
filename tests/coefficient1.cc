/* Test coefficient constant values, return traits, and lifetimes.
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

#include "ppl_test.hh"
#include <type_traits>
#include "Coefficient_relocation.hh"
#include <array>
#include <memory>
#include <new>

namespace {

static_assert(std::is_same<decltype(Coefficient_zero()),
                           Coefficient_traits::const_reference>::value,
              "Zero must preserve the configured coefficient return trait.");
static_assert(std::is_same<decltype(Coefficient_one()),
                           Coefficient_traits::const_reference>::value,
              "One must preserve the configured coefficient return trait.");

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)

template <typename T>
using Bounded_Coefficient = Checked_Number<T,
                                          Bounded_Integer_Coefficient_Policy>;

static_assert(std::is_same<Coefficient_traits_template<
                            Bounded_Coefficient<int8_t>>::const_reference,
                           Bounded_Coefficient<int8_t>>::value,
              "8-bit coefficient constants are returned by value.");
static_assert(std::is_same<Coefficient_traits_template<
                            Bounded_Coefficient<int16_t>>::const_reference,
                           Bounded_Coefficient<int16_t>>::value,
              "16-bit coefficient constants are returned by value.");
static_assert(std::is_same<Coefficient_traits_template<
                            Bounded_Coefficient<int32_t>>::const_reference,
                           Bounded_Coefficient<int32_t>>::value,
              "32-bit coefficient constants are returned by value.");
static_assert(std::is_same<Coefficient_traits_template<
                            Bounded_Coefficient<int64_t>>::const_reference,
                           const Bounded_Coefficient<int64_t>&>::value,
              "64-bit coefficient constants require persistent storage.");

#endif

bool
constant_lifetimes() {
  // Use the actual return trait: copies for small coefficients, references
  // to persistent storage for GMP and 64-bit bounded coefficients.
  Coefficient_traits::const_reference zero = Coefficient_zero();
  Coefficient_traits::const_reference one = Coefficient_one();
  if (zero != 0 || one != 1) {
    return false;
  }
  for (unsigned i = 0; i < 64; ++i) {
    Coefficient local(2);
    local *= Coefficient_one();
    local += Coefficient_zero();
    // Mutating a copy must leave the persistent constants unchanged.
    Coefficient copy_zero(zero);
    Coefficient copy_one(one);
    copy_zero += 1;
    copy_one -= 1;
    Coefficient_traits::const_reference next_zero = Coefficient_zero();
    Coefficient_traits::const_reference next_one = Coefficient_one();
    if (local != 2 || copy_zero != 1 || copy_one != 0
        || zero != 0 || one != 1 || next_zero != 0 || next_one != 1) {
      return false;
    }
    if (std::is_lvalue_reference<
          Coefficient_traits::const_reference>::value
        && (&zero != &next_zero || &one != &next_one)) {
      return false;
    }
  }
  return true;
}


// Own only constructed or relocated slots.  Consumed source-only slots must
// be reconstructed before use and must not run their old destructors.
class Relocation_Test_Storage {
public:
  Relocation_Test_Storage()
    : slots_(allocator_.allocate(8)), live_{} {
  }

  ~Relocation_Test_Storage() {
    for (unsigned i = 0; i != 8; ++i) {
      if (live_[i]) {
        slots_[i].~Coefficient();
      }
    }
    allocator_.deallocate(slots_, 8);
  }

  Relocation_Test_Storage(const Relocation_Test_Storage&) = delete;
  Relocation_Test_Storage& operator=(const Relocation_Test_Storage&) = delete;

  Coefficient* slots() {
    return slots_;
  }

  void construct(unsigned i, const Coefficient& value) {
    new (static_cast<void*>(slots_ + i)) Coefficient(value);
    live_[i] = true;
  }

  void consumed(unsigned i) {
    live_[i] = false;
  }

  void relocated(unsigned i) {
    live_[i] = true;
  }

private:
  std::allocator<Coefficient> allocator_;
  Coefficient* slots_;
  std::array<bool, 8> live_;
};

bool
relocation_preserves_owned_coefficient_values() {
  std::array<Coefficient, 4> expected{{Coefficient(0), Coefficient(7),
                                       Coefficient(-11), Coefficient(19)}};
#ifdef PPL_GMP_INTEGERS
  // 2^128 + 51 needs multiple limbs, so reading and destroying the result
  // exercises the transferred GMP limb pointer as well as scalar fields.
  expected[3] = Coefficient("340282366920938463463374607431768211507");
#endif // defined(PPL_GMP_INTEGERS)

  {
    Relocation_Test_Storage from;
    Relocation_Test_Storage to;
    from.construct(3, expected[3]);
    relocate_coefficient(to.slots() + 1, from.slots() + 3);
    from.consumed(3);
    to.relocated(1);
    if (to.slots()[1] != expected[3]) {
      return false;
    }
    from.construct(3, expected[1]);
    if (from.slots()[3] != 7 || to.slots()[1] != expected[3]) {
      return false;
    }
  }

  {
    Relocation_Test_Storage from;
    Relocation_Test_Storage to;
    for (unsigned i = 0; i != 4; ++i) {
      from.construct(i + 2, expected[i]);
    }
    relocate_coefficients(to.slots() + 1, from.slots() + 2, 4);
    for (unsigned i = 0; i != 4; ++i) {
      from.consumed(i + 2);
      to.relocated(i + 1);
    }
    // Zero count still uses valid allocated pointers.
    relocate_coefficients(to.slots(), from.slots(), 0);
    for (unsigned i = 0; i != 4; ++i) {
      if (to.slots()[i + 1] != expected[i]) {
        return false;
      }
    }
  }

  {
    Relocation_Test_Storage row;
    for (unsigned i = 0; i != 4; ++i) {
      row.construct(i, expected[i]);
    }
    relocate_coefficients_right(row.slots(), 4, 2);
    row.consumed(0);
    row.consumed(1);
    row.relocated(4);
    row.relocated(5);
    for (unsigned i = 0; i != 4; ++i) {
      if (row.slots()[i + 2] != expected[i]) {
        return false;
      }
    }
    row.construct(0, expected[2]);
    row.construct(1, expected[1]);
    relocate_coefficients_right(row.slots() + 2, 4, 0);
    relocate_coefficients_right(row.slots(), 0, 0);
    for (unsigned i = 0; i != 4; ++i) {
      if (row.slots()[i + 2] != expected[i]) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(constant_lifetimes);
  DO_TEST(relocation_preserves_owned_coefficient_values);
END_MAIN

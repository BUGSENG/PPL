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

} // namespace

BEGIN_MAIN
  DO_TEST(constant_lifetimes);
END_MAIN

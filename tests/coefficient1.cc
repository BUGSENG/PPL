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
#include <limits>
#include <string>
#include "GMP_Integer_defs.hh"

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

// Each quotient is the integer truncation toward zero, including negatives.
bool
gmp_dyadic_division_signed_boundaries() {
  struct Case { int value; unsigned exponent; int quotient; };
  const Case cases[] = {
    {0, 0, 0}, {0, 7, 0}, {33, 0, 33}, {-33, 0, -33},
    {33, 1, 16}, {-33, 1, -16}, {33, 5, 1}, {-33, 5, -1},
    {33, 6, 0}, {-33, 6, 0}, {32, 5, 1}, {-32, 5, -1},
    {31, 5, 0}, {-31, 5, 0}, {1, 1, 0}, {-1, 1, 0}
  };
  for (const Case& k : cases) {
    const GMP_Integer source(k.value), old_source(source);
    GMP_Integer result(999);
    div_2exp_assign(result, source, k.exponent);
    GMP_Integer in_place(source);
    div_2exp_assign(in_place, in_place, k.exponent);
    if (result != k.quotient || in_place != k.quotient || source != old_source)
      return false;
  }
  return true;
}

bool
gmp_dyadic_division_multiple_limbs() {
  struct Case { const char* value; unsigned exponent; const char* quotient; };
  const Case cases[] = {
    {"340282366920938463463374607431768211507", 64, "18446744073709551616"},
    {"-340282366920938463463374607431768211507", 64, "-18446744073709551616"},
    {"340282366920938463463374607431768211455", 64, "18446744073709551615"},
    {"-340282366920938463463374607431768211455", 64, "-18446744073709551615"},
    {"340282366920938463463374607431768211507", 128, "1"},
    {"-340282366920938463463374607431768211507", 128, "-1"},
    {"340282366920938463463374607431768211507", 129, "0"},
    {"-340282366920938463463374607431768211507", 129, "0"}
  };
  for (const Case& k : cases) {
    const GMP_Integer source(k.value), old_source(source), expected(k.quotient);
    GMP_Integer result(999);
    div_2exp_assign(result, source, k.exponent);
    GMP_Integer in_place(source);
    div_2exp_assign(in_place, in_place, k.exponent);
    if (result != expected || in_place != expected || source != old_source)
      return false;
    GMP_Integer power(1);
    mul_2exp_assign(power, power, k.exponent);
    const GMP_Integer remainder = source - expected*power;
    if (remainder <= -power || remainder >= power
        || (source > 0 && remainder < 0) || (source < 0 && remainder > 0))
      return false;
  }
  return true;
}

bool
gmp_integer_square_root_neighbors() {
  struct Case { unsigned value, root; };
  const Case cases[] = {
    {0, 0}, {1, 1}, {2, 1}, {3, 1}, {4, 2}, {8, 2}, {9, 3},
    {15, 3}, {16, 4}, {17, 4}, {24, 4}, {25, 5}, {26, 5},
    {80, 8}, {81, 9}, {82, 9}
  };
  for (const Case& k : cases) {
    const GMP_Integer source(k.value), old_source(source);
    GMP_Integer result(999);
    sqrt_assign(result, source);
    GMP_Integer in_place(source);
    sqrt_assign(in_place, in_place);
    if (result != k.root || in_place != k.root || source != old_source
        || result*result > source || (result+1)*(result+1) <= source)
      return false;
  }
  return true;
}

bool
gmp_integer_square_roots_multiple_limbs() {
  struct Case { const char* value; const char* root; };
  // The first three values surround (2^64+3)^2; the last is 2^256-1.
  const Case cases[] = {
    {"340282366920938463574055071874025521160", "18446744073709551618"},
    {"340282366920938463574055071874025521161", "18446744073709551619"},
    {"340282366920938463574055071874025521162", "18446744073709551619"},
    {"115792089237316195423570985008687907853269984665640564039457584007913129639935",
     "340282366920938463463374607431768211455"}
  };
  for (const Case& k : cases) {
    const GMP_Integer source(k.value), old_source(source), expected(k.root);
    GMP_Integer result(999);
    sqrt_assign(result, source);
    GMP_Integer in_place(source);
    sqrt_assign(in_place, in_place);
    if (result != expected || in_place != expected || source != old_source
        || result*result > source || (result+1)*(result+1) <= source)
      return false;
  }
  return true;
}

bool
gmp_raw_reference_identity_and_mutation() {
  GMP_Integer owner("340282366920938463463374607431768211507");
  const GMP_Integer& const_owner = owner;
  mpz_class& mutable_view = raw_value(owner);
  const mpz_class& const_view = raw_value(const_owner);
  static_assert(std::is_same<decltype(raw_value(owner)), mpz_class&>::value,
                "A mutable GMP integer exposes a mutable reference.");
  static_assert(std::is_same<decltype(raw_value(const_owner)),
                             const mpz_class&>::value,
                "A const GMP integer exposes a const reference.");
  if (&mutable_view != &owner || &const_view != &const_owner)
    return false;
  const GMP_Integer copy(owner);
  mutable_view += 11;
  if (owner != GMP_Integer("340282366920938463463374607431768211518")
      || const_view != owner
      || copy != GMP_Integer("340282366920938463463374607431768211507"))
    return false;
  owner = -7;
  if (mutable_view != -7 || const_view != -7)
    return false;
  mutable_view = 0;
  return owner == 0 && const_view == 0 && copy > 0;
}

template <typename S, typename U>
bool
signed_unsigned_comparison_pair() {
  const S signed_values[] = {
    std::numeric_limits<S>::min(), static_cast<S>(-1), static_cast<S>(0),
    static_cast<S>(1), std::numeric_limits<S>::max()
  };
  const U unsigned_values[] = {
    static_cast<U>(0), static_cast<U>(1), static_cast<U>(2),
    static_cast<U>(std::numeric_limits<U>::max()-1),
    std::numeric_limits<U>::max()
  };
  for (const S s : signed_values) {
    for (const U u : unsigned_values) {
      // Decimal conversion into an unbounded integer is independent of the
      // machine comparison's promotions and signed/unsigned implementation.
      const GMP_Integer exact_s(std::to_string(s));
      const GMP_Integer exact_u(std::to_string(u));
      const int relation = mpz_cmp(exact_s.get_mpz_t(), exact_u.get_mpz_t());
      if (Checked::lt(s, u) != (relation < 0)
          || Checked::le(s, u) != (relation <= 0)
          || Checked::eq(s, u) != (relation == 0)
          || Checked::lt(u, s) != (relation > 0)
          || Checked::le(u, s) != (relation >= 0)
          || Checked::eq(u, s) != (relation == 0))
        return false;
    }
  }
  return true;
}

bool
signed_unsigned_comparisons_matching_widths() {
  return signed_unsigned_comparison_pair<signed char, unsigned char>()
    && signed_unsigned_comparison_pair<short, unsigned short>()
    && signed_unsigned_comparison_pair<int, unsigned>()
    && signed_unsigned_comparison_pair<long, unsigned long>()
    && signed_unsigned_comparison_pair<long long, unsigned long long>();
}

template <typename S, typename U>
bool
signed_unsigned_comparison_other_width_pair() {
  if constexpr (std::is_same<typename std::make_unsigned<S>::type, U>::value)
    return true;
  return signed_unsigned_comparison_pair<S, U>();
}

template <typename S>
bool
signed_unsigned_comparisons_other_widths() {
  return signed_unsigned_comparison_other_width_pair<S, unsigned char>()
    && signed_unsigned_comparison_other_width_pair<S, unsigned short>()
    && signed_unsigned_comparison_other_width_pair<S, unsigned>()
    && signed_unsigned_comparison_other_width_pair<S, unsigned long>()
    && signed_unsigned_comparison_other_width_pair<S, unsigned long long>();
}

bool
signed_unsigned_comparisons_mixed_widths() {
  return signed_unsigned_comparisons_other_widths<signed char>()
    && signed_unsigned_comparisons_other_widths<short>()
    && signed_unsigned_comparisons_other_widths<int>()
    && signed_unsigned_comparisons_other_widths<long>()
    && signed_unsigned_comparisons_other_widths<long long>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(constant_lifetimes);
  DO_TEST(relocation_preserves_owned_coefficient_values);
  DO_TEST(gmp_dyadic_division_signed_boundaries);
  DO_TEST(gmp_dyadic_division_multiple_limbs);
  DO_TEST(gmp_integer_square_root_neighbors);
  DO_TEST(gmp_integer_square_roots_multiple_limbs);
  DO_TEST(gmp_raw_reference_identity_and_mutation);
  DO_TEST(signed_unsigned_comparisons_matching_widths);
  DO_TEST(signed_unsigned_comparisons_mixed_widths);
END_MAIN

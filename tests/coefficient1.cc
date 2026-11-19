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
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <type_traits>
#include "Coefficient_relocation.hh"
#include <array>
#include <vector>
#include <cfenv>
#include <cmath>
#include <climits>
#include <memory>
#include <new>
#include <limits>
#include <string>
#include <stdexcept>
#include "GMP_Integer_defs.hh"
#include "math_utilities_defs.hh"

namespace {

static_assert(std::is_same<decltype(Coefficient_zero()),
                           Coefficient_traits::const_reference>::value,
              "Zero must preserve the configured coefficient return trait.");
static_assert(std::is_same<decltype(Coefficient_one()),
                           Coefficient_traits::const_reference>::value,
              "One must preserve the configured coefficient return trait.");

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)

template <typename T>
using Bounded_Coefficient =
  Checked_Number<T, Bounded_Integer_Coefficient_Policy>;

static_assert(
  std::is_same<
    Coefficient_traits_template<Bounded_Coefficient<int8_t>>::const_reference,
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

/*! @verifies PPL-SPEC-000046 Checks constant values, repeated borrowed
    reference identity and independence of coefficient value copies. */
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
    if (local != 2 || copy_zero != 1 || copy_one != 0 || zero != 0 ||
        one != 1 || next_zero != 0 || next_one != 1) {
      return false;
    }
    if (std::is_lvalue_reference<
          Coefficient_traits::const_reference>::value &&
        (&zero != &next_zero || &one != &next_one)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Own only constructed or relocated slots.  Consumed source-only slots
    must be reconstructed before use and must not run their old destructors.
  @verifies PPL-SPEC-001640
*/
class Relocation_Test_Storage {
public:
  /*!
    \brief Track owned coefficient slots across consuming relocation.
    @verifies PPL-SPEC-001640
  */
  Relocation_Test_Storage() : slots_(allocator_.allocate(8)), live_{} {
  }

  /*!
    \brief Track owned coefficient slots across consuming relocation.
    @verifies PPL-SPEC-001640
  */
  ~Relocation_Test_Storage() {
    for (unsigned i = 0; i != 8; ++i) {
      if (live_[i]) {
        slots_[i].~Coefficient();
      }
    }
    allocator_.deallocate(slots_, 8);
  }

  /*!
    \brief Track owned coefficient slots across consuming relocation.
    @verifies PPL-SPEC-001640
  */
  Relocation_Test_Storage(const Relocation_Test_Storage&) = delete;
  /*!
    \brief Track owned coefficient slots across consuming relocation.
    \return Reference to this assigned control object.
    @verifies PPL-SPEC-001640
  */
  Relocation_Test_Storage&
  operator=(const Relocation_Test_Storage&) = delete;

  /*!
    \brief Track owned coefficient slots across consuming relocation.
    \return Borrowed start of the owned coefficient placement slots.
    @verifies PPL-SPEC-001640
  */
  Coefficient*
  slots() {
    return slots_;
  }

  /*!
    \brief Track owned coefficient slots across consuming relocation.
    \param i Owned placement slot to construct or mark as consumed/relocated.
    \param value Input value inspected or supplied by this control.
    @verifies PPL-SPEC-001640
  */
  void
  construct(unsigned i, const Coefficient& value) {
    new (static_cast<void*>(slots_ + i)) Coefficient(value);
    live_[i] = true;
  }

  /*!
    \brief Track owned coefficient slots across consuming relocation.
    \param i Owned placement slot to construct or mark as consumed/relocated.
    @verifies PPL-SPEC-001640
  */
  void
  consumed(unsigned i) {
    live_[i] = false;
  }

  /*!
    \brief Track owned coefficient slots across consuming relocation.
    \param i Owned placement slot to construct or mark as consumed/relocated.
    @verifies PPL-SPEC-001640
  */
  void
  relocated(unsigned i) {
    live_[i] = true;
  }

private:
  std::allocator<Coefficient> allocator_;
  Coefficient* slots_;
  std::array<bool, 8> live_;
};

/*!
  \brief Track owned coefficient slots across consuming relocation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001640
*/
bool
relocation_preserves_owned_coefficient_values() {
  std::array<Coefficient, 4> expected{
    {Coefficient(0), Coefficient(7), Coefficient(-11), Coefficient(19)}};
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

/*!
  \brief Each quotient is the integer truncation toward zero, including
    negatives.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000515
*/
bool
gmp_dyadic_division_signed_boundaries() {
  struct Case {
    int value;
    unsigned exponent;
    int quotient;
  };

  const Case cases[] = {
    {0, 0, 0},   {0, 7, 0},     {33, 0, 33}, {-33, 0, -33},
    {33, 1, 16}, {-33, 1, -16}, {33, 5, 1},  {-33, 5, -1},
    {33, 6, 0},  {-33, 6, 0},   {32, 5, 1},  {-32, 5, -1},
    {31, 5, 0},  {-31, 5, 0},   {1, 1, 0},   {-1, 1, 0}};
  for (const Case& k : cases) {
    const GMP_Integer source(k.value), old_source(source);
    GMP_Integer result(999);
    div_2exp_assign(result, source, k.exponent);
    GMP_Integer in_place(source);
    div_2exp_assign(in_place, in_place, k.exponent);
    if (result != k.quotient || in_place != k.quotient ||
        source != old_source) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Compare directed GMP binary quotients with literal bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000515
*/
bool
gmp_dyadic_division_multiple_limbs() {
  struct Case {
    const char* value;
    unsigned exponent;
    const char* quotient;
  };

  const Case cases[] = {
    {"340282366920938463463374607431768211507", 64, "18446744073709551616"},
    {"-340282366920938463463374607431768211507", 64, "-18446744073709551616"},
    {"340282366920938463463374607431768211455", 64, "18446744073709551615"},
    {"-340282366920938463463374607431768211455", 64, "-18446744073709551615"},
    {"340282366920938463463374607431768211507", 128, "1"},
    {"-340282366920938463463374607431768211507", 128, "-1"},
    {"340282366920938463463374607431768211507", 129, "0"},
    {"-340282366920938463463374607431768211507", 129, "0"}};
  for (const Case& k : cases) {
    const GMP_Integer source(k.value), old_source(source),
      expected(k.quotient);
    GMP_Integer result(999);
    div_2exp_assign(result, source, k.exponent);
    GMP_Integer in_place(source);
    div_2exp_assign(in_place, in_place, k.exponent);
    if (result != expected || in_place != expected || source != old_source) {
      return false;
    }
    GMP_Integer power(1);
    mul_2exp_assign(power, power, k.exponent);
    const GMP_Integer remainder = source - expected * power;
    if (remainder <= -power || remainder >= power ||
        (source > 0 && remainder < 0) || (source < 0 && remainder > 0)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check unbounded integer roots around exact square neighbors.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000519
*/
bool
gmp_integer_square_root_neighbors() {
  struct Case {
    unsigned value, root;
  };

  const Case cases[] = {{0, 0},  {1, 1},  {2, 1},  {3, 1},  {4, 2},  {8, 2},
                        {9, 3},  {15, 3}, {16, 4}, {17, 4}, {24, 4}, {25, 5},
                        {26, 5}, {80, 8}, {81, 9}, {82, 9}};
  for (const Case& k : cases) {
    const GMP_Integer source(k.value), old_source(source);
    GMP_Integer result(999);
    sqrt_assign(result, source);
    GMP_Integer in_place(source);
    sqrt_assign(in_place, in_place);
    if (result != k.root || in_place != k.root || source != old_source ||
        result * result > source || (result + 1) * (result + 1) <= source) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check unbounded integer roots around exact square neighbors.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000519
*/
bool
gmp_integer_square_roots_multiple_limbs() {
  struct Case {
    const char* value;
    const char* root;
  };

  // The first three values surround (2^64+3)^2; the last is 2^256-1.
  const Case cases[] = {
    {"340282366920938463574055071874025521160", "18446744073709551618"},
    {"340282366920938463574055071874025521161", "18446744073709551619"},
    {"340282366920938463574055071874025521162", "18446744073709551619"},
    {"115792089237316195423570985008687907853269984665640564039457584007913129639935",
     "340282366920938463463374607431768211455"}};
  for (const Case& k : cases) {
    const GMP_Integer source(k.value), old_source(source), expected(k.root);
    GMP_Integer result(999);
    sqrt_assign(result, source);
    GMP_Integer in_place(source);
    sqrt_assign(in_place, in_place);
    if (result != expected || in_place != expected || source != old_source ||
        result * result > source || (result + 1) * (result + 1) <= source) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check borrowed raw scalar references and their mutation identity.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000558
*/
bool
gmp_raw_reference_identity_and_mutation() {
  GMP_Integer owner("340282366920938463463374607431768211507");
  const GMP_Integer& const_owner = owner;
  mpz_class& mutable_view = raw_value(owner);
  const mpz_class& const_view = raw_value(const_owner);
  static_assert(std::is_same<decltype(raw_value(owner)), mpz_class&>::value,
                "A mutable GMP integer exposes a mutable reference.");
  static_assert(
    std::is_same<decltype(raw_value(const_owner)), const mpz_class&>::value,
    "A const GMP integer exposes a const reference.");
  if (&mutable_view != &owner || &const_view != &const_owner) {
    return false;
  }
  const GMP_Integer copy(owner);
  mutable_view += 11;
  if (owner != GMP_Integer("340282366920938463463374607431768211518") ||
      const_view != owner ||
      copy != GMP_Integer("340282366920938463463374607431768211507")) {
    return false;
  }
  owner = -7;
  if (mutable_view != -7 || const_view != -7) {
    return false;
  }
  mutable_view = 0;
  return owner == 0 && const_view == 0 && copy > 0;
}

/*!
  \brief Compare signed and unsigned scalar values with an exact order
    oracle.
  \tparam S Scalar or control type selected for this verification family.
  \tparam U Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
template <typename S, typename U>
bool
signed_unsigned_comparison_pair() {
  const S signed_values[] = {
    std::numeric_limits<S>::min(), static_cast<S>(-1), static_cast<S>(0),
    static_cast<S>(1), std::numeric_limits<S>::max()};
  const U unsigned_values[] = {
    static_cast<U>(0), static_cast<U>(1), static_cast<U>(2),
    static_cast<U>(std::numeric_limits<U>::max() - 1),
    std::numeric_limits<U>::max()};
  for (const S s : signed_values) {
    for (const U u : unsigned_values) {
      // Decimal conversion into an unbounded integer is independent of the
      // machine comparison's promotions and signed/unsigned implementation.
      const GMP_Integer exact_s(std::to_string(s));
      const GMP_Integer exact_u(std::to_string(u));
      const int relation = mpz_cmp(exact_s.get_mpz_t(), exact_u.get_mpz_t());
      if (Checked::lt(s, u) != (relation < 0) ||
          Checked::le(s, u) != (relation <= 0) ||
          Checked::eq(s, u) != (relation == 0) ||
          Checked::lt(u, s) != (relation > 0) ||
          Checked::le(u, s) != (relation >= 0) ||
          Checked::eq(u, s) != (relation == 0)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Compare signed and unsigned scalar values with an exact order
    oracle.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
bool
signed_unsigned_comparisons_matching_widths() {
  return signed_unsigned_comparison_pair<signed char, unsigned char>() &&
         signed_unsigned_comparison_pair<short, unsigned short>() &&
         signed_unsigned_comparison_pair<int, unsigned>() &&
         signed_unsigned_comparison_pair<long, unsigned long>() &&
         signed_unsigned_comparison_pair<long long, unsigned long long>();
}

/*!
  \brief Compare signed and unsigned scalar values with an exact order
    oracle.
  \tparam S Scalar or control type selected for this verification family.
  \tparam U Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
template <typename S, typename U>
bool
signed_unsigned_comparison_other_width_pair() {
  if constexpr (std::is_same<typename std::make_unsigned<S>::type,
                             U>::value) {
    return true;
  }
  return signed_unsigned_comparison_pair<S, U>();
}

/*!
  \brief Compare signed and unsigned scalar values with an exact order
    oracle.
  \tparam S Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
template <typename S>
bool
signed_unsigned_comparisons_other_widths() {
  return signed_unsigned_comparison_other_width_pair<S, unsigned char>() &&
         signed_unsigned_comparison_other_width_pair<S, unsigned short>() &&
         signed_unsigned_comparison_other_width_pair<S, unsigned>() &&
         signed_unsigned_comparison_other_width_pair<S, unsigned long>() &&
         signed_unsigned_comparison_other_width_pair<S, unsigned long long>();
}

/*!
  \brief Compare signed and unsigned scalar values with an exact order
    oracle.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000575
*/
bool
signed_unsigned_comparisons_mixed_widths() {
  return signed_unsigned_comparisons_other_widths<signed char>() &&
         signed_unsigned_comparisons_other_widths<short>() &&
         signed_unsigned_comparisons_other_widths<int>() &&
         signed_unsigned_comparisons_other_widths<long>() &&
         signed_unsigned_comparisons_other_widths<long long>();
}

/*!
  \brief Check numerical payload ownership and reported memory sizes.
  \param significant_bits Number of source significand bits represented by
    the control.
  \return Reference value or control result for the selected verification
    case.
  @verifies PPL-SPEC-001632
  @verifies PPL-SPEC-000560
*/
memory_size_type
minimum_integer_payload_bytes(unsigned significant_bits) {
  // Information carried by the mathematical value gives a byte lower bound;
  // no limb count, allocation field or GMP capacity formula is inspected.
  return (significant_bits + CHAR_BIT - 1) / CHAR_BIT;
}

/*!
  \brief Check numerical payload ownership and reported memory sizes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001632
  @verifies PPL-SPEC-000560
*/
bool
gmp_integer_owned_memory_after_donor_release() {
  mpz_class donor = 1;
  donor <<= 4096;
  donor += 3;
  const mpz_class copy(donor);
  const memory_size_type minimum = minimum_integer_payload_bytes(4097);
  if (external_memory_in_bytes(donor) < minimum ||
      external_memory_in_bytes(copy) < minimum ||
      total_memory_in_bytes(donor) !=
        sizeof(donor) + external_memory_in_bytes(donor) ||
      total_memory_in_bytes(copy) !=
        sizeof(copy) + external_memory_in_bytes(copy)) {
    return false;
  }
  {
    mpz_class empty;
    donor.swap(empty);
  }
  // The only owning donor storage has now been released. The copied value
  // has bits 4096, one and zero set, and no other bits.
  if (donor != 0 || mpz_sizeinbase(copy.get_mpz_t(), 2) != 4097 ||
      mpz_popcount(copy.get_mpz_t()) != 3 ||
      !mpz_tstbit(copy.get_mpz_t(), 4096) ||
      !mpz_tstbit(copy.get_mpz_t(), 1) || !mpz_tstbit(copy.get_mpz_t(), 0)) {
    return false;
  }
  return external_memory_in_bytes(copy) >= minimum &&
         total_memory_in_bytes(donor) ==
           sizeof(donor) + external_memory_in_bytes(donor);
}

/*!
  \brief Check numerical payload ownership and reported memory sizes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001632
  @verifies PPL-SPEC-000560
*/
bool
gmp_rational_owned_memory_after_donor_release() {
  mpz_class power = 1;
  power <<= 4096;
  mpq_class donor(power + 3, power + 1);
  donor.canonicalize();
  const mpq_class copy(donor);
  // The odd numerator and denominator differ by two, so they are coprime.
  // Each needs 4097 bits; the two independent integers need both payloads.
  const memory_size_type minimum = 2 * minimum_integer_payload_bytes(4097);
  if (external_memory_in_bytes(copy) < minimum ||
      total_memory_in_bytes(copy) !=
        sizeof(copy) + external_memory_in_bytes(copy)) {
    return false;
  }
  {
    mpq_class empty;
    donor.swap(empty);
  }
  return donor == 0 && copy.get_num() == power + 3 &&
         copy.get_den() == power + 1 &&
         external_memory_in_bytes(copy) >= minimum &&
         total_memory_in_bytes(donor) ==
           sizeof(donor) + external_memory_in_bytes(donor);
}

/*!
  \brief Check numerical payload ownership and reported memory sizes.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001632
  @verifies PPL-SPEC-000560
*/
bool
checked_number_owned_memory_observers() {
  using Checked_Integer =
    Checked_Number<mpz_class, Debug_WRD_Extended_Number_Policy>;
  using Checked_Rational =
    Checked_Number<mpq_class, Debug_WRD_Extended_Number_Policy>;
  mpz_class power = 1;
  power <<= 2048;
  const mpz_class integer_value = power + 1;
  mpq_class rational_value(power + 3, power + 1);
  rational_value.canonicalize();
  const Checked_Integer integer(integer_value, ROUND_NOT_NEEDED);
  const Checked_Rational rational(rational_value, ROUND_NOT_NEEDED);
  const memory_size_type integer_minimum =
    minimum_integer_payload_bytes(2049);
  return integer.raw_value() == integer_value &&
         rational.raw_value() == rational_value &&
         external_memory_in_bytes(integer) >= integer_minimum &&
         external_memory_in_bytes(rational) >= 2 * integer_minimum &&
         total_memory_in_bytes(integer) ==
           sizeof(integer) + external_memory_in_bytes(integer) &&
         total_memory_in_bytes(rational) ==
           sizeof(rational) + external_memory_in_bytes(rational);
}

/*!
  \brief Supply only the default needed by the value factories.  All
    exceptional result handling remains that of the production
    extended-number policy.
  @verifies PPL-SPEC-000916
*/
struct Factory_Extended_Policy : Extended_Number_Policy {
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = ROUND_IGNORE;
};

/*!
  \brief Policy capability matrix for checked scalar limits.
  \tparam Infinity Whether the selected policy admits infinities.
  \tparam NaN Whether the selected policy admits NaN.
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000579
*/
template <bool Infinity, bool NaN>
struct Limits_Capability_Policy : Factory_Extended_Policy {
  static constexpr bool has_infinity = Infinity;
  static constexpr bool has_nan = NaN;
};

/*!
  \brief Check typed special factories and their result-policy routing.
  \tparam Number Scalar or control type selected for this verification
    family.
  \param value Input value inspected or supplied by this control.
  \param kind Selected finite or special value class.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
template <typename Number>
bool
factory_special_matches(const Number& value, int kind) {
  // A NaN is unordered; never use equality as its value oracle.
  if (kind == 2) {
    return is_not_a_number(value) && !is_minus_infinity(value) &&
           !is_plus_infinity(value) &&
           value.classify(true, true, true) == V_NAN;
  }
  const Result expected = kind < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY;
  return !is_not_a_number(value) && is_minus_infinity(value) == (kind < 0) &&
         is_plus_infinity(value) == (kind > 0) &&
         infinity_sign(value) == kind &&
         value.classify(true, true, true) == expected;
}

/*!
  \brief Check typed special factories and their result-policy routing.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
template <typename Raw>
bool
infinity_factory_for_type() {
  using Number = Checked_Number<Raw, Factory_Extended_Policy>;
  const Number minus = minus_infinity<Number>();
  const Number plus = plus_infinity<Number>();
  const Number minus_copy(minus), plus_copy(plus);
  if (!factory_special_matches(minus, -1) ||
      !factory_special_matches(plus, 1)) {
    return false;
  }
  for (int literal : {0, 1, 19}) {
    Number finite;
    finite.raw_value() = static_cast<Raw>(literal);
    if (!(minus < finite) || !(finite < plus) || !(minus < plus) ||
        !(minus_copy == minus) || !(plus_copy == plus) ||
        is_not_a_number(finite) || infinity_sign(finite) != 0) {
      return false;
    }
  }
  return factory_special_matches(minus_copy, -1) &&
         factory_special_matches(plus_copy, 1);
}

/*!
  \brief Check typed special factories and their result-policy routing.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
template <typename Raw>
bool
nan_factory_rejection_for_type() {
  using Number = Checked_Number<Raw, Factory_Extended_Policy>;
  const Number unaffected(7, ROUND_NOT_NEEDED);
  // The policy advertises a NaN representation and rejects NaN results.
  // This is a factory/handler contract, not a failed-payload inspection.
  for (unsigned attempt = 0; attempt != 3; ++attempt) {
    bool rejected = false;
    try {
      const Number result = not_a_number<Number>();
      (void)result;
    } catch (const std::domain_error&) {
      rejected = true;
    }
    if (!rejected || unaffected.raw_value() != Raw(7) ||
        is_not_a_number(unaffected) || infinity_sign(unaffected) != 0) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check capability-dependent numerical limits and reserved endpoints.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000579
*/
template <typename Raw>
bool
limits_special_values_for_type() {
  using Number = Checked_Number<Raw, Factory_Extended_Policy>;
  using Limits = std::numeric_limits<Number>;
  static_assert(Limits::has_infinity && Limits::has_quiet_NaN,
                "Call only advertised special-value factories.");
  Number plus = Limits::infinity();
  Number nan = Limits::quiet_NaN();
  const Number plus_copy(plus), nan_copy(nan);
  if (!factory_special_matches(plus, 1) || !factory_special_matches(nan, 2) ||
      !(plus == plus_infinity<Number>())) {
    return false;
  }
  // numeric_limits creates a value; unlike the checked special constructor,
  // it does not dispatch the policy's throwing result handler.
  if (assign_r(plus, 13, ROUND_NOT_NEEDED) != V_EQ ||
      assign_r(nan, 17, ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  return plus.raw_value() == Raw(13) && nan.raw_value() == Raw(17) &&
         !is_not_a_number(plus) && !is_not_a_number(nan) &&
         infinity_sign(plus) == 0 && infinity_sign(nan) == 0 &&
         factory_special_matches(plus_copy, 1) &&
         factory_special_matches(nan_copy, 2);
}

/*!
  \brief Check capability-dependent numerical limits and reserved endpoints.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Infinity Whether the selected policy admits infinities.
  \tparam NaN Whether the selected policy admits NaN.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000579
*/
template <typename Raw, bool Infinity, bool NaN>
bool
native_limits_capability_for_type() {
  using Policy = Limits_Capability_Policy<Infinity, NaN>;
  using Number = Checked_Number<Raw, Policy>;
  using Limits = std::numeric_limits<Number>;
  static_assert(
    Limits::has_infinity == Infinity && Limits::has_quiet_NaN == NaN,
    "Checked numeric limits must report the chosen capabilities.");
  const Number low = Limits::min(), high = Limits::max();
  if (is_not_a_number(low) || is_not_a_number(high) ||
      infinity_sign(low) != 0 || infinity_sign(high) != 0 || !(low < high)) {
    return false;
  }
  // The finite bounds must exclude precisely the reserved native payloads.
  // Count them with exact integers, avoiding overflow even at native limits.
  const mpz_class native_min(std::to_string(std::numeric_limits<Raw>::min()));
  const mpz_class native_max(std::to_string(std::numeric_limits<Raw>::max()));
  const mpz_class actual_min(std::to_string(low.raw_value()));
  const mpz_class actual_max(std::to_string(high.raw_value()));
  const unsigned low_reserved =
    std::is_signed<Raw>::value ? unsigned(Infinity) + unsigned(NaN) : 0;
  const unsigned high_reserved = std::is_signed<Raw>::value
                                   ? unsigned(Infinity)
                                   : 2 * unsigned(Infinity) + unsigned(NaN);
  if (actual_min != native_min + low_reserved ||
      actual_max != native_max - high_reserved) {
    return false;
  }
  for (int literal : {0, 1, 19}) {
    Number finite;
    finite.raw_value() = static_cast<Raw>(literal);
    if (!(low <= finite) || !(finite <= high)) {
      return false;
    }
  }
  // Exhaustive one-byte domains independently establish extremality: every
  // payload below/above the reported finite range must be a special value.
  if constexpr (std::numeric_limits<Raw>::digits <= 8) {
    for (int n = std::numeric_limits<Raw>::min();
         n <= std::numeric_limits<Raw>::max(); ++n) {
      Number value;
      value.raw_value() = static_cast<Raw>(n);
      const bool special =
        is_not_a_number(value) || infinity_sign(value) != 0;
      const bool outside = n < low.raw_value() || n > high.raw_value();
      if (special != outside) {
        return false;
      }
    }
  }
  // Never call infinity() or quiet_NaN() when the capability is absent.
  if constexpr (Infinity) {
    const Number plus = Limits::infinity();
    const Number minus = minus_infinity<Number>();
    if (!factory_special_matches(plus, 1) ||
        !factory_special_matches(minus, -1) || !(minus < low) ||
        !(high < plus)) {
      return false;
    }
  }
  if constexpr (NaN) {
    const Number nan = Limits::quiet_NaN();
    if (!factory_special_matches(nan, 2)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check capability-dependent numerical limits and reserved endpoints.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000579
*/
template <typename Raw>
bool
native_limits_all_capabilities() {
  return native_limits_capability_for_type<Raw, false, false>() &&
         native_limits_capability_for_type<Raw, false, true>() &&
         native_limits_capability_for_type<Raw, true, false>() &&
         native_limits_capability_for_type<Raw, true, true>();
}

/*!
  \brief Check owned GMP special factory values across donor histories.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
  @verifies PPL-SPEC-000579
*/
template <typename Raw>
bool
gmp_factory_owned_histories_for_type() {
  using Number = Checked_Number<Raw, Factory_Extended_Policy>;
  std::array<Number, 3> values{{minus_infinity<Number>(),
                                plus_infinity<Number>(),
                                std::numeric_limits<Number>::quiet_NaN()}};
  const std::array<Number, 3> snapshots(values);
  const std::array<int, 3> kinds{{-1, 1, 2}};
  // The GMP donor is genuinely finite and multi-limb.  Special values are
  // inspected only through the checked-number classification interface.
  Raw expected("340282366920938463463374607431768211507");
  {
    Raw donor(expected);
    for (auto& value : values) {
      if (assign_r(value, donor, ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
    }
    donor = 2;
  }
  for (unsigned i = 0; i != values.size(); ++i) {
    if (values[i].raw_value() != expected || is_not_a_number(values[i]) ||
        infinity_sign(values[i]) != 0 ||
        !factory_special_matches(snapshots[i], kinds.at(i))) {
      return false;
    }
  }
  // Releasing all modified owners must preserve every saved special value.
  {
    std::array<Number, 3> finite_copies(values);
    for (auto& value : values) {
      if (assign_r(value, 0, ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
    }
    for (const auto& copy : finite_copies) {
      if (copy.raw_value() != expected) {
        return false;
      }
    }
  }
  expected = 3;
  for (unsigned i = 0; i != snapshots.size(); ++i) {
    if (!factory_special_matches(snapshots[i], kinds.at(i))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Run special factory controls for the selected scalar family.
  \tparam Raw Scalar or control type selected for this verification family.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
template <typename Raw>
bool
native_factory_family(unsigned family) {
  switch (family) {
  case 0:
    return infinity_factory_for_type<Raw>();
  case 1:
    return nan_factory_rejection_for_type<Raw>();
  case 2:
    return limits_special_values_for_type<Raw>();
  default:
    return native_limits_all_capabilities<Raw>();
  }
}

/*!
  \brief Run special factory controls for the selected scalar family.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
bool
signed_factory_family(unsigned family) {
  return native_factory_family<signed char>(family) &&
         native_factory_family<short>(family) &&
         native_factory_family<int>(family) &&
         native_factory_family<long>(family) &&
         native_factory_family<long long>(family) &&
         (!std::is_signed<char>::value ||
          native_factory_family<char>(family));
}

/*!
  \brief Run special factory controls for the selected scalar family.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
bool
unsigned_factory_family(unsigned family) {
  return native_factory_family<unsigned char>(family) &&
         native_factory_family<unsigned short>(family) &&
         native_factory_family<unsigned int>(family) &&
         native_factory_family<unsigned long>(family) &&
         native_factory_family<unsigned long long>(family) &&
         (std::is_signed<char>::value || native_factory_family<char>(family));
}

/*!
  \brief Run special factory controls for the selected scalar family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
bool
gmp_integer_infinity_value_factories() {
  return infinity_factory_for_type<mpz_class>();
}

/*!
  \brief Run special factory controls for the selected scalar family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
bool
gmp_rational_infinity_value_factories() {
  return infinity_factory_for_type<mpq_class>();
}

/*!
  \brief Run special factory controls for the selected scalar family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
bool
signed_native_infinity_value_factories() {
  return signed_factory_family(0);
}

/*!
  \brief Run special factory controls for the selected scalar family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
bool
unsigned_native_infinity_value_factories() {
  return unsigned_factory_family(0);
}

/*!
  \brief Run special factory controls for the selected scalar family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
bool
gmp_integer_nan_factory_policy_rejection() {
  return nan_factory_rejection_for_type<mpz_class>();
}

/*!
  \brief Run special factory controls for the selected scalar family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
bool
gmp_rational_nan_factory_policy_rejection() {
  return nan_factory_rejection_for_type<mpq_class>();
}

/*!
  \brief Run special factory controls for the selected scalar family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
bool
signed_native_nan_factory_policy_rejection() {
  return signed_factory_family(1);
}

/*!
  \brief Run special factory controls for the selected scalar family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
*/
bool
unsigned_native_nan_factory_policy_rejection() {
  return unsigned_factory_family(1);
}

/*!
  \brief Check scalar limits and their special-value factories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000579
*/
bool
gmp_integer_numeric_limits_specials() {
  return limits_special_values_for_type<mpz_class>();
}

/*!
  \brief Check scalar limits and their special-value factories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000579
*/
bool
gmp_rational_numeric_limits_specials() {
  return limits_special_values_for_type<mpq_class>();
}

/*!
  \brief Check scalar limits and their special-value factories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000579
*/
bool
signed_native_numeric_limits_specials() {
  return signed_factory_family(2);
}

/*!
  \brief Check scalar limits and their special-value factories.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000579
*/
bool
unsigned_native_numeric_limits_specials() {
  return unsigned_factory_family(2);
}

/*!
  \brief Check bounded scalar finite limits under each capability policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000577
*/
bool
signed_native_numeric_limits_finite_bounds() {
  return signed_factory_family(3);
}

/*!
  \brief Check bounded scalar finite limits under each capability policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000577
*/
bool
unsigned_native_numeric_limits_finite_bounds() {
  return unsigned_factory_family(3);
}

/*!
  \brief Check that GMP special factory results own their storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
  @verifies PPL-SPEC-000579
*/
bool
gmp_integer_factory_ownership_histories() {
  return gmp_factory_owned_histories_for_type<mpz_class>();
}

/*!
  \brief Check that GMP special factory results own their storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000916
  @verifies PPL-SPEC-000579
*/
bool
gmp_rational_factory_ownership_histories() {
  return gmp_factory_owned_histories_for_type<mpq_class>();
}

/*!
  \brief Check selective finite native classification under each policy.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \param nan Whether NaN is expected or its classification is requested.
  \param infinity Independent infinity classification or sign.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
template <typename Raw, typename Policy>
bool
finite_classification_cell_for_policy(bool nan, bool infinity, bool sign) {
  using Number = Checked_Number<Raw, Policy>;
  const Number lower = std::numeric_limits<Number>::min();
  const Number upper = std::numeric_limits<Number>::max();
  // Checked numeric limits exclude every advertised native sentinel. Raw
  // native extrema are used only when the chosen policy calls them finite.
  const std::array<Raw, 4> values = {
    {lower.raw_value(), Raw(0), Raw(1), upper.raw_value()}};
  for (const Raw raw : values) {
    const mpz_class mathematical_value(std::to_string(raw));
    const int mathematical_sign = mpz_sgn(mathematical_value.get_mpz_t());
    const Result expected = !sign                   ? V_LGE
                            : mathematical_sign < 0 ? V_LT
                            : mathematical_sign > 0 ? V_GT
                                                    : V_EQ;
    const Number original(raw, ROUND_NOT_NEEDED);
    const Number snapshot(original);
    if (is_not_a_number(original) || infinity_sign(original) != 0 ||
        original.classify(nan, infinity, sign) != expected ||
        snapshot.classify(nan, infinity, sign) != expected ||
        original.raw_value() != raw || snapshot.raw_value() != raw) {
      return false;
    }
    Number changed(snapshot);
    const Raw replacement = raw == Raw(0) ? Raw(1) : Raw(0);
    const Result changed_expected = !sign                   ? V_LGE
                                    : replacement == Raw(0) ? V_EQ
                                                            : V_GT;
    if (assign_r(changed, replacement, ROUND_NOT_NEEDED) != V_EQ ||
        changed.classify(nan, infinity, sign) != changed_expected ||
        changed.raw_value() != replacement || original.raw_value() != raw ||
        snapshot.classify(nan, infinity, sign) != expected) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check selective finite native classification under each policy.
  \tparam Raw Scalar or control type selected for this verification family.
  \param nan Whether NaN is expected or its classification is requested.
  \param infinity Independent infinity classification or sign.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
template <typename Raw>
bool
finite_classification_cell_for_type(bool nan, bool infinity, bool sign) {
  return finite_classification_cell_for_policy<
           Raw, Checked_Number_Transparent_Policy<Raw>>(nan, infinity,
                                                        sign) &&
         finite_classification_cell_for_policy<
           Raw, Limits_Capability_Policy<false, false>>(nan, infinity,
                                                        sign) &&
         finite_classification_cell_for_policy<
           Raw, Limits_Capability_Policy<false, true>>(nan, infinity, sign) &&
         finite_classification_cell_for_policy<
           Raw, Limits_Capability_Policy<true, false>>(nan, infinity, sign) &&
         finite_classification_cell_for_policy<
           Raw, Limits_Capability_Policy<true, true>>(nan, infinity, sign);
}

/*!
  \brief Check selective finite native classification under each policy.
  \param nan Whether NaN is expected or its classification is requested.
  \param infinity Independent infinity classification or sign.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
finite_native_classification_cell(bool nan, bool infinity, bool sign) {
  return finite_classification_cell_for_type<char>(nan, infinity, sign) &&
         finite_classification_cell_for_type<signed char>(nan, infinity,
                                                          sign) &&
         finite_classification_cell_for_type<unsigned char>(nan, infinity,
                                                            sign) &&
         finite_classification_cell_for_type<short>(nan, infinity, sign) &&
         finite_classification_cell_for_type<unsigned short>(nan, infinity,
                                                             sign) &&
         finite_classification_cell_for_type<int>(nan, infinity, sign) &&
         finite_classification_cell_for_type<unsigned int>(nan, infinity,
                                                           sign) &&
         finite_classification_cell_for_type<long>(nan, infinity, sign) &&
         finite_classification_cell_for_type<unsigned long>(nan, infinity,
                                                            sign) &&
         finite_classification_cell_for_type<long long>(nan, infinity,
                                                        sign) &&
         finite_classification_cell_for_type<unsigned long long>(
           nan, infinity, sign);
}

/*!
  \brief Check selective finite native classification under each policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_finite_classification_without_requested_information() {
  return finite_native_classification_cell(false, false, false);
}

/*!
  \brief Check selective finite native classification under each policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_finite_classification_nan_information_only() {
  return finite_native_classification_cell(true, false, false);
}

/*!
  \brief Check selective finite native classification under each policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_finite_classification_infinity_information_only() {
  return finite_native_classification_cell(false, true, false);
}

/*!
  \brief Check selective finite native classification under each policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_finite_classification_nan_and_infinity_information() {
  return finite_native_classification_cell(true, true, false);
}

/*!
  \brief Check selective finite native classification under each policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_finite_classification_sign_information_only() {
  return finite_native_classification_cell(false, false, true);
}

/*!
  \brief Check selective finite native classification under each policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_finite_classification_nan_and_sign_information() {
  return finite_native_classification_cell(true, false, true);
}

/*!
  \brief Check selective finite native classification under each policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_finite_classification_infinity_and_sign_information() {
  return finite_native_classification_cell(false, true, true);
}

/*!
  \brief Check selective finite native classification under each policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_finite_classification_all_requested_information() {
  return finite_native_classification_cell(true, true, true);
}

/*!
  \brief Checked's construction primitives start the lifetime in
    allocator-owned storage. No live GMP object is overwritten: mark_live
    follows the returned construction call, and the slot then performs
    exactly one destruction.
  \tparam Raw Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-001636
  @verifies PPL-SPEC-001710
*/
template <typename Raw>
class Constructed_GMP_Slot {
  std::allocator<Raw> allocator;
  Raw* pointer;
  bool live;

public:
  /*!
    \brief Own and inspect one placement-constructed GMP scalar.
    @verifies PPL-SPEC-001636
    @verifies PPL-SPEC-001710
  */
  Constructed_GMP_Slot() : pointer(allocator.allocate(1)), live(false) {
  }

  /*!
    \brief Own and inspect one placement-constructed GMP scalar.
    @verifies PPL-SPEC-001636
    @verifies PPL-SPEC-001710
  */
  Constructed_GMP_Slot(const Constructed_GMP_Slot&) = delete;
  /*!
    \brief Own and inspect one placement-constructed GMP scalar.
    \return Reference to this assigned control object.
    @verifies PPL-SPEC-001636
    @verifies PPL-SPEC-001710
  */
  Constructed_GMP_Slot&
  operator=(const Constructed_GMP_Slot&) = delete;

  /*!
    \brief Own and inspect one placement-constructed GMP scalar.
    @verifies PPL-SPEC-001636
    @verifies PPL-SPEC-001710
  */
  ~Constructed_GMP_Slot() {
    if (live) {
      std::allocator_traits<std::allocator<Raw>>::destroy(allocator, pointer);
    }
    allocator.deallocate(pointer, 1);
  }

  /*!
    \brief Before construction this reference is only passed to the placement
      primitive; neither the slot nor its caller reads a nonexistent object.
    \return Borrowed storage for the one controlled placement construction.
    @verifies PPL-SPEC-001636
    @verifies PPL-SPEC-001710
  */
  Raw&
  storage() {
    return *pointer;
  }

  /*!
    \brief Own and inspect one placement-constructed GMP scalar.
    @verifies PPL-SPEC-001636
    @verifies PPL-SPEC-001710
  */
  void
  mark_live() {
    live = true;
  }
};

/*!
  \brief Own and inspect one placement-constructed GMP scalar.
  \tparam Raw Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \param status Observed numerical result/status code.
  \param kind Selected finite or special value class.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001636
  @verifies PPL-SPEC-001710
*/
template <typename Raw>
bool
constructed_special_matches(const Raw& value, Result status, int kind) {
  const Result expected = kind == 2  ? V_NAN
                          : kind < 0 ? V_EQ_MINUS_INFINITY
                                     : V_EQ_PLUS_INFINITY;
  return result_class(status) == result_class(expected) &&
         Checked::classify<Extended_Number_Policy>(value, true, true, true) ==
           expected;
}

/*!
  \brief Check special native floating sources in fresh rational storage.
  \tparam Native Scalar or control type selected for this verification
    family.
  \param kind Selected finite or special value class.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
*/
template <typename Native>
bool
native_rational_construction_cell(int kind) {
  const Native source = kind == 2  ? std::numeric_limits<Native>::quiet_NaN()
                        : kind < 0 ? -std::numeric_limits<Native>::infinity()
                                   : std::numeric_limits<Native>::infinity();
  Constructed_GMP_Slot<mpq_class> slot;
  const Result status =
    Checked::construct_ext<Extended_Number_Policy,
                           Checked_Number_Transparent_Policy<Native>>(
      slot.storage(), source, ROUND_IGNORE);
  slot.mark_live();
  if (!constructed_special_matches(slot.storage(), status, kind)) {
    return false;
  }
  // The same live object accepts a finite assignment before destruction.
  return Checked::assign<Extended_Number_Policy,
                         Checked_Number_Transparent_Policy<int>>(
           slot.storage(), 17, ROUND_IGNORE) == V_EQ &&
         slot.storage() == 17;
}

/*!
  \brief Check special native floating sources in fresh rational storage.
  \param scenario Selected independent boundary or diagnostic case.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
*/
bool
native_rational_construction(unsigned scenario) {
#if !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE)
  PPL_USED(scenario);
#endif // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE)
  [[maybe_unused]] const int kind = scenario == 0   ? 2
                                    : scenario == 1 ? -1
                                                    : 1;
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_rational_construction_cell<float>(kind) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_rational_construction_cell<double>(kind) && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

/*!
  \brief Check special native floating sources in fresh rational storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
*/
bool
native_nan_placement_construction_of_rationals() {
  return native_rational_construction(0);
}

/*!
  \brief Check special native floating sources in fresh rational storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
*/
bool
native_negative_infinity_placement_construction_of_rationals() {
  return native_rational_construction(1);
}

/*!
  \brief Check special native floating sources in fresh rational storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
*/
bool
native_positive_infinity_placement_construction_of_rationals() {
  return native_rational_construction(2);
}

/*!
  \brief Check exact native dyadic values in fresh rational storage.
  \tparam Native Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
  @verifies PPL-SPEC-001636
*/
template <typename Native>
bool
native_dyadic_rational_construction_cells() {
  for (int twice : {-3, 0, 3}) {
    const Native source = Native(twice) / Native(2);
    Constructed_GMP_Slot<mpq_class> slot;
    const Result status =
      Checked::construct_ext<Extended_Number_Policy,
                             Checked_Number_Transparent_Policy<Native>>(
        slot.storage(), source, ROUND_IGNORE);
    slot.mark_live();
    mpq_class expected(twice, 2);
    expected.canonicalize();
    if (status != V_EQ || slot.storage() != expected) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check exact native dyadic values in fresh rational storage.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
  @verifies PPL-SPEC-001636
*/
bool
native_dyadic_placement_construction_of_rationals() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_dyadic_rational_construction_cells<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_dyadic_rational_construction_cells<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

/*!
  \brief Check checked-source special placement and independent ownership.
  \tparam To Scalar or control type selected for this verification family.
  \tparam From Scalar or control type selected for this verification family.
  \param kind Selected finite or special value class.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-001197
*/
template <typename To, typename From>
bool
checked_special_construction_cell(int kind) {
  Constructed_GMP_Slot<To> slot;
  Result status;
  {
    using Source = Checked_Number<From, Factory_Extended_Policy>;
    Source source;
    if (kind == 2) {
      source = std::numeric_limits<Source>::quiet_NaN();
    } else if (kind < 0) {
      assign_r(source, MINUS_INFINITY, ROUND_IGNORE);
    } else {
      assign_r(source, PLUS_INFINITY, ROUND_IGNORE);
    }
    const Result source_class = source.classify(true, true, true);
    status =
      Checked::construct_ext<Extended_Number_Policy, Factory_Extended_Policy>(
        slot.storage(), source.raw_value(), ROUND_IGNORE);
    slot.mark_live();
    if (!constructed_special_matches(slot.storage(), status, kind) ||
        source.classify(true, true, true) != source_class) {
      return false;
    }
    // Destroy and overwrite the donor without changing its constructed copy.
    if (assign_r(source, 23, ROUND_NOT_NEEDED) != V_EQ ||
        source.raw_value() != 23) {
      return false;
    }
  }
  if (!constructed_special_matches(slot.storage(), status, kind)) {
    return false;
  }
  return Checked::assign<Extended_Number_Policy,
                         Checked_Number_Transparent_Policy<int>>(
           slot.storage(), -19, ROUND_IGNORE) == V_EQ &&
         slot.storage() == -19;
}

/*!
  \brief Check checked-source special placement and independent ownership.
  \param scenario Selected independent boundary or diagnostic case.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-001197
*/
bool
checked_special_construction(unsigned scenario) {
  const int kind = scenario == 0 ? 2 : scenario == 1 ? -1 : 1;
  return checked_special_construction_cell<mpz_class, mpz_class>(kind) &&
         checked_special_construction_cell<mpq_class, mpz_class>(kind) &&
         checked_special_construction_cell<mpz_class, mpq_class>(kind) &&
         checked_special_construction_cell<mpq_class, mpq_class>(kind);
}

/*!
  \brief Check checked-source special placement and independent ownership.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-001197
*/
bool
checked_nan_placement_construction_has_independent_ownership() {
  return checked_special_construction(0);
}

/*!
  \brief Check checked-source special placement and independent ownership.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-001197
*/
bool
checked_negative_infinity_placement_construction_has_independent_ownership() {
  return checked_special_construction(1);
}

/*!
  \brief Check checked-source special placement and independent ownership.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-001197
*/
bool
checked_positive_infinity_placement_construction_has_independent_ownership() {
  return checked_special_construction(2);
}

/*!
  \brief Check finite placement copies outlive their source values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001636
*/
bool
finite_gmp_placement_construction_outlives_changed_donors() {
  mpz_class numerator = 1;
  numerator <<= 2048;
  numerator += 37;
  mpq_class expected(numerator, 19);
  expected.canonicalize();
  Constructed_GMP_Slot<mpz_class> integer;
  Constructed_GMP_Slot<mpq_class> rational;
  {
    mpz_class integer_source(numerator);
    mpq_class rational_source(expected);
    const Result zi =
      Checked::construct_ext<Extended_Number_Policy,
                             Checked_Number_Transparent_Policy<mpz_class>>(
        integer.storage(), integer_source, ROUND_IGNORE);
    integer.mark_live();
    const Result qr =
      Checked::construct_ext<Extended_Number_Policy,
                             Checked_Number_Transparent_Policy<mpq_class>>(
        rational.storage(), rational_source, ROUND_IGNORE);
    rational.mark_live();
    if (zi != V_EQ || qr != V_EQ || integer.storage() != numerator ||
        rational.storage() != expected) {
      return false;
    }
    integer_source = -7;
    rational_source = mpq_class(5, 11);
  }
  return integer.storage() == numerator && rational.storage() == expected;
}

/*!
  \brief The exactness precondition is established by the independent product
    n=q*d. There is no division, parser, or bounded native arithmetic in this
    oracle.
  \param alias Selected output/source alias case.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000053
*/
bool
exact_gmp_division_cells(const unsigned alias) {
  struct Case {
    const char* quotient;
    const char* divisor;
  };

  const std::array<Case, 5> cases = {
    {{"0", "37"},
     {"1", "1"},
     {"340282366920938463463374607431768211507", "37"},
     {"17", "680564733841876926926749214863536422931"},
     {"18446744073709551616", "18446744073709551617"}}};
  using Policy = Checked_Number_Transparent_Policy<mpz_class>;
  for (const Case& cell : cases) {
    const mpz_class magnitude_q(cell.quotient), magnitude_d(cell.divisor);
    for (const int sign_q : {-1, 1}) {
      for (const int sign_d : {-1, 1}) {
        const mpz_class expected = sign_q * magnitude_q;
        const mpz_class denominator = sign_d * magnitude_d;
        const mpz_class numerator = expected * denominator;
        for (const bool direct : {false, true}) {
          mpz_class n(numerator), d(denominator), separate(23);
          mpz_class& output = alias == 1 ? n : alias == 2 ? d : separate;
          // The exposed primitive receives the caller's genuine exact mode.
          // The ordinary wrapper additionally checks that promise in debug.
          const Result result =
            direct ? Checked::div<Policy, Policy, Policy>(output, n, d,
                                                          ROUND_NOT_NEEDED)
                   : div_assign_r(output, n, d, ROUND_NOT_NEEDED);
          if (!result_representable(result) ||
              result_class(result) != VC_NORMAL ||
              (result_relation(result) & VR_EQ) == 0 || output != expected ||
              (alias != 1 && n != numerator) ||
              (alias != 2 && d != denominator)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check exact coefficient division with separate and aliased outputs.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000053
*/
bool
exact_multilimb_gmp_division_preserves_distinct_operands() {
  return exact_gmp_division_cells(0);
}

/*!
  \brief Check exact coefficient division with separate and aliased outputs.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000053
*/
bool
exact_multilimb_gmp_division_can_replace_its_numerator() {
  return exact_gmp_division_cells(1);
}

/*!
  \brief Check exact coefficient division with separate and aliased outputs.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000053
*/
bool
exact_multilimb_gmp_division_can_replace_its_divisor() {
  return exact_gmp_division_cells(2);
}

/*!
  \brief Check rational canonical-form predicates against literal components.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000098
*/
bool
canonical_rational_inspection_rejects_negative_denominators() {
  for (const int numerator : {-7, 0, 7}) {
    for (const int denominator : {-1, -3, -14}) {
      // GMP exposes the numerator and denominator as mutable components.
      // Inspect canonical form before doing arithmetic with the raw fraction.
      mpq_class raw;
      raw.get_num() = numerator;
      raw.get_den() = denominator;
      if (is_canonical(raw) || raw.get_num() != numerator ||
          raw.get_den() != denominator) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check rational canonical-form predicates against literal components.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000098
*/
bool
canonical_rational_inspection_rejects_unreduced_positive_denominators() {
  struct Case {
    int numerator;
    int denominator;
  };

  const std::array<Case, 4> cases = {{{6, 14}, {-6, 14}, {21, 7}, {-21, 7}}};
  for (const Case& cell : cases) {
    mpq_class raw;
    raw.get_num() = cell.numerator;
    raw.get_den() = cell.denominator;
    if (is_canonical(raw) || raw.get_num() != cell.numerator ||
        raw.get_den() != cell.denominator) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check rational canonical-form predicates against literal components.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000098
*/
bool
canonical_rational_inspection_accepts_literal_coprime_fractions() {
  struct Case {
    int numerator;
    int denominator;
  };

  const std::array<Case, 7> cases = {
    {{0, 1}, {1, 1}, {-1, 1}, {3, 7}, {-3, 7}, {19, 5}, {-19, 5}}};
  for (const Case& cell : cases) {
    mpq_class raw;
    raw.get_num() = cell.numerator;
    raw.get_den() = cell.denominator;
    if (!is_canonical(raw) || raw.get_num() != cell.numerator ||
        raw.get_den() != cell.denominator) {
      return false;
    }
  }
  return true;
}

/*!
  \brief For q>0, gcd(0,q)=q, so zero is reduced exactly when q==1.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000098
*/
bool
canonical_zero_requires_unit_positive_denominator() {
  mpz_class large_denominator = 1;
  large_denominator <<= 256;
  const std::array<mpz_class, 5> denominators = {
    {1, 3, 17, 65537, large_denominator}};
  for (const mpz_class& denominator : denominators) {
    mpq_class raw;
    raw.get_num() = 0;
    raw.get_den() = denominator;
    if (is_canonical(raw) != (denominator == 1) || raw.get_num() != 0 ||
        raw.get_den() != denominator) {
      return false;
    }
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
/*!
  \brief Preserve the floating environment for exact placement-conversion
    controls.
  @verifies PPL-SPEC-001196
  @verifies PPL-SPEC-000092
*/
class Placement_Environment {
  std::fenv_t saved;
  bool held;

public:
  /*!
    \brief Preserve the floating environment for exact placement-conversion
      controls.
    @verifies PPL-SPEC-001196
    @verifies PPL-SPEC-000092
  */
  Placement_Environment() : held(std::feholdexcept(&saved) == 0) {
  }

  /*!
    \brief Preserve the floating environment for exact placement-conversion
      controls.
    @verifies PPL-SPEC-001196
    @verifies PPL-SPEC-000092
  */
  ~Placement_Environment() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /*!
    \brief Preserve the floating environment for exact placement-conversion
      controls.
    \return Whether the required floating environment was established.
    @verifies PPL-SPEC-001196
    @verifies PPL-SPEC-000092
  */
  bool
  valid() const {
    return held;
  }
};

/*!
  \brief Exact dyadics, formed independently of every native-to-GMP
    conversion.
  \param exponent Exponent of the exact power of two.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-001196
  @verifies PPL-SPEC-000092
*/
mpq_class
placement_dyadic(int exponent) {
  mpz_class power = 1;
  const unsigned magnitude =
    static_cast<unsigned>(exponent < 0 ? -exponent : exponent);
  power <<= magnitude;
  return exponent < 0 ? mpq_class(1, power) : mpq_class(power);
}

/*!
  \brief Check special native values in placement-constructed GMP integers.
  \tparam Native Scalar or control type selected for this verification
    family.
  \param kind Selected finite or special value class.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
*/
template <typename Native>
bool
native_integer_special_placement(int kind) {
  Placement_Environment environment;
  if (!environment.valid()) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return false;
    }
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                                   ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION}) {
      Native source = kind == 2  ? std::numeric_limits<Native>::quiet_NaN()
                      : kind < 0 ? -std::numeric_limits<Native>::infinity()
                                 : std::numeric_limits<Native>::infinity();
      Constructed_GMP_Slot<mpz_class> slot;
      const Result status =
        Checked::construct_ext<Extended_Number_Policy,
                               Checked_Number_Transparent_Policy<Native>>(
          slot.storage(), source, direction);
      slot.mark_live();
      if (!constructed_special_matches(slot.storage(), status, kind) ||
          std::fegetround() != mode) {
        return false;
      }
      source = Native(17);
      if (!constructed_special_matches(slot.storage(), status, kind) ||
          Checked::assign<Extended_Number_Policy,
                          Checked_Number_Transparent_Policy<int>>(
            slot.storage(), -19, ROUND_NOT_NEEDED) != V_EQ ||
          slot.storage() != -19 || source != Native(17)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check native-to-GMP integer placement and delegated truncation.
  \tparam Native Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001196
  @verifies PPL-SPEC-000265
*/
template <typename Native>
bool
native_exact_integer_placement_cells() {
  Placement_Environment environment;
  if (!environment.valid()) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return false;
    }
    for (int value : {-17, -6, -1, 0, 1, 6, 17}) {
      volatile int staged = value;
      const Native source = static_cast<Native>(staged);
      for (Rounding_Dir direction :
           {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
            ROUND_DOWN | ROUND_STRICT_RELATION,
            ROUND_UP | ROUND_STRICT_RELATION}) {
        Constructed_GMP_Slot<mpz_class> slot;
        const Result status =
          Checked::construct_ext<Extended_Number_Policy,
                                 Checked_Number_Transparent_Policy<Native>>(
            slot.storage(), source, direction);
        slot.mark_live();
        const Result expected_status =
          round_not_requested(direction) ? V_LGE : V_EQ;
        if (slot.storage() != value || status != expected_status ||
            std::fegetround() != mode || source != Native(value)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check native-to-GMP integer placement and delegated truncation.
  \tparam Native Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001196
  @verifies PPL-SPEC-000265
*/
template <typename Native>
bool
native_delegated_integer_placement_cells() {
  Placement_Environment environment;
  if (!environment.valid()) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return false;
    }
    for (int numerator : {-7, -5, -1, 1, 5, 7}) {
      volatile int staged = numerator;
      const Native source = Native(staged) / Native(4);
      Constructed_GMP_Slot<mpz_class> slot;
      const Result status =
        Checked::construct_ext<Extended_Number_Policy,
                               Checked_Number_Transparent_Policy<Native>>(
          slot.storage(), source, ROUND_IGNORE);
      slot.mark_live();
      // ROUND_IGNORE delegates to GMP's truncating native constructor.
      const int expected = numerator / 4;
      if (slot.storage() != expected || status != V_LGE ||
          std::fegetround() != mode ||
          source != Native(numerator) / Native(4)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check directed fractional placement against exact integer bounds.
  \tparam Native Scalar or control type selected for this verification
    family.
  \param upward Select the upward rather than downward reference bound.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001196
  @verifies PPL-SPEC-000264
*/
template <typename Native>
bool
native_fractional_integer_placement_cells(bool upward) {
  struct Case {
    int numerator, floor, ceiling;
  };

  // Literal integer-lattice oracles: the native inputs are exact quarters.
  const Case cases[] = {{5, 1, 2}, {7, 1, 2}, {-5, -2, -1}, {-7, -2, -1}};
  Placement_Environment environment;
  if (!environment.valid()) {
    return false;
  }
  bool ok = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return false;
    }
    for (const Case& k : cases) {
      volatile int staged = k.numerator;
      Native source = Native(staged) / Native(4);
      const int expected = upward ? k.ceiling : k.floor;
      const Rounding_Dir direction =
        (upward ? ROUND_UP : ROUND_DOWN) | ROUND_STRICT_RELATION;
      Constructed_GMP_Slot<mpz_class> slot;
      const Result status =
        Checked::construct_ext<Extended_Number_Policy,
                               Checked_Number_Transparent_Policy<Native>>(
          slot.storage(), source, direction);
      slot.mark_live();
      // Result relations compare the exact input with the constructed value.
      if (slot.storage() != expected || status != (upward ? V_LT : V_GT) ||
          std::fegetround() != mode ||
          source != Native(k.numerator) / Native(4)) {
        nout << "native digits=" << std::numeric_limits<Native>::digits
             << " numerator=" << k.numerator << " mode=" << mode
             << " upward=" << upward << " expected=" << expected
             << " actual=" << slot.storage()
             << " status=" << static_cast<unsigned>(status) << std::endl;
        ok = false;
      }
      source = Native(17);
      if (slot.storage() != expected || source != Native(17)) {
        ok = false;
      }
    }
  }
  return ok;
}

/*!
  \brief Check signed-zero placement and unchanged floating direction.
  \tparam Native Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001196
*/
template <typename Native>
bool
native_signed_zero_integer_placement_cells() {
  Placement_Environment environment;
  if (!environment.valid()) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return false;
    }
    for (bool negative : {false, true}) {
      volatile int staged = 0;
      const Native zero = Native(staged);
      const Native source = negative ? -zero : zero;
      if (std::signbit(source) != negative) {
        return false;
      }
      for (Rounding_Dir direction :
           {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
            ROUND_DOWN | ROUND_STRICT_RELATION,
            ROUND_UP | ROUND_STRICT_RELATION}) {
        Constructed_GMP_Slot<mpz_class> slot;
        const Result status =
          Checked::construct_ext<Extended_Number_Policy,
                                 Checked_Number_Transparent_Policy<Native>>(
            slot.storage(), source, direction);
        slot.mark_live();
        const Result expected_status =
          round_not_requested(direction) ? V_LGE : V_EQ;
        if (slot.storage() != 0 || status != expected_status ||
            std::signbit(source) != negative || std::fegetround() != mode) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \tparam Native Scalar or control type selected for this verification
    family.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
template <typename Native>
bool
native_rational_boundary_placement_cells(unsigned family) {
  if (std::numeric_limits<Native>::radix != 2) {
    return true;
  }
  Placement_Environment environment;
  if (!environment.valid()) {
    return false;
  }
  const int precision = std::numeric_limits<Native>::digits;
  const int minimum_exponent = std::numeric_limits<Native>::min_exponent;
  const int maximum_exponent = std::numeric_limits<Native>::max_exponent;
  const unsigned cells = family == 1 ? 3U : 2U;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return false;
    }
    for (unsigned cell = 0; cell != cells; ++cell) {
      volatile Native staged = Native(0);
      mpq_class magnitude;
      if (family == 0) {
        const mpq_class quantum = placement_dyadic(1 - precision);
        if (cell == 0) {
          staged = std::nextafter(Native(1), Native(2));
          magnitude = 1 + quantum;
        } else {
          staged = std::nextafter(Native(2), Native(1));
          magnitude = 2 - quantum;
        }
      } else if (family == 1) {
        const mpq_class least_normal = placement_dyadic(minimum_exponent - 1);
        const mpq_class quantum =
          placement_dyadic(minimum_exponent - precision);
        if (cell == 0) {
          staged = std::numeric_limits<Native>::min();
          magnitude = least_normal;
        } else if (cell == 1) {
          staged = std::numeric_limits<Native>::denorm_min();
          magnitude =
            std::numeric_limits<Native>::has_denorm == std::denorm_present
              ? quantum
              : mpq_class(0);
        } else {
          staged =
            std::nextafter(std::numeric_limits<Native>::min(), Native(0));
          magnitude =
            std::numeric_limits<Native>::has_denorm == std::denorm_present
              ? mpq_class(least_normal - quantum)
              : mpq_class(0);
        }
      } else {
        const mpq_class quantum =
          placement_dyadic(maximum_exponent - precision);
        const mpq_class greatest =
          placement_dyadic(maximum_exponent) - quantum;
        if (cell == 0) {
          staged = std::numeric_limits<Native>::max();
          magnitude = greatest;
        } else {
          staged =
            std::nextafter(std::numeric_limits<Native>::max(), Native(0));
          magnitude = greatest - quantum;
        }
      }
      for (bool negative : {false, true}) {
        Native source = negative ? -Native(staged) : Native(staged);
        const mpq_class expected = negative ? -magnitude : magnitude;
        for (Rounding_Dir direction :
             {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
              ROUND_DOWN | ROUND_STRICT_RELATION,
              ROUND_UP | ROUND_STRICT_RELATION}) {
          Constructed_GMP_Slot<mpq_class> slot;
          const Result status =
            Checked::construct_ext<Extended_Number_Policy,
                                   Checked_Number_Transparent_Policy<Native>>(
              slot.storage(), source, direction);
          slot.mark_live();
          if (status != V_EQ || slot.storage() != expected ||
              std::fegetround() != mode) {
            return false;
          }
          // The GMP result owns its digits; replacing the primitive donor
          // cannot change the exact rational before its single destruction.
          source = Native(17);
          if (slot.storage() != expected) {
            return false;
          }
          source = negative ? -Native(staged) : Native(staged);
        }
      }
    }
  }
  return true;
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \param family Operation or scalar family selected by the driver.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
native_gmp_placement_family(unsigned family) {
#if !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE)
  PPL_USED(family);
#endif // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE)
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
  const auto check = [family](auto sample) {
    using Native = decltype(sample);
    switch (family) {
    case 0:
      return native_integer_special_placement<Native>(2);
    case 1:
      return native_integer_special_placement<Native>(-1);
    case 2:
      return native_integer_special_placement<Native>(1);
    case 3:
      return native_exact_integer_placement_cells<Native>();
    case 4:
      return native_delegated_integer_placement_cells<Native>();
    case 8:
      return native_fractional_integer_placement_cells<Native>(false);
    case 9:
      return native_fractional_integer_placement_cells<Native>(true);
    case 10:
      return native_signed_zero_integer_placement_cells<Native>();
    default:
      return native_rational_boundary_placement_cells<Native>(family - 5);
    }
  };
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = check(float()) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = check(double()) && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
native_nan_placement_construction_of_integers() {
  return native_gmp_placement_family(0);
}

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
native_negative_infinity_placement_construction_of_integers() {
  return native_gmp_placement_family(1);
}

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
native_positive_infinity_placement_construction_of_integers() {
  return native_gmp_placement_family(2);
}

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
exact_native_integer_placement_preserves_all_ambient_rounding_modes() {
  return native_gmp_placement_family(3);
}

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
delegated_native_integer_placement_has_the_lower_level_truncation() {
  return native_gmp_placement_family(4);
}

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
downward_fractional_integer_placement_matches_literal_floors() {
  return native_gmp_placement_family(8);
}

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
upward_fractional_integer_placement_matches_literal_ceilings() {
  return native_gmp_placement_family(9);
}

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
signed_zero_integer_placement_preserves_exactness_and_rounding_mode() {
  return native_gmp_placement_family(10);
}

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
native_significand_boundaries_construct_exact_owned_rationals() {
  return native_gmp_placement_family(5);
}

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
native_small_boundaries_construct_exact_owned_rationals() {
  return native_gmp_placement_family(6);
}

/*!
  \brief Check exact rational placement at native binary-format boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000092
*/
bool
native_largest_boundaries_construct_exact_owned_rationals() {
  return native_gmp_placement_family(7);
}

/*!
  \brief Exceptional values are constructed through the supported factories.
    The request mask is deliberately varied independently of the stored
    value.
  \tparam Raw Scalar or control type selected for this verification family.
  \param nan Whether NaN is expected or its classification is requested.
  \param infinity Independent infinity classification or sign.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
template <typename Raw>
bool
special_classification_request_mask(bool nan, bool infinity, bool sign) {
  using Number = Checked_Number<Raw, Factory_Extended_Policy>;
  for (int kind : {-1, 1, 2}) {
    const Number value = kind == 2  ? std::numeric_limits<Number>::quiet_NaN()
                         : kind < 0 ? minus_infinity<Number>()
                                    : plus_infinity<Number>();
    const Number snapshot(value);
    const Result complete = kind == 2  ? V_NAN
                            : kind < 0 ? V_EQ_MINUS_INFINITY
                                       : V_EQ_PLUS_INFINITY;
    for (const Number* observed : {&value, &snapshot}) {
      const Result partial = observed->classify(nan, infinity, sign);
      const Result_Class category = result_class(partial);
      if (kind == 2) {
        if ((nan || sign) && category != VC_NAN) {
          return false;
        }
        if (!nan && !sign && infinity &&
            (category == VC_MINUS_INFINITY || category == VC_PLUS_INFINITY)) {
          return false;
        }
      } else {
        if (nan && category == VC_NAN) {
          return false;
        }
        if (infinity && category != result_class(complete)) {
          return false;
        }
        if (!infinity && sign &&
            result_relation(partial) != (kind < 0 ? VR_LT : VR_GT)) {
          return false;
        }
      }
    }
    if (value.classify() != complete || snapshot.classify() != complete) {
      return false;
    }
    Number replaced(snapshot);
    if (assign_r(replaced, Raw(0), ROUND_NOT_NEEDED) != V_EQ ||
        replaced.classify(true, true, true) != V_EQ ||
        value.classify() != complete || snapshot.classify() != complete) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check selective native special classification and policy
    interpretation.
  \param nan Whether NaN is expected or its classification is requested.
  \param infinity Independent infinity classification or sign.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
special_native_request_mask(bool nan, bool infinity, bool sign) {
  return special_classification_request_mask<char>(nan, infinity, sign) &&
         special_classification_request_mask<signed char>(nan, infinity,
                                                          sign) &&
         special_classification_request_mask<unsigned char>(nan, infinity,
                                                            sign) &&
         special_classification_request_mask<short>(nan, infinity, sign) &&
         special_classification_request_mask<unsigned short>(nan, infinity,
                                                             sign) &&
         special_classification_request_mask<int>(nan, infinity, sign) &&
         special_classification_request_mask<unsigned int>(nan, infinity,
                                                           sign) &&
         special_classification_request_mask<long>(nan, infinity, sign) &&
         special_classification_request_mask<unsigned long>(nan, infinity,
                                                            sign) &&
         special_classification_request_mask<long long>(nan, infinity,
                                                        sign) &&
         special_classification_request_mask<unsigned long long>(
           nan, infinity, sign);
}

/*!
  \brief Check selective native special classification and policy
    interpretation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_special_classification_without_requested_information() {
  return special_native_request_mask(false, false, false);
}

/*!
  \brief Check selective native special classification and policy
    interpretation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_special_classification_nan_information_only() {
  return special_native_request_mask(true, false, false);
}

/*!
  \brief Check selective native special classification and policy
    interpretation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_special_classification_infinity_information_only() {
  return special_native_request_mask(false, true, false);
}

/*!
  \brief Check selective native special classification and policy
    interpretation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_special_classification_nan_and_infinity_information() {
  return special_native_request_mask(true, true, false);
}

/*!
  \brief Check selective native special classification and policy
    interpretation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_special_classification_sign_information_only() {
  return special_native_request_mask(false, false, true);
}

/*!
  \brief Check selective native special classification and policy
    interpretation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_special_classification_nan_and_sign_information() {
  return special_native_request_mask(true, false, true);
}

/*!
  \brief Check selective native special classification and policy
    interpretation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_special_classification_infinity_and_sign_information() {
  return special_native_request_mask(false, true, true);
}

/*!
  \brief Check selective native special classification and policy
    interpretation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000846
*/
bool
native_special_classification_all_requested_information() {
  return special_native_request_mask(true, true, true);
}

} // namespace

namespace {

/*!
  \brief Check selective finite GMP classification under each capability
    policy.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \param nan Whether NaN is expected or its classification is requested.
  \param inf Whether to request infinity classification.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
template <typename Raw, typename Policy>
bool
gmp_finite_request_mask(bool nan, bool inf, bool sign) {
  using Number = Checked_Number<Raw, Policy>;
  std::vector<Raw> values = {Raw(-19), Raw(-1), Raw(0), Raw(1), Raw(23)};
  if constexpr (std::is_same<Raw, mpq_class>::value) {
    values.push_back(Raw(-7, 3));
    values.push_back(Raw(-1, 2));
    values.push_back(Raw(1, 2));
    values.push_back(Raw(7, 3));
  }
  for (const Raw& literal : values) {
    Number actual;
    if (assign_r(actual, literal, ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    const Number saved(actual);
    const int mathematical_sign = literal < 0 ? -1 : literal > 0 ? 1 : 0;
    const Result expected = !sign                   ? V_LGE
                            : mathematical_sign < 0 ? V_LT
                            : mathematical_sign > 0 ? V_GT
                                                    : V_EQ;
    if (actual.classify(nan, inf, sign) != expected ||
        saved.classify(nan, inf, sign) != expected ||
        actual.raw_value() != literal || saved.raw_value() != literal) {
      return false;
    }
    // Mutating one owner must not change a saved finite GMP value.
    if (assign_r(actual, Raw(3), ROUND_NOT_NEEDED) != V_EQ ||
        actual.raw_value() != Raw(3) || saved.raw_value() != literal ||
        saved.classify(nan, inf, sign) != expected) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check selective finite GMP classification under each capability
    policy.
  \tparam Raw Scalar or control type selected for this verification family.
  \param nan Whether NaN is expected or its classification is requested.
  \param inf Whether to request infinity classification.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
template <typename Raw>
bool
gmp_finite_capability_masks(bool nan, bool inf, bool sign) {
  return gmp_finite_request_mask<Raw, Limits_Capability_Policy<false, false>>(
           nan, inf, sign) &&
         gmp_finite_request_mask<Raw, Limits_Capability_Policy<false, true>>(
           nan, inf, sign) &&
         gmp_finite_request_mask<Raw, Limits_Capability_Policy<true, false>>(
           nan, inf, sign) &&
         gmp_finite_request_mask<Raw, Factory_Extended_Policy>(nan, inf,
                                                               sign);
}

/*!
  \brief Check selective finite GMP classification under each capability
    policy.
  \param nan Whether NaN is expected or its classification is requested.
  \param inf Whether to request infinity classification.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_finite_masks(bool nan, bool inf, bool sign) {
  return gmp_finite_capability_masks<mpz_class>(nan, inf, sign) &&
         gmp_finite_capability_masks<mpq_class>(nan, inf, sign);
}

/*!
  \brief Check selective GMP special classification under each capability
    policy.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \param nan Whether NaN is expected or its classification is requested.
  \param inf Whether to request infinity classification.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
template <typename Raw, typename Policy>
bool
gmp_special_request_mask(bool nan, bool inf, bool sign) {
  using Number = Checked_Number<Raw, Policy>;
  // These advertised value factories return live supported special values.
  // No payload from a failed or unrepresentable assignment is inspected.
  std::vector<Number> values;
  std::vector<int> kinds;
  if constexpr (Policy::has_infinity) {
    values.push_back(minus_infinity<Number>());
    kinds.push_back(-1);
    values.push_back(plus_infinity<Number>());
    kinds.push_back(1);
  }
  if constexpr (Policy::has_nan) {
    values.push_back(std::numeric_limits<Number>::quiet_NaN());
    kinds.push_back(2);
  }
  for (std::size_t i = 0; i != values.size(); ++i) {
    Number actual(values.at(i));
    const Number saved(actual);
    const int kind = kinds.at(i);
    const Result full = kind == 2  ? V_NAN
                        : kind < 0 ? V_EQ_MINUS_INFINITY
                                   : V_EQ_PLUS_INFINITY;
    const Result expected = kind == 2  ? (nan || sign ? V_NAN : V_LGE)
                            : inf      ? full
                            : !sign    ? V_LGE
                            : kind < 0 ? V_LT
                                       : V_GT;
    if (actual.classify(nan, inf, sign) != expected ||
        saved.classify(nan, inf, sign) != expected ||
        actual.classify(true, true, true) != full) {
      return false;
    }
    if (assign_r(actual, Raw(7), ROUND_NOT_NEEDED) != V_EQ ||
        actual.raw_value() != Raw(7) ||
        saved.classify(nan, inf, sign) != expected ||
        saved.classify(true, true, true) != full ||
        values.at(i).classify(true, true, true) != full) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check selective GMP special classification under each capability
    policy.
  \tparam Raw Scalar or control type selected for this verification family.
  \param nan Whether NaN is expected or its classification is requested.
  \param inf Whether to request infinity classification.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
template <typename Raw>
bool
gmp_special_capability_masks(bool nan, bool inf, bool sign) {
  return gmp_special_request_mask<Raw, Limits_Capability_Policy<false, true>>(
           nan, inf, sign) &&
         gmp_special_request_mask<Raw, Limits_Capability_Policy<true, false>>(
           nan, inf, sign) &&
         gmp_special_request_mask<Raw, Factory_Extended_Policy>(nan, inf,
                                                                sign);
}

/*!
  \brief Check selective GMP special classification under each capability
    policy.
  \param nan Whether NaN is expected or its classification is requested.
  \param inf Whether to request infinity classification.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_special_masks(bool nan, bool inf, bool sign) {
  return gmp_special_capability_masks<mpz_class>(nan, inf, sign) &&
         gmp_special_capability_masks<mpq_class>(nan, inf, sign);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_finite_classification_without_requested_information() {
  return gmp_finite_masks(false, false, false);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_finite_classification_nan_information_only() {
  return gmp_finite_masks(true, false, false);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_finite_classification_infinity_information_only() {
  return gmp_finite_masks(false, true, false);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_finite_classification_nan_and_infinity_information() {
  return gmp_finite_masks(true, true, false);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_finite_classification_sign_information_only() {
  return gmp_finite_masks(false, false, true);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_finite_classification_nan_and_sign_information() {
  return gmp_finite_masks(true, false, true);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_finite_classification_infinity_and_sign_information() {
  return gmp_finite_masks(false, true, true);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_finite_classification_all_requested_information() {
  return gmp_finite_masks(true, true, true);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_special_classification_without_requested_information() {
  return gmp_special_masks(false, false, false);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_special_classification_nan_information_only() {
  return gmp_special_masks(true, false, false);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_special_classification_infinity_information_only() {
  return gmp_special_masks(false, true, false);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_special_classification_nan_and_infinity_information() {
  return gmp_special_masks(true, true, false);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_special_classification_sign_information_only() {
  return gmp_special_masks(false, false, true);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_special_classification_nan_and_sign_information() {
  return gmp_special_masks(true, false, true);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_special_classification_infinity_and_sign_information() {
  return gmp_special_masks(false, true, true);
}

/*!
  \brief Check each requested GMP classification field independently.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000847
*/
bool
gmp_special_classification_all_requested_information() {
  return gmp_special_masks(true, true, true);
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
DO_TEST(gmp_integer_owned_memory_after_donor_release);
DO_TEST(gmp_rational_owned_memory_after_donor_release);
DO_TEST(checked_number_owned_memory_observers);
DO_TEST(gmp_integer_infinity_value_factories);
DO_TEST(gmp_rational_infinity_value_factories);
DO_TEST(signed_native_infinity_value_factories);
DO_TEST(unsigned_native_infinity_value_factories);
DO_TEST(gmp_integer_nan_factory_policy_rejection);
DO_TEST(gmp_rational_nan_factory_policy_rejection);
DO_TEST(signed_native_nan_factory_policy_rejection);
DO_TEST(unsigned_native_nan_factory_policy_rejection);
DO_TEST(gmp_integer_numeric_limits_specials);
DO_TEST(gmp_rational_numeric_limits_specials);
DO_TEST(signed_native_numeric_limits_specials);
DO_TEST(unsigned_native_numeric_limits_specials);
DO_TEST(signed_native_numeric_limits_finite_bounds);
DO_TEST(unsigned_native_numeric_limits_finite_bounds);
DO_TEST(gmp_integer_factory_ownership_histories);
DO_TEST(gmp_rational_factory_ownership_histories);
DO_TEST(native_finite_classification_without_requested_information);
DO_TEST(native_finite_classification_nan_information_only);
DO_TEST(native_finite_classification_infinity_information_only);
DO_TEST(native_finite_classification_nan_and_infinity_information);
DO_TEST(native_finite_classification_sign_information_only);
DO_TEST(native_finite_classification_nan_and_sign_information);
DO_TEST(native_finite_classification_infinity_and_sign_information);
DO_TEST(native_finite_classification_all_requested_information);
DO_TEST(native_nan_placement_construction_of_rationals);
DO_TEST(native_negative_infinity_placement_construction_of_rationals);
DO_TEST(native_positive_infinity_placement_construction_of_rationals);
DO_TEST(native_dyadic_placement_construction_of_rationals);
DO_TEST(checked_nan_placement_construction_has_independent_ownership);
DO_TEST(
  checked_negative_infinity_placement_construction_has_independent_ownership);
DO_TEST(
  checked_positive_infinity_placement_construction_has_independent_ownership);
DO_TEST(finite_gmp_placement_construction_outlives_changed_donors);
DO_TEST(exact_multilimb_gmp_division_preserves_distinct_operands);
DO_TEST(exact_multilimb_gmp_division_can_replace_its_numerator);
DO_TEST(exact_multilimb_gmp_division_can_replace_its_divisor);
DO_TEST(canonical_rational_inspection_rejects_negative_denominators);
DO_TEST(
  canonical_rational_inspection_rejects_unreduced_positive_denominators);
DO_TEST(canonical_rational_inspection_accepts_literal_coprime_fractions);
DO_TEST(canonical_zero_requires_unit_positive_denominator);
DO_TEST(native_nan_placement_construction_of_integers);
DO_TEST(native_negative_infinity_placement_construction_of_integers);
DO_TEST(native_positive_infinity_placement_construction_of_integers);
DO_TEST(exact_native_integer_placement_preserves_all_ambient_rounding_modes);
DO_TEST(delegated_native_integer_placement_has_the_lower_level_truncation);
DO_TEST(downward_fractional_integer_placement_matches_literal_floors);
DO_TEST(upward_fractional_integer_placement_matches_literal_ceilings);
DO_TEST(signed_zero_integer_placement_preserves_exactness_and_rounding_mode);
DO_TEST(native_significand_boundaries_construct_exact_owned_rationals);
DO_TEST(native_small_boundaries_construct_exact_owned_rationals);
DO_TEST(native_largest_boundaries_construct_exact_owned_rationals);
DO_TEST(native_special_classification_without_requested_information);
DO_TEST(native_special_classification_nan_information_only);
DO_TEST(native_special_classification_infinity_information_only);
DO_TEST(native_special_classification_nan_and_infinity_information);
DO_TEST(native_special_classification_sign_information_only);
DO_TEST(native_special_classification_nan_and_sign_information);
DO_TEST(native_special_classification_infinity_and_sign_information);
DO_TEST(native_special_classification_all_requested_information);
DO_TEST(gmp_finite_classification_without_requested_information);
DO_TEST(gmp_finite_classification_nan_information_only);
DO_TEST(gmp_finite_classification_infinity_information_only);
DO_TEST(gmp_finite_classification_nan_and_infinity_information);
DO_TEST(gmp_finite_classification_sign_information_only);
DO_TEST(gmp_finite_classification_nan_and_sign_information);
DO_TEST(gmp_finite_classification_infinity_and_sign_information);
DO_TEST(gmp_finite_classification_all_requested_information);
DO_TEST(gmp_special_classification_without_requested_information);
DO_TEST(gmp_special_classification_nan_information_only);
DO_TEST(gmp_special_classification_infinity_information_only);
DO_TEST(gmp_special_classification_nan_and_infinity_information);
DO_TEST(gmp_special_classification_sign_information_only);
DO_TEST(gmp_special_classification_nan_and_sign_information);
DO_TEST(gmp_special_classification_infinity_and_sign_information);
DO_TEST(gmp_special_classification_all_requested_information);
END_MAIN

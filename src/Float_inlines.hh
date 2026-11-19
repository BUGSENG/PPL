/* IEC 559 floating point format related functions.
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

#ifndef PPL_FLOAT_INLINES_HH
#define PPL_FLOAT_INLINES_HH 1

#include "assertions.hh"
#include "Variable_defs.hh"
#include "Linear_Form_defs.hh"
#include <limits>

#include <bit>
#include <cstddef>
#include <cstring>
#include <new>
#include <type_traits>

namespace Parma_Polyhedra_Library {

namespace Float_Impl {

#ifdef PPL_WORDS_BIGENDIAN
constexpr std::size_t extended_exponent_offset
  = offsetof(float_intel_double_extended, msp) + sizeof(uint16_t);
#else
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Locates native extended-format fields and copies their raw storage
    with the specified representation interpretation.
  @satisfies PPL-SPEC-001584
  @satisfies PPL-SPEC-001637
*/
#endif
/* @satisfies PPL-SPEC-001584
   @satisfies PPL-SPEC-001637 */
constexpr std::size_t extended_exponent_offset
  = offsetof(float_intel_double_extended, msp);
#endif
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Locates native extended-format fields and copies their raw storage
    with the specified representation interpretation.
  @satisfies PPL-SPEC-001584
  @satisfies PPL-SPEC-001637
*/
#endif
/* @satisfies PPL-SPEC-001584
   @satisfies PPL-SPEC-001637 */
constexpr std::size_t extended_significand_offset
  = offsetof(float_intel_double_extended, lsp);

template <typename Binary, typename Native>
concept Word_sized_representation = requires(Binary b) {
  b.word;
  requires sizeof(decltype(b.word)) == sizeof(Native);
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Locates native extended-format fields and copies their raw storage
    with the specified representation interpretation.
  \tparam Storage Admitted Storage type used by the selected operation.
  \tparam Native Admitted Native type used by the selected operation.
  \param storage Receives the native value bytes.
  \param value Native value whose object representation is copied.
  @satisfies PPL-SPEC-001584
  @satisfies PPL-SPEC-001637
*/
#endif
/* @satisfies PPL-SPEC-001584
   @satisfies PPL-SPEC-001637 */
template <typename Storage, typename Native>
inline void
store_native(Storage& storage, const Native& value) {
  using Binary = decltype(storage.binary);
  static_assert(sizeof(Storage) >= sizeof(Native));
  if constexpr (std::is_same_v<Binary, float_intel_double_extended>) {
    // Native padding must never become value bits of the 32-bit integer field.
    static_assert(sizeof(Native) >= extended_exponent_offset + sizeof(uint16_t));
    static_assert(sizeof(Native) >= extended_significand_offset + sizeof(uint64_t));
    const auto* bytes = reinterpret_cast<const unsigned char*>(&value);
    uint16_t exponent;
    std::memcpy(&exponent, bytes + extended_exponent_offset, sizeof(exponent));
    storage.binary.msp = exponent;
    std::memcpy(&storage.binary.lsp, bytes + extended_significand_offset,
                sizeof(storage.binary.lsp));
  }
  else if constexpr (Word_sized_representation<Binary, Native>) {
    using Word = decltype(Binary::word);
    storage.binary.word = std::bit_cast<Word>(value);
  }
  else {
    std::memcpy(&storage, &value, sizeof(value));
  }
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Locates native extended-format fields and copies their raw storage
    with the specified representation interpretation.
  \tparam Native Admitted Native type used by the selected operation.
  \tparam Storage Admitted Storage type used by the selected operation.
  \param storage Stored bytes of the native value to reconstruct.
  \return Value of the specified query or construction.
  @satisfies PPL-SPEC-001584
  @satisfies PPL-SPEC-001637
*/
#endif
/* @satisfies PPL-SPEC-001584
   @satisfies PPL-SPEC-001637 */
template <typename Native, typename Storage>
inline Native
load_native(const Storage& storage) {
  static_assert(sizeof(Storage) >= sizeof(Native));
  Native value;
  std::memcpy(&value, &storage, sizeof(value));
  return value;
}

} // namespace Float_Impl

/*!
  @satisfies PPL-SPEC-001585 */
inline int
float_ieee754_half::inf_sign() const {
  if (word == NEG_INF) {
    return -1;
  }
  if (word == POS_INF) {
    return 1;
  }
  return 0;
}

/*!
  @satisfies PPL-SPEC-001585 */
inline bool
float_ieee754_half::is_nan() const {
  return (static_cast<unsigned int>(word)
          & ~static_cast<unsigned int>(SGN_MASK)) > POS_INF;
}

/*!
  @satisfies PPL-SPEC-001585 */
inline int
float_ieee754_half::zero_sign() const {
  if (word == NEG_ZERO) {
    return -1;
  }
  if (word == POS_ZERO) {
    return 1;
  }
  return 0;
}

/*!
  @satisfies PPL-SPEC-001586 */
inline void
float_ieee754_half::negate() {
  word = static_cast<uint16_t>(static_cast<unsigned int>(word)
                               ^ static_cast<unsigned int>(SGN_MASK));
}

/*!
  @satisfies PPL-SPEC-001586 */
inline bool
float_ieee754_half::sign_bit() const {
  return (static_cast<unsigned int>(word)
          & static_cast<unsigned int>(SGN_MASK)) != 0U;
}

/*!
  @satisfies PPL-SPEC-001587 */
inline void
float_ieee754_half::dec() {
  --word;
}

/*!
  @satisfies PPL-SPEC-001587 */
inline void
float_ieee754_half::inc() {
  ++word;
}

/*!
  @satisfies PPL-SPEC-001588 */
inline void
float_ieee754_half::set_max(const bool negative) {
  word = WRD_MAX;
  if (negative) {
    word = static_cast<uint16_t>(static_cast<unsigned int>(word)
                                 | static_cast<unsigned int>(SGN_MASK));
  }
}

/*!
  @satisfies PPL-SPEC-001589 */
inline void
float_ieee754_half::build(const bool negative,
                          const mpz_t mantissa, const int exponent) {
  // Assemble the raw floating representation from the low significand bits,
  // sign and biased exponent. The caller supplies an already scaled
  // significand, so this operation performs no numerical rounding.
  word = static_cast<uint16_t>(mpz_get_ui(mantissa)
                               & ((1UL << MANTISSA_BITS) - 1));
  if (negative) {
    word = static_cast<uint16_t>(static_cast<unsigned int>(word)
                                 | static_cast<unsigned int>(SGN_MASK));
  }
  const int exponent_repr = exponent + EXPONENT_BIAS;
  PPL_ASSERT(exponent_repr >= 0
             && static_cast<unsigned int>(exponent_repr)
                < (1U << EXPONENT_BITS));
  word = static_cast<uint16_t>(static_cast<unsigned int>(word)
                               | (static_cast<unsigned int>(exponent_repr)
                                  << MANTISSA_BITS));
}

/*!
  @satisfies PPL-SPEC-001585 */
inline int
float_ieee754_single::inf_sign() const {
  if (word == NEG_INF) {
    return -1;
  }
  if (word == POS_INF) {
    return 1;
  }
  return 0;
}

/*!
  @satisfies PPL-SPEC-001585 */
inline bool
float_ieee754_single::is_nan() const {
  return (word & ~SGN_MASK) > POS_INF;
}

/*!
  @satisfies PPL-SPEC-001585 */
inline int
float_ieee754_single::zero_sign() const {
  if (word == NEG_ZERO) {
    return -1;
  }
  if (word == POS_ZERO) {
    return 1;
  }
  return 0;
}

/*!
  @satisfies PPL-SPEC-001586 */
inline void
float_ieee754_single::negate() {
  word ^= SGN_MASK;
}

/*!
  @satisfies PPL-SPEC-001586 */
inline bool
float_ieee754_single::sign_bit() const {
  return (word & SGN_MASK) != 0;
}

/*!
  @satisfies PPL-SPEC-001587 */
inline void
float_ieee754_single::dec() {
  --word;
}

/*!
  @satisfies PPL-SPEC-001587 */
inline void
float_ieee754_single::inc() {
  ++word;
}

/*!
  @satisfies PPL-SPEC-001588 */
inline void
float_ieee754_single::set_max(const bool negative) {
  word = WRD_MAX;
  if (negative) {
    word |= SGN_MASK;
  }
}

/*!
  @satisfies PPL-SPEC-001589 */
inline void
float_ieee754_single::build(const bool negative,
                            const mpz_t mantissa, const int exponent) {
  // Assemble the raw floating representation from the low significand bits,
  // sign and biased exponent. The caller supplies an already scaled
  // significand, so this operation performs no numerical rounding.
  word = static_cast<uint32_t>(mpz_get_ui(mantissa)
                               & ((1UL << MANTISSA_BITS) - 1));
  if (negative) {
    word |= SGN_MASK;
  }
  const int exponent_repr = exponent + EXPONENT_BIAS;
  PPL_ASSERT(exponent_repr >= 0
             && static_cast<unsigned int>(exponent_repr)
                < (1U << EXPONENT_BITS));
  word |= static_cast<uint32_t>(exponent_repr) << MANTISSA_BITS;
}

/*!
  @satisfies PPL-SPEC-001585 */
inline int
float_ieee754_double::inf_sign() const {
  // Recognize infinity from all stored significand and exponent words;
  // the sign bit alone is insufficient to classify the payload.
  if (lsp != LSP_INF) {
    return 0;
  }
  if (msp == MSP_NEG_INF) {
    return -1;
  }
  if (msp == MSP_POS_INF) {
    return 1;
  }
  return 0;
}

/*!
  @satisfies PPL-SPEC-001585 */
inline bool
float_ieee754_double::is_nan() const {
  const uint32_t a = msp & ~MSP_SGN_MASK;
  return (a > MSP_POS_INF) || ((a == MSP_POS_INF) && (lsp != LSP_INF));
}

/*!
  @satisfies PPL-SPEC-001585 */
inline int
float_ieee754_double::zero_sign() const {
  // Require all magnitude words to encode zero before interpreting its
  // sign bit, preserving the distinction between positive and negative zero.
  if (lsp != LSP_ZERO) {
    return 0;
  }
  if (msp == MSP_NEG_ZERO) {
    return -1;
  }
  if (msp == MSP_POS_ZERO) {
    return 1;
  }
  return 0;
}

/*!
  @satisfies PPL-SPEC-001586 */
inline void
float_ieee754_double::negate() {
  msp ^= MSP_SGN_MASK;
}

/*!
  @satisfies PPL-SPEC-001586 */
inline bool
float_ieee754_double::sign_bit() const {
  return (msp & MSP_SGN_MASK) != 0;
}

/*!
  @satisfies PPL-SPEC-001587 */
inline void
float_ieee754_double::dec() {
  if (lsp == 0) {
    --msp;
    lsp = LSP_MAX;
  }
  else {
    --lsp;
  }
}

/*!
  @satisfies PPL-SPEC-001587 */
inline void
float_ieee754_double::inc() {
  if (lsp == LSP_MAX) {
    ++msp;
    lsp = 0;
  }
  else {
    ++lsp;
  }
}

/*!
  @satisfies PPL-SPEC-001588 */
inline void
float_ieee754_double::set_max(const bool negative) {
  msp = MSP_MAX;
  lsp = LSP_MAX;
  if (negative) {
    msp |= MSP_SGN_MASK;
  }
}

/*!
  @satisfies PPL-SPEC-001589 */
inline void
float_ieee754_double::build(const bool negative,
                            mpz_t mantissa, const int exponent) {
  unsigned long m{};
  // -E> deliberate B.NOMAGICC 1 Test the native unsigned-long word width in bits.
  if constexpr (std::numeric_limits<unsigned long>::digits == 32) {
    // Consume the low word before extracting the remaining high fraction.
    lsp = static_cast<uint32_t>(mpz_get_ui(mantissa));
    // -E> deliberate B.NOMAGICC 1 Consume the 32-bit low word of the mantissa.
    mpz_tdiv_q_2exp(mantissa, mantissa, 32);
    m = mpz_get_ui(mantissa);
  }
  else {
    m = mpz_get_ui(mantissa);
    lsp = static_cast<uint32_t>(m & LSP_MAX);
    // -E> deliberate B.NOMAGICC 1 Discard the 32-bit low word already stored.
    m = static_cast<unsigned long>(static_cast<uint64_t>(m) >> 32);
  }
  // -E> deliberate B.NOMAGICC 1 The low mantissa word occupies 32 bits.
  msp = static_cast<uint32_t>(m & ((1UL << (MANTISSA_BITS - 32)) - 1));
  if (negative) {
    msp |= MSP_SGN_MASK;
  }
  const int exponent_repr = exponent + EXPONENT_BIAS;
  PPL_ASSERT(exponent_repr >= 0
             && static_cast<unsigned int>(exponent_repr)
                < (1U << EXPONENT_BITS));
  // -E> deliberate B.NOMAGICC 1 The low mantissa word occupies 32 bits.
  msp |= static_cast<uint32_t>(exponent_repr) << (MANTISSA_BITS - 32);
}

/*!
  @satisfies PPL-SPEC-001585 */
inline int
float_intel_double_extended::inf_sign() const {
  // Recognize infinity from all stored significand and exponent words;
  // the sign bit alone is insufficient to classify the payload.
  if (lsp != LSP_INF) {
    return 0;
  }
  const uint32_t a = msp & MSP_NEG_INF;
  if (a == MSP_NEG_INF) {
    return -1;
  }
  if (a == MSP_POS_INF) {
    return 1;
  }
  return 0;
}

/*!
  @satisfies PPL-SPEC-001585 */
inline bool
float_intel_double_extended::is_nan() const {
  return ((msp & MSP_POS_INF) == MSP_POS_INF)
    && (lsp != LSP_INF);
}

/*!
  @satisfies PPL-SPEC-001585 */
inline int
float_intel_double_extended::zero_sign() const {
  // Require all magnitude words to encode zero before interpreting its
  // sign bit, preserving the distinction between positive and negative zero.
  if (lsp != LSP_ZERO) {
    return 0;
  }
  const uint32_t a = msp & MSP_NEG_INF;
  if (a == MSP_NEG_ZERO) {
    return -1;
  }
  if (a == MSP_POS_ZERO) {
    return 1;
  }
  return 0;
}

/*!
  @satisfies PPL-SPEC-001586 */
inline void
float_intel_double_extended::negate() {
  msp ^= MSP_SGN_MASK;
}

/*!
  @satisfies PPL-SPEC-001586 */
inline bool
float_intel_double_extended::sign_bit() const {
  return (msp & MSP_SGN_MASK) != 0;
}

/*!
  @satisfies PPL-SPEC-001587 */
inline void
float_intel_double_extended::dec() {
  // Borrowing across the fraction field may enter the subnormal range.
  if ((lsp & LSP_DMAX) == 0) {
    --msp;
    // Subnormals clear the explicit integer bit; normals retain it.
    lsp = ((msp & MSP_POS_INF) == 0) ? LSP_DMAX : LSP_NMAX;
  }
  else {
    --lsp;
  }
}

/*!
  @satisfies PPL-SPEC-001587 */
inline void
float_intel_double_extended::inc() {
  // Carrying out of the fraction installs the next exponent and integer bit.
  if ((lsp & LSP_DMAX) == LSP_DMAX) {
    ++msp;
    lsp = LSP_DMAX + 1;
  }
  else {
    ++lsp;
  }
}

/*!
  @satisfies PPL-SPEC-001588 */
inline void
float_intel_double_extended::set_max(const bool negative) {
  msp = negative ? MSP_MAX | MSP_SGN_MASK : MSP_MAX;
  lsp = LSP_NMAX;
}

/*!
  @satisfies PPL-SPEC-001589 */
inline void
float_intel_double_extended::build(const bool negative,
                                   const mpz_t mantissa, const int exponent) {
  // -E> deliberate B.NOMAGICC 1 Test the native unsigned-long word width in bits.
  if constexpr (std::numeric_limits<unsigned long>::digits == 32) {
    // GMP exports no words for zero, so initialize the whole significand.
    lsp = 0;
    (void) mpz_export(&lsp, nullptr, -1, sizeof(lsp), 0, 0, mantissa);
  }
  else {
    lsp = mpz_get_ui(mantissa);
  }
  msp = (negative ? MSP_SGN_MASK : 0);
  const int exponent_repr = exponent + EXPONENT_BIAS;
  PPL_ASSERT(exponent_repr >= 0
             && static_cast<unsigned int>(exponent_repr)
                < (1U << EXPONENT_BITS));
  msp |= static_cast<uint32_t>(exponent_repr);
}

/*!
  @satisfies PPL-SPEC-001585 */
inline int
float_ieee754_quad::inf_sign() const {
  // Recognize infinity from all stored significand and exponent words;
  // the sign bit alone is insufficient to classify the payload.
  if (lsp != LSP_INF) {
    return 0;
  }
  if (msp == MSP_NEG_INF) {
    return -1;
  }
  if (msp == MSP_POS_INF) {
    return 1;
  }
  return 0;
}

/*!
  @satisfies PPL-SPEC-001585 */
inline bool
float_ieee754_quad::is_nan() const {
  return ((msp & MSP_POS_INF) == MSP_POS_INF)
    && (((msp & ~(MSP_SGN_MASK | MSP_POS_INF)) != 0) || (lsp != LSP_INF));
}

/*!
  @satisfies PPL-SPEC-001585 */
inline int
float_ieee754_quad::zero_sign() const {
  // Require all magnitude words to encode zero before interpreting its
  // sign bit, preserving the distinction between positive and negative zero.
  if (lsp != LSP_ZERO) {
    return 0;
  }
  if (msp == MSP_NEG_ZERO) {
    return -1;
  }
  if (msp == MSP_POS_ZERO) {
    return 1;
  }
  return 0;
}

/*!
  @satisfies PPL-SPEC-001586 */
inline void
float_ieee754_quad::negate() {
  msp ^= MSP_SGN_MASK;
}

/*!
  @satisfies PPL-SPEC-001586 */
inline bool
float_ieee754_quad::sign_bit() const {
  return (msp & MSP_SGN_MASK) != 0;
}

/*!
  @satisfies PPL-SPEC-001587 */
inline void
float_ieee754_quad::dec() {
  if (lsp == 0) {
    --msp;
    lsp = LSP_MAX;
  }
  else {
    --lsp;
  }
}

/*!
  @satisfies PPL-SPEC-001587 */
inline void
float_ieee754_quad::inc() {
  if (lsp == LSP_MAX) {
    ++msp;
    lsp = 0;
  }
  else {
    ++lsp;
  }
}

/*!
  @satisfies PPL-SPEC-001588 */
inline void
float_ieee754_quad::set_max(const bool negative) {
  msp = MSP_MAX;
  lsp = LSP_MAX;
  if (negative) {
    msp |= MSP_SGN_MASK;
  }
}

/*!
  @satisfies PPL-SPEC-001589 */
inline void
float_ieee754_quad::build(const bool negative,
                          const mpz_t mantissa, const int exponent) {
  // Zero-fill also covers zero exports and significands using only one word.
  uint64_t parts[2] = {0, 0};
  (void) mpz_export(parts, nullptr, -1, sizeof(parts[0]), 0, std::size_t{0}, mantissa);
  lsp = parts[0];
  msp = parts[1];
  // -E> deliberate B.NOMAGICC 1 The low mantissa word occupies 64 bits.
  msp &= ((static_cast<uint64_t>(1) << (MANTISSA_BITS - 64)) - 1);
  if (negative) {
    msp |= MSP_SGN_MASK;
  }
  const int exponent_repr = exponent + EXPONENT_BIAS;
  PPL_ASSERT(exponent_repr >= 0
             && static_cast<unsigned int>(exponent_repr)
                < (1U << EXPONENT_BITS));
  // -E> deliberate B.NOMAGICC 1 The low mantissa word occupies 64 bits.
  msp |= static_cast<uint64_t>(exponent_repr) << (MANTISSA_BITS - 64);
}

/*!
    @satisfies PPL-SPEC-001014
*/
inline bool
is_less_precise_than(const Floating_Point_Format f1,
                     const Floating_Point_Format f2) {
  // Row f1, column f2: some finite value in f2 is absent from f1.
  // Hexadecimal and binary precision/range do not form a total order.
  // The format identifiers are consecutive, from IEEE754_HALF to IBM_DOUBLE.
  // Number of consecutive format identifiers through IBM_DOUBLE.
  constexpr unsigned int format_count = static_cast<unsigned int>(IBM_DOUBLE) + 1U;
  static constexpr bool finite_difference[format_count][format_count] = {
    {false, true, true, true, true, true, true},
    {false, false, true, true, true, true, true},
    {false, false, false, true, true, false, true},
    {false, false, false, false, false, false, false},
    {false, false, false, true, false, false, false},
    {false, true, true, true, true, false, true},
    {false, false, true, true, true, false, false}
  };
  return finite_difference[f1][f2];
}

/*!
    @satisfies PPL-SPEC-001630
*/
inline unsigned int
msb_position(const unsigned long long v) {
  return static_cast<unsigned int>(sizeof_to_bits(sizeof(v))) - 1U - clz(v);
}

/*!
    @satisfies PPL-SPEC-000989
*/
template <typename FP_Interval_Type>
inline void
affine_form_image(std::map<dimension_type,
                           Linear_Form<FP_Interval_Type> >& lf_store,
                  const Variable var,
                  const Linear_Form<FP_Interval_Type>& lf) {
  // Assign the new linear form for var.
  lf_store[var.id()] = lf;
  // Now invalidate all linear forms in which var occurs.
  discard_occurrences(lf_store, var);
}

#if PPL_SUPPORTED_FLOAT
/*!
    @satisfies PPL-SPEC-001637
*/
inline
Float<float>::Float() {
  // Start the descriptor lifetime without initializing its numeric fields.
  ::new (static_cast<void*>(&u.binary)) Binary;
}

/*!
    @satisfies PPL-SPEC-001637
*/
inline
Float<float>::Float(const float v)
  : Float() {
  Float_Impl::store_native(u, v);
}

/*!
    @satisfies PPL-SPEC-001637
*/
inline float
Float<float>::value() {
  return Float_Impl::load_native<float>(u);
}
#endif

#if PPL_SUPPORTED_DOUBLE
/*!
    @satisfies PPL-SPEC-001637
*/
inline
Float<double>::Float() {
  // Start the descriptor lifetime without initializing its numeric fields.
  ::new (static_cast<void*>(&u.binary)) Binary;
}

/*!
    @satisfies PPL-SPEC-001637
*/
inline
Float<double>::Float(const double v)
  : Float() {
  Float_Impl::store_native(u, v);
}

/*!
    @satisfies PPL-SPEC-001637
*/
inline double
Float<double>::value() {
  return Float_Impl::load_native<double>(u);
}
#endif

#if PPL_SUPPORTED_LONG_DOUBLE
/// @cond PPL_NATIVE_FLOAT_INLINE_DEFINITIONS
inline
Float<long double>::Float() {
  // Start the descriptor lifetime without initializing its numeric fields.
  ::new (static_cast<void*>(&u.binary)) Binary;
}

inline
Float<long double>::Float(const long double v)
  : Float() {
  Float_Impl::store_native(u, v);
}

inline long double
Float<long double>::value() {
  return Float_Impl::load_native<long double>(u);
}
/// @endcond
#endif

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_FLOAT_INLINES_HH)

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

#ifndef PPL_FLOAT_DEFS_HH
#define PPL_FLOAT_DEFS_HH 1

#include "globals_types.hh"
#include "compiler.hh"
#include "Concrete_Expression_types.hh"
#include "Variable_types.hh"
#include "Linear_Form_types.hh"
#include <set>
#include <cmath>
#include <map>
#include <gmp.h>
#include <type_traits>

#ifdef NAN
#define PPL_NAN NAN
#else
#define PPL_NAN (HUGE_VAL - HUGE_VAL)
#endif

namespace Parma_Polyhedra_Library {

/*! \if Include_Implementation_Details
  \brief
  Raw fields and numerical metadata for IEEE 754 binary16.

  Normal encodings have an implicit leading significand bit; the stored
  fraction contains only the trailing bits.

  Initialize the fields before inspecting or stepping an encoding. These
  unsigned-field operations do not require a native type of this format or
  an FPU rounding-mode change. build() and set_max() initialize their
  numerical fields independently of the previous contents.

  \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-001584

  \endif
*/
struct float_ieee754_half {
  //! Entire unsigned sign, exponent and fraction encoding.
  uint16_t word;
  //! Mask selecting the single stored sign bit.
  static constexpr uint16_t SGN_MASK = 0x8000U;
  //! Mask selecting only the stored exponent field.
  static constexpr uint16_t EXP_MASK = 0x7c00U;
  //! Unsigned encoding of the largest positive finite value.
  static constexpr uint16_t WRD_MAX = 0x7bffU;
  //! Raw encoding of positive infinity.
  static constexpr uint16_t POS_INF = 0x7c00U;
  //! Raw encoding of negative infinity.
  static constexpr uint16_t NEG_INF = 0xfc00U;
  //! Raw encoding of positive zero.
  static constexpr uint16_t POS_ZERO = 0x0000U;
  //! Raw encoding of negative zero.
  static constexpr uint16_t NEG_ZERO = 0x8000U;
  //! Radix of this binary representation.
  static constexpr unsigned int BASE = 2;
  //! Width of the stored exponent field.
  static constexpr unsigned int EXPONENT_BITS = 5;
  //! Number of fraction bits, excluding the leading integer bit.
  static constexpr unsigned int MANTISSA_BITS = 10;
  //! Greatest unbiased exponent for a finite normal value.
  static constexpr int EXPONENT_MAX
    = static_cast<int>((1U << (EXPONENT_BITS - 1U)) - 1U);
  //! Bias added to an unbiased exponent before storage.
  static constexpr int EXPONENT_BIAS = EXPONENT_MAX;
  //! Least unbiased exponent for a normal value.
  static constexpr int EXPONENT_MIN = -EXPONENT_MAX + 1;
  //! Exponent of the smallest positive subnormal value.
  static constexpr int EXPONENT_MIN_DENORM = EXPONENT_MIN
                                        - static_cast<int>(MANTISSA_BITS);
  //! Format identifier associated with this descriptor.
  static constexpr Floating_Point_Format floating_point_format = IEEE754_HALF;
  //! Returns -1 for negative infinity, +1 for positive infinity, or 0.
  /*!
    \return
    -1 for negative infinity, +1 for positive infinity, or 0.
  */
  int inf_sign() const;
  //! Tests whether the initialized encoding represents a NaN.
  /*!
    \return
    \c true if the initialized encoding represents a NaN; \c false
    otherwise.
  */
  bool is_nan() const;
  //! Returns -1 for negative zero, +1 for positive zero, or 0.
  /*!
    \return
    -1 for negative zero, +1 for positive zero, or 0.
  */
  int zero_sign() const;
  //! Tests the stored sign bit without classifying the magnitude.
  /*!
    \return
    \c true if the sign bit is set; \c false otherwise.
  */
  bool sign_bit() const;
  //! Toggles only the sign bit, preserving exponent and payload.
  void negate();
  /*! \brief
    Decreases the magnitude by one representable step, preserving sign.

    Requires a nonzero finite or infinite encoding; NaNs are excluded.
    For a negative operand, decreasing magnitude moves its value toward zero.
  */
  void dec();
  /*! \brief
    Increases the magnitude by one representable step, preserving sign.

    Requires a finite encoding, including either signed zero; NaNs and
    infinities are excluded. The largest finite magnitude becomes infinity.
  */
  void inc();
  /*! \brief
    Stores the largest finite magnitude with the requested sign.

    \param negative
    Selects the negative value when true, the positive value otherwise.
  */
  void set_max(bool negative);
  /*! \brief
    Assembles sign, exponent and significand fields without rounding.

    Only the low MANTISSA_BITS fraction bits are stored; the leading
    normal bit is implicit.
    This operation does not normalize the supplied fields. The mantissa is
    mutable workspace and need not retain its entry value.

    \param negative
    Selects the sign bit of the assembled encoding.

    \param mantissa
    A live GMP integer with a nonnegative entry value less than
    \f$2^{\mathrm{MANTISSA\_BITS}+1}\f$; its storage is disjoint from the descriptor.

    \param exponent
    The unbiased exponent; adding EXPONENT_BIAS must give a value that
    fits in EXPONENT_BITS bits.
  */
  void build(bool negative, const mpz_t mantissa, int exponent);

};

/*! \if Include_Implementation_Details
  \brief
  Raw fields and numerical metadata for IEEE 754 binary32.

  Normal encodings have an implicit leading significand bit; the stored
  fraction contains only the trailing bits.

  Initialize the fields before inspecting or stepping an encoding. These
  unsigned-field operations do not require a native type of this format or
  an FPU rounding-mode change. build() and set_max() initialize their
  numerical fields independently of the previous contents.

  \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-001584

  \endif
*/
struct float_ieee754_single {
  //! Entire unsigned sign, exponent and fraction encoding.
  uint32_t word;
  //! Mask selecting the single stored sign bit.
  static constexpr uint32_t SGN_MASK = 0x80000000U;
  //! Mask selecting only the stored exponent field.
  static constexpr uint32_t EXP_MASK = 0x7f800000U;
  //! Unsigned encoding of the largest positive finite value.
  static constexpr uint32_t WRD_MAX = 0x7f7fffffU;
  //! Raw encoding of positive infinity.
  static constexpr uint32_t POS_INF = 0x7f800000U;
  //! Raw encoding of negative infinity.
  static constexpr uint32_t NEG_INF = 0xff800000U;
  //! Raw encoding of positive zero.
  static constexpr uint32_t POS_ZERO = 0x00000000U;
  //! Raw encoding of negative zero.
  static constexpr uint32_t NEG_ZERO = 0x80000000U;
  //! Radix of this binary representation.
  static constexpr unsigned int BASE = 2;
  //! Width of the stored exponent field.
  static constexpr unsigned int EXPONENT_BITS = 8;
  //! Number of fraction bits, excluding the leading integer bit.
  static constexpr unsigned int MANTISSA_BITS = 23;
  //! Greatest unbiased exponent for a finite normal value.
  static constexpr int EXPONENT_MAX
    = static_cast<int>((1U << (EXPONENT_BITS - 1U)) - 1U);
  //! Bias added to an unbiased exponent before storage.
  static constexpr int EXPONENT_BIAS = EXPONENT_MAX;
  //! Least unbiased exponent for a normal value.
  static constexpr int EXPONENT_MIN = -EXPONENT_MAX + 1;
  //! Exponent of the smallest positive subnormal value.
  static constexpr int EXPONENT_MIN_DENORM = EXPONENT_MIN
                                        - static_cast<int>(MANTISSA_BITS);
  //! Format identifier associated with this descriptor.
  static constexpr Floating_Point_Format floating_point_format = IEEE754_SINGLE;
  //! Returns -1 for negative infinity, +1 for positive infinity, or 0.
  /*!
    \return
    -1 for negative infinity, +1 for positive infinity, or 0.
  */
  int inf_sign() const;
  //! Tests whether the initialized encoding represents a NaN.
  /*!
    \return
    \c true if the initialized encoding represents a NaN; \c false
    otherwise.
  */
  bool is_nan() const;
  //! Returns -1 for negative zero, +1 for positive zero, or 0.
  /*!
    \return
    -1 for negative zero, +1 for positive zero, or 0.
  */
  int zero_sign() const;
  //! Tests the stored sign bit without classifying the magnitude.
  /*!
    \return
    \c true if the sign bit is set; \c false otherwise.
  */
  bool sign_bit() const;
  //! Toggles only the sign bit, preserving exponent and payload.
  void negate();
  /*! \brief
    Decreases the magnitude by one representable step, preserving sign.

    Requires a nonzero finite or infinite encoding; NaNs are excluded.
    For a negative operand, decreasing magnitude moves its value toward zero.
  */
  void dec();
  /*! \brief
    Increases the magnitude by one representable step, preserving sign.

    Requires a finite encoding, including either signed zero; NaNs and
    infinities are excluded. The largest finite magnitude becomes infinity.
  */
  void inc();
  /*! \brief
    Stores the largest finite magnitude with the requested sign.

    \param negative
    Selects the negative value when true, the positive value otherwise.
  */
  void set_max(bool negative);
  /*! \brief
    Assembles sign, exponent and significand fields without rounding.

    Only the low MANTISSA_BITS fraction bits are stored; the leading
    normal bit is implicit.
    This operation does not normalize the supplied fields. The mantissa is
    mutable workspace and need not retain its entry value.

    \param negative
    Selects the sign bit of the assembled encoding.

    \param mantissa
    A live GMP integer with a nonnegative entry value less than
    \f$2^{\mathrm{MANTISSA\_BITS}+1}\f$; its storage is disjoint from the descriptor.

    \param exponent
    The unbiased exponent; adding EXPONENT_BIAS must give a value that
    fits in EXPONENT_BITS bits.
  */
  void build(bool negative, const mpz_t mantissa, int exponent);
};

#ifdef WORDS_BIGENDIAN
#ifndef PPL_WORDS_BIGENDIAN
#define PPL_WORDS_BIGENDIAN
#endif
#endif

/*! \if Include_Implementation_Details
  \brief
  Raw fields and numerical metadata for IEEE 754 binary64.

  Normal encodings have an implicit leading significand bit; the stored
  fraction contains only the trailing bits.

  Initialize the fields before inspecting or stepping an encoding. These
  unsigned-field operations do not require a native type of this format or
  an FPU rounding-mode change. build() and set_max() initialize their
  numerical fields independently of the previous contents.

  \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-001584

  \endif
*/
struct float_ieee754_double {
#ifdef PPL_WORDS_BIGENDIAN
  //! High word, containing the sign, exponent and leading fraction bits.
  uint32_t msp;
  //! Low word containing the trailing fraction bits.
  uint32_t lsp;
#else
  //! Low word containing the trailing fraction bits.
  uint32_t lsp;
  //! High word, containing the sign, exponent and leading fraction bits.
  uint32_t msp;
#endif
  //! Mask selecting the sign bit in the high word.
  static constexpr uint32_t MSP_SGN_MASK = 0x80000000U;
  //! High word of the positive-infinity encoding.
  static constexpr uint32_t MSP_POS_INF = 0x7ff00000U;
  //! High word of the negative-infinity encoding.
  static constexpr uint32_t MSP_NEG_INF = 0xfff00000U;
  //! High word of the positive-zero encoding.
  static constexpr uint32_t MSP_POS_ZERO = 0x00000000U;
  //! High word of the negative-zero encoding.
  static constexpr uint32_t MSP_NEG_ZERO = 0x80000000U;
  //! Low word of a canonical infinity encoding.
  static constexpr uint32_t LSP_INF = 0;
  //! Low word of either signed-zero encoding.
  static constexpr uint32_t LSP_ZERO = 0;
  //! High word of the largest positive finite encoding.
  static constexpr uint32_t MSP_MAX = 0x7fefffffU;
  //! Low word of the largest finite encoding and the carry boundary.
  static constexpr uint32_t LSP_MAX = 0xffffffffU;
  //! Radix of this binary representation.
  static constexpr unsigned int BASE = 2;
  //! Width of the stored exponent field.
  static constexpr unsigned int EXPONENT_BITS = 11;
  //! Number of fraction bits, excluding the leading integer bit.
  static constexpr unsigned int MANTISSA_BITS = 52;
  //! Greatest unbiased exponent for a finite normal value.
  static constexpr int EXPONENT_MAX
    = static_cast<int>((1U << (EXPONENT_BITS - 1U)) - 1U);
  //! Bias added to an unbiased exponent before storage.
  static constexpr int EXPONENT_BIAS = EXPONENT_MAX;
  //! Least unbiased exponent for a normal value.
  static constexpr int EXPONENT_MIN = -EXPONENT_MAX + 1;
  //! Exponent of the smallest positive subnormal value.
  static constexpr int EXPONENT_MIN_DENORM = EXPONENT_MIN
                                        - static_cast<int>(MANTISSA_BITS);
  //! Format identifier associated with this descriptor.
  static constexpr Floating_Point_Format floating_point_format = IEEE754_DOUBLE;
  //! Returns -1 for negative infinity, +1 for positive infinity, or 0.
  /*!
    \return
    -1 for negative infinity, +1 for positive infinity, or 0.
  */
  int inf_sign() const;
  //! Tests whether the initialized encoding represents a NaN.
  /*!
    \return
    \c true if the initialized encoding represents a NaN; \c false
    otherwise.
  */
  bool is_nan() const;
  //! Returns -1 for negative zero, +1 for positive zero, or 0.
  /*!
    \return
    -1 for negative zero, +1 for positive zero, or 0.
  */
  int zero_sign() const;
  //! Tests the stored sign bit without classifying the magnitude.
  /*!
    \return
    \c true if the sign bit is set; \c false otherwise.
  */
  bool sign_bit() const;
  //! Toggles only the sign bit, preserving exponent and payload.
  void negate();
  /*! \brief
    Decreases the magnitude by one representable step, preserving sign.

    Requires a nonzero finite or infinite encoding; NaNs are excluded.
    For a negative operand, decreasing magnitude moves its value toward zero.
  */
  void dec();
  /*! \brief
    Increases the magnitude by one representable step, preserving sign.

    Requires a finite encoding, including either signed zero; NaNs and
    infinities are excluded. The largest finite magnitude becomes infinity.
  */
  void inc();
  /*! \brief
    Stores the largest finite magnitude with the requested sign.

    \param negative
    Selects the negative value when true, the positive value otherwise.
  */
  void set_max(bool negative);
  /*! \brief
    Assembles sign, exponent and significand fields without rounding.

    Only the low MANTISSA_BITS fraction bits are stored; the leading
    normal bit is implicit.
    This operation does not normalize the supplied fields. The mantissa is
    mutable workspace and need not retain its entry value.

    \param negative
    Selects the sign bit of the assembled encoding.

    \param mantissa
    A live GMP integer with a nonnegative entry value less than
    \f$2^{\mathrm{MANTISSA\_BITS}+1}\f$; its storage is disjoint from the descriptor.

    \param exponent
    The unbiased exponent; adding EXPONENT_BIAS must give a value that
    fits in EXPONENT_BITS bits.
  */
  void build(bool negative, mpz_t mantissa, int exponent);
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-001594
  Numerical metadata for analyzing IBM short hexadecimal floating point.
*/
struct float_ibm_single {
  static constexpr unsigned int BASE = 16;
  static constexpr unsigned int EXPONENT_BITS = 7;
  static constexpr unsigned int MANTISSA_BITS = 24;
  static constexpr int EXPONENT_BIAS = 64;
  static constexpr Floating_Point_Format floating_point_format = IBM_SINGLE;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-001594
  Numerical metadata for analyzing IBM long hexadecimal floating point.
*/
struct float_ibm_double {
  static constexpr unsigned int BASE = 16;
  static constexpr unsigned int EXPONENT_BITS = 7;
  static constexpr unsigned int MANTISSA_BITS = 56;
  static constexpr int EXPONENT_BIAS = 64;
};

/*! \if Include_Implementation_Details
  \brief
  Raw fields and numerical metadata for Intel 80-bit double-extended.

  Classification and adjacent-magnitude operations require canonical Intel
  encodings: the integer bit is explicit, and the high bits of the sign and
  exponent word are padding.

  Initialize the fields before inspecting or stepping an encoding. These
  unsigned-field operations do not require a native type of this format or
  an FPU rounding-mode change. build() and set_max() initialize their
  numerical fields independently of the previous contents.

  \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-001584

  \endif
*/
struct float_intel_double_extended {
#ifdef PPL_WORDS_BIGENDIAN
  //! Sign and exponent word; only its low 16 bits are numerical.
  uint32_t msp;
  //! Significand including the explicit integer bit.
  uint64_t lsp;
#else
  //! Significand including the explicit integer bit.
  uint64_t lsp;
  //! Sign and exponent word; only its low 16 bits are numerical.
  uint32_t msp;
#endif
  //! Mask selecting the sign bit in the high word.
  static constexpr uint32_t MSP_SGN_MASK = 0x00008000U;
  //! High word of the positive-infinity encoding.
  static constexpr uint32_t MSP_POS_INF = 0x00007fffU;
  //! High word of the negative-infinity encoding.
  static constexpr uint32_t MSP_NEG_INF = 0x0000ffffU;
  //! High word of the positive-zero encoding.
  static constexpr uint32_t MSP_POS_ZERO = 0x00000000U;
  //! High word of the negative-zero encoding.
  static constexpr uint32_t MSP_NEG_ZERO = 0x00008000U;
  //! Low word of a canonical infinity encoding.
  static constexpr uint64_t LSP_INF = static_cast<uint64_t>(0x8000000000000000ULL);
  //! Low word of either signed-zero encoding.
  static constexpr uint64_t LSP_ZERO = 0;
  //! High word of the largest positive finite encoding.
  static constexpr uint32_t MSP_MAX = 0x00007ffeU;
  //! Largest subnormal significand, with the explicit integer bit clear.
  static constexpr uint64_t LSP_DMAX = static_cast<uint64_t>(0x7fffffffffffffffULL);
  //! Largest normal significand, with the explicit integer bit set.
  static constexpr uint64_t LSP_NMAX = static_cast<uint64_t>(0xffffffffffffffffULL);
  //! Radix of this binary representation.
  static constexpr unsigned int BASE = 2;
  //! Width of the stored exponent field.
  static constexpr unsigned int EXPONENT_BITS = 15;
  //! Number of fraction bits, excluding the leading integer bit.
  static constexpr unsigned int MANTISSA_BITS = 63;
  //! Greatest unbiased exponent for a finite normal value.
  static constexpr int EXPONENT_MAX
    = static_cast<int>((1U << (EXPONENT_BITS - 1U)) - 1U);
  //! Bias added to an unbiased exponent before storage.
  static constexpr int EXPONENT_BIAS = EXPONENT_MAX;
  //! Least unbiased exponent for a normal value.
  static constexpr int EXPONENT_MIN = -EXPONENT_MAX + 1;
  //! Exponent of the smallest positive subnormal value.
  static constexpr int EXPONENT_MIN_DENORM = EXPONENT_MIN
                                        - static_cast<int>(MANTISSA_BITS);
  //! Format identifier associated with this descriptor.
  static constexpr Floating_Point_Format floating_point_format =
                                     INTEL_DOUBLE_EXTENDED;
  //! Returns -1 for negative infinity, +1 for positive infinity, or 0.
  /*!
    \return
    -1 for negative infinity, +1 for positive infinity, or 0.
  */
  int inf_sign() const;
  //! Tests whether the initialized encoding represents a NaN.
  /*!
    \return
    \c true if the initialized encoding represents a NaN; \c false
    otherwise.
  */
  bool is_nan() const;
  //! Returns -1 for negative zero, +1 for positive zero, or 0.
  /*!
    \return
    -1 for negative zero, +1 for positive zero, or 0.
  */
  int zero_sign() const;
  //! Tests the stored sign bit without classifying the magnitude.
  /*!
    \return
    \c true if the sign bit is set; \c false otherwise.
  */
  bool sign_bit() const;
  //! Toggles only the sign bit, preserving exponent and payload.
  void negate();
  /*! \brief
    Decreases the magnitude by one representable step, preserving sign.

    Requires a nonzero finite or infinite encoding; NaNs are excluded.
    For a negative operand, decreasing magnitude moves its value toward zero.
  */
  void dec();
  /*! \brief
    Increases the magnitude by one representable step, preserving sign.

    Requires a finite encoding, including either signed zero; NaNs and
    infinities are excluded. The largest finite magnitude becomes infinity.
  */
  void inc();
  /*! \brief
    Stores the largest finite magnitude with the requested sign.

    \param negative
    Selects the negative value when true, the positive value otherwise.
  */
  void set_max(bool negative);
  /*! \brief
    Assembles sign, exponent and significand fields without rounding.

    The significand includes the explicit integer bit.
    This operation does not normalize the supplied fields. The mantissa is
    mutable workspace and need not retain its entry value.

    \param negative
    Selects the sign bit of the assembled encoding.

    \param mantissa
    A live GMP integer with a nonnegative entry value less than
    \f$2^{64}\f$; its storage is disjoint from the descriptor.

    \param exponent
    The unbiased exponent; adding EXPONENT_BIAS must give a value that
    fits in EXPONENT_BITS bits.
  */
  void build(bool negative, const mpz_t mantissa, int exponent);
};

/*! \if Include_Implementation_Details
  \brief
  Raw fields and numerical metadata for IEEE 754 binary128.

  Normal encodings have an implicit leading significand bit; the stored
  fraction contains only the trailing bits.

  Initialize the fields before inspecting or stepping an encoding. These
  unsigned-field operations do not require a native type of this format or
  an FPU rounding-mode change. build() and set_max() initialize their
  numerical fields independently of the previous contents.

  \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-001584

  \endif
*/
struct float_ieee754_quad {
#ifdef PPL_WORDS_BIGENDIAN
  //! High word, containing the sign, exponent and leading fraction bits.
  uint64_t msp;
  //! Low word containing the trailing fraction bits.
  uint64_t lsp;
#else
  //! Low word containing the trailing fraction bits.
  uint64_t lsp;
  //! High word, containing the sign, exponent and leading fraction bits.
  uint64_t msp;
#endif
  //! Mask selecting the sign bit in the high word.
  static constexpr uint64_t MSP_SGN_MASK = static_cast<uint64_t>(0x8000000000000000ULL);
  //! High word of the positive-infinity encoding.
  static constexpr uint64_t MSP_POS_INF = static_cast<uint64_t>(0x7fff000000000000ULL);
  //! High word of the negative-infinity encoding.
  static constexpr uint64_t MSP_NEG_INF = static_cast<uint64_t>(0xffff000000000000ULL);
  //! High word of the positive-zero encoding.
  static constexpr uint64_t MSP_POS_ZERO = static_cast<uint64_t>(0x0000000000000000ULL);
  //! High word of the negative-zero encoding.
  static constexpr uint64_t MSP_NEG_ZERO = static_cast<uint64_t>(0x8000000000000000ULL);
  //! Low word of a canonical infinity encoding.
  static constexpr uint64_t LSP_INF = 0;
  //! Low word of either signed-zero encoding.
  static constexpr uint64_t LSP_ZERO = 0;
  //! High word of the largest positive finite encoding.
  static constexpr uint64_t MSP_MAX = static_cast<uint64_t>(0x7ffeffffffffffffULL);
  //! Low word of the largest finite encoding and the carry boundary.
  static constexpr uint64_t LSP_MAX = static_cast<uint64_t>(0xffffffffffffffffULL);
  //! Radix of this binary representation.
  static constexpr unsigned int BASE = 2;
  //! Width of the stored exponent field.
  static constexpr unsigned int EXPONENT_BITS = 15;
  //! Number of fraction bits, excluding the leading integer bit.
  static constexpr unsigned int MANTISSA_BITS = 112;
  //! Greatest unbiased exponent for a finite normal value.
  static constexpr int EXPONENT_MAX
    = static_cast<int>((1U << (EXPONENT_BITS - 1U)) - 1U);
  //! Bias added to an unbiased exponent before storage.
  static constexpr int EXPONENT_BIAS = EXPONENT_MAX;
  //! Least unbiased exponent for a normal value.
  static constexpr int EXPONENT_MIN = -EXPONENT_MAX + 1;
  //! Exponent of the smallest positive subnormal value.
  static constexpr int EXPONENT_MIN_DENORM = EXPONENT_MIN
                                        - static_cast<int>(MANTISSA_BITS);
  //! Format identifier associated with this descriptor.
  static constexpr Floating_Point_Format floating_point_format = IEEE754_QUAD;
  //! Returns -1 for negative infinity, +1 for positive infinity, or 0.
  /*!
    \return
    -1 for negative infinity, +1 for positive infinity, or 0.
  */
  int inf_sign() const;
  //! Tests whether the initialized encoding represents a NaN.
  /*!
    \return
    \c true if the initialized encoding represents a NaN; \c false
    otherwise.
  */
  bool is_nan() const;
  //! Returns -1 for negative zero, +1 for positive zero, or 0.
  /*!
    \return
    -1 for negative zero, +1 for positive zero, or 0.
  */
  int zero_sign() const;
  //! Tests the stored sign bit without classifying the magnitude.
  /*!
    \return
    \c true if the sign bit is set; \c false otherwise.
  */
  bool sign_bit() const;
  //! Toggles only the sign bit, preserving exponent and payload.
  void negate();
  /*! \brief
    Decreases the magnitude by one representable step, preserving sign.

    Requires a nonzero finite or infinite encoding; NaNs are excluded.
    For a negative operand, decreasing magnitude moves its value toward zero.
  */
  void dec();
  /*! \brief
    Increases the magnitude by one representable step, preserving sign.

    Requires a finite encoding, including either signed zero; NaNs and
    infinities are excluded. The largest finite magnitude becomes infinity.
  */
  void inc();
  /*! \brief
    Stores the largest finite magnitude with the requested sign.

    \param negative
    Selects the negative value when true, the positive value otherwise.
  */
  void set_max(bool negative);
  /*! \brief
    Assembles sign, exponent and significand fields without rounding.

    Only the low MANTISSA_BITS fraction bits are stored; the leading
    normal bit is implicit.
    This operation does not normalize the supplied fields. The mantissa is
    mutable workspace and need not retain its entry value.

    \param negative
    Selects the sign bit of the assembled encoding.

    \param mantissa
    A live GMP integer with a nonnegative entry value less than
    \f$2^{\mathrm{MANTISSA\_BITS}+1}\f$; its storage is disjoint from the descriptor.

    \param exponent
    The unbiased exponent; adding EXPONENT_BIAS must give a value that
    fits in EXPONENT_BITS bits.
  */
  void build(bool negative, const mpz_t mantissa, int exponent);
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-001637 */
template <typename T>
class Float : public std::false_type {};

#if PPL_SUPPORTED_FLOAT
/*! @satisfies PPL-SPEC-001637 */
template <>
class Float<float> : public std::true_type {
public:
#if PPL_CXX_FLOAT_BINARY_FORMAT == PPL_FLOAT_IEEE754_HALF
  typedef float_ieee754_half Binary;
#elif PPL_CXX_FLOAT_BINARY_FORMAT == PPL_FLOAT_IEEE754_SINGLE
  typedef float_ieee754_single Binary;
#elif PPL_CXX_FLOAT_BINARY_FORMAT == PPL_FLOAT_IEEE754_DOUBLE
  typedef float_ieee754_double Binary;
#elif PPL_CXX_FLOAT_BINARY_FORMAT == PPL_FLOAT_IEEE754_QUAD
  typedef float_ieee754_quad Binary;
#elif PPL_CXX_FLOAT_BINARY_FORMAT == PPL_FLOAT_INTEL_DOUBLE_EXTENDED
  typedef float_intel_double_extended Binary;
#else
#error "Invalid value for PPL_CXX_FLOAT_BINARY_FORMAT"
#endif
  // Reserve the complete native extent and alignment; only binary is active.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Overlays the native storage and raw binary fields used by the
      supported floating-format descriptors.
    @satisfies PPL-SPEC-001584
  */
  #endif
  /* @satisfies PPL-SPEC-001584 */
  union {
    float native_storage;
    Binary binary;
  } u;
  Float();
  Float(float v);
  float value();
};
#endif

#if PPL_SUPPORTED_DOUBLE
/*! @satisfies PPL-SPEC-001637 */
template <>
class Float<double> : public std::true_type {
public:
#if PPL_CXX_DOUBLE_BINARY_FORMAT == PPL_FLOAT_IEEE754_HALF
  typedef float_ieee754_half Binary;
#elif PPL_CXX_DOUBLE_BINARY_FORMAT == PPL_FLOAT_IEEE754_SINGLE
  typedef float_ieee754_single Binary;
#elif PPL_CXX_DOUBLE_BINARY_FORMAT == PPL_FLOAT_IEEE754_DOUBLE
  typedef float_ieee754_double Binary;
#elif PPL_CXX_DOUBLE_BINARY_FORMAT == PPL_FLOAT_IEEE754_QUAD
  typedef float_ieee754_quad Binary;
#elif PPL_CXX_DOUBLE_BINARY_FORMAT == PPL_FLOAT_INTEL_DOUBLE_EXTENDED
  typedef float_intel_double_extended Binary;
#else
#error "Invalid value for PPL_CXX_DOUBLE_BINARY_FORMAT"
#endif
  // Reserve the complete native extent and alignment; only binary is active.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Overlays the native storage and raw binary fields used by the
      supported floating-format descriptors.
    @satisfies PPL-SPEC-001584
  */
  #endif
  /* @satisfies PPL-SPEC-001584 */
  union {
    double native_storage;
    Binary binary;
  } u;
  Float();
  Float(double v);
  double value();
};
#endif

#if PPL_SUPPORTED_LONG_DOUBLE
/*! @satisfies PPL-SPEC-001637 */
template <>
class Float<long double> : public std::true_type {
public:
#if PPL_CXX_LONG_DOUBLE_BINARY_FORMAT == PPL_FLOAT_IEEE754_HALF
  typedef float_ieee754_half Binary;
#elif PPL_CXX_LONG_DOUBLE_BINARY_FORMAT == PPL_FLOAT_IEEE754_SINGLE
  typedef float_ieee754_single Binary;
#elif PPL_CXX_LONG_DOUBLE_BINARY_FORMAT == PPL_FLOAT_IEEE754_DOUBLE
  typedef float_ieee754_double Binary;
#elif PPL_CXX_LONG_DOUBLE_BINARY_FORMAT == PPL_FLOAT_IEEE754_QUAD
  typedef float_ieee754_quad Binary;
#elif PPL_CXX_LONG_DOUBLE_BINARY_FORMAT == PPL_FLOAT_INTEL_DOUBLE_EXTENDED
  typedef float_intel_double_extended Binary;
#else
#error "Invalid value for PPL_CXX_LONG_DOUBLE_BINARY_FORMAT"
#endif
  // Reserve the complete native extent and alignment; only binary is active.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Overlays the native storage and raw binary fields used by the
      supported floating-format descriptors.
    @satisfies PPL-SPEC-001584
  */
  #endif
  /* @satisfies PPL-SPEC-001584 */
  union {
    long double native_storage;
    Binary binary;
  } u;
  /* @satisfies PPL-SPEC-001637 */
  Float();
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Wraps, returns or initializes native floating storage without
      changing its admitted value representation.
    \param v Native floating-point value to encode in the format storage.
    @satisfies PPL-SPEC-001637
  */
  #endif
  /* @satisfies PPL-SPEC-001637 */
  Float(long double v);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Wraps, returns or initializes native floating storage without
      changing its admitted value representation.
    \return Value of the specified query or construction.
    @satisfies PPL-SPEC-001637
  */
  #endif
  /* @satisfies PPL-SPEC-001637 */
  long double value();
};
#endif

// Shared by the floating-point format and rounding-error computations.
// Keep this bit helper with its consumers; it is an implementation detail.
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  If \p v is nonzero, returns the position of the most significant bit
  in \p v, counting from zero.

  The behavior is undefined if \p v is zero.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
unsigned int msb_position(unsigned long long v);

/*!
  @satisfies PPL-SPEC-000986
  \brief
  An abstract class to be implemented by an external analyzer such
  as ECLAIR in order to provide to the PPL the necessary information
  for performing the analysis of floating point computations.

  PPL operations borrow an oracle by const reference for the duration
  of the call and do not retain it or take ownership. The caller must
  keep the concrete oracle alive throughout the call and destroy it
  through its concrete type, never through an FP_Oracle pointer.

  Queries accept const expressions and are callable through a const
  oracle. They return approximations through the output arguments.

  \par Template type parameters
  - The class template parameter \p Target specifies the implementation
  of Concrete_Expression to be used.
  - The class template parameter \p FP_Interval_Type represents the type
  of the intervals used in the abstract domain. Its interval operations
  must support the selected analysis. Oracle queries alone also admit exact
  rational intervals; numerical linearization retains its own boundary-type
  prerequisites.
*/
template <typename Target, typename FP_Interval_Type>
class FP_Oracle {
public:
  /*!
    @satisfies PPL-SPEC-000986
  \brief
    Asks the external analyzer for an interval that correctly
    approximates the floating point entity referenced by \p dim.
    Result is stored into \p result.

    \return
    <CODE>true</CODE> if the analyzer was able to find a correct
    approximation, <CODE>false</CODE> otherwise.

    \param dim
    The index of the selected element or space dimension.
    \param result
    Receives the result of the operation.
  */
  virtual bool get_interval(dimension_type dim, FP_Interval_Type& result) const
    = 0;

  /*!
    @satisfies PPL-SPEC-000986
  \brief
    Asks the external analyzer for an interval that correctly
    approximates the value of floating point constant \p expr.
    Result is stored into \p result.

    \return
    <CODE>true</CODE> if the analyzer was able to find a correct
    approximation, <CODE>false</CODE> otherwise.

    \param expr
    The expression evaluated by the operation.
    \param result
    Receives the result of the operation.
  */
  virtual bool get_fp_constant_value(
               const Floating_Point_Constant<Target>& expr,
                     FP_Interval_Type& result) const = 0;

  /*!
    @satisfies PPL-SPEC-000986
  \brief
    Asks the external analyzer for an interval that correctly approximates
    the value of \p expr, which must be of integer type.
    Result is stored into \p result.

    \return
    <CODE>true</CODE> if the analyzer was able to find a correct
    approximation, <CODE>false</CODE> otherwise.

    \param expr
    The expression evaluated by the operation.
    \param result
    Receives the result of the operation.
  */
  virtual bool get_integer_expr_value(const Concrete_Expression<Target>& expr,
                                      FP_Interval_Type& result) const = 0;

  /*!
    @satisfies PPL-SPEC-000987
  \brief
    Asks the external analyzer for the possible space dimensions that
    are associated to the approximable reference \p expr.
    Result is stored into \p result.

    \return
    <CODE>true</CODE> if the analyzer was able to return
    the (possibly empty!) set, <CODE>false</CODE> otherwise.

    The resulting set MUST NOT contain <CODE>not_a_dimension()</CODE>.

    \param expr
    The expression evaluated by the operation.
    \param result
    Receives the result of the operation.
  */
  virtual bool get_associated_dimensions(
          const Approximable_Reference<Target>& expr,
          std::set<dimension_type>& result) const = 0;

protected:
  // Only concrete implementations own and destroy oracle objects.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Restricts destruction of the borrowed oracle to its live concrete
      type under the oracle lifetime protocol.
    @satisfies PPL-SPEC-000986
  */
  #endif
  /* @satisfies PPL-SPEC-000986 */
  ~FP_Oracle() = default;
};

// These utilities form part of the floating-point analysis interface, so
// their contracts remain in the public documentation. The bit helper
// above is documented only with implementation details enabled.

/*! \ingroup PPL_CXX_interface
  \brief
  Returns <CODE>true</CODE> if and only if there is some finite real
  value that is representable by \p f2 but not by \p f1.

  This compares sets of finite values, excluding infinities and NaNs.
  Neither format need include the other: the result may be true for both
  orders when precision and exponent range provide different advantages.

  @satisfies PPL-SPEC-001014

  \param f1
  The first function or linear form.
  \param f2
  The second function or linear form.
  \return
  <CODE>true</CODE> if and only if there is some finite real value that is
  representable by \p f2 but not by \p f1.
*/
bool is_less_precise_than(Floating_Point_Format f1, Floating_Point_Format f2);

namespace Implementation {

// The generic descriptor contract requires only these three fields and
// retains its historical radix powers, including custom decimal formats.
/*!
  @satisfies PPL-SPEC-001012
  @satisfies PPL-SPEC-000941
*/
template <typename Format>
struct Floating_Point_Error_Parameters {
  static constexpr int ABSOLUTE_EXPONENT
    = 1 - Format::EXPONENT_BIAS - static_cast<int>(Format::MANTISSA_BITS);
  static constexpr int RELATIVE_EXPONENT
    = -static_cast<int>(Format::MANTISSA_BITS);
};

// Normalized IBM HFP has a nonhidden hexadecimal leading digit and no
// gradual underflow.  Both widths have minimum 16^-65.  With p fraction
// digits, a one-ulp relative bound is 16^(1-p): p is 6 or 14, not 24 or 56.
// See IBM z/Architecture Principles of Operation, HFP representation and
// HFP-Exponent-Underflow Exception, and the HLASM normalized value ranges.
/*!
  @satisfies PPL-SPEC-001012
  @satisfies PPL-SPEC-000941
*/
template <>
struct Floating_Point_Error_Parameters<float_ibm_single> {
  // -E> deliberate B.NOMAGICC :IBM_SINGLE_EXPONENTS Hexadecimal exponent-model constants.
  static constexpr int ABSOLUTE_EXPONENT = -65;
  static constexpr int RELATIVE_EXPONENT = -5; // -E> L:IBM_SINGLE_EXPONENTS
};

/*!
  @satisfies PPL-SPEC-001012
  @satisfies PPL-SPEC-000941
*/
template <>
struct Floating_Point_Error_Parameters<float_ibm_double> {
  // -E> deliberate B.NOMAGICC :IBM_DOUBLE_EXPONENTS Hexadecimal exponent-model constants.
  static constexpr int ABSOLUTE_EXPONENT = -65;
  static constexpr int RELATIVE_EXPONENT = -13; // -E> L:IBM_DOUBLE_EXPONENTS
};

} // namespace Implementation

/*! \ingroup PPL_CXX_interface
  \brief
  Computes the absolute error of floating point computations.

  \par Template type parameters
  - The class template parameter \p FP_Interval_Type represents the type
  of the intervals used in the abstract domain. Its interval operations
  must support the selected analysis. Oracle queries alone also admit exact
  rational intervals; numerical linearization retains its own boundary-type
  prerequisites.

  \param analyzed_format The floating point format used by the analyzed
  program: IEEE754_HALF, IEEE754_SINGLE, IEEE754_DOUBLE, IEEE754_QUAD,
  INTEL_DOUBLE_EXTENDED or IBM_SINGLE.

  \exception std::invalid_argument
  Thrown if \p analyzed_format is unsupported, including IBM_DOUBLE.

  \return The interval \f$[-\omega, \omega]\f$ where \f$\omega\f$ is the
  absolute rounding-error radius for the analyzed format, increased when
  necessary to the analyzer's smallest positive subnormal.  For IEEE binary
  formats the analyzed radius is the smallest positive subnormal.  For
  normalized IBM hexadecimal arithmetic it is the smallest positive normal,
  \f$16^{-65}\f$, covering a result flushed to zero when the
  exponent-underflow interruption is disabled (mask bit zero).

  @satisfies PPL-SPEC-001013
*/
template <typename FP_Interval_Type>
const FP_Interval_Type&
compute_absolute_error(Floating_Point_Format analyzed_format);

/*!
  @satisfies PPL-SPEC-000988
  \brief \relates Linear_Form
  Discards all linear forms containing variable \p var from the
  linear form abstract store \p lf_store.

  \param lf_store
  Storage retaining the linear forms used by the operation.
  \param var
  The variable whose coefficient or dimension is selected.
*/
template <typename FP_Interval_Type>
void
discard_occurrences(std::map<dimension_type,
                             Linear_Form<FP_Interval_Type> >& lf_store,
                    Variable var);

/*!
  @satisfies PPL-SPEC-000989
  \brief \relates Linear_Form
  Assigns the linear form \p lf to \p var in the linear form abstract
  store \p lf_store, then discards all occurrences of \p var from it.

  \param lf_store
  Storage retaining the linear forms used by the operation.
  \param var
  The variable whose coefficient or dimension is selected.
  \param lf
  The linear form operand.
*/
template <typename FP_Interval_Type>
void
affine_form_image(std::map<dimension_type,
                           Linear_Form<FP_Interval_Type> >& lf_store,
                  Variable var,
                  const Linear_Form<FP_Interval_Type>& lf);

/*!
  @satisfies PPL-SPEC-000990
  \brief \relates Linear_Form
  Discards from \p ls1 all linear forms except those that are equal
  to the form associated to the same variable in \p ls2.

  \param ls1
  The first linear system.
  \param ls2
  The second linear system.
*/
template <typename FP_Interval_Type>
void
upper_bound_assign(std::map<dimension_type,
                            Linear_Form<FP_Interval_Type> >& ls1,
                   const std::map<dimension_type,
                                  Linear_Form<FP_Interval_Type> >& ls2);

} // namespace Parma_Polyhedra_Library

#include "Float_inlines.hh"
#include "Float_templates.hh"

#endif // !defined(PPL_FLOAT_DEFS_HH)

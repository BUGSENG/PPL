/* Interval boundary functions.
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

#ifndef PPL_BOUNDARY_DEFS_HH
#define PPL_BOUNDARY_DEFS_HH 1

#include "Checked_Number_defs.hh"

namespace Parma_Polyhedra_Library {

namespace Boundary_NS {

/*! \if Include_Implementation_Details
  \brief
  Selects a Boolean endpoint property and its default/unsupported values.

  @satisfies PPL-SPEC-000661

  \endif
*/
struct Property {
  /*! \brief Identifies the independent special-value and openness properties.

    @satisfies PPL-SPEC-000661
  */
  enum Type {
    //! The selected side represents its natural infinity.
    SPECIAL_,
    //! The selected endpoint is excluded from the interval.
    OPEN_
  };
  //! Type used for a property answer or setter value.
  typedef bool Value;
  //! A setter without an explicit value establishes the property.
  static constexpr Value default_value = true;
  //! An unsupported property query reports false.
  static constexpr Value unsupported_value = false;
  //! Constructs a key retaining the named property type.
  /*!
    \param t
    The property key selected by this object.
  */
  /* @satisfies PPL-SPEC-000661 */
  constexpr Property(const Type t)
    : type(t) {
  }
  //! The property selected by this key.
  Type type;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Key selecting the endpoint's natural-infinity property.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/* @satisfies PPL-SPEC-000661 */
inline constexpr Property SPECIAL(Property::SPECIAL_);
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Key selecting the endpoint-exclusion property.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/* @satisfies PPL-SPEC-000661 */
inline constexpr Property OPEN(Property::OPEN_);

/*! \if Include_Implementation_Details
  \brief
  Identifies an endpoint side using its outward rounding-direction encoding.

  @satisfies PPL-SPEC-000661

  \endif
*/
enum Boundary_Type : int {
  //! Lower endpoint, with downward outward rounding.
  LOWER = ROUND_DOWN,
  //! Upper endpoint, with upward outward rounding.
  UPPER = ROUND_UP
};

/*! \if Include_Implementation_Details
  \brief
  Returns the side's rounding direction, optionally requesting a strict
  relation.

  This constructs a Rounding_Dir value; it does not change the FPU mode.

  @satisfies PPL-SPEC-000661

  \endif

  \param t
  The lower or upper endpoint side selected by the operation.
  \param check
  Whether the strict relation must be checked.
  \return
  The side's rounding direction, optionally requesting a strict relation.
*/
constexpr Rounding_Dir
round_dir_check(const Boundary_Type t, const bool check = false) {
  if (check) {
    return static_cast<Rounding_Dir>(t) | ROUND_STRICT_RELATION;
  }
  else {
    return static_cast<Rounding_Dir>(t);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Marks the selected side as its natural metadata infinity.

  Requires stored special endpoints. The numerical payload is left inactive
  and unchanged; the return is V_EQ.

  @satisfies PPL-SPEC-001079

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param info
  The metadata associated with the source endpoint.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename T, typename Info>
inline Result
special_set_boundary_infinity(const Boundary_Type type, T&, Info& info) {
  PPL_ASSERT(Info::store_special);
  info.set_boundary_property(type, SPECIAL);
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Tests whether a metadata-infinite endpoint excludes infinity.

  The answer is determined by the carrier policy, without reading a payload.

  @satisfies PPL-SPEC-001078

  \endif

  \return
  \c true if a metadata-infinite endpoint excludes infinity; \c false
  otherwise.
*/
template <typename T, typename Info>
inline bool
special_is_open(const Boundary_Type, const T&, const Info&) {
  return !Info::may_contain_infinity;
}

/*! \if Include_Implementation_Details
  \brief
  Tests the openness of an admitted normal endpoint.

  Use stored OPEN when supported. Otherwise only a natural scalar infinity
  excluded from the carrier is open; a stored-special encoding is not
  inspected through this normal-payload path.

  @satisfies PPL-SPEC-001078

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  \c true if the admitted normal endpoint is open; \c false otherwise.
*/
template <typename T, typename Info>
inline bool
normal_is_open(const Boundary_Type type, const T& x, const Info& info) {
  if constexpr (Info::store_open) {
    return info.get_boundary_property(type, OPEN);
  }
  else {
    return !Info::store_special && !Info::may_contain_infinity
      && normal_is_boundary_infinity(type, x, info);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Tests endpoint exclusion using stored or inferred openness.

  When OPEN is not stored, only the side's natural infinity can be open,
  and only when the carrier excludes infinity.

  @satisfies PPL-SPEC-001078

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  \c true if the value is open; \c false otherwise.
*/
template <typename T, typename Info>
inline bool
is_open(const Boundary_Type type, const T& x, const Info& info) {
  if constexpr (Info::store_open) {
    return info.get_boundary_property(type, OPEN);
  }
  else {
    return !Info::may_contain_infinity
      && is_boundary_infinity(type, x, info);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Assigns the selected side's outward domain extremum.

  Prefer metadata infinity when available. Otherwise assign the matching
  signed infinity inward, allowing a bounded scalar's finite limit.
  An exactly represented infinity is marked open when the carrier excludes
  it. Existing selected properties are retained unless explicitly set.

  @satisfies PPL-SPEC-001079

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename T, typename Info>
inline Result
set_unbounded(const Boundary_Type type, T& x, Info& info) {
  static_assert(Info::store_special
                || std::numeric_limits<T>::is_bounded
                || std::numeric_limits<T>::has_infinity,
                "unbounded is not representable");
  Result r{};
  if constexpr (Info::store_special) {
    r = special_set_boundary_infinity(type, x, info);
  }
  else if (type == LOWER) {
    r = assign_r(x, MINUS_INFINITY, ROUND_UP);
  }
  else {
    r = assign_r(x, PLUS_INFINITY, ROUND_DOWN);
  }
  if ((result_relation(r) == VR_EQ) && !Info::may_contain_infinity) {
    info.set_boundary_property(type, OPEN);
  }
  return r;
}

/*! \if Include_Implementation_Details
  \brief
  Assigns negative infinity with the selected endpoint direction.

  An open request requires LOWER; a closed request requires a carrier
  admitting infinity. A metadata encoding requires LOWER. The assignment
  must be representable. Requested or inexact exclusion sets OPEN, but a
  false request does not clear an already-open endpoint.

  @satisfies PPL-SPEC-001079

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \param open
  Whether the endpoint is excluded.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename T, typename Info>
inline Result
set_minus_infinity(const Boundary_Type type, T& x, Info& info, bool open = false) {
  if (open) {
    PPL_ASSERT(type == LOWER);
  }
  else {
    PPL_ASSERT(Info::may_contain_infinity);
  }
  Result r;
  if constexpr (Info::store_special) {
    PPL_ASSERT(type == LOWER);
    r = special_set_boundary_infinity(type, x, info);
  }
  else {
    r = assign_r(x, MINUS_INFINITY, round_dir_check(type));
    PPL_ASSERT(result_representable(r));
  }
  if (open || (result_relation(r) != VR_EQ)) {
    info.set_boundary_property(type, OPEN);
  }
  return r;
}

/*! \if Include_Implementation_Details
  \brief
  Assigns positive infinity with the selected endpoint direction.

  An open request requires UPPER; a closed request requires a carrier
  admitting infinity. A metadata encoding requires UPPER. The assignment
  must be representable. Requested or inexact exclusion sets OPEN, but a
  false request does not clear an already-open endpoint.

  @satisfies PPL-SPEC-001079

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \param open
  Whether the endpoint is excluded.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename T, typename Info>
inline Result
set_plus_infinity(const Boundary_Type type, T& x, Info& info, bool open = false) {
  if (open) {
    PPL_ASSERT(type == UPPER);
  }
  else {
    PPL_ASSERT(Info::may_contain_infinity);
  }
  Result r;
  if constexpr (Info::store_special) {
    PPL_ASSERT(type == UPPER);
    r = special_set_boundary_infinity(type, x, info);
  }
  else {
    r = assign_r(x, PLUS_INFINITY, round_dir_check(type));
    PPL_ASSERT(result_representable(r));
  }
  if (open || (result_relation(r) != VR_EQ)) {
    info.set_boundary_property(type, OPEN);
  }
  return r;
}

/*! \if Include_Implementation_Details
  \brief
  Assigns the natural infinity of the selected side.

  Use the metadata flag when supported, otherwise the side-directed scalar
  assignment. Requires representability and either an open request or an
  infinity-admitting carrier. A false request does not clear existing OPEN.

  @satisfies PPL-SPEC-001079

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \param open
  Whether the endpoint is excluded.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename T, typename Info>
inline Result
set_boundary_infinity(const Boundary_Type type, T& x, Info& info,
                      const bool open = false) {
  PPL_ASSERT(open || Info::may_contain_infinity);
  Result r{};
  if constexpr (Info::store_special) {
    r = special_set_boundary_infinity(type, x, info);
  }
  else if (type == LOWER) {
    r = assign_r(x, MINUS_INFINITY, round_dir_check(type));
  }
  else {
    r = assign_r(x, PLUS_INFINITY, round_dir_check(type));
  }
  PPL_ASSERT(result_representable(r));
  if (open) {
    info.set_boundary_property(type, OPEN);
  }
  return r;
}

/*! \if Include_Implementation_Details
  \brief
  Tests whether a lower endpoint is the minimum of its declared domain.

  The minimum may be metadata infinity, numerical infinity, or a finite
  scalar limit. An unbounded finite-only scalar domain has no such minimum.

  @satisfies PPL-SPEC-001077

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  \c true if a lower endpoint is the minimum of its declared domain; \c
  false otherwise.
*/
template <typename T, typename Info>
inline bool
is_domain_inf(const Boundary_Type type, const T& x, const Info& info) {
  if (Info::store_special && (type == LOWER)) {
    return info.get_boundary_property(type, SPECIAL);
  }
  else if constexpr (std::numeric_limits<T>::has_infinity) {
    return Parma_Polyhedra_Library::is_minus_infinity(x);
  }
  else if constexpr (std::numeric_limits<T>::is_bounded) {
    return x == std::numeric_limits<T>::min();
  }
  else {
    return false;
  }
}

/*! \if Include_Implementation_Details
  \brief
  Tests whether an upper endpoint is the maximum of its declared domain.

  The maximum may be metadata infinity, numerical infinity, or a finite
  scalar limit. An unbounded finite-only scalar domain has no such maximum.

  @satisfies PPL-SPEC-001077

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  \c true if an upper endpoint is the maximum of its declared domain; \c
  false otherwise.
*/
template <typename T, typename Info>
inline bool
is_domain_sup(const Boundary_Type type, const T& x, const Info& info) {
  if (Info::store_special && (type == UPPER)) {
    return info.get_boundary_property(type, SPECIAL);
  }
  else if constexpr (std::numeric_limits<T>::has_infinity) {
    return Parma_Polyhedra_Library::is_plus_infinity(x);
  }
  else if constexpr (std::numeric_limits<T>::is_bounded) {
      return x == std::numeric_limits<T>::max();
  }
  else {
    return false;
  }
}

/*! \if Include_Implementation_Details
  \brief
  Recognizes the selected side's natural numerical infinity.

  Requires an admitted normal payload; metadata SPECIAL is not consulted.

  @satisfies PPL-SPEC-001077

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \return
  \c true if the value is the selected side's natural infinity; \c false
  otherwise.
*/
template <typename T, typename Info>
inline bool
normal_is_boundary_infinity(const Boundary_Type type, const T& x, const Info&) {
  if constexpr (!std::numeric_limits<T>::has_infinity) {
    return false;
  }
  else {
    if (type == LOWER) {
      return Parma_Polyhedra_Library::is_minus_infinity(x);
    }
    else {
      return Parma_Polyhedra_Library::is_plus_infinity(x);
    }
  }
}

/*! \if Include_Implementation_Details
  \brief
  Recognizes the natural infinity of the selected endpoint side.

  SPECIAL denotes negative infinity for LOWER and positive infinity for
  UPPER. Its scalar payload is inactive and need not be read.

  @satisfies PPL-SPEC-001077

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  \c true if the value is boundary infinity; \c false otherwise.
*/
template <typename T, typename Info>
inline bool
is_boundary_infinity(const Boundary_Type type, const T& x, const Info& info) {
  if constexpr (Info::store_special) {
    return info.get_boundary_property(type, SPECIAL);
  }
  else {
    return normal_is_boundary_infinity(type, x, info);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Recognizes the opposite numerical infinity when the carrier admits it.

  The reverse infinity is positive on LOWER and negative on UPPER.

  @satisfies PPL-SPEC-001077

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \return
  \c true if the value is the opposite side's infinity; \c false otherwise.
*/
template <typename T, typename Info>
inline bool
normal_is_reverse_infinity(const Boundary_Type type, const T& x, const Info&) {
  if constexpr (!Info::may_contain_infinity) {
    return false;
  }
  else if (type == LOWER) {
    return Parma_Polyhedra_Library::is_plus_infinity(x);
  }
  else {
    return Parma_Polyhedra_Library::is_minus_infinity(x);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Recognizes negative infinity in either side's admitted representation.

  A natural metadata infinity is classified without reading its payload.

  @satisfies PPL-SPEC-001077

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  \c true if the value is minus infinity; \c false otherwise.
*/
template <typename T, typename Info>
inline bool
is_minus_infinity(const Boundary_Type type, const T& x, const Info& info) {
  if (type == LOWER) {
    if constexpr (Info::store_special) {
      return info.get_boundary_property(type, SPECIAL);
    }
    else {
      return normal_is_boundary_infinity(type, x, info);
    }
  }
  else {
    return !Info::store_special && normal_is_reverse_infinity(type, x, info);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Recognizes positive infinity in either side's admitted representation.

  A natural metadata infinity is classified without reading its payload.

  @satisfies PPL-SPEC-001077

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  \c true if the value is plus infinity; \c false otherwise.
*/
template <typename T, typename Info>
inline bool
is_plus_infinity(const Boundary_Type type, const T& x, const Info& info) {
  if (type == UPPER) {
    if constexpr (Info::store_special) {
      return info.get_boundary_property(type, SPECIAL);
    }
    else {
      return normal_is_boundary_infinity(type, x, info);
    }
  }
  else {
    return !Info::store_special && normal_is_reverse_infinity(type, x, info);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Tests for the numerical infinity opposite to the selected side.

  The carrier must admit infinity as an element for such a value to exist.

  @satisfies PPL-SPEC-001077

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  \c true if the value is reverse infinity; \c false otherwise.
*/
template <typename T, typename Info>
inline bool
is_reverse_infinity(const Boundary_Type type, const T& x, const Info& info) {
  return normal_is_reverse_infinity(type, x, info);
}

/*! \if Include_Implementation_Details
  \brief
  Returns -1 or +1 for an infinite endpoint, and zero for a finite one.

  The side determines the sign of a metadata SPECIAL endpoint.

  @satisfies PPL-SPEC-001077

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  -1 or +1 for an infinite endpoint, and zero for a finite one.
*/
template <typename T, typename Info>
inline int
infinity_sign(const Boundary_Type type, const T& x, const Info& info) {
  if (is_boundary_infinity(type, x, info)) {
    return (type == LOWER) ? -1 : 1;
  }
  else if (is_reverse_infinity(type, x, info)) {
    return (type == UPPER) ? -1 : 1;
  }
  else {
    return 0;
  }
}

/*! \if Include_Implementation_Details
  \brief
  Tests whether the side's natural infinity is included.

  Requires a natural infinite encoding, an infinity-admitting carrier and
  a false OPEN query.

  @satisfies PPL-SPEC-001078

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  \c true if the side's natural infinity is included; \c false otherwise.
*/
template <typename T, typename Info>
inline bool
is_boundary_infinity_closed(const Boundary_Type type, const T& x, const Info& info) {
  return Info::may_contain_infinity
    && !info.get_boundary_property(type, OPEN)
    && is_boundary_infinity(type, x, info);
}

/*! \if Include_Implementation_Details
  \brief Reports whether a natural infinite endpoint excludes infinity.

  Infinity is excluded when the carrier omits it or the selected side stores
  an OPEN property.  This query uses only metadata and does not read an
  inactive scalar payload.

  @satisfies PPL-SPEC-001078
  @satisfies PPL-SPEC-001083
  @satisfies PPL-SPEC-001084

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param info
  The metadata associated with the source endpoint.
  \return
  \c true if the natural infinite endpoint excludes infinity; \c false
  otherwise.
*/
template <typename Info>
inline bool
boundary_infinity_is_open(const Boundary_Type type, const Info& info) {
  return !Info::may_contain_infinity
    || info.get_boundary_property(type, OPEN);
}

/*! \if Include_Implementation_Details
  \brief
  Returns the numerical sign of the endpoint, independently of openness.

  A metadata infinity has its side's sign without reading the inactive
  payload. Normal endpoints use their scalar sign, including numerical
  zero for either signed scalar zero.

  @satisfies PPL-SPEC-001080

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  The numerical sign of the endpoint, independently of openness.
*/
template <typename T, typename Info>
inline int
sgn_b(const Boundary_Type type, const T& x, const Info& info) {
  if (info.get_boundary_property(type, SPECIAL)) {
    return (type == LOWER) ? -1 : 1;
  }
  else {
    return Parma_Polyhedra_Library::sgn(x);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Tests equality of boundary cuts, including endpoint inclusion.

  At an equal numerical value, an open upper cut precedes a closed cut,
  which precedes an open lower cut. Closed lower and upper cuts coincide.
  Infinity classification is performed before comparing active payloads.

  @satisfies PPL-SPEC-001081

  \endif

  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \return
  \c true if the first operand is equal to the second; \c false otherwise.
*/
template <typename T1, typename Info1, typename T2, typename Info2>
inline bool
eq(const Boundary_Type type1, const T1& x1, const Info1& info1,
   const Boundary_Type type2, const T2& x2, const Info2& info2) {
  if (type1 == type2) {
    if (is_open(type1, x1, info1)
        != is_open(type2, x2, info2)) {
      return false;
    }
  }
  else if (is_open(type1, x1, info1)
           || is_open(type2, x2, info2)) {
    return false;
  }
  else {
    // Both bounds are closed, so differing boundary sides need no openness adjustment.
  }
  if (is_minus_infinity(type1, x1, info1)) {
    return is_minus_infinity(type2, x2, info2);
  }
  else if (is_plus_infinity(type1, x1, info1)) {
    return is_plus_infinity(type2, x2, info2);
  }
  else if (is_minus_infinity(type2, x2, info2)
           || is_plus_infinity(type2, x2, info2)) {
    return false;
  }
  else {
    return equal(x1, x2);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Orders boundary cuts by numerical value and endpoint inclusion.

  At an equal value the order is open upper, closed, open lower.
  This can require a non-strict scalar comparison for a strict cut
  comparison. Metadata infinities are ordered without reading a payload.

  @satisfies PPL-SPEC-001081

  \endif

  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \return
  \c true if the first operand is less than the second; \c false otherwise.
*/
template <typename T1, typename Info1, typename T2, typename Info2>
inline bool
lt(const Boundary_Type type1, const T1& x1, const Info1& info1,
   const Boundary_Type type2, const T2& x2, const Info2& info2) {
  // Endpoint inclusion can make a strict cut test use a non-strict value test.
  if (is_open(type1, x1, info1)) {
    if ((type1 == UPPER)
        && ((type2 == LOWER)
            || !is_open(type2, x2, info2))) {
      goto le;
    }
  }
  else if ((type2 == LOWER)
           && is_open(type2, x2, info2)) {
  le:
    if (is_minus_infinity(type1, x1, info1)
        || is_plus_infinity(type2, x2, info2)) {
      return true;
    }
    if (is_plus_infinity(type1, x1, info1)
        || is_minus_infinity(type2, x2, info2)) {
      return false;
    }
    else {
      return less_or_equal(x1, x2);
    }
  }
  else {
    // This openness combination uses the strict value comparison below.
  }
  if (is_plus_infinity(type1, x1, info1)
      || is_minus_infinity(type2, x2, info2)) {
    return false;
  }
  if (is_minus_infinity(type1, x1, info1)
      || is_plus_infinity(type2, x2, info2)) {
    return true;
  }
  else {
    return less_than(x1, x2);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Tests whether the first cut follows the second in cut order.

  This is the converse of lt(), including its endpoint-inclusion ordering.

  @satisfies PPL-SPEC-001081

  \endif

  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \return
  \c true if the first cut follows the second in cut order; \c false
  otherwise.
*/
template <typename T1, typename Info1, typename T2, typename Info2>
inline bool
gt(const Boundary_Type type1, const T1& x1, const Info1& info1,
   const Boundary_Type type2, const T2& x2, const Info2& info2) {
  return lt(type2, x2, info2, type1, x1, info1);
}

/*! \if Include_Implementation_Details
  \brief
  Tests whether the first cut precedes or equals the second.

  Closed lower and upper cuts at the same numerical value compare equal.

  @satisfies PPL-SPEC-001081

  \endif

  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \return
  \c true if the first operand is less than or equal to the second; \c false
  otherwise.
*/
template <typename T1, typename Info1, typename T2, typename Info2>
inline bool
le(const Boundary_Type type1, const T1& x1, const Info1& info1,
   const Boundary_Type type2, const T2& x2, const Info2& info2) {
  return !gt(type1, x1, info1, type2, x2, info2);
}

/*! \if Include_Implementation_Details
  \brief
  Tests whether the first cut follows or equals the second.

  Closed lower and upper cuts at the same numerical value compare equal.

  @satisfies PPL-SPEC-001081

  \endif

  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \return
  \c true if the first cut follows or equals the second; \c false otherwise.
*/
template <typename T1, typename Info1, typename T2, typename Info2>
inline bool
ge(const Boundary_Type type1, const T1& x1, const Info1& info1,
   const Boundary_Type type2, const T2& x2, const Info2& info2) {
  return !lt(type1, x1, info1, type2, x2, info2);
}

/*! \if Include_Implementation_Details
  \brief
  Integrates a side-consistent numerical result into endpoint metadata.

  Strict outward relations require OPEN. A natural infinity can become
  metadata SPECIAL, in which case the return is V_EQ; otherwise the result
  is its relation/class projection. Existing true properties are retained.
  The payload is unchanged. NaN and contradictory rounding directions are
  not admissible endpoint results.

  @satisfies PPL-SPEC-001082

  \endif

  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \param open
  Whether the endpoint is excluded.
  \param r
  The arithmetic result or relation flags to inspect.
  \return
  Strict outward relations require OPEN. A natural infinity can become
  metadata SPECIAL, in which case the return is V_EQ; otherwise the result
  is its relation/class projection. Existing true properties are retained.
  The payload is unchanged. NaN and contradictory rounding directions are
  not admissible endpoint results.
*/
template <typename T, typename Info>
inline Result
adjust_boundary(const Boundary_Type type, T& x, Info& info,
                bool open, Result r) {
  // Keep both store_special tests below as ordinary constant conditions:
  // making both constexpr regresses GCC 14 i686 interval code generation.
  // Convert directed arithmetic outcomes into cut metadata. Inexact
  // outward results exclude the unattainable endpoint; infinities must use
  // the representation supported by the destination policy.
  r = result_relation_class(r);
  if (type == LOWER) {
    switch (static_cast<unsigned>(r)) {
    case V_GT_MINUS_INFINITY:
      open = true;
      FALLTHROUGH;
      // Fall through.
    case static_cast<Result>(V_GE | static_cast<unsigned>(VC_MINUS_INFINITY)):
    case V_EQ_MINUS_INFINITY:
      if (open) {
        info.set_boundary_property(type, OPEN);
      }
      if (!Info::store_special) {
        return r;
      }
      return special_set_boundary_infinity(type, x, info);
    case V_EQ_PLUS_INFINITY:
      PPL_ASSERT(!Info::store_special && Info::may_contain_infinity);
      if (open) {
        info.set_boundary_property(type, OPEN);
      }
      return r;
    case V_GT:
      open = true;
      FALLTHROUGH;
      // Fall through.
    case V_GE:
    case V_EQ:
      if (open) {
        info.set_boundary_property(type, OPEN);
      }
      return r;
    default:
      PPL_UNREACHABLE;
    }
  }
  else {
    switch (static_cast<unsigned>(r)) {
    case V_LT_PLUS_INFINITY:
      open = true;
      FALLTHROUGH;
      // Fall through.
    case static_cast<Result>(V_LE | static_cast<unsigned>(VC_PLUS_INFINITY)):
    case V_EQ_PLUS_INFINITY:
      if (open) {
        info.set_boundary_property(type, OPEN);
      }
      if (!Info::store_special) {
        return r;
      }
      return special_set_boundary_infinity(type, x, info);
    case V_EQ_MINUS_INFINITY:
      PPL_ASSERT(!Info::store_special && Info::may_contain_infinity);
      if (open) {
        info.set_boundary_property(type, OPEN);
      }
      return r;
    case V_LT:
      open = true;
      FALLTHROUGH;
      // Fall through-
    case V_LE:
    case V_EQ:
      if (open) {
        info.set_boundary_property(type, OPEN);
      }
      return r;
    default:
      PPL_UNREACHABLE;
    }
  }
}

/*! \if Include_Implementation_Details
  \brief Forms an opposite-side cut with reversed endpoint inclusion.

  A metadata-special source uses both its carrier policy and stored openness
  to determine inclusion.  The resulting infinity and membership must be
  representable by the receiving profile.

  @satisfies PPL-SPEC-001084

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T, typename Info>
inline Result
complement(const Boundary_Type to_type, To& to, To_Info& to_info,
           const Boundary_Type type, const T& x, const Info& info) {
  PPL_ASSERT(to_type != type);
  bool should_shrink;
  if (info.get_boundary_property(type, SPECIAL)) {
    should_shrink = !boundary_infinity_is_open(type, info);
    if (type == LOWER) {
      return set_minus_infinity(to_type, to, to_info, should_shrink);
    }
    else {
      return set_plus_infinity(to_type, to, to_info, should_shrink);
    }
  }
  should_shrink = !normal_is_open(type, x, info);
  bool check = (To_Info::check_inexact || (!should_shrink && To_Info::store_open));
  Result r = assign_r(to, x, round_dir_check(to_type, check));
  return adjust_boundary(to_type, to, to_info, should_shrink, r);
}

/*! \if Include_Implementation_Details
  \brief Converts a source cut to the same receiving side.

  A metadata-special source retains its infinity-membership distinction.
  A true \p should_shrink additionally requests an open result.  Destination
  properties must be clear or compatible with the requested cut.

  @satisfies PPL-SPEC-001083

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \param should_shrink
  Whether unused storage should be released.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T, typename Info>
inline Result
assign(const Boundary_Type to_type, To& to, To_Info& to_info,
       const Boundary_Type type, const T& x, const Info& info,
       bool should_shrink = false) {
  PPL_ASSERT(to_type == type);
  if (info.get_boundary_property(type, SPECIAL)) {
    should_shrink = (should_shrink || boundary_infinity_is_open(type, info));
    return set_boundary_infinity(to_type, to, to_info, should_shrink);
  }
  should_shrink = (should_shrink || normal_is_open(type, x, info));
  const bool check
    = (To_Info::check_inexact || (!should_shrink && To_Info::store_open));
  const Result r = assign_r(to, x, round_dir_check(to_type, check));
  return adjust_boundary(to_type, to, to_info, should_shrink, r);
}

/*! \if Include_Implementation_Details
  \brief Replaces the receiving cut when the source cut is smaller.

  The source information type must support independent value copying.  The
  selected source metadata is copied before clearing destination properties,
  preserving its entry meaning when the information objects overlap.

  @satisfies PPL-SPEC-001085

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T, typename Info>
inline Result
min_assign(const Boundary_Type to_type, To& to, To_Info& to_info,
           const Boundary_Type type, const T& x, const Info& info) {
  if (lt(type, x, info, to_type, to, to_info)) {
    const Info source_info(info);
    to_info.clear_boundary_properties(to_type);
    return assign(to_type, to, to_info, type, x, source_info);
  }
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Assigns an outward representation of the smaller of two source cuts.

  Equality selects the second source. The selected source side must match
  the destination. Destination properties must be clear or compatible;
  source entry properties must survive that preparation when storage aliases.

  @satisfies PPL-SPEC-001085

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T1, typename Info1, typename T2, typename Info2>
inline Result
min_assign(const Boundary_Type to_type, To& to, To_Info& to_info,
           const Boundary_Type type1, const T1& x1, const Info1& info1,
           const Boundary_Type type2, const T2& x2, const Info2& info2) {
  if (lt(type1, x1, info1, type2, x2, info2)) {
    return assign(to_type, to, to_info, type1, x1, info1);
  }
  else {
    return assign(to_type, to, to_info, type2, x2, info2);
  }
}

/*! \if Include_Implementation_Details
  \brief Replaces the receiving cut when the source cut is larger.

  The source information type must support independent value copying.  The
  selected source metadata is copied before clearing destination properties,
  preserving its entry meaning when the information objects overlap.

  @satisfies PPL-SPEC-001085

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T, typename Info>
inline Result
max_assign(const Boundary_Type to_type, To& to, To_Info& to_info,
           const Boundary_Type type, const T& x, const Info& info) {
  if (gt(type, x, info, to_type, to, to_info)) {
    const Info source_info(info);
    to_info.clear_boundary_properties(to_type);
    return assign(to_type, to, to_info, type, x, source_info);
  }
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Assigns an outward representation of the larger of two source cuts.

  Equality selects the second source. The selected source side must match
  the destination. Destination properties must be clear or compatible;
  source entry properties must survive that preparation when storage aliases.

  @satisfies PPL-SPEC-001085

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T1, typename Info1, typename T2, typename Info2>
inline Result
max_assign(const Boundary_Type to_type, To& to, To_Info& to_info,
           const Boundary_Type type1, const T1& x1, const Info1& info1,
           const Boundary_Type type2, const T2& x2, const Info2& info2) {
  if (gt(type1, x1, info1, type2, x2, info2)) {
    return assign(to_type, to, to_info, type1, x1, info1);
  }
  else {
    return assign(to_type, to, to_info, type2, x2, info2);
  }
}

/*! \if Include_Implementation_Details
  \brief Negates a source cut onto the opposite side.

  Endpoint inclusion is preserved, including the stored openness of a
  metadata-special source.  The resulting infinity and membership must be
  representable by the receiving profile.

  @satisfies PPL-SPEC-001084

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T, typename Info>
inline Result
neg_assign(const Boundary_Type to_type, To& to, To_Info& to_info,
           const Boundary_Type type, const T& x, const Info& info) {
  PPL_ASSERT(to_type != type);
  bool should_shrink;
  if (info.get_boundary_property(type, SPECIAL)) {
    should_shrink = boundary_infinity_is_open(type, info);
    return set_boundary_infinity(to_type, to, to_info, should_shrink);
  }
  should_shrink = normal_is_open(type, x, info);
  bool check = (To_Info::check_inexact || (!should_shrink && To_Info::store_open));
  Result r = neg_assign_r(to, x, round_dir_check(to_type, check));
  return adjust_boundary(to_type, to, to_info, should_shrink, r);
}

/*! \if Include_Implementation_Details
  \brief
  Forms an outward endpoint candidate for a sum of selected source cuts.

  Source sides must agree and select the required extremum. Finite
  candidates exclude the endpoint if either source excludes it. A natural
  infinite result is included when an applicable infinite source includes
  it. The owning interval must resolve indeterminate extended arithmetic.

  @satisfies PPL-SPEC-001086

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T1, typename Info1, typename T2, typename Info2>
inline Result
add_assign(const Boundary_Type to_type, To& to, To_Info& to_info,
           const Boundary_Type type1, const T1& x1, const Info1& info1,
           const Boundary_Type type2, const T2& x2, const Info2& info2) {
  PPL_ASSERT(type1 == type2);
  bool should_shrink;
  if (is_boundary_infinity(type1, x1, info1)) {
    should_shrink = (boundary_infinity_is_open(type1, info1)
                     && !is_boundary_infinity_closed(type2, x2, info2));
    return set_boundary_infinity(to_type, to, to_info, should_shrink);
  }
  else if (is_boundary_infinity(type2, x2, info2)) {
    should_shrink = (boundary_infinity_is_open(type2, info2)
                     && !is_boundary_infinity_closed(type1, x1, info1));
    return set_boundary_infinity(to_type, to, to_info, should_shrink);
  }
  else {
    // Neither operand is a boundary infinity; use the checked addition below.
  }
  should_shrink = (normal_is_open(type1, x1, info1)
                   || normal_is_open(type2, x2, info2));
  bool check = (To_Info::check_inexact || (!should_shrink && To_Info::store_open));
  // Keep checked policy dispatch. These tests recognize the interval-side
  // infinity, not every special value a boundary type/policy can encode.
  // Native floating and finite-only GMP policies eliminate the generic
  // extended checks already; bypassing the wrapper for other policies also
  // requires preserving their special values, overflow rules and aliases.
  Result r = add_assign_r(to, x1, x2, round_dir_check(to_type, check));
  return adjust_boundary(to_type, to, to_info, should_shrink, r);
}

/*! \if Include_Implementation_Details
  \brief
  Forms an outward endpoint candidate for a difference of selected cuts.

  Source sides must differ and select the required extremum. Finite
  candidates retain source exclusion; natural infinities retain the
  applicable infinity membership. The owning interval resolves
  indeterminate extended arithmetic before choosing this operation.

  @satisfies PPL-SPEC-001086

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T1, typename Info1, typename T2, typename Info2>
inline Result
sub_assign(const Boundary_Type to_type, To& to, To_Info& to_info,
           const Boundary_Type type1, const T1& x1, const Info1& info1,
           const Boundary_Type type2, const T2& x2, const Info2& info2) {
  PPL_ASSERT(type1 != type2);
  bool should_shrink;
  if (is_boundary_infinity(type1, x1, info1)) {
    should_shrink = (boundary_infinity_is_open(type1, info1)
                     && !is_boundary_infinity_closed(type2, x2, info2));
    return set_boundary_infinity(to_type, to, to_info, should_shrink);
  }
  else if (is_boundary_infinity(type2, x2, info2)) {
    should_shrink = (boundary_infinity_is_open(type2, info2)
                     && !is_boundary_infinity_closed(type1, x1, info1));
    return set_boundary_infinity(to_type, to, to_info, should_shrink);
  }
  else {
    // Neither operand is a boundary infinity; use the checked subtraction below.
  }
  should_shrink = (normal_is_open(type1, x1, info1)
                   || normal_is_open(type2, x2, info2));
  bool check = (To_Info::check_inexact || (!should_shrink && To_Info::store_open));
  // Preserve checked policy dispatch, as for addition above.
  Result r = sub_assign_r(to, x1, x2, round_dir_check(to_type, check));
  return adjust_boundary(to_type, to, to_info, should_shrink, r);
}

/*! \if Include_Implementation_Details
  \brief
  Forms an outward product candidate for selected nonzero endpoint values.

  The caller selects corners and a receiving side matching the product's
  extremum and infinity sign. Finite candidates retain either source's
  exclusion. Zero and indeterminate infinite products are handled by the
  owning interval or mul_assign_z(), not by this nonzero kernel.

  @satisfies PPL-SPEC-001087

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T1, typename Info1, typename T2, typename Info2>
inline Result
mul_assign(const Boundary_Type to_type, To& to, To_Info& to_info,
           const Boundary_Type type1, const T1& x1, const Info1& info1,
           const Boundary_Type type2, const T2& x2, const Info2& info2) {
  bool should_shrink;
  if (is_boundary_infinity(type1, x1, info1)) {
    should_shrink = (boundary_infinity_is_open(type1, info1)
                     && !is_boundary_infinity_closed(type2, x2, info2));
    return set_boundary_infinity(to_type, to, to_info, should_shrink);
  }
  else if (is_boundary_infinity(type2, x2, info2)) {
    should_shrink = (boundary_infinity_is_open(type2, info2)
                     && !is_boundary_infinity_closed(type1, x1, info1));
    return set_boundary_infinity(to_type, to, to_info, should_shrink);
  }
  else {
    // Neither operand is a boundary infinity; use the checked multiplication below.
  }
  should_shrink = (normal_is_open(type1, x1, info1)
                   || normal_is_open(type2, x2, info2));
  bool check = (To_Info::check_inexact || (!should_shrink && To_Info::store_open));
  PPL_ASSERT(x1 != Constant<0>::value && x2 != Constant<0>::value);
  // Preserve checked policy dispatch, as for addition above.
  Result r = mul_assign_r(to, x1, x2, round_dir_check(to_type, check));
  return adjust_boundary(to_type, to, to_info, should_shrink, r);
}

/*! \if Include_Implementation_Details
  \brief
  Assigns an outward zero candidate with the requested endpoint exclusion.

  Numerical assignment and adjust_boundary() preserve any required
  rounding exclusion and existing compatible destination properties.

  @satisfies PPL-SPEC-001087

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param should_shrink
  Whether unused storage should be released.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info>
inline Result
set_zero(const Boundary_Type to_type, To& to, To_Info& to_info, bool should_shrink) {
  bool check = (To_Info::check_inexact || (!should_shrink && To_Info::store_open));
  Result r = assign_r(to, Constant<0>::value, round_dir_check(to_type, check));
  return adjust_boundary(to_type, to, to_info, should_shrink, r);
}

/*! \if Include_Implementation_Details
  \brief
  Forms a product candidate while accounting for attainable zero endpoints.

  The supplied signs must classify the source entry values correctly.
  A zero endpoint remains attainable when either selected zero endpoint
  is included, even if its partner is open or unbounded. Metadata-infinite
  payloads are not read by these zero branches.

  @satisfies PPL-SPEC-001087

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param x1s
  The values of the first source expression.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \param x2s
  The values of the second source expression.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T1, typename Info1, typename T2, typename Info2>
inline Result
mul_assign_z(const Boundary_Type to_type, To& to, To_Info& to_info,
             const Boundary_Type type1, const T1& x1, const Info1& info1, int x1s,
             const Boundary_Type type2, const T2& x2, const Info2& info2, int x2s) {
  bool should_shrink;
  if (x1s != 0) {
    if (x2s != 0) {
      return mul_assign(to_type, to, to_info,
                        type1, x1, info1,
                        type2, x2, info2);
    }
    else {
      should_shrink = info2.get_boundary_property(type2, OPEN);
    }
  }
  else {
    should_shrink = (info1.get_boundary_property(type1, OPEN)
                     && ((x2s != 0) || info2.get_boundary_property(type2, OPEN)));
  }
  return set_zero(to_type, to, to_info, should_shrink);
}

/*! \if Include_Implementation_Details
  \brief
  Forms an outward quotient candidate for selected nonzero endpoint values.

  The caller selects the denominator sign and receiving side. An infinite
  numerator retains its infinity membership; an infinite denominator gives
  a zero candidate with its exclusion. Indeterminate infinite quotients
  are resolved by the owning interval before selecting this operation.

  @satisfies PPL-SPEC-001088

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T1, typename Info1, typename T2, typename Info2>
inline Result
div_assign(const Boundary_Type to_type, To& to, To_Info& to_info,
           const Boundary_Type type1, const T1& x1, const Info1& info1,
           const Boundary_Type type2, const T2& x2, const Info2& info2) {
  bool should_shrink;
  if (is_boundary_infinity(type1, x1, info1)) {
    should_shrink = boundary_infinity_is_open(type1, info1);
    return set_boundary_infinity(to_type, to, to_info, should_shrink);
  }
  else if (is_boundary_infinity(type2, x2, info2)) {
    should_shrink = boundary_infinity_is_open(type2, info2);
    return set_zero(to_type, to, to_info, should_shrink);
  }
  else {
    // Neither operand is a boundary infinity; use the checked division below.
  }
  should_shrink = (normal_is_open(type1, x1, info1)
                   || normal_is_open(type2, x2, info2));
  bool check = (To_Info::check_inexact || (!should_shrink && To_Info::store_open));
  PPL_ASSERT(x1 != Constant<0>::value && x2 != Constant<0>::value);
  // Preserve checked policy dispatch, as for addition above.
  Result r = div_assign_r(to, x1, x2, round_dir_check(to_type, check));
  return adjust_boundary(to_type, to, to_info, should_shrink, r);
}


/*! \if Include_Implementation_Details
  \brief
  Forms quotient candidates at zero endpoints without dividing by zero.

  The supplied signs must classify the source entry values correctly.
  A nonzero numerator over a zero endpoint yields an open infinity limit
  on the caller-selected side. A zero numerator yields a zero candidate,
  included when that zero or the denominator's natural infinity is included.
  These are endpoint candidates, not a definition of numerical zero/zero.

  @satisfies PPL-SPEC-001088

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type1
  The side of the first source interval endpoint.
  \param x1
  The first source endpoint value.
  \param info1
  The metadata of the first source endpoint.
  \param x1s
  The values of the first source expression.
  \param type2
  The side of the second source interval endpoint.
  \param x2
  The second source endpoint value.
  \param info2
  The metadata of the second source endpoint.
  \param x2s
  The values of the second source expression.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T1, typename Info1, typename T2, typename Info2>
inline Result
div_assign_z(const Boundary_Type to_type, To& to, To_Info& to_info,
             const Boundary_Type type1, const T1& x1, const Info1& info1, int x1s,
             const Boundary_Type type2, const T2& x2, const Info2& info2, int x2s) {
  if (x1s != 0) {
    if (x2s != 0) {
      return div_assign(to_type, to, to_info,
                        type1, x1, info1,
                        type2, x2, info2);
    }
    else {
      return set_boundary_infinity(to_type, to, to_info, true);
    }
  }
  else {
    bool should_shrink = info1.get_boundary_property(type1, OPEN)
      && !is_boundary_infinity_closed(type2, x2, info2);
    return set_zero(to_type, to, to_info, should_shrink);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Transforms a same-side cut by the nonnegative residue modulo a power of
  two.

  For finite values the scalar residue lies between zero and 2^exp,
  excluding the latter. An unbounded source retains its natural infinity
  and membership. The owning interval accounts for residue discontinuities
  and selects admitted source/destination scalar specializations.

  @satisfies PPL-SPEC-001089

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \param exp
  The exponent of the power of two.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T, typename Info>
inline Result
umod_2exp_assign(const Boundary_Type to_type, To& to, To_Info& to_info,
                 const Boundary_Type type, const T& x, const Info& info,
                 unsigned int exp) {
  PPL_ASSERT(to_type == type);
  bool should_shrink;
  if (is_boundary_infinity(type, x, info)) {
    should_shrink = boundary_infinity_is_open(type, info);
    return set_boundary_infinity(to_type, to, to_info, should_shrink);
  }
  should_shrink = normal_is_open(type, x, info);
  bool check = (To_Info::check_inexact || (!should_shrink && To_Info::store_open));
  Result r = umod_2exp_assign_r(to, x, exp, round_dir_check(to_type, check));
  return adjust_boundary(to_type, to, to_info, should_shrink, r);
}

/*! \if Include_Implementation_Details
  \brief
  Transforms a same-side cut by the centered residue modulo a power of two.

  The finite scalar residue uses the centered half-open range about zero.
  An unbounded source retains its natural infinity and membership. The
  owning interval accounts for residue discontinuities and selects admitted
  source/destination scalar specializations.

  @satisfies PPL-SPEC-001089

  \endif

  \param to_type
  The side of the destination interval endpoint.
  \param to
  The destination value, updated by the operation.
  \param to_info
  The destination endpoint metadata, updated with the value.
  \param type
  The lower or upper endpoint side selected by the operation.
  \param x
  The first input value.
  \param info
  The metadata associated with the source endpoint.
  \param exp
  The exponent of the power of two.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To, typename To_Info, typename T, typename Info>
inline Result
smod_2exp_assign(const Boundary_Type to_type, To& to, To_Info& to_info,
                 const Boundary_Type type, const T& x, const Info& info,
                 unsigned int exp) {
  PPL_ASSERT(to_type == type);
  bool should_shrink;
  if (is_boundary_infinity(type, x, info)) {
    should_shrink = boundary_infinity_is_open(type, info);
    return set_boundary_infinity(to_type, to, to_info, should_shrink);
  }
  should_shrink = normal_is_open(type, x, info);
  bool check = (To_Info::check_inexact || (!should_shrink && To_Info::store_open));
  Result r = smod_2exp_assign_r(to, x, exp, round_dir_check(to_type, check));
  return adjust_boundary(to_type, to, to_info, should_shrink, r);
}

} // namespace Boundary_NS

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_BOUNDARY_DEFS_HH)

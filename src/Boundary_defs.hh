/* Interval boundary functions.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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

#ifndef PPL_BOUNDARY_DEFS_HH
#define PPL_BOUNDARY_DEFS_HH 1

#include "Checked_Number_defs.hh"

namespace Parma_Polyhedra_Library {

namespace Boundary_NS {

/*! @satisfies PPL-SPEC-000661 Identifies endpoint properties with Boolean default and unsupported values. */
struct Property {
  enum Type {
    SPECIAL_,
    OPEN_
  };
  typedef bool Value;
  static const Value default_value = true;
  static const Value unsupported_value = false;
  constexpr Property(const Type t)
    : type(t) {
  }
  Type type;
};

inline constexpr Property SPECIAL(Property::SPECIAL_);
inline constexpr Property OPEN(Property::OPEN_);

/*! @satisfies PPL-SPEC-000661 Identifies lower and upper sides by their bound-rounding encodings. */
enum Boundary_Type : int {
  LOWER = ROUND_DOWN,
  UPPER = ROUND_UP
};

/*! @satisfies PPL-SPEC-000661 Selects the bound direction and optional strict-relation request without changing the FPU. */
inline Rounding_Dir
round_dir_check(const Boundary_Type t, const bool check = false) {
  if (check) {
    return static_cast<Rounding_Dir>(t) | ROUND_STRICT_RELATION;
  }
  else {
    return static_cast<Rounding_Dir>(t);
  }
}

/*! @satisfies PPL-SPEC-001079 */
template <typename T, typename Info>
inline Result
special_set_boundary_infinity(const Boundary_Type type, T&, Info& info) {
  PPL_ASSERT(Info::store_special);
  info.set_boundary_property(type, SPECIAL);
  return V_EQ;
}

/*! @satisfies PPL-SPEC-001078 */
template <typename T, typename Info>
inline bool
special_is_open(const Boundary_Type, const T&, const Info&) {
  return !Info::may_contain_infinity;
}

/*! @satisfies PPL-SPEC-001078 */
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

/*! @satisfies PPL-SPEC-001078 */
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

/*! @satisfies PPL-SPEC-001079 */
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

/*! @satisfies PPL-SPEC-001079 */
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

/*! @satisfies PPL-SPEC-001079 */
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

/*! @satisfies PPL-SPEC-001079 */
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

/*! @satisfies PPL-SPEC-001077 */
template <typename T, typename Info>
inline bool
is_domain_inf(const Boundary_Type type, const T& x, const Info& info) {
  if (Info::store_special && (type == LOWER)) {
    return info.get_boundary_property(type, SPECIAL);
  }
  else if (std::numeric_limits<T>::has_infinity) {
    return Parma_Polyhedra_Library::is_minus_infinity(x);
  }
  else if (std::numeric_limits<T>::is_bounded) {
    return x == std::numeric_limits<T>::min();
  }
  else {
    return false;
  }
}

/*! @satisfies PPL-SPEC-001077 */
template <typename T, typename Info>
inline bool
is_domain_sup(const Boundary_Type type, const T& x, const Info& info) {
  if (Info::store_special && (type == UPPER)) {
    return info.get_boundary_property(type, SPECIAL);
  }
  else if (std::numeric_limits<T>::has_infinity) {
    return Parma_Polyhedra_Library::is_plus_infinity(x);
  }
  else if (std::numeric_limits<T>::is_bounded) {
      return x == std::numeric_limits<T>::max();
  }
  else {
    return false;
  }
}

/*! @satisfies PPL-SPEC-001077 */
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

/*! @satisfies PPL-SPEC-001077 */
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

/*! @satisfies PPL-SPEC-001077 */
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

/*! @satisfies PPL-SPEC-001077 */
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

/*! @satisfies PPL-SPEC-001077 */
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

/*! @satisfies PPL-SPEC-001077 */
template <typename T, typename Info>
inline bool
is_reverse_infinity(const Boundary_Type type, const T& x, const Info& info) {
  return normal_is_reverse_infinity(type, x, info);
}

/*! @satisfies PPL-SPEC-001077 */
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

/*! @satisfies PPL-SPEC-001078 */
template <typename T, typename Info>
inline bool
is_boundary_infinity_closed(const Boundary_Type type, const T& x, const Info& info) {
  return Info::may_contain_infinity
    && !info.get_boundary_property(type, OPEN)
    && is_boundary_infinity(type, x, info);
}

/*! \brief Reports whether a natural infinite endpoint excludes infinity.

  Infinity is excluded when the carrier omits it or the selected side stores
  an OPEN property.  This query uses only metadata and does not read an
  inactive scalar payload.

  @satisfies PPL-SPEC-001078
  @satisfies PPL-SPEC-001083
  @satisfies PPL-SPEC-001084
*/
template <typename Info>
inline bool
boundary_infinity_is_open(const Boundary_Type type, const Info& info) {
  return !Info::may_contain_infinity
    || info.get_boundary_property(type, OPEN);
}

/*! Returns the sign of the endpoint value, independently of openness.
    A metadata-encoded infinity has its side's sign without inspecting x.
    @satisfies PPL-SPEC-001080 */
template <typename T, typename Info>
inline int
sgn_b(const Boundary_Type type, const T& x, const Info& info) {
  if (info.get_boundary_property(type, SPECIAL)) {
    return (type == LOWER) ? -1 : 1;
  }
  else {
    // The following Parma_Polyhedra_Library:: qualification is to work
    // around a bug of GCC 4.0.x.
    return Parma_Polyhedra_Library::sgn(x);
  }
}

/*! @satisfies PPL-SPEC-001081 */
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

/*! @satisfies PPL-SPEC-001081 */
template <typename T1, typename Info1, typename T2, typename Info2>
inline bool
lt(const Boundary_Type type1, const T1& x1, const Info1& info1,
   const Boundary_Type type2, const T2& x2, const Info2& info2) {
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

/*! @satisfies PPL-SPEC-001081 */
template <typename T1, typename Info1, typename T2, typename Info2>
inline bool
gt(const Boundary_Type type1, const T1& x1, const Info1& info1,
   const Boundary_Type type2, const T2& x2, const Info2& info2) {
  return lt(type2, x2, info2, type1, x1, info1);
}

/*! @satisfies PPL-SPEC-001081 */
template <typename T1, typename Info1, typename T2, typename Info2>
inline bool
le(const Boundary_Type type1, const T1& x1, const Info1& info1,
   const Boundary_Type type2, const T2& x2, const Info2& info2) {
  return !gt(type1, x1, info1, type2, x2, info2);
}

/*! @satisfies PPL-SPEC-001081 */
template <typename T1, typename Info1, typename T2, typename Info2>
inline bool
ge(const Boundary_Type type1, const T1& x1, const Info1& info1,
   const Boundary_Type type2, const T2& x2, const Info2& info2) {
  return !lt(type1, x1, info1, type2, x2, info2);
}

/*! @satisfies PPL-SPEC-001082 */
template <typename T, typename Info>
inline Result
adjust_boundary(const Boundary_Type type, T& x, Info& info,
                bool open, Result r) {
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

/*! \brief Forms an opposite-side cut with reversed endpoint inclusion.

  A metadata-special source uses both its carrier policy and stored openness
  to determine inclusion.  The resulting infinity and membership must be
  representable by the receiving profile.

  @satisfies PPL-SPEC-001084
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

/*! \brief Converts a source cut to the same receiving side.

  A metadata-special source retains its infinity-membership distinction.
  A true \p should_shrink additionally requests an open result.  Destination
  properties must be clear or compatible with the requested cut.

  @satisfies PPL-SPEC-001083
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

/*! \brief Replaces the receiving cut when the source cut is smaller.

  The source information type must support independent value copying.  The
  selected source metadata is copied before clearing destination properties,
  preserving its entry meaning when the information objects overlap.

  @satisfies PPL-SPEC-001085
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

/*! @satisfies PPL-SPEC-001085 */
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

/*! \brief Replaces the receiving cut when the source cut is larger.

  The source information type must support independent value copying.  The
  selected source metadata is copied before clearing destination properties,
  preserving its entry meaning when the information objects overlap.

  @satisfies PPL-SPEC-001085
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

/*! @satisfies PPL-SPEC-001085 */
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

/*! \brief Negates a source cut onto the opposite side.

  Endpoint inclusion is preserved, including the stored openness of a
  metadata-special source.  The resulting infinity and membership must be
  representable by the receiving profile.

  @satisfies PPL-SPEC-001084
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

/*! @satisfies PPL-SPEC-001086 */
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

/*! @satisfies PPL-SPEC-001086 */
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

/*! @satisfies PPL-SPEC-001087 */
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

/*! @satisfies PPL-SPEC-001087 */
template <typename To, typename To_Info>
inline Result
set_zero(const Boundary_Type to_type, To& to, To_Info& to_info, bool should_shrink) {
  bool check = (To_Info::check_inexact || (!should_shrink && To_Info::store_open));
  Result r = assign_r(to, Constant<0>::value, round_dir_check(to_type, check));
  return adjust_boundary(to_type, to, to_info, should_shrink, r);
}

/*! @satisfies PPL-SPEC-001087 */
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

/*! @satisfies PPL-SPEC-001088 */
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


/*! @satisfies PPL-SPEC-001088 */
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

/*! @satisfies PPL-SPEC-001089 */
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

/*! @satisfies PPL-SPEC-001089 */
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

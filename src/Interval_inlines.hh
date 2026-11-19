/* Inline functions for the Interval class and its constituents.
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

#ifndef PPL_INTERVAL_INLINES_HH
#define PPL_INTERVAL_INLINES_HH 1

#include <type_traits>

namespace Parma_Polyhedra_Library {

template <typename Boundary, typename Info>
inline memory_size_type
Interval<Boundary, Info>::external_memory_in_bytes() const {
  return Parma_Polyhedra_Library::external_memory_in_bytes(lower())
    + Parma_Polyhedra_Library::external_memory_in_bytes(upper());
}

template <typename Boundary, typename Info>
inline memory_size_type
Interval<Boundary, Info>::total_memory_in_bytes() const {
  return sizeof(*this) + external_memory_in_bytes();
}

template <typename Boundary, typename Info>
inline void
Interval<Boundary, Info>::m_swap(Interval<Boundary, Info>& y) {
  // Exchange both numeric cuts and their boundary metadata together,
  // keeping endpoint openness and special encodings with their values.
  using std::swap;
  swap(lower(), y.lower());
  swap(upper(), y.upper());
  swap(info(), y.info());
}

/*!
  @satisfies PPL-SPEC-001642 */
template <typename Boundary, typename Info>
inline bool
f_is_empty(const Interval<Boundary, Info>& x) {
  return x.is_empty();
}
/*!
  @satisfies PPL-SPEC-001642 */
template <typename Boundary, typename Info>
inline bool
f_is_singleton(const Interval<Boundary, Info>& x) {
  return x.is_singleton();
}
/*!
  @satisfies PPL-SPEC-001642 */
template <typename Boundary, typename Info>
inline int
infinity_sign(const Interval<Boundary, Info>& x) {
  return x.infinity_sign();
}

namespace Interval_NS {

/*!
  @satisfies PPL-SPEC-001642 */
template <typename Boundary, typename Info>
inline const Boundary&
f_lower(const Interval<Boundary, Info>& x) {
  return x.lower();
}
/*!
  @satisfies PPL-SPEC-001642 */
template <typename Boundary, typename Info>
inline const Boundary&
f_upper(const Interval<Boundary, Info>& x) {
  return x.upper();
}
/*!
  @satisfies PPL-SPEC-001642 */
template <typename Boundary, typename Info>
inline const Info&
f_info(const Interval<Boundary, Info>& x) {
  return x.info();
}

/*!
  @satisfies PPL-SPEC-001642
*/
struct Scalar_As_Interval_Policy {
  static constexpr bool may_be_empty = true;
  static constexpr bool may_contain_infinity = true;
  static constexpr bool check_inexact = false;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Provides the immutable or separately open scalar metadata used by
    zero-ownership singleton interval views.
  @satisfies PPL-SPEC-001642
*/
#endif
/* @satisfies PPL-SPEC-001642 */
typedef Interval_Info_Null<Scalar_As_Interval_Policy>
Scalar_As_Interval_Info;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Provides the immutable or separately open scalar metadata used by
    zero-ownership singleton interval views.
  @satisfies PPL-SPEC-001642
*/
#endif
/* @satisfies PPL-SPEC-001642 */
inline constexpr Scalar_As_Interval_Info SCALAR_INFO;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Provides the immutable or separately open scalar metadata used by
    zero-ownership singleton interval views.
  @satisfies PPL-SPEC-001642
*/
#endif
/* @satisfies PPL-SPEC-001642 */
typedef Interval_Info_Null_Open<Scalar_As_Interval_Policy>
Scalar_As_Interval_Info_Open;

/*!
  @satisfies PPL-SPEC-001642 */
template <Interval_Singleton T>
inline const T&
f_lower(const T& x) {
  return x;
}
/*!
  @satisfies PPL-SPEC-001642 */
template <Interval_Singleton T>
inline const T&
f_upper(const T& x) {
  return x;
}
/*!
  @satisfies PPL-SPEC-001642 */
template <Interval_Singleton T>
inline const Scalar_As_Interval_Info&
f_info(const T&) {
  return SCALAR_INFO;
}
/*!
  @satisfies PPL-SPEC-001642 */
template <Interval_Singleton T>
inline Scalar_As_Interval_Info_Open
f_info(const T&, bool open) {
  return Scalar_As_Interval_Info_Open(open);
}

/*!
  @satisfies PPL-SPEC-001642 */
template <Interval_Singleton T>
inline bool
f_is_empty(const T& x) {
  return is_not_a_number(x);
}

/*!
  @satisfies PPL-SPEC-001642 */
template <Interval_Singleton T>
inline bool
f_is_singleton(const T& x) {
  return !f_is_empty(x);
}

} // namespace Interval_NS

/*! \brief Wraps a nonempty interval using a stable refinement.

  \param w
  The modeled integer width admitted by the public wrapping operation.

  \param r
  The modeled signed or unsigned representation.

  \param refinement
  A valid interval or singleton that remains unchanged while this receiver
  is modified. The public wrapper supplies an independent snapshot when
  the refinement can borrow receiver storage.

  Computes the modular image and clips it to the refinement,
  returning the operation's interval result flags. The public operation's
  numerical, policy, initialization and resource conditions apply.

  @satisfies PPL-SPEC-001042
*/
template <typename Boundary, typename Info>
template <Interval_Source From>
inline I_Result
Interval<Boundary, Info>::wrap_assign_stable(
  Bounded_Integer_Type_Width w, Bounded_Integer_Type_Representation r,
  const From& refinement) {
  // A span covering a full modulus loses all wrapping information.
  // Otherwise wrap its endpoints; an inverted result crosses the modulus
  // cut and must be enclosed by joining its two refined components.
  if (lower_is_boundary_infinity() || upper_is_boundary_infinity()) {
    return assign(refinement);
  }
  PPL_DIRTY_TEMP(Boundary, u);
  Result result = sub_2exp_assign_r(u, upper(), w, ROUND_UP);
  if ((result_overflow(result) == 0) && (u >= lower())) {
    return assign(refinement);
  }
  info().clear();
  switch (r) {
  case UNSIGNED:
    umod_2exp_assign(LOWER, lower(), info(),
                     LOWER, lower(), info(), w);
    umod_2exp_assign(UPPER, upper(), info(),
                     UPPER, upper(), info(), w);
    break;
  case SIGNED_2_COMPLEMENT:
    smod_2exp_assign(LOWER, lower(), info(),
                     LOWER, lower(), info(), w);
    smod_2exp_assign(UPPER, upper(), info(),
                     UPPER, upper(), info(), w);
    break;
  default:
    PPL_UNREACHABLE;
  }
  if (le(LOWER, lower(), info(), UPPER, upper(), info())) {
    return intersect_assign(refinement);
  }
  if constexpr (!Info::may_be_empty) {
    if (gt(LOWER, lower(), info(),
           UPPER, f_upper(refinement), f_info(refinement))) {
      lower_extend();
      return intersect_assign(refinement);
    }
    if (lt(UPPER, upper(), info(),
           LOWER, f_lower(refinement), f_info(refinement))) {
      upper_extend();
      return intersect_assign(refinement);
    }
  }
  PPL_DIRTY_TEMP(Interval, tmp);
  tmp.info().clear();
  Boundary_NS::assign(LOWER, tmp.lower(), tmp.info(),
                      LOWER, lower(), info());
  set_unbounded(UPPER, tmp.upper(), tmp.info());
  tmp.intersect_assign(refinement);
  lower_extend();
  intersect_assign(refinement);
  return join_assign(tmp);
}

/*!
  @satisfies PPL-SPEC-001642 */
template <Interval_Source T>
inline bool
is_singleton_integer(const T& x) {
  return f_is_singleton(x) && is_integer(f_lower(x));
}

/*!
  @satisfies PPL-SPEC-001642 */
template <Interval_Source T>
inline bool
check_empty_arg(const T& x) {
  using Info = std::remove_cvref_t<decltype(f_info(x))>;
  if constexpr (Info::may_be_empty) {
    return f_is_empty(x);
  }
  else {
    PPL_ASSERT(!f_is_empty(x));
    return false;
  }
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000704 Compares exact represented interval sets. */
template <Interval_Source T1, Interval_Source T2>
  requires (Interval_Like<T1> || Interval_Like<T2>)
inline bool
operator==(const T1& x, const T2& y) {
  PPL_ASSERT(f_OK(x));
  PPL_ASSERT(f_OK(y));
  if (check_empty_arg(x)) {
    return check_empty_arg(y);
  }
  else if (check_empty_arg(y)) {
    return false;
  }
  else {
    // Both arguments are nonempty; compare their boundaries below.
  }
  return eq(LOWER, f_lower(x), f_info(x), LOWER, f_lower(y), f_info(y))
    && eq(UPPER, f_upper(x), f_info(x), UPPER, f_upper(y), f_info(y));
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000704 Complements exact represented-set equality. */
template <Interval_Source T1, Interval_Source T2>
  requires (Interval_Like<T1> || Interval_Like<T2>)
inline bool
operator!=(const T1& x, const T2& y) {
  return !(x == y);
}

template <typename Boundary, typename Info>
template <Interval_Source T>
inline bool
Interval<Boundary, Info>::contains(const T& y) const {
  // Compare endpoint cuts, including their openness, after handling empty
  // sets. Proper containment additionally needs a strict cut on at least
  // one side.
  PPL_ASSERT(OK());
  PPL_ASSERT(f_OK(y));
  if (check_empty_arg(y)) {
    return true;
  }
  if (check_empty_arg(*this)) {
    return false;
  }
  return le(LOWER, lower(), info(), LOWER, f_lower(y), f_info(y))
    && ge(UPPER, upper(), info(), UPPER, f_upper(y), f_info(y));
}

template <typename Boundary, typename Info>
template <Interval_Source T>
inline bool
Interval<Boundary, Info>::strictly_contains(const T& y) const {
  // Compare endpoint cuts, including their openness, after handling empty
  // sets. Proper containment additionally needs a strict cut on at least
  // one side.
  PPL_ASSERT(OK());
  PPL_ASSERT(f_OK(y));
  if (check_empty_arg(y)) {
    return !check_empty_arg(*this);
  }
  if (check_empty_arg(*this)) {
    return false;
  }
  return (lt(LOWER, lower(), info(), LOWER, f_lower(y), f_info(y))
          && ge(UPPER, upper(), info(), UPPER, f_upper(y), f_info(y)))
    || (le(LOWER, lower(), info(), LOWER, f_lower(y), f_info(y))
        && gt(UPPER, upper(), info(), UPPER, f_upper(y), f_info(y)));
}

template <typename Boundary, typename Info>
template <Interval_Source T>
inline bool
Interval<Boundary, Info>::is_disjoint_from(const T& y) const {
  PPL_ASSERT(OK());
  PPL_ASSERT(f_OK(y));
  if (check_empty_arg(*this) || check_empty_arg(y)) {
    return true;
  }
  return gt(LOWER, lower(), info(), UPPER, f_upper(y), f_info(y))
    || lt(UPPER, upper(), info(), LOWER, f_lower(y), f_info(y));
}

template <typename To_Boundary, typename To_Info>
template <Interval_Source From>
inline I_Result
Interval<To_Boundary, To_Info>::assign(const From& x) {
  // Convert both boundaries outward into temporary metadata before
  // replacing the destination properties, allowing the source to alias it.
  PPL_ASSERT(f_OK(x));
  if (check_empty_arg(x)) {
    return assign(EMPTY);
  }
  PPL_DIRTY_TEMP(To_Info, to_info);
  to_info.clear();
  const Result rl = Boundary_NS::assign(LOWER, lower(), to_info,
                                        LOWER, f_lower(x), f_info(x));
  const Result ru = Boundary_NS::assign(UPPER, upper(), to_info,
                                        UPPER, f_upper(x), f_info(x));
  assign_or_swap(info(), to_info);
  PPL_ASSERT(OK());
  return combine(rl, ru);
}

template <typename To_Boundary, typename To_Info>
template <Interval_Source From>
inline I_Result
Interval<To_Boundary, To_Info>::join_assign(const From& x) {
  // The interval hull selects the least lower cut and greatest upper cut.
  // Empty operands contribute nothing; boundary conversion remains outward.
  PPL_ASSERT(f_OK(x));
  if (check_empty_arg(*this)) {
    return assign(x);
  }
  if (check_empty_arg(x)) {
    return combine(V_EQ, V_EQ);
  }
  Result rl{};
  Result ru{};
  rl = min_assign(LOWER, lower(), info(), LOWER, f_lower(x), f_info(x));
  ru = max_assign(UPPER, upper(), info(), UPPER, f_upper(x), f_info(x));
  PPL_ASSERT(OK());
  return combine(rl, ru);
}

template <typename To_Boundary, typename To_Info>
template <Interval_Source From1, Interval_Source From2>
inline I_Result
Interval<To_Boundary, To_Info>::join_assign(const From1& x, const From2& y) {
  // The interval hull selects the least lower cut and greatest upper cut.
  // Empty operands contribute nothing; boundary conversion remains outward.
  PPL_ASSERT(f_OK(x));
  PPL_ASSERT(f_OK(y));
  if (check_empty_arg(x)) {
    return assign(y);
  }
  if (check_empty_arg(y)) {
    return assign(x);
  }
  PPL_DIRTY_TEMP(To_Info, to_info);
  to_info.clear();
  Result rl;
  Result ru;
  rl = min_assign(LOWER, lower(), to_info,
                  LOWER, f_lower(x), f_info(x),
                  LOWER, f_lower(y), f_info(y));
  ru = max_assign(UPPER, upper(), to_info,
                  UPPER, f_upper(x), f_info(x),
                  UPPER, f_upper(y), f_info(y));
  assign_or_swap(info(), to_info);
  PPL_ASSERT(OK());
  return combine(rl, ru);
}

template <typename Boundary, typename Info>
template <Interval_Source Type>
inline bool
Interval<Boundary, Info>::can_be_exactly_joined_to(const Type& x) const {
  PPL_ASSERT(!check_empty_arg(*this));
  PPL_ASSERT(!check_empty_arg(x));
  PPL_ASSERT(Parma_Polyhedra_Library::infinity_sign(*this) == 0);
  PPL_ASSERT(Parma_Polyhedra_Library::infinity_sign(x) == 0);
  PPL_DIRTY_TEMP(Boundary, b);
  if (gt(LOWER, lower(), info(), UPPER, f_upper(x), f_info(x))) {
    b = lower();
    return eq(LOWER, b, info(), UPPER, f_upper(x), f_info(x))
      || ((Boundary_NS::infinity_sign(LOWER, b, info()) == 0)
          && (Boundary_NS::infinity_sign(UPPER, f_upper(x), f_info(x)) == 0)
          && (!is_open(LOWER, b, info())
              || !is_open(UPPER, f_upper(x), f_info(x)))
          && equal(b, f_upper(x)));
  }
  else if (lt(UPPER, upper(), info(), LOWER, f_lower(x), f_info(x))) {
    b = upper();
    return eq(UPPER, b, info(), LOWER, f_lower(x), f_info(x))
      || ((Boundary_NS::infinity_sign(UPPER, b, info()) == 0)
          && (Boundary_NS::infinity_sign(LOWER, f_lower(x), f_info(x)) == 0)
          && (!is_open(UPPER, b, info())
              || !is_open(LOWER, f_lower(x), f_info(x)))
          && equal(b, f_lower(x)));
  }
  else {
    // The intervals overlap, so no endpoint-touching exception needs checking.
  }
  return true;
}

template <typename To_Boundary, typename To_Info>
template <Interval_Source From>
inline I_Result
Interval<To_Boundary, To_Info>::intersect_assign(const From& x) {
  // Intersection selects the greatest lower cut and least upper cut,
  // including endpoint exclusion, then checks whether the cuts cross.
  PPL_ASSERT(f_OK(x));
  (void) max_assign(LOWER, lower(), info(), LOWER, f_lower(x), f_info(x));
  (void) min_assign(UPPER, upper(), info(), UPPER, f_upper(x), f_info(x));
  PPL_ASSERT(OK());
  return is_empty() ? I_EMPTY : I_NOT_EMPTY;
}

template <typename To_Boundary, typename To_Info>
template <Interval_Source From1, Interval_Source From2>
inline I_Result
Interval<To_Boundary, To_Info>::intersect_assign(const From1& x,
                                                 const From2& y) {
  // Intersection selects the greatest lower cut and least upper cut,
  // including endpoint exclusion, then checks whether the cuts cross.
  PPL_ASSERT(f_OK(x));
  PPL_ASSERT(f_OK(y));
  PPL_DIRTY_TEMP(To_Info, to_info);
  to_info.clear();
  max_assign(LOWER, lower(), to_info,
             LOWER, f_lower(x), f_info(x),
             LOWER, f_lower(y), f_info(y));
  min_assign(UPPER, upper(), to_info,
             UPPER, f_upper(x), f_info(x),
             UPPER, f_upper(y), f_info(y));
  assign_or_swap(info(), to_info);
  PPL_ASSERT(OK());
  return is_empty() ? I_EMPTY : I_NOT_EMPTY;
}

template <typename To_Boundary, typename To_Info>
template <Interval_Source From>
inline I_Result
Interval<To_Boundary, To_Info>::difference_assign(const From& x) {
  PPL_ASSERT(f_OK(x));
  if (lt(UPPER, upper(), info(), LOWER, f_lower(x), f_info(x))
      || gt(LOWER, lower(), info(), UPPER, f_upper(x), f_info(x))) {
    return combine(V_EQ, V_EQ);
  }
  bool nl = ge(LOWER, lower(), info(), LOWER, f_lower(x), f_info(x));
  bool nu = le(UPPER, upper(), info(), UPPER, f_upper(x), f_info(x));
  Result rl = V_EQ;
  Result ru = V_EQ;
  if (nl) {
    if (nu) {
      return assign(EMPTY);
    }
    else {
      info().clear_boundary_properties(LOWER);
      rl = complement(LOWER, lower(), info(), UPPER, f_upper(x), f_info(x));
    }
  }
  else if (nu) {
    info().clear_boundary_properties(UPPER);
    ru = complement(UPPER, upper(), info(), LOWER, f_lower(x), f_info(x));
  }
  else {
    // Removing an interior interval would split the result; retain the interval hull.
  }
  PPL_ASSERT(OK());
  return combine(rl, ru);
}

template <typename To_Boundary, typename To_Info>
template <Interval_Source From1, Interval_Source From2>
inline I_Result
Interval<To_Boundary, To_Info>::difference_assign(const From1& x,
                                                  const From2& y) {
  // Removing an overlapping prefix or suffix changes one complementary
  // cut. Removing an interior interval splits the set, so its interval hull
  // remains the original interval.
  PPL_ASSERT(f_OK(x));
  PPL_ASSERT(f_OK(y));
  if (check_empty_arg(x)) {
    return assign(EMPTY);
  }
  if (check_empty_arg(y)) {
    return assign(x);
  }
  PPL_DIRTY_TEMP(To_Info, to_info);
  to_info.clear();
  if (lt(UPPER, f_upper(x), f_info(x), LOWER, f_lower(y), f_info(y))
      || gt(LOWER, f_lower(x), f_info(x), UPPER, f_upper(y), f_info(y))) {
    return assign(x);
  }
  bool nl = ge(LOWER, f_lower(x), f_info(x), LOWER, f_lower(y), f_info(y));
  bool nu = le(UPPER, f_upper(x), f_info(x), UPPER, f_upper(y), f_info(y));
  Result rl = V_EQ;
  Result ru = V_EQ;
  if (nl) {
    if (nu) {
      return assign(EMPTY);
    }
    else {
      rl = complement(LOWER, lower(), to_info, UPPER, f_upper(y), f_info(y));
      ru = Boundary_NS::assign(UPPER, upper(), to_info, UPPER, f_upper(x), f_info(x));
    }
  }
  else if (nu) {
    ru = complement(UPPER, upper(), to_info, LOWER, f_lower(y), f_info(y));
    rl = Boundary_NS::assign(LOWER, lower(), to_info,
                             LOWER, f_lower(x), f_info(x));
  }
  else {
    return assign(x);
  }
  assign_or_swap(info(), to_info);
  PPL_ASSERT(OK());
  return combine(rl, ru);
}

template <typename To_Boundary, typename To_Info>
template <Interval_Source From>
inline I_Result
Interval<To_Boundary, To_Info>::refine_existential(Relation_Symbol rel,
                                                   const From& x) {
  // An existential inequality is bounded by the witness set's endpoint
  // in the same direction. Disequality excludes a boundary only when the
  // witness set is a singleton; an interior hole cannot be represented.
  PPL_ASSERT(OK());
  PPL_ASSERT(f_OK(x));
  if (check_empty_arg(x)) {
    return assign(EMPTY);
  }
  switch (rel) {
  case LESS_THAN:
    {
      if (lt(UPPER, upper(), info(), UPPER, f_upper(x), f_info(x))) {
        return combine(V_EQ, V_EQ);
      }
      const auto& source_info = f_info(x);
      if (static_cast<const void*>(std::addressof(info()))
          != static_cast<const void*>(std::addressof(source_info))) {
        info().clear_boundary_properties(UPPER);
      }
      (void) Boundary_NS::assign(UPPER, upper(), info(),
                          UPPER, f_upper(x), source_info, true);
      return I_ANY;
    }
  case LESS_OR_EQUAL:
    {
      if (le(UPPER, upper(), info(), UPPER, f_upper(x), f_info(x))) {
        return combine(V_EQ, V_EQ);
      }
      info().clear_boundary_properties(UPPER);
      (void) Boundary_NS::assign(UPPER, upper(), info(),
                          UPPER, f_upper(x), f_info(x));
      return I_ANY;
    }
  case GREATER_THAN:
    {
      if (gt(LOWER, lower(), info(), LOWER, f_lower(x), f_info(x))) {
        return combine(V_EQ, V_EQ);
      }
      const auto& source_info = f_info(x);
      if (static_cast<const void*>(std::addressof(info()))
          != static_cast<const void*>(std::addressof(source_info))) {
        info().clear_boundary_properties(LOWER);
      }
      (void) Boundary_NS::assign(LOWER, lower(), info(),
                          LOWER, f_lower(x), source_info, true);
      return I_ANY;
    }
  case GREATER_OR_EQUAL:
    {
      if (ge(LOWER, lower(), info(), LOWER, f_lower(x), f_info(x))) {
        return combine(V_EQ, V_EQ);
      }
      info().clear_boundary_properties(LOWER);
      (void) Boundary_NS::assign(LOWER, lower(), info(),
                          LOWER, f_lower(x), f_info(x));
      return I_ANY;
    }
  case EQUAL:
    return intersect_assign(x);
  case NOT_EQUAL:
    {
      if (!f_is_singleton(x)) {
        return combine(V_EQ, V_EQ);
      }
      if (check_empty_arg(*this)) {
        return I_EMPTY;
      }
      if (eq(LOWER, lower(), info(), LOWER, f_lower(x), f_info(x))) {
        if (is_singleton()) {
          return assign(EMPTY);
        }
        remove_inf();
      }
      if (eq(UPPER, upper(), info(), UPPER, f_upper(x), f_info(x))) {
        remove_sup();
      }
      return I_ANY;
    }
  default:
    PPL_UNREACHABLE;
  }
}

template <typename To_Boundary, typename To_Info>
template <Interval_Source From>
inline I_Result
Interval<To_Boundary, To_Info>::refine_universal(Relation_Symbol rel,
                                                 const From& x) {
  PPL_ASSERT(OK());
  PPL_ASSERT(f_OK(x));
  if (check_empty_arg(x)) {
    return combine(V_EQ, V_EQ);
  }
  if (check_empty_arg(*this)) {
    return I_EMPTY;
  }
  // A universal inequality uses the opposite endpoint of the witness set.
  // Its infinity is encoded by that endpoint's information, not its payload.
  const bool less = (rel == LESS_THAN) || (rel == LESS_OR_EQUAL);
  const bool greater = (rel == GREATER_THAN) || (rel == GREATER_OR_EQUAL);
  if (less || greater) {
    const Boundary_Type side = less ? LOWER : UPPER;
    const auto& cutoff = less ? f_lower(x) : f_upper(x);
    const int sign = Boundary_NS::infinity_sign(side, cutoff, f_info(x));
    if (sign != 0) {
      const bool strict = (rel == LESS_THAN) || (rel == GREATER_THAN);
      if ((less && (sign < 0)) || (greater && (sign > 0))) {
        if (!To_Info::may_contain_infinity
            || (strict && !is_open(side, cutoff, f_info(x)))) {
          return assign(EMPTY);
        }
        Result boundary_result;
        if (less) {
          info().clear_boundary_properties(UPPER);
          boundary_result = set_minus_infinity(UPPER, upper(), info());
        }
        else {
          info().clear_boundary_properties(LOWER);
          boundary_result = set_plus_infinity(LOWER, lower(), info());
        }
        PPL_USED(boundary_result);
        return I_ANY;
      }
      if (strict) {
        if (less && Boundary_NS::is_plus_infinity(UPPER, upper(), info())) {
          if (is_singleton()) {
            return assign(EMPTY);
          }
          remove_sup();
        }
        else if (greater
                 && Boundary_NS::is_minus_infinity(LOWER, lower(), info())) {
          if (is_singleton()) {
            return assign(EMPTY);
          }
          remove_inf();
        }
        else {
          // The strict relation excludes no currently stored infinite endpoint.
        }
      }
      return I_ANY;
    }
  }
  switch (rel) {
  case LESS_THAN:
    {
      if (lt(UPPER, upper(), info(), LOWER, f_lower(x), f_info(x))) {
        return combine(V_EQ, V_EQ);
      }
      info().clear_boundary_properties(UPPER);
      Result ru = Boundary_NS::assign(UPPER, upper(), info(),
                                      UPPER, f_lower(x), SCALAR_INFO,
                                      !is_open(LOWER, f_lower(x), f_info(x)));
      PPL_USED(ru);
      return I_ANY;
    }
  case LESS_OR_EQUAL:
    {
      if (le(UPPER, upper(), info(), LOWER, f_lower(x), f_info(x))) {
        return combine(V_EQ, V_EQ);
      }
      info().clear_boundary_properties(UPPER);
      Result ru = Boundary_NS::assign(UPPER, upper(), info(),
                                      UPPER, f_lower(x), SCALAR_INFO);
      PPL_USED(ru);
      return I_ANY;
    }
  case GREATER_THAN:
    {
      if (gt(LOWER, lower(), info(), UPPER, f_upper(x), f_info(x))) {
        return combine(V_EQ, V_EQ);
      }
      info().clear_boundary_properties(LOWER);
      Result rl = Boundary_NS::assign(LOWER, lower(), info(),
                                      LOWER, f_upper(x), SCALAR_INFO,
                                      !is_open(UPPER, f_upper(x), f_info(x)));
      PPL_USED(rl);
      return I_ANY;
    }
  case GREATER_OR_EQUAL:
    {
      if (ge(LOWER, lower(), info(), UPPER, f_upper(x), f_info(x))) {
        return combine(V_EQ, V_EQ);
      }
      info().clear_boundary_properties(LOWER);
      Result rl = Boundary_NS::assign(LOWER, lower(), info(),
                                      LOWER, f_upper(x), SCALAR_INFO);
      PPL_USED(rl);
      return I_ANY;
    }
  case EQUAL:
    if (!f_is_singleton(x)) {
      return assign(EMPTY);
    }
    return intersect_assign(x);
  case NOT_EQUAL:
    if (check_empty_arg(*this)) {
      return I_EMPTY;
    }
    return difference_assign(x);
  default:
    PPL_UNREACHABLE;
  }
}

template <typename To_Boundary, typename To_Info>
template <Interval_Source From>
inline I_Result
Interval<To_Boundary, To_Info>::neg_assign(const From& x) {
  // Negation reverses lower and upper cuts. Preserve the converted lower
  // endpoint separately so an aliased source remains readable while the
  // other endpoint is written.
  PPL_ASSERT(f_OK(x));
  if (check_empty_arg(x)) {
    return assign(EMPTY);
  }
  PPL_DIRTY_TEMP(To_Info, to_info);
  to_info.clear();
  Result rl;
  Result ru;
  PPL_DIRTY_TEMP(To_Boundary, to_lower);
  rl = Boundary_NS::neg_assign(LOWER, to_lower, to_info, UPPER, f_upper(x), f_info(x));
  ru = Boundary_NS::neg_assign(UPPER, upper(), to_info, LOWER, f_lower(x), f_info(x));
  if (!to_info.get_boundary_property(LOWER, SPECIAL)) {
    assign_or_swap(lower(), to_lower);
  }
  assign_or_swap(info(), to_info);
  PPL_ASSERT(OK());
  return combine(rl, ru);
}

/*!
  \brief Enclose defined extended interval sums.

  @satisfies PPL-SPEC-000730
  @satisfies PPL-SPEC-001716

  \param x The first interval operand, interpreted on entry.
  \param y The second interval operand, interpreted on entry.
  \return Established interval shape and arithmetic status claims.
*/
template <typename To_Boundary, typename To_Info>
template <Interval_Source From1, Interval_Source From2>
inline I_Result
Interval<To_Boundary, To_Info>::add_assign(const From1& x, const From2& y) {
  // Use the endpoint directions of the arithmetic image, treating
  // included infinity singletons before ordinary boundary arithmetic.
  PPL_ASSERT(f_OK(x));
  PPL_ASSERT(f_OK(y));
  if (check_empty_arg(x) || check_empty_arg(y)) {
    return assign(EMPTY);
  }
  int inf_sign = Parma_Polyhedra_Library::infinity_sign(x);
  if (inf_sign != 0) {
    if (Parma_Polyhedra_Library::infinity_sign(y) == -inf_sign) {
      return assign(EMPTY);
    }
  }
  else {
    inf_sign = Parma_Polyhedra_Library::infinity_sign(y);
  }
  if (inf_sign < 0) {
    return assign(MINUS_INFINITY);
  }
  else if (inf_sign > 0) {
    return assign(PLUS_INFINITY);
  }
  else {
    // No infinite-singleton shortcut applies; compute the endpoint sum below.
  }
  PPL_DIRTY_TEMP(To_Info, to_info);
  to_info.clear();
  Result rl = Boundary_NS::add_assign(LOWER, lower(), to_info,
                                      LOWER, f_lower(x), f_info(x),
                                      LOWER, f_lower(y), f_info(y));
  Result ru = Boundary_NS::add_assign(UPPER, upper(), to_info,
                                      UPPER, f_upper(x), f_info(x),
                                      UPPER, f_upper(y), f_info(y));
  assign_or_swap(info(), to_info);
  PPL_ASSERT(OK());
  return combine(rl, ru);
}

/*!
  \brief Enclose defined extended interval differences.

  @satisfies PPL-SPEC-000730
  @satisfies PPL-SPEC-001716

  \param x The first interval operand, interpreted on entry.
  \param y The second interval operand, interpreted on entry.
  \return Established interval shape and arithmetic status claims.
*/
template <typename To_Boundary, typename To_Info>
template <Interval_Source From1, Interval_Source From2>
inline I_Result
Interval<To_Boundary, To_Info>::sub_assign(const From1& x, const From2& y) {
  // Use the endpoint directions of the arithmetic image, treating
  // included infinity singletons before ordinary boundary arithmetic.
  PPL_ASSERT(f_OK(x));
  PPL_ASSERT(f_OK(y));
  if (check_empty_arg(x) || check_empty_arg(y)) {
    return assign(EMPTY);
  }
  int inf_sign = Parma_Polyhedra_Library::infinity_sign(x);
  if (inf_sign != 0) {
    if (Parma_Polyhedra_Library::infinity_sign(y) == inf_sign) {
      return assign(EMPTY);
    }
  }
  else {
    inf_sign = -Parma_Polyhedra_Library::infinity_sign(y);
  }
  if (inf_sign < 0) {
    return assign(MINUS_INFINITY);
  }
  else if (inf_sign > 0) {
    return assign(PLUS_INFINITY);
  }
  else {
    // No infinite-singleton shortcut applies; compute the endpoint difference below.
  }
  PPL_DIRTY_TEMP(To_Info, to_info);
  to_info.clear();
  Result rl;
  Result ru;
  PPL_DIRTY_TEMP(To_Boundary, to_lower);
  rl = Boundary_NS::sub_assign(LOWER, to_lower, to_info,
                               LOWER, f_lower(x), f_info(x),
                               UPPER, f_upper(y), f_info(y));
  ru = Boundary_NS::sub_assign(UPPER, upper(), to_info,
                               UPPER, f_upper(x), f_info(x),
                               LOWER, f_lower(y), f_info(y));
  if (!to_info.get_boundary_property(LOWER, SPECIAL)) {
    assign_or_swap(lower(), to_lower);
  }
  assign_or_swap(info(), to_info);
  PPL_ASSERT(OK());
  return combine(rl, ru);
}

/**
+---------+-----------+-----------+-----------------+
|    *    |  yl > 0   |  yu < 0   |  yl < 0, yu > 0 |
+---------+-----------+-----------+-----------------+
| xl > 0  |xl*yl,xu*yu|xu*yl,xl*yu|   xu*yl,xu*yu   |
+---------+-----------+-----------+-----------------+
| xu < 0  |xl*yu,xu*yl|xu*yu,xl*yl|   xl*yu,xl*yl   |
+---------+-----------+-----------+-----------------+
|xl<0 xu>0|xl*yu,xu*yu|xu*yl,xl*yl|min(xl*yu,xu*yl),|
|         |           |           |max(xl*yl,xu*yu) |
+---------+-----------+-----------+-----------------+

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The interval-operation flags describing the resulting endpoints and
  exceptional outcomes.
*/
/*!
  \brief Enclose defined extended interval products.

  @satisfies PPL-SPEC-000731
  @satisfies PPL-SPEC-001717
  @satisfies PPL-SPEC-001718

  \param x The first interval operand, interpreted on entry.
  \param y The second interval operand, interpreted on entry.
  \return Established interval shape and arithmetic status claims.
*/
template <typename To_Boundary, typename To_Info>
template <Interval_Source From1, Interval_Source From2>
inline I_Result
Interval<To_Boundary, To_Info>::mul_assign(const From1& x, const From2& y) {
  // Select endpoint products by the signs of both operand intervals.
  // When both straddle zero, compare the two candidate extrema on each
  // side, preserving whether zero endpoints are attainable.
  PPL_ASSERT(f_OK(x));
  PPL_ASSERT(f_OK(y));
  if (check_empty_arg(x) || check_empty_arg(y)) {
    return assign(EMPTY);
  }
  int xls = sgn_b(LOWER, f_lower(x), f_info(x));
  int xus = (xls > 0) ? 1 : sgn_b(UPPER, f_upper(x), f_info(x));
  int yls = sgn_b(LOWER, f_lower(y), f_info(y));
  int yus = (yls > 0) ? 1 : sgn_b(UPPER, f_upper(y), f_info(y));
  int inf_sign = Parma_Polyhedra_Library::infinity_sign(x);
  int ls;
  int us;
  if (inf_sign != 0) {
    ls = yls;
    us = yus;
    goto inf;
  }
  else {
    inf_sign = Parma_Polyhedra_Library::infinity_sign(y);
    if (inf_sign != 0) {
      ls = xls;
      us = xus;
    inf:
      if ((ls == 0) && (us == 0)) {
        return assign(EMPTY);
      }
      if (ls == -us) {
        return set_infinities();
      }
      if ((ls < 0) || (us < 0)) {
        inf_sign = -inf_sign;
      }
      if (inf_sign < 0) {
        return assign(MINUS_INFINITY);
      }
      else {
        return assign(PLUS_INFINITY);
      }
    }
  }

  PPL_DIRTY_TEMP(To_Info, to_info);
  to_info.clear();
  Result rl;
  Result ru;
  PPL_DIRTY_TEMP(To_Boundary, to_lower);

  if (xls >= 0) {
    if (yls >= 0) {
      // 0 <= xl <= xu, 0 <= yl <= yu
      rl = mul_assign_z(LOWER, to_lower, to_info,
                        LOWER, f_lower(x), f_info(x), xls,
                        LOWER, f_lower(y), f_info(y), yls);
      ru = mul_assign_z(UPPER, upper(), to_info,
                        UPPER, f_upper(x), f_info(x), xus,
                        UPPER, f_upper(y), f_info(y), yus);
    }
    else if (yus <= 0) {
      // 0 <= xl <= xu, yl <= yu <= 0
      rl = mul_assign_z(LOWER, to_lower, to_info,
                        UPPER, f_upper(x), f_info(x), xus,
                        LOWER, f_lower(y), f_info(y), yls);
      ru = mul_assign_z(UPPER, upper(), to_info,
                        LOWER, f_lower(x), f_info(x), xls,
                        UPPER, f_upper(y), f_info(y), yus);
    }
    else {
      // 0 <= xl <= xu, yl < 0 < yu
      rl = mul_assign_z(LOWER, to_lower, to_info,
                        UPPER, f_upper(x), f_info(x), xus,
                        LOWER, f_lower(y), f_info(y), yls);
      ru = mul_assign_z(UPPER, upper(), to_info,
                        UPPER, f_upper(x), f_info(x), xus,
                        UPPER, f_upper(y), f_info(y), yus);
    }
  }
  else if (xus <= 0) {
    if (yls >= 0) {
      // xl <= xu <= 0, 0 <= yl <= yu
      rl = mul_assign_z(LOWER, to_lower, to_info,
                        LOWER, f_lower(x), f_info(x), xls,
                        UPPER, f_upper(y), f_info(y), yus);
      ru = mul_assign_z(UPPER, upper(), to_info,
                        UPPER, f_upper(x), f_info(x), xus,
                        LOWER, f_lower(y), f_info(y), yls);
    }
    else if (yus <= 0) {
      // xl <= xu <= 0, yl <= yu <= 0
      rl = mul_assign_z(LOWER, to_lower, to_info,
                        UPPER, f_upper(x), f_info(x), xus,
                        UPPER, f_upper(y), f_info(y), yus);
      ru = mul_assign_z(UPPER, upper(), to_info,
                        LOWER, f_lower(x), f_info(x), xls,
                        LOWER, f_lower(y), f_info(y), yls);
    }
    else {
      // xl <= xu <= 0, yl < 0 < yu
      rl = mul_assign_z(LOWER, to_lower, to_info,
                        LOWER, f_lower(x), f_info(x), xls,
                        UPPER, f_upper(y), f_info(y), yus);
      ru = mul_assign_z(UPPER, upper(), to_info,
                        LOWER, f_lower(x), f_info(x), xls,
                        LOWER, f_lower(y), f_info(y), yls);
    }
  }
  else if (yls >= 0) {
    // xl < 0 < xu, 0 <= yl <= yu
    rl = mul_assign_z(LOWER, to_lower, to_info,
                      LOWER, f_lower(x), f_info(x), xls,
                      UPPER, f_upper(y), f_info(y), yus);
    ru = mul_assign_z(UPPER, upper(), to_info,
                      UPPER, f_upper(x), f_info(x), xus,
                      UPPER, f_upper(y), f_info(y), yus);
  }
  else if (yus <= 0) {
    // xl < 0 < xu, yl <= yu <= 0
    rl = mul_assign_z(LOWER, to_lower, to_info,
                      UPPER, f_upper(x), f_info(x), xus,
                      LOWER, f_lower(y), f_info(y), yls);
    ru = mul_assign_z(UPPER, upper(), to_info,
                      LOWER, f_lower(x), f_info(x), xls,
                      LOWER, f_lower(y), f_info(y), yls);
  }
  else {
    // xl < 0 < xu, yl < 0 < yu
    PPL_DIRTY_TEMP(To_Boundary, tmp);
    PPL_DIRTY_TEMP(To_Info, tmp_info);
    tmp_info.clear();
    Result tmp_r;
    tmp_r = Boundary_NS::mul_assign(LOWER, tmp, tmp_info,
                                    UPPER, f_upper(x), f_info(x),
                                    LOWER, f_lower(y), f_info(y));
    rl = Boundary_NS::mul_assign(LOWER, to_lower, to_info,
                                 LOWER, f_lower(x), f_info(x),
                                 UPPER, f_upper(y), f_info(y));
    if (gt(LOWER, to_lower, to_info, LOWER, tmp, tmp_info)) {
      const bool special = tmp_info.get_boundary_property(LOWER, SPECIAL);
      if (!special) {
        to_lower = tmp;
      }
      to_info.set_boundary_property(LOWER, SPECIAL, special);
      to_info.set_boundary_property(LOWER, OPEN,
                                    tmp_info.get_boundary_property(LOWER, OPEN));
      rl = tmp_r;
    }
    tmp_info.clear();
    tmp_r = Boundary_NS::mul_assign(UPPER, tmp, tmp_info,
                                    UPPER, f_upper(x), f_info(x),
                                    UPPER, f_upper(y), f_info(y));
    ru = Boundary_NS::mul_assign(UPPER, upper(), to_info,
                                 LOWER, f_lower(x), f_info(x),
                                 LOWER, f_lower(y), f_info(y));
    if (lt(UPPER, upper(), to_info, UPPER, tmp, tmp_info)) {
      const bool special = tmp_info.get_boundary_property(UPPER, SPECIAL);
      if (!special) {
        upper() = tmp;
      }
      to_info.set_boundary_property(UPPER, SPECIAL, special);
      to_info.set_boundary_property(UPPER, OPEN,
                                    tmp_info.get_boundary_property(UPPER, OPEN));
      ru = tmp_r;
    }
  }
  if (!to_info.get_boundary_property(LOWER, SPECIAL)) {
    assign_or_swap(lower(), to_lower);
  }
  assign_or_swap(info(), to_info);
  PPL_ASSERT(OK());
  return combine(rl, ru);
}

/*
+-----------+-----------+-----------+
|     /     |  yu < 0   |  yl > 0   |
+-----------+-----------+-----------+
|   xu<=0   |xu/yl,xl/yu|xl/yl,xu/yu|
+-----------+-----------+-----------+
|xl<=0 xu>=0|xu/yu,xl/yu|xl/yl,xu/yl|
+-----------+-----------+-----------+
|   xl>=0   |xu/yu,xl/yl|xl/yu,xu/yl|
+-----------+-----------+-----------+
*/
/*!
  \brief Enclose defined extended interval quotients.

  @satisfies PPL-SPEC-000732
  @satisfies PPL-SPEC-001717
  @satisfies PPL-SPEC-001718

  \param x The first interval operand, interpreted on entry.
  \param y The second interval operand, interpreted on entry.
  \return Established interval shape and arithmetic status claims.
*/
template <typename To_Boundary, typename To_Info>
template <Interval_Source From1, Interval_Source From2>
inline I_Result
Interval<To_Boundary, To_Info>::div_assign(const From1& x, const From2& y) {
  // Choose quotient extrema from operand signs without evaluating a zero
  // divisor endpoint. A divisor straddling zero may require a universal
  // enclosure and a singularity flag; zero-only divisors have no defined image.
  PPL_ASSERT(f_OK(x));
  PPL_ASSERT(f_OK(y));
  if (check_empty_arg(x) || check_empty_arg(y)) {
    return assign(EMPTY);
  }
  int yls = sgn_b(LOWER, f_lower(y), f_info(y));
  int yus = (yls > 0) ? 1 : sgn_b(UPPER, f_upper(y), f_info(y));
  if ((yls == 0) && (yus == 0)) {
    return assign(EMPTY);
  }
  int inf_sign = Parma_Polyhedra_Library::infinity_sign(x);
  if (inf_sign != 0) {
    if (Parma_Polyhedra_Library::infinity_sign(y) != 0) {
      return assign(EMPTY);
    }
    if (yls == -yus) {
      return set_infinities();
    }
    if ((yls < 0) || (yus < 0)) {
      inf_sign = -inf_sign;
    }
    if (inf_sign < 0) {
      return assign(MINUS_INFINITY);
    }
    else {
      return assign(PLUS_INFINITY);
    }
  }
  int xls = sgn_b(LOWER, f_lower(x), f_info(x));
  int xus = (xls > 0) ? 1 : sgn_b(UPPER, f_upper(x), f_info(x));

  PPL_DIRTY_TEMP(To_Info, to_info);
  to_info.clear();
  Result rl;
  Result ru;
  PPL_DIRTY_TEMP(To_Boundary, to_lower);
  if (yls >= 0) {
    if (xls >= 0) {
      rl = div_assign_z(LOWER, to_lower, to_info,
                        LOWER, f_lower(x), f_info(x), xls,
                        UPPER, f_upper(y), f_info(y), yus);
      ru = div_assign_z(UPPER, upper(), to_info,
                        UPPER, f_upper(x), f_info(x), xus,
                        LOWER, f_lower(y), f_info(y), yls);
    }
    else if (xus <= 0) {
      rl = div_assign_z(LOWER, to_lower, to_info,
                        LOWER, f_lower(x), f_info(x), xls,
                        LOWER, f_lower(y), f_info(y), yls);
      ru = div_assign_z(UPPER, upper(), to_info,
                        UPPER, f_upper(x), f_info(x), xus,
                        UPPER, f_upper(y), f_info(y), yus);
    }
    else {
      rl = div_assign_z(LOWER, to_lower, to_info,
                        LOWER, f_lower(x), f_info(x), xls,
                        LOWER, f_lower(y), f_info(y), yls);
      ru = div_assign_z(UPPER, upper(), to_info,
                        UPPER, f_upper(x), f_info(x), xus,
                        LOWER, f_lower(y), f_info(y), yls);
    }
  }
  else if (yus <= 0) {
    if (xls >= 0) {
      rl = div_assign_z(LOWER, to_lower, to_info,
                        UPPER, f_upper(x), f_info(x), xus,
                        UPPER, f_upper(y), f_info(y), yus);
      ru = div_assign_z(UPPER, upper(), to_info,
                        LOWER, f_lower(x), f_info(x), xls,
                        LOWER, f_lower(y), f_info(y), yls);
    }
    else if (xus <= 0) {
      rl = div_assign_z(LOWER, to_lower, to_info,
                        UPPER, f_upper(x), f_info(x), xus,
                        LOWER, f_lower(y), f_info(y), yls);
      ru = div_assign_z(UPPER, upper(), to_info,
                        LOWER, f_lower(x), f_info(x), xls,
                        UPPER, f_upper(y), f_info(y), yus);
    }
    else {
      rl = div_assign_z(LOWER, to_lower, to_info,
                        UPPER, f_upper(x), f_info(x), xus,
                        UPPER, f_upper(y), f_info(y), yus);
      ru = div_assign_z(UPPER, upper(), to_info,
                        LOWER, f_lower(x), f_info(x), xls,
                        UPPER, f_upper(y), f_info(y), yus);
    }
  }
  else {
    assign(UNIVERSE);
    return I_UNIVERSE | I_SINGULARITIES;
  }
  if (!to_info.get_boundary_property(LOWER, SPECIAL)) {
    assign_or_swap(lower(), to_lower);
  }
  assign_or_swap(info(), to_info);
  PPL_ASSERT(OK());
  return combine(rl, ru);
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000733 Returns an independently owned interval arithmetic result. */
template <typename B, typename Info, Interval_Singleton T>
inline Interval<B, Info>
operator+(const Interval<B, Info>& x, const T& y) {
  Interval<B, Info> z;
  z.add_assign(x, y);
  return z;
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000733 Returns an independently owned interval arithmetic result. */
template <typename B, typename Info, Interval_Singleton T>
inline Interval<B, Info>
operator+(const T& x, const Interval<B, Info>& y) {
  Interval<B, Info> z;
  z.add_assign(x, y);
  return z;
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000733 Returns an independently owned interval arithmetic result. */
template <typename B, typename Info>
inline Interval<B, Info>
operator+(const Interval<B, Info>& x, const Interval<B, Info>& y) {
  Interval<B, Info> z;
  z.add_assign(x, y);
  return z;
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000733 Returns an independently owned interval arithmetic result. */
template <typename B, typename Info, Interval_Singleton T>
inline Interval<B, Info>
operator-(const Interval<B, Info>& x, const T& y) {
  Interval<B, Info> z;
  z.sub_assign(x, y);
  return z;
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000733 Returns an independently owned interval arithmetic result. */
template <typename B, typename Info, Interval_Singleton T>
inline Interval<B, Info>
operator-(const T& x, const Interval<B, Info>& y) {
  Interval<B, Info> z;
  z.sub_assign(x, y);
  return z;
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000733 Returns an independently owned interval arithmetic result. */
template <typename B, typename Info>
inline Interval<B, Info>
operator-(const Interval<B, Info>& x, const Interval<B, Info>& y) {
  Interval<B, Info> z;
  z.sub_assign(x, y);
  return z;
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000733 Returns an independently owned interval arithmetic result. */
template <typename B, typename Info, Interval_Singleton T>
inline Interval<B, Info>
operator*(const Interval<B, Info>& x, const T& y) {
  Interval<B, Info> z;
  z.mul_assign(x, y);
  return z;
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000733 Returns an independently owned interval arithmetic result. */
template <typename B, typename Info, Interval_Singleton T>
inline Interval<B, Info>
operator*(const T& x, const Interval<B, Info>& y) {
  Interval<B, Info> z;
  z.mul_assign(x, y);
  return z;
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000733 Returns an independently owned interval arithmetic result. */
template <typename B, typename Info>
inline Interval<B, Info>
operator*(const Interval<B, Info>& x, const Interval<B, Info>& y) {
  Interval<B, Info> z;
  z.mul_assign(x, y);
  return z;
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000733 Returns an independently owned interval arithmetic result. */
template <typename B, typename Info, Interval_Singleton T>
inline Interval<B, Info>
operator/(const Interval<B, Info>& x, const T& y) {
  Interval<B, Info> z;
  z.div_assign(x, y);
  return z;
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000733 Returns an independently owned interval arithmetic result. */
template <typename B, typename Info, Interval_Singleton T>
inline Interval<B, Info>
operator/(const T& x, const Interval<B, Info>& y) {
  Interval<B, Info> z;
  z.div_assign(x, y);
  return z;
}

/*! \relates Parma_Polyhedra_Library::Interval
    @satisfies PPL-SPEC-000733 Returns an independently owned interval arithmetic result. */
template <typename B, typename Info>
inline Interval<B, Info>
operator/(const Interval<B, Info>& x, const Interval<B, Info>& y) {
  Interval<B, Info> z;
  z.div_assign(x, y);
  return z;
}

/*! \brief Writes empty, scalar-singleton or bracketed interval presentation.

  Return the supplied stream; output failure follows its state and exception
  mask. A singleton has no brackets, so this presentation is not in general
  an input record for operator>>(). Metadata infinities need no payload read.

  \relates Parma_Polyhedra_Library::Interval
  @satisfies PPL-SPEC-000725

  \param os
  The stream to which the representation is written.
  \param x
  The interval operand.
  \return
  The supplied stream; output failure follows its state and exception mask.
  A singleton has no brackets, so this presentation is not in general an
  input record for operator>>(). Metadata infinities need no payload read.
*/
template <typename Boundary, typename Info>
inline std::ostream&
operator<<(std::ostream& os, const Interval<Boundary, Info>& x) {
  if (check_empty_arg(x)) {
    return os << "[]";
  }
  if (x.is_singleton()) {
    output(os, x.lower(), Numeric_Format(), ROUND_NOT_NEEDED);
    return os;
  }
  os << (x.lower_is_open() ? "(" : "[");
  if (x.info().get_boundary_property(LOWER, SPECIAL)) {
    os << "-inf";
  }
  else {
    output(os, x.lower(), Numeric_Format(), ROUND_NOT_NEEDED);
  }
  os << ", ";
  if (x.info().get_boundary_property(UPPER, SPECIAL)) {
    os << "+inf";
  }
  else {
    output(os, x.upper(), Numeric_Format(), ROUND_NOT_NEEDED);
  }
  os << (x.upper_is_open() ? ")" : "]");
  return os;
}

template <typename Boundary, typename Info>
inline void
Interval<Boundary, Info>::ascii_dump(std::ostream& s) const {
  using Parma_Polyhedra_Library::ascii_dump;
  s << "info ";
  info().ascii_dump(s);
  s << " lower ";
  // A SPECIAL boundary is carried by the info flags; its numeric payload
  // need not be initialized. Serialize a defined canonical payload.
  if (Info::store_special && info().get_boundary_property(LOWER, SPECIAL)) {
    s << '0';
  }
  else {
    ascii_dump(s, lower());
  }
  s << " upper ";
  if (Info::store_special && info().get_boundary_property(UPPER, SPECIAL)) {
    s << '0';
  }
  else {
    ascii_dump(s, upper());
  }
  s << '\n';
}

template <typename Boundary, typename Info>
inline bool
Interval<Boundary, Info>::ascii_load(std::istream& s) {
  // Reload endpoint metadata before the numeric boundary payloads.
  // The format includes both payload fields even when metadata supplies
  // an infinite cut.
  using Parma_Polyhedra_Library::ascii_load;
  std::string str;
  if (!(s >> str) || (str != "info")) {
    return false;
  }
  if (!info().ascii_load(s)) {
    return false;
  }
  if (!(s >> str) || (str != "lower")) {
    return false;
  }
  if (!ascii_load(s, lower())) {
    return false;
  }
  if (!(s >> str) || (str != "upper")) {
    return false;
  }
  if (!ascii_load(s, upper())) {
    return false;
  }
  PPL_ASSERT(OK());
  return true;
}

/*! \brief
  Helper class to select the appropriate numerical type to perform
  boundary computations so as to reduce the chances of overflow without
  incurring too much overhead.
*/
template <typename Interval_Boundary_Type> struct Select_Temp_Boundary_Type;

/*!
  @satisfies PPL-SPEC-001020
*/
template <typename Interval_Boundary_Type>
struct Select_Temp_Boundary_Type {
  typedef Interval_Boundary_Type type;
};

#if PPL_SUPPORTED_DOUBLE
/*!
  @satisfies PPL-SPEC-001020
*/
template <>
struct Select_Temp_Boundary_Type<float> {
  typedef double type;
};
#endif

/*!
  @satisfies PPL-SPEC-001020
*/
template <>
struct Select_Temp_Boundary_Type<char> {
  typedef signed long long type;
};

/*!
  @satisfies PPL-SPEC-001020
*/
template <>
struct Select_Temp_Boundary_Type<signed char> {
  typedef signed long long type;
};

/*!
  @satisfies PPL-SPEC-001020
*/
template <>
struct Select_Temp_Boundary_Type<unsigned char> {
  typedef signed long long type;
};

/*!
  @satisfies PPL-SPEC-001020
*/
template <>
struct Select_Temp_Boundary_Type<signed short> {
  typedef signed long long type;
};

/*!
  @satisfies PPL-SPEC-001020
*/
template <>
struct Select_Temp_Boundary_Type<unsigned short> {
  typedef signed long long type;
};

/*!
  @satisfies PPL-SPEC-001020
*/
template <>
struct Select_Temp_Boundary_Type<signed int> {
  typedef signed long long type;
};

/*!
  @satisfies PPL-SPEC-001020
*/
template <>
struct Select_Temp_Boundary_Type<unsigned int> {
  typedef signed long long type;
};

/*!
  @satisfies PPL-SPEC-001020
*/
template <>
struct Select_Temp_Boundary_Type<signed long> {
  typedef signed long long type;
};

/*!
  @satisfies PPL-SPEC-001020
*/
template <>
struct Select_Temp_Boundary_Type<unsigned long> {
  typedef signed long long type;
};

/*!
  @satisfies PPL-SPEC-001020
*/
template <>
struct Select_Temp_Boundary_Type<unsigned long long> {
  typedef signed long long type;
};

/*! \relates Interval

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
template <typename Boundary, typename Info>
inline void
swap(Interval<Boundary, Info>& x, Interval<Boundary, Info>& y) {
  x.m_swap(y);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_INTERVAL_INLINES_HH)

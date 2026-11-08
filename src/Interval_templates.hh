/* Interval class implementation: non-inline template functions.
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

#ifndef PPL_INTERVAL_TEMPLATES_HH
#define PPL_INTERVAL_TEMPLATES_HH 1

#include "Is_Native.hh"
#include <algorithm>
#include <cmath>
#include <type_traits>

namespace Parma_Polyhedra_Library {

template <typename Boundary, typename Info>
template <typename C>
std::enable_if_t<std::is_convertible_v<const C&, const I_Constraint_Base&>,
                 I_Result>
Interval<Boundary, Info>::lower_extend(const C& c) {
  // Extend only the requested side of the interval. Convert the admitted
  // constraint outward; an already unbounded side needs no finite cutoff.
  PPL_ASSERT(OK());
  bool open{};
  switch (c.rel()) {
  case V_LGE:
    return lower_extend();
  case V_NAN:
    return I_ANY | I_EXACT | I_UNCHANGED;
  case V_GT:
    open = true;
    break;
  case V_GE: // Fall through.
  case V_EQ:
    open = false;
    break;
  default:
    PPL_UNREACHABLE;
  }
  (void) min_assign(LOWER, lower(), info(), LOWER, c.value(), f_info(c.value(), open));
  PPL_ASSERT(OK());
  return I_ANY;
}

template <typename Boundary, typename Info>
template <typename C>
std::enable_if_t<std::is_convertible_v<const C&, const I_Constraint_Base&>,
                 I_Result>
Interval<Boundary, Info>::upper_extend(const C& c) {
  // Extend only the requested side of the interval. Convert the admitted
  // constraint outward; an already unbounded side needs no finite cutoff.
  PPL_ASSERT(OK());
  bool open{};
  switch (c.rel()) {
  case V_LGE:
    return upper_extend();
  case V_NAN:
    return I_ANY | I_EXACT | I_UNCHANGED;
  case V_LT:
    open = true;
    break;
  case V_LE: // Fall through.
  case V_EQ:
    open = false;
    break;
  default:
    PPL_UNREACHABLE;
  }
  (void) max_assign(UPPER, upper(), info(), UPPER, c.value(), f_info(c.value(), open));
  PPL_ASSERT(OK());
  return I_ANY;
}

template <typename Boundary, typename Info>
template <typename From, typename Iterator>
std::enable_if_t<Is_Interval<From>::value, void>
Interval<Boundary, Info>::CC76_widening_assign(const From& y, Iterator first,
                                               Iterator last) {
  // Move an unstable endpoint outward to the next supplied threshold,
  // or to infinity when no threshold bounds it. Stable endpoints retain
  // their previous cuts.
  // We assume that `y' is contained in or equal to `*this'.
  PPL_ASSERT(contains(y));
  Interval<Boundary, Info>& x = *this;

  // Upper bound.
  if (!x.upper_is_boundary_infinity()) {
    Boundary& x_ub = x.upper();
    const Boundary& y_ub = y.upper();
    PPL_ASSERT(!y.upper_is_boundary_infinity() && y_ub <= x_ub);
    if (y_ub < x_ub) {
      const Iterator k = std::lower_bound(first, last, x_ub);
      if (k != last) {
        if (x_ub < *k) {
          x_ub = *k;
        }
      }
      else {
        (void) x.upper_extend();
      }
    }
  }

  // Lower bound.
  if (!x.lower_is_boundary_infinity()) {
    Boundary& x_lb = x.lower();
    const Boundary& y_lb = y.lower();
    PPL_ASSERT(!y.lower_is_boundary_infinity() && y_lb >= x_lb);
    if (y_lb > x_lb) {
      Iterator k = std::lower_bound(first, last, x_lb);
      if (k != last) {
        if (x_lb < *k) {
          if (k != first) {
            x_lb = *--k;
          }
          else {
            (void) x.lower_extend();
          }
        }
      }
      else {
        if (k != first) {
          x_lb = *--k;
        }
        else {
          (void) x.lower_extend();
        }
      }
    }
  }
}

template <typename Boundary, typename Info>
Interval<Boundary, Info>::Interval(const char* s) {
  // Get the lower bound.
  Boundary lower_bound;
  Result lower_r = assign_r(lower_bound, s, ROUND_DOWN);
  if ((lower_r == V_CVT_STR_UNK) || (lower_r == V_NAN)) {
    throw std::invalid_argument("PPL::Interval(const char* s)"
                                " with s invalid");
  }
  lower_r = result_relation_class(lower_r);

  // Get the upper bound.
  Boundary upper_bound;
  Result upper_r = assign_r(upper_bound, s, ROUND_UP);
  PPL_ASSERT(upper_r != V_CVT_STR_UNK && upper_r != V_NAN);
  upper_r = result_relation_class(upper_r);

  // Build the interval.
  bool lower_open = false;
  bool upper_open = false;
  bool lower_boundary_infinity = false;
  bool upper_boundary_infinity = false;
  switch (lower_r) {
  case V_EQ: // Fall through.
  case V_GE:
    break;
  case V_GT:
    lower_open = true;
    break;
  case V_GT_MINUS_INFINITY:
    lower_open = true;
    FALLTHROUGH;
    // Fall through.
  case V_EQ_MINUS_INFINITY:
    lower_boundary_infinity = true;
    break;
  case V_EQ_PLUS_INFINITY: // Fall through.
  case V_LT_PLUS_INFINITY:
    if ((upper_r == V_EQ_PLUS_INFINITY) || (upper_r == V_LT_PLUS_INFINITY)) {
      assign(UNIVERSE);
    }
    else {
      assign(EMPTY);
    }
    break;
  default:
    PPL_UNREACHABLE;
  }
  switch (upper_r) {
  case V_EQ: // Fall through.
  case V_LE:
    break;
  case V_LT:
    upper_open = true;
    break;
  case V_EQ_MINUS_INFINITY: // Fall through.
  case V_GT_MINUS_INFINITY:
    if ((lower_r == V_EQ_MINUS_INFINITY) || (lower_r == V_GT_MINUS_INFINITY)) {
      assign(UNIVERSE);
    }
    else {
      assign(EMPTY);
    }
    break;
  case V_LT_PLUS_INFINITY:
    upper_open = true;
    FALLTHROUGH;
    // Fall through.
  case V_EQ_PLUS_INFINITY:
    upper_boundary_infinity = true;
    break;
  default:
    PPL_UNREACHABLE;
  }

  if (!lower_boundary_infinity
      && !upper_boundary_infinity
      && ((lower_bound > upper_bound)
          || (lower_open && (lower_bound == upper_bound)))) {
    assign(EMPTY);
  }
  else {
    if (lower_boundary_infinity) {
      set_minus_infinity(LOWER, lower(), info(), lower_open);
    }
    else {
      Boundary_NS::assign(LOWER, lower(), info(),
                          LOWER, lower_bound, SCALAR_INFO, lower_open);
    }
    if (upper_boundary_infinity) {
      set_plus_infinity(UPPER, upper(), info(), upper_open);
    }
    else {
      Boundary_NS::assign(UPPER, upper(), info(),
                          UPPER, upper_bound, SCALAR_INFO, upper_open);
    }
  }
}


/*! \brief Reads bracketed interval text with outward endpoint conversion.

  Set failbit for malformed syntax or rejected NaN, retaining the receiver
  when rejection precedes a complete accepted record. Consumed input is not
  rewound. A singleton printed without brackets is not accepted here.

  \relates Parma_Polyhedra_Library::Interval
  @satisfies PPL-SPEC-000726

  When parsing infinities, When the policy and boundary representation
  support actual infinity points and empty intervals, equal exact infinite
  endpoints denote the signed singleton if both brackets are closed, and the
  empty interval otherwise. A finite input rounded outward to infinity is not
  an exact infinity endpoint. This rule does not impose exact parsing for
  representations that cannot hold the indicated singleton or empty result.
*/
template <typename Boundary, typename Info>
inline std::istream&
operator>>(std::istream& is, Interval<Boundary, Info>& x) {
  Boundary lower_bound;
  Boundary upper_bound;
  bool lower_boundary_infinity = false;
  bool upper_boundary_infinity = false;
  bool lower_open = false;
  bool upper_open = false;
  Result lower_r;
  Result upper_r;

  // Eat leading white space.
  char c;
  do {
    if (!is.get(c)) {
      goto fail;
    }
  } while (is_space(c));

  // Get the opening parenthesis and handle the empty interval case.
  if (c == '(') {
    lower_open = true;
  }
  else if (c == '[') {
    if (!is.get(c)) {
      goto fail;
    }
    if (c == ']') {
      // Empty interval.
      x.assign(EMPTY);
      return is;
    }
    else {
      is.unget();
    }
  }
  else {
    goto unexpected_char;
  }

  // Get the lower bound.
  lower_r = input(lower_bound, is, ROUND_DOWN);
  if ((lower_r == V_CVT_STR_UNK) || (lower_r == V_NAN)) {
    goto fail;
  }
  lower_r = result_relation_class(lower_r);

  // Match the comma separating the lower and upper bounds.
  do {
    if (!is.get(c)) {
      goto fail;
    }
  } while (is_space(c));
  if (c != ',') {
    goto unexpected_char;
  }

  // Get the upper bound.
  upper_r = input(upper_bound, is, ROUND_UP);
  if ((upper_r == V_CVT_STR_UNK) || (upper_r == V_NAN)) {
    goto fail;
  }
  upper_r = result_relation_class(upper_r);

  // Get the closing parenthesis.
  do {
    if (!is.get(c)) {
      goto fail;
    }
  } while (is_space(c));
  if (c == ')') {
    upper_open = true;
  }
  else if (c != ']') {
  unexpected_char:
    is.unget();
  fail:
    is.setstate(std::ios::failbit);
    return is;
  }
  else {
    // The closing bracket keeps the upper endpoint closed.
  }

  // Exact equal infinities are points, unless either endpoint is excluded.
  // A boundary-only infinity representation cannot hold such a singleton.
  if constexpr (Info::may_be_empty && Info::may_contain_infinity
                && !Info::store_special
                && std::numeric_limits<Boundary>::has_infinity) {
    if ((lower_r == upper_r)
        && ((lower_r == V_EQ_PLUS_INFINITY) || (lower_r == V_EQ_MINUS_INFINITY))) {
      if (lower_open || upper_open) {
        x.assign(EMPTY);
      }
      else if (lower_r == V_EQ_PLUS_INFINITY) {
        x.assign(PLUS_INFINITY);
      }
      else {
        x.assign(MINUS_INFINITY);
      }
      return is;
    }
  }

  // Build interval.
  switch (lower_r) {
  case V_EQ: // Fall through.
  case V_GE:
    break;
  case V_GT:
    lower_open = true;
    break;
  case V_GT_MINUS_INFINITY:
    lower_open = true;
    FALLTHROUGH;
    // Fall through.
  case V_EQ_MINUS_INFINITY:
    lower_boundary_infinity = true;
    break;
  case V_EQ_PLUS_INFINITY: // Fall through.
  case V_LT_PLUS_INFINITY:
    if ((upper_r == V_EQ_PLUS_INFINITY) || (upper_r == V_LT_PLUS_INFINITY)) {
      x.assign(UNIVERSE);
    }
    else {
      x.assign(EMPTY);
    }
    return is;
  default:
    PPL_UNREACHABLE;
  }
  switch (upper_r) {
  case V_EQ: // Fall through.
  case V_LE:
    break;
  case V_LT:
    upper_open = true;
    break;
  case V_GT_MINUS_INFINITY:
    upper_open = true;
    FALLTHROUGH;
    // Fall through.
  case V_EQ_MINUS_INFINITY:
    if ((lower_r == V_EQ_MINUS_INFINITY) || (lower_r == V_GT_MINUS_INFINITY)) {
      x.assign(UNIVERSE);
    }
    else {
      x.assign(EMPTY);
    }
    return is;
  case V_EQ_PLUS_INFINITY: // Fall through.
  case V_LT_PLUS_INFINITY:
    if (upper_r == V_LT_PLUS_INFINITY) {
      upper_open = true;
    }
    upper_boundary_infinity = true;
    break;
  default:
    PPL_UNREACHABLE;
  }

  if (!lower_boundary_infinity
      && !upper_boundary_infinity
      && ((lower_bound > upper_bound)
          || (lower_open && (lower_bound == upper_bound)))) {
    x.assign(EMPTY);
  }
  else {
    x.info().clear();
    if (lower_boundary_infinity) {
      set_minus_infinity(LOWER, x.lower(), x.info(), lower_open);
    }
    else {
      assign(LOWER, x.lower(), x.info(),
             LOWER, lower_bound, SCALAR_INFO, lower_open);
    }
    if (upper_boundary_infinity) {
      set_plus_infinity(UPPER, x.upper(), x.info(), upper_open);
    }
    else {
      assign(UPPER, x.upper(), x.info(),
             UPPER, upper_bound, SCALAR_INFO, upper_open);
    }
  }
  return is;
}

template <typename Boundary, typename Info>
template <typename From>
std::enable_if_t<Is_Interval<From>::value, bool>
Interval<Boundary, Info>::simplify_using_context_assign(const From& y) {
  // Weaken a bound only where the context already supplies an equally
  // strong cut, preserving the intersection while simplifying this interval.
  if (check_empty_arg(*this) || check_empty_arg(y)) {
    return false;
  }
  if (lt(UPPER, upper(), info(), LOWER, f_lower(y), f_info(y))) {
    lower_extend();
    return false;
  }
  if (gt(LOWER, lower(), info(), UPPER, f_upper(y), f_info(y))) {
    upper_extend();
    return false;
  }
  // Weakening the upper bound.
  if (!upper_is_boundary_infinity() && !y.upper_is_boundary_infinity()
      && ge(UPPER, upper(), info(), UPPER, f_upper(y), f_info(y))) {
    upper_extend();
  }
  // Weakening the lower bound.
  if (!lower_is_boundary_infinity() && !y.lower_is_boundary_infinity()
      && le(LOWER, lower(), info(), LOWER, f_lower(y), f_info(y))) {
    lower_extend();
  }
  return true;
}

template <typename Boundary, typename Info>
template <typename From>
std::enable_if_t<Is_Interval<From>::value, void>
Interval<Boundary, Info>::empty_intersection_assign(const From& y) {
  PPL_ASSERT(f_OK(y));
  if (f_is_empty(y)) {
    assign(UNIVERSE);
    return;
  }

  // Build separately so that y can alias *this. Prefer the left component
  // when both components of the complement are representable.
  for (bool left : {true, false}) {
    const Boundary_Type source_type = left ? LOWER : UPPER;
    const Boundary_Type target_type = left ? UPPER : LOWER;
    const auto& source_cut = left ? f_lower(y) : f_upper(y);
    const auto& source_info = f_info(y);
    const bool source_open = is_open(source_type, source_cut, source_info);
    Interval candidate(UNIVERSE);
    const auto commit_candidate = [&]() {
      // This is a same-policy copy, including reverse infinity payloads.
      // Do not reconvert those through outward boundary adjustment, or read
      // unused native endpoint storage under metadata-encoded infinities.
      if (!Info::store_special
          || !candidate.info().get_boundary_property(LOWER, SPECIAL)) {
        lower() = candidate.lower();
      }
      if (!Info::store_special
          || !candidate.info().get_boundary_property(UPPER, SPECIAL)) {
        upper() = candidate.upper();
      }
      info() = candidate.info();
      PPL_ASSERT(OK());
    };
    const auto assign_infinite_singleton = [&]() {
      if constexpr (!Info::store_special && Info::may_contain_infinity
                    && std::numeric_limits<Boundary>::has_infinity) {
        if (left) {
          candidate.assign(MINUS_INFINITY);
        }
        else {
          candidate.assign(PLUS_INFINITY);
        }
        if (!candidate.is_empty() && candidate.is_disjoint_from(y)) {
          commit_candidate();
          return true;
        }
      }
      return false;
    };
    if (is_boundary_infinity(source_type, source_cut, source_info)) {
      // The only value beyond an open infinite endpoint is that infinity
      // itself, for policies which include and can represent it.
      if (source_open && assign_infinite_singleton()) {
        return;
      }
      continue;
    }

    const bool reverse_infinity
      = left ? Boundary_NS::is_plus_infinity(source_type, source_cut,
                                             source_info)
             : Boundary_NS::is_minus_infinity(source_type, source_cut,
                                              source_info);
    if (reverse_infinity && !Info::may_contain_infinity) {
      // A context consisting solely of infinity cannot meet a real interval.
      assign(UNIVERSE);
      return;
    }

    Boundary& cut = left ? candidate.upper() : candidate.lower();
    candidate.info().clear_boundary_properties(target_type);
    // Complement endpoints require inward rounding: outward rounding could
    // introduce context values, especially across different boundary types.
    const Rounding_Dir direction = left ? ROUND_DOWN : ROUND_UP;
    const Result converted
      = assign_r(cut, source_cut, direction | ROUND_STRICT_RELATION);
    if (!result_representable(converted) || is_not_a_number(cut)) {
      if (assign_infinite_singleton()) {
        return;
      }
      continue;
    }
    const bool same_cut
      = eq(target_type, cut, SCALAR_INFO,
           source_type, source_cut, SCALAR_INFO);
    const bool needs_open = same_cut && !source_open;
    if (needs_open && Info::store_open) {
      candidate.info().set_boundary_property(target_type, OPEN);
    }
    else if (needs_open
             && !is_open(target_type, cut, candidate.info())) {
      typedef typename std::remove_cv<typename std::remove_reference
        <decltype(Native_Checked_From_Wrapper<Boundary>::raw_value(cut))>
          ::type>::type Raw_Boundary;
      Result stepped;
      if constexpr (std::is_floating_point<Raw_Boundary>::value) {
        const Raw_Boundary raw
          = Native_Checked_From_Wrapper<Boundary>::raw_value(cut);
        Raw_Boundary adjacent = raw;
        if (reverse_infinity) {
          adjacent = left ? std::numeric_limits<Raw_Boundary>::max()
                          : -std::numeric_limits<Raw_Boundary>::max();
        }
        else if constexpr (Is_Native<Raw_Boundary>::value) {
          // Native nextafter can fail at format transitions. Use the exact
          // representation helpers for configured supported native types.
          if (left) {
            Checked::pred_float(adjacent);
          }
          else {
            Checked::succ_float(adjacent);
          }
        }
        else {
          const Raw_Boundary toward = left
            ? -std::numeric_limits<Raw_Boundary>::infinity()
            : std::numeric_limits<Raw_Boundary>::infinity();
          adjacent = std::nextafter(raw, toward);
        }
        stepped = assign_r(cut, adjacent, ROUND_NOT_NEEDED);
      }
      else if (reverse_infinity
               && std::numeric_limits<Boundary>::is_bounded) {
        stepped = assign_r(cut, left ? std::numeric_limits<Boundary>::max()
                                    : std::numeric_limits<Boundary>::min(),
                           ROUND_NOT_NEEDED);
      }
      else {
        // Integer endpoints have an immediate predecessor/successor.
        // Dense closed-only rational policies have no maximal cutoff;
        // moving by one is a deterministic safe interior approximation.
        if (left) {
          stepped = sub_assign_r(cut, cut, Boundary(1), direction);
        }
        else {
          stepped = add_assign_r(cut, cut, Boundary(1), direction);
        }
      }
      if (!result_representable(stepped) || (result_overflow(stepped) != 0)) {
        // An extended checked integer can reserve the next payload for
        // infinity. Although finite stepping overflowed, that singleton
        // remains a representable complement of a finite context endpoint.
        if (assign_infinite_singleton()) {
          return;
        }
        continue;
      }
    }
    else {
      // The candidate already excludes the context endpoint; no boundary adjustment is needed.
    }
    if (!Info::may_contain_infinity
        && (left ? Parma_Polyhedra_Library::is_minus_infinity(cut)
                 : Parma_Polyhedra_Library::is_plus_infinity(cut))) {
      continue;
    }
    if (!candidate.is_empty() && candidate.is_disjoint_from(y)) {
      commit_candidate();
      return;
    }
  }
  assign(EMPTY);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_INTERVAL_TEMPLATES_HH)

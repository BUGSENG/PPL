/* Test empty-box context simplification with closed real interval bounds.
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

#include "ppl_test.hh"

namespace {

#if PPL_CAN_CONTROL_FPU &&                                                   \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)

/*!
  \brief Closed finite endpoints and empty intervals are both documented
    Interval features. Retain the ordinary real policy's exclusion of actual
    infinities.
  @verifies PPL-SPEC-000723
*/
struct Empty_Closed_Real_Info_Policy
  : Floating_Real_Open_Interval_Info_Policy {
  static constexpr bool store_open = false;
};

/*!
  \brief Check closed-real interval context search against the empty meet.
  @verifies PPL-SPEC-000723
*/
typedef Interval_Info_Bitset<unsigned int, Empty_Closed_Real_Info_Policy>
  Empty_Closed_Real_Info;

/*!
  \brief Check closed-real interval context search against the empty meet.
  \tparam Native Scalar or control type selected for this verification
    family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000723
*/
template <typename Native>
bool
closed_context_search_has_no_false_nonempty_complement() {
  typedef Interval<Native, Empty_Closed_Real_Info> Closed_Interval;
  typedef Box<Closed_Interval> Closed_Box;
  const Variable A(0), B(1), C(2);
  const Native lowest = std::numeric_limits<Native>::lowest();
  const Native highest = std::numeric_limits<Native>::max();
  Closed_Interval finite;
  finite.build(i_constraint(GREATER_OR_EQUAL, lowest),
               i_constraint(LESS_OR_EQUAL, highest));
  if (!finite.OK() || finite.is_empty() || finite.is_universe()) {
    return false;
  }

  Closed_Box saturated_context(2);
  saturated_context.set_interval(A, finite);
  saturated_context.set_interval(B, finite);
  const Closed_Box saved_saturated_context(saturated_context);
  Closed_Box empty_result(2, EMPTY);
  // Any nonempty closed interval disjoint from [lowest,max] needs a
  // finite cutoff outside that representable range. With no actual
  // infinities, neither complement component has such a cutoff.
  if (empty_result.simplify_using_context_assign(saturated_context) ||
      !empty_result.is_empty() || !empty_result.OK() ||
      saturated_context != saved_saturated_context) {
    return false;
  }

  Closed_Box later_separator(3);
  later_separator.set_interval(A, finite);
  later_separator.add_constraint(B >= 0);
  later_separator.add_constraint(B <= 1);
  later_separator.add_constraint(C == 4);
  const Closed_Box saved_later_separator(later_separator);
  Closed_Box enlarged_empty(3, EMPTY);
  // The saturated first coordinate cannot separate the boxes, but the
  // second coordinate has nonempty representable closed complements.
  if (enlarged_empty.simplify_using_context_assign(later_separator) ||
      enlarged_empty.is_empty() || !enlarged_empty.OK() ||
      later_separator != saved_later_separator ||
      !enlarged_empty.get_interval(A).is_universe() ||
      !enlarged_empty.get_interval(C).is_universe()) {
    return false;
  }
  // Only B can separate these boxes: A and C are unrestricted in the
  // result, and every context interval is nonempty. Check strict separation
  // from the literal closed interval [0,1]. Converting native extrema or
  // subnormal cutoffs to bounded polyhedral coefficients can overflow.
  const Closed_Interval& separator = enlarged_empty.get_interval(B);
  return (!separator.upper_is_boundary_infinity() &&
          separator.upper() < Native(0)) ||
         (!separator.lower_is_boundary_infinity() &&
          separator.lower() > Native(1));
}

#endif // PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
/*!
  \brief || PPL_SUPPORTED_LONG_DOUBLE)
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000723
*/
bool
closed_real_context_search_preserves_the_empty_meet() {
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  if (!closed_context_search_has_no_false_nonempty_complement<float>()) {
    return false;
  }
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  if (!closed_context_search_has_no_false_nonempty_complement<double>()) {
    return false;
  }
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  if (!closed_context_search_has_no_false_nonempty_complement<
        long double>()) {
    return false;
  }
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
#if !(PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || \
                              PPL_SUPPORTED_LONG_DOUBLE))
  nout
    << "No supported native floating type: closed-real context body inactive.\n";
#endif // !(PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT ||
       // PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE))
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(closed_real_context_search_preserves_the_empty_meet);
END_MAIN

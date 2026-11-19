/* Shared inactive-bound interval and linear-form codec controls.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#ifndef PPL_TEST_INACTIVE_BOUND_CODEC_HH
#define PPL_TEST_INACTIVE_BOUND_CODEC_HH 1

#include "ppl_header.hh"
#include <memory>
#include <sstream>
#include <string>

namespace PPL_Test_Inactive_Bound_Codec {

using namespace Parma_Polyhedra_Library;

/* @verifies PPL-SPEC-000727
   @verifies PPL-SPEC-000728 */
struct No_Serialized_Cardinality_Cache_Policy
  : Rational_Interval_Info_Policy {
  static constexpr bool cache_empty = false;
  static constexpr bool cache_singleton = false;
};

/*!
  @verifies PPL-SPEC-000937
*/
using No_Serialized_Cardinality_Cache_Info =
  Interval_Info_Bitset<unsigned int, No_Serialized_Cardinality_Cache_Policy>;

/*!
  @verifies PPL-SPEC-000937
*/
template <typename Type>
bool
has_expected_integer_interval_state(const Type& value, unsigned state) {
  if (!value.OK()) {
    return false;
  }
  if (state == 3) {
    return value.is_empty();
  }
  if (value.is_empty()) {
    return false;
  }
  if (state == 0) {
    return value.is_universe();
  }
  if (state == 1) {
    return !value.lower_is_boundary_infinity() && value.lower() == 5 &&
           !value.lower_is_open() && value.upper_is_boundary_infinity();
  }
  if (state == 2) {
    return value.lower_is_boundary_infinity() &&
           !value.upper_is_boundary_infinity() && value.upper() == 5 &&
           !value.upper_is_open();
  }
  if (state == 4) {
    return value.is_bounded() && value.lower() == -3 && value.upper() == 7 &&
           !value.lower_is_open() && !value.upper_is_open();
  }
  return value.is_singleton() && value.lower() == 5 && value.upper() == 5;
}

/*!
  @verifies PPL-SPEC-000937
*/
template <typename Info>
bool
integer_inactive_bound_codec_control(bool form_codec) {
  using Type = Interval<int, Info>;
  for (unsigned initialized = 0; initialized != 2; ++initialized) {
    for (unsigned state = 0; state != 6; ++state) {
      // Direct UNIVERSE construction reproduces the Memcheck report.
      // The second history gives inactive bounds defined stale values,
      // making canonicalization independently observable without Memcheck.
      const auto value =
        initialized ? std::make_unique<Type>(83)
                    : std::make_unique<Type>(state == 3 ? EMPTY : UNIVERSE);
      if (initialized) {
        value->assign(state == 3 ? EMPTY : UNIVERSE);
      }
      if (state == 1) {
        value->refine_existential(GREATER_OR_EQUAL, 5);
      } else if (state == 2) {
        value->refine_existential(LESS_OR_EQUAL, 5);
      } else if (state == 4) {
        value->refine_existential(GREATER_OR_EQUAL, -3);
        value->refine_existential(LESS_OR_EQUAL, 7);
      } else if (state == 5) {
        value->refine_existential(GREATER_OR_EQUAL, 5);
        value->refine_existential(LESS_OR_EQUAL, 5);
      }
      if (!has_expected_integer_interval_state(*value, state)) {
        return false;
      }
      std::ostringstream dump;
      if (form_codec) {
        const Linear_Form<Type> original(*value);
        original.ascii_dump(dump);
        Linear_Form<Type> restored(Variable(63));
        std::istringstream input(dump.str());
        if (!restored.ascii_load(input) || !restored.OK() ||
            restored.space_dimension() != 0 ||
            !has_expected_integer_interval_state(
              restored.inhomogeneous_term(), state)) {
          return false;
        }
      } else {
        value->ascii_dump(dump);
        Type restored(0);
        std::istringstream input(dump.str());
        if (!restored.ascii_load(input) ||
            !has_expected_integer_interval_state(restored, state)) {
          return false;
        }
      }
      std::istringstream payload(dump.str());
      if (form_codec) {
        dimension_type dimension;
        if (!(payload >> dimension) || dimension != 0) {
          return false;
        }
      }
      std::string info_label, info_bits, lower_label, upper_label;
      int lower_payload, upper_payload;
      if (!(payload >> info_label >> info_bits >> lower_label >>
            lower_payload >> upper_label >> upper_payload) ||
          info_label != "info" || lower_label != "lower" ||
          upper_label != "upper") {
        return false;
      }
      // Zero is the documented numeric placeholder for a SPECIAL bound;
      // the flags, not the discarded raw payload, carry the infinity.
      if (value->lower_is_boundary_infinity() && lower_payload != 0) {
        return false;
      }
      if (value->upper_is_boundary_infinity() && upper_payload != 0) {
        return false;
      }
    }
  }
  return true;
}

} // namespace PPL_Test_Inactive_Bound_Codec

#endif // !defined(PPL_TEST_INACTIVE_BOUND_CODEC_HH)

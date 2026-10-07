/* IEC 559 floating point format related functions:
   non-inline template functions.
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

#ifndef PPL_Float_templates_hh
#define PPL_Float_templates_hh 1

#include "Variable_defs.hh"
#include "Linear_Form_defs.hh"
#include <array>
#include <cmath>

namespace Parma_Polyhedra_Library {

namespace Implementation {

// Keep the legacy descriptor contract: only radix, bias and mantissa bits
// are required, including descriptors without a Floating_Point_Format tag.
template <typename FP_Interval_Type>
FP_Interval_Type
absolute_error_interval(unsigned base, int exponent_bias,
                        unsigned mantissa_bits) {
  typedef typename FP_Interval_Type::boundary_type Boundary;
  const int exponent = 1 - exponent_bias - static_cast<int>(mantissa_bits);
  Boundary omega;
  if (base != 0 && (base & (base - 1)) == 0) {
    // Binary and hexadecimal radices have exact power-of-two errors.
    omega = std::ldexp(static_cast<Boundary>(1),
                       static_cast<int>(msb_position(base))*exponent);
  }
  else {
    // Other custom descriptor radices retain the legacy pow computation.
    omega = std::pow(static_cast<Boundary>(base),
                     static_cast<Boundary>(exponent));
  }
  omega = std::max(omega, std::numeric_limits<Boundary>::denorm_min());
  // Construct the bounded result directly: build(constraint, constraint)
  // temporarily creates UNIVERSE, which some interval policies forbid.
  FP_Interval_Type result(-omega);
  result.join_assign(omega);
  return result;
}

} // namespace Implementation

template <typename FP_Interval_Type>
const FP_Interval_Type& compute_absolute_error(
                        const Floating_Point_Format analyzed_format) {
  // Explicit flags avoid interval comparisons on warm lookups and also
  // support policies that forbid EMPTY.  Zero only initializes storage.
  static PPL_TLS const FP_Interval_Type ZERO_INTERVAL = FP_Interval_Type(0);
  // Cached results for each different analyzed format.
  static PPL_TLS FP_Interval_Type ieee754_half_result = ZERO_INTERVAL;
  static PPL_TLS FP_Interval_Type ieee754_single_result = ZERO_INTERVAL;
  static PPL_TLS FP_Interval_Type ieee754_double_result = ZERO_INTERVAL;
  static PPL_TLS FP_Interval_Type ibm_single_result = ZERO_INTERVAL;
  static PPL_TLS FP_Interval_Type ieee754_quad_result = ZERO_INTERVAL;
  static PPL_TLS FP_Interval_Type intel_double_extended_result = ZERO_INTERVAL;

  static PPL_TLS std::array<bool, IBM_SINGLE + 1> initialized = {};

  FP_Interval_Type* to_compute = nullptr;
  // Get the necessary information on the analyzed's format.
  unsigned int f_base;
  int f_exponent_bias;
  unsigned int f_mantissa_bits;
  switch (analyzed_format) {
    case IEEE754_HALF:
      if (initialized[IEEE754_HALF]) {
        return ieee754_half_result;
      }
      to_compute = &ieee754_half_result;
      f_base = float_ieee754_half::BASE;
      f_exponent_bias = float_ieee754_half::EXPONENT_BIAS;
      f_mantissa_bits = float_ieee754_half::MANTISSA_BITS;
      break;
    case IEEE754_SINGLE:
      if (initialized[IEEE754_SINGLE]) {
        return ieee754_single_result;
      }

      to_compute = &ieee754_single_result;
      f_base = float_ieee754_single::BASE;
      f_exponent_bias = float_ieee754_single::EXPONENT_BIAS;
      f_mantissa_bits = float_ieee754_single::MANTISSA_BITS;
      break;
    case IEEE754_DOUBLE:
      if (initialized[IEEE754_DOUBLE]) {
        return ieee754_double_result;
      }

      to_compute = &ieee754_double_result;
      f_base = float_ieee754_double::BASE;
      f_exponent_bias = float_ieee754_double::EXPONENT_BIAS;
      f_mantissa_bits = float_ieee754_double::MANTISSA_BITS;
      break;
    case IBM_SINGLE:
      if (initialized[IBM_SINGLE]) {
        return ibm_single_result;
      }

      to_compute = &ibm_single_result;
      f_base = float_ibm_single::BASE;
      f_exponent_bias = float_ibm_single::EXPONENT_BIAS;
      f_mantissa_bits = float_ibm_single::MANTISSA_BITS;
      break;
    case IEEE754_QUAD:
      if (initialized[IEEE754_QUAD]) {
        return ieee754_quad_result;
      }

      to_compute = &ieee754_quad_result;
      f_base = float_ieee754_quad::BASE;
      f_exponent_bias = float_ieee754_quad::EXPONENT_BIAS;
      f_mantissa_bits = float_ieee754_quad::MANTISSA_BITS;
      break;
    case INTEL_DOUBLE_EXTENDED:
      if (initialized[INTEL_DOUBLE_EXTENDED]) {
        return intel_double_extended_result;
      }

      to_compute = &intel_double_extended_result;
      f_base = float_intel_double_extended::BASE;
      f_exponent_bias = float_intel_double_extended::EXPONENT_BIAS;
      f_mantissa_bits = float_intel_double_extended::MANTISSA_BITS;
      break;
    default:
      throw std::invalid_argument("compute_absolute_error(): "
                                  "unsupported floating point format.");
  }

  PPL_ASSERT(to_compute != nullptr);

  *to_compute = Implementation::absolute_error_interval<FP_Interval_Type>
    (f_base, f_exponent_bias, f_mantissa_bits);
  initialized[analyzed_format] = true;
  return *to_compute;
}

template <typename FP_Interval_Type>
void
discard_occurrences(std::map<dimension_type,
                             Linear_Form<FP_Interval_Type> >& lf_store,
                    Variable var) {
  typedef Linear_Form<FP_Interval_Type> FP_Linear_Form;
  typedef typename std::map<dimension_type, FP_Linear_Form>::iterator Iter;
  for (Iter i = lf_store.begin(); i != lf_store.end(); ) {
    if ((i->second).coefficient(var) != 0) {
      i = lf_store.erase(i);
    }
    else {
      ++i;
    }
  }
}

// Neither store records which keys changed, and a missing right-hand key
// must also invalidate the left-hand form.  Scan every left-hand key so
// joining arbitrary stores cannot retain an unproved symbolic equality.
template <typename FP_Interval_Type>
void upper_bound_assign(std::map<dimension_type,
                                 Linear_Form<FP_Interval_Type> >& ls1,
                        const std::map<dimension_type,
                                       Linear_Form<FP_Interval_Type> >& ls2) {
  typedef Linear_Form<FP_Interval_Type> FP_Linear_Form;
  typedef typename std::map<dimension_type, FP_Linear_Form>::iterator Iter;
  typedef typename std::map<dimension_type,
                            FP_Linear_Form>::const_iterator Const_Iter;

  Const_Iter i2_end = ls2.end();
  for (Iter i1 = ls1.begin(), i1_end = ls1.end(); i1 != i1_end; ) {
    Const_Iter i2 = ls2.find(i1->first);
    if ((i2 == i2_end) || (i1->second != i2->second)) {
      i1 = ls1.erase(i1);
    }
    else {
      ++i1;
    }
  }
}

namespace Implementation {

// Select a bounded operand for intervalization.  Widths are heuristics:
// compute outward half-width enclosures through interval arithmetic, avoiding
// overflowing full-width subtraction even for policies that forbid infinity.
// Compare finite upper bounds; if both full widths exceed the boundary range,
// or they tie, choose the first operand.
template <typename FP_Interval_Type>
bool
select_multiplication_operand(const FP_Interval_Type& first,
                              const FP_Interval_Type& second,
                              bool& intervalize_first) {
  if (!first.is_bounded()) {
    intervalize_first = false;
    return second.is_bounded();
  }
  intervalize_first = true;
  if (!second.is_bounded() || first.is_empty() || second.is_empty()) {
    return true;
  }
  typedef typename FP_Interval_Type::boundary_type Boundary;
  const FP_Interval_Type half(static_cast<Boundary>(0.5));
  const auto half_width = [&half](const FP_Interval_Type& operand) {
    FP_Interval_Type upper(operand.upper());
    upper *= half;
    FP_Interval_Type lower(operand.lower());
    lower *= half;
    upper -= lower;
    return upper;
  };
  const FP_Interval_Type first_width = half_width(first);
  const FP_Interval_Type second_width = half_width(second);
  FP_Interval_Type largest_half_width(std::numeric_limits<Boundary>::max());
  largest_half_width *= half;
  const bool first_representable = first_width.is_bounded()
    && first_width.upper() <= largest_half_width.lower();
  const bool second_representable = second_width.is_bounded()
    && second_width.upper() <= largest_half_width.lower();
  if (first_representable && second_representable) {
    intervalize_first = first_width.upper() <= second_width.upper();
  }
  else if (first_representable != second_representable) {
    intervalize_first = first_representable;
  }
  return true;
}

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_Float_templates_hh)

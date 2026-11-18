/* IEC 559 floating point format related functions:
   non-inline template functions.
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

#ifndef PPL_FLOAT_TEMPLATES_HH
#define PPL_FLOAT_TEMPLATES_HH 1

#include "Rounding_Dir_defs.hh"
#include "Variable_defs.hh"
#include "Linear_Form_defs.hh"
#include <array>
#include <cmath>

namespace Parma_Polyhedra_Library {

namespace Implementation {

/*! \brief Returns an interval enclosing the signed radix-power radius.

  \param base The integer radix \f$b\f$, which shall be at least two.
  \param exponent The signed exponent \f$e\f$ of the radix power.

  For a negative exponent, the reciprocal of the base is enclosed first,
  avoiding an overflowing positive power as an intermediate value.
  Exponentiation by squaring encloses the positive power; reflection and
  an interval hull then enclose both signs.

  The computation temporarily selects the PPL upward rounding direction
  when necessary, restoring the caller's direction on return or exception.

  \return An interval enclosing \f$[-b^e,b^e]\f$. The narrowest representable
  enclosure is not promised. The interval type's outward arithmetic,
  initialization and range prerequisites shall apply.

  @satisfies PPL-SPEC-001010 Encloses the custom-radix relative-error unit.
  @satisfies PPL-SPEC-001012 Encloses the custom-radix absolute-error radius.
*/
template <typename FP_Interval_Type>
FP_Interval_Type
radix_power_error_interval(unsigned base, int exponent) {
#if PPL_CAN_CONTROL_FPU
  struct Rounding_Guard {
    const fpu_rounding_direction_type saved;
    const bool changed;
    Rounding_Guard()
      : saved(fpu_get_rounding_direction()),
        changed(saved != round_fpu_dir(ROUND_UP)) {
      if (changed) {
        fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
      }
    }
    ~Rounding_Guard() {
      if (changed) {
        fpu_set_rounding_direction(saved);
      }
    }
  } rounding_guard;
#endif
  FP_Interval_Type power(1);
  FP_Interval_Type factor(base);
  unsigned long n = (exponent < 0)
    ? (0UL - static_cast<unsigned long>(exponent))
    : static_cast<unsigned long>(exponent);
  if (exponent < 0) {
    factor.div_assign(power, factor);
  }
  while (n != 0) {
    if ((n & 1) != 0) {
      power *= factor;
    }
    n >>= 1;
    if (n != 0) {
      factor *= factor;
    }
  }
  FP_Interval_Type negative(power);
  negative.neg_assign(power);
  power.join_assign(negative);
  return power;
}

/*! \brief Returns a symmetric enclosure of an absolute-error radix power.

  The radius encloses \f$\mathrm{base}^{\mathrm{exponent}}\f$, increased when
  necessary to the boundary type's smallest positive subnormal. The interval
  arithmetic's initialization, FPU direction and range prerequisites apply.

  @satisfies PPL-SPEC-001012 Encloses the descriptor absolute-error radius.

  \param base
  The base offset or radix used by the operation.
  \param exponent
  The power to which the base is raised.
  \return
  A symmetric enclosure of an absolute-error radix power.
*/
template <typename FP_Interval_Type>
FP_Interval_Type
absolute_error_interval(unsigned base, int exponent) {
  typedef typename FP_Interval_Type::boundary_type Boundary;
  Boundary omega;
  if ((base != 0) && ((base & (base - 1)) == 0)) {
    // Binary and hexadecimal radices have exact power-of-two errors.
    omega = std::ldexp(static_cast<Boundary>(1),
                       static_cast<int>(msb_position(base))*exponent);
  }
  else {
    FP_Interval_Type result
      = radix_power_error_interval<FP_Interval_Type>(base, exponent);
    const Boundary minimum = std::numeric_limits<Boundary>::denorm_min();
    result.join_assign(-minimum);
    result.join_assign(minimum);
    return result;
  }
  omega = std::max(omega, std::numeric_limits<Boundary>::denorm_min());
  // Construct the bounded result directly: build(constraint, constraint)
  // temporarily creates UNIVERSE, which some interval policies forbid.
  FP_Interval_Type result(-omega);
  result.join_assign(omega);
  return result;
}

} // namespace Implementation

/*!
    @satisfies PPL-SPEC-001013
*/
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
  int f_absolute_exponent;
  switch (analyzed_format) {
    case IEEE754_HALF:
      if (initialized[IEEE754_HALF]) {
        return ieee754_half_result;
      }
      to_compute = &ieee754_half_result;
      f_base = float_ieee754_half::BASE;
      f_absolute_exponent
        = Implementation::Floating_Point_Error_Parameters<float_ieee754_half>
          ::ABSOLUTE_EXPONENT;
      break;
    case IEEE754_SINGLE:
      if (initialized[IEEE754_SINGLE]) {
        return ieee754_single_result;
      }

      to_compute = &ieee754_single_result;
      f_base = float_ieee754_single::BASE;
      f_absolute_exponent
        = Implementation::Floating_Point_Error_Parameters<float_ieee754_single>
          ::ABSOLUTE_EXPONENT;
      break;
    case IEEE754_DOUBLE:
      if (initialized[IEEE754_DOUBLE]) {
        return ieee754_double_result;
      }

      to_compute = &ieee754_double_result;
      f_base = float_ieee754_double::BASE;
      f_absolute_exponent
        = Implementation::Floating_Point_Error_Parameters<float_ieee754_double>
          ::ABSOLUTE_EXPONENT;
      break;
    case IBM_SINGLE:
      if (initialized[IBM_SINGLE]) {
        return ibm_single_result;
      }

      to_compute = &ibm_single_result;
      f_base = float_ibm_single::BASE;
      f_absolute_exponent
        = Implementation::Floating_Point_Error_Parameters<float_ibm_single>
          ::ABSOLUTE_EXPONENT;
      break;
    case IEEE754_QUAD:
      if (initialized[IEEE754_QUAD]) {
        return ieee754_quad_result;
      }

      to_compute = &ieee754_quad_result;
      f_base = float_ieee754_quad::BASE;
      f_absolute_exponent
        = Implementation::Floating_Point_Error_Parameters<float_ieee754_quad>
          ::ABSOLUTE_EXPONENT;
      break;
    case INTEL_DOUBLE_EXTENDED:
      if (initialized[INTEL_DOUBLE_EXTENDED]) {
        return intel_double_extended_result;
      }

      to_compute = &intel_double_extended_result;
      f_base = float_intel_double_extended::BASE;
      f_absolute_exponent
        = Implementation::Floating_Point_Error_Parameters<float_intel_double_extended>
          ::ABSOLUTE_EXPONENT;
      break;
    default:
      throw std::invalid_argument("compute_absolute_error(): "
                                  "unsupported floating point format.");
  }

  PPL_ASSERT(to_compute != nullptr);

  *to_compute = Implementation::absolute_error_interval<FP_Interval_Type>
    (f_base, f_absolute_exponent);
  initialized[analyzed_format] = true;
  return *to_compute;
}

/*! \brief Erases symbolic bindings whose form depends on var.

  A coefficient unequal to singleton zero counts as a dependency, including
  an uncertain coefficient containing zero. Preserve every other binding;
  references to erased forms become invalid. Valid form and key prerequisites
  apply, and a coordinate beyond a form's dimension has zero coefficient.

  @satisfies PPL-SPEC-000988

  \param lf_store
  Storage retaining the linear forms used by the operation.
  \param var
  The variable whose coefficient or dimension is selected.
*/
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

/*!
    @satisfies PPL-SPEC-000990
*/
/*! \brief Retains only left-store bindings with an equal form in the right store.

  Erase absent keys and unequal forms, without adding right-only bindings.
  Self-join preserves every binding. Equality ignores trailing zero
  coefficients according to Linear_Form's contract. Comparisons can throw
  after earlier erasures; no whole-store rollback is promised.

  \param ls1
  The first linear system.
  \param ls2
  The second linear system.
*/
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

/*! \if Include_Implementation_Details
  \brief Selects a bounded multiplication operand for intervalization.

  Return false only when neither input is bounded. Otherwise set
  intervalize_first to select the bounded scalar operand. When both are
  bounded and nonempty, compare outward half-width enclosures to avoid a
  full-width subtraction overflow. Prefer the only representable full width,
  or the narrower upper width; ties and two excessive widths select first.
  This heuristic does not promise an optimal abstraction. Interval numerical
  and FPU prerequisites apply.

  @satisfies PPL-SPEC-001007

  \endif

  \param first
  The iterator at the beginning of the input range.
  \param second
  The second operand.
  \param intervalize_first
  Whether the first operand must be intervalized before multiplication.
  \return
  False only when neither input is bounded. Otherwise set intervalize_first
  to select the bounded scalar operand. When both are bounded and nonempty,
  compare outward half-width enclosures to avoid a full-width subtraction
  overflow. Prefer the only representable full width, or the narrower upper
  width; ties and two excessive widths select first. This heuristic does not
  promise an optimal abstraction. Interval numerical and FPU prerequisites
  apply.
*/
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
  // -E> deliberate B.NOMAGICC 1 The interval is initialized to exactly one half.
  const FP_Interval_Type half(static_cast<Boundary>(0.5));
  const auto half_width = [&half](const FP_Interval_Type& operand) {
    // Scale the endpoints before subtracting so a representable half-width
    // need not pass through an overflowing full-width subtraction.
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
    && (first_width.upper() <= largest_half_width.lower());
  const bool second_representable = second_width.is_bounded()
    && (second_width.upper() <= largest_half_width.lower());
  if (first_representable && second_representable) {
    intervalize_first = first_width.upper() <= second_width.upper();
  }
  else if (first_representable != second_representable) {
    intervalize_first = first_representable;
  }
  else {
    // Neither width is representable; retain the default choice of the first operand.
  }
  return true;
}

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_FLOAT_TEMPLATES_HH)

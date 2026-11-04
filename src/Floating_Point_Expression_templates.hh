/* Floating_Point_Expression class implementation:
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

#ifndef PPL_FLOATING_POINT_EXPRESSION_TEMPLATES_HH
#define PPL_FLOATING_POINT_EXPRESSION_TEMPLATES_HH 1

#include "Linear_Form_defs.hh"
#include <cmath>

namespace Parma_Polyhedra_Library {

template<typename FP_Interval_Type, typename FP_Format>
void
Floating_Point_Expression<FP_Interval_Type, FP_Format>
::relative_error(const FP_Linear_Form& lf, FP_Linear_Form& result) {
  // Apply the relative-error interval to each coefficient independently.
  // Snapshot an aliased source before updating the result coefficients.

  if (&lf == &result) {
    FP_Linear_Form error;
    relative_error(lf, error);
    result.m_swap(error);
    return;
  }

  FP_Interval_Type error_propagator;
  if ((FP_Format::BASE & (FP_Format::BASE - 1)) == 0) {
    const boundary_type lb = static_cast<boundary_type>(
      -pow(FP_Format::BASE,
           static_cast<boundary_type>(Implementation::Floating_Point_Error_Parameters
                                     <FP_Format>::RELATIVE_EXPONENT)));
    error_propagator.build(i_constraint(GREATER_OR_EQUAL, lb),
                           i_constraint(LESS_OR_EQUAL, -lb));
  }
  else {
    error_propagator = Implementation::radix_power_error_interval<FP_Interval_Type>
      (FP_Format::BASE, Implementation::Floating_Point_Error_Parameters
                       <FP_Format>::RELATIVE_EXPONENT);
  }

  // Handle the inhomogeneous term.
  const FP_Interval_Type* current_term = &lf.inhomogeneous_term();
  assert(current_term->is_bounded());

  FP_Interval_Type
    current_multiplier(std::max(std::abs(current_term->lower()),
                                std::abs(current_term->upper())));
  FP_Linear_Form current_result_term(current_multiplier);
  current_result_term *= error_propagator;
  result = FP_Linear_Form(current_result_term);

  // Handle the other terms.
  dimension_type dimension = lf.space_dimension();
  for (dimension_type i = 0; i < dimension; ++i) {
    current_term = &lf.coefficient(Variable(i));
    assert(current_term->is_bounded());
    current_multiplier
      = FP_Interval_Type(std::max(std::abs(current_term->lower()),
                                  std::abs(current_term->upper())));
    current_result_term = FP_Linear_Form(Variable(i));
    current_result_term *= current_multiplier;
    current_result_term *= error_propagator;
    result += current_result_term;
  }

  return;
}

template<typename FP_Interval_Type, typename FP_Format>
void
Floating_Point_Expression<FP_Interval_Type, FP_Format>
::intervalize(const FP_Linear_Form& lf,
              const FP_Interval_Abstract_Store& store,
              FP_Interval_Type& result) {
  // Enclose each coefficient-times-variable term with interval arithmetic
  // and accumulate it with the constant term. Correlations not represented
  // by the interval store are conservatively lost.
  result = FP_Interval_Type(lf.inhomogeneous_term());
  dimension_type dimension = lf.space_dimension();
  assert(dimension <= store.space_dimension());
  for (dimension_type i = 0; i < dimension; ++i) {
    FP_Interval_Type current_addend = lf.coefficient(Variable(i));
    const FP_Interval_Type& curr_int = store.get_interval(Variable(i));
    current_addend *= curr_int;
    result += current_addend;
  }

  return;
}

template<typename FP_Interval_Type, typename FP_Format>
FP_Interval_Type
Floating_Point_Expression<FP_Interval_Type, FP_Format>
::compute_absolute_error() {
  return Implementation::absolute_error_interval<FP_Interval_Type>
    (FP_Format::BASE, Implementation::Floating_Point_Error_Parameters<FP_Format>
                     ::ABSOLUTE_EXPONENT);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_FLOATING_POINT_EXPRESSION_TEMPLATES_HH)

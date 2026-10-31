/* Difference_Floating_Point_Expression class implementation:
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

#ifndef PPL_DIFFERENCE_FLOATING_POINT_EXPRESSION_TEMPLATES_HH
#define PPL_DIFFERENCE_FLOATING_POINT_EXPRESSION_TEMPLATES_HH 1

namespace Parma_Polyhedra_Library {

/*! \brief Linearizes the ordered children with bounded relative errors.

  A child form with an unbounded coefficient causes refusal before its
  relative error is constructed. The second child need not be evaluated
  after a first-child refusal. Bounded child forms retain the coefficient
  difference and both relative-error terms plus absolute error.
*/
template <typename FP_Interval_Type, typename FP_Format>
bool Difference_Floating_Point_Expression<FP_Interval_Type, FP_Format>
::linearize(const FP_Interval_Abstract_Store& int_store,
            const FP_Linear_Form_Abstract_Store& lf_store,
            FP_Linear_Form& result) const {
  FP_Linear_Form linearized_first_operand;
  if (!first_operand->linearize(int_store, lf_store,
                               linearized_first_operand)) {
    return false;
  }
  if (this->overflows(linearized_first_operand)) {
    return false;
  }
  FP_Linear_Form linearized_second_operand;
  this->relative_error(linearized_first_operand, linearized_second_operand);
  linearized_first_operand += linearized_second_operand;
  if (!second_operand->linearize(int_store, lf_store,
                      linearized_second_operand)) {
    return false;
  }
  if (this->overflows(linearized_second_operand)) {
    return false;
  }
  result.m_swap(linearized_first_operand);
  result -= linearized_second_operand;
  this->relative_error(linearized_second_operand, linearized_first_operand);
  result += linearized_first_operand;
  result += this->absolute_error;
  return !this->overflows(result);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_DIFFERENCE_FLOATING_POINT_EXPRESSION_TEMPLATES_HH)

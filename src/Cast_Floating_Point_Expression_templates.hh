/* Cast_Floating_Point_Expression class implementation:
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

#ifndef PPL_CAST_FLOATING_POINT_EXPRESSION_TEMPLATES_HH
#define PPL_CAST_FLOATING_POINT_EXPRESSION_TEMPLATES_HH 1

namespace Parma_Polyhedra_Library {

/*! \brief Adds explicit cast rounding to a bounded child form.

  Child refusal or an unbounded child coefficient causes refusal before
  relative error is constructed. A successful explicit cast retains both
  relative and absolute error, including for representable constants.
*/
template <typename FP_Interval_Type, typename FP_Format>
bool Cast_Floating_Point_Expression<FP_Interval_Type, FP_Format>
::linearize(const FP_Interval_Abstract_Store& int_store,
            const FP_Linear_Form_Abstract_Store& lf_store,
            FP_Linear_Form& result) const {
  if (!expr->linearize(int_store, lf_store, result)) {
    return false;
  }
  if (this->overflows(result)) {
    return false;
  }
  FP_Linear_Form rel_error;
  this->relative_error(result, rel_error);
  result += rel_error;
  result += this->absolute_error;
  return !this->overflows(result);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CAST_FLOATING_POINT_EXPRESSION_TEMPLATES_HH)

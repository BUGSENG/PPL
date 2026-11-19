/* Result supporting functions implementation: inline functions.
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

#ifndef PPL_RESULT_INLINES_HH
#define PPL_RESULT_INLINES_HH 1

#include "assertions.hh"

namespace Parma_Polyhedra_Library {

/*! \ingroup PPL_CXX_interface

  \param x
  The arithmetic result flags operand.
  \param y
  The arithmetic result flags operand.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
constexpr Result
operator&(Result x, Result y) {
  const unsigned res = static_cast<unsigned>(x) & static_cast<unsigned>(y);
  return static_cast<Result>(res);
}

/*! \ingroup PPL_CXX_interface

  \param x
  The arithmetic result flags operand.
  \param y
  The arithmetic result flags operand.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
constexpr Result
operator|(Result x, Result y) {
  const unsigned res = static_cast<unsigned>(x) | static_cast<unsigned>(y);
  return static_cast<Result>(res);
}

/*! \ingroup PPL_CXX_interface

  \param x
  The arithmetic result flags operand.
  \param y
  The arithmetic result flags operand.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
constexpr Result
operator-(Result x, Result y) {
  const unsigned res = static_cast<unsigned>(x) & ~static_cast<unsigned>(y);
  return static_cast<Result>(res);
}

/*! \ingroup PPL_CXX_interface

  \param r
  The arithmetic result or relation flags to inspect.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
constexpr Result_Class
result_class(Result r) {
  const Result rc = r & static_cast<Result>(VC_MASK);
  return static_cast<Result_Class>(rc);
}

/*! \ingroup PPL_CXX_interface

  \param r
  The arithmetic result or relation flags to inspect.
  \return
  The relation flags established between the operands.
*/
constexpr Result_Relation
result_relation(Result r) {
  const Result rc = r & static_cast<Result>(VR_MASK);
  return static_cast<Result_Relation>(rc);
}

/*! \ingroup PPL_CXX_interface

  \param r
  The arithmetic result or relation flags to inspect.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
constexpr Result
result_relation_class(Result r) {
  return r & (static_cast<Result>(VR_MASK) | static_cast<Result>(VC_MASK));
}

/*! \brief Returns the numerical overflow sign encoded by r.

  Return -1 for negative infinity or V_LT_INF, +1 for positive infinity or
  V_GT_SUP, and zero for other classes/codes. Zero does not establish success:
  NaN diagnostics, including unknown intermediate overflow, also yield zero.
  Infinity class signs are retained when V_UNREPRESENTABLE is present.

  @satisfies PPL-SPEC-000123

  \param r
  The arithmetic result or relation flags to inspect.
  \return
  The numerical overflow sign encoded by r.
*/
constexpr int
result_overflow(Result r) {
  switch (result_class(r)) {
  case VC_NORMAL:
    switch (r) {
    case V_LT_INF:
      return -1;
    case V_GT_SUP:
      return 1;
    default:
      break;
    }
    break;
  case VC_MINUS_INFINITY:
    return -1;
  case VC_PLUS_INFINITY:
    return 1;
  default:
    break;
  }
  return 0;
}

/*!
  @satisfies PPL-SPEC-000123 Queries the unrepresentable-storage annotation. */
constexpr bool
result_representable(Result r) {
  return (r & V_UNREPRESENTABLE) != V_UNREPRESENTABLE;
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_RESULT_INLINES_HH)

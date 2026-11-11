/* Linear_Expression class implementation: template functions.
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

#ifndef PPL_LINEAR_EXPRESSION_TEMPLATES_HH
#define PPL_LINEAR_EXPRESSION_TEMPLATES_HH 1

#include "Linear_Expression_defs.hh"
#include "Linear_Expression_Impl_defs.hh"
#include "Linear_Expression_Coefficients.hh"
#include <utility>

namespace Parma_Polyhedra_Library {

template <typename Visitor>
decltype(auto)
Linear_Expression::visit_nonzero_coefficients(Visitor&& visitor) const & {
  // The two supported representation tags identify their concrete backends.
  switch (representation()) {
  case DENSE:
    return std::forward<Visitor>(visitor)(Linear_Expression_Coefficients(
      static_cast<const Linear_Expression_Impl<Dense_Row>&>(*impl).row_data()));
  case SPARSE:
    return std::forward<Visitor>(visitor)(Linear_Expression_Coefficients(
      static_cast<const Linear_Expression_Impl<Sparse_Row>&>(*impl).row_data()));
  default:
    PPL_UNREACHABLE;
  }
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_LINEAR_EXPRESSION_TEMPLATES_HH)

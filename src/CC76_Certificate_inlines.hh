/* CC76_Certificate class implementation: inline functions.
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

#ifndef PPL_CC76_CERTIFICATE_INLINES_HH
#define PPL_CC76_CERTIFICATE_INLINES_HH 1

#include "Box_defs.hh"
#include <limits>
#include <stdexcept>

namespace Parma_Polyhedra_Library {

/*! @satisfies PPL-SPEC-001647 */
template <typename ITV>
inline
CC76_Certificate::CC76_Certificate(const Box<ITV>& box) : level(0) {
  if (box.is_empty()) {
    throw std::invalid_argument("PPL::CC76_Certificate: empty box");
  }
  const dimension_type dimension = box.space_dimension();
  if (dimension > std::numeric_limits<dimension_type>::max() / 26) {
    throw std::length_error("PPL::CC76_Certificate: level overflow");
  }
  typedef typename ITV::boundary_type Boundary;
  const Boundary stops[] = {
    Boundary(-2), Boundary(-1), Boundary(0), Boundary(1), Boundary(2)
  };
  for (unsigned j = 1; j != 5; ++j) {
    if (!(stops[j-1] < stops[j])) {
      throw std::invalid_argument("PPL::CC76_Certificate: default stopping "
                                  "points are not representable in order");
    }
  }
  for (dimension_type i = 0; i != dimension; ++i) {
    const ITV& interval = box.get_interval(Variable(i));
    if (interval.lower_is_domain_inf()) {
      // A finite carrier extent can still exclude its endpoint. Infinity
      // membership is outside the ordinary-real box contract.
      if (!interval.lower_is_boundary_infinity()) {
        level += static_cast<unsigned>(interval.lower_is_open());
      }
    }
    else {
      level += 2 + static_cast<unsigned>(interval.lower_is_open());
      for (unsigned j = 0; j != 5; ++j) {
        if (stops[j] < interval.lower()) {
          level += 2;
        }
      }
    }
    if (interval.upper_is_domain_sup()) {
      if (!interval.upper_is_boundary_infinity()) {
        level += static_cast<unsigned>(interval.upper_is_open());
      }
    }
    else {
      level += 2 + static_cast<unsigned>(interval.upper_is_open());
      for (unsigned j = 0; j != 5; ++j) {
        if (interval.upper() < stops[j]) {
          level += 2;
        }
      }
    }
  }
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CC76_CERTIFICATE_INLINES_HH)

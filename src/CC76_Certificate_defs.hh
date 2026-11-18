/* CC76_Certificate class declaration.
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

#ifndef PPL_CC76_CERTIFICATE_DEFS_HH
#define PPL_CC76_CERTIFICATE_DEFS_HH 1

#include "CC76_Certificate_types.hh"
#include "Box_types.hh"
#include "globals_types.hh"

//! A convergence certificate for the default CC76 box widening.
/*! \ingroup PPL_CXX_interface
  This certificate applies to nonempty boxes whose interval boundary type
  represents the default stopping points -2, -1, 0, 1 and 2 in that order.
  It certifies the tokenless default CC76_widening_assign overload, with a
  fixed ambient dimension and interval policy. It does not certify arbitrary
  iterator-supplied stopping points, delayed widening or limited extrapolation.

  For each finite lower (upper) endpoint, its remaining level is two plus
  twice the number of default stopping points strictly below (above) it,
  plus one if the endpoint is open. An unbounded endpoint contributes zero.
  A finite carrier extent contributes zero when closed and one when open.
  The certificate is the sum of these nonnegative endpoint levels.

  In a tokenless CC76 step, each endpoint level cannot increase. A change
  either reaches a carrier extent, passes a stopping point, or closes an endpoint
  without moving it. In each case the level strictly decreases. Thus an
  ascending widened history has at most 26 times its dimension strict changes.
  This finite descending rank supplies the finite convergence certificate
  required by Pointset_Powerset::BHZ03_widening_assign.

  @satisfies PPL-SPEC-001647
*/
class Parma_Polyhedra_Library::CC76_Certificate {
public:
  //! The certificate of the zero-dimensional universe.
  //! @satisfies PPL-SPEC-001647
  CC76_Certificate() : level(0) {}

  //! Computes the certificate of a nonempty box.
  /*! Empty boxes throw std::invalid_argument. An interval boundary type
      unable to represent the ordered stopping points is rejected; numerical
      conversion failures retain their underlying exception type.
      A dimension whose maximum level would overflow throws std::length_error.
  */
  /*! @satisfies PPL-SPEC-001647

    \param box
    The source box used to construct the object.
  */
  template <typename ITV>
  explicit CC76_Certificate(const Box<ITV>& box);

  //! Compares levels, returning only -1, 0 or 1.
  /*! A positive comparison means that the argument has a smaller remaining
      level. Equality of levels does not imply equality of represented sets.
  */
  /*! @satisfies PPL-SPEC-001647

    \param y
    The other input value.
    \return
    A negative value, zero or a positive value when the first operand
    compares less than, equal to or greater than the second.
  */
  int compare(const CC76_Certificate& y) const {
    return level > y.level ? 1 : level < y.level ? -1 : 0;
  }

  //! Compares with the certificate computed from a nonempty box.
  /*! @satisfies PPL-SPEC-001647

    \param box
    The box operand.
    \return
    A negative value, zero or a positive value when the first operand
    compares less than, equal to or greater than the second.
  */
  template <typename ITV>
  int compare(const Box<ITV>& box) const {
    return compare(CC76_Certificate(box));
  }

  /*!
    \brief Orders larger remaining levels first for the BHZ03 multiset ordering.

    @satisfies PPL-SPEC-001647
  */
  struct Compare {
    /*! @satisfies PPL-SPEC-001647 */
    bool operator()(const CC76_Certificate& x,
                    const CC76_Certificate& y) const {
      return x.compare(y) == 1;
    }
  };

private:
  dimension_type level;
};

#include "CC76_Certificate_inlines.hh"

#endif // !defined(PPL_CC76_CERTIFICATE_DEFS_HH)

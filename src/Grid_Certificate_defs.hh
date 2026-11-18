/* Grid_Certificate class declaration.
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

#ifndef PPL_GRID_CERTIFICATE_DEFS_HH
#define PPL_GRID_CERTIFICATE_DEFS_HH 1

#include "Grid_Certificate_types.hh"

#include "Grid_types.hh"
#include "globals_defs.hh"
#include <vector>

/*! \brief
  The convergence certificate for the Grid widening operator.

  \ingroup PPL_CXX_interface
  Convergence certificates are used to instantiate the BHZ03 framework
  so as to define widening operators for the finite powerset domain.

  @satisfies PPL-SPEC-001311

  \note
  Each convergence certificate has to be used together with a
  compatible widening operator. In particular, Grid_Certificate can
  certify the Grid widening.
*/
class Parma_Polyhedra_Library::Grid_Certificate {
public:
  /*! \brief
    Default constructor.

    @satisfies PPL-SPEC-001311
  */
  Grid_Certificate();

  /*! \brief
    Constructor: computes the certificate for \p gr.

    @satisfies PPL-SPEC-001311

    \param gr
    The source grid used to construct the object.
  */
  Grid_Certificate(const Grid& gr);

  /*! \brief
    Copy constructor.

    @satisfies PPL-SPEC-001311

    \param y
    The source value used to initialize this object.
  */
  Grid_Certificate(const Grid_Certificate& y);

  /*! \brief
    Copy assignment.

    @satisfies PPL-SPEC-001311

    \return
    A reference to \p *this after the update.
  */
  Grid_Certificate&
  operator=(const Grid_Certificate&) = default;

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-001311
  */
  ~Grid_Certificate();

  /*! \brief
    Compares certificate component tuples lexicographically.

    Compare independent equality count, then proper congruence count. Return
    only -1, zero or +1. Require compatible admitted certificates; equal
    tuples do not establish equality of represented pointsets. This tuple-
    to-tuple order differs from the stabilization interpretation of
    comparison with a containing set.
    @satisfies PPL-SPEC-001311

    \param y
    The grid operand.
    \return
    A negative value, zero or a positive value when the first operand
    compares less than, equal to or greater than the second.
  */
  int compare(const Grid_Certificate& y) const;

  /*! \brief
    Compares \p *this with the certificate for grid \p gr.

    @satisfies PPL-SPEC-001311

    \param gr
    The grid operand.
    \return
    A negative value, zero or a positive value when the first operand
    compares less than, equal to or greater than the second.
  */
  int compare(const Grid& gr) const;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    Returns <CODE>true</CODE> if and only if the certificate for grid
    \p gr is strictly smaller than \p *this.
  */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  /*!
    @satisfies PPL-SPEC-001311 */
  bool is_stabilizing(const Grid& gr) const;

  /*! \brief
    A total ordering on Grid certificates.

    This binary predicate defines a total ordering on Grid certificates
    which is used when storing information about sets of grids.
    @satisfies PPL-SPEC-001311
  */
  struct Compare {
    /*! \brief
      Returns <CODE>true</CODE> if and only if \p x comes before \p y.

      @satisfies PPL-SPEC-001311

      \param x
      The grid operand.
      \param y
      The grid operand.
      \return
      <CODE>true</CODE> if and only if \p x comes before \p y.
    */
    bool operator()(const Grid_Certificate& x,
                    const Grid_Certificate& y) const;
  };

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! Check if gathered information is meaningful.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  /*!
    @satisfies PPL-SPEC-001311 */
  bool OK() const;

private:
  /*! \brief
    Number of a equalities in a minimized congruence system for the grid.
  */
  dimension_type num_equalities;
  /*! \brief
    Number of a proper congruences in a minimized congruence system for the
    grid.
  */
  dimension_type num_proper_congruences;
};

#include "Grid_Certificate_inlines.hh"

#endif // !defined(PPL_GRID_CERTIFICATE_DEFS_HH)

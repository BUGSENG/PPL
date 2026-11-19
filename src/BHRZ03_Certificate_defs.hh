/* BHRZ03_Certificate class declaration.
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

#ifndef PPL_BHRZ03_CERTIFICATE_DEFS_HH
#define PPL_BHRZ03_CERTIFICATE_DEFS_HH 1

#include "BHRZ03_Certificate_types.hh"
#include "Polyhedron_types.hh"
#include "globals_defs.hh"
#include <vector>

/*! \brief
  The convergence certificate for the BHRZ03 widening operator.

  \ingroup PPL_CXX_interface
  Convergence certificates are used to instantiate the BHZ03 framework
  so as to define widening operators for the finite powerset domain.

  \note
  Each convergence certificate has to be used together with a
  compatible widening operator. In particular, BHRZ03_Certificate
  can certify the convergence of the default tokenless BHRZ03 and H79
  widenings on closed and NNC polyhedra. The NNC case requires epsilon
  reconciliation before H79 constraint selection and strong minimization.
  See \ref NNC_Widening_Certificates
  "NNC polyhedra and widening certificates" in the user's manual.

    @satisfies PPL-SPEC-001372
*/
class Parma_Polyhedra_Library::BHRZ03_Certificate {
public:
  /*! \brief
    Default constructor.
    @satisfies PPL-SPEC-001372
  */
  BHRZ03_Certificate();

  /*! \brief
    Constructor: computes the certificate for nonempty \p ph.
    @satisfies PPL-SPEC-001372

    \param ph
    The source polyhedron used to construct the object.
  */
  BHRZ03_Certificate(const Polyhedron& ph);

  /*! \brief
    Copy constructor.
    @satisfies PPL-SPEC-001372

    \param y
    The source value used to initialize this object.
  */
  BHRZ03_Certificate(const BHRZ03_Certificate& y);

  /*! \brief
    Destructor.
    @satisfies PPL-SPEC-001372
  */
  ~BHRZ03_Certificate();

  /*! \brief
    Compares certificate component tuples lexicographically.

    Compare affine dimension, lineality dimension, constraint count, point
    count, then ray counts by increasing number of zero coordinates. Return
    only -1, zero or +1. Require compatible admitted certificates; equal
    tuples do not establish equality of represented pointsets. This tuple-
    to-tuple order differs from the stabilization interpretation of
    comparison with a containing set.

    @satisfies PPL-SPEC-001372

    \param y
    The other input value.
    \return
    A negative value, zero or a positive value when the first operand
    compares less than, equal to or greater than the second.
  */
  int compare(const BHRZ03_Certificate& y) const;

  /*! \brief
    Compares growth to the containing polyhedron \p ph.

    The polyhedron \p ph must have the same space dimension as, and contain,
    the nonempty polyhedron from which this certificate was computed.
    The default certificate describes the zero-dimensional universe.

    Returns 1 when the growth is certified stabilizing, 0 when the examined
    certificate components are unchanged, and -1 otherwise. An unchanged
    certificate does not imply that the polyhedra are equal.

    A negative result is possible on a valid containing pair. For example,
    in three dimensions let the original polyhedron be the square pyramid
    \f$x,y,z\geq 0,\ 2x+z\leq 2,\ 2y+z\leq 2\f$, and let \p ph be the
    triangular prism \f$x,y\geq 0,\ x+y\leq 2,\ 0\leq z\leq 2\f$.
    The pyramid is contained in the prism: adding its two upper bounds
    gives \f$x+y\leq 2-z\leq 2\f$, and either upper bound gives
    \f$z\leq 2\f$. Both have affine dimension three, no lineality and
    five facets. The pyramid has five vertices, whereas the prism has six.
    Their earlier certificate components agree, so the increased point count
    gives result -1. This does not reject the inclusion; that growth step
    simply does not certify stabilization. The H79 certificate, which does
    not count points, reports unchanged components for this pair.


    @satisfies PPL-SPEC-001372

    \param ph
    The polyhedron operand.
    \return
    1 when the growth is certified stabilizing, 0 when the examined
    certificate components are unchanged, and -1 otherwise. An unchanged
    certificate does not imply that the polyhedra are equal.
  */
  int compare(const Polyhedron& ph) const;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    Returns <CODE>true</CODE> if growth to \p ph is certified stabilizing.
    The preconditions are those of <CODE>compare(ph)</CODE>.
  */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  /*!
    @satisfies PPL-SPEC-001372
  */
  bool is_stabilizing(const Polyhedron& ph) const;

  /*! \brief
    A total ordering on BHRZ03 certificates.

    \ingroup PPL_CXX_interface
    This binary predicate defines a total ordering on BHRZ03 certificates
    which is used when storing information about sets of polyhedra.
    @satisfies PPL-SPEC-001372
  */
  struct Compare {
    /*! \brief
      Returns <CODE>true</CODE> if and only if \p x comes before \p y.
      @satisfies PPL-SPEC-001372

      \param x
      The first input value.
      \param y
      The other input value.
      \return
      <CODE>true</CODE> if and only if \p x comes before \p y.
    */
    bool operator()(const BHRZ03_Certificate& x,
                    const BHRZ03_Certificate& y) const;
  };

/*! \if Include_Implementation_Details
  \brief
    Checks structural consistency of certificate dimensions and counts.

    Require lineality <= affine dimension <= ambient dimension, enough
    constraints for codimension and at least one point. A full-dimensional
    lineality space additionally requires zero constraints and one point.
    This does not reconstruct or prove correctness of the original
    polyhedron.

    @satisfies PPL-SPEC-001372


  \endif

  \return
  \c true if the checked representation invariants hold; \c false otherwise.
*/
  bool OK() const;

private:
  //! Affine dimension of the polyhedron.
  dimension_type affine_dim;
  //! Dimension of the lineality space of the polyhedron.
  dimension_type lin_space_dim;
  //! Cardinality of a non-redundant constraint system for the polyhedron.
  dimension_type num_constraints;
  /*! \brief
    Number of non-redundant points in a generator system
    for the polyhedron.
  */
  dimension_type num_points;
  /*! \brief
    A vector containing, for each index `0 <= i < space_dim',
    the number of non-redundant rays in a generator system of the
    polyhedron having exactly `i' null coordinates.
  */
  std::vector<dimension_type> num_rays_null_coord;
};

#include "BHRZ03_Certificate_inlines.hh"

#endif // !defined(PPL_BHRZ03_CERTIFICATE_DEFS_HH)

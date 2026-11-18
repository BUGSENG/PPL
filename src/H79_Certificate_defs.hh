/* H79_Certificate class declaration.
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

#ifndef PPL_H79_CERTIFICATE_DEFS_HH
#define PPL_H79_CERTIFICATE_DEFS_HH 1

#include "H79_Certificate_types.hh"
#include "Polyhedron_types.hh"
#include "globals_types.hh"
#include <vector>
#include <type_traits>

/*! \brief
  A convergence certificate for the H79 widening operator.

  \ingroup PPL_CXX_interface
  Convergence certificates are used to instantiate the BHZ03 framework
  so as to define widening operators for the finite powerset domain.
  \note
  The convergence of the H79 widening can also be certified by
  BHRZ03_Certificate.

  This certificate is compatible with the default tokenless H79 widening
  on closed and NNC polyhedra. The NNC case requires epsilon-representation
  reconciliation and strong minimization of visible constraints. The argument
  is given in \ref NNC_Widening_Certificates
  "NNC polyhedra and widening certificates" in the user's manual.

    @satisfies PPL-SPEC-001371
*/
class Parma_Polyhedra_Library::H79_Certificate {
public:
  /*! \brief
    Default constructor.
    @satisfies PPL-SPEC-001371
  */
  H79_Certificate();

  /*! \brief
    Computes the certificate for an element \p ph of another domain.
    Its constraints must be convertible to a necessarily closed polyhedron:
    they must not contain strict inequalities.

    @satisfies PPL-SPEC-001371

    \param ph
    The polyhedron or affine expression operand.
  */
  template <typename PH, typename = void>
    requires (!std::is_convertible_v<const PH&, const Polyhedron&>)
  H79_Certificate(const PH& ph);

  /*! \brief
    Constructor: computes the certificate for \p ph.
    @satisfies PPL-SPEC-001371

    \param ph
    The source polyhedron used to construct the object.
  */
  H79_Certificate(const Polyhedron& ph);

  /*! \brief
    Copy constructor.
    @satisfies PPL-SPEC-001371

    \param y
    The source value used to initialize this object.
  */
  H79_Certificate(const H79_Certificate& y);

  /*! \brief
    Copy assignment operator.
    @satisfies PPL-SPEC-001371

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  H79_Certificate& operator=(const H79_Certificate& y) = default;

  /*! \brief
    Destructor.
    @satisfies PPL-SPEC-001371
  */
  ~H79_Certificate();

  /*! \brief
    Compares certificate component tuples lexicographically.

    Compare affine dimension, then nonredundant visible constraint count.
    Return only -1, zero or +1. Require compatible admitted certificates;
    equal tuples do not establish equality of represented pointsets. This
    tuple-to-tuple order differs from the stabilization interpretation of
    comparison with a containing set.

    @satisfies PPL-SPEC-001371

    \param y
    The other input value.
    \return
    A negative value, zero or a positive value when the first operand
    compares less than, equal to or greater than the second.
  */
  int compare(const H79_Certificate& y) const;

  /*! \brief
    Compares \p *this with the certificate for an element \p ph of another
    domain, whose constraints must not contain strict inequalities.

    @satisfies PPL-SPEC-001371

    \param ph
    The polyhedron or affine expression operand.
    \return
    A negative value, zero or a positive value when the first operand
    compares less than, equal to or greater than the second.
  */
  template <typename PH>
    requires (!std::is_convertible_v<const PH&, const Polyhedron&>)
  int
  compare(const PH& ph) const;

  /*! \brief
    Compares \p *this with the certificate for polyhedron \p ph.
    @satisfies PPL-SPEC-001371

    \param ph
    The polyhedron operand.
    \return
    A negative value, zero or a positive value when the first operand
    compares less than, equal to or greater than the second.
  */
  int compare(const Polyhedron& ph) const;

  /*! \brief
    A total ordering on H79 certificates.

    \ingroup PPL_CXX_interface
    This binary predicate defines a total ordering on H79 certificates
    which is used when storing information about sets of polyhedra.
    @satisfies PPL-SPEC-001371
  */
  struct Compare {
    /*! \brief
      Returns <CODE>true</CODE> if and only if \p x comes before \p y.
      @satisfies PPL-SPEC-001371

      \param x
      The first input value.
      \param y
      The other input value.
      \return
      <CODE>true</CODE> if and only if \p x comes before \p y.
    */
    bool operator()(const H79_Certificate& x,
                    const H79_Certificate& y) const;
  };

private:
  //! Affine dimension of the polyhedron.
  dimension_type affine_dim;
  //! Cardinality of a non-redundant constraint system for the polyhedron.
  dimension_type num_constraints;
};

#include "H79_Certificate_inlines.hh"

#endif // !defined(PPL_H79_CERTIFICATE_DEFS_HH)

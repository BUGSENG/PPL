/* Scalar_Products class definition.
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

#ifndef PPL_SCALAR_PRODUCTS_DEFS_HH
#define PPL_SCALAR_PRODUCTS_DEFS_HH 1

#include "Scalar_Products_types.hh"
#include "Coefficient_types.hh"
#include "Linear_Expression_types.hh"
#include "Constraint_types.hh"
#include "Generator_types.hh"
#include "Congruence_types.hh"
#include "Grid_Generator_types.hh"

/*! \if Include_Implementation_Details
  \brief
  A class implementing various scalar product functions.

  \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000561 Defines augmented-row coefficient product interfaces.
  Pair stored coefficient slots, not divided point or parameter coordinates.
  Slot zero is the constant or point divisor; NNC rows have a final epsilon
  slot and grid generators a final hidden parameter-divisor slot. A modulus
  is not an expression coefficient. Each overload selects its own slot range.

  Require live valid operands with compatible row lengths and an output
  coefficient independent of both operands' storage. Every product and
  accumulated sum must be exactly representable. Shared scratch pools in
  non-thread-safe builds require serialization, and descriptor initialization
  and caller-thread rules apply. Failure does not promise an unchanged output.

  When computing the scalar product of (Linear_Expression or Constraint or
  Generator) objects <CODE>x</CODE> and <CODE>y</CODE>, it is assumed
  that the space dimension of the first object <CODE>x</CODE> is less
  than or equal to the space dimension of the second object <CODE>y</CODE>.

  \endif
*/
class Parma_Polyhedra_Library::Scalar_Products {
public:
  /*! \brief
    Assigns the full stored-row coefficient product to z.

    Sum all positions of x, including slot zero and any final epsilon slot.
    Require x's stored row no longer than y's; trailing positions of y are
    ignored. This is positionwise pairing, without implicit alignment of
    epsilon slots.

    @satisfies PPL-SPEC-000562

    \param z
    The coefficient operand.
    \param x
    The linear expression operand.
    \param y
    The linear expression operand.
  */
  static void assign(Coefficient& z,
                     const Linear_Expression& x, const Linear_Expression& y);

  /*! \brief
    Computes the scalar product of \p c and \p g and assigns it to \p z.

    @satisfies PPL-SPEC-000562 Computes the specified coefficient-position sum or its exact sign.

    \param z
    The coefficient operand.
    \param c
    The constraint operand.
    \param g
    The generator operand.
  */
  static void assign(Coefficient& z, const Constraint& c, const Generator& g);

  /*! \brief
    Computes the scalar product of \p g and \p c and assigns it to \p z.

    @satisfies PPL-SPEC-000562 Computes the specified coefficient-position sum or its exact sign.

    \param z
    The coefficient operand.
    \param g
    The generator operand.
    \param c
    The constraint operand.
  */
  static void assign(Coefficient& z, const Generator& g, const Constraint& c);

  /*! \brief
    Computes the scalar product of \p c and \p gg and assigns it to \p z.

    @satisfies PPL-SPEC-000563 Computes the specified coefficient-position sum or its exact sign.

    \param z
    The coefficient operand.
    \param c
    The constraint operand.
    \param gg
    The grid generator operand.
  */
  static void assign(Coefficient& z,
                     const Constraint& c, const Grid_Generator& gg);

  /*! \brief
    Computes the scalar product of \p gg and \p cg and assigns it to \p z.

    @satisfies PPL-SPEC-000563 Computes the specified coefficient-position sum or its exact sign.

    \param z
    The coefficient operand.
    \param gg
    The grid generator operand.
    \param cg
    The congruence operand.
  */
  static void assign(Coefficient& z,
                     const Grid_Generator& gg, const Congruence& cg);

  /*! \brief
    Computes the scalar product of \p cg and \p gg and assigns it to \p z.

    @satisfies PPL-SPEC-000563 Computes the specified coefficient-position sum or its exact sign.

    \param z
    The coefficient operand.
    \param cg
    The congruence operand.
    \param gg
    The grid generator operand.
  */
  static void assign(Coefficient& z,
                     const Congruence& cg, const Grid_Generator& gg);

  /*! \brief
    Returns the sign of the scalar product between \p x and \p y.

    @satisfies PPL-SPEC-000562 Computes the specified coefficient-position sum or its exact sign.

    \param x
    The linear expression operand.
    \param y
    The linear expression operand.
    \return
    The sign of the scalar product between \p x and \p y.
  */
  static int sign(const Linear_Expression& x, const Linear_Expression& y);

  /*! \brief
    Returns the sign of the scalar product between \p c and \p g.

    @satisfies PPL-SPEC-000562 Computes the specified coefficient-position sum or its exact sign.

    \param c
    The constraint operand.
    \param g
    The generator operand.
    \return
    The sign of the scalar product between \p c and \p g.
  */
  static int sign(const Constraint& c, const Generator& g);

  /*! \brief
    Returns the sign of the scalar product between \p g and \p c.

    @satisfies PPL-SPEC-000562 Computes the specified coefficient-position sum or its exact sign.

    \param g
    The generator operand.
    \param c
    The constraint operand.
    \return
    The sign of the scalar product between \p g and \p c.
  */
  static int sign(const Generator& g, const Constraint& c);

  /*! \brief
    Returns the sign of the scalar product between \p c and \p g.

    @satisfies PPL-SPEC-000563 Computes the specified coefficient-position sum or its exact sign.

    \param c
    The constraint operand.
    \param g
    The grid generator operand.
    \return
    The sign of the scalar product between \p c and \p g.
  */
  static int sign(const Constraint& c, const Grid_Generator& g);

  /*! \brief
    Assigns the stored-row product with x's final slot omitted.

    Require x to have a nonconstant slot and y to hold every retained
    position. Sum from the constant through the penultimate slot of x. Typed
    polyhedral overloads require the first descriptor to be NNC, making the
    omitted slot epsilon; the raw expression overload has no topology
    metadata.
    @satisfies PPL-SPEC-000564

    \param z
    The coefficient operand.
    \param x
    The linear expression operand.
    \param y
    The linear expression operand.
  */
  static void reduced_assign(Coefficient& z,
                             const Linear_Expression& x,
                             const Linear_Expression& y);

  /*! \brief
    Assigns the reduced constraint/generator scalar product to \p z.

    Ignores the \f$\epsilon\f$ coefficient of \p c, which must have
    NNC topology.
  */
  /*!
    @satisfies PPL-SPEC-000564 Computes the specified coefficient-position sum or its exact sign.

    \param z
    The coefficient operand.
    \param c
    The constraint operand.
    \param g
    The generator operand.
  */
  static void reduced_assign(Coefficient& z,
                             const Constraint& c, const Generator& g);

  /*! \brief
    Assigns the reduced generator/constraint scalar product to \p z.

    Ignores the \f$\epsilon\f$ coefficient of \p g, which must have
    NNC topology.
  */
  /*!
    @satisfies PPL-SPEC-000564 Computes the specified coefficient-position sum or its exact sign.

    \param z
    The coefficient operand.
    \param g
    The generator operand.
    \param c
    The constraint operand.
  */
  static void reduced_assign(Coefficient& z,
                             const Generator& g, const Constraint& c);

  /*! \brief
    Assigns the grid/congruence product over constant and visible
    coordinates.

    Require the congruence dimension at least that of gg. Exclude the grid
    generator's hidden parameter-divisor slot and every trailing congruence
    coordinate. The modulus is not multiplied.

    @satisfies PPL-SPEC-000563

    \param z
    The coefficient operand.
    \param gg
    The grid generator operand.
    \param cg
    The congruence operand.
  */
  static void reduced_assign(Coefficient& z,
                             const Grid_Generator& gg, const Congruence& cg);

  /*! \brief
    Returns the sign of the \e reduced scalar product of \p x and \p y,
    where the \f$\epsilon\f$ coefficient of \p x is ignored.

    \param x
    The linear expression operand.
    \param y
    The linear expression operand.
    \return
    The sign of the \e reduced scalar product of \p x and \p y, where the
    \f$\epsilon\f$ coefficient of \p x is ignored.
  */
  /*!
    @satisfies PPL-SPEC-000564 Computes the specified coefficient-position sum or its exact sign. */
  static int reduced_sign(const Linear_Expression& x,
                          const Linear_Expression& y);

  /*! \brief
    Returns the sign of the \e reduced scalar product of \p c and \p g,
    where the \f$\epsilon\f$ coefficient of \p c is ignored.

    \param c
    The constraint operand.
    \param g
    The generator operand.
    \return
    The sign of the \e reduced scalar product of \p c and \p g, where the
    \f$\epsilon\f$ coefficient of \p c is ignored.
  */
  /*!
    @satisfies PPL-SPEC-000564 Computes the specified coefficient-position sum or its exact sign. */
  static int reduced_sign(const Constraint& c, const Generator& g);

  /*! \brief
    Returns the sign of the \e reduced scalar product of \p g and \p c,
    where the \f$\epsilon\f$ coefficient of \p g is ignored.
    The first operand \p g must have NNC topology.

    \param g
    The generator operand.
    \param c
    The constraint operand.
    \return
    The sign of the \e reduced scalar product of \p g and \p c, where the
    \f$\epsilon\f$ coefficient of \p g is ignored. The first operand \p g
    must have NNC topology.
  */
  /*!
    @satisfies PPL-SPEC-000564 Computes the specified coefficient-position sum or its exact sign. */
  static int reduced_sign(const Generator& g, const Constraint& c);

  /*! \brief
    Assigns the stored-row product with the constant slots omitted.

    Sum positions one through the final stored position of x; a final
    epsilon-like slot is included if present. Require y to hold every
    selected position. A zero-dimensional x gives zero. Grid-specific
    overloads also exclude the hidden parameter divisor.
    @satisfies PPL-SPEC-000565

    \param z
    The coefficient operand.
    \param x
    The linear expression operand.
    \param y
    The linear expression operand.
  */
  static void homogeneous_assign(Coefficient& z,
                                 const Linear_Expression& x,
                                 const Linear_Expression& y);
  /*! \brief
    Assigns the homogeneous expression/generator product to \p z.

    Ignores the inhomogeneous terms.
  */
  /*!
    @satisfies PPL-SPEC-000565 Computes the specified coefficient-position sum or its exact sign.

    \param z
    The coefficient operand.
    \param e
    The linear expression operand.
    \param g
    The generator operand.
  */
  static void homogeneous_assign(Coefficient& z,
                                 const Linear_Expression& e,
                                 const Generator& g);

  /*! \brief
    Computes the \e homogeneous scalar product of \p gg and \p c, where the
    inhomogeneous terms are ignored, and assigns the result to \p z.

    @satisfies PPL-SPEC-000565 Computes the specified coefficient-position sum or its exact sign.

    \param z
    The coefficient operand.
    \param gg
    The grid generator operand.
    \param c
    The constraint operand.
  */
  static void homogeneous_assign(Coefficient& z,
                                 const Grid_Generator& gg,
                                 const Constraint& c);

  /*! \brief
    Computes the \e homogeneous scalar product of \p gg and \p cg, where the
    inhomogeneous terms are ignored, and assigns the result to \p z.

    @satisfies PPL-SPEC-000565 Computes the specified coefficient-position sum or its exact sign.

    \param z
    The coefficient operand.
    \param gg
    The grid generator operand.
    \param cg
    The congruence operand.
  */
  static void homogeneous_assign(Coefficient& z,
                                 const Grid_Generator& gg,
                                 const Congruence& cg);

  /*! \brief
    Computes the \e homogeneous scalar product of \p e and \p g, where the
    inhomogeneous terms are ignored, and assigns the result to \p z.

    @satisfies PPL-SPEC-000565 Computes the specified coefficient-position sum or its exact sign.

    \param z
    The coefficient operand.
    \param e
    The linear expression operand.
    \param g
    The grid generator operand.
  */
  static void homogeneous_assign(Coefficient& z,
                                 const Linear_Expression& e,
                                 const Grid_Generator& g);

  /*! \brief
    Returns the sign of the \e homogeneous scalar product of \p x and \p y,
    where the inhomogeneous terms are ignored.

    \param x
    The linear expression operand.
    \param y
    The linear expression operand.
    \return
    The sign of the \e homogeneous scalar product of \p x and \p y, where
    the inhomogeneous terms are ignored.
  */
  /*!
    @satisfies PPL-SPEC-000565 Computes the specified coefficient-position sum or its exact sign. */
  static int homogeneous_sign(const Linear_Expression& x,
                              const Linear_Expression& y);

  /*! \brief
    Returns the sign of the \e homogeneous scalar product of \p e and \p g,
    where the inhomogeneous terms are ignored.

    \param e
    The linear expression operand.
    \param g
    The generator operand.
    \return
    The sign of the \e homogeneous scalar product of \p e and \p g, where
    the inhomogeneous terms are ignored.
  */
  /*!
    @satisfies PPL-SPEC-000565 Computes the specified coefficient-position sum or its exact sign. */
  static int homogeneous_sign(const Linear_Expression& e, const Generator& g);

  /*! \brief
    Returns the sign of the \e homogeneous scalar product of \p e and \p g,
    where the inhomogeneous terms are ignored.

    @satisfies PPL-SPEC-000565 Computes the specified coefficient-position sum or its exact sign.

    \param e
    The linear expression operand.
    \param g
    The grid generator operand.
    \return
    The sign of the \e homogeneous scalar product of \p e and \p g, where
    the inhomogeneous terms are ignored.
  */
  static int homogeneous_sign(const Linear_Expression& e,
                              const Grid_Generator& g);

  /*! \brief
    Returns the sign of the \e homogeneous scalar product of \p g and \p c,
    where the inhomogeneous terms are ignored.

    @satisfies PPL-SPEC-000565 Computes the specified coefficient-position sum or its exact sign.

    \param g
    The grid generator operand.
    \param c
    The constraint operand.
    \return
    The sign of the \e homogeneous scalar product of \p g and \p c, where
    the inhomogeneous terms are ignored.
  */
  static int homogeneous_sign(const Grid_Generator& g, const Constraint& c);
};

/*! \if Include_Implementation_Details
  \brief
  Scalar product sign function object depending on topology.

  \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000566 Retains topology selection without borrowing a source descriptor.

  \endif
*/
class Parma_Polyhedra_Library::Topology_Adjusted_Scalar_Product_Sign {
public:
  /*! \brief
    Constructs the function object according to the topology of \p c.

    @satisfies PPL-SPEC-000566 Selects or invokes the topology-adjusted exact sign.

    \param c
    The source constraint used to construct the object.
  */
  Topology_Adjusted_Scalar_Product_Sign(const Constraint& c);

  /*! \brief
    Constructs the function object according to the topology of \p g.

    @satisfies PPL-SPEC-000566 Selects or invokes the topology-adjusted exact sign.

    \param g
    The source generator used to construct the object.
  */
  Topology_Adjusted_Scalar_Product_Sign(const Generator& g);

  /*! \brief
    Returns the full or reduced sign selected by the first operand's
    topology.

    The constraint dimension must not exceed the generator dimension, and
    its current topology must agree with this object's construction-time
    choice. The selected row-length prerequisites also apply. The function
    object borrows no original descriptor.

    @satisfies PPL-SPEC-000566

    \param c
    The constraint operand.
    \param g
    The generator operand.
    \return
    The full or reduced sign selected by the first operand's topology.
  */
  int operator()(const Constraint&, const Generator&) const;

  /*! \brief
    Returns the full or reduced sign selected by the first operand's
    topology.

    The generator dimension must not exceed the constraint dimension, and
    its current topology must agree with this object's construction-time
    choice. The selected row-length prerequisites also apply. The function
    object borrows no original descriptor.

    @satisfies PPL-SPEC-000566

    \param g
    The generator operand.
    \param c
    The constraint operand.
    \return
    The full or reduced sign selected by the first operand's topology.
  */
  int operator()(const Generator&, const Constraint&) const;

private:
  //! The type of the scalar product sign function pointer.
  typedef int (*SPS_type)(const Linear_Expression&, const Linear_Expression&);

  //! The scalar product sign function pointer.
  const SPS_type sps_fp;
};

// NOTE: Scalar_Products_inlines.hh is NOT included here, to avoid cyclic
// include dependencies.

#endif // !defined(PPL_SCALAR_PRODUCTS_DEFS_HH)

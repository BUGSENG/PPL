/* NNC_Polyhedron class declaration.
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

#ifndef PPL_NNC_POLYHEDRON_DEFS_HH
#define PPL_NNC_POLYHEDRON_DEFS_HH 1

#include "NNC_Polyhedron_types.hh"
#include "C_Polyhedron_types.hh"
#include "Polyhedron_defs.hh"
#include "Grid_types.hh"

//! A not necessarily closed convex polyhedron.
/*! \ingroup PPL_CXX_interface
    An object of the class NNC_Polyhedron represents a
    <EM>not necessarily closed</EM> (NNC) convex polyhedron
    in the vector space \f$\Rset^n\f$.

    \note
    Since NNC polyhedra are a generalization of closed polyhedra,
    any object of the class C_Polyhedron can be (explicitly) converted
    into an object of the class NNC_Polyhedron.
    The reason for defining two different classes is that objects of
    the class C_Polyhedron are characterized by a more efficient
    implementation, requiring less time and memory resources.

    @satisfies PPL-SPEC-001316
  */
class Parma_Polyhedra_Library::NNC_Polyhedron : public Polyhedron {
public:
  //! Builds either the universe or the empty NNC polyhedron.
  /*!
    \param num_dimensions
    The number of dimensions of the vector space enclosing the NNC polyhedron;

    \param kind
    Specifies whether a universe or an empty NNC polyhedron should be built.

    \exception std::length_error
    Thrown if \p num_dimensions exceeds the maximum allowed space dimension.

    Both parameters are optional:
    by default, a 0-dimension space universe NNC polyhedron is built.

    @satisfies PPL-SPEC-001317
  */
  explicit NNC_Polyhedron(dimension_type num_dimensions = 0,
                          Degenerate_Element kind = UNIVERSE);

  //! Builds an NNC polyhedron from a system of constraints.
  /*!
    The polyhedron inherits the space dimension of the constraint system.

    \param cs
    The system of constraints defining the polyhedron.

    @satisfies PPL-SPEC-001319
  */
  explicit NNC_Polyhedron(const Constraint_System& cs);

  //! Builds an NNC polyhedron recycling a system of constraints.
  /*!
    The polyhedron inherits the space dimension of the constraint system.

    \param cs
    The system of constraints defining the polyhedron. Pass
    <CODE>std::move(cs)</CODE> to permit recycling its data-structures.

    @satisfies PPL-SPEC-001319
  */
  explicit NNC_Polyhedron(Constraint_System&& cs);

  //! Builds an NNC polyhedron from a system of generators.
  /*!
    The polyhedron inherits the space dimension of the generator system.

    \param gs
    The system of generators defining the polyhedron.

    \exception std::invalid_argument
    Thrown if the system of generators is not empty but has no points.

    @satisfies PPL-SPEC-001320
  */
  explicit NNC_Polyhedron(const Generator_System& gs);

  //! Builds an NNC polyhedron recycling a system of generators.
  /*!
    The polyhedron inherits the space dimension of the generator system.

    \param gs
    The system of generators defining the polyhedron. Pass
    <CODE>std::move(gs)</CODE> to permit recycling its data-structures.

    \exception std::invalid_argument
    Thrown if the system of generators is not empty but has no points.

    @satisfies PPL-SPEC-001320
  */
  explicit NNC_Polyhedron(Generator_System&& gs);

  //! Builds an NNC polyhedron from a system of congruences.
  /*!
    The polyhedron inherits the space dimension of the congruence system.

    \param cgs
    The system of congruences defining the polyhedron. Its value is preserved.

    @satisfies PPL-SPEC-001321
  */
  explicit NNC_Polyhedron(const Congruence_System& cgs);

  //! Builds an NNC polyhedron from the C polyhedron \p y.
  /*!
    \param y
    The C polyhedron to be used;

    \param complexity
    This argument is ignored.

    @satisfies PPL-SPEC-001322
  */
  explicit NNC_Polyhedron(const C_Polyhedron& y,
                          Complexity_Class complexity = ANY_COMPLEXITY);

  //! Builds an NNC polyhedron out of a box.
  /*!
    The polyhedron inherits the space dimension of the box
    and is the most precise that includes the box.

    \param box
    The box representing the polyhedron to be built;

    \param complexity
    This argument is ignored as the algorithm used has
    polynomial complexity.

    \exception std::length_error
    Thrown if the space dimension of \p box exceeds the maximum allowed
    space dimension.

    @satisfies PPL-SPEC-001323
  */
  template <typename Interval>
  explicit NNC_Polyhedron(const Box<Interval>& box,
                          Complexity_Class complexity = ANY_COMPLEXITY);

  //! Builds an NNC polyhedron out of a grid.
  /*!
    The polyhedron inherits the space dimension of the grid
    and is the most precise that includes the grid.

    \param grid
    The grid used to build the polyhedron.

    \param complexity
    This argument is ignored as the algorithm used has
    polynomial complexity.

    @satisfies PPL-SPEC-001325
  */
  explicit NNC_Polyhedron(const Grid& grid,
                          Complexity_Class complexity = ANY_COMPLEXITY);

  //! Builds a NNC polyhedron out of a BD shape.
  /*!
    The polyhedron inherits the space dimension of the BD shape
    and is the most precise that includes the BD shape.

    \param bd
    The BD shape used to build the polyhedron.

    \param complexity
    This argument is ignored as the algorithm used has
    polynomial complexity.

    @satisfies PPL-SPEC-001324
  */
  template <typename U>
  explicit NNC_Polyhedron(const BD_Shape<U>& bd,
                          Complexity_Class complexity = ANY_COMPLEXITY);

  //! Builds a NNC polyhedron out of an octagonal shape.
  /*!
    The polyhedron inherits the space dimension of the octagonal shape
    and is the most precise that includes the octagonal shape.

    \param os
    The octagonal shape used to build the polyhedron.

    \param complexity
    This argument is ignored as the algorithm used has
    polynomial complexity.

    @satisfies PPL-SPEC-001324
  */
  template <typename U>
  explicit NNC_Polyhedron(const Octagonal_Shape<U>& os,
                          Complexity_Class complexity = ANY_COMPLEXITY);

  //! Ordinary copy constructor.
  //! @satisfies PPL-SPEC-001322
  /*!
    \param y
    The source value used to initialize this object.
    \param complexity
    The requested complexity bound for the conversion.
  */
  NNC_Polyhedron(const NNC_Polyhedron& y,
                 Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    The assignment operator.
    (\p *this and \p y can be dimension-incompatible.)

    @satisfies PPL-SPEC-001322

    \param y
    The not-necessarily-closed polyhedron operand.
    \return
    A reference to \p *this after the update.
  */
  NNC_Polyhedron& operator=(const NNC_Polyhedron& y) &;

  /*! \brief
    Assigns the closed polyhedron without changing its represented set.

    Returns the receiver. Preserves the source value and permits a change in
    ambient dimension.
    @satisfies PPL-SPEC-001322

    \param y
    The closed polyhedron operand.
    \return
    The receiver. Preserves the source value and permits a change in ambient
    dimension.
  */
  NNC_Polyhedron& operator=(const C_Polyhedron& y) &;

  //! Destructor.
  //! @satisfies PPL-SPEC-001318
  ~NNC_Polyhedron();

  /*! \brief
    If the poly-hull of \p *this and \p y is exact it is assigned
    to \p *this and <CODE>true</CODE> is returned,
    otherwise <CODE>false</CODE> is returned.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001342

    \param y
    The not-necessarily-closed polyhedron operand.
    \return
    If the poly-hull of \p *this and \p y is exact it is assigned to \p
    *this and <CODE>true</CODE> is returned, otherwise <CODE>false</CODE> is
    returned.
  */
  [[nodiscard("check whether the requested update succeeded")]]
  bool poly_hull_assign_if_exact(const NNC_Polyhedron& y);

  //! Same as poly_hull_assign_if_exact(y).
  //! @satisfies PPL-SPEC-001342
  /*!
    \param y
    The not-necessarily-closed polyhedron operand.
    \return
    \c true if the exact upper bound was assigned; \c false otherwise.
  */
  [[nodiscard("check whether the requested update succeeded")]]
  bool upper_bound_assign_if_exact(const NNC_Polyhedron& y);

  /*! \brief
    Assigns to \p *this (the best approximation of) the result of
    computing the
    \ref Positive_Time_Elapse_Operator "positive time-elapse"
    between \p *this and \p y.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001361

    \param y
    The polyhedron operand.
  */
  void positive_time_elapse_assign(const Polyhedron& y);
private:
  // Reuse the established consuming implementations without changing their
  // entry points. Existing binaries can also retain the copying tag entry.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Recycles the supplied constraint system into the selected closed
      or NNC polyhedron.
    \param cs Source descriptor or row system consumed by the tagged transfer
      or recycling operation.
    @satisfies PPL-SPEC-001319
  */
  #endif
  /* @satisfies PPL-SPEC-001319 */
  NNC_Polyhedron(Constraint_System& cs, Recycle_Input);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Recycles the supplied generator system into the selected closed or
      NNC polyhedron.
    \param gs Source descriptor or row system consumed by the tagged transfer
      or recycling operation.
    @satisfies PPL-SPEC-001320
  */
  #endif
  /* @satisfies PPL-SPEC-001320 */
  NNC_Polyhedron(Generator_System& gs, Recycle_Input);
  NNC_Polyhedron(const Congruence_System& cgs, Recycle_Input);

};

#include "NNC_Polyhedron_inlines.hh"

#endif // !defined(PPL_NNC_POLYHEDRON_DEFS_HH)

/* C_Polyhedron class declaration.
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

#ifndef PPL_C_POLYHEDRON_DEFS_HH
#define PPL_C_POLYHEDRON_DEFS_HH 1

#include "C_Polyhedron_types.hh"
#include "NNC_Polyhedron_types.hh"
#include "Polyhedron_defs.hh"
#include "Grid_types.hh"
#include "BD_Shape_types.hh"
#include "Octagonal_Shape_types.hh"

//! A closed convex polyhedron.
/*! \ingroup PPL_CXX_interface
    An object of the class C_Polyhedron represents a
    <EM>topologically closed</EM> convex polyhedron
    in the vector space \f$\Rset^n\f$.

    When building a closed polyhedron starting from
    a system of constraints, an exception is thrown if the system
    contains a <EM>strict inequality</EM> constraint.
    Similarly, an exception is thrown when building a closed polyhedron
    starting from a system of generators containing a <EM>closure point</EM>.

    \note
    Such an exception will be obtained even if the system of
    constraints (resp., generators) actually defines
    a topologically closed subset of the vector space, i.e.,
    even if all the strict inequalities (resp., closure points)
    in the system happen to be redundant with respect to the
    system obtained by removing all the strict inequality constraints
    (resp., all the closure points).
    In contrast, when building a closed polyhedron starting from
    an object of the class NNC_Polyhedron,
    the precise topological closure test will be performed.

    @satisfies PPL-SPEC-001316
  */

class Parma_Polyhedra_Library::C_Polyhedron : public Polyhedron {
public:
  //! Builds either the universe or the empty C polyhedron.
  /*!
    \param num_dimensions
    The number of dimensions of the vector space enclosing the C polyhedron;

    \param kind
    Specifies whether a universe or an empty C polyhedron should be built.

    \exception std::length_error
    Thrown if \p num_dimensions exceeds the maximum allowed space dimension.

    Both parameters are optional:
    by default, a 0-dimension space universe C polyhedron is built.

    @satisfies PPL-SPEC-001317
  */
  explicit C_Polyhedron(dimension_type num_dimensions = 0,
                        Degenerate_Element kind = UNIVERSE);

  //! Builds a C polyhedron from a system of constraints.
  /*!
    The polyhedron inherits the space dimension of the constraint system.

    \param cs
    The system of constraints defining the polyhedron.

    \exception std::invalid_argument
    Thrown if the system of constraints contains strict inequalities.

    @satisfies PPL-SPEC-001319
  */
  explicit C_Polyhedron(const Constraint_System& cs);

  //! Builds a C polyhedron recycling a system of constraints.
  /*!
    The polyhedron inherits the space dimension of the constraint system.

    \param cs
    The system of constraints defining the polyhedron. Pass
    <CODE>std::move(cs)</CODE> to permit recycling its data-structures.

    \exception std::invalid_argument
    Thrown if the system of constraints contains strict inequalities.

    @satisfies PPL-SPEC-001319
  */
  explicit C_Polyhedron(Constraint_System&& cs);

  //! Builds a C polyhedron from a system of generators.
  /*!
    The polyhedron inherits the space dimension of the generator system.

    \param gs
    The system of generators defining the polyhedron.

    \exception std::invalid_argument
    Thrown if the system of generators is not empty but has no points,
    or if it contains closure points.

    @satisfies PPL-SPEC-001320
  */
  explicit C_Polyhedron(const Generator_System& gs);

  //! Builds a C polyhedron recycling a system of generators.
  /*!
    The polyhedron inherits the space dimension of the generator system.

    \param gs
    The system of generators defining the polyhedron. Pass
    <CODE>std::move(gs)</CODE> to permit recycling its data-structures.

    \exception std::invalid_argument
    Thrown if the system of generators is not empty but has no points,
    or if it contains closure points.

    @satisfies PPL-SPEC-001320
  */
  explicit C_Polyhedron(Generator_System&& gs);

  //! Builds a C polyhedron from a system of congruences.
  /*!
    The polyhedron inherits the space dimension of the congruence system.

    \param cgs
    The system of congruences defining the polyhedron.

    @satisfies PPL-SPEC-001321
  */
  explicit C_Polyhedron(const Congruence_System& cgs);

  /*! \brief
    Builds a C polyhedron representing the topological closure
    of the NNC polyhedron \p y.

    \param y
    The NNC polyhedron to be used;

    \param complexity
    This argument is ignored.

    @satisfies PPL-SPEC-001322
  */
  explicit C_Polyhedron(const NNC_Polyhedron& y,
                        Complexity_Class complexity = ANY_COMPLEXITY);

  //! Builds a C polyhedron out of a box.
  /*!
    The polyhedron inherits the space dimension of the box
    and is the most precise that includes the box.
    The algorithm used has polynomial complexity.

    \param box
    The box representing the polyhedron to be approximated;

    \param complexity
    This argument is ignored.

    \exception std::length_error
    Thrown if the space dimension of \p box exceeds the maximum allowed
    space dimension.

    @satisfies PPL-SPEC-001323
  */
  template <typename Interval>
  explicit C_Polyhedron(const Box<Interval>& box,
                        Complexity_Class complexity = ANY_COMPLEXITY);

  //! Builds a C polyhedron out of a BD shape.
  /*!
    The polyhedron inherits the space dimension of the BDS and is
    the most precise that includes the BDS.

    \param bd
    The BDS used to build the polyhedron.

    \param complexity
    This argument is ignored as the algorithm used has
    polynomial complexity.

    @satisfies PPL-SPEC-001324
  */
  template <typename U>
  explicit C_Polyhedron(const BD_Shape<U>& bd,
                        Complexity_Class complexity = ANY_COMPLEXITY);

  //! Builds a C polyhedron out of an octagonal shape.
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
  explicit C_Polyhedron(const Octagonal_Shape<U>& os,
                        Complexity_Class complexity = ANY_COMPLEXITY);

  //! Builds a C polyhedron out of a grid.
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
  explicit C_Polyhedron(const Grid& grid,
                        Complexity_Class complexity = ANY_COMPLEXITY);

  //! Ordinary copy constructor.
  /*!
    The complexity argument is ignored.

    @satisfies PPL-SPEC-001318

    \param y
    The source value used to initialize this object.
    \param complexity
    The requested complexity bound for the conversion.
  */
  C_Polyhedron(const C_Polyhedron& y,
               Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    The assignment operator.
    (\p *this and \p y can be dimension-incompatible.)

    @satisfies PPL-SPEC-001318

    \param y
    The closed polyhedron operand.
    \return
    A reference to \p *this after the update.
  */
  C_Polyhedron& operator=(const C_Polyhedron& y) &;

  /*! \brief
    Assigns the topological closure of the NNC polyhedron.

    Returns the receiver. Preserves the source value and permits a change in
    ambient dimension.
    @satisfies PPL-SPEC-001322

    \param y
    The not-necessarily-closed polyhedron operand.
    \return
    The receiver. Preserves the source value and permits a change in ambient
    dimension.
  */
  C_Polyhedron& operator=(const NNC_Polyhedron& y) &;

  //! Destructor.
  //! @satisfies PPL-SPEC-001318
  ~C_Polyhedron();

  /*! \brief
    If the poly-hull of \p *this and \p y is exact it is assigned
    to \p *this and <CODE>true</CODE> is returned,
    otherwise <CODE>false</CODE> is returned.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001342

    \param y
    The closed polyhedron operand.
    \return
    If the poly-hull of \p *this and \p y is exact it is assigned to \p
    *this and <CODE>true</CODE> is returned, otherwise <CODE>false</CODE> is
    returned.
  */
  [[nodiscard("check whether the requested update succeeded")]]
  bool poly_hull_assign_if_exact(const C_Polyhedron& y);

  //! Same as poly_hull_assign_if_exact(y).
  //! @satisfies PPL-SPEC-001342
  /*!
    \param y
    The closed polyhedron operand.
    \return
    \c true if the exact upper bound was assigned; \c false otherwise.
  */
  [[nodiscard("check whether the requested update succeeded")]]
  bool upper_bound_assign_if_exact(const C_Polyhedron& y);

  /*! \brief
    Assigns to \p *this the smallest C polyhedron containing the
    result of computing the
    \ref Positive_Time_Elapse_Operator "positive time-elapse"
    between \p *this and \p y.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001361

    \param y
    The polyhedron operand.
  */
  void positive_time_elapse_assign(const Polyhedron& y);


  /*! \brief
    Extrapolates the entry receiver using \p y by the HH95 edge rule.

    Add to their closed hull the directions from each old hull vertex to
    each adjacent new hull vertex. Classify and compare vertices modulo
    the hull's lineality. Empty is neutral; self-extrapolation preserves the
    set. This operation does not promise convergence of an iteration or a
    universal precision ordering with HPW01 extrapolation.

    \exception std::invalid_argument
    Thrown for incompatible ambient dimensions, before value updates.

    @satisfies PPL-SPEC-001667

    \param y
    The closed polyhedron operand.
  */
  void HH95_extrapolation_assign(const C_Polyhedron& y);


  /*! \brief
    Refines all-coordinate integer-point approximation using Chvatal cuts.

    First perform drop_some_non_integer_points(). Inspect at most
    \p max_pair_tests distinct inequality pairs from the resulting minimized
    constraint description, in its iteration order. If their summed normal
    is even, add the half-sum with its constant rounded downward. Skip an
    even constant, whose half-sum gives no additional precision. Apply the
    collected cuts together, without iterating the cutting pass.

    Preserve every entry integer point and introduce no point outside the
    entry set. The budget bounds pair examination, not normalization time.
    No exact integer hull or representation-independent budgeted result is
    promised. Zero budget performs only the existing tightening.

    @satisfies PPL-SPEC-001666

    \param max_pair_tests
    The maximum number of pairwise disjunct tests to perform.
  */
  void refine_with_chvatal_cuts(dimension_type max_pair_tests);


  /*! \brief
    Extrapolates the entry receiver using \p y by the HPW01 rule.

    Retain the affine equalities of their closed hull and exactly its facet
    inequalities whose boundary meets the entry receiver. Empty is neutral.
    Self-extrapolation preserves the set. This operation does not promise
    convergence of an iteration.

    \exception std::invalid_argument
    Thrown for incompatible ambient dimensions, before value updates.

    @satisfies PPL-SPEC-001665

    \param y
    The closed polyhedron operand.
  */
  void HPW01_extrapolation_assign(const C_Polyhedron& y);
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
  C_Polyhedron(Constraint_System& cs, Recycle_Input);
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
  C_Polyhedron(Generator_System& gs, Recycle_Input);
  C_Polyhedron(const Congruence_System& cgs, Recycle_Input);

};

#include "C_Polyhedron_inlines.hh"

#endif // !defined(PPL_C_POLYHEDRON_DEFS_HH)

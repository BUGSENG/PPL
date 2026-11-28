/* Pointset_Powerset class declaration.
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

#ifndef PPL_POINTSET_POWERSET_DEFS_HH
#define PPL_POINTSET_POWERSET_DEFS_HH

#include "Pointset_Powerset_types.hh"
#include "globals_defs.hh"
#include "BHRZ03_Certificate_types.hh"
#include "Constraint_types.hh"
#include "Constraint_System_types.hh"
#include "Congruence_types.hh"
#include "Congruence_System_types.hh"
#include "C_Polyhedron_defs.hh"
#include "NNC_Polyhedron_defs.hh"
#include "Polyhedron_defs.hh"
#include "Grid_defs.hh"
#include "Partially_Reduced_Product_defs.hh"
#include "Variables_Set_types.hh"
#include "Determinate_defs.hh"
#include "Powerset_defs.hh"
#include "Poly_Con_Relation_defs.hh"
#include "Poly_Gen_Relation_defs.hh"
#include <iosfwd>
#include <list>
#include <map>

/*! \brief
  The powerset construction instantiated on PPL pointset domains.

  \ingroup PPL_CXX_interface
  \warning
  At present, the supported instantiations for the
  disjunct domain template \p PSET are the simple pointset domains:
  <CODE>C_Polyhedron</CODE>,
  <CODE>NNC_Polyhedron</CODE>,
  <CODE>Grid</CODE>,
  <CODE>Octagonal_Shape\<T\></CODE>,
  <CODE>BD_Shape\<T\></CODE>,
  <CODE>Box\<T\></CODE>.

  @satisfies PPL-SPEC-001379
  @satisfies PPL-SPEC-001393
  */
template <typename PSET>

class Parma_Polyhedra_Library::Pointset_Powerset
  : public Parma_Polyhedra_Library::Powerset
<Parma_Polyhedra_Library::Determinate<PSET> > {
public:
  typedef PSET element_type;

private:
  typedef Determinate<PSET> Det_PSET;
  typedef Powerset<Det_PSET> Base;

public:
  /*! \brief
    Returns the maximum space dimension a Pointset_Powerset<PSET> can
    handle.

    @satisfies PPL-SPEC-001392

    \return
    The maximum space dimension a Pointset_Powerset<PSET> can handle.
  */
  static dimension_type max_space_dimension();

  //! \name Constructors
  //@{

  /*! \brief
    Builds a universe (top) or empty (bottom) Pointset_Powerset.

    \param num_dimensions
      The number of dimensions of the vector space enclosing the powerset;

      \param kind
      Specifies whether the universe or the empty powerset has to be built.

    @satisfies PPL-SPEC-001392
  */
  explicit
  Pointset_Powerset(dimension_type num_dimensions = 0,
                    Degenerate_Element kind = UNIVERSE);

  /*! \brief
    Ordinary copy constructor.

    The complexity argument is ignored.

    @satisfies PPL-SPEC-001393

    \param y
    The source value used to initialize this object.
    \param complexity
    The requested complexity bound for the conversion.
  */
  Pointset_Powerset(const Pointset_Powerset& y,
                    Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Conversion constructor: the type <CODE>QH</CODE> of the disjuncts
    in the source powerset is different from <CODE>PSET</CODE>.

    \param y
    The powerset to be used to build the new powerset.

    \param complexity
    The maximal complexity of any algorithms used.

  @satisfies PPL-SPEC-001396
  */
  template <typename QH>

  explicit Pointset_Powerset(const Pointset_Powerset<QH>& y,
                             Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Creates a Pointset_Powerset from a product
    This will be created as a single disjunct of type PSET that
    approximates the product.

  @satisfies PPL-SPEC-001397

    \param prp
    The partially reduced product operand.
    \param complexity
    The requested complexity bound for the conversion.
  */
  template <typename QH1, typename QH2, typename R>

  explicit
  Pointset_Powerset(const Partially_Reduced_Product<QH1, QH2, R>& prp,
                    Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Creates a Pointset_Powerset with a single disjunct approximating
    the system of constraints \p cs.

  @satisfies PPL-SPEC-001394

    \param cs
    The source constraint system used to construct the object.
  */
  explicit Pointset_Powerset(const Constraint_System& cs);

  /*! \brief
    Creates a Pointset_Powerset with a single disjunct approximating
    the system of congruences \p cgs.

  @satisfies PPL-SPEC-001394

    \param cgs
    The source congruence system used to construct the object.
  */
  explicit Pointset_Powerset(const Congruence_System& cgs);


  /*! \brief
    Builds a pointset_powerset out of a closed polyhedron.

    Builds a powerset that is either empty (if the polyhedron is found
      to be empty) or contains a single disjunct approximating the
      polyhedron; this must only use algorithms that do not exceed the
      specified complexity.  The powerset inherits the space dimension
      of the polyhedron.

      \param ph
      The closed polyhedron to be used to build the powerset.

      \param complexity
      The maximal complexity of any algorithms used.

      \exception std::length_error
      Thrown if the space dimension of \p ph exceeds the maximum
      allowed space dimension.

    @satisfies PPL-SPEC-001395
  */
  explicit Pointset_Powerset(const C_Polyhedron& ph,
                             Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a pointset_powerset out of an nnc polyhedron.

    Builds a powerset that is either empty (if the polyhedron is found
      to be empty) or contains a single disjunct approximating the
      polyhedron; this must only use algorithms that do not exceed the
      specified complexity.  The powerset inherits the space dimension
      of the polyhedron.

      \param ph
      The closed polyhedron to be used to build the powerset.

      \param complexity
      The maximal complexity of any algorithms used.

      \exception std::length_error
      Thrown if the space dimension of \p ph exceeds the maximum
      allowed space dimension.

    @satisfies PPL-SPEC-001395
  */
  explicit Pointset_Powerset(const NNC_Polyhedron& ph,
                             Complexity_Class complexity = ANY_COMPLEXITY);


  /*! \brief
    Builds a pointset_powerset out of a grid.

    If the grid is nonempty, builds a powerset containing a single
      disjunct approximating the grid. Builds the empty powerset
      otherwise. The powerset inherits the space dimension of the grid.

      \param gr
      The grid to be used to build the powerset.

      \param complexity
      This argument is ignored.

      \exception std::length_error
      Thrown if the space dimension of \p gr exceeds the maximum
      allowed space dimension.

    @satisfies PPL-SPEC-001395
  */
  explicit Pointset_Powerset(const Grid& gr,
                             Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a pointset_powerset out of an octagonal shape.

    If the octagonal shape is nonempty, builds a powerset
    containing a single disjunct approximating the octagonal
    shape. Builds the empty powerset otherwise. The powerset
    inherits the space dimension of the octagonal shape.

    \param os
    The octagonal shape to be used to build the powerset.

    \param complexity
    This argument is ignored.

    \exception std::length_error
    Thrown if the space dimension of \p os exceeds the maximum
    allowed space dimension.

  @satisfies PPL-SPEC-001395
  */
  template <typename T>

  explicit Pointset_Powerset(const Octagonal_Shape<T>& os,
                             Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a pointset_powerset out of a bd shape.

    If the bd shape is nonempty, builds a powerset containing a
    single disjunct approximating the bd shape. Builds the empty
    powerset otherwise.  The powerset inherits the space dimension
    of the bd shape.

    \param bds
    The bd shape to be used to build the powerset.

    \param complexity
    This argument is ignored.

    \exception std::length_error
    Thrown if the space dimension of \p bds exceeds the maximum
    allowed space dimension.

  @satisfies PPL-SPEC-001395
  */
  template <typename T>

  explicit Pointset_Powerset(const BD_Shape<T>& bds,
                             Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a pointset_powerset out of a box.

    If the box is nonempty, builds a powerset containing a single
    disjunct approximating the box. Builds the empty powerset
    otherwise.  The powerset inherits the space dimension of the box.

    \param box
    The box to be used to build the powerset.

    \param complexity
    This argument is ignored.

    \exception std::length_error
    Thrown if the space dimension of \p box exceeds the maximum
    allowed space dimension.

  @satisfies PPL-SPEC-001395
  */
  template <typename Interval>

  explicit Pointset_Powerset(const Box<Interval>& box,
                             Complexity_Class complexity = ANY_COMPLEXITY);

  //@} // Constructors and Destructor

  //! \name Member Functions that Do Not Modify the Pointset_Powerset
  //@{

  /*! \brief
    Returns the dimension of the vector space enclosing \p *this.

    @satisfies PPL-SPEC-001392

    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Returns the dimension of the affine hull of the represented union.

    @satisfies PPL-SPEC-001400

    \return
    The dimension of the affine hull of the represented union.
  */
  dimension_type affine_dimension() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is
    an empty powerset.

  @satisfies PPL-SPEC-001399

    \return
    <CODE>true</CODE> if and only if \p *this is an empty powerset.
  */
  bool is_empty() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this
    is the top element of the powerset lattice.

    This structural query looks for a universe disjunct. Several proper
    disjuncts can jointly cover the ambient space without this query
    succeeding; use geometric coverage for that union-level question.

    @satisfies PPL-SPEC-001399

    \return
    <CODE>true</CODE> if and only if \p *this is the top element of the
    powerset lattice.
  */
  bool is_universe() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if all the disjuncts
    in \p *this are topologically closed.

    Reduce entailment redundancies before testing each remaining disjunct.
    A false result can be conservative: nonclosed disjuncts may together
    form a closed geometric union.

    @satisfies PPL-SPEC-001401

    \return
    <CODE>true</CODE> if and only if all the disjuncts in \p *this are
    topologically closed.
  */
  bool is_topologically_closed() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if all elements in \p *this
    are bounded.

  @satisfies PPL-SPEC-001401

    \return
    <CODE>true</CODE> if and only if all elements in \p *this are bounded.
  */
  bool is_bounded() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this and \p y are disjoint.

    \exception std::invalid_argument
    Thrown if \p x and \p y are topology-incompatible or
    dimension-incompatible.

    \param y
    The powerset operand.
    \return
    <CODE>true</CODE> if and only if \p *this and \p y are disjoint.
  @satisfies PPL-SPEC-001402
  */
  bool is_disjoint_from(const Pointset_Powerset& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is discrete.

    @satisfies PPL-SPEC-001401

    \return
    <CODE>true</CODE> if and only if \p *this is discrete.
  */
  bool is_discrete() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p var is constrained in
    \p *this.

    \exception std::invalid_argument
    Thrown if \p var is not a space dimension of \p *this.

    \note
    A variable is constrained if there exists a non-redundant disjunct
    that is constraining the variable: this definition relies on the
    powerset lattice structure and may be somewhat different from the
    geometric intuition.
    For instance, variable \f$x\f$ is constrained in the powerset
    \f[
      \mathit{ps} = \bigl\{ \{ x \geq 0 \}, \{ x \leq 0 \} \bigr\},
    \f]
    even though \f$\mathit{ps}\f$ is geometrically equal to the
    whole vector space.

  @satisfies PPL-SPEC-001401

    \param var
    The variable whose coefficient or dimension is selected.
    \return
    <CODE>true</CODE> if and only if \p var is constrained in \p *this.
  */
  bool constrains(Variable var) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p expr is
    bounded from above in \p *this.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

  @satisfies PPL-SPEC-001404

    \param expr
    The linear expression operand.
    \return
    <CODE>true</CODE> if and only if \p expr is bounded from above in \p
    *this.
  */
  bool bounds_from_above(const Linear_Expression& expr) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p expr is
    bounded from below in \p *this.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

  @satisfies PPL-SPEC-001404

    \param expr
    The linear expression operand.
    \return
    <CODE>true</CODE> if and only if \p expr is bounded from below in \p
    *this.
  */
  bool bounds_from_below(const Linear_Expression& expr) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is not empty
    and \p expr is bounded from above in \p *this, in which case
    the supremum value is computed.

    \param expr
    The linear expression to be maximized subject to \p *this;

    \param sup_n
    The numerator of the supremum value;

    \param sup_d
    The denominator of the supremum value;

    \param maximum
    <CODE>true</CODE> if and only if the supremum is also the maximum value.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty or \p expr is not bounded from above,
    <CODE>false</CODE> is returned and \p sup_n, \p sup_d
    and \p maximum are left untouched.

  @satisfies PPL-SPEC-001405

    \return
    <CODE>true</CODE> if and only if \p *this is not empty and \p expr is
    bounded from above in \p *this, in which case the supremum value is
    computed.
  */
  bool maximize(const Linear_Expression& expr,
                Coefficient& sup_n, Coefficient& sup_d, bool& maximum) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is not empty
    and \p expr is bounded from above in \p *this, in which case
    the supremum value and a point where \p expr reaches it are computed.

    \param expr
    The linear expression to be maximized subject to \p *this;

    \param sup_n
    The numerator of the supremum value;

    \param sup_d
    The denominator of the supremum value;

    \param maximum
    <CODE>true</CODE> if and only if the supremum is also the maximum value;

    \param g
    When maximization succeeds, will be assigned a point or closure
    point returned by a disjunct yielding the selected supremum value.
    Among disjuncts yielding the same value, a witness from one reporting
    attainment is preferred.  The witness has the guarantees provided
    by the underlying pointset domain.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty or \p expr is not bounded from above,
    <CODE>false</CODE> is returned and \p sup_n, \p sup_d, \p maximum
    and \p g are left untouched.

  @satisfies PPL-SPEC-001405

    \return
    <CODE>true</CODE> if and only if \p *this is not empty and \p expr is
    bounded from above in \p *this, in which case the supremum value and a
    point where \p expr reaches it are computed.
  */
  bool maximize(const Linear_Expression& expr,
                Coefficient& sup_n, Coefficient& sup_d, bool& maximum,
                Generator& g) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is not empty
    and \p expr is bounded from below in \p *this, in which case
    the infimum value is computed.

    \param expr
    The linear expression to be minimized subject to \p *this;

    \param inf_n
    The numerator of the infimum value;

    \param inf_d
    The denominator of the infimum value;

    \param minimum
    <CODE>true</CODE> if and only if the infimum is also the minimum value.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty or \p expr is not bounded from below,
    <CODE>false</CODE> is returned and \p inf_n, \p inf_d
    and \p minimum are left untouched.

  @satisfies PPL-SPEC-001405

    \return
    <CODE>true</CODE> if and only if \p *this is not empty and \p expr is
    bounded from below in \p *this, in which case the infimum value is
    computed.
  */
  bool minimize(const Linear_Expression& expr,
                Coefficient& inf_n, Coefficient& inf_d, bool& minimum) const;


  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is not empty
    and \p expr is bounded from below in \p *this, in which case
    the infimum value and a point where \p expr reaches it are computed.

    \param expr
    The linear expression to be minimized subject to \p *this;

    \param inf_n
    The numerator of the infimum value;

    \param inf_d
    The denominator of the infimum value;

    \param minimum
    <CODE>true</CODE> if and only if the infimum is also the minimum value;

    \param g
    When minimization succeeds, will be assigned a point or closure
    point returned by a disjunct yielding the selected infimum value.
    Among disjuncts yielding the same value, a witness from one reporting
    attainment is preferred.  The witness has the guarantees provided
    by the underlying pointset domain.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty or \p expr is not bounded from below,
    <CODE>false</CODE> is returned and \p inf_n, \p inf_d, \p minimum
    and \p g are left untouched.

  @satisfies PPL-SPEC-001405

    \return
    <CODE>true</CODE> if and only if \p *this is not empty and \p expr is
    bounded from below in \p *this, in which case the infimum value and a
    point where \p expr reaches it are computed.
  */
  bool minimize(const Linear_Expression& expr,
                Coefficient& inf_n, Coefficient& inf_d, bool& minimum,
                Generator& g) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this geometrically
    covers \p y, i.e., if any point (in some element) of \p y is also
    a point (of some element) of \p *this.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    \warning
    This may be <EM>really</EM> expensive! For powersets of grids the
    test partitions each disjunct of \p y into cosets of the disjuncts of
    \p *this: the number of cosets, hence the time and memory, grows with
    the magnitude (not the bit length) of the coefficients and moduli, so it
    can be exponential in the size of the input.

  @satisfies PPL-SPEC-001403

    \param y
    The powerset operand.
    \return
    <CODE>true</CODE> if and only if \p *this geometrically covers \p y,
    i.e., if any point (in some element) of \p y is also a point (of some
    element) of \p *this.
  */
  bool geometrically_covers(const Pointset_Powerset& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is geometrically
    equal to \p y, i.e., if (the elements of) \p *this and \p y
    contain the same set of points.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    \warning
    This may be <EM>really</EM> expensive! For powersets of grids the cost
    grows with the magnitude of the coefficients and moduli, as explained
    for geometrically_covers().

  @satisfies PPL-SPEC-001403

    \param y
    The powerset operand.
    \return
    <CODE>true</CODE> if and only if \p *this is geometrically equal to \p
    y, i.e., if (the elements of) \p *this and \p y contain the same set of
    points.
  */
  bool geometrically_equals(const Pointset_Powerset& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if each disjunct
      of \p y is contained in a disjunct of \p *this.

    This tests coverage of each stored donor disjunct by a single receiver
    disjunct. It is distinct from geometrically_covers(), which can use
    several receiver disjuncts together to cover one donor.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are topology-incompatible or
    dimension-incompatible.

  @satisfies PPL-SPEC-001402

    \param y
    The powerset operand.
    \return
    \c true if this represented set includes the other operand; \c false
    otherwise.
  */
  bool contains(const Pointset_Powerset& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if each disjunct
      of \p y is strictly contained in a disjunct of \p *this.

    Reduce the receiver first. The per-disjunct condition is vacuously true
    for an empty stored donor collection, including an empty receiver.
    It is not strict geometric containment of the represented unions.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are topology-incompatible or
    dimension-incompatible.

  @satisfies PPL-SPEC-001402

    \param y
    The powerset operand.
    \return
    \c true if this represented set properly includes the other operand; \c
    false otherwise.
  */
  bool strictly_contains(const Pointset_Powerset& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this
    contains at least one integer point.

  @satisfies PPL-SPEC-001401

    \return
    \c true if a finite integer belongs to the represented set; \c false
    otherwise.
  */
  bool contains_integer_point() const;

  /*! \brief
    Returns the relations holding between the powerset \p *this
    and the constraint \p c.

    \exception std::invalid_argument
    Thrown if \p *this and constraint \p c are dimension-incompatible.

  @satisfies PPL-SPEC-001406

    \param c
    The constraint operand.
    \return
    The relations holding between the powerset \p *this and the constraint
    \p c.
  */
  Poly_Con_Relation relation_with(const Constraint& c) const;

  /*! \brief
    Returns the relations holding between the powerset \p *this
    and the generator \p g.

    \exception std::invalid_argument
    Thrown if \p *this and generator \p g are dimension-incompatible.

  @satisfies PPL-SPEC-001406

    \param g
    The generator operand.
    \return
    The relations holding between the powerset \p *this and the generator \p
    g.
  */
  Poly_Gen_Relation relation_with(const Generator& g) const;

  /*! \brief
    Returns the relations holding between the powerset \p *this
    and the congruence \p c.

    \exception std::invalid_argument
    Thrown if \p *this and congruence \p c are dimension-incompatible.

  @satisfies PPL-SPEC-001406

    \param cg
    The congruence operand.
    \return
    The relations holding between the powerset \p *this and the congruence
    \p c.
  */
  Poly_Con_Relation relation_with(const Congruence& cg) const;

  /*! \brief
    Returns a lower bound to the total size in bytes of the memory
    occupied by \p *this.

  @satisfies PPL-SPEC-001432

    \return
    A lower bound to the total size in bytes of the memory occupied by \p
    *this.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns a lower bound to the size in bytes of the memory
    managed by \p *this.

  @satisfies PPL-SPEC-001432

    \return
    A lower bound to the size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Returns a 32-bit hash code for \p *this.

    If \p x and \p y are such that <CODE>x == y</CODE>,
    then <CODE>x.hash_code() == y.hash_code()</CODE>.

  @satisfies PPL-SPEC-001432

    \return
    A 32-bit hash code for \p *this.
  */
  int32_t hash_code() const;

  /*! \brief
    Checks if all the invariants are satisfied.

    @satisfies PPL-SPEC-001432

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

  //@} // Member Functions that Do Not Modify the Pointset_Powerset

  //! \name Space Dimension Preserving Member Functions that May Modify the Pointset_Powerset
  //@{

  /*! \brief
    Adds to \p *this the disjunct \p ph.

    \exception std::invalid_argument
      Thrown if \p *this and \p ph are dimension-incompatible.

    @satisfies PPL-SPEC-001398

    \param ph
    The pointset operand.
  */
  void add_disjunct(const PSET& ph);

  /*! \brief
    Intersects \p *this with constraint \p c.

    \exception std::invalid_argument
      Thrown if \p *this and constraint \p c are topology-incompatible
      or dimension-incompatible.

    @satisfies PPL-SPEC-001407

    \param c
    The constraint operand.
  */
  void add_constraint(const Constraint& c);

  /*! \brief
    Use the constraint \p c to refine \p *this.

    \param c
    The constraint to be used for refinement.

    \exception std::invalid_argument
    Thrown if \p *this and \p c are dimension-incompatible.

  @satisfies PPL-SPEC-001407
  */
  void refine_with_constraint(const Constraint& c);

  /*! \brief
    Intersects \p *this with the constraints in \p cs.

    \param cs
      The constraints to intersect with.

      \exception std::invalid_argument
      Thrown if \p *this and \p cs are topology-incompatible or
      dimension-incompatible.

    @satisfies PPL-SPEC-001407
  */
  void add_constraints(const Constraint_System& cs);

  /*! \brief
    Use the constraints in \p cs to refine \p *this.

    \param  cs
     The constraints to be used for refinement.

     \exception std::invalid_argument
     Thrown if \p *this and \p cs are dimension-incompatible.

  @satisfies PPL-SPEC-001407
  */
  void refine_with_constraints(const Constraint_System& cs);

  /*! \brief
    Intersects \p *this with congruence \p cg.

    \exception std::invalid_argument
      Thrown if \p *this and congruence \p cg are topology-incompatible
      or dimension-incompatible.

    @satisfies PPL-SPEC-001408

    \param cg
    The congruence operand.
  */
  void add_congruence(const Congruence& cg);

  /*! \brief
    Use the congruence \p cg to refine \p *this.

    \param cg
    The congruence to be used for refinement.

    \exception std::invalid_argument
    Thrown if \p *this and \p cg are dimension-incompatible.

  @satisfies PPL-SPEC-001408
  */
  void refine_with_congruence(const Congruence& cg);

  /*! \brief
    Intersects \p *this with the congruences in \p cgs.

    \param cgs
      The congruences to intersect with.

      \exception std::invalid_argument
      Thrown if \p *this and \p cgs are topology-incompatible or
      dimension-incompatible.

    @satisfies PPL-SPEC-001408
  */
  void add_congruences(const Congruence_System& cgs);

  /*! \brief
    Use the congruences in \p cgs to refine \p *this.

    \param  cgs
    The congruences to be used for refinement.

    \exception std::invalid_argument
    Thrown if \p *this and \p cgs are dimension-incompatible.

  @satisfies PPL-SPEC-001408
  */
  void refine_with_congruences(const Congruence_System& cgs);

  /*! \brief
    Computes the \ref Cylindrification "cylindrification" of \p *this with
    respect to space dimension \p var, assigning the result to \p *this.

    \param var
    The space dimension that will be unconstrained.

    \exception std::invalid_argument
    Thrown if \p var is not a space dimension of \p *this.

  @satisfies PPL-SPEC-001409
  */
  void unconstrain(Variable var);

  /*! \brief
    Computes the \ref Cylindrification "cylindrification" of \p *this with
    respect to the set of space dimensions \p vars,
    assigning the result to \p *this.

    \param vars
    The set of space dimension that will be unconstrained.

    \exception std::invalid_argument
    Thrown if \p *this is dimension-incompatible with one of the
    Variable objects contained in \p vars.

  @satisfies PPL-SPEC-001409
  */
  void unconstrain(const Variables_Set& vars);

  /*! \brief
    Possibly tightens \p *this by dropping some points with non-integer
    coordinates.

    \param complexity
    The maximal complexity of any algorithms used.

    \note
    Currently there is no optimality guarantee, not even if
    \p complexity is <CODE>ANY_COMPLEXITY</CODE>.

  @satisfies PPL-SPEC-001425
  */
  void drop_some_non_integer_points(Complexity_Class complexity
                                    = ANY_COMPLEXITY);

  /*! \brief
    Possibly tightens \p *this by dropping some points with non-integer
    coordinates for the space dimensions corresponding to \p vars.

    \param vars
    Points with non-integer coordinates for these variables/space-dimensions
    can be discarded.

    \param complexity
    The maximal complexity of any algorithms used.

    \note
    Currently there is no optimality guarantee, not even if
    \p complexity is <CODE>ANY_COMPLEXITY</CODE>.

  @satisfies PPL-SPEC-001425
  */
  void drop_some_non_integer_points(const Variables_Set& vars,
                                    Complexity_Class complexity
                                    = ANY_COMPLEXITY);

  /*! \brief
    Assigns to \p *this its topological closure.

    @satisfies PPL-SPEC-001424
  */
  void topological_closure_assign();

  /*! \brief
    Assigns to \p *this the intersection of \p *this and \p y.

    The result is obtained by intersecting each disjunct in \p *this
      with each disjunct in \p y and collecting all these intersections.

    @satisfies PPL-SPEC-001410

    \param y
    The powerset operand.
  */
  void intersection_assign(const Pointset_Powerset& y);

  /*! \brief Subtracts y with the selected base domain's sound precision.

    NNC polyhedra use exact finite polyhedral partitions. Other supported
    convex bases convert through NNC partitions and inherit their conversion
    precision. Grid residues may need a finite overapproximation; no general
    least-approximation guarantee is made. Self-subtraction gives empty.

    \exception std::invalid_argument
    Thrown for incompatible ambient dimensions.

    @satisfies PPL-SPEC-001411

    \param y
    The powerset operand.
  */
  void difference_assign(const Pointset_Powerset& y);

  /*! \brief
    Assigns to \p *this a \ref Powerset_Meet_Preserving_Simplification
    "meet-preserving simplification" of \p *this with respect to \p y.
    If \c false is returned, then the intersection is empty.
    Returning \c true does not in general certify a nonempty intersection.
    The result has no more disjuncts than the Omega-reduced original
    powerset and preserves its intersection with \p y. Disjuncts disjoint
    from \p y may be discarded, so the result need not contain the original
    powerset outside the context.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are topology-incompatible or
    dimension-incompatible.

  @satisfies PPL-SPEC-001412

    \param y
    The powerset operand.
    \return
    Assigns to \p *this a \ref Powerset_Meet_Preserving_Simplification
    "meet-preserving simplification" of \p *this with respect to \p y. If \c
    false is returned, then the intersection is empty. Returning \c true
    does not in general certify a nonempty intersection. The result has no
    more disjuncts than the Omega-reduced original powerset and preserves
    its intersection with \p y. Disjuncts disjoint from \p y may be
    discarded, so the result need not contain the original powerset outside
    the context.
  */
  bool simplify_using_context_assign(const Pointset_Powerset& y);

  /*! \brief
    Assigns to \p *this the
    \ref Single_Update_Affine_Functions "affine image"
    of \p *this under the function mapping variable \p var to the
    affine expression specified by \p expr and \p denominator.

    \param var
    The variable to which the affine expression is assigned;

    \param expr
    The numerator of the affine expression;

    \param denominator
    The denominator of the affine expression (optional argument with
    default value 1).

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this are
    dimension-incompatible or if \p var is not a space dimension of
    \p *this.

  @satisfies PPL-SPEC-001413
  */
  void affine_image(Variable var,
                    const Linear_Expression& expr,
                    Coefficient_traits::const_reference denominator
                      = Coefficient_one());

  /*! \brief
    Assigns to \p *this the
    \ref Single_Update_Affine_Functions "affine preimage"
    of \p *this under the function mapping variable \p var to the
    affine expression specified by \p expr and \p denominator.

    \param var
    The variable to which the affine expression is assigned;

    \param expr
    The numerator of the affine expression;

    \param denominator
    The denominator of the affine expression (optional argument with
    default value 1).

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this are
    dimension-incompatible or if \p var is not a space dimension of
    \p *this.

  @satisfies PPL-SPEC-001414
  */
  void affine_preimage(Variable var,
                    const Linear_Expression& expr,
                    Coefficient_traits::const_reference denominator
                      = Coefficient_one());

  /*! \brief
    Assigns to \p *this the image of \p *this with respect to the
    \ref Generalized_Affine_Relations "generalized affine relation"
    \f$\mathrm{var}' \relsym \frac{\mathrm{expr}}{\mathrm{denominator}}\f$,
    where \f$\mathord{\relsym}\f$ is the relation symbol encoded
    by \p relsym.

    \param var
    The left hand side variable of the generalized affine relation;

    \param relsym
    The relation symbol;

    \param expr
    The numerator of the right hand side affine expression;

    \param denominator
    The denominator of the right hand side affine expression (optional
    argument with default value 1).

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this are
    dimension-incompatible or if \p var is not a space dimension of \p *this
    or if \p *this is a C_Polyhedron and \p relsym is a strict
    relation symbol.

  @satisfies PPL-SPEC-001415
  */
  void generalized_affine_image(Variable var,
                                Relation_Symbol relsym,
                                const Linear_Expression& expr,
                                Coefficient_traits::const_reference denominator
                                  = Coefficient_one());

  /*! \brief
    Assigns to \p *this the preimage of \p *this with respect to the
    \ref Generalized_Affine_Relations "generalized affine relation"
    \f$\mathrm{var}' \relsym \frac{\mathrm{expr}}{\mathrm{denominator}}\f$,
    where \f$\mathord{\relsym}\f$ is the relation symbol encoded
    by \p relsym.

    \param var
    The left hand side variable of the generalized affine relation;

    \param relsym
    The relation symbol;

    \param expr
    The numerator of the right hand side affine expression;

    \param denominator
    The denominator of the right hand side affine expression (optional
    argument with default value 1).

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this are
    dimension-incompatible or if \p var is not a space dimension of \p *this
    or if \p *this is a C_Polyhedron and \p relsym is a strict
    relation symbol.

    @satisfies PPL-SPEC-001416
  */
  void
  generalized_affine_preimage(Variable var,
                              Relation_Symbol relsym,
                              const Linear_Expression& expr,
                              Coefficient_traits::const_reference denominator
                              = Coefficient_one());

  /*! \brief
    Assigns to \p *this the image of \p *this with respect to the
    \ref Generalized_Affine_Relations "generalized affine relation"
    \f$\mathrm{lhs}' \relsym \mathrm{rhs}\f$, where
    \f$\mathord{\relsym}\f$ is the relation symbol encoded by \p relsym.

    \param lhs
    The left hand side affine expression;

    \param relsym
    The relation symbol;

    \param rhs
    The right hand side affine expression.

    \exception std::invalid_argument
    Thrown if \p *this is dimension-incompatible with \p lhs or \p rhs
    or if \p *this is a C_Polyhedron and \p relsym is a strict
    relation symbol.

  @satisfies PPL-SPEC-001419
  */
  void generalized_affine_image(const Linear_Expression& lhs,
                                Relation_Symbol relsym,
                                const Linear_Expression& rhs);

  /*! \brief
    Assigns to \p *this the preimage of \p *this with respect to the
    \ref Generalized_Affine_Relations "generalized affine relation"
    \f$\mathrm{lhs}' \relsym \mathrm{rhs}\f$, where
    \f$\mathord{\relsym}\f$ is the relation symbol encoded by \p relsym.

    \param lhs
    The left hand side affine expression;

    \param relsym
    The relation symbol;

    \param rhs
    The right hand side affine expression.

    \exception std::invalid_argument
    Thrown if \p *this is dimension-incompatible with \p lhs or \p rhs
    or if \p *this is a C_Polyhedron and \p relsym is a strict
    relation symbol.

  @satisfies PPL-SPEC-001419
  */
  void generalized_affine_preimage(const Linear_Expression& lhs,
                                   Relation_Symbol relsym,
                                   const Linear_Expression& rhs);

  /*!
    \brief
    Assigns to \p *this the image of \p *this with respect to the
    \ref Single_Update_Bounded_Affine_Relations "bounded affine relation"
    \f$\frac{\mathrm{lb\_expr}}{\mathrm{denominator}}
         \leq \mathrm{var}'
           \leq \frac{\mathrm{ub\_expr}}{\mathrm{denominator}}\f$.

    \param var
    The variable updated by the affine relation;

    \param lb_expr
    The numerator of the lower bounding affine expression;

    \param ub_expr
    The numerator of the upper bounding affine expression;

    \param denominator
    The (common) denominator for the lower and upper bounding
    affine expressions (optional argument with default value 1).

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p lb_expr (resp., \p ub_expr)
    and \p *this are dimension-incompatible or if \p var is not a space
    dimension of \p *this.

  @satisfies PPL-SPEC-001417
  */
  void bounded_affine_image(Variable var,
                            const Linear_Expression& lb_expr,
                            const Linear_Expression& ub_expr,
                            Coefficient_traits::const_reference denominator
                            = Coefficient_one());

  /*!
    \brief
    Assigns to \p *this the preimage of \p *this with respect to the
    \ref Single_Update_Bounded_Affine_Relations "bounded affine relation"
    \f$\frac{\mathrm{lb\_expr}}{\mathrm{denominator}}
         \leq \mathrm{var}'
           \leq \frac{\mathrm{ub\_expr}}{\mathrm{denominator}}\f$.

    \param var
    The variable updated by the affine relation;

    \param lb_expr
    The numerator of the lower bounding affine expression;

    \param ub_expr
    The numerator of the upper bounding affine expression;

    \param denominator
    The (common) denominator for the lower and upper bounding
    affine expressions (optional argument with default value 1).

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p lb_expr (resp., \p ub_expr)
    and \p *this are dimension-incompatible or if \p var is not a space
    dimension of \p *this.

  @satisfies PPL-SPEC-001418
  */
  void bounded_affine_preimage(Variable var,
                               const Linear_Expression& lb_expr,
                               const Linear_Expression& ub_expr,
                               Coefficient_traits::const_reference denominator
                               = Coefficient_one());

  /*! \brief
    Assigns to \p *this the result of computing the
    \ref Time_Elapse_Operator "time-elapse" between \p *this and \p y.

    The result is obtained by computing the pairwise
    \ref Time_Elapse_Operator "time elapse" of each disjunct
    in \p *this with each disjunct in \p y.

  @satisfies PPL-SPEC-001424

    \param y
    The powerset operand.
  */
  void time_elapse_assign(const Pointset_Powerset& y);

  /*! \brief
    \ref Wrapping_Operator "Wraps" the specified dimensions of the
    vector space.

    \param vars
    The set of Variable objects corresponding to the space dimensions
    to be wrapped.

    \param w
    The width of the bounded integer type corresponding to
    all the dimensions to be wrapped.

    \param r
    The representation of the bounded integer type corresponding to
    all the dimensions to be wrapped.

    \param o
    The overflow behavior of the bounded integer type corresponding to
    all the dimensions to be wrapped.

    \param cs_p
    Possibly null pointer to a constraint system whose variables
    are contained in \p vars.  If <CODE>*cs_p</CODE> depends on
    variables not in \p vars, the behavior is undefined.
    When non-null, the pointed-to constraint system is assumed to
    represent the conditional or looping construct guard with respect
    to which wrapping is performed.  Since wrapping requires the
    computation of upper bounds and due to non-distributivity of
    constraint refinement over upper bounds, passing a constraint
    system in this way can be more precise than refining the result of
    the wrapping operation with the constraints in <CODE>*cs_p</CODE>.

    \param complexity_threshold
    A precision parameter of the \ref Wrapping_Operator "wrapping operator":
    higher values result in possibly improved precision.

    \param wrap_individually
    <CODE>true</CODE> if the dimensions should be wrapped individually
    (something that results in much greater efficiency to the detriment of
    precision).

    \exception std::invalid_argument
    Thrown if <CODE>*cs_p</CODE> is dimension-incompatible with
    \p vars, or if \p *this is dimension-incompatible \p vars or with
    <CODE>*cs_p</CODE>.

  @satisfies PPL-SPEC-001425
  */
  void wrap_assign(const Variables_Set& vars,
                   Bounded_Integer_Type_Width w,
                   Bounded_Integer_Type_Representation r,
                   Bounded_Integer_Type_Overflow o,
                   const Constraint_System* cs_p = nullptr,
                   unsigned complexity_threshold = default_wrap_complexity_threshold,
                   bool wrap_individually = true);

  /*! \brief Repeatedly merges pairs whose base test certifies exact union.

    Remove entailment redundancies, then repeat successful exact pair merges
    until no remaining pair is accepted by upper_bound_assign_if_exact().
    Preserve the represented union. This does not promise a globally minimum
    number of disjuncts, a canonical decomposition or completeness of the
    underlying exact-union decision.

    @satisfies PPL-SPEC-001426
  */
  void pairwise_reduce();

  /*! \brief
    Assigns to \p *this the result of applying the
    \ref pps_bgp99_extrapolation "BGP99 extrapolation operator"
    to \p *this and \p y, using the widening function \p widen_fun
    and the cardinality threshold \p max_disjuncts.

    \param y
    A powerset that <EM>must</EM> definitely entail \p *this;

    \param widen_fun
    The widening function to be used on polyhedra objects. It is obtained
    from the corresponding widening method by using the helper function
    Parma_Polyhedra_Library::widen_fun_ref. Legal values are, e.g.,
    <CODE>widen_fun_ref(&Polyhedron::H79_widening_assign)</CODE> and
    <CODE>widen_fun_ref(&Polyhedron::limited_H79_extrapolation_assign, cs)</CODE>;

    \param max_disjuncts
    The maximum number of disjuncts occurring in the powerset \p *this
    <EM>before</EM> starting the computation. If this number is exceeded,
    some of the disjuncts in \p *this are collapsed (i.e., joined together).
    A value of zero disables this cardinality restriction.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    For a description of the extrapolation operator,
    see \ref BGP99 "[BGP99]" and \ref BHZ03b "[BHZ03b]".

  @satisfies PPL-SPEC-001427
  */
  template <typename Widening>

  void BGP99_extrapolation_assign(const Pointset_Powerset& y,
                                  Widening widen_fun,
                                  unsigned max_disjuncts);

  /*! \brief
    Assigns to \p *this the result of computing the
    \ref pps_certificate_widening "BHZ03-widening"
    between \p *this and \p y, using the widening function \p widen_fun
    certified by the convergence certificate \p Cert.

    \param y
    The finite powerset computed in the previous iteration step.
    It <EM>must</EM> definitely entail \p *this;

    \param widen_fun
    The widening function to be used on disjuncts.
    It is obtained from the corresponding widening method by using
    the helper function widen_fun_ref. Legal values are, e.g.,
    <CODE>widen_fun_ref(&Polyhedron::H79_widening_assign)</CODE> and
    <CODE>widen_fun_ref(&Polyhedron::limited_H79_extrapolation_assign, cs)</CODE>.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    \warning
    In order to obtain a proper widening operator, the template parameter
    \p Cert should be a finite convergence certificate for the base-level
    widening function \p widen_fun; otherwise, an extrapolation operator is
    obtained.
    For a description of the methods that should be provided
    by \p Cert, see BHRZ03_Certificate, H79_Certificate or CC76_Certificate.

  @satisfies PPL-SPEC-001428
  */
  template <typename Cert, typename Widening>

  void BHZ03_widening_assign(const Pointset_Powerset& y, Widening widen_fun);

  //@} // Space Dimension Preserving Member Functions that May Modify [...]

  //! \name Member Functions that May Modify the Dimension of the Vector Space
  //@{

  /*! \brief
    The assignment operator
    (\p *this and \p y can be dimension-incompatible).

  @satisfies PPL-SPEC-001393

    \param y
    The powerset operand.
    \return
    A reference to \p *this after the update.
  */
  Pointset_Powerset& operator=(const Pointset_Powerset& y);

  /*! \brief Replaces this value with the union of converted source disjuncts.

    Use the destination base conversion, retaining the source dimension and
    inheriting its soundness and exactness. Construct a candidate before
    swapping it into this receiver, so conversion failure does not install
    a partial replacement. Return this receiver on success.

    @satisfies PPL-SPEC-001396

    \param y
    The powerset operand.
    \return
    A reference to \p *this after the update.
  */
  template <typename QH>

  Pointset_Powerset& operator=(const Pointset_Powerset<QH>& y);

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-001393

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Pointset_Powerset& y);

  /*! \brief
    Adds \p m new dimensions to the vector space containing \p *this
    and embeds each disjunct in \p *this in the new space.

  @satisfies PPL-SPEC-001420

    \param m
    The number of space dimensions to add.
  */
  void add_space_dimensions_and_embed(dimension_type m);

  /*! \brief
    Adds \p m new dimensions to the vector space containing \p *this
    without embedding the disjuncts in \p *this in the new space.

  @satisfies PPL-SPEC-001420

    \param m
    The number of space dimensions to add.
  */
  void add_space_dimensions_and_project(dimension_type m);

  /*! \brief
    Assigns to \p *this the concatenation of \p *this and \p y.

    The result is obtained by computing the pairwise
      \ref Concatenating_Polyhedra "concatenation" of each disjunct
      in \p *this with each disjunct in \p y.

    @satisfies PPL-SPEC-001423

    \param y
    The powerset operand.
  */
  void concatenate_assign(const Pointset_Powerset& y);

  /*! \brief
    Removes all the specified space dimensions.

    \param vars
      The set of Variable objects corresponding to the space dimensions
      to be removed.

      \exception std::invalid_argument
      Thrown if \p *this is dimension-incompatible with one of the
      Variable objects contained in \p vars.

    @satisfies PPL-SPEC-001421
  */
  void remove_space_dimensions(const Variables_Set& vars);

  /*! \brief
    Removes the higher space dimensions so that the resulting space
    will have dimension \p new_dimension.

    \exception std::invalid_argument
    Thrown if \p new_dimensions is greater than the space dimension
    of \p *this.

  @satisfies PPL-SPEC-001421

    \param new_dimension
    The new dimension of the enclosing vector space.
  */
  void remove_higher_space_dimensions(dimension_type new_dimension);

  /*! \brief
    Remaps the dimensions of the vector space according to
    a partial function.

    See also Polyhedron::map_space_dimensions.

  @satisfies PPL-SPEC-001421

    \param pfunc
    The partial function mapping source dimensions to destination
    dimensions.
  */
  template <typename Partial_Function>

  void map_space_dimensions(const Partial_Function& pfunc);

  /*! \brief
    Creates \p m copies of the space dimension corresponding to \p var.

    \param var
      The variable corresponding to the space dimension to be replicated;

      \param m
      The number of replicas to be created.

      \exception std::invalid_argument
      Thrown if \p var does not correspond to a dimension of the vector
      space.

      \exception std::length_error
      Thrown if adding \p m new space dimensions would cause the vector
      space to exceed dimension <CODE>max_space_dimension()</CODE>.

      If \p *this has space dimension \f$n\f$, with \f$n > 0\f$,
      and <CODE>var</CODE> has space dimension \f$k \leq n\f$,
      then the \f$k\f$-th space dimension is
      \ref Expanding_One_Dimension_of_the_Vector_Space_to_Multiple_Dimensions
      "expanded" to \p m new space dimensions
      \f$n\f$, \f$n+1\f$, \f$\dots\f$, \f$n+m-1\f$.

    @satisfies PPL-SPEC-001422
  */
  void expand_space_dimension(Variable var, dimension_type m);

  /*! \brief
    Folds the space dimensions in \p vars into \p dest.

    \param vars
      The set of Variable objects corresponding to the space dimensions
      to be folded;

      \param dest
      The variable corresponding to the space dimension that is the
      destination of the folding operation.

      \exception std::invalid_argument
      Thrown if \p *this is dimension-incompatible with \p dest or with
      one of the Variable objects contained in \p vars.  Also
      thrown if \p dest is contained in \p vars.

      If \p *this has space dimension \f$n\f$, with \f$n > 0\f$,
      <CODE>dest</CODE> has space dimension \f$k \leq n\f$,
      \p vars is a set of variables whose maximum space dimension
      is also less than or equal to \f$n\f$, and \p dest is not a member
      of \p vars, then the space dimensions corresponding to
      variables in \p vars are
      \ref Folding_Multiple_Dimensions_of_the_Vector_Space_into_One_Dimension
      "folded" into the \f$k\f$-th space dimension.

    @satisfies PPL-SPEC-001422
  */
  void fold_space_dimensions(const Variables_Set& vars, Variable dest);

  //@} // Member Functions that May Modify the Dimension of the Vector Space

public:
  typedef typename Base::size_type size_type;
  typedef typename Base::value_type value_type;
  typedef typename Base::iterator iterator;
  typedef typename Base::const_iterator const_iterator;
  typedef typename Base::reverse_iterator reverse_iterator;
  typedef typename Base::const_reverse_iterator const_reverse_iterator;

  /*! @fn void ascii_dump() const
      \brief Writes the reloadable collection record to the diagnostic stream.

      @satisfies PPL-SPEC-001431
  */
  /*! @fn void ascii_dump(std::ostream&) const
      \brief Writes stored size, ambient dimension and each base-domain record.

      @satisfies PPL-SPEC-001431
  */
  /*! @fn void print() const
      \brief Writes the human-readable powerset presentation.

      @satisfies PPL-SPEC-001431
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly.
    Returns <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.

  @satisfies PPL-SPEC-001431
    Build an independent candidate, checking its dimension and each complete
    base record before installing it. Parser rejection preserves this
    receiver, although the stream's consumed prefix is not restored.
    Successful loading need not produce a reduced decomposition.

    \param s
    The stream from which the representation is read.
    \return
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly. Returns
    <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.
  */
  bool ascii_load(std::istream& s);

private:
  typedef typename Base::Sequence Sequence;
  typedef typename Base::Sequence_iterator Sequence_iterator;
  typedef typename Base::Sequence_const_iterator Sequence_const_iterator;

  //! The number of dimensions of the enclosing vector space.
  dimension_type space_dim;

  /*! \brief
    Assigns to \p dest a \ref Powerset_Meet_Preserving_Simplification
    "powerset meet-preserving enlargement" of itself with respect to
    \p *this.  If \c false is returned, then the intersection is empty.

    \note
    It is assumed that \p *this is nonempty and that \p *this and
    \p dest are topology-compatible and dimension-compatible.
  @satisfies PPL-SPEC-001412
  */
  bool intersection_preserving_enlarge_element(PSET& dest) const;

  /*! \brief Widens every covered current/previous disjunct pair.

    Require common dimension and y.definitely_entails(*this). For each
    current disjunct containing a previous one, widen a copy of that current
    disjunct relative to the previous one. Retain uncovered current disjuncts
    and install the resulting collection. The base widening must preserve
    its containing-first-operand soundness contract.

    @satisfies PPL-SPEC-001427
  */
  template <typename Widening>
  void BGP99_heuristics_assign(const Pointset_Powerset& y, Widening widen_fun);

  /*! \brief Counts certificates of the current reduced disjuncts.

    Require an omega-reduced collection and an initially empty cert_ms.
    Construct one Cert per disjunct and increment its map multiplicity;
    Cert::Compare groups equivalent certificate values. Certificate
    construction and ordering must satisfy the selected widening protocol.

    @satisfies PPL-SPEC-001428
  */
  template <typename Cert>
  void collect_certificates(std::map<Cert, size_type,
                                     typename Cert::Compare>& cert_ms) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if the current set of disjuncts
    is stabilizing with respect to the multiset of certificates \p y_cert_ms.

  @satisfies PPL-SPEC-001428
  */
  template <typename Cert>

  bool is_cert_multiset_stabilizing(const std::map<Cert, size_type,
                                                   typename Cert::Compare>&
                                    y_cert_ms) const;

  /*! \brief Combines constraint or congruence relation flags across disjuncts.

    Require an admitted descriptor and reject excessive dimension. Inclusion,
    disjointness and saturation are universal; a strict intersection needs
    a disjunct witness or both a nonempty included and a nonempty disjoint
    part. An empty collection has the three vacuous universal flags and no
    strict-intersection witness.


  @satisfies PPL-SPEC-001406
  */
  template <typename Cons_or_Congr>
  Poly_Con_Relation relation_with_aux(const Cons_or_Congr& c) const;

  // Exact conversions to NNC_Polyhedron preserve the source's protected
  // reduction flag.  Keep the NNC specialization's friendship so that this
  // representation detail stays out of the public conversion interface.
  friend class Pointset_Powerset<NNC_Polyhedron>;
};

namespace Parma_Polyhedra_Library {

/*! \brief
  Swaps \p x with \p y.

  \relates Pointset_Powerset

  @satisfies PPL-SPEC-001393

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
template <typename PSET>

void swap(Pointset_Powerset<PSET>& x, Pointset_Powerset<PSET>& y);

/*! \brief
  Partitions \p q with respect to \p p.

  \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-001429

  Let \p p and \p q be two polyhedra.
  The function returns an object <CODE>r</CODE> of type
  <CODE>std::pair\<PSET, Pointset_Powerset\<NNC_Polyhedron\> \></CODE>
  such that
  - <CODE>r.first</CODE> is the intersection of \p p and \p q;
  - <CODE>r.second</CODE> has the property that all its elements are
    pairwise disjoint and disjoint from \p p;
  - the set-theoretical union of <CODE>r.first</CODE> with all the
    elements of <CODE>r.second</CODE> gives \p q (i.e., <CODE>r</CODE>
    is the representation of a partition of \p q).

  \if Include_Implementation_Details

  See \ref Sri93 "Srivastava's paper" for more information about the
  implementation.
  \endif

  \param p
  The partitioning pointset.
  \param q
  The partitioned pointset.
  \return
  The intersection and the finite powerset partition of the remainder, as
  described above.
*/
template <typename PSET>
std::pair<PSET, Pointset_Powerset<NNC_Polyhedron> >
linear_partition(const PSET& p, const PSET& q);

/*! \brief
  Returns <CODE>true</CODE> if and only if the union of
  the NNC polyhedra in \p ps contains the NNC polyhedron \p ph.

  \relates Pointset_Powerset

  @satisfies PPL-SPEC-001403

  \param ph
  The not-necessarily-closed polyhedron operand.
  \param ps
  The powerset operand.
  \return
  \c true if the pointset is covered by the powerset; \c false otherwise.
*/
bool
check_containment(const NNC_Polyhedron& ph,
                  const Pointset_Powerset<NNC_Polyhedron>& ps);


/*! \brief
  Partitions the grid \p q with respect to grid \p p if and only if
  such a partition is finite.

  \relates Parma_Polyhedra_Library::Pointset_Powerset
  Let \p p and \p q be two grids.
  The function returns an object <CODE>r</CODE> of type
  <CODE>std::pair\<PSET, Pointset_Powerset\<Grid\> \></CODE>
  such that
  - <CODE>r.first</CODE> is the intersection of \p p and \p q;
  - If there is a finite partition of \p q with respect to \p p
    the Boolean <CODE>finite_partition</CODE> is set to true and
    <CODE>r.second</CODE> has the property that all its elements are
    pairwise disjoint and disjoint from \p p and the set-theoretical
    union of <CODE>r.first</CODE> with all the elements of
    <CODE>r.second</CODE> gives \p q (i.e., <CODE>r</CODE>
    is the representation of a partition of \p q).
  - Otherwise the Boolean <CODE>finite_partition</CODE> is set to false
    and the singleton set that contains \p q is stored in
    <CODE>r.second</CODE>r.

  \warning
  A finite partition contains one grid per coset of the intersection in
  \p q, so its size grows with the magnitude (not the bit length) of the
  coefficients and moduli of \p p and \p q.

  @satisfies PPL-SPEC-001430

  \param p
  The partitioning pointset.
  \param q
  The partitioned pointset.
  \param finite_partition
  Receives the finite partition constructed by the operation.
  \return
  Let \p p and \p q be two grids. The function returns an object
  <CODE>r</CODE> of type <CODE>std::pair\<PSET, Pointset_Powerset\<Grid\>
  \></CODE> such that - <CODE>r.first</CODE> is the intersection of \p p and
  \p q; - If there is a finite partition of \p q with respect to \p p the
  Boolean <CODE>finite_partition</CODE> is set to true and
  <CODE>r.second</CODE> has the property that all its elements are pairwise
  disjoint and disjoint from \p p and the set-theoretical union of
  <CODE>r.first</CODE> with all the elements of <CODE>r.second</CODE> gives
  \p q (i.e., <CODE>r</CODE> is the representation of a partition of \p q).
  - Otherwise the Boolean <CODE>finite_partition</CODE> is set to false and
  the singleton set that contains \p q is stored in <CODE>r.second</CODE>r.
*/
std::pair<Grid, Pointset_Powerset<Grid> >
approximate_partition(const Grid& p, const Grid& q, bool& finite_partition);

/*! \brief
  Returns <CODE>true</CODE> if and only if the union of
  the grids \p ps contains the grid \p g.

  \relates Pointset_Powerset

  \warning
  The finite partitions computed by approximate_partition() have one grid
  per coset: their number, hence the time and memory used here, grows with
  the magnitude (not the bit length) of the coefficients and moduli.

  @satisfies PPL-SPEC-001403

  \param ph
  The grid operand.
  \param ps
  The powerset operand.
  \return
  \c true if the pointset is covered by the powerset; \c false otherwise.
*/
bool
check_containment(const Grid& ph,
                  const Pointset_Powerset<Grid>& ps);

/*! \brief
  Returns <CODE>true</CODE> if and only if the union of
  the objects in \p ps contains \p ph.

  \relates Pointset_Powerset
  \note
  It is assumed that the template parameter PSET can be converted
  without precision loss into an NNC_Polyhedron; otherwise,
  an incorrect result might be obtained.

  @satisfies PPL-SPEC-001403

  \param ph
  The pointset operand.
  \param ps
  The powerset operand.
  \return
  \c true if the pointset is covered by the powerset; \c false otherwise.
*/
template <typename PSET>
bool
check_containment(const PSET& ph, const Pointset_Powerset<PSET>& ps);

// Non-inline full specializations should be declared here
// so as to inhibit multiple instantiations of the generic template.
template <>
template <>
Pointset_Powerset<NNC_Polyhedron>
::Pointset_Powerset(const Pointset_Powerset<C_Polyhedron>& y,
                    Complexity_Class);

template <>
template <>
Pointset_Powerset<NNC_Polyhedron>
::Pointset_Powerset(const Pointset_Powerset<Grid>& y,
                    Complexity_Class);

template <>
template <>
Pointset_Powerset<C_Polyhedron>
::Pointset_Powerset(const Pointset_Powerset<NNC_Polyhedron>& y,
                    Complexity_Class);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief Subtracts NNC disjuncts by exact polyhedral partitioning.

  The generic member contract supplies dimension admission and result meaning.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <>
void
Pointset_Powerset<NNC_Polyhedron>
::difference_assign(const Pointset_Powerset& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief Subtracts grid disjuncts using finite or approximate coset residues.

  The generic member contract supplies dimension admission and result meaning.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <>
void
Pointset_Powerset<Grid>
::difference_assign(const Pointset_Powerset& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief Tests geometric coverage of every NNC donor disjunct.

  The generic member contract supplies dimension admission and result meaning.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <>
bool
Pointset_Powerset<NNC_Polyhedron>
::geometrically_covers(const Pointset_Powerset& y) const;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief Tests geometric coverage through finite-coset partitioning.

  The generic member contract supplies dimension admission and result meaning.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <>
bool
Pointset_Powerset<Grid>
::geometrically_covers(const Pointset_Powerset& y) const;

} // namespace Parma_Polyhedra_Library

#include "Pointset_Powerset_inlines.hh"
#include "Pointset_Powerset_templates.hh"

#endif // !defined(PPL_POINTSET_POWERSET_DEFS_HH)

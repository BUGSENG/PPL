/* Partially_Reduced_Product class declaration.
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

#ifndef PPL_PARTIALLY_REDUCED_PRODUCT_DEFS_HH
#define PPL_PARTIALLY_REDUCED_PRODUCT_DEFS_HH 1

#include <utility>

#include "Partially_Reduced_Product_types.hh"
#include "globals_types.hh"
#include "Coefficient_defs.hh"
#include "Variable_types.hh"
#include "Variables_Set_types.hh"
#include "Linear_Expression_types.hh"
#include "Constraint_types.hh"
#include "Generator_types.hh"
#include "Congruence_types.hh"
#include "Grid_Generator_types.hh"
#include "Constraint_System_types.hh"
#include "Generator_System_types.hh"
#include "Congruence_System_types.hh"
#include "Grid_Generator_System_types.hh"
#include "Poly_Con_Relation_defs.hh"
#include "Poly_Gen_Relation_defs.hh"
#include "C_Polyhedron_types.hh"
#include "NNC_Polyhedron_types.hh"
#include "Grid_types.hh"
#include "Box_types.hh"
#include "BD_Shape_types.hh"
#include "Octagonal_Shape_types.hh"

namespace Parma_Polyhedra_Library {

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Partially_Reduced_Product
  Writes a textual representation of \p dp on \p s.

  @satisfies PPL-SPEC-001465

  \param s
  The stream to which the representation is written.
  \param dp
  The source partially reduced product.
  \return
  The output stream, after insertion.
*/
template <typename D1, typename D2, typename R>
std::ostream&
operator<<(std::ostream& s, const Partially_Reduced_Product<D1, D2, R>& dp);

} // namespace IO_Operators

/*! \brief
  Swaps \p x with \p y.

  \relates Partially_Reduced_Product

  @satisfies PPL-SPEC-001435

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
template <typename D1, typename D2, typename R>
void swap(Partially_Reduced_Product<D1, D2, R>& x,
          Partially_Reduced_Product<D1, D2, R>& y);

/*! \brief
  Returns <CODE>true</CODE> if and only if the components of \p x and \p y
  are pairwise equal.

  \relates Partially_Reduced_Product
  Note that \p x and \p y may be dimension-incompatible: in
  those cases, the value <CODE>false</CODE> is returned.

  @satisfies PPL-SPEC-001447

  Inequality expressions negate this comparison through C++20 rewriting.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  <CODE>true</CODE> if and only if the components of \p x and \p y are
  pairwise equal.
*/
template <typename D1, typename D2, typename R>
bool operator==(const Partially_Reduced_Product<D1, D2, R>& x,
                const Partially_Reduced_Product<D1, D2, R>& y);

} // namespace Parma_Polyhedra_Library


/*! \brief
  This class provides the reduction method for the Smash_Product
  domain.

  \ingroup PPL_CXX_interface
  The reduction classes are used to instantiate the Partially_Reduced_Product
  domain. This class propagates emptiness between its components.

  @satisfies PPL-SPEC-001438
*/
template <typename D1, typename D2>
class Parma_Polyhedra_Library::Smash_Reduction {
public:
  /*! \brief
    Default constructor.

    @satisfies PPL-SPEC-001438
  */
  Smash_Reduction();

  /*! \brief
    The smash reduction operator for propagating emptiness between the
    domain elements \p d1 and \p d2.

    If either of the the domain elements \p d1 or \p d2 is empty
    then the other is also set empty.

    \param d1
    A pointset domain element;

    \param d2
    A pointset domain element;

    @satisfies PPL-SPEC-001438
  */
  void product_reduce(D1& d1, D2& d2);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-001438
  */
  ~Smash_Reduction();
};

/*! \brief
  This class provides the reduction method for the Constraints_Product
  domain.

  \ingroup PPL_CXX_interface
  The reduction classes are used to instantiate the Partially_Reduced_Product
  domain. This class adds the constraints defining each of the component
  domains to the other component.

  @satisfies PPL-SPEC-001439
*/
template <typename D1, typename D2>
class Parma_Polyhedra_Library::Constraints_Reduction {
public:
  /*! \brief
    Default constructor.

    @satisfies PPL-SPEC-001439
  */
  Constraints_Reduction();

  /*! \brief
    The constraints reduction operator for sharing constraints between the
    domains.

    The minimized constraint system defining the domain element \p d1
    is added to \p d2 and the minimized constraint system  defining \p d2
    is added to \p d1.
    In each case, the donor domain must provide a constraint system
    in minimal form; this must define a polyhedron in which the
    donor element is contained.
    The recipient domain selects a subset of these constraints
    that it can add to the recipient element.
    For example: if the domain \p D1 is the Grid domain and \p D2
    the NNC Polyhedron domain, then only the equality constraints are copied
    from \p d1 to \p d2 and from \p d2 to \p d1.

    \param d1
    A pointset domain element;

    \param d2
    A pointset domain element;

    @satisfies PPL-SPEC-001439
  */
  void product_reduce(D1& d1, D2& d2);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-001439
  */
  ~Constraints_Reduction();
};

/*! \brief
  This class provides the reduction method for the Congruences_Product
  domain.

  \ingroup PPL_CXX_interface
  The reduction classes are used to instantiate the Partially_Reduced_Product
  domain.

  This class uses the minimized congruences defining each of the components.
  For each of the congruences, it checks if the other component
  intersects none, one or more than one hyperplane defined by the congruence
  and adds equalities or emptiness as appropriate; in more detail:
  Letting the components be d1 and d2, then, for each congruence cg
  representing d1:
  - if more than one hyperplane defined by cg intersects
    d2, then d1 and d2 are unchanged;
  - if exactly one hyperplane intersects d2, then d1 and d2 are
    refined with the corresponding equality ;
  - otherwise, d1 and d2 are set to empty.
  Unless d1 and d2 are already empty, the process is repeated where the
  roles of d1 and d2 are reversed.
  If d1 or d2 is empty, then the emptiness is propagated.

  @satisfies PPL-SPEC-001440
*/
template <typename D1, typename D2>
class Parma_Polyhedra_Library::Congruences_Reduction {
public:
  /*! \brief
    Default constructor.

    @satisfies PPL-SPEC-001440
  */
  Congruences_Reduction();

  /*! \brief
    The congruences reduction operator for detect emptiness or any equalities
    implied by each of the congruences defining one of the components
    and the bounds of the other component. It is assumed that the
    components are already constraints reduced.

    The minimized congruence system defining the domain element \p d1
    is used to check if \p d2 intersects none, one or more than one
    of the hyperplanes defined by the congruences: if it intersects none,
    then product is set empty; if it intersects one, then the equality
    defining this hyperplane is added to both components; otherwise,
    the product is unchanged.
    In each case, the donor domain must provide a congruence system
    in minimal form.

    \param d1
    A pointset domain element;

    \param d2
    A pointset domain element;

    @satisfies PPL-SPEC-001440
  */
  void product_reduce(D1& d1, D2& d2);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-001440
  */
  ~Congruences_Reduction();
};

/*! \brief
  This class provides the reduction method for the Shape_Preserving_Product
  domain.

  \ingroup PPL_CXX_interface
  The reduction classes are used to instantiate the Partially_Reduced_Product
  domain.

  This reduction method includes the congruences reduction.
  This class uses the minimized constraints defining each of the components.
  For each of the constraints, it checks the frequency and value for the same
  linear expression in the other component. If the constraint does not satisfy
  the implied congruence, the inhomogeneous term is adjusted so that it does.
  Note that, unless the congruences reduction adds equalities, the
  shapes of the domains are unaltered.

  @satisfies PPL-SPEC-001441
*/
template <typename D1, typename D2>
class Parma_Polyhedra_Library::Shape_Preserving_Reduction {
public:
  /*! \brief
    Default constructor.

    @satisfies PPL-SPEC-001441
  */
  Shape_Preserving_Reduction();

  /*! \brief Tightens component bounds with congruences and frequency values.

    First apply congruence reduction. For each non-equality constraint of
    one component, query the other's value frequency for that expression.
    When supported, adjust the bound to the admitted value lattice without
    changing its inequality direction. Repeat with the components exchanged,
    then share resulting equalities by constraint reduction. Unsupported
    frequencies may leave constraints unchanged; no fixed point is promised.

    Require valid same-dimensional components and admitted exact coefficient
    intermediates. Each donor refinement must preserve the intersection.

    \param d1
    First pointset component, refined in place.

    \param d2
    Second pointset component, refined in place.

    @satisfies PPL-SPEC-001441
  */
  void product_reduce(D1& d1, D2& d2);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-001441
  */
  ~Shape_Preserving_Reduction();
};

/*! \brief
  This class provides the reduction method for the Direct_Product domain.

  \ingroup PPL_CXX_interface
  The reduction classes are used to instantiate the Partially_Reduced_Product
  domain template parameter \p R. This class does no reduction at all.

  @satisfies PPL-SPEC-001438
*/
template <typename D1, typename D2>
class Parma_Polyhedra_Library::No_Reduction {
public:
  /*! \brief
    Default constructor.

    @satisfies PPL-SPEC-001438
  */
  No_Reduction();

  /*! \brief
    The null reduction operator.

    The parameters \p d1 and \p d2 are ignored.

    @satisfies PPL-SPEC-001438

    \param d1
    The first component domain.
    \param d2
    The second component domain.
  */
  void product_reduce(D1& d1, D2& d2);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-001438
  */
  ~No_Reduction();
};

/*! \brief
  The partially reduced product of two abstractions.

  \ingroup PPL_CXX_interface

  \warning
  At present, the supported instantiations for the
  two domain templates \p D1 and \p D2 are the simple pointset domains:
  <CODE>C_Polyhedron</CODE>,
  <CODE>NNC_Polyhedron</CODE>,
  <CODE>Grid</CODE>,
  <CODE>Octagonal_Shape\<T\></CODE>,
  <CODE>BD_Shape\<T\></CODE>,
  <CODE>Box\<T\></CODE>.

  An object of the class <CODE>Partially_Reduced_Product\<D1, D2, R\></CODE>
  represents the (partially reduced) product of two pointset domains \p D1
  and \p D2 where the form of any reduction is defined by the
  reduction class \p R.

  Suppose \f$D_1\f$ and \f$D_2\f$ are two abstract domains
  with concretization functions:
  \f$\fund{\gamma_1}{D_1}{\Rset^n}\f$ and
  \f$\fund{\gamma_2}{D_2}{\Rset^n}\f$, respectively.

  The partially reduced product \f$D = D_1 \times D_2\f$,
  for any reduction class \p R, has a concretization
  \f$\fund{\gamma}{D}{\Rset^n}\f$
  where, if \f$d = (d_1, d_2) \in D\f$
  \f[
    \gamma(d) = \gamma_1(d_1) \inters \gamma_2(d_2).
  \f]

  Most operations apply the corresponding operations to the components,
  after applying the reduction method defined by \p R. Operations such as
  difference_assign() combine component results as described below.
  In particular, if \p R is the <CODE>No_Reduction\<D1, D2\></CODE> class,
  then the class <CODE>Partially_Reduced_Product\<D1, D2, R\></CODE> domain
  is the direct product as defined in \ref CC79 "[CC79]".

  How the results on the components are interpreted and
  combined depend on the specific test.
  For example, the test for emptiness will first make sure
  the product is reduced (using the reduction method provided by \p R
  if it is not already known to be reduced) and then test if either component
  is empty; thus, if \p R defines no reduction between its components and
  \f$d = (G, P) \in (\Gset \times \Pset)\f$
  is a direct product in one dimension where \f$G\f$ denotes the set of
  numbers that are integral multiples of 3 while \f$P\f$ denotes the
  set of numbers between 1 and 2, then an operation that tests for
  emptiness should return false.
  However, the test for the universe returns true if and only if the
  test <CODE>is_universe()</CODE> on both components returns true.

  \par
  In all the examples it is assumed that the template \c R is the
  <CODE>No_Reduction\<D1, D2\></CODE> class and that variables
  \c x and \c y are defined (where they are used) as follows:
  \code
  Variable x(0);
  Variable y(1);
  \endcode

  \par Example 1
  The following code builds a direct product of a Grid and NNC Polyhedron,
  corresponding to the positive even integer
  pairs in \f$\Rset^2\f$, given as a system of congruences:
  \code
  Congruence_System cgs;
  cgs.insert((x %= 0) / 2);
  cgs.insert((y %= 0) / 2);
  Partially_Reduced_Product<Grid, NNC_Polyhedron, No_Reduction<D1, D2> >
    dp(cgs);
  dp.add_constraint(x >= 0);
  dp.add_constraint(y >= 0);
  \endcode

  \par Example 2
  The following code builds the same product
  in \f$\Rset^2\f$:
  \code
  Partially_Reduced_Product<Grid, NNC_Polyhedron, No_Reduction<D1, D2> > dp(2);
  dp.add_constraint(x >= 0);
  dp.add_constraint(y >= 0);
  dp.add_congruence((x %= 0) / 2);
  dp.add_congruence((y %= 0) / 2);
  \endcode

  \par Example 3
  The following code will write "dp is empty":
  \code
  Partially_Reduced_Product<Grid, NNC_Polyhedron, No_Reduction<D1, D2> > dp(1);
  dp.add_congruence((x %= 0) / 2);
  dp.add_congruence((x %= 1) / 2);
  if (dp.is_empty())
    cout << "dp is empty." << endl;
  else
    cout << "dp is not empty." << endl;
  \endcode

  \par Example 4
  The following code will write "dp is not empty":
  \code
  Partially_Reduced_Product<Grid, NNC_Polyhedron, No_Reduction<D1, D2> > dp(1);
  dp.add_congruence((x %= 0) / 2);
  dp.add_constraint(x >= 1);
  dp.add_constraint(x <= 1);
  if (dp.is_empty())
    cout << "dp is empty." << endl;
  else
    cout << "dp is not empty." << endl;
  \endcode

  @satisfies PPL-SPEC-001379
  @satisfies PPL-SPEC-001433
*/

template <typename D1, typename D2, typename R>
class Parma_Polyhedra_Library::Partially_Reduced_Product {
public:
  /*! \brief
    Returns the maximum space dimension this product
    can handle.

    @satisfies PPL-SPEC-001434

    \return
    The maximum space dimension this product can handle.
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Builds an object having the specified properties.

    \param num_dimensions
    The number of dimensions of the vector space enclosing the pair;

    \param kind
    Specifies whether a universe or an empty pair has to be built.

    \exception std::length_error
    Thrown if \p num_dimensions exceeds the maximum allowed space
    dimension.

    @satisfies PPL-SPEC-001434
  */
  explicit Partially_Reduced_Product(dimension_type num_dimensions = 0,
                                     Degenerate_Element kind = UNIVERSE);

  /*! \brief
    Builds a pair, copying a system of congruences.

    The pair inherits the space dimension of the congruence system.

    \param cgs
    The system of congruences to be approximated by the pair.

    \exception std::length_error
    Thrown if \p num_dimensions exceeds the maximum allowed space
    dimension.

    @satisfies PPL-SPEC-001436
  */
  explicit Partially_Reduced_Product(const Congruence_System& cgs);

  /*! \brief
    Builds a pair, recycling a system of congruences.

    The pair inherits the space dimension of the congruence system.

    \param cgs
    The system of congruences to be approximates by the pair.
    Its data-structures may be recycled to build the pair.

    \exception std::length_error
    Thrown if \p num_dimensions exceeds the maximum allowed space
    dimension.

    @satisfies PPL-SPEC-001436
  */
  explicit Partially_Reduced_Product(Congruence_System& cgs);

  /*! \brief
    Builds a pair, copying a system of constraints.

    The pair inherits the space dimension of the constraint system.

    \param cs
    The system of constraints to be approximated by the pair.

    \exception std::length_error
    Thrown if \p num_dimensions exceeds the maximum allowed space
    dimension.

    @satisfies PPL-SPEC-001436
  */
  explicit Partially_Reduced_Product(const Constraint_System& cs);

  /*! \brief
    Builds a pair, recycling a system of constraints.

    The pair inherits the space dimension of the constraint system.

    \param cs
    The system of constraints to be approximated by the pair.

    \exception std::length_error
    Thrown if the space dimension of \p cs exceeds the maximum allowed
    space dimension.

    @satisfies PPL-SPEC-001436
  */
  explicit Partially_Reduced_Product(Constraint_System& cs);

  /*! \brief
    Builds a product, from a C polyhedron.

    Builds a product containing \p ph using algorithms whose
    complexity does not exceed the one specified by \p complexity.
    If \p complexity is \p ANY_COMPLEXITY, then the built product is the
    smallest one containing \p ph.
    The product inherits the space dimension of the polyhedron.

    \param ph
    The polyhedron to be approximated by the product.

    \param complexity
    The complexity that will not be exceeded.

    \exception std::length_error
    Thrown if the space dimension of \p ph exceeds the maximum allowed
    space dimension.

    @satisfies PPL-SPEC-001437
  */
  explicit
  Partially_Reduced_Product(const C_Polyhedron& ph,
                            Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a product, from an NNC polyhedron.

    Builds a product containing \p ph using algorithms whose
    complexity does not exceed the one specified by \p complexity.
    If \p complexity is \p ANY_COMPLEXITY, then the built product is the
    smallest one containing \p ph.
    The product inherits the space dimension of the polyhedron.

    \param ph
    The polyhedron to be approximated by the product.

    \param complexity
    The complexity that will not be exceeded.

    \exception std::length_error
    Thrown if the space dimension of \p ph exceeds the maximum allowed
    space dimension.

    @satisfies PPL-SPEC-001437
  */
  explicit
  Partially_Reduced_Product(const NNC_Polyhedron& ph,
                            Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a product, from a grid.

    Builds a product containing \p gr.
    The product inherits the space dimension of the grid.

    \param gr
    The grid to be approximated by the product.

    \param complexity
    The complexity is ignored.

    \exception std::length_error
    Thrown if the space dimension of \p gr exceeds the maximum allowed
    space dimension.

    @satisfies PPL-SPEC-001437
  */
  explicit
  Partially_Reduced_Product(const Grid& gr,
                            Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a product out of a box.

    Builds a product containing \p box.
    The product inherits the space dimension of the box.

    \param box
    The box representing the pair to be built.

    \param complexity
    The complexity is ignored.

    \exception std::length_error
    Thrown if the space dimension of \p box exceeds the maximum
    allowed space dimension.

    @satisfies PPL-SPEC-001437
  */
  template <typename Interval>
  Partially_Reduced_Product(const Box<Interval>& box,
                            Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a product out of a BD shape.

    Builds a product containing \p bd.
    The product inherits the space dimension of the BD shape.

    \param bd
    The BD shape representing the product to be built.

    \param complexity
    The complexity is ignored.

    \exception std::length_error
    Thrown if the space dimension of \p bd exceeds the maximum
    allowed space dimension.

    @satisfies PPL-SPEC-001437
  */
  template <typename U>
  Partially_Reduced_Product(const BD_Shape<U>& bd,
                            Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a product out of an octagonal shape.

    Builds a product containing \p os.
    The product inherits the space dimension of the octagonal shape.

    \param os
    The octagonal shape representing the product to be built.

    \param complexity
    The complexity is ignored.

    \exception std::length_error
    Thrown if the space dimension of \p os exceeds the maximum
    allowed space dimension.

    @satisfies PPL-SPEC-001437
  */
  template <typename U>
  Partially_Reduced_Product(const Octagonal_Shape<U>& os,
                            Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Ordinary copy constructor.

    @satisfies PPL-SPEC-001435

    \param y
    The source value used to initialize this object.
    \param complexity
    The requested complexity bound for the conversion.
  */
  Partially_Reduced_Product(const Partially_Reduced_Product& y,
                            Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a conservative, upward approximation of \p y.

    The complexity argument is ignored.

    @satisfies PPL-SPEC-001437

    \param y
    The source value used to initialize this object.
    \param complexity
    The requested complexity bound for the conversion.
  */
  template <typename E1, typename E2, typename S>
  explicit
  Partially_Reduced_Product(const Partially_Reduced_Product<E1, E2, S>& y,
                            Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    The assignment operator.  (\p *this and \p y can be
    dimension-incompatible.)

    @satisfies PPL-SPEC-001435

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  Partially_Reduced_Product& operator=(const Partially_Reduced_Product& y);

  //! \name Member Functions that Do Not Modify the Partially_Reduced_Product
  //@{

  /*! \brief
    Returns the dimension of the vector space enclosing \p *this.

    @satisfies PPL-SPEC-001434

    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Returns the minimum \ref Affine_Independence_and_Affine_Dimension
    "affine dimension"
    (see also \ref Grid_Affine_Dimension "grid affine dimension")
    of the components of \p *this.

    @satisfies PPL-SPEC-001434

    \return
    The minimum \ref Affine_Independence_and_Affine_Dimension "affine
    dimension" (see also \ref Grid_Affine_Dimension "grid affine dimension")
    of the components of \p *this.
  */
  dimension_type affine_dimension() const;

  /*! \brief
    Applies deferred reduction and borrows the first component.

    The component belongs to this product. Do not retain a coefficient or
    representation view across another operation that can reduce, mutate
    or replace it. Reduction preserves the represented intersection.

    @satisfies PPL-SPEC-001442

    \return
    A borrowed reference to the first component after deferred reduction.
  */
  const D1& domain1() const;

  /*! \brief
    Applies deferred reduction and borrows the second component.

    The component belongs to this product. Do not retain a coefficient or
    representation view across another operation that can reduce, mutate
    or replace it. Reduction preserves the represented intersection.

    @satisfies PPL-SPEC-001442

    \return
    A borrowed reference to the second component after deferred reduction.
  */
  const D2& domain2() const;

  /*! \brief
    Returns a system of constraints which approximates \p *this.

    Combine both reduced components' implied constraints. Their conjunction
    may omit modular or other information and need not define the exact
    product intersection.

    @satisfies PPL-SPEC-001443

    \return
    A system of constraints which approximates \p *this.
  */
  Constraint_System constraints() const;

  /*! \brief
    Returns a system of constraints which approximates \p *this, in
    reduced form.

    Minimize the combined implied constraints using an auxiliary closed or
    NNC polyhedron according to strictness. Minimality concerns that
    exported polyhedron, not every fact expressible by the product.

    @satisfies PPL-SPEC-001443

    \return
    A system of constraints which approximates \p *this, in reduced form.
  */
  Constraint_System minimized_constraints() const;

  /*! \brief
    Returns a system of congruences which approximates \p *this.

    Combine both reduced components' implied congruences. The system is an
    enclosure of the product and need not capture its inequality
    restrictions.

    @satisfies PPL-SPEC-001443

    \return
    A system of congruences which approximates \p *this.
  */
  Congruence_System congruences() const;

  /*! \brief
    Returns a system of congruences which approximates \p *this, in
    reduced form.

    Minimize the combined implied congruences in an auxiliary Grid. This
    normalizes the exported grid enclosure rather than proving the product
    itself is a grid.

    @satisfies PPL-SPEC-001443

    \return
    A system of congruences which approximates \p *this, in reduced form.
  */
  Congruence_System minimized_congruences() const;

  /*! \brief
    Returns the relations holding between \p *this and \p c.

    \exception std::invalid_argument
      Thrown if \p *this and congruence \p cg are dimension-incompatible.

      Returns the Poly_Con_Relation \p r for \p *this:
      suppose the first component returns \p r1 and the second \p r2,
      then \p r implies <CODE>is_included()</CODE>
      if and only if one or both of \p r1 and \p r2 imply
      <CODE>is_included()</CODE>;
      \p r implies <CODE>saturates()</CODE>
      if and only if one or both of \p r1 and \p r2 imply
      <CODE>saturates()</CODE>;
      \p r implies <CODE>is_disjoint()</CODE>
      if and only if one or both of \p r1 and \p r2 imply
      <CODE>is_disjoint()</CODE>;
      and \p r implies <CODE>nothing()</CODE>
      if and only if both \p r1 and \p r2 imply
      <CODE>strictly_intersects()</CODE>.

    @satisfies PPL-SPEC-001445

    \param c
    The constraint operand.
    \return
    The relations holding between \p *this and \p c.
  */
  Poly_Con_Relation relation_with(const Constraint& c) const;

  /*! \brief
    Returns the relations holding between \p *this and \p cg.

    \exception std::invalid_argument
      Thrown if \p *this and congruence \p cg are dimension-incompatible.

    @satisfies PPL-SPEC-001445

    \param cg
    The congruence operand.
    \return
    The relations holding between \p *this and \p cg.
  */
  Poly_Con_Relation relation_with(const Congruence& cg) const;

  /*! \brief
    Returns the relations holding between \p *this and \p g.

    \exception std::invalid_argument
      Thrown if \p *this and generator \p g are dimension-incompatible.

      Returns the Poly_Gen_Relation \p r for \p *this:
      suppose the first component returns \p r1 and the second \p r2,
      then \p r = <CODE>subsumes()</CODE>
      if and only if \p r1 = \p r2 = <CODE>subsumes()</CODE>;
      and \p r = <CODE>nothing()</CODE>
      if and only if one or both of \p r1 and \p r2 = <CODE>nothing()</CODE>;

    @satisfies PPL-SPEC-001445

    \param g
    The generator operand.
    \return
    The relations holding between \p *this and \p g.
  */
  Poly_Gen_Relation relation_with(const Generator& g) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if either of the components
    of \p *this are empty.
  */
  /*!
    Reduction and these tests have the stated component scope. A false
    emptiness, boundedness or discreteness result does not refute the
    corresponding property of the components' intersection.

    @satisfies PPL-SPEC-001444

    \return
    True if and only if either of the components of *this are empty.
  */
  bool is_empty() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if both of the components
    of \p *this are the universe.

    @satisfies PPL-SPEC-001444

    \return
    <CODE>true</CODE> if and only if both of the components of \p *this are
    the universe.
  */
  bool is_universe() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if both of the components
    of \p *this are topologically closed subsets of the vector space.

    @satisfies PPL-SPEC-001444

    \return
    <CODE>true</CODE> if and only if both of the components of \p *this are
    topologically closed subsets of the vector space.
  */
  bool is_topologically_closed() const;

  /*! \brief
    Tests whether either corresponding component pair is disjoint.

    Reduce both products before testing. A false result need not imply
    that the represented intersections overlap.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001444

    \param y
    The other input value.
    \return
    \c true if either corresponding component pair is disjoint; \c false
    otherwise.
  */
  bool is_disjoint_from(const Partially_Reduced_Product& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if a component of \p *this
    is discrete.

    @satisfies PPL-SPEC-001444

    \return
    <CODE>true</CODE> if and only if a component of \p *this is discrete.
  */
  bool is_discrete() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if a component of \p *this
    is bounded.

    @satisfies PPL-SPEC-001444

    \return
    <CODE>true</CODE> if and only if a component of \p *this is bounded.
  */
  bool is_bounded() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p var is constrained in
    \p *this.

    \exception std::invalid_argument
    Thrown if \p var is not a space dimension of \p *this.

    @satisfies PPL-SPEC-001444

    \param var
    The variable whose coefficient or dimension is selected.
    \return
    <CODE>true</CODE> if and only if \p var is constrained in \p *this.
  */
  bool constrains(Variable var) const;

  /*! \brief
    Tests whether either reduced component bounds \p expr from above.

    A false result need not refute boundedness of the represented
    intersection. The opposite directional bound is a separate query.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    @satisfies PPL-SPEC-001444

    \param expr
    The linear expression operand.
    \return
    \c true if either reduced component bounds \p expr from above; \c false
    otherwise.
  */
  bool bounds_from_above(const Linear_Expression& expr) const;

  /*! \brief
    Tests whether either reduced component bounds \p expr from below.

    A false result need not refute boundedness of the represented
    intersection. The opposite directional bound is a separate query.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    @satisfies PPL-SPEC-001444

    \param expr
    The linear expression operand.
    \return
    \c true if either reduced component bounds \p expr from below; \c false
    otherwise.
  */
  bool bounds_from_below(const Linear_Expression& expr) const;

  /*! \brief
    Computes an upper bound for \p expr from the reduced components.

    Returns <CODE>false</CODE> if either component is empty or neither
    component bounds \p expr from above. Otherwise, returns
    <CODE>true</CODE> and the smaller of their available supremum values.

    Success does not establish that the components' intersection is nonempty,
    and the bound need not be its supremum.
    For example, the constraints product of the interval \f$[0,3]\f$ and
    the even integers gives the bound 3, although their intersection is
    \f$\{0,2\}\f$.

    \param expr
    The linear expression to be maximized subject to \p *this;

    \param sup_n
    The numerator of the computed upper bound;

    \param sup_d
    The denominator of the computed upper bound;

    \param maximum
    Whether the bound is attained in the component supplying it.
    If both components give the same bound, the flag is set to
    <CODE>false</CODE> if either component does not attain it.
    A <CODE>true</CODE> value does not imply attainment in the intersection.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If <CODE>false</CODE> is returned, \p sup_n, \p sup_d and
    \p maximum are left untouched.

    @satisfies PPL-SPEC-001446

    \return
    <CODE>false</CODE> if either component is empty or neither component
    bounds \p expr from above. Otherwise, returns <CODE>true</CODE> and the
    smaller of their available supremum values.
  */
  bool maximize(const Linear_Expression& expr,
                Coefficient& sup_n, Coefficient& sup_d, bool& maximum) const;

  /*! \brief
    Computes an upper bound for \p expr and a witness from the reduced
    components.

    Returns <CODE>false</CODE> if either component is empty or neither
    component bounds \p expr from above. Otherwise, returns
    <CODE>true</CODE> and the smaller of their available supremum values.
    Success does not establish that the components' intersection is
    nonempty, and the bound need not be its supremum.

    \param expr
    The linear expression to be maximized subject to \p *this;

    \param sup_n
    The numerator of the computed upper bound;

    \param sup_d
    The denominator of the computed upper bound;

    \param maximum
    Whether the bound is attained in the component supplying it.
    If both components give the same bound, a component that does not
    attain it is preferred.  A <CODE>true</CODE> value does not imply
    attainment in the intersection.

    \param g
    When maximization succeeds, will be assigned a point or closure
    point attaining the bound in the component supplying it or its
    closure.  It need not satisfy the other component.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If <CODE>false</CODE> is returned, \p sup_n, \p sup_d,
    \p maximum and \p g are left untouched.

    @satisfies PPL-SPEC-001446

    \return
    <CODE>false</CODE> if either component is empty or neither component
    bounds \p expr from above. Otherwise, returns <CODE>true</CODE> and the
    smaller of their available supremum values. Success does not establish
    that the components' intersection is nonempty, and the bound need not be
    its supremum.
  */
  bool maximize(const Linear_Expression& expr,
                Coefficient& sup_n, Coefficient& sup_d, bool& maximum,
                Generator& g) const;

  /*! \brief
    Computes a lower bound for \p expr from the reduced components.

    Returns <CODE>false</CODE> if either component is empty or neither
    component bounds \p expr from below. Otherwise, returns
    <CODE>true</CODE> and the larger of their available infimum values.
    Success does not establish that the components' intersection is
    nonempty, and the bound need not be its infimum.

    \param expr
    The linear expression to be minimized subject to \p *this;

    \param inf_n
    The numerator of the computed lower bound;

    \param inf_d
    The denominator of the computed lower bound;

    \param minimum
    Whether the bound is attained in the component supplying it.
    If both components give the same bound, the flag is set to
    <CODE>false</CODE> if either component does not attain it.
    A <CODE>true</CODE> value does not imply attainment in the intersection.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If <CODE>false</CODE> is returned, \p inf_n, \p inf_d
    and \p minimum are left untouched.

    @satisfies PPL-SPEC-001446

    \return
    <CODE>false</CODE> if either component is empty or neither component
    bounds \p expr from below. Otherwise, returns <CODE>true</CODE> and the
    larger of their available infimum values. Success does not establish
    that the components' intersection is nonempty, and the bound need not be
    its infimum.
  */
  bool minimize(const Linear_Expression& expr,
                Coefficient& inf_n, Coefficient& inf_d, bool& minimum) const;

  /*! \brief
    Computes a lower bound for \p expr and a witness from the reduced
    components.

    Returns <CODE>false</CODE> if either component is empty or neither
    component bounds \p expr from below. Otherwise, returns
    <CODE>true</CODE> and the larger of their available infimum values.
    Success does not establish that the components' intersection is
    nonempty, and the bound need not be its infimum.

    \param expr
    The linear expression to be minimized subject to \p *this;

    \param inf_n
    The numerator of the computed lower bound;

    \param inf_d
    The denominator of the computed lower bound;

    \param minimum
    Whether the bound is attained in the component supplying it.
    If both components give the same bound, a component that does not
    attain it is preferred.  A <CODE>true</CODE> value does not imply
    attainment in the intersection.

    \param g
    When minimization succeeds, will be assigned a point or closure
    point attaining the bound in the component supplying it or its
    closure.  It need not satisfy the other component.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If <CODE>false</CODE> is returned, \p inf_n, \p inf_d,
    \p minimum and \p g are left untouched.

    @satisfies PPL-SPEC-001446

    \return
    <CODE>false</CODE> if either component is empty or neither component
    bounds \p expr from below. Otherwise, returns <CODE>true</CODE> and the
    larger of their available infimum values. Success does not establish
    that the components' intersection is nonempty, and the bound need not be
    its infimum.
  */
  bool minimize(const Linear_Expression& expr,
                Coefficient& inf_n, Coefficient& inf_d, bool& minimum,
                Generator& g) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if each component of \p *this
    contains the corresponding component of \p y.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001447

    \param y
    The other input value.
    \return
    \c true if each reduced component of \p *this contains the
    corresponding reduced component of \p y; \c false otherwise.
    Under a sharing reduction the result can be \c false even when the
    set represented by \p y is included in the one represented by
    \p *this (see widening_assign()).
  */
  bool contains(const Partially_Reduced_Product& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if each component of \p *this
    contains the corresponding component of \p y and at least one of these
    containments is strict.  This is strictness in the componentwise product
    order; it need not coincide with strict containment of the intersections
    represented by the two products.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001447

    \param y
    The other input value.
    \return
    \c true if this represented set properly includes the other operand; \c
    false otherwise.
  */
  bool strictly_contains(const Partially_Reduced_Product& y) const;

  /*! \brief
    Checks component dimensions and component invariants.

    Returns <CODE>true</CODE> if the component dimensions match and both
    components satisfy their own invariants.

    This check does not certify that the reduction policy has been applied
    to the current pair. Reapplying that policy can legitimately refine the
    components further, so it is not used as a fixed-point test.

    @satisfies PPL-SPEC-001465

    \return
    <CODE>true</CODE> if the component dimensions match and both components
    satisfy their own invariants.
  */
  bool OK() const;

  //@} // Member Functions that Do Not Modify the Partially_Reduced_Product

  //! \name Space Dimension Preserving Member Functions that May Modify the Partially_Reduced_Product
  //@{

  /*! \brief
    Adds constraint \p c to \p *this.

    \exception std::invalid_argument
    Thrown if \p *this and \p c are dimension-incompatible.

    @satisfies PPL-SPEC-001448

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

    @satisfies PPL-SPEC-001448
  */
  void refine_with_constraint(const Constraint& c);

  /*! \brief
    Adds a copy of congruence \p cg to \p *this.

    \exception std::invalid_argument
    Thrown if \p *this and congruence \p cg are
    dimension-incompatible.

    @satisfies PPL-SPEC-001448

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

    @satisfies PPL-SPEC-001448
  */
  void refine_with_congruence(const Congruence& cg);

  /*! \brief
    Adds a copy of the congruences in \p cgs to \p *this.

    \param cgs
    The congruence system to be added.

    \exception std::invalid_argument
    Thrown if \p *this and \p cgs are dimension-incompatible.

    @satisfies PPL-SPEC-001448
  */
  void add_congruences(const Congruence_System& cgs);

  /*! \brief
    Use the congruences in \p cgs to refine \p *this.

    \param  cgs
    The congruences to be used for refinement.

    \exception std::invalid_argument
    Thrown if \p *this and \p cgs are dimension-incompatible.

    @satisfies PPL-SPEC-001448
  */
  void refine_with_congruences(const Congruence_System& cgs);

  /*! \brief
    Adds the congruences in \p cgs to *this.

    \param cgs
    The congruence system to be added that may be recycled.

    \exception std::invalid_argument
    Thrown if \p *this and \p cs are dimension-incompatible.

    \warning
    The only assumption that can be made about \p cgs upon successful
    or exceptional return is that it can be safely destroyed.

    @satisfies PPL-SPEC-001448
  */
  void add_recycled_congruences(Congruence_System& cgs);

  /*! \brief
    Adds a copy of the constraint system in \p cs to \p *this.

    \param cs
    The constraint system to be added.

    \exception std::invalid_argument
    Thrown if \p *this and \p cs are dimension-incompatible.

    @satisfies PPL-SPEC-001448
  */
  void add_constraints(const Constraint_System& cs);

  /*! \brief
    Use the constraints in \p cs to refine \p *this.

    \param  cs
     The constraints to be used for refinement.

     \exception std::invalid_argument
     Thrown if \p *this and \p cs are dimension-incompatible.

    @satisfies PPL-SPEC-001448
  */
  void refine_with_constraints(const Constraint_System& cs);

  /*! \brief
    Adds the constraint system in \p cs to \p *this.

    \param cs
    The constraint system to be added that may be recycled.

    \exception std::invalid_argument
    Thrown if \p *this and \p cs are dimension-incompatible.

    \warning
    The only assumption that can be made about \p cs upon successful
    or exceptional return is that it can be safely destroyed.

    @satisfies PPL-SPEC-001448
  */
  void add_recycled_constraints(Constraint_System& cs);

  /*! \brief
    Computes the \ref Cylindrification "cylindrification" of \p *this with
    respect to space dimension \p var, assigning the result to \p *this.

    \param var
    The space dimension that will be unconstrained.

    \exception std::invalid_argument
    Thrown if \p var is not a space dimension of \p *this.

    @satisfies PPL-SPEC-001459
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

    @satisfies PPL-SPEC-001459
  */
  void unconstrain(const Variables_Set& vars);

  /*! \brief
    Assigns to \p *this the componentwise intersection of \p *this and \p y.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001449

    \param y
    The other input value.
  */
  void intersection_assign(const Partially_Reduced_Product& y);

  /*! \brief
    Assigns to \p *this an upper bound of \p *this and \p y
    computed on the corresponding components.

    Both operands are reduced before joining their components.
    The result is marked for lazy reduction.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001450

    \param y
    The other input value.
  */
  void upper_bound_assign(const Partially_Reduced_Product& y);

  /*! \brief
    Assigns to \p *this an upper bound of \p *this and \p y
    computed on the corresponding components.
    If it is exact on each of the components of \p *this, <CODE>true</CODE>
    is returned, otherwise <CODE>false</CODE> is returned.

    Both operands are reduced before joining their components.
    If <CODE>false</CODE> is returned, the represented set is unchanged.
    A component join can invalidate the reduction state, so subsequent
    operations requiring reduction apply the configured reduction policy.
    Exactness of both component joins does not in general establish that
    their intersection is the union of the two input products.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001450

    \param y
    The other input value.
    \return
    Assigns to \p *this an upper bound of \p *this and \p y computed on the
    corresponding components. If it is exact on each of the components of \p
    *this, <CODE>true</CODE> is returned, otherwise <CODE>false</CODE> is
    returned.
  */
  [[nodiscard("check whether the requested update succeeded")]]
  bool upper_bound_assign_if_exact(const Partially_Reduced_Product& y);

  /*! \brief
    Assigns to \p *this an upper approximation of the set-theoretic
    difference of \p *this and \p y.

    Both operands are reduced first. The method forms two alternatives,
    subtracting the first or the second component of \p y, and takes an
    upper bound of the two resulting products. A known-empty alternative
    does not contribute to the join. Component differences and the final
    join may lose precision; exact set difference is not promised.
    Subtraction from itself is supported and yields an empty product.
    Mutated alternatives and joined results are marked for lazy reduction;
    emptiness checks can apply the configured reduction policy first.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001451

    \param y
    The other input value.
  */
  void difference_assign(const Partially_Reduced_Product& y);

  /*! \brief
    Assigns to \p *this the \ref Single_Update_Affine_Functions
    "affine image" of \p
    *this under the function mapping variable \p var to the affine
    expression specified by \p expr and \p denominator.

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

    @satisfies PPL-SPEC-001452
  */
  void affine_image(Variable var,
                    const Linear_Expression& expr,
                    Coefficient_traits::const_reference denominator
                    = Coefficient_one());

  /*! \brief
    Assigns to \p *this the \ref  Single_Update_Affine_Functions
    "affine preimage" of
    \p *this under the function mapping variable \p var to the affine
    expression specified by \p expr and \p denominator.

    \param var
    The variable to which the affine expression is substituted;

    \param expr
    The numerator of the affine expression;

    \param denominator
    The denominator of the affine expression (optional argument with
    default value 1).

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this are
    dimension-incompatible or if \p var is not a space dimension of \p *this.

    @satisfies PPL-SPEC-001453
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
    by \p relsym
    (see also \ref Grid_Generalized_Image "generalized affine relation".)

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

    @satisfies PPL-SPEC-001454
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
   (see also \ref Grid_Generalized_Image "generalized affine relation".)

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

    @satisfies PPL-SPEC-001455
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
   (see also \ref Grid_Generalized_Image "generalized affine relation".)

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

    @satisfies PPL-SPEC-001458
  */
  void generalized_affine_image(const Linear_Expression& lhs,
                                Relation_Symbol relsym,
                                const Linear_Expression& rhs);

  /*! \brief
    Assigns to \p *this the preimage of \p *this with respect to the
    \ref Generalized_Affine_Relations "generalized affine relation"
    \f$\mathrm{lhs}' \relsym \mathrm{rhs}\f$, where
    \f$\mathord{\relsym}\f$ is the relation symbol encoded by \p relsym.
   (see also \ref Grid_Generalized_Image "generalized affine relation".)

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

    @satisfies PPL-SPEC-001458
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

    @satisfies PPL-SPEC-001456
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

    @satisfies PPL-SPEC-001457
  */
  void bounded_affine_preimage(Variable var,
                               const Linear_Expression& lb_expr,
                               const Linear_Expression& ub_expr,
                               Coefficient_traits::const_reference denominator
                               = Coefficient_one());

  /*! \brief
    Assigns to \p *this the result of computing the \ref Time_Elapse_Operator
    "time-elapse" between \p *this and \p y.
    (See also \ref Grid_Time_Elapse "time-elapse".)

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001461

    \param y
    The other input value.
  */
  void time_elapse_assign(const Partially_Reduced_Product& y);

  /*! \brief
    Assigns to \p *this its topological closure.

    @satisfies PPL-SPEC-001461
  */
  void topological_closure_assign();

  /*! \brief
    Applies the default widening of each component to \p *this and \p y.

    Both operands are reduced before their components are widened.
    The result is marked for lazy reduction: subsequent operations that
    require reduction apply the configured reduction policy to the result.

    For the direct and smash products, the component convergence guarantees
    are preserved. For reductions that share information between components,
    convergence of the component widenings does not guarantee convergence
    of this operation. Reduction between iterations can restore bounds that
    a component widening discarded, preventing stabilization. In such cases
    this operation is a componentwise extrapolation.

    To obtain convergence independently of a sharing reduction policy,
    maintain a separate direct-product widening history and use reduced
    copies for operations requiring information exchange. Do not apply a
    sharing reduction to the widening history itself.

    Reductions that share information between the components apply a
    single pass, so the reduced components of \p y can fail to be
    contained in those of \p *this even when \p *this was computed as an
    upper bound of \p y with upper_bound_assign(). In that case each
    component of \p *this that does not contain the corresponding
    component of \p y is first replaced by their upper bound.

    \param y
    A product whose represented set <EM>must</EM> be contained in the
    represented set of \p *this, for example because \p *this is an upper
    bound of \p y; the componentwise test <CODE>this->contains(y)</CODE>
    can be false for such operands under a sharing reduction;

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).
    Both component widenings use the same token budget.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    @satisfies PPL-SPEC-001463
  */
  void widening_assign(const Partially_Reduced_Product& y,
                       unsigned* tp = nullptr);

  /*! \brief Applies caller-selected widenings to the two reduced components.

    Each callable receives the writable component, the corresponding reduced
    component of \p y and the same token pointer \p tp. The first callable
    is invoked before the second; callables are forwarded without copying.
    Selected component widening preconditions apply, including compatible
    dimensions and containment. Unlike widening_assign(), this function
    does not join components first: after upper_bound_assign() under a
    sharing reduction, a reduced component of \p *this may not contain the
    corresponding reduced component of \p y, so a callable that requires
    containment should first replace its first argument by the upper bound
    of both arguments when the containment does not hold. If a component
    callable throws, earlier effects remain and the result is marked for
    lazy reduction.

    The convergence qualifications of widening_assign() also apply.

    @satisfies PPL-SPEC-001463

    \param y
    The other input value.
    \param widening1
    The widening callable for the first component.
    \param widening2
    The widening callable for the second component.
    \param tp
    The optional widening-token counter; a null pointer disables tokens.
  */
  template <typename Widening1, typename Widening2>
  void widening_assign_with(const Partially_Reduced_Product& y,
                            Widening1&& widening1, Widening2&& widening2,
                            unsigned* tp = nullptr);

  /*! \brief
    Possibly tightens \p *this by dropping some points with non-integer
    coordinates.

    \param complexity
    The maximal complexity of any algorithms used.

    \note
    Currently there is no optimality guarantee, not even if
    \p complexity is <CODE>ANY_COMPLEXITY</CODE>.

    @satisfies PPL-SPEC-001462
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

    @satisfies PPL-SPEC-001462
  */
  void drop_some_non_integer_points(const Variables_Set& vars,
                                    Complexity_Class complexity
                                    = ANY_COMPLEXITY);

  //@} // Space Dimension Preserving Member Functions that May Modify [...]

  //! \name Member Functions that May Modify the Dimension of the Vector Space
  //@{

  /*! \brief
    Adds \p m new space dimensions and embeds the components
    of \p *this in the new vector space.

    \param m
    The number of dimensions to add.

    \exception std::length_error
    Thrown if adding \p m new space dimensions would cause the vector
    space to exceed dimension <CODE>max_space_dimension()</CODE>.

    @satisfies PPL-SPEC-001459
  */
  void add_space_dimensions_and_embed(dimension_type m);

  /*! \brief
    Adds \p m new space dimensions and does not embed the components
    in the new vector space.

    \param m
    The number of space dimensions to add.

    \exception std::length_error
    Thrown if adding \p m new space dimensions would cause the
    vector space to exceed dimension <CODE>max_space_dimension()</CODE>.

    @satisfies PPL-SPEC-001459
  */
  void add_space_dimensions_and_project(dimension_type m);

  /*! \brief
    Assigns to the first (resp., second) component of \p *this
    the "concatenation" of the first (resp., second) components
    of \p *this and \p y, taken in this order.
    See also \ref Concatenating_Polyhedra.

    \exception std::length_error
    Thrown if the concatenation would cause the vector space
    to exceed dimension <CODE>max_space_dimension()</CODE>.

    @satisfies PPL-SPEC-001460

    \param y
    The other input value.
  */
  void concatenate_assign(const Partially_Reduced_Product& y);

  /*! \brief
    Removes all the specified dimensions from the vector space.

    \param vars
    The set of Variable objects corresponding to the space dimensions
    to be removed.

    \exception std::invalid_argument
    Thrown if \p *this is dimension-incompatible with one of the
    Variable objects contained in \p vars.

    @satisfies PPL-SPEC-001459
  */
  void remove_space_dimensions(const Variables_Set& vars);

  /*! \brief
    Removes the higher dimensions of the vector space so that the
    resulting space will have dimension \p new_dimension.

    \exception std::invalid_argument
    Thrown if \p new_dimensions is greater than the space dimension of
    \p *this.

    @satisfies PPL-SPEC-001459

    \param new_dimension
    The new dimension of the enclosing vector space.
  */
  void remove_higher_space_dimensions(dimension_type new_dimension);

  /*! \brief
    Remaps the dimensions of the vector space according to
    a \ref Mapping_the_Dimensions_of_the_Vector_Space "partial function".

    If \p pfunc maps only some of the dimensions of \p *this then the
    rest will be projected away.

    If the highest dimension mapped to by \p pfunc is higher than the
    highest dimension in \p *this then the number of dimensions in \p
    *this will be increased to the highest dimension mapped to by \p
    pfunc.

    \param pfunc
    The partial function specifying the destiny of each space
    dimension.

    The template class <CODE>Partial_Function</CODE> must provide the following
    methods.
    \code
      bool has_empty_codomain() const
    \endcode
    returns <CODE>true</CODE> if and only if the represented partial
    function has an empty codomain (i.e., it is always undefined).
    The <CODE>has_empty_codomain()</CODE> method will always be called
    before the methods below.  However, if
    <CODE>has_empty_codomain()</CODE> returns <CODE>true</CODE>, none
    of the functions below will be called.
    \code
      dimension_type max_in_codomain() const
    \endcode
    returns the maximum value that belongs to the codomain of the
    partial function.
    The <CODE>max_in_codomain()</CODE> method is called at most once.
    \code
      bool maps(dimension_type i, dimension_type& j) const
    \endcode
    Let \f$f\f$ be the represented function and \f$k\f$ be the value
    of \p i.  If \f$f\f$ is defined in \f$k\f$, then \f$f(k)\f$ is
    assigned to \p j and <CODE>true</CODE> is returned.  If \f$f\f$ is
    undefined in \f$k\f$, then <CODE>false</CODE> is returned.
    This method is called at most \f$n\f$ times, where \f$n\f$ is the
    dimension of the vector space enclosing \p *this.

    The result is undefined if \p pfunc does not encode a partial
    function with the properties described in
    \ref Mapping_the_Dimensions_of_the_Vector_Space
    "specification of the mapping operator".

    @satisfies PPL-SPEC-001459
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

    @satisfies PPL-SPEC-001459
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

    @satisfies PPL-SPEC-001459
  */
  void fold_space_dimensions(const Variables_Set& vars, Variable dest);

  //@} // Member Functions that May Modify the Dimension of the Vector Space

  /*!
    @satisfies PPL-SPEC-001447
  */
  friend bool operator==<>(const Partially_Reduced_Product<D1, D2, R>& x,
                           const Partially_Reduced_Product<D1, D2, R>& y);

  /*!
    @satisfies PPL-SPEC-001465
  */
  friend std::ostream&
  Parma_Polyhedra_Library::IO_Operators::
  operator<<<>(std::ostream& s, const Partially_Reduced_Product<D1, D2, R>& dp);

  //! \name Miscellaneous Member Functions
  //@{

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-001435
  */
  ~Partially_Reduced_Product();

  /*! \brief
    Swaps \p *this with product \p y.  (\p *this and \p y can be
    dimension-incompatible.)

    @satisfies PPL-SPEC-001435

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Partially_Reduced_Product& y);

  /*! @fn void ascii_dump() const
      \brief Writes the component record and reduction flag to std::cerr.
      @satisfies PPL-SPEC-001464
  */
  /*! @fn void ascii_dump(std::ostream&) const
      \brief Writes the component record and reduction flag to the stream.
      @satisfies PPL-SPEC-001464
  */
  /*! @fn void print() const
      \brief Writes the readable, labelled component pair to std::cerr.
      @satisfies PPL-SPEC-001464
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly.
    Returns <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.

    @satisfies PPL-SPEC-001464
    Require compatible component records and equal loaded dimensions. Ignore
    the record's claimed reduction state after complete loading: clear that
    flag so the selected policy will run before reduced component access.
    Parse rejection may leave changed flags or partial components, without
    an old/new complete-value guarantee or rollback. Replace or destroy such
    a target before ordinary queries.

    \param s
    The stream from which the representation is read.
    \return
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly. Returns
    <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-001465

    \return
    The total size in bytes of the memory occupied by \p *this.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-001465

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Returns a 32-bit hash code for \p *this.

    If \p x and \p y are such that <CODE>x == y</CODE>,
    then <CODE>x.hash_code() == y.hash_code()</CODE>.

    @satisfies PPL-SPEC-001465

    \return
    A 32-bit hash code for \p *this.
  */
  int32_t hash_code() const;

  //@} // Miscellaneous Member Functions

  /*! \brief
    Applies the selected reduction policy when reduction is unknown.

    A default-constructed policy exchanges information between the two
    components without changing their intersection or common dimension.
    The reduced flag records policy application; it does not certify a
    mathematical fixed point. Applying the policy can leave both
    components unchanged. This const operation can update representations.

    \return
    true if the policy was applied, false if already marked reduced.

    @satisfies PPL-SPEC-001442
  */
  bool reduce() const;

protected:
  //! The type of the first component.
  typedef D1 Domain1;

  //! The type of the second component.
  typedef D2 Domain2;

  //! The first component.
  D1 d1;

  //! The second component.
  D2 d2;

protected:
  //! Clears the reduced flag.
  /* @satisfies PPL-SPEC-001442 */
  void clear_reduced_flag() const;

  //! Sets the reduced flag.
  /* @satisfies PPL-SPEC-001442 */
  void set_reduced_flag() const;

  //! Return <CODE>true</CODE> if and only if the reduced flag is set.
  /*!
    \return
    <CODE>true</CODE> if and only if the reduced flag is set.
  */
  /* @satisfies PPL-SPEC-001442 */
  bool is_reduced() const;

  /*! \brief
    Flag to record whether the components are reduced with respect
    to each other and the reduction class.
  */
  bool reduced;

private:
  //! Throws std::length_error naming the product method and overflow reason.
  /* @satisfies PPL-SPEC-001434 */
  void throw_space_dimension_overflow(const char* method,
                                      const char* reason);
};

namespace Parma_Polyhedra_Library {

/*! \brief
  Provides named product types for two component domains.

  The nested types select the direct, smash, constraints, congruences and
  shape-preserving reduction policies. For example,
  <CODE>Domain_Product\<Domain1, Domain2\>::%Direct_Product</CODE>
  selects the product with no reduction.

  @satisfies PPL-SPEC-001433
*/
template <typename D1, typename D2>
class Domain_Product {
public:
  typedef Partially_Reduced_Product<D1, D2, No_Reduction<D1, D2> >
  Direct_Product;

  typedef Partially_Reduced_Product<D1, D2, Smash_Reduction<D1, D2> >
  Smash_Product;

  typedef Partially_Reduced_Product<D1, D2, Constraints_Reduction<D1, D2> >
  Constraints_Product;

  typedef Partially_Reduced_Product<D1, D2, Congruences_Reduction<D1, D2> >
  Congruences_Product;

  typedef Partially_Reduced_Product<D1, D2, Shape_Preserving_Reduction<D1, D2> >
  Shape_Preserving_Product;
};

} // namespace Parma_Polyhedra_Library

#include "Partially_Reduced_Product_inlines.hh"
#include "Partially_Reduced_Product_templates.hh"

#endif // !defined(PPL_PARTIALLY_REDUCED_PRODUCT_DEFS_HH)

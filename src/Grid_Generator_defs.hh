/* Grid_Generator class declaration.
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

#ifndef PPL_GRID_GENERATOR_DEFS_HH
#define PPL_GRID_GENERATOR_DEFS_HH 1

#include "Grid_Generator_types.hh"
#include "Grid_types.hh"

#include "Variables_Set_types.hh"
#include "Grid_Generator_System_types.hh"
#include "Linear_System_types.hh"

#include "Coefficient_defs.hh"
#include "Linear_Expression_defs.hh"
#include "Topology_types.hh"
#include "Expression_Hide_Inhomo_defs.hh"
#include "Expression_Hide_Last_defs.hh"

#include "Grid_types.hh"
#include <iosfwd>

namespace Parma_Polyhedra_Library {

// Put these in the namespace here to declare them friend later.

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  The basic comparison function.

  \relates Grid_Generator
  \return
  The returned absolute value can be \f$0\f$, \f$1\f$ or \f$2\f$.

  \param x
  A row of coefficients;

  \param y
  Another row.

  Compares \p x and \p y, where \p x and \p y may be of different size,
  in which case the "missing" coefficients are assumed to be zero.
  The comparison is such that:
  -# equalities are smaller than inequalities;
  -# lines are smaller than points and rays;
  -# the ordering is lexicographic;
  -# the positions compared are, in decreasing order of significance,
     1, 2, ..., \p size(), 0;
  -# the result is negative, zero, or positive if x is smaller than,
     equal to, or greater than y, respectively;
  -# when \p x and \p y are different, the absolute value of the
     result is 1 if the difference is due to the coefficient in
     position 0; it is 2 otherwise.

  When \p x and \p y represent the hyper-planes associated
  to two equality or inequality constraints, the coefficient
  at 0 is the known term.
  In this case, the return value can be characterized as follows:
  - -2, if \p x is smaller than \p y and they are \e not parallel;
  - -1, if \p x is smaller than \p y and they \e are parallel;
  -  0, if \p x and y are equal;
  - +1, if \p y is smaller than \p x and they \e are parallel;
  - +2, if \p y is smaller than \p x and they are \e not parallel.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
int compare(const Grid_Generator& x, const Grid_Generator& y);

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Grid_Generator
  @satisfies PPL-SPEC-000234

  \param s
  The stream to which the representation is written.
  \param g
  The grid generator operand.
  \return
  The output stream, after insertion.
*/
std::ostream& operator<<(std::ostream& s, const Grid_Generator& g);

} // namespace IO_Operators

/*! \brief
  Swaps \p x with \p y.

  \relates Grid_Generator
  @satisfies PPL-SPEC-000225

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
void swap(Grid_Generator& x, Grid_Generator& y) noexcept;

} // namespace Parma_Polyhedra_Library

/*! \brief
  A grid line, parameter or grid point.

  \ingroup PPL_CXX_interface
  An object of the class Grid_Generator is one of the following:

  - a grid_line \f$\vect{l} = (a_0, \ldots, a_{n-1})^\transpose\f$;

  - a parameter
    \f$\vect{q} = (\frac{a_0}{d}, \ldots, \frac{a_{n-1}}{d})^\transpose\f$;

  - a grid_point
    \f$\vect{p} = (\frac{a_0}{d}, \ldots, \frac{a_{n-1}}{d})^\transpose\f$;

  where \f$n\f$ is the dimension of the space
  and, for grid_points and parameters, \f$d > 0\f$ is the divisor.

  \par How to build a grid generator.
  Each type of generator is built by applying the corresponding
  function (<CODE>grid_line</CODE>, <CODE>parameter</CODE>
  or <CODE>grid_point</CODE>) to a linear expression;
  the space dimension of the generator is defined as the space dimension
  of the corresponding linear expression.
  Linear expressions used to define a generator should be homogeneous
  (any constant term will be simply ignored).
  When defining grid points and parameters, an optional Coefficient argument
  can be used as a common <EM>divisor</EM> for all the coefficients
  occurring in the provided linear expression;
  the default value for this argument is 1.

  \par
  In all the following examples it is assumed that variables
  <CODE>x</CODE>, <CODE>y</CODE> and <CODE>z</CODE>
  are defined as follows:
  \code
  Variable x(0);
  Variable y(1);
  Variable z(2);
  \endcode

  \par Example 1
  The following code builds a grid line with direction \f$x-y-z\f$
  and having space dimension \f$3\f$:
  \code
  Grid_Generator l = grid_line(x - y - z);
  \endcode
  By definition, the origin of the space is not a line, so that
  the following code throws an exception:
  \code
  Grid_Generator l = grid_line(0*x);
  \endcode

  \par Example 2
  The following code builds the parameter as the vector
  \f$\vect{p} = (1, -1, -1)^\transpose \in \Rset^3\f$
  which has the same direction as the line in Example 1:
  \code
  Grid_Generator q = parameter(x - y - z);
  \endcode
  Note that, unlike lines, for parameters, the length as well
  as the direction of the vector represented by the code is significant.
  Thus \p q is \e not the same as the parameter \p q1 defined by
  \code
  Grid_Generator q1 = parameter(2x - 2y - 2z);
  \endcode
  A zero parameter is allowed. It contributes no displacement, while
  retaining its declared ambient dimension. For example,
  \code
  Grid_Generator q = parameter(0*x);
  \endcode
  has space dimension one. Inserting it into a grid generator system
  discards the redundant zero parameter, but increases the system's space
  dimension if necessary. It does not supply the point needed for a
  nonempty grid.

  \par Example 3
  The following code builds the grid point
  \f$\vect{p} = (1, 0, 2)^\transpose \in \Rset^3\f$:
  \code
  Grid_Generator p = grid_point(1*x + 0*y + 2*z);
  \endcode
  The same effect can be obtained by using the following code:
  \code
  Grid_Generator p = grid_point(x + 2*z);
  \endcode
  Similarly, the origin \f$\vect{0} \in \Rset^3\f$ can be defined
  using either one of the following lines of code:
  \code
  Grid_Generator origin3 = grid_point(0*x + 0*y + 0*z);
  Grid_Generator origin3_alt = grid_point(0*z);
  \endcode
  Note however that the following code would have defined
  a different point, namely \f$\vect{0} \in \Rset^2\f$:
  \code
  Grid_Generator origin2 = grid_point(0*y);
  \endcode
  The following two lines of code both define the only grid point
  having space dimension zero, namely \f$\vect{0} \in \Rset^0\f$.
  In the second case we exploit the fact that the first argument
  of the function <CODE>point</CODE> is optional.
  \code
  Grid_Generator origin0 = Generator::zero_dim_point();
  Grid_Generator origin0_alt = grid_point();
  \endcode

  \par Example 4
  The grid point \f$\vect{p}\f$ specified in Example 3 above
  can also be obtained with the following code,
  where we provide a non-default value for the second argument
  of the function <CODE>grid_point</CODE> (the divisor):
  \code
  Grid_Generator p = grid_point(2*x + 0*y + 4*z, 2);
  \endcode
  Obviously, the divisor can be used to specify
  points having some non-integer (but rational) coordinates.
  For instance, the grid point
  \f$\vect{p1} = (-1.5, 3.2, 2.1)^\transpose \in \Rset^3\f$
  can be specified by the following code:
  \code
  Grid_Generator p1 = grid_point(-15*x + 32*y + 21*z, 10);
  \endcode
  If a zero divisor is provided, an exception is thrown.

  \par Example 5
  Parameters, like grid points can have a divisor.
  For instance, the parameter
  \f$\vect{q} = (1, 0, 2)^\transpose \in \Rset^3\f$ can be defined:
  \code
  Grid_Generator q = parameter(2*x + 0*y + 4*z, 2);
  \endcode
  Also, the divisor can be used to specify
  parameters having some non-integer (but rational) coordinates.
  For instance, the parameter
  \f$\vect{q} = (-1.5, 3.2, 2.1)^\transpose \in \Rset^3\f$
  can be defined:
  \code
  Grid_Generator q = parameter(-15*x + 32*y + 21*z, 10);
  \endcode
  If a zero divisor is provided, an exception is thrown.

  \par How to inspect a grid generator
  Several methods are provided to examine a grid generator and extract
  all the encoded information: its space dimension, its type and
  the value of its integer coefficients and the value of the denominator.

  \par Example 6
  The following code shows how it is possible to access each single
  coefficient of a grid generator.
  If <CODE>g1</CODE> is a grid point having coordinates
  \f$(a_0, \ldots, a_{n-1})^\transpose\f$,
  we construct the parameter <CODE>g2</CODE> having coordinates
  \f$(a_0, 2 a_1, \ldots, (i+1)a_i, \ldots, n a_{n-1})^\transpose\f$.
  \code
  if (g1.is_point()) {
    cout << "Grid point g1: " << g1 << endl;
    Linear_Expression e;
    for (dimension_type i = g1.space_dimension(); i-- > 0; )
      e += (i + 1) * g1.coefficient(Variable(i)) * Variable(i);
    Grid_Generator g2 = parameter(e, g1.divisor());
    cout << "Parameter g2: " << g2 << endl;
  }
  else
    cout << "Grid generator g1 is not a grid point." << endl;
  \endcode
  Therefore, for the grid point
  \code
  Grid_Generator g1 = grid_point(2*x - y + 3*z, 2);
  \endcode
  we would obtain the following output:
  \code
  Grid point g1: p((2*A - B + 3*C)/2)
  Parameter g2: parameter((2*A - 2*B + 9*C)/2)
  \endcode
  When working with grid points and parameters, be careful not to confuse
  the notion of <EM>coefficient</EM> with the notion of <EM>coordinate</EM>:
  these are equivalent only when the divisor is 1.

  @satisfies PPL-SPEC-000221
*/
class Parma_Polyhedra_Library::Grid_Generator {
public:

  /*!
    \brief The possible kinds of Grid_Generator objects.

    @satisfies PPL-SPEC-000221
    @satisfies PPL-SPEC-000229
  */
  enum Kind : int {
    //! A grid line, represented with the equality-row encoding.
    LINE_OR_EQUALITY = 0,
    //! A grid point or parameter, represented with the non-equality encoding.
    RAY_OR_POINT_OR_INEQUALITY = 1
  };

  /*! \brief
    The representation used for new Grid_Generators.

    \note The copy constructor and the copy constructor with specified size
    use the representation of the original object, so that it is
    indistinguishable from the original object.
  */
  static constexpr Representation default_representation = SPARSE;

  /*! \brief
    Returns the line of direction \p e.

    \exception std::invalid_argument
    Thrown if the homogeneous part of \p e represents the origin of
    the vector space.

    @satisfies PPL-SPEC-000222

    \param e
    The linear expression operand.
    \param r
    The sparse or dense storage representation to use.
    \return
    The line of direction \p e.
  */
  static Grid_Generator grid_line(const Linear_Expression& e,
                                  Representation r = default_representation);

  /*! \brief
    Returns the parameter of direction \p e and size \p e/d, using
    representation \p r.

    All arguments are optional, with default values
    Linear_Expression::zero(), Coefficient_one() and
    default_representation, respectively.

    \exception std::invalid_argument
    Thrown if \p d is zero.

    @satisfies PPL-SPEC-000223

    \param e
    The linear expression operand.
    \param d
    The divisor interpreting the expression coefficients as rational
    coordinates.
    \param r
    The sparse or dense storage representation to use.
    \return
    The parameter of direction \p e and size \p e/d, using representation \p
    r.
  */
  static Grid_Generator parameter(const Linear_Expression& e
                                  = Linear_Expression::zero(),
                                  Coefficient_traits::const_reference d
                                  = Coefficient_one(),
                                  Representation r = default_representation);

  /*! \brief
    Returns the zero-dimensional zero parameter using representation \p r.

    Its divisor is one; its direction and step are both zero.
    @satisfies PPL-SPEC-000223

    \param r
    The sparse or dense storage representation to use.
    \return
    The zero-dimensional zero parameter using representation \p r.
  */
  static Grid_Generator parameter(Representation r);

  /*! \brief
    Returns the parameter of direction and size \p e, using representation
    \p r.

    Its divisor is one; the inhomogeneous term of \p e is ignored.
    @satisfies PPL-SPEC-000223

    \param e
    The linear expression operand.
    \param r
    The sparse or dense storage representation to use.
    \return
    The parameter of direction and size \p e, using representation \p r.
  */
  static Grid_Generator parameter(const Linear_Expression& e,
                                  Representation r);

  /*! \brief
    Returns the point at \p e / \p d.

    Both \p e and \p d are optional arguments, with default values
    Linear_Expression::zero() and Coefficient_one(), respectively.

    \exception std::invalid_argument
    Thrown if \p d is zero.

    @satisfies PPL-SPEC-000224

    \param e
    The linear expression operand.
    \param d
    The divisor interpreting the expression coefficients as rational
    coordinates.
    \param r
    The sparse or dense storage representation to use.
    \return
    The point at \p e / \p d.
  */
  static Grid_Generator grid_point(const Linear_Expression& e
                                   = Linear_Expression::zero(),
                                   Coefficient_traits::const_reference d
                                   = Coefficient_one(),
                                   Representation r = default_representation);

  /*! \brief
    Returns the zero-dimensional origin using representation \p r.

    @satisfies PPL-SPEC-000224

    \param r
    The sparse or dense storage representation to use.
    \return
    The zero-dimensional origin using representation \p r.
  */
  static Grid_Generator grid_point(Representation r);

  /*! \brief
    Returns the point at \p e .

    @satisfies PPL-SPEC-000224

    \param e
    The linear expression operand.
    \param r
    The sparse or dense storage representation to use.
    \return
    The point at \p e .
  */
  static Grid_Generator grid_point(const Linear_Expression& e,
                                   Representation r);

  /*! \brief
    Returns the origin of the zero-dimensional space \f$\Rset^0\f$.

    @satisfies PPL-SPEC-000224

    \param r
    The sparse or dense storage representation to use.
  */
  explicit Grid_Generator(Representation r = default_representation);

  // Internal transfer into a container. The donor is destroyed or
  // restored before any descriptor operation can observe it.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Constructs the internal descriptor row with the kind, topology and
      affine payload required by its value contract.
    \param source Source row or descriptor retained under the selected
      transfer/copy contract.
    \param tag Selects the internal container-transfer construction.
    @satisfies PPL-SPEC-000221
  */
  #endif
  /* @satisfies PPL-SPEC-000221 */
  Grid_Generator(Grid_Generator& source, const Container_Transfer_Tag&) noexcept;

  /*! \brief
    Ordinary copy constructor.

    The new Grid_Generator will have the same representation as g.

    @satisfies PPL-SPEC-000225

    \param g
    The source grid generator used to construct the object.
  */
  Grid_Generator(const Grid_Generator& g);

  /*! \brief
    Copy constructor with specified representation.

    @satisfies PPL-SPEC-000225

    \param g
    The source grid generator used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  Grid_Generator(const Grid_Generator& g, Representation r);

  /*! \brief
    Copy constructor with specified space dimension.

    The new Grid_Generator will have the same representation as g.

    @satisfies PPL-SPEC-000227

    \param g
    The source grid generator used to construct the object.
    \param space_dim
    The dimension of the enclosing vector space.
  */
  Grid_Generator(const Grid_Generator& g, dimension_type space_dim);

  /*! \brief
    Copy constructor with specified space dimension and representation.

    @satisfies PPL-SPEC-000227

    \param g
    The source grid generator used to construct the object.
    \param space_dim
    The dimension of the enclosing vector space.
    \param r
    The sparse or dense storage representation to use.
  */
  Grid_Generator(const Grid_Generator& g, dimension_type space_dim,
                 Representation r);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000225
  */
  ~Grid_Generator();

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-000225

    \param g
    The grid generator operand.
    \return
    A reference to \p *this after the update.
  */
  Grid_Generator& operator=(const Grid_Generator& g) &;

  /*! \brief
    Returns the current representation of *this.

    @satisfies PPL-SPEC-000226

    \return
    The current representation of *this.
  */
  Representation representation() const;

  /*! \brief
    Converts *this to the specified representation.

    @satisfies PPL-SPEC-000226

    \param r
    The sparse or dense storage representation to use.
  */
  void set_representation(Representation r);

  /*! \brief
    Returns the maximum space dimension a Grid_Generator can handle.

    @satisfies PPL-SPEC-000227

    \return
    The maximum space dimension a Grid_Generator can handle.
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns the dimension of the vector space enclosing \p *this.

    @satisfies PPL-SPEC-000227

    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Sets the dimension of the vector space enclosing \p *this to \p
    space_dim .

    @satisfies PPL-SPEC-000227

    \param space_dim
    The dimension of the enclosing vector space.
  */
  void set_space_dimension(dimension_type space_dim);

  /*! \brief
    Swaps the coefficients of the variables \p v1 and \p v2 .

    @satisfies PPL-SPEC-000228

    \param v1
    The first selected variable.
    \param v2
    The second selected variable.
  */
  void swap_space_dimensions(Variable v1, Variable v2);

  /*! \brief
    Removes all the specified dimensions from the grid generator.

    The space dimension of the variable with the highest space
    dimension in \p vars must be at most the space dimension
    of \p this.

    Always returns \p true. The return value is needed for compatibility with
    the Generator class.

    @satisfies PPL-SPEC-000227
    @satisfies PPL-SPEC-000232

    \param vars
    The set of space dimensions selected for the operation.
    \return
    Always returns \p true. The return value is needed for compatibility
    with the Generator class.
  */
  bool remove_space_dimensions(const Variables_Set& vars);

  /*! \brief
    Permutes the space dimensions of the grid generator.

    \param cycle
    A vector representing a cycle of the permutation according to which the
    space dimensions must be rearranged.

    The \p cycle vector represents a cycle of a permutation of space
    dimensions.
    For example, the permutation
    \f$ \{ x_1 \mapsto x_2, x_2 \mapsto x_3, x_3 \mapsto x_1 \}\f$ can be
    represented by the vector containing \f$ x_1, x_2, x_3 \f$.

    @satisfies PPL-SPEC-000228
  */
  void permute_space_dimensions(const std::vector<Variable>& cycle);

  /*! \brief
    Shift by \p n positions the coefficients of variables, starting from the
    coefficient of \p v.

    This increases the space dimension by \p n.

    @satisfies PPL-SPEC-000228

    \param v
    The value to inspect or modify.
    \param n
    The requested number of space dimensions.
  */
  void shift_space_dimensions(Variable v, dimension_type n);

  /*! \brief The generator type.

    @satisfies PPL-SPEC-000221
  */
  enum Type {
    /*! The generator is a grid line. */
    LINE,
    /*! The generator is a parameter. */
    PARAMETER,
    /*! The generator is a grid point. */
    POINT
  };

  /*! \brief
    Returns the generator type of \p *this.

    @satisfies PPL-SPEC-000229

    \return
    The generator type of \p *this.
  */
  Type type() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is a line.

    @satisfies PPL-SPEC-000229

    \return
    <CODE>true</CODE> if and only if \p *this is a line.
  */
  bool is_line() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is a parameter.

    @satisfies PPL-SPEC-000229

    \return
    <CODE>true</CODE> if and only if \p *this is a parameter.
  */
  bool is_parameter() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is a line or
    a parameter.

    @satisfies PPL-SPEC-000229

    \return
    <CODE>true</CODE> if and only if \p *this is a line or a parameter.
  */
  bool is_line_or_parameter() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is a point.

    @satisfies PPL-SPEC-000229

    \return
    <CODE>true</CODE> if and only if \p *this is a point.
  */
  bool is_point() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this row represents a
    parameter or a point.

    @satisfies PPL-SPEC-000229

    \return
    <CODE>true</CODE> if and only if \p *this row represents a parameter or
    a point.
  */
  bool is_parameter_or_point() const;

  /*! \brief
    Returns the coefficient of \p v in \p *this.

    \exception std::invalid_argument
    Thrown if the index of \p v is greater than or equal to the
    space dimension of \p *this.

    @satisfies PPL-SPEC-000229

    \param v
    The value to inspect or modify.
    \return
    The coefficient of \p v in \p *this.
  */
  Coefficient_traits::const_reference coefficient(Variable v) const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-000229 */
  Coefficient_traits::const_reference coefficient(Variable v) const && = delete;

  /*! \brief
    Returns the divisor of \p *this.

    \exception std::invalid_argument
    Thrown if \p *this is a line.

    @satisfies PPL-SPEC-000229

    \return
    The divisor of \p *this.
  */
  Coefficient_traits::const_reference divisor() const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-000229 */
  Coefficient_traits::const_reference divisor() const && = delete;

  //! Initializes the class.
  static void initialize();

  /*! \brief
    Deletes the shared grid origin and clears its borrowed-constant pointer.

    Require successful balanced initialization and no remaining uses of the
    origin in its owning thread.
  */
  static void finalize();

  /*! \brief
    Returns the origin of the zero-dimensional space \f$\Rset^0\f$.

    @satisfies PPL-SPEC-000224

    \return
    The origin of the zero-dimensional space \f$\Rset^0\f$.
  */
  static const Grid_Generator& zero_dim_point();

  /*! \brief
    Returns a lower bound to the total size in bytes of the memory
    occupied by \p *this.

    @satisfies PPL-SPEC-000239

    \return
    A lower bound to the total size in bytes of the memory occupied by \p
    *this.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000239

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this and \p y are
    equivalent generators.

    Generators having different space dimensions are not equivalent.

    @satisfies PPL-SPEC-000232

    \param y
    The grid generator operand.
    \return
    <CODE>true</CODE> if and only if \p *this and \p y are equivalent
    generators.
  */
  bool is_equivalent_to(const Grid_Generator& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if \p *this is identical to \p y.

    This is faster than is_equivalent_to(), but it may return \c false even
    for equivalent generators.

    @satisfies PPL-SPEC-000232

    \param y
    The grid generator operand.
    \return
    <CODE>true</CODE> if \p *this is identical to \p y.
  */
  bool is_equal_to(const Grid_Generator& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if all the homogeneous terms
    of \p *this are \f$0\f$.

    @satisfies PPL-SPEC-000229

    \return
    <CODE>true</CODE> if and only if all the homogeneous terms of \p *this
    are \f$0\f$.
  */
  bool all_homogeneous_terms_are_zero() const;

  /*! \brief
    Checks closed layout and the kind-specific divisor field constraints.

    Do not require canonical normalization. Parameters need positive hidden
    divisors and zero inhomogeneous terms; points need positive
    inhomogeneous divisors and zero hidden parameter divisors. Lines require
    a zero inhomogeneous term; this check does not reject a collapsed zero
    direction.

    @satisfies PPL-SPEC-000239

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

  /*! \fn void ascii_dump(std::ostream& s) const
      \brief Exports the complete stored expression and public kind encoding.

      Include hidden divisor fields needed for compatible reloading.
      Preserve the source and report delivery failure through stream state
      or exceptions. Readable output has a different presentation.
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads stored coefficient/divisor fields and a compatible kind token.

    A complete valid exported record replaces the descriptor while retaining
    destination storage. Rejection or extraction failure may leave partial
    fields, requiring complete valid replacement before geometric use.

    @satisfies PPL-SPEC-000233

    \param s
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000225

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Grid_Generator& y) noexcept;

  /*! \brief
    Rescales rational numerators to a common positive divisor without
    changing value.

    Require d to be a positive exact multiple of the current divisor for a
    point or parameter. Multiply public numerators by that ratio, excluding
    constant/hidden fields. Lines are unchanged for an admitted positive d;
    all coefficient intermediates must be representable.

    @satisfies PPL-SPEC-000231

    \param d
    The divisor interpreting the expression coefficients as rational
    coordinates.
  */
  void scale_to_divisor(Coefficient_traits::const_reference d);

  /*! \brief
    Replaces a point or parameter divisor without scaling its numerators.

    Require a positive divisor. Changing it generally changes the rational
    point or displacement. A borrowed input from this object uses its entry
    value. Lines are rejected with std::invalid_argument; use
    scale_to_divisor() for value-preserving rescaling.

    @satisfies PPL-SPEC-000230
  */
  void set_divisor(Coefficient_traits::const_reference d);

  //! The type of the (adapted) internal expression.
  typedef Expression_Hide_Last<Expression_Hide_Inhomo<Linear_Expression> >
  expr_type;
  /*! \brief
    Partial read access to the (adapted) internal expression.

    @satisfies PPL-SPEC-000229

    \return
    The expression of the selected object.
  */
  expr_type expression() const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-000229 */
  expr_type expression() const && = delete;

private:
  Linear_Expression expr;

  Kind kind_;

  /*! \brief
    Holds (between class initialization and finalization) a pointer to
    the origin of the zero-dimensional space \f$\Rset^0\f$.
  */
  static PPL_TLS const Grid_Generator* zero_dim_point_p;

  /*! \brief
    Constructs a Grid_Generator with the specified space dimension, kind and
    topology.
  @satisfies PPL-SPEC-000221
  */
  Grid_Generator(dimension_type space_dim, Kind kind, Topology topology,
                 Representation r = default_representation);

  // The expression already includes the parameter divisor column; the
  // constructor transfers it without changing its stored space dimension.
  /*! \brief
    Constructs a grid generator of type \p generator_type from linear expression \p e,
    stealing the underlying data structures from \p e.

    The last column in \p e becomes the parameter divisor column of
    the new Grid_Generator.

    \note The new Grid_Generator will have the same representation as \c e.
  @satisfies PPL-SPEC-000221
  */
  Grid_Generator(Linear_Expression& e, Type generator_type);

  /*! \brief
    Sets the dimension of the vector space enclosing \p *this to \p
    space_dim .

    Sets the space dimension of the rows in the system to \p space_dim .

    This method is for internal use, it does *not* assert OK() at the end,
    so it can be used for invalid objects.
  @satisfies PPL-SPEC-000227
  */
  void set_space_dimension_no_ok(dimension_type space_dim);

  /*! \brief
    Compares rational values at a stored coefficient position by cross
    multiplication.

    Both operands must admit divisor(), so neither is a line. dim is a raw
    stored expression index: zero is the inhomogeneous field and public
    coordinate i is at i+1. Require the index and both cross-products to be
    valid; this helper does not interpret dim as a Variable identifier.
  @satisfies PPL-SPEC-001308
  */
  bool is_equal_at_dimension(dimension_type dim,
                             const Grid_Generator& gg) const;

  /*! \brief
    A print function, with fancy, more human-friendly output.

    This is used by operator<<().
  */
  void fancy_print(std::ostream& s) const;

  //! Converts the Grid_Generator into a parameter.
  void set_is_parameter();

  //! Sets the Grid_Generator kind to <CODE>LINE_OR_EQUALITY</CODE>.
  /* @satisfies PPL-SPEC-000221 */
  void set_is_line();

  //! Sets the Grid_Generator kind to <CODE>RAY_OR_POINT_OR_INEQUALITY</CODE>.
  /* @satisfies PPL-SPEC-000221 */
  void set_is_parameter_or_point();

  //! \name Flags inspection methods
  //@{
  //! Returns the topological kind of \p *this.
  /* @satisfies PPL-SPEC-000221 */
  Topology topology() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if the topology
    of \p *this row is necessarily closed.
  @satisfies PPL-SPEC-000221
  */
  bool is_necessarily_closed() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this row
    represents a line or an equality.
  @satisfies PPL-SPEC-000221
  */
  bool is_line_or_equality() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this row
    represents a ray, a point or an inequality.
  @satisfies PPL-SPEC-000221
  */
  bool is_ray_or_point_or_inequality() const;
  //@} // Flags inspection methods

  //! \name Flags coercion methods
  //@{

  /*! \brief
    Checks the only admitted grid-generator topology.

    Require x == NECESSARILY_CLOSED. No stored row conversion takes place;
    grid generators do not support an epsilon topology.
  @satisfies PPL-SPEC-000221
  */
  void set_topology(Topology x);

  //! Sets to \p LINE_OR_EQUALITY the kind of \p *this row.
  /* @satisfies PPL-SPEC-000221 */
  void set_is_line_or_equality();

  //! Sets to \p RAY_OR_POINT_OR_INEQUALITY the kind of \p *this row.
  /* @satisfies PPL-SPEC-000221 */
  void set_is_ray_or_point_or_inequality();
  //@} // Flags coercion methods

  /*! \brief
    Normalizes the sign of the coefficients so that the first non-zero
    (homogeneous) coefficient of a line-or-equality is positive.
  */
  void sign_normalize();

  /*! \brief
    Removes common factors and applies the line sign convention.

    Require a line or point, not a parameter. Parameter magnitude and sign
    are meaningful displacement data and must not be normalized as a line.
    This operation acts on the complete stored expression, including hidden
    divisor fields.
  @satisfies PPL-SPEC-000221
  */
  void strong_normalize();

  /*! \brief
    Linearly combines \p *this with \p y so that i-th coefficient is 0.

    \param y
    The Grid_Generator that will be combined with \p *this object;

    \param i
    The index of the coefficient that has to become \f$0\f$.

    Computes a linear combination of \p *this and \p y having
    the i-th coefficient equal to \f$0\f$. Then it assigns
    the resulting Grid_Generator to \p *this and normalizes it.
  */
  void linear_combine(const Grid_Generator& y, dimension_type i);

  /*! \brief
    Throw a <CODE>std::invalid_argument</CODE> exception containing
    the appropriate error message.
  */
  void
  throw_dimension_incompatible(const char* method,
                               const char* name_var,
                               const Variable v) const;

  /*! \brief
    Throw a <CODE>std::invalid_argument</CODE> exception containing
    the appropriate error message.
  */
  void
  throw_invalid_argument(const char* method, const char* reason) const;

  friend std::ostream&
  IO_Operators::operator<<(std::ostream& s, const Grid_Generator& g);

  friend int
  compare(const Grid_Generator& x, const Grid_Generator& y);

  friend class Expression_Adapter<Grid_Generator>;
  friend class Grid_Generator_System;
  friend class Grid;
  friend class Linear_System<Grid_Generator>;
  friend class Scalar_Products;
  friend class Topology_Adjusted_Scalar_Product_Sign;
};


namespace Parma_Polyhedra_Library {

/*! \brief
  Shorthand for
  Grid_Generator::grid_line(const Linear_Expression& e, Representation r).

  \relates Grid_Generator

  @satisfies PPL-SPEC-000222

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The grid line described by the supplied expression and, where applicable,
  divisor.
*/
Grid_Generator
grid_line(const Linear_Expression& e,
          Representation r = Grid_Generator::default_representation);

/*! \brief
  Shorthand for
  Grid_Generator::parameter(const Linear_Expression& e, Coefficient_traits::const_reference d, Representation r).

  \relates Grid_Generator

  @satisfies PPL-SPEC-000223

  \param e
  The linear expression operand.
  \param d
  The divisor interpreting the expression coefficients as rational
  coordinates.
  \param r
  The sparse or dense storage representation to use.
  \return
  The parameter described by the supplied expression and, where applicable,
  divisor.
*/
Grid_Generator
parameter(const Linear_Expression& e = Linear_Expression::zero(),
          Coefficient_traits::const_reference d = Coefficient_one(),
          Representation r = Grid_Generator::default_representation);

/*! \brief
  Shorthand for Grid_Generator::parameter(Representation r).

  \relates Grid_Generator
  @satisfies PPL-SPEC-000223

  \param r
  The sparse or dense storage representation to use.
  \return
  The parameter described by the supplied expression and, where applicable,
  divisor.
*/
Grid_Generator
parameter(Representation r);

/*! \brief
  Shorthand for
  Grid_Generator::parameter(const Linear_Expression& e, Representation r).

  \relates Grid_Generator

  @satisfies PPL-SPEC-000223

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The parameter described by the supplied expression and, where applicable,
  divisor.
*/
Grid_Generator
parameter(const Linear_Expression& e, Representation r);

/*! \brief
  Shorthand for
  Grid_Generator::grid_point(const Linear_Expression& e, Coefficient_traits::const_reference d, Representation r).

  \relates Grid_Generator

  @satisfies PPL-SPEC-000224

  \param e
  The linear expression operand.
  \param d
  The divisor interpreting the expression coefficients as rational
  coordinates.
  \param r
  The sparse or dense storage representation to use.
  \return
  The grid point described by the supplied expression and, where applicable,
  divisor.
*/
Grid_Generator
grid_point(const Linear_Expression& e = Linear_Expression::zero(),
           Coefficient_traits::const_reference d = Coefficient_one(),
           Representation r = Grid_Generator::default_representation);

/*! \brief
  Shorthand for Grid_Generator::grid_point(Representation r).

  \relates Grid_Generator
  @satisfies PPL-SPEC-000224

  \param r
  The sparse or dense storage representation to use.
  \return
  The grid point described by the supplied expression and, where applicable,
  divisor.
*/
Grid_Generator
grid_point(Representation r);

/*! \brief
  Shorthand for
  Grid_Generator::grid_point(const Linear_Expression& e, Representation r).

  \relates Grid_Generator

  @satisfies PPL-SPEC-000224

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The grid point described by the supplied expression and, where applicable,
  divisor.
*/
Grid_Generator
grid_point(const Linear_Expression& e, Representation r);

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x is equivalent to \p y.

  \relates Grid_Generator
  @satisfies PPL-SPEC-000232

  Inequality expressions negate this comparison through C++20 rewriting.

  \param x
  The grid generator operand.
  \param y
  The grid generator operand.
  \return
  <CODE>true</CODE> if and only if \p x is equivalent to \p y.
*/
bool operator==(const Grid_Generator& x, const Grid_Generator& y);


namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Grid_Generator
  @satisfies PPL-SPEC-000234

  \param s
  The stream to which the representation is written.
  \param t
  The geometric object kind to write.
  \return
  The output stream, after insertion.
*/
std::ostream& operator<<(std::ostream& s, const Grid_Generator::Type& t);

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library

#include "Grid_Generator_inlines.hh"

#endif // !defined(PPL_GRID_GENERATOR_DEFS_HH)

/* Generator class declaration.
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

#ifndef PPL_GENERATOR_DEFS_HH
#define PPL_GENERATOR_DEFS_HH 1

#include "Generator_types.hh"
#include "Scalar_Products_types.hh"
#include "Variables_Set_types.hh"
#include "Constraint_System_types.hh"
#include "Generator_System_types.hh"
#include "Congruence_System_types.hh"
#include "Polyhedron_types.hh"
#include "Grid_Generator_types.hh"
#include "Grid_Generator_System_types.hh"
#include "MIP_Problem_types.hh"
#include "Grid_types.hh"

#include "Variable_defs.hh"
#include "Linear_Expression_defs.hh"
#include "Checked_Number_defs.hh"
#include "distances_defs.hh"
#include "Topology_types.hh"
#include "Expression_Hide_Last_defs.hh"
#include "Expression_Hide_Inhomo_defs.hh"

#include <iosfwd>

namespace Parma_Polyhedra_Library {

// Put them in the namespace here to declare them friend later.

/*! \if Include_Implementation_Details
  \brief
  Compares generator rows with a common topology.

  \relates Generator
  Compares homogeneous coefficients before divisor and, for NNC rows,
  epsilon. Missing trailing coefficients count as zero. Lines precede
  other kinds. The result has sign according to stored row order and
  magnitude at most two; it does not compare rational point coordinates.
  Both rows must have the same topology.
  @satisfies PPL-SPEC-001583

  \endif

  \param x
  The generator operand.
  \param y
  The generator operand.
  \return
  A negative value, zero or a positive value when the first operand compares
  less than, equal to or greater than the second.
*/
int compare(const Generator& x, const Generator& y);

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Generator
  @satisfies PPL-SPEC-000193

  \param s
  The stream to which the representation is written.
  \param g
  The generator operand.
  \return
  The output stream, after insertion.
*/
std::ostream& operator<<(std::ostream& s, const Generator& g);

} // namespace IO_Operators

/*! \brief
  Swaps \p x with \p y.

  \relates Generator
  @satisfies PPL-SPEC-000185

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
void swap(Generator& x, Generator& y) noexcept;

} // namespace Parma_Polyhedra_Library


/*! \brief
  A line, ray, point or closure point.

  \ingroup PPL_CXX_interface
  An object of the class Generator is one of the following:

  - a line \f$\vect{l} = (a_0, \ldots, a_{n-1})^\transpose\f$;

  - a ray \f$\vect{r} = (a_0, \ldots, a_{n-1})^\transpose\f$;

  - a point
    \f$\vect{p} = (\frac{a_0}{d}, \ldots, \frac{a_{n-1}}{d})^\transpose\f$;

  - a closure point
    \f$\vect{c} = (\frac{a_0}{d}, \ldots, \frac{a_{n-1}}{d})^\transpose\f$;

  where \f$n\f$ is the dimension of the space
  and, for points and closure points, \f$d > 0\f$ is the divisor.

  \par A note on terminology.
  As observed in Section \ref representation, there are cases when,
  in order to represent a polyhedron \f$\cP\f$ using the generator system
  \f$\cG = (L, R, P, C)\f$, we need to include in the finite set
  \f$P\f$ even points of \f$\cP\f$ that are <EM>not</EM> vertices
  of \f$\cP\f$.
  This situation is even more frequent when working with NNC polyhedra
  and it is the reason why we prefer to use the word \c point
  where other libraries use the word \c vertex.

  \par How to build a generator.
  Each type of generator is built by applying the corresponding
  function (<CODE>line</CODE>, <CODE>ray</CODE>, <CODE>point</CODE>
  or <CODE>closure_point</CODE>) to a linear expression,
  representing a direction in the space;
  the space dimension of the generator is defined as the space dimension
  of the corresponding linear expression.
  Linear expressions used to define a generator should be homogeneous
  (any constant term will be simply ignored).
  When defining points and closure points, an optional Coefficient argument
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
  The following code builds a line with direction \f$x-y-z\f$
  and having space dimension \f$3\f$:
  \code
  Generator l = line(x - y - z);
  \endcode
  As mentioned above, the constant term of the linear expression
  is not relevant. Thus, the following code has the same effect:
  \code
  Generator l = line(x - y - z + 15);
  \endcode
  By definition, the origin of the space is not a line, so that
  the following code throws an exception:
  \code
  Generator l = line(0*x);
  \endcode

  \par Example 2
  The following code builds a ray with the same direction as the
  line in Example 1:
  \code
  Generator r = ray(x - y - z);
  \endcode
  As is the case for lines, when specifying a ray the constant term
  of the linear expression is not relevant; also, an exception is thrown
  when trying to build a ray from the origin of the space.

  \par Example 3
  The following code builds the point
  \f$\vect{p} = (1, 0, 2)^\transpose \in \Rset^3\f$:
  \code
  Generator p = point(1*x + 0*y + 2*z);
  \endcode
  The same effect can be obtained by using the following code:
  \code
  Generator p = point(x + 2*z);
  \endcode
  Similarly, the origin \f$\vect{0} \in \Rset^3\f$ can be defined
  using either one of the following lines of code:
  \code
  Generator origin3 = point(0*x + 0*y + 0*z);
  Generator origin3_alt = point(0*z);
  \endcode
  Note however that the following code would have defined
  a different point, namely \f$\vect{0} \in \Rset^2\f$:
  \code
  Generator origin2 = point(0*y);
  \endcode
  The following two lines of code both define the only point
  having space dimension zero, namely \f$\vect{0} \in \Rset^0\f$.
  In the second case we exploit the fact that the first argument
  of the function <CODE>point</CODE> is optional.
  \code
  Generator origin0 = Generator::zero_dim_point();
  Generator origin0_alt = point();
  \endcode

  \par Example 4
  The point \f$\vect{p}\f$ specified in Example 3 above
  can also be obtained with the following code,
  where we provide a non-default value for the second argument
  of the function <CODE>point</CODE> (the divisor):
  \code
  Generator p = point(2*x + 0*y + 4*z, 2);
  \endcode
  Obviously, the divisor can be usefully exploited to specify
  points having some non-integer (but rational) coordinates.
  For instance, the point
  \f$\vect{q} = (-1.5, 3.2, 2.1)^\transpose \in \Rset^3\f$
  can be specified by the following code:
  \code
  Generator q = point(-15*x + 32*y + 21*z, 10);
  \endcode
  If a zero divisor is provided, an exception is thrown.

  \par Example 5
  Closure points are specified in the same way we defined points,
  but invoking their specific constructor function.
  For instance, the closure point
  \f$\vect{c} = (1, 0, 2)^\transpose \in \Rset^3\f$ is defined by
  \code
  Generator c = closure_point(1*x + 0*y + 2*z);
  \endcode
  For the particular case of the (only) closure point
  having space dimension zero, we can use any of the following:
  \code
  Generator closure_origin0 = Generator::zero_dim_closure_point();
  Generator closure_origin0_alt = closure_point();
  \endcode

  \par How to inspect a generator
  Several methods are provided to examine a generator and extract
  all the encoded information: its space dimension, its type and
  the value of its integer coefficients.

  \par Example 6
  The following code shows how it is possible to access each single
  coefficient of a generator.
  If <CODE>g1</CODE> is a point having coordinates
  \f$(a_0, \ldots, a_{n-1})^\transpose\f$,
  we construct the closure point <CODE>g2</CODE> having coordinates
  \f$(a_0, 2 a_1, \ldots, (i+1)a_i, \ldots, n a_{n-1})^\transpose\f$.
  \code
  if (g1.is_point()) {
    cout << "Point g1: " << g1 << endl;
    Linear_Expression e;
    for (dimension_type i = g1.space_dimension(); i-- > 0; )
      e += (i + 1) * g1.coefficient(Variable(i)) * Variable(i);
    Generator g2 = closure_point(e, g1.divisor());
    cout << "Closure point g2: " << g2 << endl;
  }
  else
    cout << "Generator g1 is not a point." << endl;
  \endcode
  Therefore, for the point
  \code
  Generator g1 = point(2*x - y + 3*z, 2);
  \endcode
  we would obtain the following output:
  \code
  Point g1: p((2*A - B + 3*C)/2)
  Closure point g2: cp((2*A - 2*B + 9*C)/2)
  \endcode
  When working with (closure) points, be careful not to confuse
  the notion of <EM>coefficient</EM> with the notion of <EM>coordinate</EM>:
  these are equivalent only when the divisor of the (closure) point is 1.

  @satisfies PPL-SPEC-000181
*/
class Parma_Polyhedra_Library::Generator {
public:

  /*! \brief
    The representation used for new Generators.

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

    @satisfies PPL-SPEC-000182

    \param e
    The linear expression operand.
    \param r
    The sparse or dense storage representation to use.
    \return
    The line of direction \p e.
  */
  static Generator line(const Linear_Expression& e,
                        Representation r = default_representation);

  /*! \brief
    Returns the ray of direction \p e.

    \exception std::invalid_argument
    Thrown if the homogeneous part of \p e represents the origin of
    the vector space.

    @satisfies PPL-SPEC-000182

    \param e
    The linear expression operand.
    \param r
    The sparse or dense storage representation to use.
    \return
    The ray of direction \p e.
  */
  static Generator ray(const Linear_Expression& e,
                       Representation r = default_representation);

  /*! \brief
    Returns the point at \p e / \p d.

    Both \p e and \p d are optional arguments, with default values
    Linear_Expression::zero() and Coefficient_one(), respectively.

    \exception std::invalid_argument
    Thrown if \p d is zero.

    @satisfies PPL-SPEC-000183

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
  static Generator point(const Linear_Expression& e
                         = Linear_Expression::zero(),
                         Coefficient_traits::const_reference d
                         = Coefficient_one(),
                         Representation r = default_representation);

  /*! \brief
    Returns the origin.

    @satisfies PPL-SPEC-000183

    \param r
    The sparse or dense storage representation to use.
    \return
    The origin.
  */
  static Generator point(Representation r);

  /*! \brief
    Returns the point at \p e.

    @satisfies PPL-SPEC-000183

    \param e
    The linear expression operand.
    \param r
    The sparse or dense storage representation to use.
    \return
    The point at \p e.
  */
  static Generator point(const Linear_Expression& e,
                         Representation r);

  /*! \brief
    Constructs the point at the origin.

    @satisfies PPL-SPEC-000184

    \param r
    The sparse or dense storage representation to use.
  */
  explicit Generator(Representation r = default_representation);

  /*! \brief
    Returns the closure point at \p e / \p d.

    Both \p e and \p d are optional arguments, with default values
    Linear_Expression::zero() and Coefficient_one(), respectively.

    \exception std::invalid_argument
    Thrown if \p d is zero.

    @satisfies PPL-SPEC-000183

    \param e
    The linear expression operand.
    \param d
    The divisor interpreting the expression coefficients as rational
    coordinates.
    \param r
    The sparse or dense storage representation to use.
    \return
    The closure point at \p e / \p d.
  */
  static Generator
  closure_point(const Linear_Expression& e = Linear_Expression::zero(),
                Coefficient_traits::const_reference d = Coefficient_one(),
                Representation r = default_representation);

  /*! \brief
    Returns the closure point at the origin.

    @satisfies PPL-SPEC-000183

    \param r
    The sparse or dense storage representation to use.
    \return
    The closure point at the origin.
  */
  static Generator
  closure_point(Representation r);

  /*! \brief
    Returns the closure point at \p e.

    @satisfies PPL-SPEC-000183

    \param e
    The linear expression operand.
    \param r
    The sparse or dense storage representation to use.
    \return
    The closure point at \p e.
  */
  static Generator
  closure_point(const Linear_Expression& e, Representation r);

  // Internal transfer into a container. The donor is destroyed or
  // restored before any descriptor operation can observe it.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Constructs the internal descriptor row with the kind, topology and
      affine payload required by its value contract.
    \param source Source row or descriptor retained under the selected
      transfer/copy contract.
    \param tag Selects the internal container-transfer construction.
    @satisfies PPL-SPEC-000181
  */
  #endif
  /* @satisfies PPL-SPEC-000181 */
  Generator(Generator& source, const Container_Transfer_Tag&) noexcept;

  /*! \brief
    Ordinary copy constructor.

    The representation of the new Generator will be the same as g.

    @satisfies PPL-SPEC-000185

    \param g
    The source generator used to construct the object.
  */
  Generator(const Generator& g);

  /*! \brief
    Copy constructor with given representation.

    @satisfies PPL-SPEC-000185

    \param g
    The source generator used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  Generator(const Generator& g, Representation r);

  /*! \brief
    Copy constructor with given space dimension.

    The representation of the new Generator will be the same as g.

    @satisfies PPL-SPEC-000187

    \param g
    The source generator used to construct the object.
    \param space_dim
    The dimension of the enclosing vector space.
  */
  Generator(const Generator& g, dimension_type space_dim);

  /*! \brief
    Copy constructor with given representation and space dimension.

    @satisfies PPL-SPEC-000187

    \param g
    The source generator used to construct the object.
    \param space_dim
    The dimension of the enclosing vector space.
    \param r
    The sparse or dense storage representation to use.
  */
  Generator(const Generator& g, dimension_type space_dim, Representation r);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000185
  */
  ~Generator();

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-000185

    \param g
    The generator operand.
    \return
    A reference to \p *this after the update.
  */
  Generator& operator=(const Generator& g) &;

  /*! \brief
    Returns the current representation of *this.

    @satisfies PPL-SPEC-000186

    \return
    The current representation of *this.
  */
  Representation representation() const;

  /*! \brief
    Converts *this to the specified representation.

    @satisfies PPL-SPEC-000186

    \param r
    The sparse or dense storage representation to use.
  */
  void set_representation(Representation r);

  /*! \brief
    Returns the maximum space dimension a Generator can handle.

    @satisfies PPL-SPEC-000187

    \return
    The maximum space dimension a Generator can handle.
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns the dimension of the vector space enclosing \p *this.

    @satisfies PPL-SPEC-000187

    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Resizes public coordinates while preserving the hidden epsilon position.

    Retain low coordinates and zero-extend or truncate the tail. Truncation
    may renormalize the stored tuple. A line or ray must retain a nonzero
    direction; use remove_space_dimensions() when collapse is possible. The
    internal _no_ok form omits the final validity assertion.

    @satisfies PPL-SPEC-000187

    \param space_dim
    The dimension of the enclosing vector space.
  */
  void set_space_dimension(dimension_type space_dim);

  /*! \brief
    Swaps the coefficients of the variables \p v1 and \p v2 .

    @satisfies PPL-SPEC-000188

    \param v1
    The first selected variable.
    \param v2
    The second selected variable.
  */
  void swap_space_dimensions(Variable v1, Variable v2);

  /*! \brief
    Removes all the specified dimensions from the generator.

    The space dimension of the variable with the highest space
    dimension in \p vars must be at most the space dimension
    of \p this.

    If all dimensions with nonzero coefficients are removed from a ray or a
    line, it is changed into a point and this method returns \p false .
    Otherwise, it returns \p true .

    @satisfies PPL-SPEC-000189

    \param vars
    The set of space dimensions selected for the operation.
    \return
    If all dimensions with nonzero coefficients are removed from a ray or a
    line, it is changed into a point and this method returns \p false .
    Otherwise, it returns \p true .
  */
  bool remove_space_dimensions(const Variables_Set& vars);

  /*! \brief
    Permutes the space dimensions of the generator.

    \param cycle
    A vector representing a cycle of the permutation according to which the
    space dimensions must be rearranged.

    The \p cycle vector represents a cycle of a permutation of space
    dimensions.
    For example, the permutation
    \f$ \{ x_1 \mapsto x_2, x_2 \mapsto x_3, x_3 \mapsto x_1 \}\f$ can be
    represented by the vector containing \f$ x_1, x_2, x_3 \f$.

    @satisfies PPL-SPEC-000188
  */
  void permute_space_dimensions(const std::vector<Variable>& cycle);

  /*! \brief
    Shift by \p n positions the coefficients of variables, starting from the
    coefficient of \p v.

    This increases the space dimension by \p n.

    @satisfies PPL-SPEC-000188

    \param v
    The value to inspect or modify.
    \param n
    The requested number of space dimensions.
  */
  void shift_space_dimensions(Variable v, dimension_type n);

  /*! \brief The generator type.

    @satisfies PPL-SPEC-000181
  */
  enum Type {
    /*! The generator is a line. */
    LINE,
    /*! The generator is a ray. */
    RAY,
    /*! The generator is a point. */
    POINT,
    /*! The generator is a closure point. */
    CLOSURE_POINT
  };

  /*! \brief
    Returns the generator type of \p *this.

    @satisfies PPL-SPEC-000190

    \return
    The generator type of \p *this.
  */
  Type type() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is a line.

    @satisfies PPL-SPEC-000190

    \return
    <CODE>true</CODE> if and only if \p *this is a line.
  */
  bool is_line() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is a ray.

    @satisfies PPL-SPEC-000190

    \return
    <CODE>true</CODE> if and only if \p *this is a ray.
  */
  bool is_ray() const;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  //! Returns <CODE>true</CODE> if and only if \p *this is a line or a ray.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  /*!
    @satisfies PPL-SPEC-000190 */
  bool is_line_or_ray() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is a point.

    @satisfies PPL-SPEC-000190

    \return
    <CODE>true</CODE> if and only if \p *this is a point.
  */
  bool is_point() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is a closure point.

    @satisfies PPL-SPEC-000190

    \return
    <CODE>true</CODE> if and only if \p *this is a closure point.
  */
  bool is_closure_point() const;

  /*! \brief
    Returns the coefficient of \p v in \p *this.

    \exception std::invalid_argument
    Thrown if the index of \p v is greater than or equal to the
    space dimension of \p *this.

    @satisfies PPL-SPEC-000190

    \param v
    The value to inspect or modify.
    \return
    The coefficient of \p v in \p *this.
  */
  Coefficient_traits::const_reference coefficient(Variable v) const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-000190 */
  Coefficient_traits::const_reference coefficient(Variable v) const && = delete;

  /*! \brief
    If \p *this is either a point or a closure point, returns its divisor.

    \exception std::invalid_argument
    Thrown if \p *this is neither a point nor a closure point.

    @satisfies PPL-SPEC-000190

    \return
    The divisor of the selected object.
  */
  Coefficient_traits::const_reference divisor() const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-000190 */
  Coefficient_traits::const_reference divisor() const && = delete;

  /*! \brief
    Creates both shared zero-dimensional origin descriptors.

    Construct both owned values before publishing either pointer, so a
    failed allocation/construction releases the partial pair. The library
    initialization protocol owns balanced setup/finalization and calling-
    thread storage.
  */
  static void initialize();

  /*! \brief
    Releases the shared included and closure origins and clears their
    pointers.

    Require successful balanced initialization and no remaining use of the
    borrowed constants in their owning thread.
  */
  static void finalize();

  /*! \brief
    Returns the origin of the zero-dimensional space \f$\Rset^0\f$.

    @satisfies PPL-SPEC-000184

    \return
    The origin of the zero-dimensional space \f$\Rset^0\f$.
  */
  static const Generator& zero_dim_point();

  /*! \brief
    Returns, as a closure point,
    the origin of the zero-dimensional space \f$\Rset^0\f$.

    @satisfies PPL-SPEC-000184

    \return
    Returns, as a closure point, the origin of the zero-dimensional space
    \f$\Rset^0\f$.
  */
  static const Generator& zero_dim_closure_point();

  /*! \brief
    Returns a lower bound to the total size in bytes of the memory
    occupied by \p *this.

    @satisfies PPL-SPEC-000194

    \return
    A lower bound to the total size in bytes of the memory occupied by \p
    *this.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000194

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this and \p y
    are equivalent generators.

    Generators having different space dimensions are not equivalent.

    @satisfies PPL-SPEC-000191

    \param y
    The generator operand.
    \return
    <CODE>true</CODE> if and only if \p *this and \p y are equivalent
    generators.
  */
  bool is_equivalent_to(const Generator& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if \p *this is identical to \p y.

    This is faster than is_equivalent_to(), but it may return \c false even
    for equivalent generators.

    @satisfies PPL-SPEC-000191

    \param y
    The generator operand.
    \return
    <CODE>true</CODE> if \p *this is identical to \p y.
  */
  bool is_equal_to(const Generator& y) const;

  /*! \brief
    Checks topology layout, directional nonzeroness and point/divisor
    fields.

    Require live inspectable expression storage. Directional rows must have
    zero divisor and epsilon fields; point kinds require positive divisors
    and the appropriate epsilon sign. The normalization check compares a
    strongly normalized copy through generator equivalence; it does not
    independently certify that every original stored coefficient is
    primitive.

    @satisfies PPL-SPEC-000194

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

  /*! \fn void ascii_dump(std::ostream& s) const
      \brief Exports the complete stored expression and public kind encoding.

      Include epsilon/topology fields needed for compatible reloading.
      Preserve the source and report delivery failure through stream state
      or exceptions. Readable output has a different presentation.

    @satisfies PPL-SPEC-000192
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads stored coefficients, kind and topology from a compatible record.

    A complete valid exported record replaces the descriptor while retaining
    destination storage. A rejected field can leave partially replaced
    expression/kind/topology data; reestablish a valid complete value before
    geometric use.

    @satisfies PPL-SPEC-000192
    @satisfies PPL-SPEC-000193

    \param s
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000185

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Generator& y) noexcept;

  //! The type of the (adapted) internal expression.
  typedef Expression_Hide_Last<Expression_Hide_Inhomo<Linear_Expression> >
  expr_type;
  /*! \brief
    Partial read access to the (adapted) internal expression.

    @satisfies PPL-SPEC-000190

    \return
    The expression of the selected object.
  */
  expr_type expression() const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-000190 */
  expr_type expression() const && = delete;

private:
  /*!
    \brief The possible kinds of Generator objects.

    @satisfies PPL-SPEC-000181
    @satisfies PPL-SPEC-000190
  */
  enum Kind : int {
    LINE_OR_EQUALITY = 0,
    RAY_OR_POINT_OR_INEQUALITY = 1
  };

  //! The linear expression encoding \p *this.
  Linear_Expression expr;

  //! The kind of \p *this.
  Kind kind_;

  //! The topology of \p *this.
  Topology topology_;

  /*! \brief
    Holds (between class initialization and finalization) a pointer to
    the origin of the zero-dimensional space \f$\Rset^0\f$.
  */
  static PPL_TLS const Generator* zero_dim_point_p;

  /*! \brief
    Holds (between class initialization and finalization) a pointer to
    the origin of the zero-dimensional space \f$\Rset^0\f$, as a closure point.
  */
  static PPL_TLS const Generator* zero_dim_closure_point_p;

  /*! \brief
    Builds a generator of type \p type and topology \p topology,
    stealing the coefficients from \p e.

    If the topology is NNC, the last dimension of \p e is used as the epsilon
    coefficient.
  @satisfies PPL-SPEC-000181
  */
  Generator(Linear_Expression& e, Type type, Topology topology);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Constructs the internal descriptor row with the kind, topology and
      affine payload required by its value contract.
    \param e Source descriptor or row system consumed by the tagged transfer
      or recycling operation.
    \param kind Kind of generator being constructed.
    \param topology Selected topological representation.
    @satisfies PPL-SPEC-000181
  */
  #endif
  /* @satisfies PPL-SPEC-000181 */
  Generator(Linear_Expression& e, Kind kind, Topology topology);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Constructs the internal descriptor row with the kind, topology and
      affine payload required by its value contract.
    \param space_dim Ambient dimension of the new descriptor.
    \param kind Kind of generator being constructed.
    \param topology Selected topological representation.
    \param r Selected dense or sparse row representation.
    @satisfies PPL-SPEC-000181
  */
  #endif
  /* @satisfies PPL-SPEC-000181 */
  Generator(dimension_type space_dim, Kind kind, Topology topology,
            Representation r = default_representation);

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this row
    represents a line or an equality.
  @satisfies PPL-SPEC-000181
  */
  bool is_line_or_equality() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this row
    represents a ray, a point or an inequality.
  @satisfies PPL-SPEC-000181
  */
  bool is_ray_or_point_or_inequality() const;

  //! Sets to \p LINE_OR_EQUALITY the kind of \p *this row.
  /* @satisfies PPL-SPEC-000181 */
  void set_is_line_or_equality();

  //! Sets to \p RAY_OR_POINT_OR_INEQUALITY the kind of \p *this row.
  /* @satisfies PPL-SPEC-000181 */
  void set_is_ray_or_point_or_inequality();

  //! \name Flags inspection methods
  //@{
  //! Returns the topological kind of \p *this.
  /* @satisfies PPL-SPEC-000181 */
  Topology topology() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if the topology
    of \p *this row is not necessarily closed.
  @satisfies PPL-SPEC-000181
  */
  bool is_not_necessarily_closed() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if the topology
    of \p *this row is necessarily closed.
  @satisfies PPL-SPEC-000181
  */
  bool is_necessarily_closed() const;
  //@} // Flags inspection methods

  //! \name Flags coercion methods
  //@{

  /*! \brief
    Converts between closed and NNC stored-row layouts.

    Adding a zero epsilon field turns an included closed-layout point into a
    closure point; discarding epsilon turns an NNC point or closure point
    into a closed-layout point. Public coordinates and divisor retain their
    stored values. This internal layout change is not a polyhedron closure
    operation.
  @satisfies PPL-SPEC-000181
  */
  void set_topology(Topology x);

  //! Sets to \p NOT_NECESSARILY_CLOSED the topological kind of \p *this row.
  /* @satisfies PPL-SPEC-000181 */
  void set_not_necessarily_closed();
  //@} // Flags coercion methods

  /*! \brief
    Marks the epsilon dimension as a standard dimension.

    The row topology is changed to <CODE>NECESSARILY_CLOSED</CODE>, and
    the number of space dimensions is increased by 1.
  @satisfies PPL-SPEC-000181
  */
  void mark_as_necessarily_closed();

  /*! \brief
    Marks the last dimension as the epsilon dimension.

    The row topology is changed to <CODE>NOT_NECESSARILY_CLOSED</CODE>, and
    the number of space dimensions is decreased by 1.
  @satisfies PPL-SPEC-000181
  */
  void mark_as_not_necessarily_closed();

  /*! \brief
    Linearly combines \p *this with \p y so that i-th coefficient is 0.

    \param y
    The Generator that will be combined with \p *this object;

    \param i
    The index of the coefficient that has to become \f$0\f$.

    Computes a linear combination of \p *this and \p y having
    the i-th coefficient equal to \f$0\f$. Then it assigns
    the resulting Generator to \p *this and normalizes it.
  */
  void linear_combine(const Generator& y, dimension_type i);

  /*! \brief
    Sets the dimension of the vector space enclosing \p *this to \p
    space_dim .

    Sets the space dimension of the rows in the system to \p space_dim .

    This method is for internal use, it does *not* assert OK() at the end,
    so it can be used for invalid objects.
  @satisfies PPL-SPEC-000187
  */
  void set_space_dimension_no_ok(dimension_type space_dim);

  /*! \brief
    Throw a <CODE>std::invalid_argument</CODE> exception
    containing the appropriate error message.
  */
  void
  throw_dimension_incompatible(const char* method,
                               const char* v_name,
                               Variable v) const;

  /*! \brief
    Throw a <CODE>std::invalid_argument</CODE> exception
    containing the appropriate error message.
  */
  void
  throw_invalid_argument(const char* method, const char* reason) const;

  //! Returns <CODE>true</CODE> if and only if \p *this is not a line.
  /* @satisfies PPL-SPEC-000181 */
  bool is_ray_or_point() const;

  //! Sets the Generator kind to <CODE>LINE_OR_EQUALITY</CODE>.
  /* @satisfies PPL-SPEC-000181 */
  void set_is_line();

  //! Sets the Generator kind to <CODE>RAY_OR_POINT_OR_INEQUALITY</CODE>.
  /* @satisfies PPL-SPEC-000181 */
  void set_is_ray_or_point();

  /*! \brief
    Returns <CODE>true</CODE> if and only if the closure point
    \p *this has the same \e coordinates of the point \p p.

    It is \e assumed that \p *this is a closure point, \p p is a point
    and both topologies and space dimensions agree.
  */
  bool is_matching_closure_point(const Generator& p) const;

  //! Returns the epsilon coefficient. The generator must be NNC.
  /* @satisfies PPL-SPEC-000181 */
  Coefficient_traits::const_reference epsilon_coefficient() const;

  //! Sets the epsilon coefficient to \p n. The generator must be NNC.
  /* @satisfies PPL-SPEC-000181 */
  void set_epsilon_coefficient(Coefficient_traits::const_reference n);

  /*! \brief
    Normalizes the sign of the coefficients so that the first non-zero
    (homogeneous) coefficient of a line-or-equality is positive.
  */
  void sign_normalize();

  /*! \brief
    Strong normalization: ensures that different Generator objects
    represent different hyperplanes or hyperspaces.

    Applies both Generator::normalize() and Generator::sign_normalize().
  @satisfies PPL-SPEC-000181
  */
  void strong_normalize();

  /*! \brief
    A print function, with fancy, more human-friendly output.

    This is used by operator<<().
  */
  void fancy_print(std::ostream& s) const;

  friend class Expression_Adapter<Generator>;
  friend class Linear_System<Generator>;
  friend class Parma_Polyhedra_Library::Scalar_Products;
  friend class Parma_Polyhedra_Library::Topology_Adjusted_Scalar_Product_Sign;
  friend class Parma_Polyhedra_Library::Topology_Adjusted_Scalar_Product_Assign;
  friend class Parma_Polyhedra_Library::Generator_System;
  friend class Parma_Polyhedra_Library::Generator_System_const_iterator;
  // Polyhedron's double-description algorithms jointly update expressions,
  // topology and epsilon coordinates while restoring normalization.
  // Keep that algebra internal instead of exposing partially normalized
  // generator mutation through the public interface.
  friend class Parma_Polyhedra_Library::Polyhedron;
  // This is for access to Linear_Expression in \c insert.
  friend class Parma_Polyhedra_Library::Grid_Generator_System;
  friend class Parma_Polyhedra_Library::MIP_Problem;
  friend class Parma_Polyhedra_Library::Grid;

  friend std::ostream&
  Parma_Polyhedra_Library::IO_Operators::operator<<(std::ostream& s,
                                                    const Generator& g);

  friend int
  compare(const Generator& x, const Generator& y);
};


namespace Parma_Polyhedra_Library {

/*! \brief
  Shorthand for Generator::line(const Linear_Expression& e, Representation
  r).

  \relates Generator
  @satisfies PPL-SPEC-000182

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The line described by the supplied expression and, where applicable,
  divisor.
*/
Generator line(const Linear_Expression& e,
               Representation r = Generator::default_representation);

/*! \brief
  Shorthand for Generator::ray(const Linear_Expression& e, Representation
  r).

  \relates Generator
  @satisfies PPL-SPEC-000182

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The ray described by the supplied expression and, where applicable,
  divisor.
*/
Generator ray(const Linear_Expression& e,
              Representation r = Generator::default_representation);

/*! \brief
  Shorthand for
  Generator::point(const Linear_Expression& e, Coefficient_traits::const_reference d, Representation r).

  \relates Generator

  @satisfies PPL-SPEC-000183

  \param e
  The linear expression operand.
  \param d
  The divisor interpreting the expression coefficients as rational
  coordinates.
  \param r
  The sparse or dense storage representation to use.
  \return
  The point described by the supplied expression and, where applicable,
  divisor.
*/
Generator
point(const Linear_Expression& e = Linear_Expression::zero(),
      Coefficient_traits::const_reference d = Coefficient_one(),
      Representation r = Generator::default_representation);

/*! \brief
  Shorthand for Generator::point(Representation r).

  \relates Generator
  @satisfies PPL-SPEC-000183

  \param r
  The sparse or dense storage representation to use.
  \return
  The point described by the supplied expression and, where applicable,
  divisor.
*/
Generator
point(Representation r);

/*! \brief
  Shorthand for
  Generator::point(const Linear_Expression& e, Representation r).

  \relates Generator

  @satisfies PPL-SPEC-000183

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The point described by the supplied expression and, where applicable,
  divisor.
*/
Generator
point(const Linear_Expression& e, Representation r);

/*! \brief
  Shorthand for
  Generator::closure_point(const Linear_Expression& e, Coefficient_traits::const_reference d, Representation r).

  \relates Generator

  @satisfies PPL-SPEC-000183

  \param e
  The linear expression operand.
  \param d
  The divisor interpreting the expression coefficients as rational
  coordinates.
  \param r
  The sparse or dense storage representation to use.
  \return
  The closure point described by the supplied expression and, where
  applicable, divisor.
*/
Generator
closure_point(const Linear_Expression& e = Linear_Expression::zero(),
              Coefficient_traits::const_reference d = Coefficient_one(),
              Representation r = Generator::default_representation);

/*! \brief
  Shorthand for Generator::closure_point(Representation r).

  \relates Generator
  @satisfies PPL-SPEC-000183

  \param r
  The sparse or dense storage representation to use.
  \return
  The closure point described by the supplied expression and, where
  applicable, divisor.
*/
Generator
closure_point(Representation r);

/*! \brief
  Shorthand for
  Generator::closure_point(const Linear_Expression& e, Representation r).

  \relates Generator

  @satisfies PPL-SPEC-000183

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The closure point described by the supplied expression and, where
  applicable, divisor.
*/
Generator
closure_point(const Linear_Expression& e, Representation r);

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x is equivalent to \p y.

  \relates Generator
  @satisfies PPL-SPEC-000191

  Inequality expressions negate this comparison through C++20 rewriting.

  \param x
  The generator operand.
  \param y
  The generator operand.
  \return
  <CODE>true</CODE> if and only if \p x is equivalent to \p y.
*/
bool operator==(const Generator& x, const Generator& y);

/*! \brief
  Computes the rectilinear (or Manhattan) distance between \p x and \p y.

  \relates Generator
  If the rectilinear distance between \p x and \p y is defined,
  stores an approximation of it into \p r and returns <CODE>true</CODE>;
  returns <CODE>false</CODE> otherwise.

  Admit only same-dimensional point/closure-point pairs; reject other
  kinds or dimension mismatch before modifying output or scratch storage.
  Use each point's own rational divisor, not its numerator vector alone.
  Zero-dimensional admitted pairs give exact zero. Boolean success does not
  imply numerical exactness. Coordinate differences require ROUND_UP or
  ROUND_DOWN, with the selected numerical/FPU/range prerequisites.

  The direction of the approximation is specified by \p dir.

  All computations are performed using variables of type
  <CODE>Checked_Number\<To, Extended_Number_Policy\></CODE>.

  \note
  Distances are \e only defined between generators that are points and/or
  closure points; for rays or lines, \c false is returned.

  \param r
  Receives the computed distance approximation.
  \param x
  The generator operand.
  \param y
  The generator operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  If the rectilinear distance between \p x and \p y is defined, stores an
  approximation of it into \p r and returns <CODE>true</CODE>; returns
  <CODE>false</CODE> otherwise.
*/
template <typename To>
bool rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const Generator& x,
                                 const Generator& y,
                                 Rounding_Dir dir);

/*! \brief
  Computes the rectilinear (or Manhattan) distance between \p x and \p y.

  \relates Generator
  If the rectilinear distance between \p x and \p y is defined,
  stores an approximation of it into \p r and returns <CODE>true</CODE>;
  returns <CODE>false</CODE> otherwise.

  Admit only same-dimensional point/closure-point pairs; reject other
  kinds or dimension mismatch before modifying output or scratch storage.
  Use each point's own rational divisor, not its numerator vector alone.
  Zero-dimensional admitted pairs give exact zero. Boolean success does not
  imply numerical exactness. Coordinate differences require ROUND_UP or
  ROUND_DOWN, with the selected numerical/FPU/range prerequisites.

  The direction of the approximation is specified by \p dir.

  All computations are performed using variables of type
  <CODE>Checked_Number\<Temp, Extended_Number_Policy\></CODE>.

  \note
  Distances are \e only defined between generators that are points and/or
  closure points; for rays or lines, \c false is returned.

  \param r
  Receives the computed distance approximation.
  \param x
  The generator operand.
  \param y
  The generator operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  If the rectilinear distance between \p x and \p y is defined, stores an
  approximation of it into \p r and returns <CODE>true</CODE>; returns
  <CODE>false</CODE> otherwise.
*/
template <typename Temp, typename To>
bool rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const Generator& x,
                                 const Generator& y,
                                 Rounding_Dir dir);

/*! \brief
  Computes the rectilinear (or Manhattan) distance between \p x and \p y.

  \relates Generator
  If the rectilinear distance between \p x and \p y is defined,
  stores an approximation of it into \p r and returns <CODE>true</CODE>;
  returns <CODE>false</CODE> otherwise.

  Admit only same-dimensional point/closure-point pairs; reject other
  kinds or dimension mismatch before modifying output or scratch storage.
  Use each point's own rational divisor, not its numerator vector alone.
  Zero-dimensional admitted pairs give exact zero. Boolean success does not
  imply numerical exactness. Coordinate differences require ROUND_UP or
  ROUND_DOWN, with the selected numerical/FPU/range prerequisites.

  The direction of the approximation is specified by \p dir.

  All computations are performed using the temporary variables
  \p tmp0, \p tmp1 and \p tmp2.

  Scratch objects must be pairwise distinct and independent of the source
  generators. The output must be independent of the sources but may coincide
  with one scratch object. Numerical failure may leave partial output and
  scratch values; it does not establish a successful bound.

  \note
  Distances are \e only defined between generators that are points and/or
  closure points; for rays or lines, \c false is returned.

  \param r
  Receives the computed distance approximation.
  \param x
  The generator operand.
  \param y
  The generator operand.
  \param dir
  The rounding direction and associated checking flags.
  \param tmp0
  Scratch storage for intermediate arithmetic.
  \param tmp1
  Scratch storage for intermediate arithmetic.
  \param tmp2
  Scratch storage for intermediate arithmetic.
  \return
  If the rectilinear distance between \p x and \p y is defined, stores an
  approximation of it into \p r and returns <CODE>true</CODE>; returns
  <CODE>false</CODE> otherwise.
*/
template <typename Temp, typename To>
bool rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const Generator& x,
                                 const Generator& y,
                                 Rounding_Dir dir,
                                 Temp& tmp0,
                                 Temp& tmp1,
                                 Temp& tmp2);

/*! \brief
  Computes the euclidean distance between \p x and \p y.

  \relates Generator
  If the euclidean distance between \p x and \p y is defined,
  stores an approximation of it into \p r and returns <CODE>true</CODE>;
  returns <CODE>false</CODE> otherwise.

  Admit only same-dimensional point/closure-point pairs; reject other
  kinds or dimension mismatch before modifying output or scratch storage.
  Use each point's own rational divisor, not its numerator vector alone.
  Zero-dimensional admitted pairs give exact zero. Boolean success does not
  imply numerical exactness. Coordinate differences require ROUND_UP or
  ROUND_DOWN, with the selected numerical/FPU/range prerequisites.

  The direction of the approximation is specified by \p dir.

  All computations are performed using variables of type
  <CODE>Checked_Number\<To, Extended_Number_Policy\></CODE>.

  \note
  Distances are \e only defined between generators that are points and/or
  closure points; for rays or lines, \c false is returned.

  \param r
  Receives the computed distance approximation.
  \param x
  The generator operand.
  \param y
  The generator operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  If the euclidean distance between \p x and \p y is defined, stores an
  approximation of it into \p r and returns <CODE>true</CODE>; returns
  <CODE>false</CODE> otherwise.
*/
template <typename To>
bool euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                               const Generator& x,
                               const Generator& y,
                               Rounding_Dir dir);

/*! \brief
  Computes the euclidean distance between \p x and \p y.

  \relates Generator
  If the euclidean distance between \p x and \p y is defined,
  stores an approximation of it into \p r and returns <CODE>true</CODE>;
  returns <CODE>false</CODE> otherwise.

  Admit only same-dimensional point/closure-point pairs; reject other
  kinds or dimension mismatch before modifying output or scratch storage.
  Use each point's own rational divisor, not its numerator vector alone.
  Zero-dimensional admitted pairs give exact zero. Boolean success does not
  imply numerical exactness. Coordinate differences require ROUND_UP or
  ROUND_DOWN, with the selected numerical/FPU/range prerequisites.

  The direction of the approximation is specified by \p dir.

  All computations are performed using variables of type
  <CODE>Checked_Number\<Temp, Extended_Number_Policy\></CODE>.

  \note
  Distances are \e only defined between generators that are points and/or
  closure points; for rays or lines, \c false is returned.

  \param r
  Receives the computed distance approximation.
  \param x
  The generator operand.
  \param y
  The generator operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  If the euclidean distance between \p x and \p y is defined, stores an
  approximation of it into \p r and returns <CODE>true</CODE>; returns
  <CODE>false</CODE> otherwise.
*/
template <typename Temp, typename To>
bool euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const Generator& x,
                                 const Generator& y,
                                 Rounding_Dir dir);

/*! \brief
  Computes the euclidean distance between \p x and \p y.

  \relates Generator
  If the euclidean distance between \p x and \p y is defined,
  stores an approximation of it into \p r and returns <CODE>true</CODE>;
  returns <CODE>false</CODE> otherwise.

  Admit only same-dimensional point/closure-point pairs; reject other
  kinds or dimension mismatch before modifying output or scratch storage.
  Use each point's own rational divisor, not its numerator vector alone.
  Zero-dimensional admitted pairs give exact zero. Boolean success does not
  imply numerical exactness. Coordinate differences require ROUND_UP or
  ROUND_DOWN, with the selected numerical/FPU/range prerequisites.

  The direction of the approximation is specified by \p dir.

  All computations are performed using the temporary variables
  \p tmp0, \p tmp1 and \p tmp2.

  Scratch objects must be pairwise distinct and independent of the source
  generators. The output must be independent of the sources but may coincide
  with one scratch object. Numerical failure may leave partial output and
  scratch values; it does not establish a successful bound.

  \note
  Distances are \e only defined between generators that are points and/or
  closure points; for rays or lines, \c false is returned.

  \param r
  Receives the computed distance approximation.
  \param x
  The generator operand.
  \param y
  The generator operand.
  \param dir
  The rounding direction and associated checking flags.
  \param tmp0
  Scratch storage for intermediate arithmetic.
  \param tmp1
  Scratch storage for intermediate arithmetic.
  \param tmp2
  Scratch storage for intermediate arithmetic.
  \return
  If the euclidean distance between \p x and \p y is defined, stores an
  approximation of it into \p r and returns <CODE>true</CODE>; returns
  <CODE>false</CODE> otherwise.
*/
template <typename Temp, typename To>
bool euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                               const Generator& x,
                               const Generator& y,
                               Rounding_Dir dir,
                               Temp& tmp0,
                               Temp& tmp1,
                               Temp& tmp2);

/*! \brief
  Computes the \f$L_\infty\f$ distance between \p x and \p y.

  \relates Generator
  If the \f$L_\infty\f$ distance between \p x and \p y is defined,
  stores an approximation of it into \p r and returns <CODE>true</CODE>;
  returns <CODE>false</CODE> otherwise.

  Admit only same-dimensional point/closure-point pairs; reject other
  kinds or dimension mismatch before modifying output or scratch storage.
  Use each point's own rational divisor, not its numerator vector alone.
  Zero-dimensional admitted pairs give exact zero. Boolean success does not
  imply numerical exactness. Coordinate differences require ROUND_UP or
  ROUND_DOWN, with the selected numerical/FPU/range prerequisites.

  The direction of the approximation is specified by \p dir.

  All computations are performed using variables of type
  <CODE>Checked_Number\<To, Extended_Number_Policy\></CODE>.

  \note
  Distances are \e only defined between generators that are points and/or
  closure points; for rays or lines, \c false is returned.

  \param r
  Receives the computed distance approximation.
  \param x
  The generator operand.
  \param y
  The generator operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  If the \f$L_\infty\f$ distance between \p x and \p y is defined, stores an
  approximation of it into \p r and returns <CODE>true</CODE>; returns
  <CODE>false</CODE> otherwise.
*/
template <typename To>
bool l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                const Generator& x,
                                const Generator& y,
                                Rounding_Dir dir);

/*! \brief
  Computes the \f$L_\infty\f$ distance between \p x and \p y.

  \relates Generator
  If the \f$L_\infty\f$ distance between \p x and \p y is defined,
  stores an approximation of it into \p r and returns <CODE>true</CODE>;
  returns <CODE>false</CODE> otherwise.

  Admit only same-dimensional point/closure-point pairs; reject other
  kinds or dimension mismatch before modifying output or scratch storage.
  Use each point's own rational divisor, not its numerator vector alone.
  Zero-dimensional admitted pairs give exact zero. Boolean success does not
  imply numerical exactness. Coordinate differences require ROUND_UP or
  ROUND_DOWN, with the selected numerical/FPU/range prerequisites.

  The direction of the approximation is specified by \p dir.

  All computations are performed using variables of type
  <CODE>Checked_Number\<Temp, Extended_Number_Policy\></CODE>.

  \note
  Distances are \e only defined between generators that are points and/or
  closure points; for rays or lines, \c false is returned.

  \param r
  Receives the computed distance approximation.
  \param x
  The generator operand.
  \param y
  The generator operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  If the \f$L_\infty\f$ distance between \p x and \p y is defined, stores an
  approximation of it into \p r and returns <CODE>true</CODE>; returns
  <CODE>false</CODE> otherwise.
*/
template <typename Temp, typename To>
bool l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                const Generator& x,
                                const Generator& y,
                                Rounding_Dir dir);

/*! \brief
  Computes the \f$L_\infty\f$ distance between \p x and \p y.

  \relates Generator
  If the \f$L_\infty\f$ distance between \p x and \p y is defined,
  stores an approximation of it into \p r and returns <CODE>true</CODE>;
  returns <CODE>false</CODE> otherwise.

  Admit only same-dimensional point/closure-point pairs; reject other
  kinds or dimension mismatch before modifying output or scratch storage.
  Use each point's own rational divisor, not its numerator vector alone.
  Zero-dimensional admitted pairs give exact zero. Boolean success does not
  imply numerical exactness. Coordinate differences require ROUND_UP or
  ROUND_DOWN, with the selected numerical/FPU/range prerequisites.

  The direction of the approximation is specified by \p dir.

  All computations are performed using the temporary variables
  \p tmp0, \p tmp1 and \p tmp2.

  Scratch objects must be pairwise distinct and independent of the source
  generators. The output must be independent of the sources but may coincide
  with one scratch object. Numerical failure may leave partial output and
  scratch values; it does not establish a successful bound.

  \note
  Distances are \e only defined between generators that are points and/or
  closure points; for rays or lines, \c false is returned.

  \param r
  Receives the computed distance approximation.
  \param x
  The generator operand.
  \param y
  The generator operand.
  \param dir
  The rounding direction and associated checking flags.
  \param tmp0
  Scratch storage for intermediate arithmetic.
  \param tmp1
  Scratch storage for intermediate arithmetic.
  \param tmp2
  Scratch storage for intermediate arithmetic.
  \return
  If the \f$L_\infty\f$ distance between \p x and \p y is defined, stores an
  approximation of it into \p r and returns <CODE>true</CODE>; returns
  <CODE>false</CODE> otherwise.
*/
template <typename Temp, typename To>
bool l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                const Generator& x,
                                const Generator& y,
                                Rounding_Dir dir,
                                Temp& tmp0,
                                Temp& tmp1,
                                Temp& tmp2);

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Generator
  @satisfies PPL-SPEC-000193

  \param s
  The stream to which the representation is written.
  \param t
  The geometric object kind to write.
  \return
  The output stream, after insertion.
*/
std::ostream& operator<<(std::ostream& s, const Generator::Type& t);

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library

#include "Generator_inlines.hh"

#endif // !defined(PPL_GENERATOR_DEFS_HH)

/* Linear_Expression class declaration.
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

#ifndef PPL_LINEAR_EXPRESSION_DEFS_HH
#define PPL_LINEAR_EXPRESSION_DEFS_HH 1

#include "Linear_Expression_types.hh"
#include "Swapping_Vector_types.hh"

#include "Constraint_types.hh"
#include "Generator_types.hh"
#include "Congruence_types.hh"
#include "Grid_Generator_types.hh"
#include "Linear_System_types.hh"
#include "Constraint_System_types.hh"
#include "Congruence_System_types.hh"
#include "Coefficient_types.hh"
#include "Polyhedron_types.hh"
#include "Grid_types.hh"
#include "PIP_Problem_types.hh"
#include "BHRZ03_Certificate_types.hh"
#include "Scalar_Products_types.hh"
#include "MIP_Problem_types.hh"
#include "Box_types.hh"
#include "BD_Shape_types.hh"
#include "Octagonal_Shape_types.hh"
#include "termination_types.hh"

#include "Expression_Adapter_defs.hh"
#include "Expression_Hide_Inhomo_types.hh"
#include "Expression_Hide_Last_types.hh"

#include "Linear_Expression_Interface_defs.hh"
#include "Variable_defs.hh"
#include <cstddef>
#include <type_traits>

namespace Parma_Polyhedra_Library {
namespace Implementation { class Exact_Arithmetic; }


// Put them in the namespace here to declare them friend later.

//! Returns the linear expression \p e1 + \p e2.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e1
  The linear expression operand.
  \param e2
  The linear expression operand.
  \return
  The linear expression \p e1 + \p e2.
*/
Linear_Expression
operator+(const Linear_Expression& e1, const Linear_Expression& e2);

//! Returns the linear expression \p v + \p w.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param v
  The value to inspect or modify.
  \param w
  The other variable in the expression or comparison.
  \return
  The linear expression \p v + \p w.
*/
Linear_Expression
operator+(Variable v, Variable w);

//! Returns the linear expression \p v + \p e.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param v
  The value to inspect or modify.
  \param e
  The linear expression operand.
  \return
  The linear expression \p v + \p e.
*/
Linear_Expression
operator+(Variable v, const Linear_Expression& e);

//! Returns the linear expression \p e + \p v.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e
  The linear expression operand.
  \param v
  The value to inspect or modify.
  \return
  The linear expression \p e + \p v.
*/
Linear_Expression
operator+(const Linear_Expression& e, Variable v);

//! Returns the linear expression \p n + \p e.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param n
  The scalar coefficient used by the operation.
  \param e
  The linear expression operand.
  \return
  The linear expression \p n + \p e.
*/
Linear_Expression
operator+(Coefficient_traits::const_reference n, const Linear_Expression& e);

//! Returns the linear expression \p e + \p n.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e
  The linear expression operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear expression \p e + \p n.
*/
Linear_Expression
operator+(const Linear_Expression& e, Coefficient_traits::const_reference n);

//! Returns the linear expression \p e.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e
  The linear expression operand.
  \return
  The linear expression \p e.
*/
Linear_Expression
operator+(const Linear_Expression& e);

//! Returns the linear expression - \p e.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e
  The linear expression operand.
  \return
  The linear expression - \p e.
*/
Linear_Expression
operator-(const Linear_Expression& e);

//! Returns the linear expression \p e1 - \p e2.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e1
  The linear expression operand.
  \param e2
  The linear expression operand.
  \return
  The linear expression \p e1 - \p e2.
*/
Linear_Expression
operator-(const Linear_Expression& e1, const Linear_Expression& e2);

//! Returns the linear expression \p v - \p w.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param v
  The value to inspect or modify.
  \param w
  The other variable in the expression or comparison.
  \return
  The linear expression \p v - \p w.
*/
Linear_Expression
operator-(Variable v, Variable w);

//! Returns the linear expression \p v - \p e.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param v
  The value to inspect or modify.
  \param e
  The linear expression operand.
  \return
  The linear expression \p v - \p e.
*/
Linear_Expression
operator-(Variable v, const Linear_Expression& e);

//! Returns the linear expression \p e - \p v.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e
  The linear expression operand.
  \param v
  The value to inspect or modify.
  \return
  The linear expression \p e - \p v.
*/
Linear_Expression
operator-(const Linear_Expression& e, Variable v);

//! Returns the linear expression \p n - \p e.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param n
  The scalar coefficient used by the operation.
  \param e
  The linear expression operand.
  \return
  The linear expression \p n - \p e.
*/
Linear_Expression
operator-(Coefficient_traits::const_reference n, const Linear_Expression& e);

//! Returns the linear expression \p e - \p n.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e
  The linear expression operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear expression \p e - \p n.
*/
Linear_Expression
operator-(const Linear_Expression& e, Coefficient_traits::const_reference n);

//! Returns the linear expression \p n * \p e.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000078

  \param n
  The scalar coefficient used by the operation.
  \param e
  The linear expression operand.
  \return
  The linear expression \p n * \p e.
*/
Linear_Expression
operator*(Coefficient_traits::const_reference n, const Linear_Expression& e);

//! Returns the linear expression \p e * \p n.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000078

  \param e
  The linear expression operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear expression \p e * \p n.
*/
Linear_Expression
operator*(const Linear_Expression& e, Coefficient_traits::const_reference n);

//! Returns the linear expression \p e1 + \p e2 and assigns it to \p e1.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e1
  The linear expression operand.
  \param e2
  The linear expression operand.
  \return
  The linear expression \p e1 + \p e2 and assigns it to \p e1.
*/
Linear_Expression&
operator+=(Linear_Expression& e1, const Linear_Expression& e2);

//! Returns the linear expression \p e + \p v and assigns it to \p e.
/*! \relates Linear_Expression
  \exception std::length_error
  Thrown if the space dimension of \p v exceeds
  <CODE>Linear_Expression::max_space_dimension()</CODE>.

  @satisfies PPL-SPEC-000077

  \param e
  The linear expression operand.
  \param v
  The value to inspect or modify.
  \return
  The linear expression \p e + \p v and assigns it to \p e.
*/
Linear_Expression&
operator+=(Linear_Expression& e, Variable v);

//! Returns the linear expression \p e + \p n and assigns it to \p e.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e
  The linear expression operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear expression \p e + \p n and assigns it to \p e.
*/
Linear_Expression&
operator+=(Linear_Expression& e, Coefficient_traits::const_reference n);

//! Returns the linear expression \p e1 - \p e2 and assigns it to \p e1.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e1
  The linear expression operand.
  \param e2
  The linear expression operand.
  \return
  The linear expression \p e1 - \p e2 and assigns it to \p e1.
*/
Linear_Expression&
operator-=(Linear_Expression& e1, const Linear_Expression& e2);

//! Returns the linear expression \p e - \p v and assigns it to \p e.
/*! \relates Linear_Expression
  \exception std::length_error
  Thrown if the space dimension of \p v exceeds
  <CODE>Linear_Expression::max_space_dimension()</CODE>.

  @satisfies PPL-SPEC-000077

  \param e
  The linear expression operand.
  \param v
  The value to inspect or modify.
  \return
  The linear expression \p e - \p v and assigns it to \p e.
*/
Linear_Expression&
operator-=(Linear_Expression& e, Variable v);

//! Returns the linear expression \p e - \p n and assigns it to \p e.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e
  The linear expression operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear expression \p e - \p n and assigns it to \p e.
*/
Linear_Expression&
operator-=(Linear_Expression& e, Coefficient_traits::const_reference n);

/*! \brief
  Returns the linear expression \p n * \p e and assigns it to \p e.

  \p n must not refer to a coefficient stored in \p e.
*/
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000078

  \param e
  The linear expression operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear expression n * e and assigns it to e.
*/
Linear_Expression&
operator*=(Linear_Expression& e, Coefficient_traits::const_reference n);

/*! \brief
  Returns the linear expression \p e / \p n and assigns it to \p e.

  \p n must not refer to a coefficient stored in \p e.
*/
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000078

  \param e
  The linear expression operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear expression e / n and assigns it to e.
*/
Linear_Expression&
operator/=(Linear_Expression& e, Coefficient_traits::const_reference n);

//! Assigns to \p e its own negation.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000077

  \param e
  The linear expression operand.
*/
void
neg_assign(Linear_Expression& e);

/*! \brief
  Returns the linear expression \p e + \p n * \p v and assigns it to \p e.

  \p n must not refer to a coefficient stored in \p e.
*/
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000079

  \param e
  The linear expression operand.
  \param n
  The scalar coefficient used by the operation.
  \param v
  The value to inspect or modify.
  \return
  The linear expression e + n * v and assigns it to e.
*/
Linear_Expression&
add_mul_assign(Linear_Expression& e,
               Coefficient_traits::const_reference n, Variable v);

/*! \brief
  Sums \p e2 multiplied by \p factor into \p e1.

  \p e2 must be distinct from \p e1; \p factor must not refer to a
  coefficient stored in \p e1.
*/
/*! \relates Linear_Expression

  \param e1
  The linear expression operand.
  \param factor
  The factor by which the selected quantity is scaled.
  \param e2
  The linear expression operand.
*/
void add_mul_assign(Linear_Expression& e1,
                    Coefficient_traits::const_reference factor,
                    const Linear_Expression& e2);

/*! \brief
  Subtracts \p e2 multiplied by \p factor from \p e1.

  \p e2 must be distinct from \p e1; \p factor must not refer to a
  coefficient stored in \p e1.
*/
/*! \relates Linear_Expression

  \param e1
  The linear expression operand.
  \param factor
  The factor by which the selected quantity is scaled.
  \param e2
  The linear expression operand.
*/
void sub_mul_assign(Linear_Expression& e1,
                    Coefficient_traits::const_reference factor,
                    const Linear_Expression& e2);

/*! \brief
  Returns the linear expression \p e - \p n * \p v and assigns it to \p e.

  \p n must not refer to a coefficient stored in \p e.
*/
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000079

  \param e
  The linear expression operand.
  \param n
  The scalar coefficient used by the operation.
  \param v
  The value to inspect or modify.
  \return
  The linear expression e - n * v and assigns it to e.
*/
Linear_Expression&
sub_mul_assign(Linear_Expression& e,
               Coefficient_traits::const_reference n, Variable v);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! The basic comparison function.
/*! \relates Linear_Expression

  \returns -1 or -2 if x is less than y, 0 if they are equal, and 1 or 2
           if x is greater than y. The absolute value of the result is 1 if
           only the inhomogeneous terms differ, and 2 otherwise.

  The order is lexicographic. It compares homogeneous coefficients,
  starting from Variable(0), and then compares the inhomogeneous
  terms.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
int compare(const Linear_Expression& x, const Linear_Expression& y);

namespace IO_Operators {

//! Output operator.
/*! \relates Parma_Polyhedra_Library::Linear_Expression
  @satisfies PPL-SPEC-000084

  \param s
  The stream to which the representation is written.
  \param e
  The linear expression operand.
  \return
  The output stream, after insertion.
*/
std::ostream& operator<<(std::ostream& s, const Linear_Expression& e);

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library

//! A linear expression.
/*! \ingroup PPL_CXX_interface
  An object of the class Linear_Expression represents the linear expression
  \f[
    \sum_{i=0}^{n-1} a_i x_i + b
  \f]
  where \f$n\f$ is the dimension of the vector space,
  each \f$a_i\f$ is the integer coefficient
  of the \f$i\f$-th variable \f$x_i\f$
  and \f$b\f$ is the integer for the inhomogeneous term.

  \par How to build a linear expression.
  Linear expressions are the basic blocks for defining
  both constraints (i.e., linear equalities or inequalities)
  and generators (i.e., lines, rays, points and closure points).
  A full set of functions is defined to provide a convenient interface
  for building complex linear expressions starting from simpler ones
  and from objects of the classes Variable and Coefficient:
  available operators include unary negation,
  binary addition and subtraction,
  as well as multiplication by a Coefficient.
  The space dimension of a linear expression is defined as the maximum
  space dimension of the arguments used to build it:
  in particular, the space dimension of a Variable <CODE>x</CODE>
  is defined as <CODE>x.id()+1</CODE>,
  whereas all the objects of the class Coefficient have space dimension zero.

  \par Coefficient references and aliasing
  Coefficient references returned by this class are borrowed. They remain
  valid until the expression is modified or destroyed; changing its
  representation or space dimension may also invalidate them.
  Scalar multipliers and divisors passed to mutating operations must not
  refer to coefficients stored in the expression being modified. Explicit
  linear combinations also require a distinct source expression.
  These preconditions are checked in assertion-enabled builds.
  Ordinary expression addition and subtraction assignments permit both
  operands to be the same expression.

  When a multiplier comes from the expression being modified, first copy
  it into an independent Coefficient:
  \code
  const Coefficient factor(e.coefficient(x));
  e *= factor;
  \endcode
  Independent coefficients, including references obtained from a distinct
  source expression that remains unchanged, need no such copy.

  \par Example
  The following code builds the linear expression \f$4x - 2y - z + 14\f$,
  having space dimension \f$3\f$:
  \code
  Linear_Expression e = 4*x - 2*y - z + 14;
  \endcode
  Another way to build the same linear expression is:
  \code
  Linear_Expression e1 = 4*x;
  Linear_Expression e2 = 2*y;
  Linear_Expression e3 = z;
  Linear_Expression e = Linear_Expression(14);
  e += e1 - e2 - e3;
  \endcode
  Note that \p e1, \p e2 and \p e3 have space dimension 1, 2 and 3,
  respectively; also, in the fourth line of code, \p e is created
  with space dimension zero and then extended to space dimension 3
  in the fifth line.
  @satisfies PPL-SPEC-000071
*/
class Parma_Polyhedra_Library::Linear_Expression {
public:
  static constexpr Representation default_representation = SPARSE;

  //! Default constructor: returns a copy of Linear_Expression::zero().
  /*!
    @satisfies PPL-SPEC-000072

    \param r
    The sparse or dense storage representation to use.
  */
  explicit Linear_Expression(Representation r = default_representation);

  /*! \brief Ordinary copy constructor.
    \note
    The new expression will have the same representation as \p e
    (not necessarily the default_representation).

    @satisfies PPL-SPEC-000072

    \param e
    The source linear expression used to construct the object.
  */
  Linear_Expression(const Linear_Expression& e);

  // Internal transfer; destroy or restore the donor before descriptor use.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Constructs an independent affine expression owner through the
      specified copy/value interface.
    \param e Source descriptor or row system consumed by the tagged transfer
      or recycling operation.
    @satisfies PPL-SPEC-000073
  */
  #endif
  /* @satisfies PPL-SPEC-000073 */
  Linear_Expression(Linear_Expression& e,
                    const Container_Transfer_Tag&) noexcept;

  //! Copy constructor that takes also a Representation.
  /*!
    @satisfies PPL-SPEC-000072

    \param e
    The source linear expression used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  Linear_Expression(const Linear_Expression& e, Representation r);

  // Queried by expression adapters.
  typedef const Linear_Expression& const_reference;
  typedef Linear_Expression raw_type;

  /*! \brief Copy constructor from a linear expression adapter.
    \note
    The new expression will have the same representation as \p e
    (not necessarily the default_representation).

    @satisfies PPL-SPEC-000072

    \param e
    The source expression adapter used to construct the object.
  */
  template <Expression_Adapter_Source LE_Adapter>
  explicit Linear_Expression(
    const LE_Adapter& e,
    Implementation::Expression_Adapter_Constructor_Argument<LE_Adapter>
      = nullptr);

  /*! \brief Copy constructor from a linear expression adapter that takes a
    Representation.

    @satisfies PPL-SPEC-000072

    \param e
    The source expression adapter used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  template <Expression_Adapter_Source LE_Adapter>
  Linear_Expression(
    const LE_Adapter& e, Representation r,
    Implementation::Expression_Adapter_Constructor_Argument<LE_Adapter>
      = nullptr);

  /*! \brief
    Copy constructor from a linear expression adapter that takes a
    space dimension.
    \note
    The new expression will have the same representation as \p e
    (not necessarily default_representation).

    @satisfies PPL-SPEC-000072

    \param e
    The source expression adapter used to construct the object.
    \param space_dim
    The dimension of the enclosing vector space.
  */
  template <Expression_Adapter_Source LE_Adapter>
  explicit Linear_Expression(
    const LE_Adapter& e, dimension_type space_dim,
    Implementation::Expression_Adapter_Constructor_Argument<LE_Adapter>
      = nullptr);

  /*! \brief
    Copy constructor from a linear expression adapter that takes a
    space dimension and a Representation.

    @satisfies PPL-SPEC-000072

    \param e
    The source expression adapter used to construct the object.
    \param space_dim
    The dimension of the enclosing vector space.
    \param r
    The sparse or dense storage representation to use.
  */
  template <Expression_Adapter_Source LE_Adapter>
  Linear_Expression(
    const LE_Adapter& e, dimension_type space_dim, Representation r,
    Implementation::Expression_Adapter_Constructor_Argument<LE_Adapter>
      = nullptr);

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-000073

    \param e
    The linear expression operand.
    \return
    A reference to \p *this after the update.
  */
  Linear_Expression& operator=(const Linear_Expression& e) &;

  //! Destructor.
  /*!
    @satisfies PPL-SPEC-000073 */
  ~Linear_Expression();

  /*! \brief
    Builds the linear expression corresponding
    to the inhomogeneous term \p n.

    @satisfies PPL-SPEC-000072

    \param n
    The scalar coefficient used by the operation.
    \param r
    The sparse or dense storage representation to use.
  */
  explicit Linear_Expression(Coefficient_traits::const_reference n,
                             Representation r = default_representation);

  //! Builds the linear expression corresponding to the variable \p v.
  /*!
    \exception std::length_error
    Thrown if the space dimension of \p v exceeds
    <CODE>Linear_Expression::max_space_dimension()</CODE>.

    @satisfies PPL-SPEC-000072

    \param v
    The value to inspect or modify.
    \param r
    The sparse or dense storage representation to use.
  */
  Linear_Expression(Variable v, Representation r = default_representation);

  //! Returns the current representation of *this.
  /*!
    @satisfies PPL-SPEC-000074

    \return
    The current representation of *this.
  */
  Representation representation() const;

  //! Converts *this to the specified representation.
  /*!
    @satisfies PPL-SPEC-000074

    \param r
    The sparse or dense storage representation to use.
  */
  void set_representation(Representation r);

  /*! \brief Invokes visitor once with a concrete borrowed coefficient view.

    Dispatches on storage representation once. The callback must accept both
    dense and sparse views and return the same type for both. Traversal and
    iterator copies allocate no memory. The expression must outlive any
    returned borrow and must not be mutated while it is used.
    @satisfies PPL-SPEC-000081

    \param visitor
    The callable invoked for each selected coefficient.
    \return
    The result returned by the visitor for the borrowed coefficient view.
  */
  template <typename Visitor>
  decltype(auto) visit_nonzero_coefficients(Visitor&& visitor) const &;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Visits the borrowed nonzero homogeneous coefficients with their
      exact variable identities.
    \tparam Visitor Admitted Visitor type used by the selected operation.
    \param visitor Callback receiving each nonzero coefficient and its
      variable.
    \return Value of the specified query or construction.
    @satisfies PPL-SPEC-001567
  */
  #endif
  /* @satisfies PPL-SPEC-001567 */
  template <typename Visitor>
  decltype(auto) visit_nonzero_coefficients(Visitor&& visitor) const && = delete;

  /*! \brief A const iterator on nonzero homogeneous coefficients.

    These iterators are invalidated by operations that modify the expression.
    @satisfies PPL-SPEC-000081
  */
  class const_iterator {
  private:
  public:
    typedef std::bidirectional_iterator_tag iterator_category;
    typedef const Coefficient value_type;
    typedef std::ptrdiff_t difference_type;
    typedef value_type* pointer;
    typedef Coefficient_traits::const_reference reference;

    //! Constructs an invalid const_iterator.
    /*!
      This constructor takes \f$O(1)\f$ time.

      @satisfies PPL-SPEC-000081
    */
    explicit const_iterator();

    //! The copy constructor.
    /*!
      \param i
      The %iterator that will be copied.

      This constructor takes \f$O(1)\f$ time.

      @satisfies PPL-SPEC-000081
    */
    const_iterator(const const_iterator& i);

    /*!
      @satisfies PPL-SPEC-000081 */
    ~const_iterator();

    /*! \brief
      Swaps \p i with \p *this.

      \param i
      The %iterator that will be swapped with \p *this.

      This method takes \f$O(1)\f$ time.

      @satisfies PPL-SPEC-000081
    */
    void m_swap(const_iterator& i) noexcept;

    /*! \brief
      Assigns \p i to *this .

      \param i
      The %iterator that will be assigned into *this.

      This method takes \f$O(1)\f$ time.

      @satisfies PPL-SPEC-000081

      \return
      A reference to \p *this after the update.
    */
    const_iterator& operator=(const const_iterator& i) &;

    /*! \brief
      Navigates to the next nonzero coefficient.

      This method takes \f$O(n)\f$ time for dense expressions, and
      \f$O(1)\f$ time for sparse expressions.

      @satisfies PPL-SPEC-000081

      \return
      A reference to the updated iterator.
    */
    const_iterator& operator++() &;

    /*! \brief
      Navigates to the previous nonzero coefficient.

      This method takes \f$O(n)\f$ time for dense expressions, and
      \f$O(1)\f$ time for sparse expressions.

      @satisfies PPL-SPEC-000081

      \return
      A reference to the updated iterator.
    */
    const_iterator& operator--() &;

    //! Returns the current element.
    /*!
      @satisfies PPL-SPEC-000081

      \return
      The current element.
    */
    reference operator*() const;

    //! Returns the variable of the coefficient pointed to by \c *this.
    /*!
      \returns the variable of the coefficient pointed to by \c *this.

      @satisfies PPL-SPEC-000081
    */
    Variable variable() const;

    //! Returns the index of the coefficient pointed to by \c *this.
    /*!
      @satisfies PPL-SPEC-000081

      \return
      The index of the coefficient pointed to by \c *this.
    */
    dimension_type index() const;

    /*! \brief
      Compares \p *this with \p i.

      \param i
      The %iterator that will be compared with *this.

      @satisfies PPL-SPEC-000081

      \return
      \c true if the operands compare equal; \c false otherwise.
    */
    bool operator==(const const_iterator& i) const;

    //! Compares \p *this with \p i .
    /*!
      \param i
      The %iterator that will be compared with *this.

      @satisfies PPL-SPEC-000081

      \return
      \c true if the operands compare unequal; \c false otherwise.
    */
    bool operator!=(const const_iterator& i) const;

  private:
    /*! \brief
      Constructor from a const_iterator_interface*.

      The new object takes ownership of the dynamic object.
    */
    const_iterator(Linear_Expression_Interface::const_iterator_interface* i);

    Linear_Expression_Interface::const_iterator_interface* itr;

    friend class Linear_Expression;
  };

  /*! \brief
    Returns an iterator that points to the first nonzero coefficient in the
    expression.

    \return
    An iterator that points to the first nonzero coefficient in the
    expression.
  */
  /*!
    @satisfies PPL-SPEC-000081 */
  const_iterator begin() const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-001627 */
  const_iterator begin() const && = delete;

  //! Returns the past-the-end iterator for the nonzero homogeneous coefficients.
  /*!
    @satisfies PPL-SPEC-000081

    \return
    The past-the-end iterator for the nonzero homogeneous coefficients.
  */
  const_iterator end() const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-001627 */
  const_iterator end() const && = delete;

  /*! \brief
    Returns an iterator that points to the first nonzero coefficient of a
    variable bigger than or equal to v.

    \param v
    The value to inspect or modify.
    \return
    An iterator that points to the first nonzero coefficient of a variable
    bigger than or equal to v.
  */
  /*!
    @satisfies PPL-SPEC-000081 */
  const_iterator lower_bound(Variable v) const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-001627 */
  const_iterator lower_bound(Variable v) const && = delete;

  //! Returns the maximum space dimension a Linear_Expression can handle.
  /*!
    @satisfies PPL-SPEC-000075

    \return
    The maximum space dimension a Linear_Expression can handle.
  */
  static dimension_type max_space_dimension();

  //! Returns the dimension of the vector space enclosing \p *this.
  /*!
    @satisfies PPL-SPEC-000075

    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  //! Sets the dimension of the vector space enclosing \p *this to \p n .
  /*!
    @satisfies PPL-SPEC-000075

    \param n
    The requested number of space dimensions.
  */
  void set_space_dimension(dimension_type n);

  /*! \brief
    Returns the coefficient of \p v in \p *this.

    A returned reference is borrowed and remains valid until \p *this is
    modified or destroyed.

    @satisfies PPL-SPEC-000076

    \param v
    The value to inspect or modify.
    \return
    The coefficient of \p v in \p *this.
  */
  Coefficient_traits::const_reference coefficient(Variable v) const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-001622 */
  Coefficient_traits::const_reference coefficient(Variable v) const && = delete;

  /*! \brief
    Sets the coefficient of \p v in \p *this to \p n.

    @satisfies PPL-SPEC-000076

    \param v
    The value to inspect or modify.
    \param n
    The scalar coefficient used by the operation.
  */
  void set_coefficient(Variable v,
                       Coefficient_traits::const_reference n);

  /*! \brief
    Returns the inhomogeneous term of \p *this.

    A returned reference is borrowed and remains valid until \p *this is
    modified or destroyed.
  */
  /*!
    @satisfies PPL-SPEC-000076

    \return
    The inhomogeneous term of *this.
  */
  Coefficient_traits::const_reference inhomogeneous_term() const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-001622 */
  Coefficient_traits::const_reference inhomogeneous_term() const && = delete;

  //! Sets the inhomogeneous term of \p *this to \p n.
  /*!
    @satisfies PPL-SPEC-000076

    \param n
    The scalar coefficient used by the operation.
  */
  void set_inhomogeneous_term(Coefficient_traits::const_reference n);

  /*! \brief
    Linearly combines \p *this with \p y so that the coefficient of \p v is
    0.

    \param y
    The expression that will be combined with \p *this object;

    \param v
    The variable whose coefficient has to become \f$0\f$.

    Computes a linear combination of \p *this and \p y having
    the coefficient of variable \p v equal to \f$0\f$. Then it assigns
    the resulting expression to \p *this.

    \p y must be distinct from \p *this and have the same space dimension.
    The variable \p v must be in that space, and its coefficient must be
    nonzero in both expressions.

    @satisfies PPL-SPEC-000079
  */
  void linear_combine(const Linear_Expression& y, Variable v);

  /*! \brief
    Equivalent to <CODE>*this = *this * c1 + y * c2</CODE>, but assumes that
    c1 and c2 are not 0.

    \p y must be distinct from \p *this; c1 and c2 must not refer to
    coefficients stored in \p *this. The result has the maximum input space
    dimension.

    @satisfies PPL-SPEC-000079

    \param y
    The linear expression operand.
    \param c1
    The coefficient multiplying the first operand.
    \param c2
    The coefficient multiplying the second operand.
  */
  void linear_combine(const Linear_Expression& y,
                      Coefficient_traits::const_reference c1,
                      Coefficient_traits::const_reference c2);

  /*! \brief
    Equivalent to <CODE>*this = *this * c1 + y * c2</CODE>. c1 and c2 may be
    0.

    \p y must be distinct from \p *this; c1 and c2 must not refer to
    coefficients stored in \p *this. The result has the maximum input space
    dimension.

    @satisfies PPL-SPEC-000079

    \param y
    The linear expression operand.
    \param c1
    The coefficient multiplying the first operand.
    \param c2
    The coefficient multiplying the second operand.
  */
  void linear_combine_lax(const Linear_Expression& y,
                          Coefficient_traits::const_reference c1,
                          Coefficient_traits::const_reference c2);

  /*! \brief
    Swaps the coefficients of the variables \p v1 and \p v2 .

    @satisfies PPL-SPEC-000082

    \param v1
    The first selected variable.
    \param v2
    The second selected variable.
  */
  void swap_space_dimensions(Variable v1, Variable v2);

  /*! \brief
    Removes all the specified dimensions from the expression.

    The space dimension of the variable with the highest space
    dimension in \p vars must be at most the space dimension
    of \p this.

    @satisfies PPL-SPEC-000082

    \param vars
    The set of space dimensions selected for the operation.
  */
  void remove_space_dimensions(const Variables_Set& vars);

  /*! \brief
    Shift by \p n positions the coefficients of variables, starting from the
    coefficient of \p v.

    This increases the space dimension by \p n.

    @satisfies PPL-SPEC-000082

    \param v
    The value to inspect or modify.
    \param n
    The requested number of space dimensions.
  */
  void shift_space_dimensions(Variable v, dimension_type n);

  //! Permutes the space dimensions of the expression.
  /*!
    \param cycle
    A vector representing a cycle of the permutation according to which the
    space dimensions must be rearranged.

    The \p cycle vector represents a cycle of a permutation of space
    dimensions.
    For example, the permutation
    \f$ \{ x_1 \mapsto x_2, x_2 \mapsto x_3, x_3 \mapsto x_1 \}\f$ can be
    represented by the vector containing \f$ x_1, x_2, x_3 \f$.

    @satisfies PPL-SPEC-000082
  */
  void permute_space_dimensions(const std::vector<Variable>& cycle);

  //! Returns <CODE>true</CODE> if and only if \p *this is \f$0\f$.
  /*!
    @satisfies PPL-SPEC-000076

    \return
    <CODE>true</CODE> if and only if \p *this is \f$0\f$.
  */
  bool is_zero() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if all the homogeneous
    terms of \p *this are \f$0\f$.

    @satisfies PPL-SPEC-000076

    \return
    <CODE>true</CODE> if and only if all the homogeneous terms of \p *this
    are \f$0\f$.
  */
  bool all_homogeneous_terms_are_zero() const;

  //! Initializes the class.
  static void initialize();

  /*! \brief
    Deletes the shared zero expression and clears its borrowed-constant
    pointer.

    Require balanced successful class initialization and no remaining uses
    of the zero expression in its owning thread.
  */
  static void finalize();

  //! Returns the (zero-dimension space) constant 0.
  /*!
    @satisfies PPL-SPEC-000071

    \return
    The (zero-dimension space) constant 0.
  */
  static const Linear_Expression& zero();

  /*! \brief
    Returns a lower bound to the total size in bytes of the memory
    occupied by \p *this.

    @satisfies PPL-SPEC-000085

    \return
    A lower bound to the total size in bytes of the memory occupied by \p
    *this.
  */
  memory_size_type total_memory_in_bytes() const;

  //! Returns the size in bytes of the memory managed by \p *this.
  /*!
    @satisfies PPL-SPEC-000085

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  //! Checks if all the invariants are satisfied.
  /*!
    @satisfies PPL-SPEC-000085

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

  PPL_OUTPUT_DECLARATIONS

  /*! @fn void Linear_Expression::ascii_dump() const
    @satisfies PPL-SPEC-000083 Writes the reloadable form to standard error.
  */
  /*! @fn void Linear_Expression::print() const
    @satisfies PPL-SPEC-000084 Displays the affine expression on standard error.
  */

  /*! \brief
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly.
    Returns <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.

    @satisfies PPL-SPEC-000083

    \param s
    The stream from which the representation is read.
    \return
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly. Returns
    <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000073

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Linear_Expression& y) noexcept;

  //! Copy constructor with a specified space dimension.
  /*!
    @satisfies PPL-SPEC-000072

    \param e
    The source linear expression used to construct the object.
    \param space_dim
    The dimension of the enclosing vector space.
  */
  Linear_Expression(const Linear_Expression& e, dimension_type space_dim);

  //! Copy constructor with a specified space dimension and representation.
  /*!
    @satisfies PPL-SPEC-000072

    \param e
    The source linear expression used to construct the object.
    \param space_dim
    The dimension of the enclosing vector space.
    \param r
    The sparse or dense storage representation to use.
  */
  Linear_Expression(const Linear_Expression& e, dimension_type space_dim,
                    Representation r);

  /*! \brief
    Returns \p true if *this is equal to \p x.

    Note that (*this == x) has a completely different meaning.
  */
  /*!
    @satisfies PPL-SPEC-000076

    \param x
    The linear expression operand.
    \return
    True if *this is equal to x.
  */
  bool is_equal_to(const Linear_Expression& x) const;

  /*! \brief
    Normalizes the modulo of the coefficients and of the inhomogeneous term
    so that they are mutually prime.
  */
  /*!
    Computes the Greatest Common Divisor (GCD) among the coefficients
    and the inhomogeneous term and normalizes them by the GCD itself.

    @satisfies PPL-SPEC-000080
  */
  void normalize();

  /*! \brief
    Ensures that the first nonzero homogeneous coefficient is positive, by
    negating the row if necessary.
  */
  /*!
    @satisfies PPL-SPEC-000080 */
  void sign_normalize();

  /*! \brief
    Returns <CODE>true</CODE> if the coefficient of each variable in
    \p vars[i] is \f$0\f$.

    @satisfies PPL-SPEC-000076

    \param vars
    The set of space dimensions selected for the operation.
    \return
    <CODE>true</CODE> if the coefficient of each variable in \p vars[i] is
    \f$0\f$.
  */
  bool all_zeroes(const Variables_Set& vars) const;

private:
  /*! \brief
    Holds (between class initialization and finalization) a pointer to
    the (zero-dimension space) constant 0.
  */
  static PPL_TLS const Linear_Expression* zero_p;

  Linear_Expression_Interface* impl;

  //! Implementation sizing constructor.
  /*!
    The bool parameter is just to avoid problems with
    the constructor Linear_Expression(Coefficient_traits::const_reference n).
  */
  Linear_Expression(dimension_type space_dim, bool,
                    Representation r = default_representation);

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  //! Returns the i-th coefficient.
  /* @satisfies PPL-SPEC-001624 */
  Coefficient_traits::const_reference get(dimension_type i) const;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  //! Sets the i-th coefficient to n.
  /* @satisfies PPL-SPEC-001624 */
  void set(dimension_type i, Coefficient_traits::const_reference n);

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  //! Returns the coefficient of v.
  /* @satisfies PPL-SPEC-001624 */
  Coefficient_traits::const_reference get(Variable v) const;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  //! Sets the coefficient of v to n.
  /* @satisfies PPL-SPEC-001624 */
  void set(Variable v, Coefficient_traits::const_reference n);

  /*! \brief
    Returns <CODE>true</CODE> if (*this)[i] is \f$0\f$, for each i in
    [start, end).
  @satisfies PPL-SPEC-001624
  */
  bool all_zeroes(dimension_type start, dimension_type end) const;

  /*! \brief
    Returns the number of zero coefficient in [start, end).
  @satisfies PPL-SPEC-001624
  */
  dimension_type num_zeroes(dimension_type start, dimension_type end) const;

  /*! \brief
    Returns the gcd of the nonzero coefficients in [start,end). If all the
    coefficients in this range are 0 returns 0.
  @satisfies PPL-SPEC-001624
  */
  Coefficient gcd(dimension_type start, dimension_type end) const;

  /*! \brief
    Divides the raw coefficient window [start,end) exactly by c.

    c must be nonzero and divide every selected coefficient, and must not
    refer to a coefficient stored in *this. The window must fit the
    expression; dimension and coefficients outside it are preserved.
  @satisfies PPL-SPEC-001625
  */
  void exact_div_assign(Coefficient_traits::const_reference c,
                        dimension_type start, dimension_type end);

  /*! \brief
    Linearly combines \p *this with \p y so that the coefficient of \p v is
    0.

    \param y
    The expression that will be combined with \p *this object;

    \param i
    The index of the coefficient that has to become \f$0\f$.

    Computes a linear combination of \p *this and \p y having
    the i-th coefficient equal to \f$0\f$. Then it assigns
    the resulting expression to \p *this.

    \p y must be distinct from \p *this and have the same space dimension.
  @satisfies PPL-SPEC-001625
  */
  void linear_combine(const Linear_Expression& y, dimension_type i);

  /*! \brief
    Equivalent to <CODE>(*this)[i] = (*this)[i] * c1 + y[i] * c2</CODE>, for
    each i in [start, end).

    It assumes that c1 and c2 are nonzero. \p y must be distinct from \p
    *this; c1 and c2 must not refer to coefficients stored in \p *this. The
    range must fit both expressions; neither space dimension changes.
  @satisfies PPL-SPEC-001625
  */
  void linear_combine(const Linear_Expression& y,
                      Coefficient_traits::const_reference c1,
                      Coefficient_traits::const_reference c2,
                      dimension_type start, dimension_type end);

  /*! \brief
    Equivalent to <CODE>(*this)[i] = (*this)[i] * c1 + y[i] * c2</CODE>, for
    each i in [start, end). c1 and c2 may be zero.

    \p y must be distinct from \p *this; c1 and c2 must not refer to
    coefficients stored in \p *this. The range must fit both expressions;
    neither space dimension changes.
  @satisfies PPL-SPEC-001625
  */
  void linear_combine_lax(const Linear_Expression& y,
                          Coefficient_traits::const_reference c1,
                          Coefficient_traits::const_reference c2,
                          dimension_type start, dimension_type end);

  /*! \brief
    Equivalent to <CODE>(*this)[i] *= n</CODE>, for each i in [start, end).

    \p n must not refer to a coefficient stored in \p *this.
  @satisfies PPL-SPEC-001625
  */
  void mul_assign(Coefficient_traits::const_reference n,
                  dimension_type start, dimension_type end);

  /*! \brief
    Returns the index of the last nonzero element, or 0 if there are no
    nonzero elements.
  @satisfies PPL-SPEC-001624
  */
  dimension_type last_nonzero() const;

  /*! \brief
    Returns the index of the last nonzero element in [first,last), or last
    if there are no nonzero elements.
  @satisfies PPL-SPEC-001624
  */
  dimension_type last_nonzero(dimension_type first, dimension_type last) const;

  /*! \brief
    Returns the index of the first nonzero element, or \p last if there are
    no nonzero elements, considering only elements in [first,last).
  @satisfies PPL-SPEC-001624
  */
  dimension_type first_nonzero(dimension_type first, dimension_type last) const;

  /*! \brief
    Returns <CODE>true</CODE> if all coefficients in [start,end),
    except those corresponding to variables in \p vars, are zero.
  @satisfies PPL-SPEC-001624
  */
  bool all_zeroes_except(const Variables_Set& vars,
                         dimension_type start, dimension_type end) const;

  /*! \brief
    Sets results to the sum of (*this)[i]*y[i], for each i.

    @satisfies PPL-SPEC-000567 Computes the exact sum or sign over the admitted coefficient range.
  */
  void scalar_product_assign(Coefficient& result,
                             const Linear_Expression& y) const;

  /*! \brief
    Sets results to the sum of (*this)[i]*y[i], for each i in [start,end).

    @satisfies PPL-SPEC-000567 Computes the exact sum or sign over the admitted coefficient range.
  */
  void scalar_product_assign(Coefficient& result, const Linear_Expression& y,
                             dimension_type start, dimension_type end) const;

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  // Projective geometric rows only. Evaluate a complete exact combination
  // and cancel its positive common factor when admission requires it.
  // A proved-safe direct operation may leave normalization to the caller.
  // This must not rescale a numeric expression or an integer-lattice period.
  // @satisfies PPL-SPEC-001316
  void linear_combine_geometric(const Linear_Expression& other,
                                  const Implementation::Exact_Arithmetic& left,
                                  const Implementation::Exact_Arithmetic& right);

  // Read the admitted coefficient window without admitting its working sum.
  // Used by friends which reduce rational values or compare before storage.
  void scalar_product_exact(Implementation::Exact_Arithmetic& result,
                             const Linear_Expression& other,
                             dimension_type start, dimension_type end) const;
#endif

  //! Removes from the set x all the indexes of nonzero elements of *this.
  /* @satisfies PPL-SPEC-001624 */
  void has_a_free_dimension_helper(std::set<dimension_type>& x) const;

  //! Returns \p true if (*this)[i] is equal to x[i], for each i in [start,end).
  /* @satisfies PPL-SPEC-001626 */
  bool is_equal_to(const Linear_Expression& x,
                   dimension_type start, dimension_type end) const;

  /*! \brief
    Returns \p true if (*this)[i]*c1 is equal to x[i]*c2, for each i in
    [start,end).
  @satisfies PPL-SPEC-001626
  */
  bool is_equal_to(const Linear_Expression& x,
                   Coefficient_traits::const_reference c1,
                   Coefficient_traits::const_reference c2,
                   dimension_type start, dimension_type end) const;

  //! Sets \p r to a copy of the row that implements \p *this.
  /* @satisfies PPL-SPEC-001628 */
  void get_row(Dense_Row& r) const;

  //! Sets \p r to a copy of the row that implements \p *this.
  /* @satisfies PPL-SPEC-001628 */
  void get_row(Sparse_Row& r) const;

  /*! \brief
    Returns \p true if there is a variable from index \p first (included)
    to index \p last (excluded) whose coefficient is nonzero in both
    \p *this and \p x.
  @satisfies PPL-SPEC-001626
  */
  bool have_a_common_variable(const Linear_Expression& x,
                              Variable first, Variable last) const;

  /*! \brief
    Negates the elements from index \p first (included)
    to index \p last (excluded).
  @satisfies PPL-SPEC-001623
  */
  void negate(dimension_type first, dimension_type last);

  template <typename Row>
  friend class Linear_Expression_Impl;

  // NOTE: The following classes are friends of Linear_Expression in order
  // to access its private methods.
  // Since they are *not* friend of Linear_Expression_Impl, they can only
  // access its public methods so they cannot break the class invariant of
  // Linear_Expression_Impl.
  friend class Grid;
  friend class Congruence;
  friend class Polyhedron;
  friend class PIP_Tree_Node;
  friend class Grid_Generator;
  friend class Generator;
  friend class Constraint;
  friend class Constraint_System;
  friend class PIP_Problem;
  friend class BHRZ03_Certificate;
  friend class Scalar_Products;
  friend class MIP_Problem;
  friend class Box_Helpers;
  friend class Congruence_System;
  friend class BD_Shape_Helpers;
  friend class Octagonal_Shape_Helper;
  friend class Termination_Helpers;
  template <typename T>
  friend class BD_Shape;
  template <typename T>
  friend class Octagonal_Shape;
  template <typename T>
  friend class Linear_System;
  template <typename T>
  friend class Box;
  template <typename T>
  friend class Expression_Adapter;
  template <typename T>
  friend class Expression_Hide_Inhomo;
  template <typename T>
  friend class Expression_Hide_Last;

  friend Linear_Expression
  operator+(const Linear_Expression& e1, const Linear_Expression& e2);
  friend Linear_Expression
  operator+(Coefficient_traits::const_reference n, const Linear_Expression& e);
  friend Linear_Expression
  operator+(const Linear_Expression& e, Coefficient_traits::const_reference n);
  friend Linear_Expression
  operator+(Variable v, const Linear_Expression& e);
  friend Linear_Expression
  operator+(Variable v, Variable w);

  friend Linear_Expression
  operator-(const Linear_Expression& e);

  friend Linear_Expression
  operator-(const Linear_Expression& e1, const Linear_Expression& e2);
  friend Linear_Expression
  operator-(Variable v, Variable w);
  friend Linear_Expression
  operator-(Coefficient_traits::const_reference n, const Linear_Expression& e);
  friend Linear_Expression
  operator-(const Linear_Expression& e, Coefficient_traits::const_reference n);
  friend Linear_Expression
  operator-(Variable v, const Linear_Expression& e);
  friend Linear_Expression
  operator-(const Linear_Expression& e, Variable v);

  friend Linear_Expression
  operator*(Coefficient_traits::const_reference n, const Linear_Expression& e);
  friend Linear_Expression
  operator*(const Linear_Expression& e, Coefficient_traits::const_reference n);

  friend Linear_Expression&
  operator+=(Linear_Expression& e1, const Linear_Expression& e2);
  friend Linear_Expression&
  operator+=(Linear_Expression& e, Variable v);
  friend Linear_Expression&
  operator+=(Linear_Expression& e, Coefficient_traits::const_reference n);

  friend Linear_Expression&
  operator-=(Linear_Expression& e1, const Linear_Expression& e2);
  friend Linear_Expression&
  operator-=(Linear_Expression& e, Variable v);
  friend Linear_Expression&
  operator-=(Linear_Expression& e, Coefficient_traits::const_reference n);

  friend Linear_Expression&
  operator*=(Linear_Expression& e, Coefficient_traits::const_reference n);
  friend Linear_Expression&
  operator/=(Linear_Expression& e, Coefficient_traits::const_reference n);

  friend void
  neg_assign(Linear_Expression& e);

  friend Linear_Expression&
  add_mul_assign(Linear_Expression& e,
                 Coefficient_traits::const_reference n, Variable v);
  friend Linear_Expression&
  sub_mul_assign(Linear_Expression& e,
                 Coefficient_traits::const_reference n, Variable v);

  friend void
  add_mul_assign(Linear_Expression& e1,
                 Coefficient_traits::const_reference factor,
                 const Linear_Expression& e2);
  friend void
  sub_mul_assign(Linear_Expression& e1,
                 Coefficient_traits::const_reference factor,
                 const Linear_Expression& e2);

  friend int
  compare(const Linear_Expression& x, const Linear_Expression& y);

  friend std::ostream&
  Parma_Polyhedra_Library::IO_Operators
  ::operator<<(std::ostream& s, const Linear_Expression& e);
};

namespace Parma_Polyhedra_Library {

//! Swaps \p x with \p y.
/*! \relates Linear_Expression
  @satisfies PPL-SPEC-000073

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
void swap(Linear_Expression& x, Linear_Expression& y) noexcept;

//! Swaps \p x with \p y.
/*! \relates Linear_Expression::const_iterator
  @satisfies PPL-SPEC-000081

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
void swap(Linear_Expression::const_iterator& x,
          Linear_Expression::const_iterator& y) noexcept;

} // namespace Parma_Polyhedra_Library

#include "Linear_Expression_inlines.hh"

// Concrete coefficient visitors are defined separately in
// Linear_Expression_templates.hh, keeping backend definitions out of this header.

#endif // !defined(PPL_LINEAR_EXPRESSION_DEFS_HH)

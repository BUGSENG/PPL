/* Linear_Expression_Impl class declaration.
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

#ifndef PPL_LINEAR_EXPRESSION_IMPL_DEFS_HH
#define PPL_LINEAR_EXPRESSION_IMPL_DEFS_HH 1

#include "Linear_Expression_Impl_types.hh"
#include "Linear_Expression_Interface_defs.hh"
#include "Coefficient_defs.hh"
#include "Variable_defs.hh"
#include "Variables_Set_defs.hh"
#include "Dense_Row_defs.hh"
#include "Sparse_Row_defs.hh"
#include <cstddef>

namespace Parma_Polyhedra_Library {

namespace IO_Operators {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Output operator.
/*! \relates Parma_Polyhedra_Library::Linear_Expression_Impl
    @satisfies PPL-SPEC-001628 */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename Row>
std::ostream&
operator<<(std::ostream& s, const Linear_Expression_Impl<Row>& e);

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! A linear expression.
/*! \ingroup PPL_CXX_interface
  An object of the class Linear_Expression_Impl represents the linear
  expression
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

  \par Example
  The following code builds the linear expression \f$4x - 2y - z + 14\f$,
  having space dimension \f$3\f$:
  \code
  Linear_Expression_Impl e = 4*x - 2*y - z + 14;
  \endcode
  Another way to build the same linear expression is:
  \code
  Linear_Expression_Impl e1 = 4*x;
  Linear_Expression_Impl e2 = 2*y;
  Linear_Expression_Impl e3 = z;
  Linear_Expression_Impl e = Linear_Expression_Impl(14);
  e += e1 - e2 - e3;
  \endcode
  Note that \p e1, \p e2 and \p e3 have space dimension 1, 2 and 3,
  respectively; also, in the fourth line of code, \p e is created
  with space dimension zero and then extended to space dimension 3
  in the fifth line.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-001622 */
template <typename Row>
class Parma_Polyhedra_Library::Linear_Expression_Impl
  : public Linear_Expression_Interface {
public:
  //! Default constructor: returns a copy of Linear_Expression_Impl::zero().
  Linear_Expression_Impl();

  //! Ordinary copy constructor.
  Linear_Expression_Impl(const Linear_Expression_Impl& e);

  //! Copy constructor for other row types.
  template <typename Row2>
  Linear_Expression_Impl(const Linear_Expression_Impl<Row2>& e);

  //! Copy constructor from any implementation of Linear_Expression_Interface.
  Linear_Expression_Impl(const Linear_Expression_Interface& e);

  //! Destructor.
  ~Linear_Expression_Impl() override;

  //! Checks if all the invariants are satisfied.
  bool OK() const override;

  /*! \brief
    Builds the linear expression corresponding
    to the inhomogeneous term \p n.
  */
  explicit Linear_Expression_Impl(Coefficient_traits::const_reference n);

  //! Builds the linear expression corresponding to the variable \p v.
  /*!
    \exception std::length_error
    Thrown if the space dimension of \p v exceeds
    <CODE>Linear_Expression_Impl::max_space_dimension()</CODE>.
  */
  Linear_Expression_Impl(Variable v);

  //! Returns the current representation of this linear expression.
  /* @satisfies PPL-SPEC-001622 */
  Representation representation() const override;

  /*! \brief
    An interface for const iterators on the expression (homogeneous)
    coefficients that are nonzero.

    These iterators are invalidated by operations that modify the
    expression.
    @satisfies PPL-SPEC-001627
  */
  class const_iterator: public const_iterator_interface {
  public:
    /*! \brief Borrows source_row at the first nonzero slot at or after i.

      Require 1 <= i <= source_row.size() and a live row with a constant
      slot. Skip zeros and admit the end position. The row must outlive
      the iterator; modifying it invalidates the borrowed position.

      \param source_row
      The row supplying the source coefficients.
      \param i
      The index of the selected element or space dimension.
    */
    explicit const_iterator(const Row& source_row, dimension_type i);

    /*! \brief
      Returns a copy of *this.

      This returns a pointer to dynamic-allocated memory. The caller has the
      duty to free the memory when it's not needed anymore.

      \return
      A copy of *this.
    */
    [[nodiscard("the caller owns the allocated iterator")]]
    const_iterator_interface* clone() const override;

    /*! \brief
      Navigates to the next nonzero coefficient.

      Note that this method does *not* return a reference, to increase
      efficiency since it's virtual.
    */
    void operator++() override;

    /*! \brief
      Navigates to the previous nonzero coefficient.

      Note that this method does *not* return a reference, to increase
      efficiency since it's virtual.
    */
    void operator--() override;

    //! Returns the current element.
    /*!
      \return
      The current element.
    */
    reference operator*() const override;

    //! Returns the variable of the coefficient pointed to by \c *this.
    /*!
      \returns the variable of the coefficient pointed to by \c *this.
    */
    Variable variable() const override;

    //! Returns the index of the coefficient pointed to by \c *this.
    /*!
      \return
      The index of the coefficient pointed to by \c *this.
    */
    dimension_type index() const override;

    //! Compares \p *this with x .
    /*!
      \param x
      The %iterator that will be compared with *this.

      \return
      \c true if the operands compare equal; \c false otherwise.
    */
    bool operator==(const const_iterator_interface& x) const override;

  private:

    //! Skips zero slots forward, admitting arrival at the row's end.
    /* @satisfies PPL-SPEC-001627 */
    void skip_zeroes_forward();
    /*! \brief Skips zero slots backward to a preceding homogeneous term.

      A preceding nonzero homogeneous coefficient must exist; do not cross
      the constant slot. The starting row position must be valid.
    @satisfies PPL-SPEC-001627
    */
    void skip_zeroes_backward();

    const Row* row;
    typename Row::const_iterator itr;
  };

  /*! \brief
    This returns a pointer to dynamic-allocated memory.

    The caller has the duty to free the memory when it's not needed anymore.
  */
  [[nodiscard("the caller owns the allocated iterator")]]
  const_iterator_interface* begin() const override;

  /*! \brief
    This returns a pointer to dynamic-allocated memory.

    The caller has the duty to free the memory when it's not needed anymore.
  */
  [[nodiscard("the caller owns the allocated iterator")]]
  const_iterator_interface* end() const override;

  /*! \brief
    This returns a pointer to dynamic-allocated memory.

    The caller has the duty to free the memory when it's not needed anymore.
    Returns (a pointer to) an iterator that points to the first nonzero
    coefficient of a variable greater than or equal to v, or at end if no
    such coefficient exists.
  */
  [[nodiscard("the caller owns the allocated iterator")]]
  const_iterator_interface* lower_bound(Variable v) const override;

  //! Returns the maximum space dimension a Linear_Expression_Impl can handle.
  static dimension_type max_space_dimension();

  //! Returns the dimension of the vector space enclosing \p *this.
  dimension_type space_dimension() const override;

  //! Sets the dimension of the vector space enclosing \p *this to \p n .
  void set_space_dimension(dimension_type n) override;

  /*! \brief
    Returns the coefficient of \p v in \p *this.

    A returned reference is borrowed and remains valid until \p *this is
    modified or destroyed.
  */
  Coefficient_traits::const_reference
  coefficient(Variable v) const override;

  //! Sets the coefficient of \p v in \p *this to \p n.
  void set_coefficient(Variable v,
                       Coefficient_traits::const_reference n) override;

  /*! \brief
    Returns the inhomogeneous term of \p *this.

    A returned reference is borrowed and remains valid until \p *this is
    modified or destroyed.
  */
  Coefficient_traits::const_reference
  inhomogeneous_term() const override;

  //! Sets the inhomogeneous term of \p *this to \p n.
  void
  set_inhomogeneous_term(Coefficient_traits::const_reference n) override;

  /*! \brief
    Linearly combines \p *this with \p y so that the coefficient of \p v is
    0.

    \param y
    The expression that will be combined with \p *this object;

    \param v
    The variable whose coefficient has to become \f$0\f$.

    Computes a linear combination of \p *this and \p y having the
    coefficient of variable \p v equal to \f$0\f$. Then it assigns the
    resulting expression to \p *this.

    \p y must be distinct from \p *this and have the same space dimension.
  */
  void
  linear_combine(const Linear_Expression_Interface& y, Variable v) override;

  /*! \brief
    Replaces the target by a scaled linear combination.

    Equivalent to <CODE>*this = *this * c1 + y * c2</CODE>, but assumes that c1 and c2 are not 0.

    \p y must be distinct from \p *this; c1 and c2 must not refer to
    coefficients stored in \p *this. The result has the maximum input space
    dimension.
  */
  void linear_combine(const Linear_Expression_Interface& y,
                      Coefficient_traits::const_reference c1,
                      Coefficient_traits::const_reference c2) override;

  /*! \brief
    Forms a scaled linear combination, allowing zero factors.

    Equivalent to <CODE>*this = *this * c1 + y * c2</CODE>. c1 and c2 may be 0.

    \p y must be distinct from \p *this; c1 and c2 must not refer to
    coefficients stored in \p *this. The result has the maximum input space
    dimension.
  */
  void
  linear_combine_lax(const Linear_Expression_Interface& y,
                     Coefficient_traits::const_reference c1,
                     Coefficient_traits::const_reference c2) override;

  //! Swaps the coefficients of the variables \p v1 and \p v2 .
  void swap_space_dimensions(Variable v1, Variable v2) override;

  //! Removes all the specified dimensions from the expression.
  /*!
    The space dimension of the variable with the highest space
    dimension in \p vars must be at most the space dimension
    of \p this.
  */
  /* @satisfies PPL-SPEC-001622 */
  void remove_space_dimensions(const Variables_Set& vars) override;

  /*! \brief
    Shift by \p n positions the coefficients of variables, starting from the
    coefficient of \p v.

    This increases the space dimension by \p n.
  */
  void shift_space_dimensions(Variable v, dimension_type n) override;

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
  */
  void
  permute_space_dimensions(const std::vector<Variable>& cycle) override;

  //! Returns <CODE>true</CODE> if and only if \p *this is \f$0\f$.
  /* @satisfies PPL-SPEC-001624 */
  bool is_zero() const override;

  /*! \brief
    Returns <CODE>true</CODE> if and only if all the homogeneous
    terms of \p *this are \f$0\f$.
  @satisfies PPL-SPEC-001624
  */
  bool all_homogeneous_terms_are_zero() const override;

  /*! \brief
    Returns a lower bound to the total size in bytes of the memory
    occupied by \p *this.
  */
  memory_size_type total_memory_in_bytes() const override;

  //! Returns the size in bytes of the memory managed by \p *this.
  memory_size_type external_memory_in_bytes() const override;

  //! Writes to \p s an ASCII representation of \p *this.
  void ascii_dump(std::ostream& s) const override;

  /*! \brief
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly.
    Returns <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.
  */
  bool ascii_load(std::istream& s) override;

  //! Copy constructor with a specified space dimension.
  Linear_Expression_Impl(const Linear_Expression_Interface& e,
                         dimension_type space_dim);

  /*! \brief
    Returns \p true if *this is equal to \p x.

    Note that (*this == x) has a completely different meaning.
  */
  bool is_equal_to(const Linear_Expression_Interface& x) const override;

  /*! \brief
    Normalizes the modulo of the coefficients and of the inhomogeneous term
    so that they are mutually prime.

    Computes the Greatest Common Divisor (GCD) among the coefficients and
    the inhomogeneous term and normalizes them by the GCD itself.
  */
  void normalize() override;

  /*! \brief
    Ensures that the first nonzero homogeneous coefficient is positive, by
    negating the row if necessary.
  */
  void sign_normalize() override;

  /*! \brief
    Negates the elements from index \p first (included)
    to index \p last (excluded).
  */
  void negate(dimension_type first, dimension_type last) override;

  /*! \brief
    Adds n to the inhomogeneous term and returns the target.

    The homogeneous coefficients and dimension are preserved.
  */
  Linear_Expression_Impl&
  operator+=(Coefficient_traits::const_reference n) & override;
  /*! \brief
    Subtracts n from the inhomogeneous term and returns the target.

    The homogeneous coefficients and dimension are preserved.
  */
  Linear_Expression_Impl&
  operator-=(Coefficient_traits::const_reference n) & override;

  //! Compares zero-extended affine values in variable-first lexicographic order.
  /*! \relates Linear_Expression_Impl

    \returns
    -1 or -2 if *this is less than y, 0 if equal, and 1 or 2 if
    *this is greater than y. The absolute value of the result is 1 if the difference
    is only in the inhomogeneous terms, 2 otherwise.

    The order is a lexicographic. It starts comparing the variables'
    coefficient, starting from Variable(0), and at the end it compares
    the inhomogeneous terms.
  */
  int compare(const Linear_Expression_Interface& y) const override;

  /*! \brief
    Adds an expression coefficientwise and returns the target.

    Use the maximum input dimension and zero-extend absent coefficients. The
    source may be the target; every operand means its entry value.
  */
  Linear_Expression_Impl&
  operator+=(const Linear_Expression_Interface& e2) & override;
  /*! \brief
    Adds the unit coefficient of v and returns the target.

    Grow the dimension to include v when needed, retaining all other
    coefficients. An unsupported variable dimension throws
    std::length_error.
  */
  Linear_Expression_Impl& operator+=(const Variable v) & override;
  /*! \brief
    Subtracts an expression coefficientwise and returns the target.

    Use the maximum input dimension and zero-extend absent coefficients. The
    source may be the target; every operand means its entry value.
  */
  Linear_Expression_Impl&
  operator-=(const Linear_Expression_Interface& e2) & override;
  /*! \brief
    Subtracts the unit coefficient of v and returns the target.

    Grow the dimension to include v when needed, retaining all other
    coefficients. An unsupported variable dimension throws
    std::length_error.
  */
  Linear_Expression_Impl& operator-=(const Variable v) & override;
  /*! \brief
    Multiplies every coefficient by n and returns the target.

    n must not refer to a coefficient stored in *this.
  */
  Linear_Expression_Impl&
  operator*=(Coefficient_traits::const_reference n) & override;
  /*! \brief
    Divides every coefficient by n toward zero and returns the target.

    n must not refer to a coefficient stored in *this. n must be nonzero.
    Coefficients use truncating integer division; the dimension is retained.
  */
  Linear_Expression_Impl&
  operator/=(Coefficient_traits::const_reference n) & override;

  /*! \brief
    Negates every coefficient, retaining the space dimension.
  */
  void negate() override;

  /*! \brief
    Adds n times v, growing the dimension to include v.

    n must not refer to a coefficient stored in *this. A zero factor still
    retains the dimension contributed by v. Return the target.
  */
  Linear_Expression_Impl&
  add_mul_assign(Coefficient_traits::const_reference n,
                 const Variable v) & override;

  /*! \brief
    Subtracts n times v, growing the dimension to include v.

    n must not refer to a coefficient stored in *this. A zero factor still
    retains the dimension contributed by v. Return the target.
  */
  Linear_Expression_Impl&
  sub_mul_assign(Coefficient_traits::const_reference n,
                 const Variable v) & override;

  /*! \brief
    \p e2 must be distinct from \p *this; \p factor must not refer to
    coefficients stored in \p *this.
  */
  void add_mul_assign(Coefficient_traits::const_reference factor,
                      const Linear_Expression_Interface& e2) override;

  /*! \brief
    \p e2 must be distinct from \p *this; \p factor must not refer to
    coefficients stored in \p *this.
  */
  void sub_mul_assign(Coefficient_traits::const_reference factor,
                      const Linear_Expression_Interface& e2) override;

  /*! \brief
    Writes the readable affine expression to s.

    Print nonzero variable terms in increasing variable order, followed by
    the constant. Suppress unit magnitudes on variable terms and print zero
    for the null expression. Use the selected variable formatter; ordinary
    stream failures propagate.
  */
  void print(std::ostream& s) const override;

  /*! \brief
    Returns <CODE>true</CODE> if the coefficient of each variable in
    \p vars[i] is \f$0\f$.
  @satisfies PPL-SPEC-001624
  */
  bool all_zeroes(const Variables_Set& vars) const override;

  /*! \brief
    Returns true if there is a variable in [first,last) whose coefficient is
    nonzero in both *this and x.
  */
  bool
  have_a_common_variable(const Linear_Expression_Interface& x, Variable first,
                         Variable last) const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  //! Returns the i-th coefficient.
  Coefficient_traits::const_reference
  get(dimension_type i) const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  //! Sets the i-th coefficient to n.
  void
  set(dimension_type i, Coefficient_traits::const_reference n) override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Returns <CODE>true</CODE> if (*this)[i] is \f$0\f$, for each i in
    [start, end).
  @satisfies PPL-SPEC-001624
  */
  bool
  all_zeroes(dimension_type start, dimension_type end) const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Returns the number of zero coefficient in [start, end).
  @satisfies PPL-SPEC-001624
  */
  dimension_type
  num_zeroes(dimension_type start, dimension_type end) const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Returns the gcd of the nonzero coefficients in [start,end). If all the
    coefficients in this range are 0 returns 0.
  @satisfies PPL-SPEC-001624
  */
  Coefficient
  gcd(dimension_type start, dimension_type end) const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  //! \p c must not refer to a coefficient stored in \p *this.
  void
  exact_div_assign(Coefficient_traits::const_reference c, dimension_type start,
                   dimension_type end) override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Equivalent to <CODE>(*this)[i] *= n</CODE>, for each i in [start, end).

    \p n must not refer to a coefficient stored in \p *this.
  */
  void mul_assign(Coefficient_traits::const_reference n,
                  dimension_type start, dimension_type end) override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Linearly combines \p *this with \p y so that the coefficient of \p v is
    0.

    \param y
    The expression that will be combined with \p *this object;

    \param i
    The index of the coefficient that has to become \f$0\f$.

    Computes a linear combination of \p *this and \p y having the i-th
    coefficient equal to \f$0\f$. Then it assigns the resulting expression
    to \p *this.

    \p y must be distinct from \p *this and have the same space dimension.
  */
  void
  linear_combine(const Linear_Expression_Interface& y,
                 dimension_type i) override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Replaces the target by a scaled linear combination.

    Equivalent to <CODE>(*this)[i] = (*this)[i] * c1 + y[i] * c2</CODE>, for each i in [start, end). c1 and c2 must be nonzero.

    \p y must be distinct from \p *this; c1 and c2 must not refer to
    coefficients stored in \p *this. The range must fit both expressions;
    neither space dimension changes.
  */
  void
  linear_combine(const Linear_Expression_Interface& y,
                 Coefficient_traits::const_reference c1,
                 Coefficient_traits::const_reference c2, dimension_type start,
                 dimension_type end) override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Forms a scaled linear combination, allowing zero factors.

    Equivalent to <CODE>(*this)[i] = (*this)[i] * c1 + y[i] * c2</CODE>, for each i in [start, end). c1 and c2 may be zero.

    \p y must be distinct from \p *this; c1 and c2 must not refer to
    coefficients stored in \p *this. The range must fit both expressions;
    neither space dimension changes.
  */
  void
  linear_combine_lax(const Linear_Expression_Interface& y,
                     Coefficient_traits::const_reference c1,
                     Coefficient_traits::const_reference c2,
                     dimension_type start, dimension_type end) override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Returns the index of the last nonzero element, or 0 if there are no
    nonzero elements.
  @satisfies PPL-SPEC-001624
  */
  dimension_type last_nonzero() const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Returns <CODE>true</CODE> if every coefficient in [start,end), except
    those of variables in \p vars, is zero. Coefficient index 0 is the
    inhomogeneous term; the coefficient of variable \c i has index \c i+1.
    The inhomogeneous term is never disregarded.
  @satisfies PPL-SPEC-001624
  */
  bool
  all_zeroes_except(const Variables_Set& vars,
                    dimension_type start, dimension_type end) const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Sets results to the sum of (*this)[i]*y[i], for each i in [start,end).

    @satisfies PPL-SPEC-000567 Computes the exact sum or sign over the admitted coefficient range.
  */
  void
  scalar_product_assign(Coefficient& result,
                        const Linear_Expression_Interface& y,
                        dimension_type start,
                        dimension_type end) const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  //! Computes the sign of the sum of (*this)[i]*y[i], for each i in [start,end).
  /*!
    @satisfies PPL-SPEC-000567 Computes the exact sum or sign over the admitted coefficient range. */
  int
  scalar_product_sign(const Linear_Expression_Interface& y,
                      dimension_type start, dimension_type end) const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Returns the index of the first nonzero element, or \p last if there are
    no nonzero elements, considering only elements in [first,last).
  @satisfies PPL-SPEC-001624
  */
  dimension_type
  first_nonzero(dimension_type first, dimension_type last) const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Returns the index of the last nonzero element in [first,last), or last
    if there are no nonzero elements.
  @satisfies PPL-SPEC-001624
  */
  dimension_type
  last_nonzero(dimension_type first, dimension_type last) const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  //! Removes from the set x all the indexes of nonzero elements of *this.
  /* @satisfies PPL-SPEC-001624 */
  void
  has_a_free_dimension_helper(std::set<dimension_type>& x) const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  //! Returns \p true if (*this)[i] is equal to x[i], for each i in [start,end).
  bool
  is_equal_to(const Linear_Expression_Interface& x, dimension_type start,
              dimension_type end) const override;

  // NOTE: This method is public, but it's not exposed in Linear_Expression,
  // so that it can be used internally in the PPL, by friends of
  // Linear_Expression.
  /*! \brief
    Returns \p true if (*this)[i]*c1 is equal to x[i]*c2, for each i in
    [start,end).
  */
  bool
  is_equal_to(const Linear_Expression_Interface& x,
              Coefficient_traits::const_reference c1,
              Coefficient_traits::const_reference c2, dimension_type start,
              dimension_type end) const override;

  // NOTE: This method is public, but it is not exposed in
  // Linear_Expression, so that it can be used internally in the PPL,
  // by friends of Linear_Expression.
  //! Sets \p r to a copy of the row that implements \p *this.
  void get_row(Dense_Row& r) const override;

  /*! \brief Returns a read-only borrow of the complete coefficient row.

    Includes the inhomogeneous coordinate and any descriptor metadata.
    The borrow is valid only until this expression is mutated or destroyed;
    callers must restrict traversal to their admitted coefficient range.
    This implementation-only accessor preserves the row invariant.
  @satisfies PPL-SPEC-001622
  */
  const Row& row_data() const &;

  //! Row borrows require a live lvalue expression owner.
  /* @satisfies PPL-SPEC-001622 */
  const Row& row_data() const && = delete;

  // NOTE: This method is public, but it is not exposed in
  // Linear_Expression, so that it can be used internally in the PPL,
  // by friends of Linear_Expression.
  //! Sets \p r to a copy of the row that implements \p *this.
  void get_row(Sparse_Row& r) const override;

  //! Implementation sizing constructor.
  /*!
    The bool parameter is just to avoid problems with the constructor
    Linear_Expression_Impl(Coefficient_traits::const_reference n).
  */
  Linear_Expression_Impl(dimension_type space_dim, bool);

  /*! \brief
    Linearly combines \p *this with \p y so that the coefficient of \p v is
    0.

    \param y
    The expression that will be combined with \p *this object;

    \param v
    The variable whose coefficient has to become \f$0\f$.

    Computes a linear combination of \p *this and \p y having the
    coefficient of variable \p v equal to \f$0\f$. Then it assigns the
    resulting expression to \p *this.

    \p y must be distinct from \p *this and have the same space dimension.
  */
  template <typename Row2>
  void linear_combine(const Linear_Expression_Impl<Row2>& y, Variable v);

  /*! \brief
    Replaces the target by a scaled linear combination.

    Equivalent to <CODE>*this = *this * c1 + y * c2</CODE>, but assumes that c1 and c2 are not 0.

    \p y must be distinct from \p *this; c1 and c2 must not refer to
    coefficients stored in \p *this. The result has the maximum input space
    dimension.
  */
  template <typename Row2>
  void linear_combine(const Linear_Expression_Impl<Row2>& y,
                      Coefficient_traits::const_reference c1,
                      Coefficient_traits::const_reference c2);

  /*! \brief
    Forms a scaled linear combination, allowing zero factors.

    Equivalent to <CODE>*this = *this * c1 + y * c2</CODE>. c1 and c2 may be 0.

    \p y must be distinct from \p *this; c1 and c2 must not refer to
    coefficients stored in \p *this. The result has the maximum input space
    dimension.
  */
  template <typename Row2>
  void linear_combine_lax(const Linear_Expression_Impl<Row2>& y,
                          Coefficient_traits::const_reference c1,
                          Coefficient_traits::const_reference c2);

  /*! \brief
    Returns \p true if *this is equal to \p x.

    Note that (*this == x) has a completely different meaning.
  */
  template <typename Row2>
  bool is_equal_to(const Linear_Expression_Impl<Row2>& x) const;

  /*! \brief
    Adds an expression across row representations and returns the target.

    Use the maximum input dimension and zero-extend absent coefficients. The
    source may be the target; every operand means its entry value.
  */
  template <typename Row2>
  Linear_Expression_Impl& operator+=(const Linear_Expression_Impl<Row2>& e2) &;
  /*! \brief
    Subtracts an expression across row representations and returns the
    target.

    Use the maximum input dimension and zero-extend absent coefficients. The
    source may be the target; every operand means its entry value.
  */
  template <typename Row2>
  Linear_Expression_Impl& operator-=(const Linear_Expression_Impl<Row2>& e2) &;

  /*! \brief
    \p y must be distinct from \p *this; \p n must not refer to coefficients
    stored in \p *this.
  @satisfies PPL-SPEC-001623
  */
  template <typename Row2>
  Linear_Expression_Impl&
  sub_mul_assign(Coefficient_traits::const_reference n,
                 const Linear_Expression_Impl<Row2>& y,
                 dimension_type start, dimension_type end);

  /*! \brief
    \p e2 must be distinct from \p *this; \p factor must not refer to
    coefficients stored in \p *this.
  */
  template <typename Row2>
  void add_mul_assign(Coefficient_traits::const_reference factor,
                      const Linear_Expression_Impl<Row2>& e2);

  /*! \brief
    \p e2 must be distinct from \p *this; \p factor must not refer to
    coefficients stored in \p *this.
  */
  template <typename Row2>
  void sub_mul_assign(Coefficient_traits::const_reference factor,
                      const Linear_Expression_Impl<Row2>& e2);

  /*! \brief
    Linearly combines \p *this with \p y so that the coefficient of \p v is
    0.

    \param y
    The expression that will be combined with \p *this object;

    \param i
    The index of the coefficient that has to become \f$0\f$.

    Computes a linear combination of \p *this and \p y having the i-th
    coefficient equal to \f$0\f$. Then it assigns the resulting expression
    to \p *this.

    \p y must be distinct from \p *this and have the same space dimension.
  */
  template <typename Row2>
  void linear_combine(const Linear_Expression_Impl<Row2>& y, dimension_type i);

  /*! \brief
    Replaces the target by a scaled linear combination.

    Equivalent to <CODE>(*this)[i] = (*this)[i] * c1 + y[i] * c2</CODE>, for each i in [start, end). c1 and c2 must be nonzero.

    \p y must be distinct from \p *this; c1 and c2 must not refer to
    coefficients stored in \p *this. The range must fit both expressions;
    neither space dimension changes.
  */
  template <typename Row2>
  void linear_combine(const Linear_Expression_Impl<Row2>& y,
                      Coefficient_traits::const_reference c1,
                      Coefficient_traits::const_reference c2,
                      dimension_type start, dimension_type end);

  /*! \brief
    Forms a scaled linear combination, allowing zero factors.

    Equivalent to <CODE>(*this)[i] = (*this)[i] * c1 + y[i] * c2</CODE>, for each i in [start, end). c1 and c2 may be zero.

    \p y must be distinct from \p *this; c1 and c2 must not refer to
    coefficients stored in \p *this. The range must fit both expressions;
    neither space dimension changes.
  */
  template <typename Row2>
  void linear_combine_lax(const Linear_Expression_Impl<Row2>& y,
                          Coefficient_traits::const_reference c1,
                          Coefficient_traits::const_reference c2,
                          dimension_type start, dimension_type end);

  //! Compares zero-extended affine values in variable-first lexicographic order.
  /*! \relates Linear_Expression_Impl

    \returns
    -1 or -2 if *this is less than y, 0 if equal, and 1 or 2 if
    *this is greater than y. The absolute value of the result is 1 if the difference
    is only in the inhomogeneous terms, 2 otherwise.

    The order is a lexicographic. It starts comparing the variables'
    coefficient, starting from Variable(0), and at the end it compares
    the inhomogeneous terms.
  */
  template <typename Row2>
  int compare(const Linear_Expression_Impl<Row2>& y) const;

  /*! \brief
    Sets results to the sum of (*this)[i]*y[i], for each i in [start,end).

    @satisfies PPL-SPEC-000567 Computes the exact sum or sign over the admitted coefficient range.
  */
  template <typename Row2>
  void
  scalar_product_assign(Coefficient& result,
                        const Linear_Expression_Impl<Row2>& y,
                        dimension_type start, dimension_type end) const;

  /*! \brief
    Computes the sign of the sum of (*this)[i]*y[i], for each i in
    [start,end).

    @satisfies PPL-SPEC-000567 Computes the exact sum or sign over the admitted coefficient range.
  */
  template <typename Row2>
  int scalar_product_sign(const Linear_Expression_Impl<Row2>& y,
                          dimension_type start, dimension_type end) const;

  //! Returns \p true if (*this)[i] is equal to x[i], for each i in [start,end).
  template <typename Row2>
  bool is_equal_to(const Linear_Expression_Impl<Row2>& x,
                   dimension_type start, dimension_type end) const;

  /*! \brief
    Returns \p true if (*this)[i]*c1 is equal to x[i]*c2, for each i in
    [start,end).
  */
  template <typename Row2>
  bool is_equal_to(const Linear_Expression_Impl<Row2>& x,
                   Coefficient_traits::const_reference c1,
                   Coefficient_traits::const_reference c2,
                   dimension_type start, dimension_type end) const;

  /*! \brief
    Returns true if there is a variable in [first,last) whose coefficient is
    nonzero in both *this and x.
  @satisfies PPL-SPEC-001626
  */
  template <typename Row2>
  bool have_a_common_variable(const Linear_Expression_Impl<Row2>& x,
                              Variable first, Variable last) const;

private:

  /*! \brief Tests scalar ownership for assertion checks of aliasing.

    With reference coefficient traits and assertions enabled, compare the
    argument's address to each stored coefficient. Otherwise return false.
    Scalar-independence preconditions still apply in every build mode.
  */
  bool coefficient_is_owned(const Coefficient& n) const;

  /*! \brief
    Copies the complete coefficient row from another representation.

    The target owns independent coefficients, including its constant and
    trailing zero coordinates.
  */
  template <typename Row2>
  void construct(const Linear_Expression_Impl<Row2>& e);
  /*! \brief
    Copies the selected prefix and zero-extends to space_dim.

    The target owns an independent row of space_dim+1 slots; the constant
    occupies slot zero. The requested dimension must fit the selected row
    backend.
  */
  template <typename Row2>
  void construct(const Linear_Expression_Impl<Row2>& e,
                 dimension_type space_dim);

  // Grid applies exact bounded combinations to its owned rows while
  // retaining the backend's sparse insertion and erasure invariants.
  friend class Grid;

  Row row;

  template <typename Row2>
  friend class Linear_Expression_Impl;

}; // class Parma_Polyhedra_Library::Linear_Expression_Impl


namespace Parma_Polyhedra_Library {

// NOTE: declaring explicit specializations.

template <>
bool
Linear_Expression_Impl<Dense_Row>::OK() const;
template <>
bool
Linear_Expression_Impl<Sparse_Row>::OK() const;

template <>
bool
Linear_Expression_Impl<Dense_Row>::all_homogeneous_terms_are_zero() const;
template <>
bool
Linear_Expression_Impl<Sparse_Row>::all_homogeneous_terms_are_zero() const;

template <>
bool
Linear_Expression_Impl<Dense_Row>::all_zeroes(dimension_type start,
                                              dimension_type end) const;
template <>
bool
Linear_Expression_Impl<Sparse_Row>::all_zeroes(dimension_type start,
                                               dimension_type end) const;

template <>
bool
Linear_Expression_Impl<Dense_Row>
::all_zeroes(const Variables_Set& vars) const;
template <>
bool
Linear_Expression_Impl<Sparse_Row>
::all_zeroes(const Variables_Set& vars) const;

template <>
bool
Linear_Expression_Impl<Dense_Row>
::all_zeroes_except(const Variables_Set& vars,
                    dimension_type start, dimension_type end) const;
template <>
bool
Linear_Expression_Impl<Sparse_Row>
::all_zeroes_except(const Variables_Set& vars,
                    dimension_type start, dimension_type end) const;

template <>
dimension_type
Linear_Expression_Impl<Dense_Row>
::first_nonzero(dimension_type first, dimension_type last) const;
template <>
dimension_type
Linear_Expression_Impl<Sparse_Row>
::first_nonzero(dimension_type first, dimension_type last) const;

template <>
Coefficient
Linear_Expression_Impl<Dense_Row>::gcd(dimension_type start,
                                       dimension_type end) const;
template <>
Coefficient
Linear_Expression_Impl<Sparse_Row>::gcd(dimension_type start,
                                        dimension_type end) const;

template <>
void
Linear_Expression_Impl<Dense_Row>
::has_a_free_dimension_helper(std::set<dimension_type>& x) const;
template <>
void
Linear_Expression_Impl<Sparse_Row>
::has_a_free_dimension_helper(std::set<dimension_type>& x) const;

template <>
template <>
bool
Linear_Expression_Impl<Dense_Row>
::have_a_common_variable(const Linear_Expression_Impl<Dense_Row>& y,
                         Variable first, Variable last) const;
template <>
template <>
bool
Linear_Expression_Impl<Dense_Row>
::have_a_common_variable(const Linear_Expression_Impl<Sparse_Row>& y,
                         Variable first, Variable last) const;
template <>
template <>
bool
Linear_Expression_Impl<Sparse_Row>
::have_a_common_variable(const Linear_Expression_Impl<Dense_Row>& y,
                         Variable first, Variable last) const;
template <>
template <>
bool
Linear_Expression_Impl<Sparse_Row>
::have_a_common_variable(const Linear_Expression_Impl<Sparse_Row>& y,
                         Variable first, Variable last) const;

template <>
bool
Linear_Expression_Impl<Dense_Row>::is_zero() const;
template <>
bool
Linear_Expression_Impl<Sparse_Row>::is_zero() const;

template <>
dimension_type
Linear_Expression_Impl<Dense_Row>::last_nonzero() const;
template <>
dimension_type
Linear_Expression_Impl<Sparse_Row>::last_nonzero() const;

template <>
dimension_type
Linear_Expression_Impl<Dense_Row>
::last_nonzero(dimension_type first, dimension_type last) const;
template <>
dimension_type
Linear_Expression_Impl<Sparse_Row>
::last_nonzero(dimension_type first, dimension_type last) const;

template <>
dimension_type
Linear_Expression_Impl<Dense_Row>::num_zeroes(dimension_type start,
                                              dimension_type end) const;
template <>
dimension_type
Linear_Expression_Impl<Sparse_Row>::num_zeroes(dimension_type start,
                                               dimension_type end) const;

template <>
void
Linear_Expression_Impl<Dense_Row>
::remove_space_dimensions(const Variables_Set& vars);
template <>
void
Linear_Expression_Impl<Sparse_Row>
::remove_space_dimensions(const Variables_Set& vars);

template <>
Representation
Linear_Expression_Impl<Dense_Row>::representation() const;
template <>
Representation
Linear_Expression_Impl<Sparse_Row>::representation() const;

template <>
void
Linear_Expression_Impl<Dense_Row>::const_iterator::skip_zeroes_backward();
template <>
void
Linear_Expression_Impl<Sparse_Row>::const_iterator::skip_zeroes_backward();

template <>
void
Linear_Expression_Impl<Dense_Row>::const_iterator::skip_zeroes_forward();
template <>
void
Linear_Expression_Impl<Sparse_Row>::const_iterator::skip_zeroes_forward();

} // namespace Parma_Polyhedra_Library


#include "Linear_Expression_Impl_inlines.hh"
#include "Linear_Expression_Impl_templates.hh"

#endif // !defined(PPL_LINEAR_EXPRESSION_IMPL_DEFS_HH)

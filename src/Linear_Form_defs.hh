/* Linear_Form class declaration.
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

#ifndef PPL_LINEAR_FORM_DEFS_HH
#define PPL_LINEAR_FORM_DEFS_HH 1

#include "Linear_Form_types.hh"
#include "Linear_Expression_types.hh"
#include "Variable_defs.hh"
#include "Box_types.hh"
#include "Float_defs.hh"
#include <vector>

namespace Parma_Polyhedra_Library {

/*! \brief
  Swaps \p x with \p y.

  \relates Linear_Form
  @satisfies PPL-SPEC-000935

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
template <typename C>
void swap(Linear_Form<C>& x, Linear_Form<C>& y);

// Put them in the namespace here to declare them friend later.

/*! \brief
  Returns the linear form \p f1 + \p f2.

  \relates Linear_Form
  @satisfies PPL-SPEC-000928

  \param f1
  The linear form operand.
  \param f2
  The linear form operand.
  \return
  The linear form \p f1 + \p f2.
*/
template <typename C>
Linear_Form<C>
operator+(const Linear_Form<C>& f1, const Linear_Form<C>& f2);

/*! \brief
  Returns the linear form \p v + \p f.

  \relates Linear_Form
  @satisfies PPL-SPEC-000930

  \param v
  The value to inspect or modify.
  \param f
  The linear form operand.
  \return
  The linear form \p v + \p f.
*/
template <typename C>
Linear_Form<C>
operator+(Variable v, const Linear_Form<C>& f);

/*! \brief
  Returns the linear form \p f + \p v.

  \relates Linear_Form
  @satisfies PPL-SPEC-000930

  \param f
  The linear form operand.
  \param v
  The value to inspect or modify.
  \return
  The linear form \p f + \p v.
*/
template <typename C>
Linear_Form<C>
operator+(const Linear_Form<C>& f, Variable v);

/*! \brief
  Returns the linear form \p n + \p f.

  \relates Linear_Form
  @satisfies PPL-SPEC-000931

  \param n
  The scalar coefficient used by the operation.
  \param f
  The linear form operand.
  \return
  The linear form \p n + \p f.
*/
template <typename C>
Linear_Form<C>
operator+(const C& n, const Linear_Form<C>& f);

/*! \brief
  Returns the linear form \p f + \p n.

  \relates Linear_Form
  @satisfies PPL-SPEC-000931

  \param f
  The linear form operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear form \p f + \p n.
*/
template <typename C>
Linear_Form<C>
operator+(const Linear_Form<C>& f, const C& n);

/*! \brief
  Returns the linear form \p f.

  \relates Linear_Form
  @satisfies PPL-SPEC-000927

  \param f
  The linear form operand.
  \return
  The linear form \p f.
*/
template <typename C>
Linear_Form<C>
operator+(const Linear_Form<C>& f);

/*! \brief
  Returns the linear form - \p f.

  \relates Linear_Form
  @satisfies PPL-SPEC-000927

  \param f
  The linear form operand.
  \return
  The linear form - \p f.
*/
template <typename C>
Linear_Form<C>
operator-(const Linear_Form<C>& f);

/*! \brief
  Returns the linear form \p f1 - \p f2.

  \relates Linear_Form
  @satisfies PPL-SPEC-000929

  \param f1
  The linear form operand.
  \param f2
  The linear form operand.
  \return
  The linear form \p f1 - \p f2.
*/
template <typename C>
Linear_Form<C>
operator-(const Linear_Form<C>& f1, const Linear_Form<C>& f2);

/*! \brief
  Returns the linear form \p v - \p w.

  \relates Linear_Form
  @satisfies PPL-SPEC-000923

  \param v
  The value to inspect or modify.
  \param w
  The other variable in the expression or comparison.
  \return
  The linear form \p v - \p w.
*/
template <typename C>
Linear_Form<C>
operator-(Variable v, Variable w);

/*! \brief
  Returns the linear form \p v - \p f.

  \relates Linear_Form
  @satisfies PPL-SPEC-000930

  \param v
  The value to inspect or modify.
  \param f
  The linear form operand.
  \return
  The linear form \p v - \p f.
*/
template <typename C>
Linear_Form<C>
operator-(Variable v, const Linear_Form<C>& f);

/*! \brief
  Returns the linear form \p f - \p v.

  \relates Linear_Form
  @satisfies PPL-SPEC-000930

  \param f
  The linear form operand.
  \param v
  The value to inspect or modify.
  \return
  The linear form \p f - \p v.
*/
template <typename C>
Linear_Form<C>
operator-(const Linear_Form<C>& f, Variable v);

/*! \brief
  Returns the linear form \p n - \p f.

  \relates Linear_Form
  @satisfies PPL-SPEC-000931

  \param n
  The scalar coefficient used by the operation.
  \param f
  The linear form operand.
  \return
  The linear form \p n - \p f.
*/
template <typename C>
Linear_Form<C>
operator-(const C& n, const Linear_Form<C>& f);

/*! \brief
  Returns the linear form \p f - \p n.

  \relates Linear_Form
  @satisfies PPL-SPEC-000931

  \param f
  The linear form operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear form \p f - \p n.
*/
template <typename C>
Linear_Form<C>
operator-(const Linear_Form<C>& f, const C& n);

/*! \brief
  Returns the linear form \p n * \p f.

  \relates Linear_Form
  @satisfies PPL-SPEC-000932

  \param n
  The scalar coefficient used by the operation.
  \param f
  The linear form operand.
  \return
  The linear form \p n * \p f.
*/
template <typename C>
Linear_Form<C>
operator*(const C& n, const Linear_Form<C>& f);

/*! \brief
  Returns the linear form \p f * \p n.

  \relates Linear_Form
  @satisfies PPL-SPEC-000932

  \param f
  The linear form operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear form \p f * \p n.
*/
template <typename C>
Linear_Form<C>
operator*(const Linear_Form<C>& f, const C& n);

/*! \brief
  Returns the linear form \p f1 + \p f2 and assigns it to \p f1.

  \relates Linear_Form
  @satisfies PPL-SPEC-000928

  \param f1
  The linear form operand.
  \param f2
  The linear form operand.
  \return
  The linear form \p f1 + \p f2 and assigns it to \p f1.
*/
template <typename C>
Linear_Form<C>&
operator+=(Linear_Form<C>& f1, const Linear_Form<C>& f2);

/*! \brief
  Returns the linear form \p f + \p v and assigns it to \p f.

  \relates Linear_Form
  \exception std::length_error
  Thrown if the space dimension of \p v exceeds
  <CODE>Linear_Form::max_space_dimension()</CODE>.
  @satisfies PPL-SPEC-000930

  \param f
  The linear form operand.
  \param v
  The value to inspect or modify.
  \return
  The linear form \p f + \p v and assigns it to \p f.
*/
template <typename C>
Linear_Form<C>&
operator+=(Linear_Form<C>& f, Variable v);

/*! \brief
  Returns the linear form \p f + \p n and assigns it to \p f.

  \relates Linear_Form
  @satisfies PPL-SPEC-000931

  \param f
  The linear form operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear form \p f + \p n and assigns it to \p f.
*/
template <typename C>
Linear_Form<C>&
operator+=(Linear_Form<C>& f, const C& n);

/*! \brief
  Returns the linear form \p f1 - \p f2 and assigns it to \p f1.

  \relates Linear_Form
  @satisfies PPL-SPEC-000929

  \param f1
  The linear form operand.
  \param f2
  The linear form operand.
  \return
  The linear form \p f1 - \p f2 and assigns it to \p f1.
*/
template <typename C>
Linear_Form<C>&
operator-=(Linear_Form<C>& f1, const Linear_Form<C>& f2);

/*! \brief
  Returns the linear form \p f - \p v and assigns it to \p f.

  \relates Linear_Form
  \exception std::length_error
  Thrown if the space dimension of \p v exceeds
  <CODE>Linear_Form::max_space_dimension()</CODE>.
  @satisfies PPL-SPEC-000930

  \param f
  The linear form operand.
  \param v
  The value to inspect or modify.
  \return
  The linear form \p f - \p v and assigns it to \p f.
*/
template <typename C>
Linear_Form<C>&
operator-=(Linear_Form<C>& f, Variable v);

/*! \brief
  Returns the linear form \p f - \p n and assigns it to \p f.

  \relates Linear_Form
  @satisfies PPL-SPEC-000931

  \param f
  The linear form operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear form \p f - \p n and assigns it to \p f.
*/
template <typename C>
Linear_Form<C>&
operator-=(Linear_Form<C>& f, const C& n);

/*! \brief
  Returns the linear form \p n * \p f and assigns it to \p f.

  \relates Linear_Form
  @satisfies PPL-SPEC-000932

  \param f
  The linear form operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear form \p n * \p f and assigns it to \p f.
*/
template <typename C>
Linear_Form<C>&
operator*=(Linear_Form<C>& f, const C& n);

/*! \brief
  Returns the linear form \p f / \p n and assigns it to \p f.

  \relates Linear_Form
    Performs the division of a linear form by a scalar. It is up to the user to
    ensure that division by 0 is not performed.
  @satisfies PPL-SPEC-000933

  \param f
  The linear form operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The linear form \p f / \p n and assigns it to \p f.
*/
template <typename C>
Linear_Form<C>&
operator/=(Linear_Form<C>& f, const C& n);

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are equal.

  \relates Linear_Form
  @satisfies PPL-SPEC-000934

  Inequality expressions negate this comparison through C++20 rewriting.

  \param x
  The linear form operand.
  \param y
  The linear form operand.
  \return
  <CODE>true</CODE> if and only if \p x and \p y are equal.
*/
template <typename C>
bool
operator==(const Linear_Form<C>& x, const Linear_Form<C>& y);

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Linear_Form
  @satisfies PPL-SPEC-000938

  \param s
  The stream to which the representation is written.
  \param f
  The linear form operand.
  \return
  The output stream, after insertion.
*/
template <typename C>
std::ostream& operator<<(std::ostream& s, const Linear_Form<C>& f);

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library

/*! \brief
  A linear form with interval coefficients.

  \ingroup PPL_CXX_interface
  An object of the class Linear_Form represents the interval linear form
  \f[
    \sum_{i=0}^{n-1} a_i x_i + b
  \f]
  where \f$n\f$ is the dimension of the vector space,
  each \f$a_i\f$ is the coefficient
  of the \f$i\f$-th variable \f$x_i\f$
  and \f$b\f$ is the inhomogeneous term.
  The coefficients and the inhomogeneous term of the linear form
  have the template parameter \p C as their type. \p C must be the
  type of an Interval.

  \par How to build a linear form.
  A full set of functions is defined in order to provide a convenient
  interface for building complex linear forms starting from simpler ones
  and from objects of the classes Variable and \p C. Available operators
  include binary addition and subtraction, as well as multiplication and
  division by a coefficient.
  The space dimension is the dimension of the vector space enclosing
  the linear form. Adding a variable may increase it, but cancellation
  of a coefficient does not decrease it. Forms differing only in trailing
  zero coefficients compare equal even if their space dimensions differ.
  The space dimension for each variable \f$x_i\f$ is given by \f$i + 1\f$.

  \par Example
  For an interval type \p T that represents the coefficients shown below
  exactly, the following code builds the interval linear form
  \f$lf = [2,3]x_5 - x_2 + [4,8]\f$ with space dimension 6:
  \code
  Variable x5(5);
  Variable x2(2);
  T x5_coefficient(typename T::boundary_type(2));
  x5_coefficient.join_assign(typename T::boundary_type(3));
  T inhomogeneous_term(typename T::boundary_type(4));
  inhomogeneous_term.join_assign(typename T::boundary_type(8));
  Linear_Form<T> lf(x2);
  lf = -lf;
  lf += inhomogeneous_term;
  Linear_Form<T> lf_x5(x5);
  lf_x5 *= x5_coefficient;
  lf += lf_x5;
  \endcode
  The form \c lf starts with space dimension 3, as \c x2 has index 2.
  Negation and addition of the constant preserve that dimension.
  Adding \c lf_x5, whose space dimension is 6, extends \c lf to
  space dimension 6.
  @satisfies PPL-SPEC-000921
*/
template <typename C>
class Parma_Polyhedra_Library::Linear_Form {
public:
  /*! \brief
    Builds a dimension-zero form with a singleton-zero constant.

    @satisfies PPL-SPEC-000922
  */
  Linear_Form();

  /*! \brief
    Ordinary copy constructor.

    @satisfies PPL-SPEC-000925

    \param f
    The source linear form used to construct the object.
  */
  Linear_Form(const Linear_Form& f);

  /*! \brief
    Copies the dimension and all interval coefficients into independent
    owned storage.

    Preserve a distinct source and return *this. Same-object assignment
    preserves the value. Coefficient/vector assignment determines exception
    guarantees; no aggregate rollback is promised.

    @satisfies PPL-SPEC-000925

    \param f
    The linear form operand.
    \return
    A reference to \p *this after the update.
  */
  Linear_Form& operator=(const Linear_Form& f);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000925
  */
  ~Linear_Form();

  /*! \brief
    Builds the linear form corresponding to the inhomogeneous term \p n.

    @satisfies PPL-SPEC-000922

    \param n
    The scalar coefficient used by the operation.
  */
  explicit Linear_Form(const C& n);

  /*! \brief
    Builds the linear form corresponding to the variable \p v.

    \exception std::length_error
    Thrown if the space dimension of \p v exceeds
    <CODE>Linear_Form::max_space_dimension()</CODE>.
  */
  /*!
    @satisfies PPL-SPEC-000923

    \param v
    The value to inspect or modify.
  */
  Linear_Form(Variable v);

  /*! \brief
    Builds a linear form approximating the linear expression \p e.

    @satisfies PPL-SPEC-000924

    \param e
    The source linear expression used to construct the object.
  */
  Linear_Form(const Linear_Expression& e);

  /*! \brief
    Returns the maximum space dimension a Linear_Form can handle.

    @satisfies PPL-SPEC-000926

    \return
    The maximum space dimension a Linear_Form can handle.
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns the dimension of the vector space enclosing \p *this.

    @satisfies PPL-SPEC-000926

    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Borrows a stored coefficient, or the shared singleton zero for a missing
    coordinate.

    A valid Variable beyond the declared dimension neither extends the form
    nor allocates. Owned references follow vector
    replacement/reallocation/transfer lifetimes; the shared zero must not be
    modified or destroyed.

    @satisfies PPL-SPEC-000926

    \param v
    The value to inspect or modify.
    \return
    The coefficient of the selected object.
  */
  const C& coefficient(Variable v) const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-000926 */
  const C& coefficient(Variable v) const && = delete;

  /*! \brief
    Returns the inhomogeneous term of \p *this.

    @satisfies PPL-SPEC-000926

    \return
    The inhomogeneous term of \p *this.
  */
  const C& inhomogeneous_term() const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-000926 */
  const C& inhomogeneous_term() const && = delete;

  /*! \brief
    Negates all the coefficients of \p *this.

    @satisfies PPL-SPEC-000927
  */
  void negate();

  /*! \brief
    Returns a lower bound to the total size in bytes of the memory
    occupied by \p *this.

    \return
    A lower bound to the total size in bytes of the memory occupied by \p
    *this.
  */
  /*!
    @satisfies PPL-SPEC-000939 */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000939

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \fn void ascii_dump(std::ostream& s) const
      \brief Exports the dimension and owned intervals in stored coefficient order.

      Each coefficient uses its reloadable ascii_dump(), including metadata
      and endpoints. A compatible consumer reads the constant followed by
      the homogeneous intervals; output failure may leave a partial record.

    @satisfies PPL-SPEC-000937
  */
  /*! \fn void ascii_dump() const
    \brief Write the reloadable interval-coefficient record to \c std::cerr.
    @satisfies PPL-SPEC-000937
*/
/*! \fn void print() const
    \brief Write the readable affine composition to \c std::cerr.
    @satisfies PPL-SPEC-000938
*/
PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads a dimension and a complete sequence of reloadable interval
    records.

    Read the constant first and then homogeneous coefficients in coordinate
    order. Reject excessive dimensions or failed coefficient extraction;
    partial replacement can remain on failure. Establish a valid complete
    value before reuse. Display-formatted interval text is not this machine
    format.

    @satisfies PPL-SPEC-000937
    @satisfies PPL-SPEC-000938

    \param s
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Checks if all the invariants are satisfied.

    @satisfies PPL-SPEC-000936

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000935

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Linear_Form& y);

  // Floating point analysis related methods.

  /*! \brief
    Tests whether any interval coefficient, including the constant, is
    unbounded.

    Require the selected coefficient type's boundedness predicate. False
    classifies the current bounds; it does not certify past arithmetic
    exactness, absence of modeled rounding error or finite bounds of the
    represented expression on all valuations.
    @satisfies PPL-SPEC-000936

    \return
    \c true if any interval coefficient, including the constant, is
    unbounded; \c false otherwise.
  */
  bool overflows() const;

  /*! \brief
    Computes the relative error associated to floating point computations
    that operate on a quantity that is overapproximated by \p *this.

    \param analyzed_format The floating point format used by the analyzed
    program.
    \param result Becomes the linear form corresponding to the relative
    error committed.

    This method makes <CODE>result</CODE> become a linear form
    obtained by evaluating the function \f$\varepsilon_{\mathbf{f}}(l)\f$
    on the linear form. This function is defined as:
    \f[
    \varepsilon_{\mathbf{f}}\left([a, b]+\sum_{v \in \cV}[a_{v}, b_{v}]v\right)
    \defeq
    (\textrm{max}(|a|, |b|) \amifp [-u, u])
    +
    \sum_{v \in \cV}(\textrm{max}(|a_{v}|,|b_{v}|)
    \amifp
    [-u, u])v
    \f]
    where \f$u\f$ bounds the relative rounding error for the format
    \f$\mathbf{f}\f$.  For the built-in binary formats,
    \f$u=2^{-p}\f$, where p excludes the leading significand bit.  For
    normalized IBM hexadecimal formats with p hexadecimal fraction digits,
    \f$u=16^{1-p}\f$ (p is 6 for short and 14 for long precision).

    The result is undefined if \p C is not the type of an interval with
    floating point boundaries.
  */
  /*!
    @satisfies PPL-SPEC-000941 */
  void relative_error(Floating_Point_Format analyzed_format,
                      Linear_Form& result) const;

  /*! \brief
    Makes \p result become an interval that overapproximates all the
    possible values of \p *this.

    \param oracle The FP_Oracle to be queried.
    \param result The linear form that will store the result.

    \return <CODE>true</CODE> if the operation was successful,
    <CODE>false</CODE> otherwise (the possibility of failure
    depends on the oracle's implementation).

    \par Template type parameters
    - The class template parameter \p Target specifies the implementation
    of Concrete_Expression to be used.

    This method makes <CODE>result</CODE> become
    \f$\iota(lf)\rho^{\#}\f$, that is an interval defined as:
    \f[
    \iota\left(i + \sum_{v \in \cV}i_{v}v\right)\rho^{\#}
    \defeq
    i \asifp \left(\bigoplus_{v \in \cV}{}^{\#}i_{v} \amifp
    \rho^{\#}(v)\right)
    \f]
    where \f$\rho^{\#}(v)\f$ is an interval (provided by the oracle)
    that correctly approximates the value of \f$v\f$.

    The coefficient type \p C must provide supported interval operations,
    and the oracle must return initialized intervals with the corresponding
    numerical and representation prerequisites. Rational coefficient intervals
    do not require a native floating-point boundary format.
  */
  /*!
    @satisfies PPL-SPEC-000940 */
  template <typename Target>
  bool intervalize(const FP_Oracle<Target,C>& oracle, C& result) const;

private:
  //! The generic coefficient equal to the singleton zero.
  static PPL_TLS C zero;

  //! Type of the container vector.
  typedef std::vector<C> vec_type;

  //! The container vector.
  vec_type vec;

  /*! \brief
    Implementation sizing constructor.

    The bool parameter is just to avoid problems with
    the constructor Linear_Form(const C& n).
  @satisfies PPL-SPEC-000922
  */
  Linear_Form(dimension_type sz, bool);

  /*! \brief
    Builds the linear form corresponding to the difference of
    \p v and \p w.

    \exception std::length_error
    Thrown if the space dimension of \p v or the one of \p w exceed
    <CODE>Linear_Form::max_space_dimension()</CODE>.
  @satisfies PPL-SPEC-000923
  */
  Linear_Form(Variable v, Variable w);

  //! Gives the number of generic coefficients currently in use.
  /* @satisfies PPL-SPEC-000926 */
  dimension_type size() const;

  /*! \brief
    Grows the stored coefficient vector and initializes new entries to
    singleton zero.

    Require sz > size() within the supported vector limit. The constant
    remains at slot zero; coordinate i occupies i+1. Growth may invalidate
    borrowed coefficient references.
  @satisfies PPL-SPEC-000930
  */
  void extend(dimension_type sz);

  //! Returns a reference to \p vec[i].
  /* @satisfies PPL-SPEC-000926 */
  C& operator[](dimension_type i);

  //! Returns a const reference to \p vec[i].
  /* @satisfies PPL-SPEC-000926 */
  const C& operator[](dimension_type i) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements addition of interval linear forms for the admitted
      interval coefficient profile.
    \param f1 Source linear form.
    \param f2 Right-hand source linear form.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000928
  */
  #endif
  /* @satisfies PPL-SPEC-000928 */
  friend Linear_Form<C>
  operator+<C>(const Linear_Form<C>& f1, const Linear_Form<C>& f2);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements interval scalar translation and reflected subtraction
      for the admitted interval coefficient profile.
    \param n Scalar coefficient used by the affine operation.
    \param f Source linear form.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000931
  */
  #endif
  /* @satisfies PPL-SPEC-000931 */
  friend Linear_Form<C>
  operator+<C>(const C& n, const Linear_Form<C>& f);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements interval scalar translation and reflected subtraction
      for the admitted interval coefficient profile.
    \param f Source linear form.
    \param n Scalar coefficient used by the affine operation.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000931
  */
  #endif
  /* @satisfies PPL-SPEC-000931 */
  friend Linear_Form<C>
  operator+<C>(const Linear_Form<C>& f, const C& n);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements variable addition, subtraction and dimension extension
      for the admitted interval coefficient profile.
    \param v Coordinate variable used as an affine operand.
    \param f Source linear form.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000930
  */
  #endif
  /* @satisfies PPL-SPEC-000930 */
  friend Linear_Form<C>
  operator+<C>(Variable v, const Linear_Form<C>& f);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Constructs the interval-coefficient linear form for the exact
      difference of two coordinate functions.
    \param v Coordinate variable used as an affine operand.
    \param w Coordinate variable used as an affine operand.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000923
  */
  #endif
  /* @satisfies PPL-SPEC-000923 */
  friend Linear_Form<C>
  operator-<C>(Variable v, Variable w);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements unary copying and coefficient-wise negation for the
      admitted interval coefficient profile.
    \param f Source linear form.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000927
  */
  #endif
  /* @satisfies PPL-SPEC-000927 */
  friend Linear_Form<C>
  operator-<C>(const Linear_Form<C>& f);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements subtraction of interval linear forms for the admitted
      interval coefficient profile.
    \param f1 Source linear form.
    \param f2 Right-hand source linear form.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000929
  */
  #endif
  /* @satisfies PPL-SPEC-000929 */
  friend Linear_Form<C>
  operator-<C>(const Linear_Form<C>& f1, const Linear_Form<C>& f2);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements interval scalar translation and reflected subtraction
      for the admitted interval coefficient profile.
    \param n Scalar coefficient used by the affine operation.
    \param f Source linear form.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000931
  */
  #endif
  /* @satisfies PPL-SPEC-000931 */
  friend Linear_Form<C>
  operator-<C>(const C& n, const Linear_Form<C>& f);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements interval scalar translation and reflected subtraction
      for the admitted interval coefficient profile.
    \param f Source linear form.
    \param n Scalar coefficient used by the affine operation.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000931
  */
  #endif
  /* @satisfies PPL-SPEC-000931 */
  friend Linear_Form<C>
  operator-<C>(const Linear_Form<C>& f, const C& n);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements variable addition, subtraction and dimension extension
      for the admitted interval coefficient profile.
    \param v Coordinate variable used as an affine operand.
    \param f Source linear form.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000930
  */
  #endif
  /* @satisfies PPL-SPEC-000930 */
  friend Linear_Form<C>
  operator-<C>(Variable v, const Linear_Form<C>& f);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements variable addition, subtraction and dimension extension
      for the admitted interval coefficient profile.
    \param f Source linear form.
    \param v Coordinate variable used as an affine operand.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000930
  */
  #endif
  /* @satisfies PPL-SPEC-000930 */
  friend Linear_Form<C>
  operator-<C>(const Linear_Form<C>& f, Variable v);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements interval scalar multiplication for the admitted
      interval coefficient profile.
    \param n Scalar coefficient used by the affine operation.
    \param f Source linear form.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000932
  */
  #endif
  /* @satisfies PPL-SPEC-000932 */
  friend Linear_Form<C>
  operator*<C>(const C& n, const Linear_Form<C>& f);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements interval scalar multiplication for the admitted
      interval coefficient profile.
    \param f Source linear form.
    \param n Scalar coefficient used by the affine operation.
    \return Result of the indicated affine or iterator operation.
    @satisfies PPL-SPEC-000932
  */
  #endif
  /* @satisfies PPL-SPEC-000932 */
  friend Linear_Form<C>
  operator*<C>(const Linear_Form<C>& f, const C& n);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements addition of interval linear forms for the admitted
      interval coefficient profile.
    \param f1 Linear form updated in place.
    \param f2 Right-hand source linear form.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000928
  */
  #endif
  /* @satisfies PPL-SPEC-000928 */
  friend Linear_Form<C>&
  operator+=<C>(Linear_Form<C>& f1, const Linear_Form<C>& f2);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements variable addition, subtraction and dimension extension
      for the admitted interval coefficient profile.
    \param f Linear form updated in place.
    \param v Coordinate variable used as an affine operand.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000930
  */
  #endif
  /* @satisfies PPL-SPEC-000930 */
  friend Linear_Form<C>&
  operator+=<C>(Linear_Form<C>& f, Variable v);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements interval scalar translation and reflected subtraction
      for the admitted interval coefficient profile.
    \param f Linear form updated in place.
    \param n Scalar coefficient used by the affine operation.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000931
  */
  #endif
  /* @satisfies PPL-SPEC-000931 */
  friend Linear_Form<C>&
  operator+=<C>(Linear_Form<C>& f, const C& n);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements subtraction of interval linear forms for the admitted
      interval coefficient profile.
    \param f1 Linear form updated in place.
    \param f2 Right-hand source linear form.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000929
  */
  #endif
  /* @satisfies PPL-SPEC-000929 */
  friend Linear_Form<C>&
  operator-=<C>(Linear_Form<C>& f1, const Linear_Form<C>& f2);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements variable addition, subtraction and dimension extension
      for the admitted interval coefficient profile.
    \param f Linear form updated in place.
    \param v Coordinate variable used as an affine operand.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000930
  */
  #endif
  /* @satisfies PPL-SPEC-000930 */
  friend Linear_Form<C>&
  operator-=<C>(Linear_Form<C>& f, Variable v);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements interval scalar translation and reflected subtraction
      for the admitted interval coefficient profile.
    \param f Linear form updated in place.
    \param n Scalar coefficient used by the affine operation.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000931
  */
  #endif
  /* @satisfies PPL-SPEC-000931 */
  friend Linear_Form<C>&
  operator-=<C>(Linear_Form<C>& f, const C& n);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements interval scalar multiplication for the admitted
      interval coefficient profile.
    \param f Linear form updated in place.
    \param n Scalar coefficient used by the affine operation.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000932
  */
  #endif
  /* @satisfies PPL-SPEC-000932 */
  friend Linear_Form<C>&
  operator*=<C>(Linear_Form<C>& f, const C& n);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements division by an admitted nonzero interval scalar for the
      admitted interval coefficient profile.
    \param f Linear form updated in place.
    \param n Scalar coefficient used by the affine operation.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000933
  */
  #endif
  /* @satisfies PPL-SPEC-000933 */
  friend Linear_Form<C>&
  operator/=<C>(Linear_Form<C>& f, const C& n);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements coefficient equality with implicit trailing zeros for
      the admitted interval coefficient profile.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return True exactly when the indicated comparison holds.
    @satisfies PPL-SPEC-000934
  */
  #endif
  /* @satisfies PPL-SPEC-000934 */
  friend bool
  operator==<C>(const Linear_Form<C>& x, const Linear_Form<C>& y);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements human-readable affine composition for the admitted
      interval coefficient profile.
    \param s Stream receiving the readable representation.
    \param f Source linear form.
    \return The output stream supplied by the caller.
    @satisfies PPL-SPEC-000938
  */
  #endif
  /* @satisfies PPL-SPEC-000938 */
  friend std::ostream&
  Parma_Polyhedra_Library::IO_Operators
  ::operator<<<C>(std::ostream& s, const Linear_Form<C>& f);
};

#include "Linear_Form_inlines.hh"
// Linear_Form_templates.hh is not included here on purpose.

#endif // !defined(PPL_LINEAR_FORM_DEFS_HH)

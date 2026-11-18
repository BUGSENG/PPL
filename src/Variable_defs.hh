/* Variable class declaration.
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

#ifndef PPL_VARIABLE_DEFS_HH
#define PPL_VARIABLE_DEFS_HH 1

#include "Variable_types.hh"
#include "globals_types.hh"
#include "thread_safe.hh"
#include <iosfwd>
#include <set>

namespace Parma_Polyhedra_Library {

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Variable
  @satisfies PPL-SPEC-000018 Dispatches each insertion to the current formatter.

  \param s
  The stream to which the representation is written.
  \param v
  The value to inspect or modify.
  \return
  The output stream, after insertion.
*/
std::ostream&
operator<<(std::ostream& s, const Variable v);

} // namespace IO_Operators

/*! \brief
  Defines a total ordering on variables.

  \relates Variable
  @satisfies PPL-SPEC-000014 Orders variables by their coordinate identifiers.

  \param v
  The value to inspect or modify.
  \param w
  The other variable in the expression or comparison.
  \return
  \c true if the first operand is less than the second; \c false otherwise.
*/
bool less(Variable v, Variable w);

/*! \relates Variable
  @satisfies PPL-SPEC-000015 Exchanges the two variable values.
*/
void
swap(Variable& x, Variable& y) noexcept;

} // namespace Parma_Polyhedra_Library

/*! \brief
  A dimension of the vector space.

  \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000012 Exposes coordinate values and their implicit value operations.

  An object of the class Variable represents a dimension of the space,
  that is one of the Cartesian axes.
  Variables are used as basic blocks in order to build
  more complex linear expressions.
  Each variable is identified by a non-negative integer,
  representing the index of the corresponding Cartesian axis
  (the first axis has index 0).
  The space dimension of a variable is the dimension of the vector space
  made by all the Cartesian axes having an index less than or equal to
  that of the considered variable; thus, if a variable has index \f$i\f$,
  its space dimension is \f$i+1\f$.

  Note that the meaning of an object of the class Variable
  is completely specified by the integer index provided to its
  constructor:
  be careful not to be mislead by C++ language variable names.
  For instance, in the following example the linear expressions
  <CODE>e1</CODE> and <CODE>e2</CODE> are equivalent,
  since the two variables <CODE>x</CODE> and <CODE>z</CODE> denote
  the same Cartesian axis.
  \code
  Variable x(0);
  Variable y(1);
  Variable z(0);
  Linear_Expression e1 = x + y;
  Linear_Expression e2 = y + z;
  \endcode
*/
class Parma_Polyhedra_Library::Variable {

public:
  /*! \brief
    Builds the variable corresponding to the Cartesian axis of index \p i.

    @satisfies PPL-SPEC-000013 Constructs an admitted index or rejects it.

    \exception std::length_error
    Thrown if \p i is not smaller than
    <CODE>Variable::max_space_dimension()</CODE>.

    \param i
    The index of the selected element or space dimension.
  */
  explicit Variable(dimension_type i);

  /*! \brief
    Returns the index of the Cartesian axis associated to the variable.

    @satisfies PPL-SPEC-000013 Reports the exact coordinate identifier.

    \return
    The index of the Cartesian axis associated to the variable.
  */
  dimension_type id() const;

  /*! \brief
    Returns the maximum space dimension a Variable can handle.

    @satisfies PPL-SPEC-000013 Reports the variable space-dimension limit.

    \return
    The maximum space dimension a Variable can handle.
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns the dimension of the vector space enclosing \p *this.

    @satisfies PPL-SPEC-000013 Reports one more than the coordinate identifier.

    The returned value is <CODE>id()+1</CODE>.

    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-000016 Reports object size and owned memory.

    \return
    The total size in bytes of the memory occupied by \p *this.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000016 Reports that a variable owns no external storage.

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Checks if all the invariants are satisfied.

    @satisfies PPL-SPEC-000016 Checks the admitted identifier range.

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

  //! Type of output functions.
  typedef void output_function_type(std::ostream& s, const Variable v);

  /*! \brief
    Writes the default coordinate name A through Z, then an optional block
    index.

    For identifier i, write letter i modulo 26 and, when nonzero, the
    quotient i/26 using the stream's current integer formatting. Add no
    separator, newline or flush. Direct use does not consult or replace the
    active Variable formatter.

    @satisfies PPL-SPEC-000018

    \param s
    The stream to which the representation is written.
    \param v
    The value to inspect or modify.
  */
  static void default_output_function(std::ostream& s, const Variable v);

  /*! \brief
    Sets the output function to be used for printing Variable objects.

    @satisfies PPL-SPEC-000017 Stores the active formatter pointer.

    \param p
    The callback used to print variable names.
  */
  static void set_output_function(output_function_type* p);

  /*! \brief
    Returns the pointer to the current output function.

    @satisfies PPL-SPEC-000017 Retrieves the active formatter pointer.

    \return
    The pointer to the current output function.
  */
  static output_function_type* get_output_function();

  /*! \brief
    Binary predicate defining the total ordering on variables.

    \ingroup PPL_CXX_interface
    @satisfies PPL-SPEC-000014
  */
  struct Compare {
    /*! \brief
      Returns <CODE>true</CODE> if and only if \p x comes before \p y.

      @satisfies PPL-SPEC-000014 Orders variables by their coordinate identifiers.

      \param x
      The first input value.
      \param y
      The other input value.
      \return
      <CODE>true</CODE> if and only if \p x comes before \p y.
    */
    bool operator()(Variable x, Variable y) const;
  };

  /*! \brief
    Swaps *this and v.

    @satisfies PPL-SPEC-000015 Exchanges the two variable values.

    \param v
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Variable& v) noexcept;

private:
  //! The index of the Cartesian axis.
  dimension_type varid;

  friend std::ostream&
  Parma_Polyhedra_Library::IO_Operators::operator<<(std::ostream& s,
                                                    const Variable v);

  //! Pointer to the current output function.
  static PPL_TLS output_function_type* current_output_function;

};

#include "Variable_inlines.hh"

#endif // !defined(PPL_VARIABLE_DEFS_HH)

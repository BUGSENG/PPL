/* Declarations for the Opposite_Floating_Point_Expression class and
   its constituents.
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

#ifndef PPL_OPPOSITE_FLOATING_POINT_EXPRESSION_DEFS_HH
#define PPL_OPPOSITE_FLOATING_POINT_EXPRESSION_DEFS_HH 1

#include <memory>
#include <concepts>

#include "Floating_Point_Expression_defs.hh"
#include "globals_defs.hh"
#include "Opposite_Floating_Point_Expression_types.hh"
#include <map>

namespace Parma_Polyhedra_Library {

/*! \brief
  Swaps \p x with \p y, subject to the ownership non-overlap precondition
  of Opposite_Floating_Point_Expression::m_swap().

  \relates Opposite_Floating_Point_Expression

  @satisfies PPL-SPEC-001009

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
template<typename FP_Interval_Type, typename FP_Format>
void swap(Opposite_Floating_Point_Expression<FP_Interval_Type, FP_Format>& x,
          Opposite_Floating_Point_Expression<FP_Interval_Type, FP_Format>& y);

/*! \brief
  A generic Opposite Floating Point Expression.

  \ingroup PPL_CXX_interface

  \par Template type parameters
  - The class template type parameter \p FP_Interval_Type represents the type
  of the intervals used in the abstract domain.
  - The class template type parameter \p FP_Format represents the floating
  point format used in the concrete domain.

  \par Linearization of opposite floating-point expressions
  Let \f$i + \sum_{v \in \cV}i_{v}v \f$ be an interval linear form and
  let \f$\adlf\f$ be a sound unary operator on linear forms such that:

  \f[
  \adlf
  \left(i + \sum_{v \in \cV}i_{v}v\right)
  =
  \left(\adifp i\right)
  + \sum_{v \in \cV}\left(\adifp i_{v} \right)v,
  \f]

  Given a floating point expression \f$\ominus e\f$ and a composite
  abstract store \f$\left \llbracket \rho^{\#}, \rho^{\#}_l \right
  \rrbracket\f$, we construct the interval linear form
  \f$\linexprenv{\ominus e}{\rho^{\#}}{\rho^{\#}_l}\f$
  as follows:
  \f[
  \linexprenv{\ominus e}{\rho^{\#}}{\rho^{\#}_l}
  =
  \adlf
  \left(
  \linexprenv{e}{\rho^{\#}}{\rho^{\#}_l}
  \right).
  \f]

  @satisfies PPL-SPEC-001000
*/
template <typename FP_Interval_Type, typename FP_Format>
class Opposite_Floating_Point_Expression
  : public Floating_Point_Expression<FP_Interval_Type, FP_Format> {

public:

  //! Unique ownership of a child expression.
  using operand_ptr =
    std::unique_ptr<Floating_Point_Expression<FP_Interval_Type, FP_Format>>;

  /*! \brief
    Alias for the Linear_Form<FP_Interval_Type> from
    Floating_Point_Expression
  */
  typedef typename
  Floating_Point_Expression<FP_Interval_Type, FP_Format>::
  FP_Linear_Form FP_Linear_Form;

  /*! \brief
    Alias for the interval abstract store from
    Floating_Point_Expression.
  */
  typedef typename
  Floating_Point_Expression<FP_Interval_Type, FP_Format>::
  FP_Interval_Abstract_Store FP_Interval_Abstract_Store;

  /*! \brief
    Alias for the std::map<dimension_type, FP_Linear_Form> from
    Floating_Point_Expression.
  */
  typedef typename
  Floating_Point_Expression<FP_Interval_Type, FP_Format>::
  FP_Linear_Form_Abstract_Store FP_Linear_Form_Abstract_Store;

  /*! \brief
    Alias for the FP_Interval_Type::boundary_type from
    Floating_Point_Expression.
  */
  typedef typename
  Floating_Point_Expression<FP_Interval_Type, FP_Format>::boundary_type
  boundary_type;

  /*! \brief
    Alias for the FP_Interval_Type::info_type from Floating_Point_Expression.
  */
  typedef typename
  Floating_Point_Expression<FP_Interval_Type, FP_Format>::info_type info_type;

  //! \name Constructors and Destructor
  //@{
  /*!
    \brief
    Constructor with one parameter: builds the opposite floating point
    expression \f$\ominus\f$ \p op.

    The pointer \p op must be nonnull and point to a live expression object
    for which deletion through this Floating_Point_Expression pointer is
    valid. Construction transfers unique ownership of the operand and its
    finite, acyclic owned subtree to this object, whose destructor deletes
    the operand. Do not share an owned node with another owning expression
    or delete it separately.

    @satisfies PPL-SPEC-001000
    @satisfies PPL-SPEC-001003

    \param op
    The arithmetic or comparison operation to apply.
  */
  explicit Opposite_Floating_Point_Expression(
           Floating_Point_Expression<FP_Interval_Type, FP_Format>* const op);

  /*! \brief
    Consumes nonnull, independently owned child expressions.

    @satisfies PPL-SPEC-001000

    \param x
    The source value used to initialize this object.
  */
  template <typename E>
    requires std::convertible_to<E*, Floating_Point_Expression<FP_Interval_Type, FP_Format>*>
  explicit Opposite_Floating_Point_Expression(std::unique_ptr<E>&& x) noexcept;

  /*!
    Destructor.

    @satisfies PPL-SPEC-001000
  */
  ~Opposite_Floating_Point_Expression() override;

  //@} // Constructors and Destructor

  /*!
    \brief
    Linearizes the expression in a given abstract store.

    Makes \p result become the linearization of \p *this in the given
    composite abstract store.

    \param int_store The interval abstract store.
    \param lf_store The linear form abstract store.
    \param result The modified linear form.

    \return <CODE>true</CODE> if the linearization succeeded,
    <CODE>false</CODE> otherwise. On failure, the contents of \p result
    are unspecified.

    Note that all variables occurring in the expression represented
    by \p operand MUST have an associated value in \p int_store.
    If this precondition is not met, calling the method
    causes an undefined behavior.

    See the class description for a detailed explanation of how \p result
    is computed.

    @satisfies PPL-SPEC-001003
  */
  bool linearize(const FP_Interval_Abstract_Store& int_store,
                 const FP_Linear_Form_Abstract_Store& lf_store,
                 FP_Linear_Form& result) const override;

  /*! \brief
    Exchanges the owned operands of \p *this and \p y in constant time.

    The two arguments may denote the same object. Otherwise, neither object
    may be directly or indirectly owned by the other: their owned subtrees,
    including the objects themselves, must be disjoint. Siblings in one
    larger owning tree satisfy this condition.

    @satisfies PPL-SPEC-001009

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Opposite_Floating_Point_Expression& y);

private:

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    Copy construction is disabled.
  */
  #endif // PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /* @satisfies PPL-SPEC-001000 */
  Opposite_Floating_Point_Expression(
                          const Opposite_Floating_Point_Expression& y) = delete;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    Copy assignment is disabled.
  */
  #endif // PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /* @satisfies PPL-SPEC-001000 */
  Opposite_Floating_Point_Expression& operator=(
                          const Opposite_Floating_Point_Expression& y) = delete;

  //! Pointer to the operand.
  Floating_Point_Expression<FP_Interval_Type, FP_Format>* operand;

}; // class Opposite_Floating_Point_Expression

} // namespace Parma_Polyhedra_Library

#include "Opposite_Floating_Point_Expression_inlines.hh"

#endif // !defined(PPL_OPPOSITE_FLOATING_POINT_EXPRESSION_DEFS_HH)

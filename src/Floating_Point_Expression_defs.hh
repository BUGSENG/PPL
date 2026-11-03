/* Declarations for the Floating_Point_Expression class and its constituents.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#ifndef PPL_FLOATING_POINT_EXPRESSION_DEFS_HH
#define PPL_FLOATING_POINT_EXPRESSION_DEFS_HH 1

#include "Floating_Point_Expression_types.hh"
#include "globals_defs.hh"
#include "Linear_Form_types.hh"
#include "Box_types.hh"
#include <cmath>
#include <map>

namespace Parma_Polyhedra_Library {

/*! \ingroup PPL_CXX_interface
  \brief
  A floating point expression on a given format.

  This class represents a concrete <EM>floating point expression</EM>. This
  includes constants, floating point variables, binary and unary
  arithmetic operators.

  \par Template type parameters

  - The class template type parameter \p FP_Interval_Type represents the type
  of the intervals used in the abstract domain. The interval bounds
  should have a floating point type.
  - The class template type parameter \p FP_Format represents the floating
  point format used in the concrete domain.
  This parameter must be a struct similar to the ones defined in file
  Float_defs.hh, even though it is sufficient to define the three
  fields BASE, MANTISSA_BITS and EXPONENT_BIAS.

  @satisfies PPL-SPEC-001000
*/
template <typename FP_Interval_Type, typename FP_Format>
class Floating_Point_Expression {

public:

  //! Alias for a linear form with template argument \p FP_Interval_Type.
  typedef Linear_Form<FP_Interval_Type> FP_Linear_Form;

  /*! \brief
    Alias for a Box storing lower and upper bounds for floating point
    variables.

    The interval abstract store associates each variable with an
    interval that correctly approximates its value.
  */
  typedef Box<FP_Interval_Type> FP_Interval_Abstract_Store;

  //! Alias for a map that associates a variable index to a linear form.
  /*!
    The type a linear form abstract store associating each variable with a
    linear form that correctly approximates its value.
  */
  typedef std::map<dimension_type, FP_Linear_Form>
          FP_Linear_Form_Abstract_Store;

  //! The floating point format used by the analyzer.
  typedef typename FP_Interval_Type::boundary_type boundary_type;

  //! The interval policy used by \p FP_Interval_Type.
  typedef typename FP_Interval_Type::info_type info_type;

  /*!
    Destructor.

    @satisfies PPL-SPEC-001000
  */
  virtual ~Floating_Point_Expression();

  /*! \brief
    Approximates this expression by a linear form in a composite
    abstract store.

    Formally, if \p *this represents the expression \f$e\f$,
    \p int_store represents the interval abstract store \f$\rho^{\#}\f$ and
    \p lf_store represents the linear form abstract store \f$\rho^{\#}_l\f$,
    then \p result will become
    \f$\linexprenv{e}{\rho^{\#}}{\rho^{\#}_l}\f$
    if the linearization succeeds.

    All variables occurring in the floating point expression MUST have
    an associated interval in \p int_store.
    If this precondition is not met, calling the method causes an
    undefined behavior.

    \return
    <CODE>true</CODE> if the linearization succeeded,
    <CODE>false</CODE> otherwise.

    \param int_store
    The interval abstract store.

    \param lf_store
    The linear form abstract store.

    \param result
    Becomes the linearized expression.

    @satisfies PPL-SPEC-001000
  */
  virtual bool linearize(const FP_Interval_Abstract_Store& int_store,
                         const FP_Linear_Form_Abstract_Store& lf_store,
                         FP_Linear_Form& result) const = 0;

  /*! \brief
    Absolute error.

    Represents the interval \f$[-\omega, \omega]\f$ where \f$\omega\f$ is the
    absolute rounding-error radius for the analyzed format, increased when
    necessary to the analyzer's smallest positive subnormal.  Built-in binary
    formats use their smallest positive subnormal; normalized IBM hexadecimal
    formats use \f$16^{-65}\f$, covering underflow to zero when the
    exponent-underflow interruption is disabled (mask bit zero).
    Custom three-field format descriptors retain the historical radius
    \f$\beta^{1-b-p}\f$, where b is EXPONENT_BIAS and p is MANTISSA_BITS.

    @satisfies PPL-SPEC-001012
  */
  static PPL_TLS FP_Interval_Type absolute_error;

  // These public helpers serve the format-specific expression hierarchy.
  // Keep their entry points here; the oracle-based analysis interface
  // provides corresponding operations through Linear_Form.
  /*! \brief
    Tests whether any coefficient interval, including the constant, is unbounded.

    \return
    Returns <CODE>false</CODE> if all coefficients in \p lf are bounded,
    <CODE>true</CODE> otherwise.

    \param lf
    The linear form to verify.

    @satisfies PPL-SPEC-001000
  */
  static bool overflows(const FP_Linear_Form& lf);

  /*! \brief
    Computes the relative error of a given linear form.

    Require bounded coefficient intervals and admitted outward arithmetic.
    Preserve the input dimension; output may alias the source form because
    that case is calculated separately before replacement.

    Static helper method that is used by <CODE>linearize</CODE>
    to account for the relative errors on \p lf.

    \param lf
    The linear form used to compute the relative error.

    \param result
    Becomes the linear form corresponding to a relative
    error committed on \p lf.

    This method makes <CODE>result</CODE> become a linear form
    obtained by evaluating the function \f$\varepsilon_{\mathbf{f}}(l)\f$
    on the linear form \p lf. This function is defined
    such as:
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

    @satisfies PPL-SPEC-001010
  */
  static void relative_error(const FP_Linear_Form& lf,
                             FP_Linear_Form& result);

  /*! \brief
    Makes \p result become an interval that overapproximates all the
    possible values of \p lf in the interval abstract store \p store.

    Require a box interval for every declared form coordinate. The output
    must be independent of form-coefficient and box-factor storage. Interval
    evaluation loses correlations between coordinates; no exact image is
    promised.

    \param lf
    The linear form to approximate.

    \param store
    The abstract store.

    \param result
    The separate interval owner receiving the enclosure.

    This method makes <CODE>result</CODE> become
    \f$\iota(lf)\rho^{\#}\f$, that is an interval defined as:
    \f[
    \iota\left(i + \sum_{v \in \cV}i_{v}v\right)\rho^{\#}
    \defeq
    i \asifp \left(\bigoplus_{v \in \cV}{}^{\#}i_{v} \amifp
    \rho^{\#}(v)\right)
    \f]

    @satisfies PPL-SPEC-001011
  */
  static void intervalize(const FP_Linear_Form& lf,
                          const FP_Interval_Abstract_Store& store,
                          FP_Interval_Type& result);

private:

  /*! \brief
    Computes the absolute error.

    Static helper method that is used to compute the value of the public
    static field <CODE>absolute_error</CODE>.

    \return The interval \f$[-\omega, \omega]\f$ corresponding to the value
    of <CODE>absolute_error</CODE>

    @satisfies PPL-SPEC-001012
  */
  static FP_Interval_Type compute_absolute_error();

}; // class Floating_Point_Expression


template <typename FP_Interval_Type, typename FP_Format>
PPL_TLS FP_Interval_Type Floating_Point_Expression<FP_Interval_Type, FP_Format>
  ::absolute_error = compute_absolute_error();

} // namespace Parma_Polyhedra_Library

#include "Floating_Point_Expression_inlines.hh"
#include "Floating_Point_Expression_templates.hh"

#endif // !defined(PPL_FLOATING_POINT_EXPRESSION_DEFS_HH)

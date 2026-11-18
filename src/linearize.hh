/* Linearization function implementation.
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

#ifndef PPL_LINEARIZE_HH
#define PPL_LINEARIZE_HH 1

#include "Concrete_Expression_defs.hh"
#include "Float_defs.hh"
#include "Linear_Form_defs.hh"
#include "Box_defs.hh"
#include <map>
#include <cmath>
#include <algorithm>
#include <type_traits>
#include <limits>

namespace Parma_Polyhedra_Library {

/*! @satisfies PPL-SPEC-000994
  \brief \relates Parma_Polyhedra_Library::Concrete_Expression
  Helper function used by <CODE>linearize</CODE> to linearize a
  sum of floating point expressions.

  Makes \p result become the linearization of \p bop_expr in the given
  composite abstract store.

  A child form with an unbounded coefficient causes refusal before its
  relative error is constructed. Evaluation may stop at that refusal;
  an unbounded interval remains an admitted constant leaf result.

  \tparam Target
  A type template parameter specifying the instantiation of
  Concrete_Expression to be used.

  \tparam FP_Interval_Type
  A type template parameter for the intervals used in the abstract domain.
  The interval bounds should have a floating point type.

  \return
  <CODE>true</CODE> if the linearization succeeded,
  <CODE>false</CODE> otherwise.

  \param bop_expr
  The binary operator concrete expression to linearize.
  Its binary operator type must be <CODE>ADD</CODE>.

  \param oracle
  The FP_Oracle to be queried.

  \param lf_store
  The linear form abstract store.

  \param result
  The modified linear form.

  \par Linearization of sum floating-point expressions
  Let \f$i + \sum_{v \in \cV}i_{v}v \f$ and
  \f$i' + \sum_{v \in \cV}i'_{v}v \f$
  be two linear forms and \f$\aslf\f$ a sound abstract operator on linear
  forms such that:

  \f[
  \left(i + \sum_{v \in \cV}i_{v}v \right)
  \aslf
  \left(i' + \sum_{v \in \cV}i'_{v}v \right)
  =
  \left(i \asifp i'\right)
  + \sum_{v \in \cV}\left(i_{v} \asifp i'_{v} \right)v.
  \f]

  Given an expression \f$e_{1} \oplus e_{2}\f$ and a composite
  abstract store \f$\left \llbracket \rho^{\#}, \rho^{\#}_l \right
  \rrbracket\f$, we construct the interval linear form
  \f$\linexprenv{e_{1} \oplus e_{2}}{\rho^{\#}}{\rho^{\#}_l}\f$
  as follows:
  \f[
  \linexprenv{e_{1} \oplus e_{2}}{\rho^{\#}}{\rho^{\#}_l}
  =
  \linexprenv{e_{1}}{\rho^{\#}}{\rho^{\#}_l}
  \aslf
  \linexprenv{e_{2}}{\rho^{\#}}{\rho^{\#}_l}
  \aslf
  \varepsilon_{\mathbf{f}}\left(\linexprenv{e_{1}}{\rho^{\#}}{\rho^{\#}_l}
  \right)
  \aslf
  \varepsilon_{\mathbf{f}}\left(\linexprenv{e_{2}}{\rho^{\#}}{\rho^{\#}_l}
  \right)
  \aslf
  mf_{\mathbf{f}}[-1, 1]
  \f]
  where \f$\varepsilon_{\mathbf{f}}(l)\f$ is the relative error
  associated to \f$l\f$ (see method <CODE>relative_error</CODE> of
  class Linear_Form) and \f$mf_{\mathbf{f}}\f$ is a rounding
  error computed by function <CODE>compute_absolute_error</CODE>.
*/
template <typename Target, typename FP_Interval_Type>
inline bool
add_linearize(const Binary_Operator<Target>& bop_expr,
              const FP_Oracle<Target,FP_Interval_Type>& oracle,
              const std::map<dimension_type, Linear_Form<FP_Interval_Type> >&
              lf_store,
              Linear_Form<FP_Interval_Type>& result) {
  PPL_ASSERT(bop_expr.binary_operator() == Binary_Operator<Target>::ADD);

  typedef Linear_Form<FP_Interval_Type> FP_Linear_Form;

  FP_Linear_Form linearized_first_operand;
  if (!linearize(*(bop_expr.left_hand_side()), oracle, lf_store,
                 linearized_first_operand)) {
    return false;
  }

  if (linearized_first_operand.overflows()) {
    return false;
  }

  Floating_Point_Format analyzed_format =
    bop_expr.type().floating_point_format();
  FP_Linear_Form linearized_second_operand;
  linearized_first_operand.relative_error(analyzed_format,
                                          linearized_second_operand);
  linearized_first_operand += linearized_second_operand;
  if (!linearize(*(bop_expr.right_hand_side()), oracle, lf_store,
                 linearized_second_operand)) {
    return false;
  }

  if (linearized_second_operand.overflows()) {
    return false;
  }

  result.m_swap(linearized_first_operand);
  result += linearized_second_operand;
  linearized_second_operand.relative_error(analyzed_format,
                                           linearized_first_operand);
  result += linearized_first_operand;
  FP_Interval_Type absolute_error =
                   compute_absolute_error<FP_Interval_Type>(analyzed_format);
  result += absolute_error;
  return !result.overflows();
}

/*! @satisfies PPL-SPEC-000995
  \brief \relates Parma_Polyhedra_Library::Concrete_Expression
  Helper function used by <CODE>linearize</CODE> to linearize a
  difference of floating point expressions.

  Makes \p result become the linearization of \p bop_expr in the given
  composite abstract store.

  A child form with an unbounded coefficient causes refusal before its
  relative error is constructed. Evaluation may stop at that refusal;
  an unbounded interval remains an admitted constant leaf result.

  \tparam Target
  A type template parameter specifying the instantiation of
  Concrete_Expression to be used.

  \tparam FP_Interval_Type
  A type template parameter for the intervals used in the abstract domain.
  The interval bounds should have a floating point type.

  \return
  <CODE>true</CODE> if the linearization succeeded,
  <CODE>false</CODE> otherwise.

  \param bop_expr
  The binary operator concrete expression to linearize.
  Its binary operator type must be <CODE>SUB</CODE>.

  \param oracle
  The FP_Oracle to be queried.

  \param lf_store
  The linear form abstract store.

  \param result
  The modified linear form.

  \par Linearization of difference floating-point expressions
  Let \f$i + \sum_{v \in \cV}i_{v}v \f$ and
  \f$i' + \sum_{v \in \cV}i'_{v}v \f$
  be two linear forms, \f$\aslf\f$ and \f$\adlf\f$ two sound abstract
  operators on linear form such that:
  \f[
  \left(i + \sum_{v \in \cV}i_{v}v\right)
  \aslf
  \left(i' + \sum_{v \in \cV}i'_{v}v\right)
  =
  \left(i \asifp i'\right)
  + \sum_{v \in \cV}\left(i_{v} \asifp i'_{v}\right)v,
  \f]
  \f[
  \left(i + \sum_{v \in \cV}i_{v}v\right)
  \adlf
  \left(i' + \sum_{v \in \cV}i'_{v}v\right)
  =
  \left(i \adifp i'\right)
  + \sum_{v \in \cV}\left(i_{v} \adifp i'_{v}\right)v.
  \f]
  Given an expression \f$e_{1} \ominus e_{2}\f$ and a composite
  abstract store \f$\left \llbracket \rho^{\#}, \rho^{\#}_l \right
  \rrbracket\f$,  we construct the interval linear form
  \f$\linexprenv{e_{1} \ominus e_{2}}{\rho^{\#}}{\rho^{\#}_l}\f$
  on \f$\cV\f$ as follows:
  \f[
  \linexprenv{e_{1} \ominus e_{2}}{\rho^{\#}}{\rho^{\#}_l}
  =
  \linexprenv{e_{1}}{\rho^{\#}}{\rho^{\#}_l}
  \adlf
  \linexprenv{e_{2}}{\rho^{\#}}{\rho^{\#}_l}
  \aslf
  \varepsilon_{\mathbf{f}}\left(\linexprenv{e_{1}}{\rho^{\#}}{\rho^{\#}_l}
  \right)
  \aslf
  \varepsilon_{\mathbf{f}}\left(\linexprenv{e_{2}}{\rho^{\#}}{\rho^{\#}_l}
  \right)
  \aslf
  mf_{\mathbf{f}}[-1, 1]
  \f]
  where \f$\varepsilon_{\mathbf{f}}(l)\f$ is the relative error
  associated to \f$l\f$ (see method <CODE>relative_error</CODE> of
  class Linear_Form) and \f$mf_{\mathbf{f}}\f$ is a rounding
  error computed by function <CODE>compute_absolute_error</CODE>.
*/
template <typename Target, typename FP_Interval_Type>
inline bool
sub_linearize(const Binary_Operator<Target>& bop_expr,
              const FP_Oracle<Target,FP_Interval_Type>& oracle,
              const std::map<dimension_type, Linear_Form<FP_Interval_Type> >& lf_store,
              Linear_Form<FP_Interval_Type>& result) {
  PPL_ASSERT(bop_expr.binary_operator() == Binary_Operator<Target>::SUB);

  typedef Linear_Form<FP_Interval_Type> FP_Linear_Form;

  FP_Linear_Form linearized_first_operand;
  if (!linearize(*(bop_expr.left_hand_side()), oracle, lf_store,
                 linearized_first_operand)) {
    return false;
  }

  if (linearized_first_operand.overflows()) {
    return false;
  }

  Floating_Point_Format analyzed_format =
    bop_expr.type().floating_point_format();
  FP_Linear_Form linearized_second_operand;
  linearized_first_operand.relative_error(analyzed_format,
                                          linearized_second_operand);
  linearized_first_operand += linearized_second_operand;
  if (!linearize(*(bop_expr.right_hand_side()), oracle, lf_store,
                 linearized_second_operand)) {
    return false;
  }

  if (linearized_second_operand.overflows()) {
    return false;
  }

  result.m_swap(linearized_first_operand);
  result -= linearized_second_operand;
  linearized_second_operand.relative_error(analyzed_format,
                                           linearized_first_operand);
  result += linearized_first_operand;
  FP_Interval_Type absolute_error =
                   compute_absolute_error<FP_Interval_Type>(analyzed_format);
  result += absolute_error;
  return !result.overflows();
}

/*! @satisfies PPL-SPEC-000996
  \brief \relates Parma_Polyhedra_Library::Concrete_Expression
  Helper function used by <CODE>linearize</CODE> to linearize a
  product of floating point expressions.

  Makes \p result become the linearization of \p bop_expr in the given
  composite abstract store.

  The following relative-error formulas apply when the retained symbolic
  form has bounded coefficients. An unbounded retained coefficient causes
  refusal unless the selected scalar is exactly zero. In that case, the
  result is a dimension-zero form containing the absolute-error interval,
  without constructing relative error. Unbounded intervalized values with
  bounded coefficient forms remain admitted by the scalar-selection rule.

  \tparam Target
  A type template parameter specifying the instantiation of
  Concrete_Expression to be used.

  \tparam FP_Interval_Type
  A type template parameter for the intervals used in the abstract domain.
  The interval bounds should have a floating point type.

  \return
  <CODE>true</CODE> if the linearization succeeded,
  <CODE>false</CODE> otherwise.

  \param bop_expr
  The binary operator concrete expression to linearize.
  Its binary operator type must be <CODE>MUL</CODE>.

  \param oracle
  The FP_Oracle to be queried.

  \param lf_store
  The linear form abstract store.

  \param result
  The modified linear form.

  \par Linearization of multiplication floating-point expressions
  Let \f$i + \sum_{v \in \cV}i_{v}v \f$ and
  \f$i' + \sum_{v \in \cV}i'_{v}v \f$
  be two linear forms, \f$\aslf\f$ and \f$\amlf\f$ two sound abstract
  operators on linear forms such that:
  \f[
  \left(i + \sum_{v \in \cV}i_{v}v\right)
  \aslf
  \left(i' + \sum_{v \in \cV}i'_{v}v\right)
  =
  \left(i \asifp i'\right)
  + \sum_{v \in \cV}\left(i_{v} \asifp i'_{v}\right)v,
  \f]
  \f[
  i
  \amlf
  \left(i' + \sum_{v \in \cV}i'_{v}v\right)
  =
  \left(i \amifp i'\right)
  + \sum_{v \in \cV}\left(i \amifp i'_{v}\right)v.
  \f]
  Given an expression \f$[a, b] \otimes e_{2}\f$ and a composite
  abstract store \f$\left \llbracket \rho^{\#}, \rho^{\#}_l \right
  \rrbracket\f$, we construct the interval linear form
  \f$\linexprenv{[a, b] \otimes e_{2}}{\rho^{\#}}{\rho^{\#}_l}\f$
  as follows:
  \f[
  \linexprenv{[a, b] \otimes e_{2}}{\rho^{\#}}{\rho^{\#}_l}
  =
  \left([a, b]
  \amlf
  \linexprenv{e_{2}}{\rho^{\#}}{\rho^{\#}_l}\right)
  \aslf
  \left([a, b]
  \amlf
  \varepsilon_{\mathbf{f}}\left(\linexprenv{e_{2}}{\rho^{\#}}{\rho^{\#}_l}
  \right)\right)
  \aslf
  mf_{\mathbf{f}}[-1, 1].
  \f].

  Given an expression \f$e_{1} \otimes [a, b]\f$ and a composite
  abstract store \f$\left \llbracket \rho^{\#}, \rho^{\#}_l \right
  \rrbracket\f$, we construct the interval linear form
  \f$\linexprenv{e_{1} \otimes [a, b]}{\rho^{\#}}{\rho^{\#}_l}\f$
  as follows:
  \f[
  \linexprenv{e_{1} \otimes [a, b]}{\rho^{\#}}{\rho^{\#}_l}
  =
  \linexprenv{[a, b] \otimes e_{1}}{\rho^{\#}}{\rho^{\#}_l}.
  \f]

  Given an expression \f$e_{1} \otimes e_{2}\f$ and a composite
  abstract store \f$\left \llbracket \rho^{\#}, \rho^{\#}_l \right
  \rrbracket\f$, we construct the interval linear form
  \f$\linexprenv{e_{1} \otimes e_{2}}{\rho^{\#}}{\rho^{\#}_l}\f$
  as follows:
  \f[
  \linexprenv{e_{1} \otimes e_{2}}{\rho^{\#}}{\rho^{\#}_l}
  =
  \linexprenv{\iota\left(\linexprenv{e_{1}}{\rho^{\#}}{\rho^{\#}_l}
  \right)\rho^{\#}
  \otimes e_{2}}{\rho^{\#}}{\rho^{\#}_l},
  \f]
  where \f$\varepsilon_{\mathbf{f}}(l)\f$ is the relative error
  associated to \f$l\f$ (see method <CODE>relative_error</CODE> of
  class Linear_Form), \f$\iota(l)\rho^{\#}\f$ is the intervalization
  of \f$l\f$ (see method <CODE>intervalize</CODE> of class Linear_Form),
  and \f$mf_{\mathbf{f}}\f$ is a rounding error computed by function
  <CODE>compute_absolute_error</CODE>.

  The first operand is intervalized in the above example. The implementation
  uses interval widths to choose which operand to intervalize.
*/
template <typename Target, typename FP_Interval_Type>
inline bool
mul_linearize(const Binary_Operator<Target>& bop_expr,
              const FP_Oracle<Target,FP_Interval_Type>& oracle,
              const std::map<dimension_type, Linear_Form<FP_Interval_Type> >& lf_store,
              Linear_Form<FP_Interval_Type>& result) {
  PPL_ASSERT(bop_expr.binary_operator() == Binary_Operator<Target>::MUL);

  typedef Linear_Form<FP_Interval_Type> FP_Linear_Form;

  // Use Interval-Size Local selection (Mine, Section 6.2.4): retain the
  // symbolic operand selected from outward interval widths. The two affine
  // orientations need not be comparable; a globally best choice is not
  // promised by this local strategy.

  // Here we choose which of the two linear forms must be intervalized.

  // true if we intervalize the first form, false if we intervalize the second.
  bool intervalize_first;
  FP_Linear_Form linearized_first_operand;
  if (!linearize(*(bop_expr.left_hand_side()), oracle, lf_store,
                 linearized_first_operand)) {
    return false;
  }
  FP_Interval_Type intervalized_first_operand;
  if (!linearized_first_operand.intervalize(oracle,
                                            intervalized_first_operand)) {
    return false;
  }
  FP_Linear_Form linearized_second_operand;
  if (!linearize(*(bop_expr.right_hand_side()), oracle, lf_store,
                 linearized_second_operand)) {
    return false;
  }
  FP_Interval_Type intervalized_second_operand;
  if (!linearized_second_operand.intervalize(oracle,
                                             intervalized_second_operand)) {
    return false;
  }

  if (!Implementation::select_multiplication_operand
        (intervalized_first_operand, intervalized_second_operand,
         intervalize_first)) {
    return false;
  }

  const FP_Linear_Form& rounded_operand = intervalize_first
    ? linearized_second_operand : linearized_first_operand;
  if (rounded_operand.overflows()) {
    const FP_Interval_Type& scalar = intervalize_first
      ? intervalized_first_operand : intervalized_second_operand;
    if (scalar != 0) {
      return false;
    }
    FP_Linear_Form zero(FP_Interval_Type(0));
    result.m_swap(zero);
    const FP_Interval_Type absolute_error
      = compute_absolute_error<FP_Interval_Type>
          (bop_expr.type().floating_point_format());
    result += absolute_error;
    return !result.overflows();
  }

  // Here we do the actual computation.
  // For optimizing, we store the relative error directly into result.
  Floating_Point_Format analyzed_format =
    bop_expr.type().floating_point_format();
  if (intervalize_first) {
    linearized_second_operand.relative_error(analyzed_format, result);
    linearized_second_operand *= intervalized_first_operand;
    result *= intervalized_first_operand;
    result += linearized_second_operand;
  }
  else {
    linearized_first_operand.relative_error(analyzed_format, result);
    linearized_first_operand *= intervalized_second_operand;
    result *= intervalized_second_operand;
    result += linearized_first_operand;
  }

  FP_Interval_Type absolute_error =
                   compute_absolute_error<FP_Interval_Type>(analyzed_format);
  result += absolute_error;
  return !result.overflows();
}

/*! @satisfies PPL-SPEC-000997
  \brief \relates Parma_Polyhedra_Library::Concrete_Expression
  Helper function used by <CODE>linearize</CODE> to linearize a
  division of floating point expressions.

  Makes \p result become the linearization of \p bop_expr in the given
  composite abstract store.

  After denominator validation, an unbounded numerator coefficient causes
  refusal before relative error is constructed. A sign-separated unbounded
  denominator remains admitted when the selected interval division supports
  it; boundedness is required of the numerator coefficients, not of that
  denominator interval.

  \tparam Target
  A type template parameter specifying the instantiation of
  Concrete_Expression to be used.

  \tparam FP_Interval_Type
  A type template parameter for the intervals used in the abstract domain.
  The interval bounds should have a floating point type.

  \return
  <CODE>true</CODE> if the linearization succeeded,
  <CODE>false</CODE> otherwise.

  \param bop_expr
  The binary operator concrete expression to linearize.
  Its binary operator type must be <CODE>DIV</CODE>.

  \param oracle
  The FP_Oracle to be queried.

  \param lf_store
  The linear form abstract store.

  \param result
  The modified linear form.

  \par Linearization of division floating-point expressions
  Let \f$i + \sum_{v \in \cV}i_{v}v \f$ and
  \f$i' + \sum_{v \in \cV}i'_{v}v \f$
  be two linear forms, \f$\aslf\f$ and \f$\adivlf\f$ two sound abstract
  operator on linear forms such that:
  \f[
  \left(i + \sum_{v \in \cV}i_{v}v\right)
  \aslf
  \left(i' + \sum_{v \in \cV}i'_{v}v\right)
  =
  \left(i \asifp i'\right)
  + \sum_{v \in \cV}\left(i_{v} \asifp i'_{v}\right)v,
  \f]
  \f[
  \left(i + \sum_{v \in \cV}i_{v}v\right)
  \adivlf
  i'
  =
  \left(i \adivifp i'\right)
  + \sum_{v \in \cV}\left(i_{v} \adivifp i'\right)v.
  \f]
  Given an expression \f$e_{1} \oslash [a, b]\f$ and a composite
  abstract store \f$\left \llbracket \rho^{\#}, \rho^{\#}_l \right
  \rrbracket\f$,
  we construct the interval linear form
  \f$
  \linexprenv{e_{1} \oslash [a, b]}{\rho^{\#}}{\rho^{\#}_l}
  \f$
  as follows:
  \f[
  \linexprenv{e_{1} \oslash [a, b]}{\rho^{\#}}{\rho^{\#}_l}
  =
  \left(\linexprenv{e_{1}}{\rho^{\#}}{\rho^{\#}_l}
  \adivlf
  [a, b]\right)
  \aslf
  \left(\varepsilon_{\mathbf{f}}\left(
  \linexprenv{e_{1}}{\rho^{\#}}{\rho^{\#}_l}
  \right)
  \adivlf
  [a, b]\right)
  \aslf
  mf_{\mathbf{f}}[-1, 1],
  \f]
  given an expression \f$e_{1} \oslash e_{2}\f$ and a composite
  abstract store \f$\left \llbracket \rho^{\#}, \rho^{\#}_l \right
  \rrbracket\f$, we construct the interval linear form
  \f$\linexprenv{e_{1} \oslash e_{2}}{\rho^{\#}}{\rho^{\#}_l}\f$
  as follows:
  \f[
  \linexprenv{e_{1} \oslash e_{2}}{\rho^{\#}}{\rho^{\#}_l}
  =
  \linexprenv{e_{1} \oslash \iota\left(
  \linexprenv{e_{2}}{\rho^{\#}}{\rho^{\#}_l}
  \right)\rho^{\#}}{\rho^{\#}}{\rho^{\#}_l},
  \f]
  where \f$\varepsilon_{\mathbf{f}}(l)\f$ is the relative error
  associated to \f$l\f$ (see method <CODE>relative_error</CODE> of
  class Linear_Form), \f$\iota(l)\rho^{\#}\f$ is the intervalization
  of \f$l\f$ (see method <CODE>intervalize</CODE> of class Linear_Form),
  and \f$mf_{\mathbf{f}}\f$ is a rounding error computed by function
  <CODE>compute_absolute_error</CODE>.
*/
template <typename Target, typename FP_Interval_Type>
inline bool
div_linearize(const Binary_Operator<Target>& bop_expr,
              const FP_Oracle<Target,FP_Interval_Type>& oracle,
              const std::map<dimension_type, Linear_Form<FP_Interval_Type> >& lf_store,
              Linear_Form<FP_Interval_Type>& result) {
  PPL_ASSERT(bop_expr.binary_operator() == Binary_Operator<Target>::DIV);

  typedef Linear_Form<FP_Interval_Type> FP_Linear_Form;

  FP_Linear_Form linearized_second_operand;
  if (!linearize(*(bop_expr.right_hand_side()), oracle, lf_store,
                 linearized_second_operand)) {
    return false;
  }
  FP_Interval_Type intervalized_second_operand;
  if (!linearized_second_operand.intervalize(oracle,
                                             intervalized_second_operand)) {
    return false;
  }
  // Check if we may divide by zero.
  if ((intervalized_second_operand.lower_is_boundary_infinity()
       || intervalized_second_operand.lower() <= 0) &&
      (intervalized_second_operand.upper_is_boundary_infinity()
       || intervalized_second_operand.upper() >= 0)) {
    return false;
  }
  if (!linearize(*(bop_expr.left_hand_side()), oracle, lf_store, result)) {
    return false;
  }

  Floating_Point_Format analyzed_format =
    bop_expr.type().floating_point_format();
  if (result.overflows()) {
    return false;
  }

  FP_Linear_Form rel_error;
  result.relative_error(analyzed_format, rel_error);
  result /= intervalized_second_operand;
  rel_error /= intervalized_second_operand;
  result += rel_error;
  FP_Interval_Type absolute_error =
                   compute_absolute_error<FP_Interval_Type>(analyzed_format);
  result += absolute_error;
  return !result.overflows();
}

namespace Implementation {

//! Whether a finite native value belongs to the modeled format's value set.
/*! @satisfies PPL-SPEC-001658
  \tparam Boundary A configured supported native binary floating type.
  \param value The native value to classify; nonfinite values are rejected.
  \param format One of the seven modeled floating-point formats.

  Binary formats include subnormals; hexadecimal formats use normalized
  radix-16 significands. Scaling the native frexp significand tests the
  appropriate integer lattice without converting to the target format.

  \return
  \c true if the finite value is representable exactly in the modeled
  format; \c false otherwise.
*/
template <typename Boundary>
bool cast_value_is_exact(Boundary value, Floating_Point_Format format) {
  if (!std::isfinite(value)) return false;
  if (value == 0) return true;
  int precision;
  int minimum_exponent;
  int maximum_exponent;
  bool hexadecimal = false;
  switch (format) {
  case IEEE754_HALF:
    precision = static_cast<int>(float_ieee754_half::MANTISSA_BITS) + 1;
    minimum_exponent = 1 - float_ieee754_half::EXPONENT_BIAS
      - static_cast<int>(float_ieee754_half::MANTISSA_BITS);
    maximum_exponent = float_ieee754_half::EXPONENT_BIAS + 1;
    break;
  case IEEE754_SINGLE:
    precision = static_cast<int>(float_ieee754_single::MANTISSA_BITS) + 1;
    minimum_exponent = 1 - float_ieee754_single::EXPONENT_BIAS
      - static_cast<int>(float_ieee754_single::MANTISSA_BITS);
    maximum_exponent = float_ieee754_single::EXPONENT_BIAS + 1;
    break;
  case IEEE754_DOUBLE:
    precision = static_cast<int>(float_ieee754_double::MANTISSA_BITS) + 1;
    minimum_exponent = 1 - float_ieee754_double::EXPONENT_BIAS
      - static_cast<int>(float_ieee754_double::MANTISSA_BITS);
    maximum_exponent = float_ieee754_double::EXPONENT_BIAS + 1;
    break;
  case IEEE754_QUAD:
    precision = static_cast<int>(float_ieee754_quad::MANTISSA_BITS) + 1;
    minimum_exponent = 1 - float_ieee754_quad::EXPONENT_BIAS
      - static_cast<int>(float_ieee754_quad::MANTISSA_BITS);
    maximum_exponent = float_ieee754_quad::EXPONENT_BIAS + 1;
    break;
  case INTEL_DOUBLE_EXTENDED:
    precision = static_cast<int>(float_intel_double_extended::MANTISSA_BITS) + 1;
    minimum_exponent = 1 - float_intel_double_extended::EXPONENT_BIAS
      - static_cast<int>(float_intel_double_extended::MANTISSA_BITS);
    maximum_exponent = float_intel_double_extended::EXPONENT_BIAS + 1;
    break;
  case IBM_SINGLE:
    precision = static_cast<int>(float_ibm_single::MANTISSA_BITS);
    minimum_exponent = -4 * (float_ibm_single::EXPONENT_BIAS + 1);
    maximum_exponent = 4 * (float_ibm_single::EXPONENT_BIAS - 1);
    hexadecimal = true;
    break;
  case IBM_DOUBLE:
    precision = static_cast<int>(float_ibm_double::MANTISSA_BITS);
    minimum_exponent = -4 * (float_ibm_double::EXPONENT_BIAS + 1);
    maximum_exponent = 4 * (float_ibm_double::EXPONENT_BIAS - 1);
    hexadecimal = true;
    break;
  default:
    return false;
  }
  int exponent;
  const Boundary fraction = std::frexp(value, &exponent);
  if (exponent <= minimum_exponent || exponent > maximum_exponent) {
    return false;
  }
  const int shift = hexadecimal
    ? precision + exponent - 4 * (exponent >= 0
                                  ? (exponent + 3) / 4 : exponent / 4)
    : std::min(precision, exponent - minimum_exponent);
  // A native significand already has at most this many binary digits.
  // Avoid unnecessary scaling, including overflow on a binary16 analyzer.
  if (shift >= std::numeric_limits<Boundary>::digits) {
    return true;
  }
  const Boundary scaled = std::ldexp(fraction, shift);
  // Equality with an integer-rounded value is independent of direction.
  if constexpr (std::numeric_limits<Boundary>::digits <= 64) {
    return scaled == std::rint(scaled);
  }
  else {
    return scaled == std::trunc(scaled);
  }
}

//! Certifies a constant closed enclosure as closed under rounding.
/*! @satisfies PPL-SPEC-001659
  \param form The affine enclosure whose represented value is preserved.
  \param format One of the seven modeled floating-point formats.

  The homogeneous coefficients must vanish and every finite endpoint must
  be an exact target value. Infinite bounds impose no additional restriction.
  Monotonicity of rounding then preserves the enclosure. Padded zero
  dimensions are allowed. False is inconclusive.

  \return
  \c true if rounding preserves the represented constant enclosure; \c false
  otherwise.
*/
template <typename Interval>
bool cast_interval_is_rounding_closed(const Linear_Form<Interval>& form,
                                      Floating_Point_Format format) {
  const Interval& constant = form.inhomogeneous_term();
  if (constant.is_empty() || !constant.is_topologically_closed()) {
    return false;
  }
  for (dimension_type i = form.space_dimension(); i-- > 0; ) {
    if (form.coefficient(Variable(i)) != 0) return false;
  }
  using Boundary = typename Interval::boundary_type;
  if constexpr (std::is_floating_point_v<Boundary>) {
    return (constant.lower_is_boundary_infinity()
            || cast_value_is_exact(constant.lower(), format))
      && (constant.upper_is_boundary_infinity() || constant.is_singleton()
          || cast_value_is_exact(constant.upper(), format));
  }
  return false;
}

} // namespace Implementation

/*! @satisfies PPL-SPEC-000998
  \brief \relates Parma_Polyhedra_Library::Concrete_Expression
  Helper function used by <CODE>linearize</CODE> to linearize a cast
  floating point expression.

  Makes \p result become the linearization of \p cast_expr in the given
  composite abstract store.

  When cast error is needed, an unbounded coefficient causes refusal before
  relative error is constructed. Error-free widening and exact constant
  cases retain their existing result without this extra restriction.

  \tparam Target
  A type template parameter specifying the instantiation of
  Concrete_Expression to be used.

  \tparam FP_Interval_Type
  A type template parameter for the intervals used in the abstract domain.
  The interval bounds should have a floating point type.

  \return
  <CODE>true</CODE> if the linearization succeeded,
  <CODE>false</CODE> otherwise.

  \param cast_expr
  The cast operator concrete expression to linearize.

  \param oracle
  The FP_Oracle to be queried.

  \param lf_store
  The linear form abstract store.

  \param result
  The modified linear form.
*/
template <typename Target, typename FP_Interval_Type>
inline bool
cast_linearize(const Cast_Operator<Target>& cast_expr,
               const FP_Oracle<Target,FP_Interval_Type>& oracle,
               const std::map<dimension_type, Linear_Form<FP_Interval_Type> >& lf_store,
               Linear_Form<FP_Interval_Type>& result) {
  typedef typename FP_Interval_Type::boundary_type analyzer_format;
  typedef Linear_Form<FP_Interval_Type> FP_Linear_Form;

  Floating_Point_Format analyzed_format =
    cast_expr.type().floating_point_format();
  const Concrete_Expression<Target>* cast_arg = cast_expr.argument();
  if (cast_arg->type().is_floating_point()) {
    if (!linearize(*cast_arg, oracle, lf_store, result)) {
      return false;
    }
    if (!is_less_precise_than(analyzed_format,
                              cast_arg->type().floating_point_format())
        || Implementation::cast_interval_is_rounding_closed(result, analyzed_format)) {
      // This enclosure already contains all rounded results.
      return true;
    }
  }
  else {
    FP_Interval_Type expr_value;
    if (!oracle.get_integer_expr_value(*cast_arg, expr_value))
      return false;
    // Target rounding fixes every finite native endpoint when the target
    // contains the analyzer's value set. Close excluded endpoints first.
    const bool contains_analyzer_values = !is_less_precise_than(
      analyzed_format, Float<analyzer_format>::Binary::floating_point_format);
    if (contains_analyzer_values) {
      expr_value.topological_closure_assign();
    }
    result = FP_Linear_Form(expr_value);
    if (contains_analyzer_values
        || Implementation::cast_interval_is_rounding_closed(result, analyzed_format)) {
      // This enclosure already contains all rounded results.
      return true;
    }
  }

  if (result.overflows()) {
    return false;
  }

  FP_Linear_Form rel_error;
  result.relative_error(analyzed_format, rel_error);
  result += rel_error;
  FP_Interval_Type absolute_error =
                   compute_absolute_error<FP_Interval_Type>(analyzed_format);
  result += absolute_error;
  return !result.overflows();
}

//! Linearizes a floating point expression.
/*! @satisfies PPL-SPEC-000991
  @satisfies PPL-SPEC-000992
  @satisfies PPL-SPEC-000993
  @satisfies PPL-SPEC-000999
  \relates Parma_Polyhedra_Library::Concrete_Expression
  Makes \p result become a linear form that correctly approximates the
  value of \p expr in the given composite abstract store.

  \tparam Target
  A type template parameter specifying the instantiation of
  Concrete_Expression to be used.

  \tparam FP_Interval_Type
  A type template parameter for the intervals used in the abstract domain.
  The interval bounds should have a floating point type.

  \return
  <CODE>true</CODE> if the linearization succeeded,
  <CODE>false</CODE> otherwise.

  \param expr
  The concrete expression to linearize.

  \param oracle
  The FP_Oracle to be queried.

  \param lf_store
  The linear form abstract store.

  \param result
  Becomes the linearized expression.

  Formally, if \p expr represents the expression \f$e\f$ and
  \p lf_store represents the linear form abstract store \f$\rho^{\#}_l\f$,
  then \p result will become \f$\linexprenv{e}{\rho^{\#}}{\rho^{\#}_l}\f$
  if the linearization succeeds.
*/
template <typename Target, typename FP_Interval_Type>
bool
linearize(const Concrete_Expression<Target>& expr,
          const FP_Oracle<Target,FP_Interval_Type>& oracle,
          const std::map<dimension_type, Linear_Form<FP_Interval_Type> >& lf_store,
          Linear_Form<FP_Interval_Type>& result) {
  typedef typename FP_Interval_Type::boundary_type analyzer_format;
  typedef Linear_Form<FP_Interval_Type> FP_Linear_Form;
  typedef std::map<dimension_type, FP_Linear_Form>
    FP_Linear_Form_Abstract_Store;

  PPL_ASSERT(expr.type().is_floating_point());
  // Check that analyzer_format is a floating point type.
  static_assert(!std::numeric_limits<analyzer_format>::is_exact,
                "linearize<Target, FP_Interval_Type>:"
                " FP_Interval_Type is not the type of an interval with floating point boundaries.");

  switch(expr.kind()) {
  case Integer_Constant<Target>::KIND:
    PPL_UNREACHABLE;
  case Floating_Point_Constant<Target>::KIND:
  {
    const Floating_Point_Constant<Target>* fpc_expr =
      expr.template as<Floating_Point_Constant>();
    FP_Interval_Type constant_value;
    if (!oracle.get_fp_constant_value(*fpc_expr, constant_value)) {
      return false;
    }
    result = FP_Linear_Form(constant_value);
    return true;
  }
  case Unary_Operator<Target>::KIND:
  {
    const Unary_Operator<Target>* uop_expr =
      expr.template as<Unary_Operator>();
    switch (uop_expr->unary_operator()) {
    case Unary_Operator<Target>::UPLUS:
      return linearize(*(uop_expr->argument()), oracle, lf_store, result);
    case Unary_Operator<Target>::UMINUS:
      if (!linearize(*(uop_expr->argument()), oracle, lf_store, result)) {
        return false;
      }

      result.negate();
      return true;
    case Unary_Operator<Target>::BNOT:
      throw std::runtime_error(
        "linearize(): bitwise complement is unsupported "
        "for floating-point expressions");
      break;
    default:
      PPL_UNREACHABLE;
    }
    break;
  }
  case Binary_Operator<Target>::KIND:
  {
    const Binary_Operator<Target>* bop_expr =
      expr.template as<Binary_Operator>();
    switch (bop_expr->binary_operator()) {
    case Binary_Operator<Target>::ADD:
      return add_linearize(*bop_expr, oracle, lf_store, result);
    case Binary_Operator<Target>::SUB:
      return sub_linearize(*bop_expr, oracle, lf_store, result);
    case Binary_Operator<Target>::MUL:
      return mul_linearize(*bop_expr, oracle, lf_store, result);
    case Binary_Operator<Target>::DIV:
      return div_linearize(*bop_expr, oracle, lf_store, result);
    case Binary_Operator<Target>::REM:
    case Binary_Operator<Target>::BAND:
    case Binary_Operator<Target>::BOR:
    case Binary_Operator<Target>::BXOR:
    case Binary_Operator<Target>::LSHIFT:
    case Binary_Operator<Target>::RSHIFT:
      // Integer remainder, bitwise and shift expressions are evaluated by
      // the integer oracle when enclosed by a floating cast. They are not
      // floating-result operations supported by this dispatcher.
      return false;
    default:
      PPL_UNREACHABLE;
    }
    break;
  }
  case Approximable_Reference<Target>::KIND:
  {
    const Approximable_Reference<Target>* ref_expr =
      expr.template as<Approximable_Reference>();
    std::set<dimension_type> associated_dimensions;
    if (!oracle.get_associated_dimensions(*ref_expr, associated_dimensions)
        || associated_dimensions.empty()) {
      /*
        We were unable to find any associated space dimension:
        linearization fails.
      */
      return false;
    }

    if (associated_dimensions.size() == 1) {
      /* If a linear form associated to the only referenced
         space dimension exists in lf_store, return that form.
         Otherwise, return the simplest linear form. */
      dimension_type variable_index = *associated_dimensions.begin();
      PPL_ASSERT(variable_index != not_a_dimension());

      typename FP_Linear_Form_Abstract_Store::const_iterator
        variable_value = lf_store.find(variable_index);
      if (variable_value == lf_store.end()) {
        result = FP_Linear_Form(Variable(variable_index));
        return true;
      }

      result = FP_Linear_Form(variable_value->second);
      // The caller supplies this map and may insert an unbounded form.
      // There is no bounded-store invariant enforced by this interface.
      return !result.overflows();
    }

    /*
      Here associated_dimensions.size() > 1. Try to return the LUB
      of all intervals associated to each space dimension.
    */
    PPL_ASSERT(associated_dimensions.size() > 1);
    std::set<dimension_type>::const_iterator i
      = associated_dimensions.begin();
    std::set<dimension_type>::const_iterator i_end
      = associated_dimensions.end();
    FP_Interval_Type lub(EMPTY);
    for (; i != i_end; ++i) {
      FP_Interval_Type curr_int;
      PPL_ASSERT(*i != not_a_dimension());
      if (!oracle.get_interval(*i, curr_int)) {
        return false;
      }

      lub.join_assign(curr_int);
    }

    result = FP_Linear_Form(lub);
    return !result.overflows();
  }
  case Cast_Operator<Target>::KIND:
  {
    const Cast_Operator<Target>* cast_expr =
      expr.template as<Cast_Operator>();
    return cast_linearize(*cast_expr, oracle, lf_store, result);
  }
  default:
    PPL_UNREACHABLE;
  }

  PPL_UNREACHABLE;
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_LINEARIZE_HH)

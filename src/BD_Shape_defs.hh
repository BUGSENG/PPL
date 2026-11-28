/* BD_Shape class declaration.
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

#ifndef PPL_BD_SHAPE_DEFS_HH
#define PPL_BD_SHAPE_DEFS_HH 1

#include "BD_Shape_types.hh"
#include "globals_defs.hh"
#include "Constraint_types.hh"
#include "Generator_types.hh"
#include "Congruence_types.hh"
#include "Linear_Expression_types.hh"
#include "Constraint_System_types.hh"
#include "Generator_System_types.hh"
#include "Congruence_System_types.hh"
#include "Poly_Con_Relation_types.hh"
#include "Poly_Gen_Relation_types.hh"
#include "Polyhedron_types.hh"
#include "Box_types.hh"
#include "Grid_types.hh"
#include "Octagonal_Shape_types.hh"
#include "Variable_defs.hh"
#include "Variables_Set_types.hh"
#include "DB_Matrix_defs.hh"
#include "DB_Row_defs.hh"
#include "Checked_Number_defs.hh"
#include "WRD_coefficient_types_defs.hh"
#include "Bit_Matrix_defs.hh"
#include "Coefficient_defs.hh"
#include "Interval_types.hh"
#include "Linear_Form_types.hh"
#include <cstddef>
#include <iosfwd>
#include <vector>

namespace Parma_Polyhedra_Library {

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::BD_Shape
  Writes a textual representation of \p bds on \p s:
  <CODE>false</CODE> is written if \p bds is an empty polyhedron;
  <CODE>true</CODE> is written if \p bds is the universe polyhedron;
  a system of constraints defining \p bds is written otherwise,
  all constraints separated by ", ".

  \param s
  The stream to which the representation is written.
  \param bds
  The bounded-difference shape operand.
  \return
  The output stream, after insertion.
*/
template <typename T>
std::ostream&
operator<<(std::ostream& s, const BD_Shape<T>& bds);

} // namespace IO_Operators

/*! \brief
  Swaps \p x with \p y.

  \relates BD_Shape

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
template <typename T>
void swap(BD_Shape<T>& x, BD_Shape<T>& y);

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are the same BDS.

  \relates BD_Shape
  Note that \p x and \p y may be dimension-incompatible shapes:
  in this case, the value <CODE>false</CODE> is returned.

  Inequality expressions negate this comparison through C++20 rewriting.

  \param x
  The bounded-difference shape operand.
  \param y
  The bounded-difference shape operand.
  \return
  <CODE>true</CODE> if and only if \p x and \p y are the same BDS.
*/
template <typename T>
bool operator==(const BD_Shape<T>& x, const BD_Shape<T>& y);

/*! \brief
  Computes a directed rectilinear distance of selected bound tables.

  For equal dimensions, store a bound on the sum of absolute coordinate
  differences of the shortest-path-normalized bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Use every ordered
  off-diagonal bound. Matching positive infinities contribute zero, an
  unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. Use three Checked_Number<To, Extended_Number_Policy> workspaces.
  Rounded closure tables need not be canonical or independent of
  representation history.

  \relates BD_Shape
  @satisfies PPL-SPEC-001142
  @satisfies PPL-SPEC-001145

  \param r
  Receives the computed distance approximation.
  \param x
  The bounded-difference shape operand.
  \param y
  The bounded-difference shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  For equal dimensions, store a bound on the sum of absolute coordinate
  differences of the shortest-path-normalized bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Use every ordered
  off-diagonal bound. Matching positive infinities contribute zero, an
  unmatched one positive infinity.
*/
template <typename To, typename T>
bool rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const BD_Shape<T>& x,
                                 const BD_Shape<T>& y,
                                 Rounding_Dir dir);

/*! \brief
  Computes a directed rectilinear distance of selected bound tables.

  For equal dimensions, store a bound on the sum of absolute coordinate
  differences of the shortest-path-normalized bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Use every ordered
  off-diagonal bound. Matching positive infinities contribute zero, an
  unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. Use three Checked_Number<Temp, Extended_Number_Policy> workspaces.
  Rounded closure tables need not be canonical or independent of
  representation history.

  \relates BD_Shape
  @satisfies PPL-SPEC-001142
  @satisfies PPL-SPEC-001145

  \param r
  Receives the computed distance approximation.
  \param x
  The bounded-difference shape operand.
  \param y
  The bounded-difference shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  For equal dimensions, store a bound on the sum of absolute coordinate
  differences of the shortest-path-normalized bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Use every ordered
  off-diagonal bound. Matching positive infinities contribute zero, an
  unmatched one positive infinity.
*/
template <typename Temp, typename To, typename T>
bool rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const BD_Shape<T>& x,
                                 const BD_Shape<T>& y,
                                 Rounding_Dir dir);

/*! \brief
  Computes a directed rectilinear distance of selected bound tables.

  For equal dimensions, store a bound on the sum of absolute coordinate
  differences of the shortest-path-normalized bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Use every ordered
  off-diagonal bound. Matching positive infinities contribute zero, an
  unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. The supplied workspaces must be pairwise distinct and disjoint
  from source-owned storage. r must also be disjoint from sources, but may
  overlap one workspace or its compatible raw storage. Rounded closure
  tables need not be canonical or independent of representation history.

  \relates BD_Shape
  @satisfies PPL-SPEC-001142
  @satisfies PPL-SPEC-001145

  \param r
  Receives the computed distance approximation.
  \param x
  The bounded-difference shape operand.
  \param y
  The bounded-difference shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \param tmp0
  Scratch storage for intermediate arithmetic.
  \param tmp1
  Scratch storage for intermediate arithmetic.
  \param tmp2
  Scratch storage for intermediate arithmetic.
  \return
  For equal dimensions, store a bound on the sum of absolute coordinate
  differences of the shortest-path-normalized bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Use every ordered
  off-diagonal bound. Matching positive infinities contribute zero, an
  unmatched one positive infinity.
*/
template <typename Temp, typename To, typename T>
bool rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const BD_Shape<T>& x,
                                 const BD_Shape<T>& y,
                                 Rounding_Dir dir,
                                 Temp& tmp0,
                                 Temp& tmp1,
                                 Temp& tmp2);

/*! \brief
  Computes a directed Euclidean distance of selected bound tables.

  For equal dimensions, store a bound on the square root of the sum of
  squared coordinate differences of the shortest-path-normalized bound
  tables. Return true on successful numerical completion; this does not
  certify exactness. Different dimensions return false before changing r or
  caller-supplied workspaces. Two empty values have distance zero; exactly
  one empty value gives positive infinity, including in dimension zero. Use
  every ordered off-diagonal bound. Matching positive infinities contribute
  zero, an unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. Use three Checked_Number<To, Extended_Number_Policy> workspaces.
  Rounded closure tables need not be canonical or independent of
  representation history.

  \relates BD_Shape
  @satisfies PPL-SPEC-001143
  @satisfies PPL-SPEC-001145

  \param r
  Receives the computed distance approximation.
  \param x
  The bounded-difference shape operand.
  \param y
  The bounded-difference shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  For equal dimensions, store a bound on the square root of the sum of
  squared coordinate differences of the shortest-path-normalized bound
  tables. Return true on successful numerical completion; this does not
  certify exactness. Different dimensions return false before changing r or
  caller-supplied workspaces. Two empty values have distance zero; exactly
  one empty value gives positive infinity, including in dimension zero. Use
  every ordered off-diagonal bound. Matching positive infinities contribute
  zero, an unmatched one positive infinity.
*/
template <typename To, typename T>
bool euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                               const BD_Shape<T>& x,
                               const BD_Shape<T>& y,
                               Rounding_Dir dir);

/*! \brief
  Computes a directed Euclidean distance of selected bound tables.

  For equal dimensions, store a bound on the square root of the sum of
  squared coordinate differences of the shortest-path-normalized bound
  tables. Return true on successful numerical completion; this does not
  certify exactness. Different dimensions return false before changing r or
  caller-supplied workspaces. Two empty values have distance zero; exactly
  one empty value gives positive infinity, including in dimension zero. Use
  every ordered off-diagonal bound. Matching positive infinities contribute
  zero, an unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. Use three Checked_Number<Temp, Extended_Number_Policy> workspaces.
  Rounded closure tables need not be canonical or independent of
  representation history.

  \relates BD_Shape
  @satisfies PPL-SPEC-001143
  @satisfies PPL-SPEC-001145

  \param r
  Receives the computed distance approximation.
  \param x
  The bounded-difference shape operand.
  \param y
  The bounded-difference shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  For equal dimensions, store a bound on the square root of the sum of
  squared coordinate differences of the shortest-path-normalized bound
  tables. Return true on successful numerical completion; this does not
  certify exactness. Different dimensions return false before changing r or
  caller-supplied workspaces. Two empty values have distance zero; exactly
  one empty value gives positive infinity, including in dimension zero. Use
  every ordered off-diagonal bound. Matching positive infinities contribute
  zero, an unmatched one positive infinity.
*/
template <typename Temp, typename To, typename T>
bool euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                               const BD_Shape<T>& x,
                               const BD_Shape<T>& y,
                               Rounding_Dir dir);

/*! \brief
  Computes a directed Euclidean distance of selected bound tables.

  For equal dimensions, store a bound on the square root of the sum of
  squared coordinate differences of the shortest-path-normalized bound
  tables. Return true on successful numerical completion; this does not
  certify exactness. Different dimensions return false before changing r or
  caller-supplied workspaces. Two empty values have distance zero; exactly
  one empty value gives positive infinity, including in dimension zero. Use
  every ordered off-diagonal bound. Matching positive infinities contribute
  zero, an unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. The supplied workspaces must be pairwise distinct and disjoint
  from source-owned storage. r must also be disjoint from sources, but may
  overlap one workspace or its compatible raw storage. Rounded closure
  tables need not be canonical or independent of representation history.

  \relates BD_Shape
  @satisfies PPL-SPEC-001143
  @satisfies PPL-SPEC-001145

  \param r
  Receives the computed distance approximation.
  \param x
  The bounded-difference shape operand.
  \param y
  The bounded-difference shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \param tmp0
  Scratch storage for intermediate arithmetic.
  \param tmp1
  Scratch storage for intermediate arithmetic.
  \param tmp2
  Scratch storage for intermediate arithmetic.
  \return
  For equal dimensions, store a bound on the square root of the sum of
  squared coordinate differences of the shortest-path-normalized bound
  tables. Return true on successful numerical completion; this does not
  certify exactness. Different dimensions return false before changing r or
  caller-supplied workspaces. Two empty values have distance zero; exactly
  one empty value gives positive infinity, including in dimension zero. Use
  every ordered off-diagonal bound. Matching positive infinities contribute
  zero, an unmatched one positive infinity.
*/
template <typename Temp, typename To, typename T>
bool euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                               const BD_Shape<T>& x,
                               const BD_Shape<T>& y,
                               Rounding_Dir dir,
                               Temp& tmp0,
                               Temp& tmp1,
                               Temp& tmp2);

/*! \brief
  Computes a directed maximum-coordinate distance of selected bound tables.

  For equal dimensions, store a bound on the largest absolute coordinate
  difference of the shortest-path-normalized bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Use every ordered
  off-diagonal bound. Matching positive infinities contribute zero, an
  unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. Use three Checked_Number<To, Extended_Number_Policy> workspaces.
  Rounded closure tables need not be canonical or independent of
  representation history.

  \relates BD_Shape
  @satisfies PPL-SPEC-001144
  @satisfies PPL-SPEC-001145

  \param r
  Receives the computed distance approximation.
  \param x
  The bounded-difference shape operand.
  \param y
  The bounded-difference shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  For equal dimensions, store a bound on the largest absolute coordinate
  difference of the shortest-path-normalized bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Use every ordered
  off-diagonal bound. Matching positive infinities contribute zero, an
  unmatched one positive infinity.
*/
template <typename To, typename T>
bool l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                const BD_Shape<T>& x,
                                const BD_Shape<T>& y,
                                Rounding_Dir dir);

/*! \brief
  Computes a directed maximum-coordinate distance of selected bound tables.

  For equal dimensions, store a bound on the largest absolute coordinate
  difference of the shortest-path-normalized bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Use every ordered
  off-diagonal bound. Matching positive infinities contribute zero, an
  unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. Use three Checked_Number<Temp, Extended_Number_Policy> workspaces.
  Rounded closure tables need not be canonical or independent of
  representation history.

  \relates BD_Shape
  @satisfies PPL-SPEC-001144
  @satisfies PPL-SPEC-001145

  \param r
  Receives the computed distance approximation.
  \param x
  The bounded-difference shape operand.
  \param y
  The bounded-difference shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  For equal dimensions, store a bound on the largest absolute coordinate
  difference of the shortest-path-normalized bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Use every ordered
  off-diagonal bound. Matching positive infinities contribute zero, an
  unmatched one positive infinity.
*/
template <typename Temp, typename To, typename T>
bool l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                const BD_Shape<T>& x,
                                const BD_Shape<T>& y,
                                Rounding_Dir dir);

/*! \brief
  Computes a directed maximum-coordinate distance of selected bound tables.

  For equal dimensions, store a bound on the largest absolute coordinate
  difference of the shortest-path-normalized bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Use every ordered
  off-diagonal bound. Matching positive infinities contribute zero, an
  unmatched one positive infinity.

  Finite differences require ROUND_DOWN or ROUND_UP, optionally strict, and
  supported intermediate conversions and arithmetic. All occurrences use
  source values on entry; logically const normalization may update source
  caches. The supplied workspaces must be pairwise distinct and disjoint
  from source-owned storage. r must also be disjoint from sources, but may
  overlap one workspace or its compatible raw storage. Rounded closure
  tables need not be canonical or independent of representation history.

  \relates BD_Shape
  @satisfies PPL-SPEC-001144
  @satisfies PPL-SPEC-001145

  \param r
  Receives the computed distance approximation.
  \param x
  The bounded-difference shape operand.
  \param y
  The bounded-difference shape operand.
  \param dir
  The rounding direction and associated checking flags.
  \param tmp0
  Scratch storage for intermediate arithmetic.
  \param tmp1
  Scratch storage for intermediate arithmetic.
  \param tmp2
  Scratch storage for intermediate arithmetic.
  \return
  For equal dimensions, store a bound on the largest absolute coordinate
  difference of the shortest-path-normalized bound tables. Return true on
  successful numerical completion; this does not certify exactness.
  Different dimensions return false before changing r or caller-supplied
  workspaces. Two empty values have distance zero; exactly one empty value
  gives positive infinity, including in dimension zero. Use every ordered
  off-diagonal bound. Matching positive infinities contribute zero, an
  unmatched one positive infinity.
*/
template <typename Temp, typename To, typename T>
bool l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                const BD_Shape<T>& x,
                                const BD_Shape<T>& y,
                                Rounding_Dir dir,
                                Temp& tmp0,
                                Temp& tmp1,
                                Temp& tmp2);

// This class contains some helper functions that need to be friends of
// Linear_Expression.
/*!
  @satisfies PPL-SPEC-001061
*/
class BD_Shape_Helpers {
public:
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    Decodes a constant, unary or equal-opposite-coefficient difference row.

    Require c_num_vars, c_first_var and c_second_var initially zero. True
    recognizes only the homogeneous syntax; it does not check strictness,
    consistency or the source relation kind. False may leave partial
    outputs. Negation of a coefficient must be representable.

    \return
    True for the admitted homogeneous syntax, false otherwise.

    \param c
    The live valid constraint whose public expression is inspected.

    \param c_num_vars
    Receives zero, one or two on success.

    \param c_first_var
    On a nonconstant success, receives the first nonzero expression slot:
    Variable i has slot i+1, with zero reserved for the anchor.

    \param c_second_var
    Receives the second nonzero expression slot for a binary row, or zero
    for a unary row. It has no coordinate meaning for a constant row.

    \param c_coeff
    On a nonconstant success, receives the negation of the first nonzero
    coefficient, equal to the second coefficient in a binary row.

    \relates BD_Shape
  */
  #endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  static bool extract_bounded_difference(const Constraint& c,
                                         dimension_type& c_num_vars,
                                         dimension_type& c_first_var,
                                         dimension_type& c_second_var,
                                         Coefficient& c_coeff);
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Extracts leader indices from the predecessor relation.

  \relates BD_Shape
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
void compute_leader_indices(const std::vector<dimension_type>& predecessor,
                            std::vector<dimension_type>& indices);

} // namespace Parma_Polyhedra_Library

/*! \brief
  A bounded difference shape.

  \ingroup PPL_CXX_interface
  The class template BD_Shape<T> allows for the efficient representation
  of a restricted kind of <EM>topologically closed</EM> convex polyhedra
  called <EM>bounded difference shapes</EM> (BDSs, for short).
  The name comes from the fact that the closed affine half-spaces that
  characterize the polyhedron can be expressed by constraints of the form
  \f$\pm x_i \leq k\f$ or \f$x_i - x_j \leq k\f$, where the inhomogeneous
  term \f$k\f$ is a rational number.

  Based on the class template type parameter \p T, a family of extended
  numbers is built and used to approximate the inhomogeneous term of
  bounded differences. These extended numbers provide a representation
  for the value \f$+\infty\f$, as well as <EM>rounding-aware</EM>
  implementations for several arithmetic functions.
  The value of the type parameter \p T may be one of the following:
    - a bounded precision integer type (e.g., \c int32_t or \c int64_t);
    - a bounded precision floating point type (e.g., \c float or \c double);
    - an unbounded integer or rational type, as provided by GMP
      (i.e., \c mpz_class or \c mpq_class).

  The user interface for BDSs is meant to be as similar as possible to
  the one developed for the polyhedron class C_Polyhedron.

  For coefficient types whose arithmetic can round or overflow,
  shortest-path closure is computed using outward approximations.
  This computation need not be idempotent: another application may
  tighten derived bounds without changing the represented shape.

  The domain of BD shapes <EM>optimally supports</EM>:
    - tautological and inconsistent constraints and congruences;
    - bounded difference constraints;
    - non-proper congruences (i.e., equalities) that are expressible
      as bounded-difference constraints.

  Depending on the method, using a constraint or congruence that is not
  optimally supported by the domain will either raise an exception or
  result in a (possibly non-optimal) upward approximation.

  A constraint is a bounded difference if it has the form
    \f[
      a_i x_i - a_j x_j \relsym b
    \f]
  where \f$\mathord{\relsym} \in \{ \leq, =, \geq \}\f$ and
  \f$a_i\f$, \f$a_j\f$, \f$b\f$ are integer coefficients such that
  \f$a_i = 0\f$, or \f$a_j = 0\f$, or \f$a_i = a_j\f$.
  The user is warned that the above bounded difference Constraint object
  will be mapped into a \e correct and \e optimal approximation that,
  depending on the expressive power of the chosen template argument \p T,
  may loose some precision. Also note that strict constraints are not
  bounded differences.

  For instance, a Constraint object encoding \f$3x - 3y \leq 1\f$ will be
  approximated by:
    - \f$x - y \leq 1\f$,
      if \p T is a (bounded or unbounded) integer type;
    - \f$x - y \leq \frac{1}{3}\f$,
      if \p T is the unbounded rational type \c mpq_class;
    - \f$x - y \leq k\f$, where \f$k > \frac{1}{3}\f$,
      if \p T is a floating point type (having no exact representation
      for \f$\frac{1}{3}\f$).

  On the other hand, depending from the context, a Constraint object
  encoding \f$3x - y \leq 1\f$ will be either upward approximated
  (e.g., by safely ignoring it) or it will cause an exception.

  In the following examples it is assumed that the type argument \p T
  is one of the possible instances listed above and that variables
  <CODE>x</CODE>, <CODE>y</CODE> and <CODE>z</CODE> are defined
  (where they are used) as follows:
  \code
    Variable x(0);
    Variable y(1);
    Variable z(2);
  \endcode

  \par Example 1
  The following code builds a BDS corresponding to a cube in \f$\Rset^3\f$,
  given as a system of constraints:
  \code
    Constraint_System cs;
    cs.insert(x >= 0);
    cs.insert(x <= 1);
    cs.insert(y >= 0);
    cs.insert(y <= 1);
    cs.insert(z >= 0);
    cs.insert(z <= 1);
    BD_Shape<T> bd(cs);
  \endcode
  Since only those constraints having the syntactic form of a
  <EM>bounded difference</EM> are optimally supported, the following code
  will throw an exception (caused by constraints 7, 8 and 9):
  \code
    Constraint_System cs;
    cs.insert(x >= 0);
    cs.insert(x <= 1);
    cs.insert(y >= 0);
    cs.insert(y <= 1);
    cs.insert(z >= 0);
    cs.insert(z <= 1);
    cs.insert(x + y <= 0);      // 7
    cs.insert(x - z + x >= 0);  // 8
    cs.insert(3*z - y <= 1);    // 9
    BD_Shape<T> bd(cs);
  \endcode
  @satisfies PPL-SPEC-001056
*/
template <typename T>
class Parma_Polyhedra_Library::BD_Shape {
private:
  /*! \brief
    The (extended) numeric type of the inhomogeneous term of
    the inequalities defining a BDS.
  */
#ifndef NDEBUG
  typedef Checked_Number<T, Debug_WRD_Extended_Number_Policy> N;
#else
  typedef Checked_Number<T, WRD_Extended_Number_Policy> N;
#endif

public:
  /*! \brief
    The numeric base type upon which bounded differences are built.
    @satisfies PPL-SPEC-001056
  */
  typedef T coefficient_type_base;

  /*! \brief
    The (extended) numeric type of the inhomogeneous term of the
    inequalities defining a BDS.
    @satisfies PPL-SPEC-001056
  */
  typedef N coefficient_type;

  /*! \brief
    Returns the maximum space dimension that a BDS can handle.
    @satisfies PPL-SPEC-001057

    \return
    The maximum space dimension that a BDS can handle.
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns \c false indicating that this domain cannot recycle constraints.
    @satisfies PPL-SPEC-001061

    \return
    \c false indicating that this domain cannot recycle constraints.
  */
  static bool can_recycle_constraint_systems();

  /*! \brief
    Returns \c false indicating that this domain cannot recycle congruences.
    @satisfies PPL-SPEC-001062

    \return
    \c false indicating that this domain cannot recycle congruences.
  */
  static bool can_recycle_congruence_systems();

  //! \name Constructors, Assignment, Swap and Destructor
  //@{

  /*! \brief
    Builds a universe or empty BDS of the specified space dimension.

    \param num_dimensions
    The number of dimensions of the vector space enclosing the BDS;

    \param kind
    Specifies whether the universe or the empty BDS has to be built.

    \exception std::length_error
    Thrown if \p num_dimensions exceeds the maximum allowed space dimension.
    @satisfies PPL-SPEC-001057
  */
  explicit BD_Shape(dimension_type num_dimensions = 0,
                    Degenerate_Element kind = UNIVERSE);

  /*! \brief
    Ordinary copy constructor.

    The complexity argument is ignored.
    @satisfies PPL-SPEC-001058

    \param y
    The source value used to initialize this object.
    \param complexity
    The requested complexity bound for the conversion.
  */
  BD_Shape(const BD_Shape& y,
           Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a conservative, upward approximation of \p y.

    The complexity argument is ignored.

    \exception std::length_error
    Thrown if the space dimension of \p y exceeds the maximum
    allowed space dimension.
    @satisfies PPL-SPEC-001059

    \param y
    The source value used to initialize this object.
    \param complexity
    The requested complexity bound for the conversion.
  */
  template <typename U>
  explicit BD_Shape(const BD_Shape<U>& y,
                    Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a BDS from the system of constraints \p cs.

    The BDS inherits the space dimension of \p cs.

    \param cs
    A system of BD constraints.

    \exception std::invalid_argument
    Thrown if \p cs contains a constraint which is not optimally supported
    by the BD shape domain.

    \exception std::length_error
    Thrown if the space dimension of \p cs exceeds the maximum
    allowed space dimension.
    @satisfies PPL-SPEC-001061
  */
  explicit BD_Shape(const Constraint_System& cs);

  /*! \brief
    Builds a BDS from a system of congruences.

    The BDS inherits the space dimension of \p cgs

    \param cgs
    A system of congruences.

    \exception std::invalid_argument
    Thrown if \p cgs contains congruences which are not optimally
    supported by the BD shape domain.

    \exception std::length_error
    Thrown if the space dimension of \p cgs exceeds the maximum
    allowed space dimension.
    @satisfies PPL-SPEC-001062
  */
  explicit BD_Shape(const Congruence_System& cgs);

  /*! \brief
    Builds a BDS from the system of generators \p gs.

    Builds the smallest BDS containing the polyhedron defined by \p gs.
    The BDS inherits the space dimension of \p gs.

    The result is topologically closed, so closure points can determine
    included boundary points. For each supported unary or binary normal,
    points and closure points determine its finite upper bound; a ray with
    a positive scalar product or a line with a nonzero scalar product
    makes that bound unbounded. The result can lose relationships that
    are not expressible in the BDS domain. Bounds are rounded outwards
    when the coefficient type cannot represent them exactly.

    \exception std::invalid_argument
    Thrown if the system of generators is not empty but has no points.

    \exception std::length_error
    Thrown if the space dimension of \p gs exceeds the maximum
    allowed space dimension.
    @satisfies PPL-SPEC-001072

    \param gs
    The source generator system used to construct the object.
  */
  explicit BD_Shape(const Generator_System& gs);

  /*! \brief
    Builds a BDS from the polyhedron \p ph.

    Builds a BDS containing \p ph using algorithms whose complexity
    does not exceed the one specified by \p complexity.  If
    \p complexity is \p ANY_COMPLEXITY, then the BDS built is the
    smallest one containing \p ph.

    \exception std::length_error
    Thrown if the space dimension of \p ph exceeds the maximum
    allowed space dimension.
    @satisfies PPL-SPEC-001073

    \param ph
    The source polyhedron used to construct the object.
    \param complexity
    The requested complexity bound for the conversion.
  */
  explicit BD_Shape(const Polyhedron& ph,
                    Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a BDS out of a box.

    The BDS inherits the space dimension of the box.
    The built BDS is the most precise BDS that includes the box.

    \param box
    The box representing the BDS to be built.

    \param complexity
    This argument is ignored as the algorithm used has
    polynomial complexity.

    \exception std::length_error
    Thrown if the space dimension of \p box exceeds the maximum
    allowed space dimension.
    @satisfies PPL-SPEC-001074
  */
  template <typename Interval>
  explicit BD_Shape(const Box<Interval>& box,
                    Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a BDS out of a grid.

    The BDS inherits the space dimension of the grid.
    The built BDS is the most precise BDS that includes the grid.

    \param grid
    The grid used to build the BDS.

    \param complexity
    This argument is ignored as the algorithm used has
    polynomial complexity.

    \exception std::length_error
    Thrown if the space dimension of \p grid exceeds the maximum
    allowed space dimension.
    @satisfies PPL-SPEC-001075
  */
  explicit BD_Shape(const Grid& grid,
                    Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    Builds a BDS from an octagonal shape.

    The BDS inherits the space dimension of the octagonal shape.
    The built BDS is the most precise BDS that includes the octagonal shape.

    \param os
    The octagonal shape used to build the BDS.

    \param complexity
    This argument is ignored as the algorithm used has
    polynomial complexity.

    \exception std::length_error
    Thrown if the space dimension of \p os exceeds the maximum
    allowed space dimension.
    @satisfies PPL-SPEC-001076
  */
  template <typename U>
  explicit BD_Shape(const Octagonal_Shape<U>& os,
                    Complexity_Class complexity = ANY_COMPLEXITY);

  /*! \brief
    The assignment operator
    (\p *this and \p y can be dimension-incompatible).
    @satisfies PPL-SPEC-001058

    \param y
    The bounded-difference shape operand.
    \return
    A reference to \p *this after the update.
  */
  BD_Shape& operator=(const BD_Shape& y);

  /*! \brief
    Swaps \p *this with \p y
    (\p *this and \p y can be dimension-incompatible).
    @satisfies PPL-SPEC-001060

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(BD_Shape& y);

  /*! \brief
    Destructor.
    @satisfies PPL-SPEC-001058
  */
  ~BD_Shape();

  //@} Constructors, Assignment, Swap and Destructor

  //! \name Member Functions that Do Not Modify the BD_Shape
  //@{

  /*! \brief
    Returns the dimension of the vector space enclosing \p *this.
    @satisfies PPL-SPEC-001063

    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Returns \f$0\f$, if \p *this is empty; otherwise, returns the
    \ref Affine_Independence_and_Affine_Dimension "affine dimension"
    of \p *this.
    @satisfies PPL-SPEC-001063

    \return
    \f$0\f$, if \p *this is empty; otherwise, returns the \ref
    Affine_Independence_and_Affine_Dimension "affine dimension" of \p *this.
  */
  dimension_type affine_dimension() const;

  /*! \brief
    Returns an independently owned defining constraint system.

    Retains the ambient dimension and exact stored bound values. Combines
    certified opposing bounds into equalities where possible; if a reduced
    representation is available, exports its minimized system. Does not turn
    integer bound storage into an integer-coordinate domain.
    @satisfies PPL-SPEC-001064

    \return
    An independently owned defining constraint system.
  */
  Constraint_System constraints() const;

  /*! \brief
    Returns a minimized system of constraints defining \p *this.
    @satisfies PPL-SPEC-001064

    \return
    A minimized system of constraints defining \p *this.
  */
  Constraint_System minimized_constraints() const;

  /*! \brief
    Returns a system of (equality) congruences satisfied by \p *this.
    @satisfies PPL-SPEC-001064

    \return
    A system of (equality) congruences satisfied by \p *this.
  */
  Congruence_System congruences() const;

  /*! \brief
    Returns a minimal system of (equality) congruences
    satisfied by \p *this with the same affine dimension as \p *this.
    @satisfies PPL-SPEC-001064

    \return
    A minimal system of (equality) congruences satisfied by \p *this with
    the same affine dimension as \p *this.
  */
  Congruence_System minimized_congruences() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p expr is
    bounded from above in \p *this.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.
    @satisfies PPL-SPEC-001070

    \param expr
    The linear expression operand.
    \return
    <CODE>true</CODE> if and only if \p expr is bounded from above in \p
    *this.
  */
  bool bounds_from_above(const Linear_Expression& expr) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p expr is
    bounded from below in \p *this.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.
    @satisfies PPL-SPEC-001070

    \param expr
    The linear expression operand.
    \return
    <CODE>true</CODE> if and only if \p expr is bounded from below in \p
    *this.
  */
  bool bounds_from_below(const Linear_Expression& expr) const;

  /*! \brief
    Attempts to compute the supremum of \p expr in \p *this.
    Returns <CODE>true</CODE> when \p *this is not empty and a finite
    upper bound is obtained, subject to the approximation guarantees below.

    \param expr
    The linear expression to be maximized subject to \p *this;

    \param sup_n
    The numerator of the computed upper bound on the supremum;

    \param sup_d
    The denominator of the computed upper bound on the supremum;

    \param maximum
    <CODE>true</CODE> if and only if the actual supremum is also the maximum
    value; this does not certify that an approximate bound is attained.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    \exception std::overflow_error
    Thrown in checked coefficient configurations if the reduced numerator or
    denominator of the computed bound does not fit in <CODE>Coefficient</CODE>.

    If \p *this is empty, \p expr is not bounded from above,
    or overflow during closure prevents boundedness from being detected,
    <CODE>false</CODE> is returned and \p sup_n, \p sup_d
    and \p maximum are left untouched.

    The result is exact for unbounded exact coefficient types.
    For coefficient types whose arithmetic can round or overflow, this
    overload uses the computed closure approximation for bounded-difference
    expressions. The returned value may then be an upper approximation of
    the supremum, and overflow may prevent boundedness from being detected.
    The \p maximum flag refers to attainment of the actual supremum,
    not necessarily of its approximation. The overload returning a witness
    optimizes the represented constraint system using exact arithmetic.
    @satisfies PPL-SPEC-001070

    \return
    Attempts to compute the supremum of \p expr in \p *this. Returns
    <CODE>true</CODE> when \p *this is not empty and a finite upper bound is
    obtained, subject to the approximation guarantees below.
  */
  bool maximize(const Linear_Expression& expr,
                Coefficient& sup_n, Coefficient& sup_d, bool& maximum) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is not empty
    and \p expr is bounded from above in \p *this, in which case
    the supremum value and a point where \p expr reaches it are computed.

    \param expr
    The linear expression to be maximized subject to \p *this;

    \param sup_n
    The numerator of the supremum value;

    \param sup_d
    The denominator of the supremum value;

    \param maximum
    <CODE>true</CODE> if and only if the supremum is also the maximum value;

    \param g
    When maximization succeeds, will be assigned the point or
    closure point where \p expr reaches its supremum value.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty or \p expr is not bounded from above,
    <CODE>false</CODE> is returned and \p sup_n, \p sup_d, \p maximum
    and \p g are left untouched.
    @satisfies PPL-SPEC-001070

    \return
    <CODE>true</CODE> if and only if \p *this is not empty and \p expr is
    bounded from above in \p *this, in which case the supremum value and a
    point where \p expr reaches it are computed.
  */
  bool maximize(const Linear_Expression& expr,
                Coefficient& sup_n, Coefficient& sup_d, bool& maximum,
                Generator& g) const;

  /*! \brief
    Attempts to compute the infimum of \p expr in \p *this.
    Returns <CODE>true</CODE> when \p *this is not empty and a finite
    lower bound is obtained, subject to the approximation guarantees below.

    \param expr
    The linear expression to be minimized subject to \p *this;

    \param inf_n
    The numerator of the computed lower bound on the infimum;

    \param inf_d
    The denominator of the computed lower bound on the infimum;

    \param minimum
    <CODE>true</CODE> if and only if the actual infimum is also the minimum
    value; this does not certify that an approximate bound is attained.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    \exception std::overflow_error
    Thrown in checked coefficient configurations if the reduced numerator or
    denominator of the computed bound does not fit in <CODE>Coefficient</CODE>.

    If \p *this is empty, \p expr is not bounded from below,
    or overflow during closure prevents boundedness from being detected,
    <CODE>false</CODE> is returned and \p inf_n, \p inf_d
    and \p minimum are left untouched.

    The result is exact for unbounded exact coefficient types.
    For coefficient types whose arithmetic can round or overflow, this
    overload uses the computed closure approximation for bounded-difference
    expressions. The returned value may then be a lower approximation of
    the infimum, and overflow may prevent boundedness from being detected.
    The \p minimum flag refers to attainment of the actual infimum,
    not necessarily of its approximation. The overload returning a witness
    optimizes the represented constraint system using exact arithmetic.
    @satisfies PPL-SPEC-001070

    \return
    Attempts to compute the infimum of \p expr in \p *this. Returns
    <CODE>true</CODE> when \p *this is not empty and a finite lower bound is
    obtained, subject to the approximation guarantees below.
  */
  bool minimize(const Linear_Expression& expr,
                Coefficient& inf_n, Coefficient& inf_d, bool& minimum) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is not empty
    and \p expr is bounded from below in \p *this, in which case
    the infimum value and a point where \p expr reaches it are computed.

    \param expr
    The linear expression to be minimized subject to \p *this;

    \param inf_n
    The numerator of the infimum value;

    \param inf_d
    The denominator of the infimum value;

    \param minimum
    <CODE>true</CODE> if and only if the infimum is also the minimum value;

    \param g
    When minimization succeeds, will be assigned a point or
    closure point where \p expr reaches its infimum value.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty or \p expr is not bounded from below,
    <CODE>false</CODE> is returned and \p inf_n, \p inf_d, \p minimum
    and \p g are left untouched.
    @satisfies PPL-SPEC-001070

    \return
    <CODE>true</CODE> if and only if \p *this is not empty and \p expr is
    bounded from below in \p *this, in which case the infimum value and a
    point where \p expr reaches it are computed.
  */
  bool minimize(const Linear_Expression& expr,
                Coefficient& inf_n, Coefficient& inf_d, bool& minimum,
                Generator& g) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if there exist a
    unique value \p val such that \p *this
    saturates the equality <CODE>expr = val</CODE>.

    \param expr
    The linear expression for which the frequency is needed;

    \param freq_n
    If <CODE>true</CODE> is returned, the value is set to \f$0\f$;
    Present for interface compatibility with class Grid, where
    the \ref Grid_Frequency "frequency" can have a non-zero value;

    \param freq_d
    If <CODE>true</CODE> is returned, the value is set to \f$1\f$;

    \param val_n
    The numerator of \p val;

    \param val_d
    The denominator of \p val;

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If <CODE>false</CODE> is returned, then \p freq_n, \p freq_d,
    \p val_n and \p val_d are left untouched.
    @satisfies PPL-SPEC-001071

    \return
    <CODE>true</CODE> if and only if there exist a unique value \p val such
    that \p *this saturates the equality <CODE>expr = val</CODE>.
  */
  bool frequency(const Linear_Expression& expr,
                 Coefficient& freq_n, Coefficient& freq_d,
                 Coefficient& val_n, Coefficient& val_d) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this contains \p y.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
    @satisfies PPL-SPEC-001066

    \param y
    The bounded-difference shape operand.
    \return
    \c true if this represented set includes the other operand; \c false
    otherwise.
  */
  bool contains(const BD_Shape& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this strictly contains \p
    y.

    This is proper set inclusion: every point of \p y belongs to \p *this,
    and some point of \p *this does not belong to \p y. Equal sets never
    strictly contain one another. A nonempty set strictly contains the empty
    set, also in the zero-dimensional space.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
    @satisfies PPL-SPEC-001066

    \param y
    The bounded-difference shape operand.
    \return
    \c true if this represented set properly includes the other operand; \c
    false otherwise.
  */
  bool strictly_contains(const BD_Shape& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this and \p y are disjoint.

    \exception std::invalid_argument
    Thrown if \p x and \p y are topology-incompatible or
    dimension-incompatible.
    @satisfies PPL-SPEC-001066
  */
  bool is_disjoint_from(const BD_Shape& y) const;

  /*! \brief
    Returns the relations holding between \p *this and the constraint \p c.

    \exception std::invalid_argument
    Thrown if \p *this and constraint \p c are dimension-incompatible.
    @satisfies PPL-SPEC-001067

    \param c
    The constraint operand.
    \return
    The relations holding between \p *this and the constraint \p c.
  */
  Poly_Con_Relation relation_with(const Constraint& c) const;

  /*! \brief
    Returns the relations holding between \p *this and the congruence \p cg.

    \exception std::invalid_argument
    Thrown if \p *this and congruence \p cg are dimension-incompatible.
    @satisfies PPL-SPEC-001068

    \param cg
    The congruence operand.
    \return
    The relations holding between \p *this and the congruence \p cg.
  */
  Poly_Con_Relation relation_with(const Congruence& cg) const;

  /*! \brief
    Returns the relations holding between \p *this and the generator \p g.

    \exception std::invalid_argument
    Thrown if \p *this and generator \p g are dimension-incompatible.
    @satisfies PPL-SPEC-001069

    \param g
    The generator operand.
    \return
    The relations holding between \p *this and the generator \p g.
  */
  Poly_Gen_Relation relation_with(const Generator& g) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is an empty BDS.
    @satisfies PPL-SPEC-001065

    \return
    <CODE>true</CODE> if and only if \p *this is an empty BDS.
  */
  bool is_empty() const;

  /*! \brief
    Tests whether the represented set is the entire ambient space.

    A nonempty zero-dimensional shape is universe. In positive dimension
    every stored finite nontrivial bound excludes some point, so universe
    has no finite matrix entries.

    @satisfies PPL-SPEC-001065

    \return
    \c true if the represented set is the entire ambient space; \c false
    otherwise.
  */
  bool is_universe() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is discrete.
    @satisfies PPL-SPEC-001065

    \return
    <CODE>true</CODE> if and only if \p *this is discrete.
  */
  bool is_discrete() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this
    is a topologically closed subset of the vector space.
    @satisfies PPL-SPEC-001065

    \return
    <CODE>true</CODE> if and only if \p *this is a topologically closed
    subset of the vector space.
  */
  bool is_topologically_closed() const;

  /*! \brief
    Tests boundedness of the represented real pointset.

    Empty and zero-dimensional shapes are bounded. After closure, finite
    pairwise difference bounds, including both directions to the zero node,
    certify boundedness; logically const normalization can update caches.

    @satisfies PPL-SPEC-001065

    \return
    \c true if the object is bounded; \c false otherwise.
  */
  bool is_bounded() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this
    contains at least one integer point.
    @satisfies PPL-SPEC-001065

    \return
    \c true if a finite integer belongs to the represented set; \c false
    otherwise.
  */
  bool contains_integer_point() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p var is constrained in
    \p *this.

    \exception std::invalid_argument
    Thrown if \p var is not a space dimension of \p *this.
    @satisfies PPL-SPEC-001065

    \param var
    The variable whose coefficient or dimension is selected.
    \return
    <CODE>true</CODE> if and only if \p var is constrained in \p *this.
  */
  bool constrains(Variable var) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this satisfies
    all its invariants.

    Closure idempotence is checked only for unbounded exact coefficient
    types; rounding and saturation can make this check fail for valid
    closure approximations.
  */
  //! @satisfies PPL-SPEC-001141
  bool OK() const;

  //@} Member Functions that Do Not Modify the BD_Shape

  //! \name Space-Dimension Preserving Member Functions that May Modify the BD_Shape
  //@{

  /*! \brief
    Adds a copy of constraint \p c to the system of bounded differences
    defining \p *this.

    \param c
    The constraint to be added.

    \exception std::invalid_argument
    Thrown if \p *this and constraint \p c are dimension-incompatible,
    or \p c is not optimally supported by the BD shape domain.
    @satisfies PPL-SPEC-001090
  */
  void add_constraint(const Constraint& c);

  /*! \brief
    Adds a copy of congruence \p cg to the system of congruences of \p *this.

    \param cg
    The congruence to be added.

    \exception std::invalid_argument
    Thrown if \p *this and congruence \p cg are dimension-incompatible,
    or \p cg is not optimally supported by the BD shape domain.
    @satisfies PPL-SPEC-001091
  */
  void add_congruence(const Congruence& cg);

  /*! \brief
    Adds the constraints in \p cs to the system of bounded differences
    defining \p *this.

    \param  cs
    The constraints that will be added.

    \exception std::invalid_argument
    Thrown if \p *this and \p cs are dimension-incompatible,
    or \p cs contains a constraint which is not optimally supported
    by the BD shape domain.
    @satisfies PPL-SPEC-001090
  */
  void add_constraints(const Constraint_System& cs);

  /*! \brief
    Adds the constraints in \p cs to the system of constraints
    of \p *this.

    \param cs
    The constraint system to be added to \p *this.  The constraints in
    \p cs may be recycled.

    \exception std::invalid_argument
    Thrown if \p *this and \p cs are dimension-incompatible,
    or \p cs contains a constraint which is not optimally supported
    by the BD shape domain.

    \warning
    The only assumption that can be made on \p cs upon successful or
    exceptional return is that it can be safely destroyed.
    @satisfies PPL-SPEC-001090
  */
  void add_recycled_constraints(Constraint_System& cs);

  /*! \brief
    Adds to \p *this constraints equivalent to the congruences in \p cgs.

    \param cgs
    Contains the congruences that will be added to the system of
    constraints of \p *this.

    \exception std::invalid_argument
    Thrown if \p *this and \p cgs are dimension-incompatible,
    or \p cgs contains a congruence which is not optimally supported
    by the BD shape domain.
    @satisfies PPL-SPEC-001091
  */
  void add_congruences(const Congruence_System& cgs);

  /*! \brief
    Adds to \p *this constraints equivalent to the congruences in \p cgs.

    \param cgs
    Contains the congruences that will be added to the system of
    constraints of \p *this. Its elements may be recycled.

    \exception std::invalid_argument
    Thrown if \p *this and \p cgs are dimension-incompatible,
    or \p cgs contains a congruence which is not optimally supported
    by the BD shape domain.

    \warning
    The only assumption that can be made on \p cgs upon successful or
    exceptional return is that it can be safely destroyed.
    @satisfies PPL-SPEC-001091
  */
  void add_recycled_congruences(Congruence_System& cgs);

  /*! \brief
    Uses a copy of constraint \p c to refine the system of bounded differences
    defining \p *this.

    \param c
    The constraint. If it is not a bounded difference, it will be ignored.
    A nonconstant strict constraint is relaxed to its non-strict counterpart.
    An inconsistent constant constraint makes \p *this empty.

    \exception std::invalid_argument
    Thrown if \p *this and constraint \p c are dimension-incompatible.
    @satisfies PPL-SPEC-001092
  */
  void refine_with_constraint(const Constraint& c);

  /*! \brief
    Uses a copy of congruence \p cg to refine the system of
    bounded differences  of \p *this.

    \param cg
    The congruence. Bounded difference equalities refine \p *this.
    Inconsistent proper congruences make \p *this empty; other proper
    congruences and unsupported equalities are ignored.

    \exception std::invalid_argument
    Thrown if \p *this and congruence \p cg are dimension-incompatible.
    @satisfies PPL-SPEC-001093
  */
  void refine_with_congruence(const Congruence& cg);

  /*! \brief
    Uses a copy of the constraints in \p cs to refine the system of
    bounded differences defining \p *this.

    \param  cs
    The constraint system to be used. Constraints that are not bounded
    differences are ignored. Nonconstant strict constraints are relaxed to
    their non-strict counterparts; inconsistent constant constraints make
    \p *this empty.

    \exception std::invalid_argument
    Thrown if \p *this and \p cs are dimension-incompatible.
    @satisfies PPL-SPEC-001092
  */
  void refine_with_constraints(const Constraint_System& cs);

  /*! \brief
    Uses a copy of the congruences in \p cgs to refine the system of
    bounded differences defining \p *this.

    \param  cgs
    The congruence system to be used. Congruences that are not bounded
    difference equalities are ignored, except that inconsistent proper
    congruences make \p *this empty.

    \exception std::invalid_argument
    Thrown if \p *this and \p cgs are dimension-incompatible.
    @satisfies PPL-SPEC-001093
  */
  void refine_with_congruences(const Congruence_System& cgs);

  /*! \brief
    Refines the system of BD_Shape constraints defining \p *this using
    the constraint expressed by \p left \f$\leq\f$ \p right.

    \param left
    The linear form on intervals with floating point boundaries that
    is at the left of the comparison operator. All of its coefficients
    MUST be bounded.

    \param right
    The linear form on intervals with floating point boundaries that
    is at the right of the comparison operator. All of its coefficients
    MUST be bounded.

    \exception std::invalid_argument
    Thrown if \p left (or \p right) is dimension-incompatible with \p *this.

    This function is used in abstract interpretation to model a filter
    that is generated by a comparison of two expressions that are correctly
    approximated by \p left and \p right respectively.
    @satisfies PPL-SPEC-001133
  */
  template <typename Interval_Info>
  void refine_with_linear_form_inequality(
                   const Linear_Form<Interval<T, Interval_Info> >& left,
                   const Linear_Form<Interval<T, Interval_Info> >& right);

  /*! \brief
    Refines the system of BD_Shape constraints defining \p *this using
    the constraint expressed by \p left \f$\relsym\f$ \p right, where
    \f$\relsym\f$ is the relation symbol specified by \p relsym.

    \param left
    The linear form on intervals with floating point boundaries that
    is at the left of the comparison operator. All of its coefficients
    MUST be bounded.

    \param right
    The linear form on intervals with floating point boundaries that
    is at the right of the comparison operator. All of its coefficients
    MUST be bounded.

    \param relsym
    The relation symbol.

    \exception std::invalid_argument
    Thrown if \p left (or \p right) is dimension-incompatible with \p *this.

    \exception std::runtime_error
    Thrown if \p relsym is not a valid relation symbol.

    This function is used in abstract interpretation to model a filter
    that is generated by a comparison of two expressions that are correctly
    approximated by \p left and \p right respectively.
    @satisfies PPL-SPEC-001134
  */
  template <typename Interval_Info>
  void generalized_refine_with_linear_form_inequality(
                   const Linear_Form<Interval<T, Interval_Info> >& left,
                   const Linear_Form<Interval<T, Interval_Info> >& right,
                   Relation_Symbol relsym);

  /*! \brief
    Applies to \p dest the interval constraints embedded in \p *this.

    \param dest
    The object to which the constraints will be added.

    \exception std::invalid_argument
    Thrown if \p *this is dimension-incompatible with \p dest.

    The template type parameter U must provide the following methods.
    \code
      dimension_type space_dimension() const
    \endcode
    returns the space dimension of the object.
    \code
      void set_empty()
    \endcode
    sets the object to an empty object.
    \code
      bool restrict_lower(dimension_type dim, const T& lb)
    \endcode
    restricts the object by applying the lower bound \p lb to the space
    dimension \p dim and returns <CODE>false</CODE> if and only if the
    object becomes empty.
    \code
      bool restrict_upper(dimension_type dim, const T& ub)
    \endcode
    restricts the object by applying the upper bound \p ub to the space
    dimension \p dim and returns <CODE>false</CODE> if and only if the
    object becomes empty.
    @satisfies PPL-SPEC-001136
  */
  template <typename U>
  void export_interval_constraints(U& dest) const;

  /*! \brief
    Computes the \ref Cylindrification "cylindrification" of \p *this with
    respect to space dimension \p var, assigning the result to \p *this.

    \param var
    The space dimension that will be unconstrained.

    \exception std::invalid_argument
    Thrown if \p var is not a space dimension of \p *this.
    @satisfies PPL-SPEC-001094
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
    @satisfies PPL-SPEC-001095
  */
  void unconstrain(const Variables_Set& vars);

  /*! \brief
    Assigns to \p *this the intersection of \p *this and \p y.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
    @satisfies PPL-SPEC-001096

    \param y
    The bounded-difference shape operand.
  */
  void intersection_assign(const BD_Shape& y);

  /*! \brief
    Assigns to \p *this a BDS containing the union of \p *this
    and \p y. With exact arithmetic, this is the smallest such BDS.
    Rounded computations may produce a less precise upper bound.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
    @satisfies PPL-SPEC-001097

    \param y
    The bounded-difference shape operand.
  */
  void upper_bound_assign(const BD_Shape& y);

  /*! \brief
    Attempts to assign to \p *this the set-theoretic union of \p *this
    and \p y. Returns <CODE>true</CODE> only when that union is represented
    exactly. Otherwise, returns <CODE>false</CODE> and leaves the represented
    set unchanged. Closure and reduction may update internal representations
    of either argument.

    With \c mpz_class or \c mpq_class coefficients, returns <CODE>true</CODE>
    if and only if the union is a BDS. With bounded integer or floating-point
    coefficients,
    rounded computations may prevent an exactness certificate, even when
    the union is a BDS. A <CODE>false</CODE> result is then inconclusive.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
    @satisfies PPL-SPEC-001098

    \param y
    The bounded-difference shape operand.
    \return
    Attempts to assign to \p *this the set-theoretic union of \p *this and
    \p y. Returns <CODE>true</CODE> only when that union is represented
    exactly. Otherwise, returns <CODE>false</CODE> and leaves the
    represented set unchanged. Closure and reduction may update internal
    representations of either argument.
  */
  [[nodiscard("check whether the requested update succeeded")]]
  bool upper_bound_assign_if_exact(const BD_Shape& y);

  /*! \brief
    If the \e integer upper bound of \p *this and \p y is exact,
    it is assigned to \p *this and <CODE>true</CODE> is returned;
    otherwise <CODE>false</CODE> is returned.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    \note
    The integer upper bound of two rational BDS is the smallest rational
    BDS containing all the integral points of the two arguments.
    This method requires that the coefficient type parameter \c T is
    an integral type.

    Exactness here concerns integral points: on success, every integral
    point of the result belongs to at least one argument. A bounded
    coefficient type may make a <CODE>false</CODE> result inconclusive.
    On failure, the represented set is unchanged; closure and reduction
    may still update internal representations of either argument.
    @satisfies PPL-SPEC-001099

    \param y
    The bounded-difference shape operand.
    \return
    If the \e integer upper bound of \p *this and \p y is exact, it is
    assigned to \p *this and <CODE>true</CODE> is returned; otherwise
    <CODE>false</CODE> is returned.
  */
  [[nodiscard("check whether the requested update succeeded")]]
  bool integer_upper_bound_assign_if_exact(const BD_Shape& y);

  /*! \brief
    Assigns to \p *this the smallest BD shape containing
    the set difference of \p *this and \p y.

    The result is a closed convex abstraction of the concrete difference.
    In particular, it may contain boundary points removed by subtraction,
    and convexity may fill a gap between surviving parts. For example,
    subtracting the equality \f$A-B=0\f$ from
    \f$0\leq A-B\leq 2\f$ leaves the same closed BD shape.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
    @satisfies PPL-SPEC-001100

    \param y
    The bounded-difference shape operand.
  */
  void difference_assign(const BD_Shape& y);

  /*! \brief
    Assigns to \p *this a \ref Meet_Preserving_Simplification
    "meet-preserving simplification" of \p *this with respect to \p y.
    If \c false is returned, then the intersection is empty.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are topology-incompatible or
    dimension-incompatible.
    @satisfies PPL-SPEC-001101

    \param y
    The bounded-difference shape operand.
    \return
    Assigns to \p *this a \ref Meet_Preserving_Simplification
    "meet-preserving simplification" of \p *this with respect to \p y. If \c
    false is returned, then the intersection is empty.
  */
  bool simplify_using_context_assign(const BD_Shape& y);

  /*! \brief
    Assigns to \p *this the
    \ref Single_Update_Affine_Functions "affine image"
    of \p *this under the function mapping variable \p var into the
    affine expression specified by \p expr and \p denominator.

    \param var
    The variable to which the affine expression is assigned.

    \param expr
    The numerator of the affine expression.

    \param denominator
    The denominator of the affine expression.

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this
    are dimension-incompatible or if \p var is not a dimension of \p *this.
    @satisfies PPL-SPEC-001111
  */
  void affine_image(Variable var,
                    const Linear_Expression& expr,
                    Coefficient_traits::const_reference denominator
                    = Coefficient_one());

  /*! \brief
    Assigns to \p *this the \ref affine_form_relation "affine form image"
    of \p *this under the function mapping variable \p var into the
    affine expression(s) specified by \p lf.

    \param var
    The variable to which the affine expression is assigned.

    \param lf
    The linear form on intervals with floating point coefficients that
    defines the affine expression. ALL of its coefficients MUST be bounded.

    \exception std::invalid_argument
    Thrown if \p lf and \p *this are dimension-incompatible or if \p var
    is not a dimension of \p *this.

    \p T must be a supported floating point type; this requirement is
    checked when the method is instantiated. The coefficients and
    inhomogeneous term of \p lf must be bounded intervals. The result
    overapproximates the affine form image using bounded differences and
    outward-rounded arithmetic. It need not be the smallest such shape:
    interval coefficients and expressions outside the bounded-difference
    domain can cause loss of precision. Other coordinates retain their
    old values. An empty shape remains empty, after dimension checks.
    @satisfies PPL-SPEC-001119
  */
  template <typename Interval_Info>
  void affine_form_image(Variable var,
                        const Linear_Form<Interval<T, Interval_Info> >& lf);

  /*! \brief
    Assigns to \p *this the
    \ref Single_Update_Affine_Functions "affine preimage"
    of \p *this under the function mapping variable \p var into the
    affine expression specified by \p expr and \p denominator.

    For assignments of the form \f$\mathrm{var} := w + c\f$, where
    \f$w\f$ is a different variable, constraints on the post-state value
    of \p var are substituted into constraints on the pre-state value
    of \f$w\f$, with outward rounding when required by the coefficient
    type. The pre-state value of \p var is unconstrained.

    \param var
    The variable to which the affine expression is substituted.

    \param expr
    The numerator of the affine expression.

    \param denominator
    The denominator of the affine expression.

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this
    are dimension-incompatible or if \p var is not a dimension of \p *this.
    @satisfies PPL-SPEC-001112
  */
  void affine_preimage(Variable var,
                       const Linear_Expression& expr,
                       Coefficient_traits::const_reference denominator
                       = Coefficient_one());

  /*! \brief
    Assigns to \p *this the image of \p *this with respect to the
    \ref Generalized_Affine_Relations "affine relation"
    \f$\mathrm{var}' \relsym \frac{\mathrm{expr}}{\mathrm{denominator}}\f$,
    where \f$\mathord{\relsym}\f$ is the relation symbol encoded
    by \p relsym.

    \param var
    The left hand side variable of the generalized affine transfer function.

    \param relsym
    The relation symbol.

    \param expr
    The numerator of the right hand side affine expression.

    \param denominator
    The denominator of the right hand side affine expression.

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this
    are dimension-incompatible or if \p var is not a dimension
    of \p *this or if \p relsym is a strict relation symbol.
    @satisfies PPL-SPEC-001113
  */
  void generalized_affine_image(Variable var,
                                Relation_Symbol relsym,
                                const Linear_Expression& expr,
                                Coefficient_traits::const_reference denominator
                                = Coefficient_one());

  /*! \brief
    Assigns to \p *this the image of \p *this with respect to the
    \ref Generalized_Affine_Relations "affine relation"
    \f$\mathrm{lhs}' \relsym \mathrm{rhs}\f$, where
    \f$\mathord{\relsym}\f$ is the relation symbol encoded by \p relsym.

    If the homogeneous part of \p lhs is a two-variable bounded-difference
    expression up to scaling, finite bounds on the old \p rhs are retained
    on the new \p lhs in the directions admitted by \p relsym. These bounds
    are computed before resetting any coordinates, including when the two
    expressions have common variables.

    A constant left expression is a guard. Nonrepresentable guards receive
    a finite pass of native-direction isolation and residual optimization;
    a least abstract intersection is not promised.

    \param lhs
    The left hand side affine expression.

    \param relsym
    The relation symbol.

    \param rhs
    The right hand side affine expression.

    \exception std::invalid_argument
    Thrown if \p *this is dimension-incompatible with \p lhs or \p rhs
    or if \p relsym is a strict relation symbol.
    @satisfies PPL-SPEC-001115
  */
  void generalized_affine_image(const Linear_Expression& lhs,
                                Relation_Symbol relsym,
                                const Linear_Expression& rhs);

  /*! \brief
    Assigns to \p *this the preimage of \p *this with respect to the
    \ref Generalized_Affine_Relations "affine relation"
    \f$\mathrm{var}' \relsym \frac{\mathrm{expr}}{\mathrm{denominator}}\f$,
    where \f$\mathord{\relsym}\f$ is the relation symbol encoded
    by \p relsym.

    \param var
    The left hand side variable of the generalized affine transfer function.

    \param relsym
    The relation symbol.

    \param expr
    The numerator of the right hand side affine expression.

    \param denominator
    The denominator of the right hand side affine expression.

    \exception std::invalid_argument
    Thrown if \p denominator is zero or if \p expr and \p *this
    are dimension-incompatible or if \p var is not a dimension
    of \p *this or if \p relsym is a strict relation symbol.
    @satisfies PPL-SPEC-001114
  */
  void generalized_affine_preimage(Variable var,
                                   Relation_Symbol relsym,
                                   const Linear_Expression& expr,
                                   Coefficient_traits::const_reference
                                   denominator = Coefficient_one());

  /*! \brief
    Assigns to \p *this the preimage of \p *this with respect to the
    \ref Generalized_Affine_Relations "affine relation"
    \f$\mathrm{lhs}' \relsym \mathrm{rhs}\f$, where
    \f$\mathord{\relsym}\f$ is the relation symbol encoded by \p relsym.

    For a left expression with several variables, finite target-state
    bounds on \p lhs provide necessary old-state guards on \p rhs.
    Nonrepresentable guards are approximated by native-direction isolation
    and residual optimization with outward matrix insertion. This need not compute a least enclosure.

    \param lhs
    The left hand side affine expression.

    \param relsym
    The relation symbol.

    \param rhs
    The right hand side affine expression.

    \exception std::invalid_argument
    Thrown if \p *this is dimension-incompatible with \p lhs or \p rhs
    or if \p relsym is a strict relation symbol.
    @satisfies PPL-SPEC-001116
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
    @satisfies PPL-SPEC-001117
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
    @satisfies PPL-SPEC-001118
  */
  void bounded_affine_preimage(Variable var,
                               const Linear_Expression& lb_expr,
                               const Linear_Expression& ub_expr,
                               Coefficient_traits::const_reference denominator
                               = Coefficient_one());
  /*! \brief
    Assigns to \p *this the result of computing the
    \ref Time_Elapse_Operator "time-elapse" between \p *this and \p y.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
    @satisfies PPL-SPEC-001128

    \param y
    The bounded-difference shape operand.
  */
  void time_elapse_assign(const BD_Shape& y);

  /*! \brief
    \ref Wrapping_Operator "Wraps" the specified dimensions of the
    vector space.

    \param vars
    The set of Variable objects corresponding to the space dimensions
    to be wrapped.

    \param w
    The width of the bounded integer type corresponding to
    all the dimensions to be wrapped.

    \param r
    The representation of the bounded integer type corresponding to
    all the dimensions to be wrapped.

    \param o
    The overflow behavior of the bounded integer type corresponding to
    all the dimensions to be wrapped.

    \param cs_p
    Possibly null pointer to a constraint system whose variables
    are contained in \p vars.  If <CODE>*cs_p</CODE> depends on
    variables not in \p vars, the behavior is undefined.
    When non-null, the pointed-to constraint system is assumed to
    represent the conditional or looping construct guard with respect
    to which wrapping is performed.  Since wrapping requires the
    computation of upper bounds and due to non-distributivity of
    constraint refinement over upper bounds, passing a constraint
    system in this way can be more precise than refining the result of
    the wrapping operation with the constraints in <CODE>*cs_p</CODE>.

    \param complexity_threshold
    A precision parameter of the \ref Wrapping_Operator "wrapping operator":
    higher values result in possibly improved precision.

    \param wrap_individually
    <CODE>true</CODE> if the dimensions should be wrapped individually
    (something that results in much greater efficiency to the detriment of
    precision).

    \exception std::invalid_argument
    Thrown if <CODE>*cs_p</CODE> is dimension-incompatible with
    \p vars, or if \p *this is dimension-incompatible \p vars or with
    <CODE>*cs_p</CODE>.
    @satisfies PPL-SPEC-001131
  */
  void wrap_assign(const Variables_Set& vars,
                   Bounded_Integer_Type_Width w,
                   Bounded_Integer_Type_Representation r,
                   Bounded_Integer_Type_Overflow o,
                   const Constraint_System* cs_p = nullptr,
                   unsigned complexity_threshold = default_wrap_complexity_threshold,
                   bool wrap_individually = true);

  /*! \brief
    Possibly tightens \p *this by dropping some points with non-integer
    coordinates.

    \param complexity
    The maximal complexity of any algorithms used.

    \note
    Currently there is no optimality guarantee, not even if
    \p complexity is <CODE>ANY_COMPLEXITY</CODE>.
    @satisfies PPL-SPEC-001129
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
    @satisfies PPL-SPEC-001130
  */
  void drop_some_non_integer_points(const Variables_Set& vars,
                                    Complexity_Class complexity
                                    = ANY_COMPLEXITY);

  /*! \brief
    Assigns to \p *this its topological closure.
    @satisfies PPL-SPEC-001132
  */
  void topological_closure_assign();

  /*! \brief
    Assigns to \p *this the result of computing the
    \ref CC76_extrapolation "CC76-extrapolation" between \p *this and \p y.

    \param y
    A BDS that <EM>must</EM> be contained in \p *this.

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
    @satisfies PPL-SPEC-001121
  */
  void CC76_extrapolation_assign(const BD_Shape& y, unsigned* tp = nullptr);

  /*! \brief
    Assigns to \p *this the result of computing the
    \ref CC76_extrapolation "CC76-extrapolation" between \p *this and \p y.

    \param y
    A BDS that <EM>must</EM> be contained in \p *this.

    \param first
    An iterator referencing the first stop-point.

    \param last
    An iterator referencing one past the last stop-point.

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
    @satisfies PPL-SPEC-001120
  */
  template <typename Iterator>
  void CC76_extrapolation_assign(const BD_Shape& y,
                                 Iterator first, Iterator last,
                                 unsigned* tp = nullptr);

  /*! \brief
    Assigns to \p *this the result of computing the
    \ref BHMZ05_widening "BHMZ05-widening" of \p *this and \p y.

    \param y
    A BDS that <EM>must</EM> be contained in \p *this.

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
    @satisfies PPL-SPEC-001122
  */
  void BHMZ05_widening_assign(const BD_Shape& y, unsigned* tp = nullptr);

  /*! \brief
    Improves the result of the \ref BHMZ05_widening "BHMZ05-widening"
    computation using selected bounds from \p cs; see
    \ref WR_Limited_Extrapolation "limiting-constraint selection".

    \param y
    A BDS that <EM>must</EM> be contained in \p *this.

    \param cs
    The system of constraints used to improve the widened BDS.

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).

    \exception std::invalid_argument
    Thrown if \p *this, \p y and \p cs are dimension-incompatible or
    if \p cs contains a strict inequality.
    @satisfies PPL-SPEC-001123
  */
  void limited_BHMZ05_extrapolation_assign(const BD_Shape& y,
                                           const Constraint_System& cs,
                                           unsigned* tp = nullptr);

  /*! \brief
    Assigns to \p *this the result of restoring in \p y the constraints
    of \p *this that were lost by
    \ref CC76_extrapolation "CC76-extrapolation" applications.

    \param y
    A BDS that <EM>must</EM> contain \p *this.

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.

    \note
    As was the case for widening operators, the argument \p y is meant to
    denote the value computed in the previous iteration step, whereas
    \p *this denotes the value computed in the current iteration step
    (in the <EM>decreasing</EM> iteration sequence). Hence, the call
    <CODE>x.CC76_narrowing_assign(y)</CODE> will assign to \p x
    the result of the computation \f$\mathtt{y} \Delta \mathtt{x}\f$.
    @satisfies PPL-SPEC-001124
  */
  void CC76_narrowing_assign(const BD_Shape& y);

  /*! \brief
    Improves the result of the \ref CC76_extrapolation "CC76-extrapolation"
    computation using selected bounds from \p cs; see
    \ref WR_Limited_Extrapolation "limiting-constraint selection".

    \param y
    A BDS that <EM>must</EM> be contained in \p *this.

    \param cs
    The system of constraints used to improve the widened BDS.

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).

    \exception std::invalid_argument
    Thrown if \p *this, \p y and \p cs are dimension-incompatible or
    if \p cs contains a strict inequality.
    @satisfies PPL-SPEC-001125
  */
  void limited_CC76_extrapolation_assign(const BD_Shape& y,
                                         const Constraint_System& cs,
                                         unsigned* tp = nullptr);

  /*! \brief
    Assigns to \p *this the result of computing the
    \ref H79_widening "H79-widening" between \p *this and \p y.
    See \ref BD_H79_Standard_Widening for the direct construction and
    its arithmetic and convergence conditions.

    \param y
    A BDS that <EM>must</EM> be contained in \p *this.

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).

    \exception std::invalid_argument
    Thrown if \p *this and \p y are dimension-incompatible.
    @satisfies PPL-SPEC-001126
  */
  void H79_widening_assign(const BD_Shape& y, unsigned* tp = nullptr);

  /*! \brief
    Same as H79_widening_assign(y, tp).
    @satisfies PPL-SPEC-001126

    \param y
    The bounded-difference shape operand.
    \param tp
    The optional widening-token counter; a null pointer disables tokens.
  */
  void widening_assign(const BD_Shape& y, unsigned* tp = nullptr);

  /*! \brief
    Computes the \ref H79_widening "H79-widening" limited extrapolation
    on closed polyhedra using \p cs, then converts the result to a BDS;
    see \ref WR_Limited_Extrapolation "limiting constraints and conversion".

    \param y
    A BDS that <EM>must</EM> be contained in \p *this.

    \param cs
    The system of constraints used to improve the widened BDS.

    \param tp
    An optional pointer to an unsigned variable storing the number of
    available tokens (to be used when applying the
    \ref Widening_with_Tokens "widening with tokens" delay technique).

    \exception std::invalid_argument
    Thrown if \p *this, \p y and \p cs are dimension-incompatible.
    @satisfies PPL-SPEC-001127
  */
  void limited_H79_extrapolation_assign(const BD_Shape& y,
                                        const Constraint_System& cs,
                                        unsigned* tp = nullptr);

  //@} Space-Dimension Preserving Member Functions that May Modify [...]

  //! \name Member Functions that May Modify the Dimension of the Vector Space
  //@{

  /*! \brief
    Adds \p m new dimensions and embeds the old BDS into the new space.

    \param m
    The number of dimensions to add.

    The new dimensions will be those having the highest indexes in the new
    BDS, which is defined by a system of bounded differences in which the
    variables running through the new dimensions are unconstrained.
    For instance, when starting from the BDS \f$\cB \sseq \Rset^2\f$
    and adding a third dimension, the result will be the BDS
    \f[
      \bigl\{\,
        (x, y, z)^\transpose \in \Rset^3
      \bigm|
        (x, y)^\transpose \in \cB
      \,\bigr\}.
    \f]
    \exception std::length_error
    Thrown if adding \p m dimensions exceeds the maximum allowed
    space dimension.
    @satisfies PPL-SPEC-001102
  */
  void add_space_dimensions_and_embed(dimension_type m);

  /*! \brief
    Adds \p m new dimensions to the BDS and does not embed it in
    the new vector space.

    \param m
    The number of dimensions to add.

    The new dimensions will be those having the highest indexes in the
    new BDS, which is defined by a system of bounded differences in
    which the variables running through the new dimensions are all
    constrained to be equal to 0.
    For instance, when starting from the BDS \f$\cB \sseq \Rset^2\f$
    and adding a third dimension, the result will be the BDS
    \f[
      \bigl\{\,
        (x, y, 0)^\transpose \in \Rset^3
      \bigm|
        (x, y)^\transpose \in \cB
      \,\bigr\}.
    \f]
    \exception std::length_error
    Thrown if adding \p m dimensions exceeds the maximum allowed
    space dimension.
    @satisfies PPL-SPEC-001103
  */
  void add_space_dimensions_and_project(dimension_type m);

  /*! \brief
    Assigns to \p *this the \ref Concatenating_Polyhedra "concatenation"
    of \p *this and \p y, taken in this order.

    \exception std::length_error
    Thrown if the concatenation would cause the vector space
    to exceed dimension <CODE>max_space_dimension()</CODE>.
    @satisfies PPL-SPEC-001104

    \param y
    The bounded-difference shape operand.
  */
  void concatenate_assign(const BD_Shape& y);

  /*! \brief
    Removes all the specified dimensions.

    \param vars
    The set of Variable objects corresponding to the dimensions to be removed.

    \exception std::invalid_argument
    Thrown if \p *this is dimension-incompatible with one of the Variable
    objects contained in \p vars.
    @satisfies PPL-SPEC-001105
  */
  void remove_space_dimensions(const Variables_Set& vars);

  /*! \brief
    Removes the higher dimensions so that the resulting space
    will have dimension \p new_dimension.

    \exception std::invalid_argument
    Thrown if \p new_dimension is greater than the space dimension
    of \p *this.
    @satisfies PPL-SPEC-001105

    \param new_dimension
    The new dimension of the enclosing vector space.
  */
  void remove_higher_space_dimensions(dimension_type new_dimension);

  /*! \brief
    Remaps the dimensions of the vector space according to
    a \ref Mapping_the_Dimensions_of_the_Vector_Space "partial function".

    \param pfunc
    The partial function specifying the destiny of each dimension.

    Dimensions outside the domain of \p pfunc are existentially quantified.
    Its image must be exactly the interval of target indices from 0 to
    \f$m-1\f$, with \f$m\f$ no greater than the original space dimension.

    The template type parameter Partial_Function must provide
    the following methods.
    \code
      bool has_empty_codomain() const
    \endcode
    returns <CODE>true</CODE> if and only if the represented partial
    function has an empty co-domain (i.e., it is always undefined).
    The <CODE>has_empty_codomain()</CODE> method will always be called
    before the methods below.  However, if
    <CODE>has_empty_codomain()</CODE> returns <CODE>true</CODE>, none
    of the functions below will be called.
    \code
      dimension_type max_in_codomain() const
    \endcode
    returns the maximum value that belongs to the co-domain
    of the partial function.
    \code
      bool maps(dimension_type i, dimension_type& j) const
    \endcode
    Let \f$f\f$ be the represented function and \f$k\f$ be the value
    of \p i.  If \f$f\f$ is defined in \f$k\f$, then \f$f(k)\f$ is
    assigned to \p j and <CODE>true</CODE> is returned.
    If \f$f\f$ is undefined in \f$k\f$, then <CODE>false</CODE> is
    returned.

    The result is undefined if \p pfunc does not encode a partial
    function with the properties described in the
    \ref Mapping_the_Dimensions_of_the_Vector_Space
    "specification of the mapping operator".
    @satisfies PPL-SPEC-001106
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
    Thrown if \p var does not correspond to a dimension of the vector space.

    \exception std::length_error
    Thrown if adding \p m new space dimensions would cause the
    vector space to exceed dimension <CODE>max_space_dimension()</CODE>.

    If \p *this has space dimension \f$n\f$, with \f$n > 0\f$,
    and <CODE>var</CODE> has space dimension \f$k \leq n\f$,
    then the \f$k\f$-th space dimension is
    \ref expand_space_dimension "expanded" to \p m new space dimensions
    \f$n\f$, \f$n+1\f$, \f$\dots\f$, \f$n+m-1\f$.
    @satisfies PPL-SPEC-001107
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
    one of the Variable objects contained in \p vars.
    Also thrown if \p dest is contained in \p vars.

    If \p *this has space dimension \f$n\f$, with \f$n > 0\f$,
    <CODE>dest</CODE> has space dimension \f$k \leq n\f$,
    \p vars is a set of variables whose maximum space dimension
    is also less than or equal to \f$n\f$, and \p dest is not a member
    of \p vars, then the space dimensions corresponding to
    variables in \p vars are \ref fold_space_dimensions "folded"
    into the \f$k\f$-th space dimension.
    @satisfies PPL-SPEC-001108
  */
  void fold_space_dimensions(const Variables_Set& vars, Variable dest);

  /*! \brief
    Refines \p store with the constraints defining \p *this.

    \param store
    The interval floating point abstract store to refine.
    @satisfies PPL-SPEC-001135
  */
  template <typename Interval_Info>
  void refine_fp_interval_abstract_store(Box<Interval<T, Interval_Info> >&
                                         store) const;


  //@} // Member Functions that May Modify the Dimension of the Vector Space

  /*! @fn void ascii_dump() const
      @satisfies PPL-SPEC-001138
  */
  /*! @fn void ascii_dump(std::ostream& s) const
      @satisfies PPL-SPEC-001138
  */
  /*! @fn void print() const
      @satisfies PPL-SPEC-001137
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly.
    Returns <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.
    @satisfies PPL-SPEC-001139
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.
    @satisfies PPL-SPEC-001140
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.
    @satisfies PPL-SPEC-001140
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Returns a 32-bit hash code for \p *this.

    If \p x and \p y are such that <CODE>x == y</CODE>,
    then <CODE>x.hash_code() == y.hash_code()</CODE>.
    @satisfies PPL-SPEC-001066

    \return
    A 32-bit hash code for \p *this.
  */
  int32_t hash_code() const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Provides the named bounded-difference set, presentation, affine or
      distance operation under its own contract.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return True exactly when the indicated comparison holds.
    @satisfies PPL-SPEC-001066
  */
  #endif
  /* @satisfies PPL-SPEC-001066 */
  friend bool operator==<T>(const BD_Shape<T>& x, const BD_Shape<T>& y);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Provides the named bounded-difference set, presentation, affine or
      distance operation under its own contract.
    \tparam Temp Admitted Temp type used by the selected operation.
    \tparam To Admitted To type used by the selected operation.
    \tparam U Admitted U type used by the selected operation.
    \param r Receives the distance rounded in the requested direction.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \param dir Rounding direction for the numerical result.
    \param tmp0 Reusable scratch value for the distance calculation.
    \param tmp1 Reusable scratch value for the distance calculation.
    \param tmp2 Reusable scratch value for the distance calculation.
    \return False for incompatible ambient dimensions; true after assigning
      the distance.
    @satisfies PPL-SPEC-001142
  */
  #endif
  /* @satisfies PPL-SPEC-001142 */
  template <typename Temp, typename To, typename U>
  friend bool Parma_Polyhedra_Library
  ::rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                const BD_Shape<U>& x, const BD_Shape<U>& y,
                                const Rounding_Dir dir,
                                Temp& tmp0, Temp& tmp1, Temp& tmp2);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Provides the named bounded-difference set, presentation, affine or
      distance operation under its own contract.
    \tparam Temp Admitted Temp type used by the selected operation.
    \tparam To Admitted To type used by the selected operation.
    \tparam U Admitted U type used by the selected operation.
    \param r Receives the distance rounded in the requested direction.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \param dir Rounding direction for the numerical result.
    \param tmp0 Reusable scratch value for the distance calculation.
    \param tmp1 Reusable scratch value for the distance calculation.
    \param tmp2 Reusable scratch value for the distance calculation.
    \return False for incompatible ambient dimensions; true after assigning
      the distance.
    @satisfies PPL-SPEC-001143
  */
  #endif
  /* @satisfies PPL-SPEC-001143 */
  template <typename Temp, typename To, typename U>
  friend bool Parma_Polyhedra_Library
  ::euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                              const BD_Shape<U>& x, const BD_Shape<U>& y,
                              const Rounding_Dir dir,
                              Temp& tmp0, Temp& tmp1, Temp& tmp2);
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Provides the named bounded-difference set, presentation, affine or
      distance operation under its own contract.
    \tparam Temp Admitted Temp type used by the selected operation.
    \tparam To Admitted To type used by the selected operation.
    \tparam U Admitted U type used by the selected operation.
    \param r Receives the distance rounded in the requested direction.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \param dir Rounding direction for the numerical result.
    \param tmp0 Reusable scratch value for the distance calculation.
    \param tmp1 Reusable scratch value for the distance calculation.
    \param tmp2 Reusable scratch value for the distance calculation.
    \return False for incompatible ambient dimensions; true after assigning
      the distance.
    @satisfies PPL-SPEC-001144
  */
  #endif
  /* @satisfies PPL-SPEC-001144 */
  template <typename Temp, typename To, typename U>
  friend bool Parma_Polyhedra_Library
  ::l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                               const BD_Shape<U>& x, const BD_Shape<U>& y,
                               const Rounding_Dir dir,
                               Temp& tmp0, Temp& tmp1, Temp& tmp2);

private:
  friend struct BD_Shape_Status_Test_Access;

  template <typename U> friend class Parma_Polyhedra_Library::BD_Shape;
  template <typename U> friend class Parma_Polyhedra_Library::Octagonal_Shape;
  template <typename Interval> friend class Parma_Polyhedra_Library::Box;

  //! Checks a dimension before allocating storage or normalizing a source.
  static dimension_type checked_space_dimension(dimension_type d,
                                                const char* method);

  //! Project the old target and insert a unit copy when its bounds fit.
  bool try_affine_unit_copy(dimension_type target, dimension_type source,
                            std::int32_t offset);

  //! Apply a transfer to a widened copy when native arithmetic is unsafe.
  template <typename Transfer>
  bool affine_transfer_with_wider_bounds(
      const Linear_Expression& first, const Linear_Expression& second,
      Coefficient_traits::const_reference denominator, Transfer transfer);

  //! The matrix representing the system of bounded differences.
  DB_Matrix<N> dbm;

#define PPL_IN_BD_SHAPE_CLASS
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  // Doxygen reads the nested definition from its own input file.
  class Status;
#else
#include "BDS_Status_idefs.hh"
#endif
#undef PPL_IN_BD_SHAPE_CLASS

  //! The status flags to keep track of the internal state.
  Status status;

  //! A matrix indicating which constraints are redundant.
  Bit_Matrix redundancy_dbm;

  //! Returns <CODE>true</CODE> if the BDS is the zero-dimensional universe.
  /* @satisfies PPL-SPEC-001613 */
  bool marked_zero_dim_univ() const;

  /*! \brief
    Returns <CODE>true</CODE> if the BDS is known to be empty.

    The return value <CODE>false</CODE> does not necessarily
    implies that \p *this is non-empty.
  @satisfies PPL-SPEC-001613
  */
  bool marked_empty() const;

  /*! \brief
    Returns <CODE>true</CODE> if the system of bounded differences
    is known to be shortest-path closed.

    For coefficient types whose arithmetic can round or overflow, this
    records the computed closure approximation, which need not be idempotent.
    A closed system is nevertheless known to be exactly feasible.

    The return value <CODE>false</CODE> does not necessarily
    implies that <CODE>this->dbm</CODE> is not shortest-path closed.
  @satisfies PPL-SPEC-001613
  */
  bool marked_shortest_path_closed() const;

  /*! \brief
    Returns <CODE>true</CODE> if the system of bounded differences
    is known to be shortest-path reduced.

    The return value <CODE>false</CODE> does not necessarily
    implies that <CODE>this->dbm</CODE> is not shortest-path reduced.
  @satisfies PPL-SPEC-001613
  */
  bool marked_shortest_path_reduced() const;

  //! Turns \p *this into an empty BDS.
  /* @satisfies PPL-SPEC-001613 */
  void set_empty();

  //! Turns \p *this into an zero-dimensional universe BDS.
  /* @satisfies PPL-SPEC-001613 */
  void set_zero_dim_univ();

  //! Marks \p *this as shortest-path closed.
  /* @satisfies PPL-SPEC-001613 */
  void set_shortest_path_closed();

  //! Marks \p *this as shortest-path closed.
  /* @satisfies PPL-SPEC-001613 */
  void set_shortest_path_reduced();

  //! Marks \p *this as possibly not shortest-path closed.
  /* @satisfies PPL-SPEC-001613 */
  void reset_shortest_path_closed();

  //! Marks \p *this as possibly not shortest-path reduced.
  /* @satisfies PPL-SPEC-001613 */
  void reset_shortest_path_reduced();

  //! Assigns to <CODE>this->dbm</CODE> its shortest-path closure.
  /* @satisfies PPL-SPEC-001056 */
  void shortest_path_closure_assign() const;

  /*! \brief
    Assigns to <CODE>this->dbm</CODE> its shortest-path closure and
    records into <CODE>this->redundancy_dbm</CODE> which of the entries
    in <CODE>this->dbm</CODE> are redundant.

    For rounded or bounded coefficient types, the entries with a cleared
    redundancy bit form an irredundant system defining the exact same set
    as the native matrix. They need not connect zero-equivalence leaders.
  @satisfies PPL-SPEC-001064
  */
  void shortest_path_reduction_assign() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if <CODE>this->dbm</CODE>
    is shortest-path closed and <CODE>this->redundancy_dbm</CODE>
    correctly flags the redundant entries in <CODE>this->dbm</CODE>.
  @satisfies PPL-SPEC-001141
  */
  bool is_shortest_path_reduced() const;

  /*! \brief
    Incrementally computes shortest-path closure, assuming that only
    constraints affecting variable \p var need to be considered.

    \note
    It is assumed that \c *this, which was shortest-path closed,
    has only been modified by adding constraints affecting variable
    \p var. If this assumption is not satisfied, i.e., if a non-redundant
    constraint not affecting variable \p var has been added, the behavior
    is undefined.
  @satisfies PPL-SPEC-001056
  */
  void incremental_shortest_path_closure_assign(Variable var) const;

  /*! \brief
    Checks if and how \p expr is bounded in \p *this.

    Returns <CODE>true</CODE> if and only if \p from_above is
    <CODE>true</CODE> and \p expr is bounded from above in \p *this,
    or \p from_above is <CODE>false</CODE> and \p expr is bounded
    from below in \p *this.

    \param expr
    The linear expression to test;

    \param from_above
    <CODE>true</CODE> if and only if the boundedness of interest is
    "from above".

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.
  @satisfies PPL-SPEC-001070
  */
  bool bounds(const Linear_Expression& expr, bool from_above) const;

  /*! \brief
    Maximizes or minimizes \p expr subject to \p *this.

    \param expr
    The linear expression to be maximized or minimized subject to \p
    *this;

    \param maximize
    <CODE>true</CODE> if maximization is what is wanted;

    \param ext_n
    The numerator of the extremum value;

    \param ext_d
    The denominator of the extremum value;

    \param included
    <CODE>true</CODE> if and only if the extremum of \p expr can
    actually be reached in \p * this;

    \param g
    When maximization or minimization succeeds, will be assigned
    a point or closure point where \p expr reaches the
    corresponding extremum value.

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty or \p expr is not bounded in the appropriate
    direction, <CODE>false</CODE> is returned and \p ext_n, \p ext_d,
    \p included and \p g are left untouched.
  @satisfies PPL-SPEC-001070
  */
  bool max_min(const Linear_Expression& expr,
               bool maximize,
               Coefficient& ext_n, Coefficient& ext_d, bool& included,
               Generator& g) const;

  /*! \brief
    Maximizes or minimizes \p expr subject to \p *this.

    \param expr
    The linear expression to be maximized or minimized subject to \p
    *this;

    \param maximize
    <CODE>true</CODE> if maximization is what is wanted;

    \param ext_n
    The numerator of the extremum value;

    \param ext_d
    The denominator of the extremum value;

    \param included
    <CODE>true</CODE> if and only if the extremum of \p expr can
    actually be reached in \p * this;

    \exception std::invalid_argument
    Thrown if \p expr and \p *this are dimension-incompatible.

    If \p *this is empty or \p expr is not bounded in the appropriate
    direction, <CODE>false</CODE> is returned and \p ext_n, \p ext_d,
    \p included and \p point are left untouched.
  @satisfies PPL-SPEC-001070
  */
  bool max_min(const Linear_Expression& expr,
               bool maximize,
               Coefficient& ext_n, Coefficient& ext_d, bool& included) const;

  /*! \brief
    If the upper bound of \p *this and \p y is exact it is assigned
    to \p *this and \c true is returned, otherwise \c false is returned.

    Implementation for the rational (resp., integer) case is based on
    Theorem 5.2 (resp. Theorem 5.3) of \ref BHZ09b "[BHZ09b]".
    The Boolean template parameter \c integer_upper_bound allows for
    choosing between the rational and integer upper bound algorithms.

    \note
    It is assumed that \p *this and \p y are dimension-compatible;
    if the assumption does not hold, the behavior is undefined.

    \note
    The integer case is only enabled if T is an integer data type.
  */
  template <bool integer_upper_bound>
  bool BHZ09_upper_bound_assign_if_exact(const BD_Shape& y);

  /*! \brief
    Uses the constraint \p c to refine \p *this.

    \param c
    The constraint to be added. Non BD constraints are ignored.

    \warning
    If \p c and \p *this are dimension-incompatible,
    the behavior is undefined.
  @satisfies PPL-SPEC-001092
  */
  void refine_no_check(const Constraint& c);

  /*! \brief
    Refines an affine guard, approximating nonrepresentable constraints.

    Uses one pass of native-direction isolation and residual optimization.
    @satisfies PPL-SPEC-001115
    @satisfies PPL-SPEC-001116
  */
  void refine_affine_guard(const Constraint& c);

  /*! \brief
    Uses the congruence \p cg to refine \p *this.

    \param cg
    The congruence to be added.
    Nontrivial proper congruences are ignored.
    Non BD equalities are ignored.

    \warning
    If \p cg and \p *this are dimension-incompatible,
    the behavior is undefined.
  @satisfies PPL-SPEC-001093
  */
  void refine_no_check(const Congruence& cg);

  //! Adds the constraint <CODE>dbm[i][j] \<= k</CODE>.
  /* @satisfies PPL-SPEC-001090 */
  void add_dbm_constraint(dimension_type i, dimension_type j, const N& k);

  //! Adds the constraint <CODE>dbm[i][j] \<= numer/denom</CODE>.
  /* @satisfies PPL-SPEC-001090 */
  void add_dbm_constraint(dimension_type i, dimension_type j,
                          Coefficient_traits::const_reference numer,
                          Coefficient_traits::const_reference denom);

  /*! \brief
    Adds to the BDS the constraint
    \f$\mathrm{var} \relsym \frac{\mathrm{expr}}{\mathrm{denominator}}\f$.

    Note that the coefficient of \p var in \p expr is null.

    Current affine-preimage callers pass only non-strict inequalities:
    equality is handled by affine_preimage() before reaching this helper.
  */
  void refine(Variable var, Relation_Symbol relsym,
              const Linear_Expression& expr,
              Coefficient_traits::const_reference denominator
              = Coefficient_one());

  //! Removes all the constraints on row/column \p v.
  /* @satisfies PPL-SPEC-001094 */
  void forget_all_dbm_constraints(dimension_type v);
  //! Removes all binary constraints on row/column \p v.
  /* @satisfies PPL-SPEC-001111
     @satisfies PPL-SPEC-001113 */
  void forget_binary_dbm_constraints(dimension_type v);

  /*! \brief
    An helper function for the computation of affine relations.

    For each dbm index \p u (less than or equal to \p last_v and different
    from \p v), deduce constraints of the form <CODE>v - u \<= c</CODE>,
    starting from \p ub_v which is an upper bound for \p v.

    The shortest-path closure is able to deduce the constraint
    <CODE>v - u \<= ub_v - lb_u</CODE>. We can be more precise if variable
    \p u played an active role in the computation of the upper bound for
    \p v, i.e., if the corresponding coefficient
    <CODE>q == sc_expr[u]/sc_denom</CODE> is greater than zero. In particular:
      - if <CODE>q \>= 1</CODE>, then <CODE>v - u \<= ub_v - ub_u</CODE>;
      - if <CODE>0 \< q \< 1</CODE>, then
        <CODE>v - u \<= ub_v - (q*ub_u + (1-q)*lb_u)</CODE>.
  */
  void deduce_v_minus_u_bounds(dimension_type v,
                               dimension_type last_v,
                               const Linear_Expression& sc_expr,
                               Coefficient_traits::const_reference sc_denom,
                               const N& ub_v);

  /*! \brief
    Assigns a constant interval to one coordinate of a closed nonempty
    shape.

    \p var_id is the positive matrix index, one more than the public
    variable index. Removes its unary and binary rows/columns, then installs
    the constant interval bounds. Other coordinate relations are preserved.
    The caller supplies bounded, nonempty interval data and the established
    floating-point rounding environment.
  */
  template <typename Interval_Info>
  void inhomogeneous_affine_form_image(const dimension_type& var_id,
                                       const Interval<T, Interval_Info>& b);

  /*! \brief
    Auxiliary function for \ref affine_form_relation "affine form
    image" that handle the general case: \f$l = ax + c\f$
  */
  template <typename Interval_Info>
  void
  one_variable_affine_form_image(const dimension_type& var_id,
                                 const Interval<T, Interval_Info>& b,
                                 const Interval<T, Interval_Info>& w_coeff,
                                 const dimension_type& w_id,
                                 const dimension_type& space_dim);

  /*! \brief
    Encloses a general interval-affine assignment using difference bounds.

    \p var_id is the positive matrix index of the target; \p space_dim is
    the receiver dimension. Computes target differences before replacing
    unary bounds, so support calculations still read the entry unary
    enclosure. Replaces target-related rows, preserves bounds between other
    coordinates, and invalidates closure and reduction. The general helper
    is not restricted to exactly two variables.
  */
  template <typename Interval_Info>
  void
  two_variables_affine_form_image(const dimension_type& var_id,
                                  const Linear_Form<Interval<T,Interval_Info> >& lf,
                                  const dimension_type& space_dim);

  /*! \brief
    Refines a constant compared with a singleton unit-coefficient form.

    The left form is constant; \p right_t counts the right form's nonzero
    variable coefficients and \p right_w_id names its sole variable when
    that count is one. Uses the left constant's lower endpoint and right
    constant's upper endpoint to add the corresponding unary inequality.
    Other forms contribute no bound here.
  */
  template <typename Interval_Info>
  void
  left_inhomogeneous_refine(const dimension_type& right_t,
                            const dimension_type& right_w_id,
                            const Linear_Form<Interval<T, Interval_Info> >& left,
                            const Linear_Form<Interval<T, Interval_Info> >& right);

  /*! \brief
    Refines a linear-form inequality with one unit-coefficient variable
    on the left.

    \pre
    The left operand has exactly one nonzero variable coefficient,
    equal to the singleton interval \f$[1,1]\f$ or \f$[-1,-1]\f$.
    The right operand is constant or has exactly one such unit coefficient.
    The caller uses general_refine() for other forms with one variable
    on the left.
  */
  template <typename Interval_Info>
  void
  left_one_var_refine(const dimension_type& left_w_id,
                      const dimension_type& right_t,
                      const dimension_type& right_w_id,
                      const Linear_Form<Interval<T, Interval_Info> >& left,
                      const Linear_Form<Interval<T, Interval_Info> >& right);

  /*! \brief
    Derives unary and difference consequences of an interval-form
    comparison.

    The two indices bound the variable supports of \p left and \p right.
    Uses outward upper bounds of the right-minus-left form after adding or
    subtracting selected coordinate normals. Adds only supported
    consequences; it need not find every useful constraint or detect a false
    constant-only comparison. The public caller establishes valid
    dimensions, bounded coefficients and the floating rounding environment.
  */
  template <typename Interval_Info>
  void general_refine(const dimension_type& left_w_id,
                      const dimension_type& right_w_id,
                      const Linear_Form<Interval<T, Interval_Info> >& left,
                      const Linear_Form<Interval<T, Interval_Info> >& right);
  /*!
    @satisfies PPL-SPEC-001119
    @satisfies PPL-SPEC-001133 */
  template <typename Interval_Info>
  void linear_form_upper_bound(const Linear_Form<Interval<T, Interval_Info> >&
                               lf,
                               N& result) const;

  /*! \brief
    An helper function for the computation of affine relations.

    For each dbm index \p u (less than or equal to \p last_v and different
    from \p v), deduce constraints of the form <CODE>u - v \<= c</CODE>,
    starting from \p minus_lb_v which is a lower bound for \p v.

    The shortest-path closure is able to deduce the constraint
    <CODE>u - v \<= ub_u - lb_v</CODE>. We can be more precise if variable
    \p u played an active role in the computation of the lower bound for
    \p v, i.e., if the corresponding coefficient
    <CODE>q == sc_expr[u]/sc_denom</CODE> is greater than zero.
    In particular:
      - if <CODE>q \>= 1</CODE>, then <CODE>u - v \<= lb_u - lb_v</CODE>;
      - if <CODE>0 \< q \< 1</CODE>, then
        <CODE>u - v \<= (q*lb_u + (1-q)*ub_u) - lb_v</CODE>.
  */
  void deduce_u_minus_v_bounds(dimension_type v,
                               dimension_type last_v,
                               const Linear_Expression& sc_expr,
                               Coefficient_traits::const_reference sc_denom,
                               const N& minus_lb_v);

  /*! \brief
    Adds to \p limiting_shape the bounded differences in \p cs
    that are satisfied by \p *this.
  */
  void get_limiting_shape(const Constraint_System& cs,
                          BD_Shape& limiting_shape) const;

  /*! \brief
    Computes the exact affine dimension and optionally its equality basis.

    If \p cgs is not null, it points to an empty congruence system with the
    same space dimension as \p *this, into which the basis is inserted.
    Additional workspace is linear in the space dimension. Exact arithmetic
    is used only when a native feasible potential cannot be certified, and
    when exporting potentially nonrepresentable offsets.
  @satisfies PPL-SPEC-001063
    @satisfies PPL-SPEC-001064
  */
  dimension_type compute_affine_hull(Congruence_System* cgs) const;

  /*!
    \brief Transient exact affine-hull information for rounded coefficient types.

    @satisfies PPL-SPEC-001063
  */
  struct Affine_Hull_Analysis {
    std::vector<N> potential;
    std::vector<mpq_class> exact_potential;
    std::vector<dimension_type> component;
    std::vector<dimension_type> leaders;
    bool native_potential;
    bool strict_origin;
  };

  /*! \brief
    Certify feasibility and construct a potential, without computing components.

    The matrix's main diagonal must contain PLUS_INFINITY. This reads the
    stored bounds without computing closure or changing cached status.
  @satisfies PPL-SPEC-001063
    @satisfies PPL-SPEC-001064
  */
  bool compute_feasible_potential(Affine_Hull_Analysis& analysis) const;

  /*! \brief
    Finds exact feasibility and equality components of the stored difference
    graph.

    Requires the matrix representation used by compute_feasible_potential().
    Returns false for an inconsistent graph. A strict-origin certificate
    leaves components implicit; otherwise strongly connected components of
    zero reduced-cost edges identify fixed coordinate differences. A native
    potential is used only after exact feasibility is certified; rational
    fallback does not copy the full matrix.
  @satisfies PPL-SPEC-001063
    @satisfies PPL-SPEC-001064
  */
  bool compute_affine_hull_analysis(Affine_Hull_Analysis& analysis) const;

  /*! \brief
    Materializes the optional component and rational-potential data.

    Requires a successful affine-hull analysis for this unchanged matrix. A
    strict-origin result has singleton equality components. Converts a
    certified native potential exactly when the rational vector is not
    already available; this does not perform a new feasibility test.
  @satisfies PPL-SPEC-001063
    @satisfies PPL-SPEC-001064
  */
  void complete_affine_hull_analysis(Affine_Hull_Analysis& analysis) const;

  /*! \brief
    Classifies whether unary bounds alone imply every stored difference
    bound.

    Returns -1 if opposing unary bounds prove inconsistency, 1 if their
    outward sums imply all finite binary entries, and 0 if that sufficient
    interval certificate fails. Zero does not prove inconsistency or genuine
    relational dependence. Does not compute closure or change cache status.
  @satisfies PPL-SPEC-001064
  */
  int interval_constraints_status() const;

  /*! \brief
    Selects an irredundant equivalent subset of the original stored edges.

    Requires an exactly feasible potential, the zero reduced-cost components
    and their leaders for this matrix, and a dimension-compatible output bit
    matrix. A set bit in \p redundancy means the edge is omitted. Retains a
    pruned strongly connected graph within equality components, then
    indispensable quotient edges. Uses certified scaled int64 arithmetic
    when its common scale and intermediate range are proved; otherwise uses
    exact rationals. Derived rounded bounds are not substituted for original
    inequalities.
  @satisfies PPL-SPEC-001064
  */
  void compute_rounded_redundancy(const std::vector<mpq_class>& potential,
                                 const std::vector<dimension_type>& component,
                                 const std::vector<dimension_type>& leaders,
                                 Bit_Matrix& redundancy) const;

  /*! \brief
    Exports an owned irredundant description using exact graph certificates.

    Preserves the exact set denoted by the stored finite bounds, even when
    native closure is rounded. Exports equality-component offsets exactly
    and selects original cross-component inequalities using the redundancy
    mask. Can refresh closure/reduction caches and classify latent
    emptiness; the returned system owns its coefficients independently.
  @satisfies PPL-SPEC-001064
  */
  Constraint_System rounded_minimized_constraints() const;

  /*! \brief
    Checks the selected graph for exact equivalence and irredundancy.

    Requires live owned matrix storage. Checks closure status and mask
    dimensions, selected-edge finiteness, equality-component connectivity,
    implication of every original edge and absence of dispensable selected
    edges. Uses exact paths over the selected graph rather than trusting the
    producer's search trees; may allocate and update temporary workspaces.
  @satisfies PPL-SPEC-001141
  */
  bool is_rounded_reduction_valid() const;

  /*! \brief
    Compute the (zero-equivalence classes) predecessor relation.

    It is assumed that the BDS is not empty and shortest-path closed.
  @satisfies PPL-SPEC-001064
  */
  void compute_predecessors(std::vector<dimension_type>& predecessor) const;

  /*! \brief
    Compute the leaders of zero-equivalence classes.

    It is assumed that the BDS is not empty and shortest-path closed.
  @satisfies PPL-SPEC-001101
    @satisfies PPL-SPEC-001126
  */
  void compute_leaders(std::vector<dimension_type>& leaders) const;

  void drop_some_non_integer_points_helper(N& elem);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Provides the named bounded-difference set, presentation, affine or
      distance operation under its own contract.
    \param s Stream receiving the readable representation.
    \param c Geometric value whose readable description is emitted.
    \return The output stream supplied by the caller.
    @satisfies PPL-SPEC-001137
  */
  #endif
  /* @satisfies PPL-SPEC-001137 */
  friend std::ostream&
  Parma_Polyhedra_Library::IO_Operators
  ::operator<<<>(std::ostream& s, const BD_Shape<T>& c);

  //! \name Exception Throwers
  //@{
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers argument-guard failures under the common
      bounded-difference dimension and valid-use prerequisites.
    \param method Public operation name included in the exception diagnostic.
    \param y Other object whose ambient dimension is incompatible with the
      receiver.
    @satisfies PPL-SPEC-001056
  */
  #endif
  /* @satisfies PPL-SPEC-001056 */
  void throw_dimension_incompatible(const char* method,
                                    const BD_Shape& y) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers argument-guard failures under the common
      bounded-difference dimension and valid-use prerequisites.
    \param method Public operation name included in the exception diagnostic.
    \param required_dim Ambient dimension required by the attempted
      operation.
    @satisfies PPL-SPEC-001056
  */
  #endif
  /* @satisfies PPL-SPEC-001056 */
  void throw_dimension_incompatible(const char* method,
                                    dimension_type required_dim) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers argument-guard failures under the common
      bounded-difference dimension and valid-use prerequisites.
    \param method Public operation name included in the exception diagnostic.
    \param c Argument whose dimension, topology or kind fails the operation
      prerequisite.
    @satisfies PPL-SPEC-001056
  */
  #endif
  /* @satisfies PPL-SPEC-001056 */
  void throw_dimension_incompatible(const char* method,
                                    const Constraint& c) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers argument-guard failures under the common
      bounded-difference dimension and valid-use prerequisites.
    \param method Public operation name included in the exception diagnostic.
    \param cg Argument whose dimension, topology or kind fails the operation
      prerequisite.
    @satisfies PPL-SPEC-001056
  */
  #endif
  /* @satisfies PPL-SPEC-001056 */
  void throw_dimension_incompatible(const char* method,
                                    const Congruence& cg) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers argument-guard failures under the common
      bounded-difference dimension and valid-use prerequisites.
    \param method Public operation name included in the exception diagnostic.
    \param g Argument whose dimension, topology or kind fails the operation
      prerequisite.
    @satisfies PPL-SPEC-001056
  */
  #endif
  /* @satisfies PPL-SPEC-001056 */
  void throw_dimension_incompatible(const char* method,
                                    const Generator& g) const;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    Throws std::invalid_argument with the method name and the dimensions
    of this shape and the named linear expression.
  */
#endif
  /* @satisfies PPL-SPEC-001056 */
  void throw_dimension_incompatible(const char* method,
                                    const char* le_name,
                                    const Linear_Expression& le) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers argument-guard failures under the common
      bounded-difference dimension and valid-use prerequisites.
    \tparam Interval_Info Admitted Interval Info type used by the selected
      operation.
    \param method Public operation name included in the exception diagnostic.
    \param lf_name Name of the linear-form argument included in the
      diagnostic.
    \param lf Linear-form argument whose ambient dimension is being checked.
    @satisfies PPL-SPEC-001056
  */
  #endif
  /* @satisfies PPL-SPEC-001056 */
  template<typename Interval_Info>
  void
  throw_dimension_incompatible(const char* method,
                               const char* lf_name,
                               const Linear_Form<Interval<T, Interval_Info> >&
                               lf) const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Delivers argument-guard failures under the common
      bounded-difference dimension and valid-use prerequisites.
    \param method Public operation name included in the exception diagnostic.
    \param reason Explanation of the rejected argument.
    @satisfies PPL-SPEC-001056
  */
  #endif
  /* @satisfies PPL-SPEC-001056 */
  static void throw_invalid_argument(const char* method, const char* reason);
  //@} // Exception Throwers
};

#include "BDS_Status_inlines.hh"
#include "BD_Shape_inlines.hh"
#include "BD_Shape_templates.hh"

#endif // !defined(PPL_BD_SHAPE_DEFS_HH)

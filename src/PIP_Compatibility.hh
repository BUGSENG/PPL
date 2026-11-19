/* Private owned workspace for repeated integer PIP compatibility checks.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it under
terms of the GNU Affero General Public License as published by the Free
Software Foundation; version 3 of the License only. The PPL is distributed
WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public
License for more details. You should have received a copy of that license
along with the PPL; see COPYING. If not, see <https://www.gnu.org/licenses/>. */

#ifndef PPL_PIP_COMPATIBILITY_HH
#define PPL_PIP_COMPATIBILITY_HH 1

#include "PIP_Tree_defs.hh"
#include "Swapping_Vector_defs.hh"
#include <vector>
#include "Exact_Arithmetic.hh"

namespace Parma_Polyhedra_Library {
namespace PIP_Implementation {

// One active solve invocation owns this storage. Recursive invocations use
// distinct workspaces; nothing is borrowed from a problem or another frame.
// Failed/cancelled checks may leave scratch state, which load_context and
// compatibility_check reinitialize before it is consulted again.
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Owns or evaluates the original integer compatibility context and its
    exact rational replay without weakening integrality or exception
    propagation.
  @satisfies PPL-SPEC-001489
*/
#endif
/* @satisfies PPL-SPEC-001489 */
struct Compatibility_Workspace {
  typedef PIP_Tree_Node::Row Row;

  Matrix<Row> tableau;
  Swapping_Vector<Row> recycled_rows;
  Row pivot;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  std::vector<Implementation::Exact_Arithmetic> pivot_values;
  std::vector<int64_t> pivot_integers;
  std::vector<dimension_type> pivot_columns;
#endif
  std::vector<Coefficient> scaling;
  std::vector<bool> basis;
  std::vector<dimension_type> mapping;
  std::vector<dimension_type> var_row;
  std::vector<dimension_type> var_column;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Owns or evaluates the original integer compatibility context and
      its exact rational replay without weakening integrality or exception
      propagation.
    @satisfies PPL-SPEC-001489
  */
  #endif
  /* @satisfies PPL-SPEC-001489 */
  Compatibility_Workspace() : tableau(0, 0), pivot(0) {}
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Owns or evaluates the original integer compatibility context and
      its exact rational replay without weakening integrality or exception
      propagation.
    @satisfies PPL-SPEC-001489
  */
  #endif
  /* @satisfies PPL-SPEC-001489 */
  Compatibility_Workspace(const Compatibility_Workspace&) = delete;
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Owns or evaluates the original integer compatibility context and
      its exact rational replay without weakening integrality or exception
      propagation.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-001489
  */
  #endif
  /* @satisfies PPL-SPEC-001489 */
  Compatibility_Workspace& operator=(const Compatibility_Workspace&) = delete;

  // Restore the mathematical context into owned storage. Keep existing tree
  // entries (possibly as stored zeroes) so coefficient objects and backing
  // allocations can survive a succession of simplex tests. Shrinking column
  // counts still drops out-of-range entries through the ordinary row resize.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Owns or evaluates the original integer compatibility context and
      its exact rational replay without weakening integrality or exception
      propagation.
    \param context Original integer compatibility inequalities to retain or
      import.
    \param extra Optional additional compatibility inequality; null adds
      none.
    @satisfies PPL-SPEC-001489
  */
  #endif
  /* @satisfies PPL-SPEC-001489 */
  void load_context(const Matrix<Row>& context, const Row* extra);

  // Append a mathematically zero row, recycling an inactive owned cut row
  // where available. Neither matrix may borrow a row from recycled_rows.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Owns or evaluates the original integer compatibility context and
      its exact rational replay without weakening integrality or exception
      propagation.
    \param target Destination compatibility matrix receiving a cleared row.
    @satisfies PPL-SPEC-001489
  */
  #endif
  /* @satisfies PPL-SPEC-001489 */
  void add_zero_row(Matrix<Row>& target);
};

// Own unbounded rational working rows for an integer feasibility query.
// Source rows and an optional extra inequality remain unchanged. The
// predicate includes integrality; allocation and client exceptions propagate.
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Owns or evaluates the original integer compatibility context and its
    exact rational replay without weakening integrality or exception
    propagation.
  \param context Original integer compatibility inequalities to retain or
    import.
  \param extra Optional additional compatibility inequality; null adds none.
  \return True exactly when the original integer inequalities are compatible.
  @satisfies PPL-SPEC-001489
*/
#endif
/* @satisfies PPL-SPEC-001489 */
bool exact_compatibility_check(const Matrix<PIP_Tree_Node::Row>& context,
                               const PIP_Tree_Node::Row* extra = nullptr);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Owns or evaluates the original integer compatibility context and its
    exact rational replay without weakening integrality or exception
    propagation.
  \param tableau Integer compatibility tableau processed in place.
  \param workspace Reusable exact/integer compatibility scratch storage.
  \return True exactly when the integer compatibility problem is satisfiable.
  @satisfies PPL-SPEC-001489
*/
#endif
/* @satisfies PPL-SPEC-001489 */
bool compatibility_check(Matrix<PIP_Tree_Node::Row>& tableau,
                         Compatibility_Workspace& workspace);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Owns or evaluates the original integer compatibility context and its
    exact rational replay without weakening integrality or exception
    propagation.
  \param context Original integer compatibility inequalities to retain or
    import.
  \param row Additional compatibility inequality.
  \param workspace Reusable exact/integer compatibility scratch storage.
  \return True exactly when the context together with the additional row is
    compatible.
  @satisfies PPL-SPEC-001489
*/
#endif
/* @satisfies PPL-SPEC-001489 */
bool compatibility_check(const Matrix<PIP_Tree_Node::Row>& context,
                         const PIP_Tree_Node::Row& row,
                         Compatibility_Workspace& workspace);

} // namespace PIP_Implementation
} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_PIP_COMPATIBILITY_HH)

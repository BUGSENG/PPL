/* Exact owned working arithmetic for integer PIP contexts.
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

#include "ppl-config.h"
#include "PIP_Compatibility.hh"
#include "globals_defs.hh"
#include <utility>
#include <vector>

namespace Parma_Polyhedra_Library {
namespace {

/*! \brief Own a revised rational tableau for an integer feasibility query.

  Import admitted source coefficients immediately; retain no borrowed rows,
  coefficients or workspaces. Original unknowns and all introduced slacks
  are nonnegative. Reconstruct original-variable columns in variable order
  for lexicographic pivots. Fractional original unknowns supply Gomory cuts;
  a rational feasible point alone does not establish integer feasibility.
  Exceptions release this frame's storage and preserve every source value.
  Client abandonment exceptions propagate unchanged.

  @satisfies PPL-SPEC-001741
*/
class Exact_Compatibility_Context {
  using Row = std::vector<mpq_class>;
  /*!
    \brief Implements exact replay pivots and integrality cuts for the
      original parametric compatibility context.
    @satisfies PPL-SPEC-001741
  */
  struct Pivot {
    dimension_type row;
    dimension_type column;
  };

public:
  /*!
    \brief Implements exact replay pivots and integrality cuts for the
      original parametric compatibility context.
    \param context Original integer compatibility inequalities to retain or
      import.
    \param extra Optional additional compatibility inequality; null adds
      none.
    @satisfies PPL-SPEC-001741
  */
  Exact_Compatibility_Context(const Matrix<PIP_Tree_Node::Row>& context,
                               const PIP_Tree_Node::Row* extra)
    : columns_(context.num_columns()),
      variables_(columns_ == 0 ? 0 : columns_ - 1) {
    for (dimension_type i = 0; i < context.num_rows(); ++i)
      import_row(context[i]);
    if (extra != nullptr) import_row(*extra);
    if (columns_ != 0) var_column_.push_back(not_a_dimension());
    for (dimension_type j = 1; j < columns_; ++j) {
      basis_.push_back(true);
      mapping_.push_back(j);
      var_column_.push_back(j - 1);
    }
    for (dimension_type i = 0; i < rows_.size(); ++i) {
      basis_.push_back(false);
      mapping_.push_back(i);
      var_row_.push_back(variables_ + i);
    }
  }

  /*!
    \brief Implements exact replay pivots and integrality cuts for the
      original parametric compatibility context.
    \return True exactly when the specified predicate holds.
    @satisfies PPL-SPEC-001741
  */
  bool feasible() {
    if (columns_ == 0) return true;
    while (true) {
      maybe_abandon();
      Pivot selected{rows_.size(), 0};
      if (!find_pivot(selected)) return false;
      if (selected.column == 0) {
        bool integer = true;
        for (dimension_type k = 0; k < variables_; ++k) {
          if (basis_[k]) continue;
          const dimension_type row = mapping_[k];
          if (rows_[row][0].get_den() == 1) continue;
          integer = false;
          append_cut(row);
        }
        if (integer) return true;
        continue;
      }
      pivot(selected);
    }
  }

private:
  /*!
    \brief Implements exact replay pivots and integrality cuts for the
      original parametric compatibility context.
    \param source Source row or descriptor retained under the selected
      transfer/copy contract.
    @satisfies PPL-SPEC-001741
  */
  void import_row(const PIP_Tree_Node::Row& source) {
    maybe_abandon();
    PPL_ASSERT(source.size() == columns_);
    Row row(columns_);
    mpz_class coefficient;
    for (auto i = source.begin(), end = source.end(); i != end; ++i) {
      assign_r(coefficient, *i, ROUND_NOT_NEEDED);
      row[i.index()] = coefficient;
    }
    rows_.push_back(std::move(row));
  }

  // Compare scaled reconstructed columns, including their implicit units.
  // Per-component positive row scales do not affect lexicographic order.
  /*!
    \brief Implements exact replay pivots and integrality cuts for the
      original parametric compatibility context.
    \param a First pivot candidate for the exact column comparison.
    \param b Second pivot candidate for the exact column comparison.
    \param cost_a Rational cost scale for the first candidate column.
    \param cost_b Rational cost scale for the second candidate column.
    \return A negative value, zero or a positive value according to the
      scaled lexicographic column order.
    @satisfies PPL-SPEC-001741
  */
  int compare_columns(const Pivot& a, const Pivot& b,
                       const mpq_class& cost_a,
                       const mpq_class& cost_b) const {
    const mpq_class scale_a = cost_a / rows_[a.row][a.column];
    const mpq_class scale_b = cost_b / rows_[b.row][b.column];
    WEIGHT_BEGIN();
    for (dimension_type k = 0; k < mapping_.size(); ++k) {
      WEIGHT_ADD(2);
      mpq_class lhs, rhs;
      if (basis_[k]) {
        if (mapping_[k] == a.column) lhs = scale_a;
        if (mapping_[k] == b.column) rhs = scale_b;
      }
      else {
        lhs = scale_a * rows_[mapping_[k]][a.column];
        rhs = scale_b * rows_[mapping_[k]][b.column];
      }
      const int comparison = cmp(lhs, rhs);
      if (comparison != 0) return comparison;
    }
    return 0;
  }

  /*!
    \brief Implements exact replay pivots and integrality cuts for the
      original parametric compatibility context.
    \param selected Receives the next admissible pivot.
    \return True when an admissible pivot was found and written to selected.
    @satisfies PPL-SPEC-001741
  */
  bool find_pivot(Pivot& selected) const {
    const mpq_class one(1);
    for (dimension_type i = 0; i < rows_.size(); ++i) {
      if (rows_[i][0] >= 0) continue;
      Pivot candidate{i, 0};
      for (dimension_type j = 1; j < columns_; ++j) {
        if (rows_[i][j] <= 0) continue;
        const Pivot challenger{i, j};
        if (candidate.column == 0
            || compare_columns(challenger, candidate, one, one) < 0)
          candidate = challenger;
      }
      // A negative constant without a positive entry cannot be repaired
      // by nonnegative values of the current basic unknowns.
      if (candidate.column == 0) return false;
      if (selected.column == 0
          || compare_columns(candidate, selected, rows_[i][0],
                              rows_[selected.row][0]) < 0)
        selected = candidate;
    }
    return true;
  }

  /*!
    \brief Implements exact replay pivots and integrality cuts for the
      original parametric compatibility context.
    \param source Index of the fractional source row used to construct the
      cut.
    @satisfies PPL-SPEC-001741
  */
  void append_cut(dimension_type source) {
    // Complete the new row before growing vectors can invalidate references.
    Row cut(columns_);
    mpz_class floor;
    WEIGHT_BEGIN();
    for (dimension_type j = 0; j < columns_; ++j) {
      const mpq_class& value = rows_[source][j];
      mpz_fdiv_q(floor.get_mpz_t(), value.get_num_mpz_t(),
                  value.get_den_mpz_t());
      cut[j] = value - floor;
      WEIGHT_ADD(32);
    }
    cut[0] -= 1;
    const dimension_type variable = mapping_.size();
    basis_.push_back(false);
    mapping_.push_back(rows_.size());
    var_row_.push_back(variable);
    rows_.push_back(std::move(cut));
  }

  /*!
    \brief Implements exact replay pivots and integrality cuts for the
      original parametric compatibility context.
    \param selected Admissible pivot to install in the exact tableau.
    @satisfies PPL-SPEC-001741
  */
  void pivot(const Pivot& selected) {
    const dimension_type pi = selected.row, pj = selected.column;
    const dimension_type leaving = var_row_[pi];
    const dimension_type entering = var_column_[pj];
    var_row_[pi] = entering;
    var_column_[pj] = leaving;
    basis_[leaving] = true;
    basis_[entering] = false;
    mapping_[leaving] = pj;
    mapping_[entering] = pi;

    Row pivot;
    pivot.swap(rows_[pi]);
    rows_[pi].resize(columns_);
    rows_[pi][pj] = 1;
    const mpq_class divisor(pivot[pj]);
    PPL_ASSERT(divisor > 0);
    for (dimension_type i = 0; i < rows_.size(); ++i) {
      maybe_abandon();
      if (rows_[i][pj] == 0) continue;
      const mpq_class ratio = rows_[i][pj] / divisor;
      WEIGHT_BEGIN();
      for (dimension_type j = 0; j < columns_; ++j) {
        if (j == pj || pivot[j] == 0) continue;
        rows_[i][j] -= ratio * pivot[j];
        WEIGHT_ADD(134);
      }
      rows_[i][pj] = ratio;
    }
  }

  const dimension_type columns_;
  const dimension_type variables_;
  std::vector<Row> rows_;
  std::vector<bool> basis_;
  std::vector<dimension_type> mapping_;
  std::vector<dimension_type> var_row_;
  std::vector<dimension_type> var_column_;
};

} // namespace

/*! @satisfies PPL-SPEC-001741 */
bool
PIP_Implementation::exact_compatibility_check(
    const Matrix<PIP_Tree_Node::Row>& context,
    const PIP_Tree_Node::Row* extra) {
  Exact_Compatibility_Context working(context, extra);
  return working.feasible();
}

} // namespace Parma_Polyhedra_Library

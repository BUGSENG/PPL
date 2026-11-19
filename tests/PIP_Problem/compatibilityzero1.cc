/* Zero-coordinate compatibility updates and literal PIP solution oracles.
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

#include "ppl_test.hh"
#include "pip_test_oracle.hh"
#include <array>
#include <vector>

namespace {

// Test-only exposure of the protected static operation. No object is created
// and no production API/friend hook is added. The public problem API cannot
// prescribe stored sparse zeroes or the physical capacities of context rows.
/*!
  @verifies PPL-SPEC-001489
*/
struct Compatibility_Access : PIP_Tree_Node {
  using PIP_Tree_Node::compatibility_check;
};

/*!
  @verifies PPL-SPEC-001489
*/
typedef PIP_Tree_Node::Row Row;

/*!
  @verifies PPL-SPEC-001489
*/
Row
context_row(const std::array<int, 3>& coefficients, dimension_type capacity,
            bool store_zeroes) {
  Row row(3, capacity);
  for (dimension_type j = 0; j != 3; ++j) {
    if (store_zeroes || coefficients[j] != 0) {
      row[j] = coefficients[j];
    }
  }
  return row;
}

#if !PPL_USE_SPARSE_MATRIX
bool
has_capacity(const Row& row, dimension_type capacity) {
  // The public row accounting includes coefficient-owned GMP storage.
  // Remove that contribution before checking its coefficient-array capacity.
  memory_size_type coefficient_bytes = 0;
  for (dimension_type j = 0; j != row.size(); ++j) {
    coefficient_bytes += Parma_Polyhedra_Library::external_memory_in_bytes(row.get(j));
  }
  return row.external_memory_in_bytes()
    == capacity * sizeof(Coefficient) + coefficient_bytes;
}
#endif

/*! @verifies PPL-SPEC-001489 */
bool
stored_and_absent_zero_context_rows_keep_integer_feasibility() {
  // Every variable is implicitly nonnegative. 3<=2p<=4 and3<=2q<=4
  // has the unique point(2,2). Replacing the first upper bound by2p<=3
  // leaves a rational point p=3/2 but no integer point.
  for (bool explicit_zeroes : {false, true}) {
    for (int upper : {4, 3}) {
      Matrix<Row> context(0, 3);
      context.add_row(context_row({{-3, 2, 0}}, 3, explicit_zeroes));
      context.add_row(context_row({{-3, 0, 2}}, 17, explicit_zeroes));
      context.add_row(context_row({{4, 0, -2}}, 5, explicit_zeroes));
      context.add_row(context_row({{0, 0, 0}}, 9, explicit_zeroes));
      const Matrix<Row> original(context);
      const Row extra = context_row({{upper, -2, 0}}, 31, explicit_zeroes);
#if PPL_USE_SPARSE_MATRIX
      if ((context[3].find(0) != context[3].end()) != explicit_zeroes) {
        return false;
      }
#else
      if (!has_capacity(context[0], 3) || !has_capacity(context[1], 17)
          || !has_capacity(extra, 31)) {
        return false;
      }
#endif
      if (Compatibility_Access::compatibility_check(context, extra)
            != (upper == 4)
          || context != original || !context.OK()) {
        return false;
      }
      context.add_row(extra);
      if (Compatibility_Access::compatibility_check(context) != (upper == 4)
          || !context.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
const Variable x(0);
/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
const Variable p(1);
/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
const Variable y(2);
/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
const Variable q(3);
/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
const Variable z(4);
/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
const Variable r(5);

/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
Variables_Set
parameters(bool three) {
  Variables_Set result;
  result.insert(p);
  result.insert(q);
  if (three) {
    result.insert(r);
  }
  return result;
}

/* @verifies PPL-SPEC-001489 */
template <typename Cutting, typename Pivot>
PIP_Problem
problem(const std::vector<Constraint>& rows, bool three,
        Representation storage, bool reverse, Cutting cutting, Pivot pivot) {
  const dimension_type dim = three ? 6 : 4;
  Constraint_System constraints(storage);
  constraints.set_space_dimension(dim);
  for (std::size_t n = 0; n != rows.size(); ++n) {
    const Constraint& input = rows.at(reverse ? rows.size()-1-n : n);
    Linear_Expression expression(Linear_Expression(input.expression()),
                                 n % 2 ? SPARSE : DENSE);
    expression.set_space_dimension(dim);
    // Preserve the stated mathematical zero coefficients even when input
    // representation/dimension gaps differ; internal stored zeroes above are
    // covered directly without assuming a public expression retains them.
    for (dimension_type j = 0; j != dim; ++j) {
      if (j >= input.space_dimension() || input.coefficient(Variable(j)) == 0) {
        expression.set_coefficient(Variable(j), 0);
      }
    }
    constraints.insert(input.is_equality() ? expression == 0 : expression >= 0);
  }
  PIP_Problem result(dim, constraints.begin(), constraints.end(),
                     parameters(three));
  result.set_control_parameter(cutting);
  result.set_control_parameter(pivot);
  return result;
}

/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
bool
point(const PIP_Tree_Node* tree, const Coefficient& pv,
      const Coefficient& qv, const Coefficient& rv, bool three,
      bool expected_feasible, const std::vector<Coefficient>& expected) {
  std::vector<Coefficient> values(three ? 6 : 4), answer;
  values.at(p.id()) = pv;
  values.at(q.id()) = qv;
  if (three) {
    values.at(r.id()) = rv;
  }
  const std::vector<Variable> unknowns
    = three ? std::vector<Variable>{x, y, z} : std::vector<Variable>{x, y};
  const bool feasible
    = PIP_Test_Oracle::evaluate(tree, values, parameters(three), unknowns, answer);
  if (feasible != expected_feasible || (feasible && answer != expected)) {
    nout << "p=" << pv << ",q=" << qv << ",r=" << rv
         << ",feasible=" << feasible << '\n';
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001489 */
/*! @verifies PPL-SPEC-001490 */
/*! @verifies PPL-SPEC-001491 */
bool
orthogonal_parameter_blocks_keep_literal_optima_and_empty_slices() {
  // The first two unknowns have the test02 lower bounds; the independent
  // third unknown adds zero coordinates in the other blocks. Explicit finite
  // parameter bounds define the full context interpreted below.
  const std::vector<Constraint> rows
    = {2*x+3*y >= 8, 4*x-y >= 4, x <= q, y <= p,
       2*z >= r, z <= 2, p <= 4, q >= 3, q <= 6, r <= 5};
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cutting, auto pivot) {
      PIP_Problem pip = problem(rows, true, storage, reverse, cutting, pivot);
      if (pip.solve() != OPTIMIZED_PIP_PROBLEM || !pip.OK()) {
        return false;
      }
      const PIP_Tree tree = pip.solution();
      for (int pv = 0; pv != 5; ++pv) {
        for (int qv = 3; qv != 7; ++qv) {
          for (int rv = 0; rv != 6; ++rv) {
            const int xv = pv == 0 ? 4 : pv == 1 ? 3 : 2;
            const int yv = pv == 0 ? 0 : pv == 1 ? 1 : 2;
            const int zv = (rv+1)/2;
            const bool feasible = (pv != 0 || qv >= 4) && rv <= 4;
            if (!point(tree, pv, qv, rv, true, feasible, {xv, yv, zv})) {
              return false;
            }
          }
        }
      }
      return true;
    });
}

#ifdef PPL_GMP_INTEGERS
/*! @verifies PPL-SPEC-001489 */
/*! @verifies PPL-SPEC-001490 */
/*! @verifies PPL-SPEC-001491 */
bool
signed_multilimb_offsets_keep_fixed_small_periods() {
  Coefficient base = 1;
  base <<= 160;
  base += 7;
  // Wide positive/negative constants, but only periods1and2: do not ask
  // the solver to partition a multi-limb symbolic modulus.
  const std::vector<Constraint> rows
    = {x >= p-base, x <= 2, 2*y >= q-base, y <= 1,
       p >= base-2, p <= base+3, q >= base-2, q <= base+3};
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cutting, auto pivot) {
      PIP_Problem pip = problem(rows, false, storage, reverse, cutting, pivot);
      if (pip.solve() != OPTIMIZED_PIP_PROBLEM || !pip.OK()) {
        return false;
      }
      for (int pi = -2; pi != 4; ++pi) {
        for (int qi = -2; qi != 4; ++qi) {
          const int xv = pi > 0 ? pi : 0;
          const int yv = qi > 0 ? (qi+1)/2 : 0;
          if (!point(pip.solution(), base+pi, base+qi, 0, false,
                     pi <= 2 && qi <= 2, {xv, yv})) {
            return false;
          }
        }
      }
      return true;
    });
}
#endif

} // namespace

BEGIN_MAIN
DO_TEST(stored_and_absent_zero_context_rows_keep_integer_feasibility);
DO_TEST(orthogonal_parameter_blocks_keep_literal_optima_and_empty_slices);
#ifdef PPL_GMP_INTEGERS
DO_TEST(signed_multilimb_offsets_keep_fixed_small_periods);
#endif
END_MAIN

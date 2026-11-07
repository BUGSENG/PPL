/* Test integer enclosures used by exact steepest-edge pricing.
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

#include "ppl_test.hh"

namespace {
/*! @verifies PPL-SPEC-001480
    @verifies PPL-SPEC-001476 */
bool
large_basis_exact_pricing_preserves_public_optima() {
#if defined(PPL_GMP_INTEGERS) && PPL_USE_SPARSE_MATRIX
  const Variable x(0), y(1), z(2);
  const mpz_class h = (mpz_class(1) << 1100) + 1;
  MIP_Problem problem(131);
  problem.set_control_parameter(MIP_Problem::PRICING_STEEPEST_EDGE_EXACT);
  problem.add_constraint(x >= 0);
  problem.add_constraint(y >= 0);
  problem.add_constraint(z >= 0);
  problem.add_constraint(h*x + z == 1);
  for (unsigned i = 3; i < 131; ++i) {
    const Variable u(i);
    problem.add_constraint(u >= 0);
    problem.add_constraint(y + u == 1);
  }
  problem.set_objective_function(x + y);
  if (problem.solve() != OPTIMIZED_MIP_PROBLEM) {
    return false;
  }
  Coefficient numerator, denominator;
  problem.optimal_value(numerator, denominator);
  if (numerator*h != (h + 1)*denominator) {
    return false;
  }
  problem.set_objective_function(z + 2*Variable(3));
  if (problem.solve() != OPTIMIZED_MIP_PROBLEM) {
    return false;
  }
  problem.optimal_value(numerator, denominator);
  const Generator& point = problem.optimizing_point();
  const Coefficient divisor = point.divisor();
  if (numerator != 3*denominator || divisor <= 0
      || point.coefficient(x) != 0 || point.coefficient(y) != 0
      || point.coefficient(z) != divisor) {
    return false;
  }
  for (unsigned i = 3; i < 131; ++i) {
    if (point.coefficient(Variable(i)) != divisor) {
      return false;
    }
  }
  return problem.OK();
#else
  return true;
#endif
}
} // namespace
BEGIN_MAIN
DO_TEST(large_basis_exact_pricing_preserves_public_optima);
END_MAIN

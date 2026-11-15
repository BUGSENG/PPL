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
site: https://bugseng.com/ppl . */

// The reduced test-only bound reaches resource-limited integration paths.
#define PPL_TEST_PRICING_ACCUMULATOR_LIMIT 4294967295ULL
#include "../../src/MIP_Problem.cc"
#include "mip_test_declarations.hh"

/*! @verifies PPL-SPEC-001480 */
bool
reduced_pricing_bounds_preserve_sums_on_overflow() {
#if defined(PPL_GMP_INTEGERS) && PPL_USE_SPARSE_MATRIX
  constexpr std::uint64_t limit = PPL_TEST_PRICING_ACCUMULATOR_LIMIT;
  const Pricing_Leading one{1, 1, 0};
  Pricing_Bounds sum{limit - 1, limit - 1};
  if (!pricing_add_square(sum, one, one, 0)
      || sum.lower != limit || sum.upper != limit) {
    return false;
  }
  if (pricing_add_square(sum, one, one, 0)
      || sum.lower != limit || sum.upper != limit) {
    return false;
  }
  mpz_class scratch;
  const auto large = pricing_leading((mpz_class(1) << 30) - 1, scratch);
  Pricing_Bounds preserved{7, 9};
  const auto scale = 4 * large.shift;
  if (pricing_add_square(preserved, large, large, scale)
      || preserved.lower != 7 || preserved.upper != 9) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-001480 */
bool
pricing_overflow_preserves_exact_candidates() {
#if defined(PPL_GMP_INTEGERS) && PPL_USE_SPARSE_MATRIX
  PPL::Matrix<PPL::Sparse_Row> tableau(128, 5);
  PPL::Sparse_Row cost(5);
  cost[1] = 1;
  cost[3] = 100;
  const mpz_class entry = mpz_class(1) << 1100;
  const mpz_class squared_lcm = mpz_class(1) << 2200;
  const std::vector<PPL::Coefficient> factors(128, PPL::Coefficient(1));
  for (PPL::dimension_type i = 0; i < 128; ++i) {
    tableau[i][1] = entry;
    tableau[i][3] = entry;
  }
  std::vector<std::pair<PPL::dimension_type, PPL::Coefficient>> columns{
    {1, squared_lcm}, {3, squared_lcm}};
  const auto original = columns;
  prune_exact_pricing_columns(tableau, cost, factors, squared_lcm, columns);
  return columns == original;
#else
  return true;
#endif
}

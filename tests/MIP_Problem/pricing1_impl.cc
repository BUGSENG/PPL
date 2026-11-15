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

// Exercise the actual translation-unit-local bounds and fallback predicates.
#include "../../src/MIP_Problem.cc"
#include "mip_test_declarations.hh"

/*! @verifies PPL-SPEC-001480 */
bool
test_pricing_bounds() {
#if defined(PPL_GMP_INTEGERS) && PPL_USE_SPARSE_MATRIX
  mpz_class scratch;
  for (unsigned a_bits : {0U, 14U, 15U, 16U, 31U, 64U, 127U, 1024U}) {
    for (unsigned b_bits : {0U, 15U, 32U, 63U, 65U, 256U, 4096U}) {
      for (int delta : {-1, 0, 1}) {
        const mpz_class a = (mpz_class(1) << a_bits) + delta;
        const mpz_class b = -((mpz_class(1) << b_bits) + delta);
        const auto leading_a = pricing_leading(a, scratch);
        const auto leading_b = pricing_leading(b, scratch);
        const mpz_class exact = a * a * b * b;
        const unsigned total = 2 * (a_bits + b_bits);
        for (unsigned scale : {0U, 1U, 30U, 63U, 64U, 65U,
                               total, total + 1, total + 65}) {
          Pricing_Bounds bounds{0, 0};
          if (!pricing_add_square(bounds, leading_a, leading_b, scale)) {
            if (scale >= total + 65) {
              return false;
            }
            continue;
          }
          const mpz_class lower = pricing_integer(bounds.lower) << scale;
          const mpz_class upper = pricing_integer(bounds.upper) << scale;
          if (lower > exact || upper < exact) {
            return false;
          }
          // Bounds on a sum must also contain the exact sum.
          if (pricing_add_square(bounds, leading_a, leading_b, scale)
              && ((pricing_integer(bounds.lower) << scale) > 2 * exact
                  || (pricing_integer(bounds.upper) << scale) < 2 * exact)) {
            return false;
          }
        }
      }
    }
  }
  const auto maximum = std::numeric_limits<std::uint64_t>::max();
  if (pricing_integer(maximum) != (mpz_class(1) << 64) - 1) {
    return false;
  }
  Pricing_Bounds full{maximum, maximum};
  const Pricing_Leading one{1, 1, 0};
  if (pricing_add_square(full, one, one, 0)
      || full.lower != maximum || full.upper != maximum) {
    return false;
  }
  const Pricing_Leading huge{1, 1, 4096};
  Pricing_Bounds empty{0, 0};
  if (pricing_add_square(empty, huge, huge, 0)
      || empty.lower != 0 || empty.upper != 0) {
    return false;
  }
  // Exercise pruning directly, so retaining every candidate is not enough
  // to pass the oracle tests. Equal and close scores must remain available.
  PPL::Matrix<PPL::Sparse_Row> tableau(2, 5);
  PPL::Sparse_Row cost(5);
  const mpz_class squared_lcm = mpz_class(1) << 4096;
  std::vector<PPL::Coefficient> factors(2, PPL::Coefficient(1));
  for (unsigned pattern = 0; pattern != 3; ++pattern) {
    cost[1] = pattern == 0 ? mpz_class(1) : mpz_class(1) << 4096;
    cost[3] = pattern == 0 ? mpz_class(100) : mpz_class(cost.get(1) + pattern - 1);
    std::vector<std::pair<PPL::dimension_type, PPL::Coefficient>> columns{
      {1, squared_lcm}, {3, squared_lcm}};
    prune_exact_pricing_columns(tableau, cost, factors, squared_lcm, columns);
    if ((pattern == 0 && (columns.size() != 1 || columns[0].first != 3))
        || (pattern != 0 && (columns.size() != 2 || columns[0].first != 1
                            || columns[1].first != 3))) {
      return false;
    }
  }
  for (unsigned x_shift : {0U, 1U, 63U, 64U, 65U, 4096U}) {
    for (unsigned y_shift : {0U, 1U, 63U, 64U, 65U, 4096U}) {
      for (unsigned x : {0U, 1U, 2U, 17U, 65535U}) {
        for (unsigned y : {0U, 1U, 2U, 17U, 65535U}) {
          const mpz_class exact_x = mpz_class(x) << x_shift;
          const mpz_class exact_y = mpz_class(y) << y_shift;
          const int expected = mpz_cmp(exact_x.get_mpz_t(), exact_y.get_mpz_t());
          const int actual = pricing_compare(mpz_class(x), x_shift,
                                              mpz_class(y), y_shift);
          if ((actual > 0) != (expected > 0)
              || (actual < 0) != (expected < 0)) {
            return false;
          }
        }
      }
    }
  }
#endif
  return true;
}

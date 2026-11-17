/* Octagonal affine-allocation failure cleanup.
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

#include "ppl_test.hh"
#include "bdshapeaffineoracle.hh"
#include "octagonalshapeconversionoracle.hh"
#include "boxallocationfixture.hh"

namespace {

namespace O = BD_Shape_Affine_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace Q = Octagonal_Shape_Value_Oracle;
namespace V = BD_Shape_Value_Oracle;
using O::Linear;

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
std::string
record(const T& x) {
  std::ostringstream out;
  x.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
void
apply(unsigned operation, Octagonal_Shape<T>& value,
      const Linear_Expression& e, const Linear_Expression& left,
      const Linear_Expression& high, Coefficient_traits::const_reference d) {
  const Variable x(0);
  switch (operation) {
  case 0:
    value.affine_image(x, e, d);
    break;
  case 1:
    value.affine_preimage(x, e, d);
    break;
  case 2:
    value.generalized_affine_image(x, LESS_OR_EQUAL, e, d);
    break;
  case 3:
    value.generalized_affine_preimage(x, GREATER_OR_EQUAL, e, d);
    break;
  case 4:
    value.generalized_affine_image(left, LESS_OR_EQUAL, e);
    break;
  case 5:
    value.generalized_affine_preimage(left, GREATER_OR_EQUAL, e);
    break;
  case 6:
    value.bounded_affine_image(x, e, high, d);
    break;
  case 7:
    value.bounded_affine_preimage(x, e, high, d);
    break;
  case 8:
    value.generalized_affine_image(left, EQUAL, e);
    break;
  case 9:
    value.generalized_affine_image(Linear_Expression(0), LESS_OR_EQUAL, e);
    break;
  case 10:
    value.generalized_affine_image(Linear_Expression(0), EQUAL, e);
    break;
  }
}

/*!
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001207
  @verifies PPL-SPEC-001208
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001210
  @verifies PPL-SPEC-001211
  @verifies PPL-SPEC-001212
  @verifies PPL-SPEC-001213
*/
template <typename T>
bool
rational_forms_type() {
  const std::vector<Linear> rows{
    {{1, 0}, 0, 1}, {{-1, 0}, 3, 1}, {{1, -1}, -1, 0}};
  const Linear e{{2, -1}, 1, 0}, left{{1, 1}, 1, 0}, high{{1, 2}, 3, 0};
  const auto expression = O::expression(e), lhs = O::expression(left),
             upper = O::expression(high);
  const auto e_before = record(expression), l_before = record(lhs),
             u_before = record(upper);
  const Octagonal_Shape<T> seed(Q::constraints(2, rows));
  for (unsigned operation = 0; operation < 11; ++operation) {
    const bool backward =
      operation == 1 || operation == 3 || operation == 5 || operation == 7;
    const auto relation =
      operation < 4 ? O::single_relation(2, 0, e, 1,
                                         operation < 2    ? EQUAL
                                         : operation == 2 ? LESS_OR_EQUAL
                                                          : GREATER_OR_EQUAL)
      : operation >= 9
        ? O::expression_relation(2, Linear{{0, 0}, 0, 0},
                                 operation == 9 ? LESS_OR_EQUAL : EQUAL, e)
      : (operation < 6 || operation == 8)
        ? O::expression_relation(
            2, left, operation == 4 ? LESS_OR_EQUAL
                     : operation == 5 ? GREATER_OR_EQUAL : EQUAL, e)
        : O::bounded_relation(2, 0, e, high, 1);
    const auto expected = O::transfer(2, rows, relation, backward);
    {
      auto warm = seed;
      apply(operation, warm, expression, lhs, upper,
            expression.inhomogeneous_term());
    }
    // Measure this operation after warming its pools. Equality transfers
    // can run two LP optimizations and exceed the old fixed sweep limit.
    const long counting_limit = 1L << 28;
    long allocation_sites = 0;
    {
      auto measured = seed;
      {
        Box_Allocation::Observe observation;
        Box_Allocation::fail_after = counting_limit;
        apply(operation, measured, expression, lhs, upper,
              expression.inhomogeneous_term());
        allocation_sites = counting_limit - Box_Allocation::fail_after;
        Box_Allocation::fail_after = -1;
      }
    }
    bool completed = false;
    for (long position = 0; position <= allocation_sites; ++position) {
      {
        auto value = seed;
        {
          Box_Allocation::Observe observation;
          Box_Allocation::fail_after = position;
          try {
            apply(operation, value, expression, lhs, upper,
                  expression.inhomogeneous_term());
            Box_Allocation::fail_after = -1;
            completed = true;
          } catch (const std::bad_alloc&) {
          }
          Box_Allocation::fail_after = -1;
        }
        if (completed && (value.space_dimension() != 2 || !value.OK() ||
                          !C::subset(2, expected, Q::observe(value).rows))) {
          std::cerr << "Affine allocation result: operation " << operation
                    << ", position " << position << std::endl;
          return false;
        }
        if (record(expression) != e_before || record(lhs) != l_before ||
            record(upper) != u_before) {
          std::cerr << "Affine allocation input changed: operation " << operation
                    << ", position " << position << std::endl;
          return false;
        }
      }
      if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
        std::cerr << "Affine allocation ownership: operation " << operation
                  << ", position " << position << ", retained "
                  << Box_Allocation::live_bytes() << std::endl;
        return false;
      }
      if (completed) {
        break;
      }
    }
    if (!completed) {
      std::cerr << "Affine allocation sweep exhausted: operation " << operation
                << ", measured sites " << allocation_sites << std::endl;
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001207
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001210
    @verifies PPL-SPEC-001211
    @verifies PPL-SPEC-001212
    @verifies PPL-SPEC-001213 */
bool
affine_allocation_cleanup() {
  return rational_forms_type<mpq_class>() &&
         rational_forms_type<std::int32_t>();
}
} // namespace

BEGIN_MAIN
DO_TEST(affine_allocation_cleanup);
END_MAIN

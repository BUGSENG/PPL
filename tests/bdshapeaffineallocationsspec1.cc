/* Bounded-difference affine-allocation failure cleanup.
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
#include "boxallocationfixture.hh"

namespace {

namespace O = BD_Shape_Affine_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using O::Linear;

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
  @verifies PPL-SPEC-001119
*/
template <typename T>
std::string
record(const T& x) {
  std::ostringstream out;
  x.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
*/
template <typename T>
void
apply(unsigned operation, BD_Shape<T>& value, const Linear_Expression& e,
      const Linear_Expression& left, const Linear_Expression& high,
      Coefficient_traits::const_reference d) {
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
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
  @verifies PPL-SPEC-001113
  @verifies PPL-SPEC-001114
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001116
  @verifies PPL-SPEC-001117
  @verifies PPL-SPEC-001118
*/
template <typename T>
bool
rational_forms_type(bool difference = false) {
  const std::vector<Linear> rows{
    {{1, 0}, 0, 1}, {{-1, 0}, 3, 1}, {{1, -1}, -1, 0}};
  const Linear e{{2, -1}, 1, 0}, left{{1, difference ? -1 : 1}, 1, 0}, high{{1, 2}, 3, 0};
  const auto expression = O::expression(e), lhs = O::expression(left),
             upper = O::expression(high);
  const auto e_before = record(expression), l_before = record(lhs),
             u_before = record(upper);
  const BD_Shape<T> seed(V::constraints(2, rows));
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
        if (completed &&
            (value.space_dimension() != 2 || !value.OK() ||
             !C::subset(2, expected, C::observe(value.constraints())))) {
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

/*! @verifies PPL-SPEC-001111
    @verifies PPL-SPEC-001112
    @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114
    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001116
    @verifies PPL-SPEC-001117
    @verifies PPL-SPEC-001118 */
bool
affine_allocation_cleanup() {
  return rational_forms_type<mpq_class>() &&
         rational_forms_type<std::int32_t>() &&
         rational_forms_type<mpq_class>(true) &&
         rational_forms_type<std::int32_t>(true);
}

/*!
  @verifies PPL-SPEC-001119
*/
template <typename T>
bool
interval_form_type() {
  using I = Interval<T, Floating_Real_Open_Interval_Info>;
  using F = Linear_Form<I>;
  const std::vector<Linear> rows{
    {{1, 0}, 0, 1}, {{-1, 0}, 3, 1}, {{1, -1}, -1, 0}};
  I coefficient(T(-2));
  coefficient.join_assign(T(1));
  F form{I(1)};
  form += F(Variable(0)) * coefficient;
  form += F(Variable(1)) * I(2);
  const auto before = record(form);
  const BD_Shape<T> seed(V::constraints(2, rows));
  std::vector<O::Halfspaces> expected;
  for (int a : {-2, 1}) {
    expected.push_back(O::transfer(
      2, rows, O::single_relation(2, 0, {{a, 2}, 1, 0}, 1, EQUAL), false));
  }
  {
    auto warm = seed;
    warm.affine_form_image(Variable(0), form);
  }
  bool completed = false;
  for (long position = 0; position < 512; ++position) {
    {
      auto value = seed;
      {
        Box_Allocation::Observe observation;
        Box_Allocation::fail_after = position;
        try {
          value.affine_form_image(Variable(0), form);
          Box_Allocation::fail_after = -1;
          completed = true;
        } catch (const std::bad_alloc&) {
        }
        Box_Allocation::fail_after = -1;
      }
      if (record(form) != before) {
        return false;
      }
      if (completed) {
        if (value.space_dimension() != 2 || !value.OK()) {
          return false;
        }
        const auto actual = C::observe(value.constraints());
        for (const auto& corner : expected) {
          if (!C::subset(2, corner, actual)) {
            return false;
          }
        }
      }
    }
    if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
      return false;
    }
    if (completed) {
      break;
    }
  }
  return completed;
}

/*! @verifies PPL-SPEC-001119 */
bool
interval_form_allocation_cleanup() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const auto saved = fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));
#if PPL_SUPPORTED_FLOAT
  okay = interval_form_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = interval_form_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = interval_form_type<long double>() && okay;
#endif
  if (fpu_get_rounding_direction() != round_fpu_dir(ROUND_UP)) {
    okay = false;
  }
  fpu_restore_rounding_direction(saved);
#endif
  return okay;
}
} // namespace

BEGIN_MAIN
DO_TEST(affine_allocation_cleanup);
DO_TEST(interval_form_allocation_cleanup);
END_MAIN

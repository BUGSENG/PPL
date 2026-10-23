/* Test BD and octagonal extended metric boundary conventions.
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

using Metric_Number = Checked_Number<mpq_class, Extended_Number_Policy>;
using Rational_BD_Shape = BD_Shape<mpq_class>;
using Rational_Octagonal_Shape = Octagonal_Shape<mpq_class>;

enum class Expected_Distance {
  zero,
  plus_infinity,
  undefined
};

// The explicit intermediate-type overload needs all three template arguments
// here: specifying mpq_class alone would also match the result-type overload.
template <typename Shape>
bool invoke_metric(unsigned metric, unsigned form, Metric_Number& result,
                   const Shape& x, const Shape& y, Rounding_Dir rounding) {
  if (form == 0) {
    if (metric == 0) {
      return rectilinear_distance_assign(result, x, y, rounding);
    }
    if (metric == 1) {
      return euclidean_distance_assign(result, x, y, rounding);
    }
    return l_infinity_distance_assign(result, x, y, rounding);
  }
  if (form == 1) {
    if (metric == 0) {
      return rectilinear_distance_assign<mpq_class, mpq_class, mpq_class>
        (result, x, y, rounding);
    }
    if (metric == 1) {
      return euclidean_distance_assign<mpq_class, mpq_class, mpq_class>
        (result, x, y, rounding);
    }
    return l_infinity_distance_assign<mpq_class, mpq_class, mpq_class>
      (result, x, y, rounding);
  }
  Metric_Number temporary0, temporary1, temporary2;
  if (metric == 0) {
    return rectilinear_distance_assign(result, x, y, rounding,
                                       temporary0, temporary1, temporary2);
  }
  if (metric == 1) {
    return euclidean_distance_assign(result, x, y, rounding,
                                     temporary0, temporary1, temporary2);
  }
  return l_infinity_distance_assign(result, x, y, rounding,
                                    temporary0, temporary1, temporary2);
}

template <typename Shape>
bool check_case(unsigned metric, const Shape& x, const Shape& y,
                 Expected_Distance expected) {
  unsigned observations = 0;
  for (bool reverse : {false, true}) {
    for (Rounding_Dir rounding : {ROUND_DOWN, ROUND_UP}) {
      for (unsigned form = 0; form != 3; ++form) {
        // Each invocation gets its own public history, including lazy empty
        // inputs. No equality, output or invariant query runs before the call.
        const Shape first(reverse ? y : x);
        const Shape second(reverse ? x : y);
        const Shape saved_first(first), saved_second(second);
        Metric_Number result(7, ROUND_NOT_NEEDED);
        const bool defined
          = invoke_metric(metric, form, result, first, second, rounding);
        bool ok = defined == (expected != Expected_Distance::undefined);
        if (defined && expected == Expected_Distance::zero) {
          ok = ok && result == 0;
        }
        else if (defined && expected == Expected_Distance::plus_infinity) {
          ok = ok && is_plus_infinity(result);
        }
        // The value of result is deliberately not inspected when undefined.
        ok = ok && first == saved_first && second == saved_second
          && first.OK() && second.OK();
        if (!ok) {
          nout << "metric boundary mismatch: metric=" << metric
               << " overload=" << form << " reverse=" << reverse
               << " rounding=" << rounding << " defined=" << defined;
          if (defined) {
            nout << " result=" << result;
          }
          nout << endl;
          return false;
        }
        ++observations;
      }
    }
  }
  return observations == 12;
}

template <typename Shape>
bool metric_boundaries(unsigned metric) {
  const Variable A(0), B(1);
  const Shape zero_universe(0, UNIVERSE), zero_empty(0, EMPTY);
  const Shape empty(2, EMPTY), other_dimension_empty(3, EMPTY);
  const Shape other_dimension_universe(3, UNIVERSE);
  const Shape positive_universe(2, UNIVERSE);
  Shape bounded(2);
  bounded.add_constraint(A >= 1);
  bounded.add_constraint(A <= 3);
  bounded.add_constraint(B == -2);
  // The same segment, obtained using a different insertion history and an
  // independently entailed row: A-B <= 5 follows from A<=3 and B=-2.
  Shape same_bounded(2);
  same_bounded.add_constraint(B == -2);
  same_bounded.add_constraint(A <= 3);
  same_bounded.add_constraint(A >= 1);
  same_bounded.add_constraint(A - B <= 5);
  Shape lazy_empty(2);
  lazy_empty.add_constraint(A <= 0);
  lazy_empty.add_constraint(A >= 1);

  return check_case(metric, zero_universe, zero_universe,
                     Expected_Distance::zero)
    && check_case(metric, zero_empty, zero_empty, Expected_Distance::zero)
    && check_case(metric, zero_empty, zero_universe,
                   Expected_Distance::plus_infinity)
    && check_case(metric, empty, empty, Expected_Distance::zero)
    && check_case(metric, empty, bounded, Expected_Distance::plus_infinity)
    && check_case(metric, lazy_empty, bounded,
                   Expected_Distance::plus_infinity)
    && check_case(metric, lazy_empty, empty, Expected_Distance::zero)
    && check_case(metric, bounded, same_bounded, Expected_Distance::zero)
    && check_case(metric, bounded, other_dimension_universe,
                   Expected_Distance::undefined)
    && check_case(metric, empty, other_dimension_empty,
                   Expected_Distance::undefined)
    && check_case(metric, empty, other_dimension_universe,
                   Expected_Distance::undefined)
    && check_case(metric, zero_universe, positive_universe,
                   Expected_Distance::undefined);
}

/*! @verifies PPL-SPEC-001142
    @verifies PPL-SPEC-001145 */
bool bd_rectilinear_boundaries() {
  return metric_boundaries<Rational_BD_Shape>(0);
}
/*! @verifies PPL-SPEC-001143
    @verifies PPL-SPEC-001145 */
bool bd_euclidean_boundaries() {
  return metric_boundaries<Rational_BD_Shape>(1);
}
/*! @verifies PPL-SPEC-001144
    @verifies PPL-SPEC-001145 */
bool bd_l_infinity_boundaries() {
  return metric_boundaries<Rational_BD_Shape>(2);
}
bool octagonal_rectilinear_boundaries() {
  return metric_boundaries<Rational_Octagonal_Shape>(0);
}
bool octagonal_euclidean_boundaries() {
  return metric_boundaries<Rational_Octagonal_Shape>(1);
}
bool octagonal_l_infinity_boundaries() {
  return metric_boundaries<Rational_Octagonal_Shape>(2);
}

} // namespace

BEGIN_MAIN
  DO_TEST(bd_rectilinear_boundaries);
  DO_TEST(bd_euclidean_boundaries);
  DO_TEST(bd_l_infinity_boundaries);
  DO_TEST(octagonal_rectilinear_boundaries);
  DO_TEST(octagonal_euclidean_boundaries);
  DO_TEST(octagonal_l_infinity_boundaries);
END_MAIN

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
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <cfenv>

namespace {

/*!
  @verifies PPL-SPEC-001142
  @verifies PPL-SPEC-001143
  @verifies PPL-SPEC-001144
  @verifies PPL-SPEC-001145
*/
using Metric_Number = Checked_Number<mpq_class, Extended_Number_Policy>;
/* @verifies PPL-SPEC-001142
   @verifies PPL-SPEC-001143
   @verifies PPL-SPEC-001144
   @verifies PPL-SPEC-001145 */
using Rational_BD_Shape = BD_Shape<mpq_class>;
/* @verifies PPL-SPEC-001230
   @verifies PPL-SPEC-001231
   @verifies PPL-SPEC-001232
   @verifies PPL-SPEC-001233 */
using Rational_Octagonal_Shape = Octagonal_Shape<mpq_class>;

/*!
  @verifies PPL-SPEC-001142
  @verifies PPL-SPEC-001143
  @verifies PPL-SPEC-001144
  @verifies PPL-SPEC-001145
*/
enum class Expected_Distance {
  zero,
  plus_infinity,
  undefined
};

// The explicit intermediate-type overload needs all three template arguments
// here: specifying mpq_class alone would also match the result-type overload.
/*!
  @verifies PPL-SPEC-001142
  @verifies PPL-SPEC-001143
  @verifies PPL-SPEC-001144
  @verifies PPL-SPEC-001145
*/
template <typename Shape>
bool
invoke_metric(unsigned metric, unsigned form, Metric_Number& result,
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
      return rectilinear_distance_assign<mpq_class, mpq_class, mpq_class>(
        result, x, y, rounding);
    }
    if (metric == 1) {
      return euclidean_distance_assign<mpq_class, mpq_class, mpq_class>(
        result, x, y, rounding);
    }
    return l_infinity_distance_assign<mpq_class, mpq_class, mpq_class>(
      result, x, y, rounding);
  }
  Metric_Number temporary0, temporary1, temporary2;
  if (metric == 0) {
    return rectilinear_distance_assign(result, x, y, rounding, temporary0,
                                       temporary1, temporary2);
  }
  if (metric == 1) {
    return euclidean_distance_assign(result, x, y, rounding, temporary0,
                                     temporary1, temporary2);
  }
  return l_infinity_distance_assign(result, x, y, rounding, temporary0,
                                    temporary1, temporary2);
}

/*!
  @verifies PPL-SPEC-001142
  @verifies PPL-SPEC-001143
  @verifies PPL-SPEC-001144
  @verifies PPL-SPEC-001145
*/
template <typename Shape>
bool
check_case(unsigned metric, const Shape& x, const Shape& y,
           Expected_Distance expected) {
  unsigned observations = 0;
  for (bool reverse : {false, true}) {
    for (Rounding_Dir rounding : {ROUND_DOWN, ROUND_UP}) {
      for (unsigned form = 0; form != 3; ++form) {
        // Each invocation gets its own public history, including lazy empty
        // inputs. No equality, output or invariant query runs before the
        // call.
        const Shape first(reverse ? y : x);
        const Shape second(reverse ? x : y);
        const Shape saved_first(first), saved_second(second);
        Metric_Number result(7, ROUND_NOT_NEEDED);
        const bool defined =
          invoke_metric(metric, form, result, first, second, rounding);
        bool ok = defined == (expected != Expected_Distance::undefined);
        if (defined && expected == Expected_Distance::zero) {
          ok = ok && result == 0;
        } else if (defined && expected == Expected_Distance::plus_infinity) {
          ok = ok && is_plus_infinity(result);
        }
        // The value of result is deliberately not inspected when undefined.
        ok = ok && first == saved_first && second == saved_second &&
             first.OK() && second.OK();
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

/*!
  @verifies PPL-SPEC-001142
  @verifies PPL-SPEC-001143
  @verifies PPL-SPEC-001144
  @verifies PPL-SPEC-001145
*/
template <typename Shape>
bool
metric_boundaries(unsigned metric) {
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
                    Expected_Distance::zero) &&
         check_case(metric, zero_empty, zero_empty,
                    Expected_Distance::zero) &&
         check_case(metric, zero_empty, zero_universe,
                    Expected_Distance::plus_infinity) &&
         check_case(metric, empty, empty, Expected_Distance::zero) &&
         check_case(metric, empty, bounded,
                    Expected_Distance::plus_infinity) &&
         check_case(metric, lazy_empty, bounded,
                    Expected_Distance::plus_infinity) &&
         check_case(metric, lazy_empty, empty, Expected_Distance::zero) &&
         check_case(metric, bounded, same_bounded, Expected_Distance::zero) &&
         check_case(metric, bounded, other_dimension_universe,
                    Expected_Distance::undefined) &&
         check_case(metric, empty, other_dimension_empty,
                    Expected_Distance::undefined) &&
         check_case(metric, empty, other_dimension_universe,
                    Expected_Distance::undefined) &&
         check_case(metric, zero_universe, positive_universe,
                    Expected_Distance::undefined);
}

/*! @verifies PPL-SPEC-001142
    @verifies PPL-SPEC-001145 */
bool
bd_rectilinear_boundaries() {
  return metric_boundaries<Rational_BD_Shape>(0);
}

/*! @verifies PPL-SPEC-001143
    @verifies PPL-SPEC-001145 */
bool
bd_euclidean_boundaries() {
  return metric_boundaries<Rational_BD_Shape>(1);
}

/*! @verifies PPL-SPEC-001144
    @verifies PPL-SPEC-001145 */
bool
bd_l_infinity_boundaries() {
  return metric_boundaries<Rational_BD_Shape>(2);
}

/*!
  \brief Check octagonal rectilinear boundaries.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
*/
bool
octagonal_rectilinear_boundaries() {
  return metric_boundaries<Rational_Octagonal_Shape>(0);
}

/*!
  \brief Check octagonal euclidean boundaries.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001232
*/
bool
octagonal_euclidean_boundaries() {
  return metric_boundaries<Rational_Octagonal_Shape>(1);
}

/*!
  \brief Check octagonal l infinity boundaries.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001233
*/
bool
octagonal_l_infinity_boundaries() {
  return metric_boundaries<Rational_Octagonal_Shape>(2);
}

/* @verifies PPL-SPEC-001230
   @verifies PPL-SPEC-001231
   @verifies PPL-SPEC-001232
   @verifies PPL-SPEC-001233 */
template <typename Work>
bool
directed_component_call(unsigned metric, unsigned form,
                        Checked_Number<Work, Extended_Number_Policy>& result,
                        const Octagonal_Shape<mpq_class>& x,
                        const Octagonal_Shape<mpq_class>& y,
                        Rounding_Dir dir) {
  if (form == 0) {
    if (metric == 0) {
      return rectilinear_distance_assign(result, x, y, dir);
    }
    if (metric == 1) {
      return euclidean_distance_assign(result, x, y, dir);
    }
    return l_infinity_distance_assign(result, x, y, dir);
  }
  if (form == 1) {
    if (metric == 0) {
      return rectilinear_distance_assign<Work, Work, mpq_class>(result, x, y,
                                                                dir);
    }
    if (metric == 1) {
      return euclidean_distance_assign<Work, Work, mpq_class>(result, x, y,
                                                              dir);
    }
    return l_infinity_distance_assign<Work, Work, mpq_class>(result, x, y,
                                                             dir);
  }
  if (form == 2) {
    Work a, b, c;
    Work* scratch[] = {&a, &b, &c};
    scratch[metric] = &result.raw_value();
    if (metric == 0) {
      return rectilinear_distance_assign(result, x, y, dir, *scratch[0],
                                         *scratch[1], *scratch[2]);
    }
    if (metric == 1) {
      return euclidean_distance_assign(result, x, y, dir, *scratch[0],
                                       *scratch[1], *scratch[2]);
    }
    return l_infinity_distance_assign(result, x, y, dir, *scratch[0],
                                      *scratch[1], *scratch[2]);
  }
  using W = Checked_Number<Work, Extended_Number_Policy>;
  W a, b, c;
  W* scratch[] = {&a, &b, &c};
  scratch[metric] = &result;
  if (metric == 0) {
    return rectilinear_distance_assign(result, x, y, dir, *scratch[0],
                                       *scratch[1], *scratch[2]);
  }
  if (metric == 1) {
    return euclidean_distance_assign(result, x, y, dir, *scratch[0],
                                     *scratch[1], *scratch[2]);
  }
  return l_infinity_distance_assign(result, x, y, dir, *scratch[0],
                                    *scratch[1], *scratch[2]);
}

/* @verifies PPL-SPEC-001230
   @verifies PPL-SPEC-001231
   @verifies PPL-SPEC-001232
   @verifies PPL-SPEC-001233 */
template <typename Work>
bool
public_directed_components_type() {
  const Rounding_Dir requests[] = {ROUND_DOWN, ROUND_UP,
                                   ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION};
  for (int sign : {-1, 1}) {
    for (unsigned separation : {0U, 1U, 2U}) {
      const mpq_class a(sign, 3);
      const mpq_class b = separation == 0   ? a
                          : separation == 1 ? mpq_class(4 * sign, 11)
                                            : mpq_class(10 * sign, 3);
      Octagonal_Shape<mpq_class> x(1), y(1);
      x.add_constraint(3 * Variable(0) == sign);
      y.add_constraint((separation == 1 ? 11 : 3) * Variable(0) ==
                       (separation == 0   ? sign
                        : separation == 1 ? 4 * sign
                                          : 10 * sign));
      const Octagonal_Shape<mpq_class> saved_x(x), saved_y(y);
      mpq_class delta = a - b;
      if (delta < 0) {
        delta = -delta;
      }
      for (bool same_owner : {false, true}) {
        if (same_owner && separation != 0) {
          continue;
        }
        const Octagonal_Shape<mpq_class>& right = same_owner ? x : y;
        for (unsigned metric = 0; metric != 3; ++metric) {
          for (auto dir : requests) {
            for (unsigned form = 0; form != 4; ++form) {
              Checked_Number<Work, Extended_Number_Policy> result;
              if (!directed_component_call(metric, form, result, x, right,
                                           dir) ||
                  is_not_a_number(result) || is_plus_infinity(result) ||
                  is_minus_infinity(result)) {
                return false;
              }
              mpq_class observed;
              assign_r(observed, result, ROUND_NOT_NEEDED);
              if (observed < 0) {
                return false;
              }
              if (metric == 1) {
                const mpq_class squared = 8 * delta * delta;
                if (round_up(dir) ? observed * observed < squared
                                  : observed * observed > squared) {
                  return false;
                }
              } else {
                const mpq_class exact = (metric == 0 ? 4 : 2) * delta;
                if (round_up(dir) ? observed < exact : observed > exact) {
                  return false;
                }
              }
            }
          }
        }
      }
      if (!x.OK() || !y.OK() || x != saved_x || y != saved_y) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check octagonal downward conversion bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
bool
octagonal_downward_conversion_bounds() {
  struct Precision_State {
    unsigned saved = irrational_precision();

    ~Precision_State() {
      set_irrational_precision(saved);
    }
  } precision;

  set_irrational_precision(48);
  bool okay = public_directed_components_type<mpz_class>() &&
              public_directed_components_type<mpq_class>();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  if (std::fesetround(FE_UPWARD) != 0) {
    std::fesetenv(&saved);
    return false;
  }
  try {
#if PPL_SUPPORTED_FLOAT
    okay = public_directed_components_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
    okay = public_directed_components_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    okay = public_directed_components_type<long double>() && okay;
#endif
  } catch (...) {
    std::fesetenv(&saved);
    throw;
  }
  okay = std::fegetround() == FE_UPWARD && okay;
  okay = std::fesetenv(&saved) == 0 && okay;
#endif
  return okay;
}
} // namespace

BEGIN_MAIN
DO_TEST(bd_rectilinear_boundaries);
DO_TEST(bd_euclidean_boundaries);
DO_TEST(bd_l_infinity_boundaries);
DO_TEST(octagonal_rectilinear_boundaries);
DO_TEST(octagonal_euclidean_boundaries);
DO_TEST(octagonal_l_infinity_boundaries);
DO_TEST(octagonal_downward_conversion_bounds);
END_MAIN

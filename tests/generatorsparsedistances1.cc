/* Sparse generator-distance numerical and dispatch tests.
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
#include <algorithm>
#include <array>
#include <cfenv>
#include <cstring>
#include <type_traits>

namespace {

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename To, typename Work>
bool
distance(unsigned norm, Checked_Number<To, Extended_Number_Policy>& result,
         const Generator& x, const Generator& y, Rounding_Dir dir,
         Work& a, Work& b, Work& c) {
  if (norm == 0) {
    return rectilinear_distance_assign(result, x, y, dir, a, b, c);
  }
  if (norm == 1) {
    return euclidean_distance_assign(result, x, y, dir, a, b, c);
  }
  return l_infinity_distance_assign(result, x, y, dir, a, b, c);
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename T>
mpq_class
rational(const T& value) {
  mpq_class result;
  assign_r(result, value, ROUND_NOT_NEEDED);
  return result;
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename T>
bool
same_value(const T& a, const T& b) {
  if constexpr (std::is_same_v<T, mpq_class>) {
    return a == b;
  } else {
    return std::memcmp(&a, &b, sizeof(T)) == 0;
  }
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
std::array<mpq_class, 3>
exact_norms(const Generator& x, const Generator& y) {
  std::array<mpq_class, 3> result = {0, 0, 0};
  for (dimension_type i = 0; i != x.space_dimension(); ++i) {
    mpq_class delta = rational(x.coefficient(Variable(i))) / rational(x.divisor())
                     - rational(y.coefficient(Variable(i))) / rational(y.divisor());
    if (delta < 0) {
      delta = -delta;
    }
    result[0] += delta;
    result[1] += delta * delta;
    if (delta > result[2]) {
      result[2] = delta;
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename T>
bool
directed_bound(const T& value, unsigned norm, Rounding_Dir dir,
               const std::array<mpq_class, 3>& exact) {
  const mpq_class q = rational(value);
  if (q < 0) {
    return false;
  }
  const mpq_class observed = norm == 1 ? mpq_class(q*q) : q;
  return round_down(dir) ? observed <= exact[norm] : observed >= exact[norm];
}

/* @verifies PPL-SPEC-001579
   @verifies PPL-SPEC-001580
   @verifies PPL-SPEC-001581
   @verifies PPL-SPEC-001582
   @verifies PPL-SPEC-001653 */
template <typename W, typename To>
struct Observation {
  using Work = Checked_Number<W, Extended_Number_Policy>;
  Checked_Number<To, Extended_Number_Policy> result;
  Work a, b, c;
  bool success;
  int flags, rounding;
  /* @verifies PPL-SPEC-001579
     @verifies PPL-SPEC-001580
     @verifies PPL-SPEC-001581
     @verifies PPL-SPEC-001582
     @verifies PPL-SPEC-001653 */
  Observation() : success(false), flags(0), rounding(0) {
    assign_r(result, 17, ROUND_NOT_NEEDED);
    assign_r(a, 19, ROUND_NOT_NEEDED);
    assign_r(b, 23, ROUND_NOT_NEEDED);
    assign_r(c, 29, ROUND_NOT_NEEDED);
  }
};

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename W, typename To>
Observation<W, To>
observe(unsigned norm, const Generator& x, const Generator& y, Rounding_Dir dir) {
  Observation<W, To> result;
  std::feclearexcept(FE_ALL_EXCEPT);
  result.success = distance(norm, result.result, x, y, dir,
                             result.a, result.b, result.c);
  result.flags = std::fetestexcept(FE_ALL_EXCEPT);
  result.rounding = std::fegetround();
  return result;
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename W, typename To>
bool
same_observation(const Observation<W, To>& a, const Observation<W, To>& b) {
  return a.success == b.success && a.flags == b.flags && a.rounding == b.rounding
         && same_value(a.result.raw_value(), b.result.raw_value())
         && same_value(a.a.raw_value(), b.a.raw_value())
         && same_value(a.b.raw_value(), b.b.raw_value())
         && same_value(a.c.raw_value(), b.c.raw_value());
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
std::pair<Generator, Generator>
points(dimension_type dimension, unsigned pattern, Representation xr,
       Representation yr) {
  Linear_Expression x, y;
  x.set_space_dimension(dimension);
  y.set_space_dimension(dimension);
  for (dimension_type i = 0; i != dimension; ++i) {
    const bool xa = pattern == 0 ? false : pattern == 11 ? i == 1 : pattern == 1 ? i == 0
                   : pattern == 2 ? i + 1 == dimension
                   : pattern == 3 ? i % 67 == 0
                   : pattern == 4 || pattern == 5 ? i % 8 == 0
                   : pattern == 6 ? i % 2 == 0
                   : pattern == 8 ? false : pattern == 9 ? i == dimension / 2
                   : true;
    const bool ya = pattern == 0 ? false : pattern == 11 ? i == 1 : pattern == 1 ? i == 0
                   : pattern == 2 ? i + 1 == dimension
                   : pattern == 3 ? i % 67 == 0
                   : pattern == 4 ? i % 8 == 0 : pattern == 5 ? i % 8 == 4
                   : pattern == 6 ? i % 2 == 0
                   : pattern == 10 ? false : pattern == 9 ? i == dimension / 2
                   : true;
    if (xa) {
      x.set_coefficient(Variable(i), Coefficient(pattern == 9 ? 1 : int(i % 3) + 1));
    }
    if (ya) {
      y.set_coefficient(Variable(i), Coefficient(pattern == 9 ? 1 : int(i % 4) - 2));
    }
  }
  return {point(x, pattern == 9 ? 3 : 2, xr), closure_point(y, 3, yr)};
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename W, typename To>
bool
check_storage_pairs() {
  for (dimension_type dimension : {dimension_type(0), dimension_type(1),
                                   dimension_type(63), dimension_type(64),
                                   dimension_type(65), dimension_type(256)}) {
    for (unsigned pattern = 0; pattern != 12; ++pattern) {
      for (Representation xr : {DENSE, SPARSE}) {
        for (Representation yr : {DENSE, SPARSE}) {
          const auto sources = points(dimension, pattern, xr, yr);
          const Generator dx(sources.first, DENSE), dy(sources.second, DENSE);
          const auto exact = exact_norms(sources.first, sources.second);
          for (unsigned norm = 0; norm != 3; ++norm) {
            for (Rounding_Dir dir : {ROUND_UP, ROUND_DOWN}) {
              const auto observed = observe<W, To>(norm, sources.first,
                                                   sources.second, dir);
              const auto dense = observe<W, To>(norm, dx, dy, dir);
              if (!observed.success || !same_observation(observed, dense)
                  || !directed_bound(observed.result.raw_value(), norm, dir, exact)) {
                return false;
              }
            }
          }
          if (!sources.first.is_equal_to(dx) || !sources.second.is_equal_to(dy)
              || sources.first.representation() != xr
              || sources.second.representation() != yr) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001579
    @verifies PPL-SPEC-001580
    @verifies PPL-SPEC-001581
    @verifies PPL-SPEC-001582
    @verifies PPL-SPEC-001653 */
bool
sparse_norms_preserve_bounds_workspaces_and_fpu_state() {
  return check_storage_pairs<mpq_class, mpq_class>()
#if PPL_SUPPORTED_DOUBLE
         && check_storage_pairs<double, double>()
         && check_storage_pairs<mpq_class, double>()
#endif
         ;
}

/*!
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename T>
bool
check_aliases() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  for (dimension_type dimension : {dimension_type(1), dimension_type(63),
                                   dimension_type(128)}) {
    for (Representation yr : {DENSE, SPARSE}) {
      for (unsigned pattern : {0U, 3U, 5U, 8U, 9U, 10U, 11U}) {
        const auto sources = points(dimension, pattern, SPARSE, yr);
        const Generator dx(sources.first, DENSE), dy(sources.second, DENSE);
        const auto exact = exact_norms(sources.first, sources.second);
        for (unsigned norm = 0; norm != 3; ++norm) {
          for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP,
                                  ROUND_DOWN | ROUND_STRICT_RELATION,
                                  ROUND_UP | ROUND_STRICT_RELATION}) {
            for (unsigned alias = 0; alias != 3; ++alias) {
              Number actual, expected;
              assign_r(actual, 17, ROUND_NOT_NEEDED);
              assign_r(expected, 17, ROUND_NOT_NEEDED);
              std::array<T, 3> a = {T(19), T(23), T(29)}, b = a;
              std::array<T*, 3> ap = {&a[0], &a[1], &a[2]};
              std::array<T*, 3> bp = {&b[0], &b[1], &b[2]};
              ap[alias] = &actual.raw_value();
              bp[alias] = &expected.raw_value();
              if (!distance(norm, actual, sources.first, sources.second, dir,
                            *ap[0], *ap[1], *ap[2])
                  || !distance(norm, expected, dx, dy, dir, *bp[0], *bp[1], *bp[2])
                  || !same_value(actual.raw_value(), expected.raw_value())
                  || !directed_bound(actual.raw_value(), norm, dir, exact)) {
                return false;
              }
              std::array<Number, 3> c, d;
              for (unsigned i = 0; i != 3; ++i) {
                assign_r(c[i], 19 + 4*i, ROUND_NOT_NEEDED);
                assign_r(d[i], 19 + 4*i, ROUND_NOT_NEEDED);
              }
              if (!distance(norm, c[alias], sources.first, sources.second, dir,
                            c[0], c[1], c[2])
                  || !distance(norm, d[alias], dx, dy, dir, d[0], d[1], d[2])) {
                return false;
              }
              for (unsigned i = 0; i != 3; ++i) {
                if (!same_value(*ap[i], *bp[i])
                    || !same_value(c[i].raw_value(), d[i].raw_value())) {
                  return false;
                }
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001582
    @verifies PPL-SPEC-001653 */
bool
sparse_output_aliases_raw_and_checked_workspaces() {
  return check_aliases<mpq_class>()
#if PPL_SUPPORTED_DOUBLE
         && check_aliases<double>()
#endif
         ;
}

/* @verifies PPL-SPEC-001582
   @verifies PPL-SPEC-001653 */
struct Counting_Specialization {
  static unsigned steps;
  /* @verifies PPL-SPEC-001582
     @verifies PPL-SPEC-001653 */
  template <typename T>
  static void combine(T& accumulator, T& difference, Rounding_Dir dir) {
    ++steps;
    add_assign_r(accumulator, accumulator, difference, dir);
  }
  /* @verifies PPL-SPEC-001582
     @verifies PPL-SPEC-001653 */
  template <typename T> static void finalize(T&, Rounding_Dir) {}
};
unsigned Counting_Specialization::steps = 0;

/*! @verifies PPL-SPEC-001582
    @verifies PPL-SPEC-001653 */
bool
custom_specializations_keep_every_coordinate_step() {
  const auto sources = points(128, 1, SPARSE, SPARSE);
  using Q = Checked_Number<mpq_class, Extended_Number_Policy>;
  Q result, a, b, c;
  Counting_Specialization::steps = 0;
  return l_m_distance_assign<Counting_Specialization>(result, sources.first,
                                                      sources.second, ROUND_UP,
                                                      a, b, c)
         && Counting_Specialization::steps == 128;
}

/*! @verifies PPL-SPEC-001653 */
bool
one_dimensional_zero_kernel_retains_its_zero_step() {
  using Q = Checked_Number<mpq_class, Extended_Number_Policy>;
  const auto sources = points(1, 0, SPARSE, SPARSE);
  Q result, a, b, c;
  return l_m_distance_assign_impl<true, Rectilinear_Distance_Specialization<Q>>(
           result, sources.first, sources.second, ROUND_DOWN, a, b, c)
         && result.raw_value() == 0;
}

} // namespace
BEGIN_MAIN
  DO_TEST(sparse_norms_preserve_bounds_workspaces_and_fpu_state);
  DO_TEST(sparse_output_aliases_raw_and_checked_workspaces);
  DO_TEST(custom_specializations_keep_every_coordinate_step);
  DO_TEST(one_dimensional_zero_kernel_retains_its_zero_step);
END_MAIN

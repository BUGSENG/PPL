/* Exact octagonal query semantics and finite-path boundedness.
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
#include "Shape_Congruence_Queries.hh"
#include <algorithm>
#include <limits>
#include <sstream>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001157
*/
using Point = std::vector<mpq_class>;
/*!
  @verifies PPL-SPEC-001157
*/
using Points = std::vector<Point>;

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001157
  @verifies PPL-SPEC-001160
*/
struct Upward_Rounding {
  fpu_rounding_control_word_type saved;

  /*!
    @verifies PPL-SPEC-001157
    @verifies PPL-SPEC-001160
  */
  Upward_Rounding()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*! \brief
    Restore the PPL rounding direction saved on entry to this fixture.

    @verifies PPL-SPEC-001157
    @verifies PPL-SPEC-001160
  */
  ~Upward_Rounding() {
    fpu_restore_rounding_direction(saved);
  }
};
#endif

/*!
  @verifies PPL-SPEC-001157
*/
mpq_class
exact(Coefficient_traits::const_reference value) {
  mpq_class result;
  assign_r(result, value, ROUND_NOT_NEEDED);
  return result;
}

/*!
  @verifies PPL-SPEC-001157
*/
mpq_class
half(int value) {
  mpq_class result(value);
  result /= 2;
  return result;
}

/*!
  @verifies PPL-SPEC-001157
*/
mpq_class
evaluate(const Constraint& row, const Point& point) {
  mpq_class result = exact(row.inhomogeneous_term());
  for (dimension_type i = 0; i < row.space_dimension(); ++i) {
    result += exact(row.coefficient(Variable(i))) * point[i];
  }
  return result;
}

// A linear form on a rectangle attains both extrema at vertices; convexity
// supplies every intermediate value. This oracle uses no shape cache, path
// computation, target arithmetic or implementation endpoint classifier.
/*!
  @verifies PPL-SPEC-001157
*/
Poly_Con_Relation
corner_relation(const Constraint& row, const Points& corners) {
  mpq_class minimum = evaluate(row, corners.front());
  mpq_class maximum = minimum;
  for (const auto& corner : corners) {
    const mpq_class value = evaluate(row, corner);
    minimum = std::min(minimum, value);
    maximum = std::max(maximum, value);
  }
  const bool zero_everywhere = minimum == 0 && maximum == 0;
  const bool all = row.is_equality()            ? zero_everywhere
                   : row.is_strict_inequality() ? minimum > 0
                                                : minimum >= 0;
  const bool none = row.is_equality()            ? minimum > 0 || maximum < 0
                    : row.is_strict_inequality() ? maximum <= 0
                                                 : maximum < 0;
  if (zero_everywhere) {
    return Poly_Con_Relation::saturates() &&
           (all ? Poly_Con_Relation::is_included()
                : Poly_Con_Relation::is_disjoint());
  }
  if (all) {
    return Poly_Con_Relation::is_included();
  }
  if (none) {
    return Poly_Con_Relation::is_disjoint();
  }
  return Poly_Con_Relation::strictly_intersects();
}

/*!
  @verifies PPL-SPEC-001157
*/
template <typename T>
bool
matches_corners(const Octagonal_Shape<T>& shape, const Constraint& row,
                const Points& corners) {
  std::ostringstream before, after;
  row.ascii_dump(before);
  const Poly_Con_Relation expected = corner_relation(row, corners);
  const Poly_Con_Relation actual = shape.relation_with(row);
  row.ascii_dump(after);
  if (actual != expected || before.str() != after.str()) {
    nout << "Unexpected relation for ";
    row.ascii_dump(nout);
    nout << '\n';
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001157
*/
template <typename T>
bool
exact_unary_upper_boundary(const Octagonal_Shape<T>& shape,
                           Coefficient_traits::const_reference endpoint) {
  const Variable x(0);
  const Linear_Expression expression = x - endpoint;
  return shape.relation_with(expression <= 0) ==
           Poly_Con_Relation::is_included() &&
         shape.relation_with(expression < 0) ==
           Poly_Con_Relation::strictly_intersects() &&
         shape.relation_with(expression > 0) ==
           Poly_Con_Relation::is_disjoint() &&
         shape.relation_with(expression == 0) ==
           Poly_Con_Relation::strictly_intersects();
}

/*!
  @verifies PPL-SPEC-001157
*/
template <typename T>
bool
unary_image_crosses_zero(const Octagonal_Shape<T>& shape) {
  const Variable x(0);
  for (const Constraint& row : {x <= 0, x < 0, x == 0}) {
    if (shape.relation_with(row) !=
        Poly_Con_Relation::strictly_intersects()) {
      return false;
    }
  }
  return shape.OK();
}

/*!
  @verifies PPL-SPEC-001157
*/
bool
bounded_hidden_unary_lower_endpoint() {
  const Variable x(0), y(1), z(2);
  Octagonal_Shape<signed char> shape(3);
  shape.add_constraint(x - y <= 100);
  shape.add_constraint(y - z <= 100);
  shape.add_constraint(z <= 1);
  // Exact row addition gives image x=(-infinity,201], attained at
  // (x,y,z)=(201,101,1); its doubled unary entry cannot fit signed char.
  if (!unary_image_crosses_zero(shape)) {
    return false;
  }
#if PPL_COEFFICIENT_BITS == 0
  // The boundary row's extraction doubles201; keep it within the
  // configured input-Coefficient range as required by numerical
  // prerequisites.
  return exact_unary_upper_boundary(shape, Coefficient(201));
#else
  return true;
#endif
}

/*!
  @verifies PPL-SPEC-001157
*/
template <typename T>
bool
first_arm_graph_relaxations(Coefficient_traits::const_reference h,
                            Coefficient_traits::const_reference k,
                            Coefficient_traits::const_reference limit) {
  const Variable w(0), b(1), a(2), c(3), x(4);
  // Row addition proves c-w<=K; the exact real point w=0,a=H,b=H+K,
  // c=K attains it. H+K rounds or overflows in the selected native profiles.
  const mpq_class endpoint = exact(k);
  const mpq_class witness_a = exact(h), witness_b = witness_a + endpoint;
  if (witness_b - witness_a != endpoint ||
      endpoint - witness_b != -witness_a) {
    return false;
  }
  for (bool correlated : {false, true}) {
    Octagonal_Shape<T> shape(5);
    shape.add_constraint(w == 0);
    shape.add_constraint(a - w <= h);
    shape.add_constraint(b - a <= k);
    shape.add_constraint(c - b <= -h);
    shape.add_constraint(c - w <= limit);
    if (correlated) {
      shape.add_constraint(w + x <= 1);
    }
    // With x free or bounded above by1, both signs of w+x take positive
    // and negative values. The finite binary row selects a different
    // native cache arm, while the same lossy paths remain in the graph.
    for (int sign : {-1, 1}) {
      const Linear_Expression expression = sign * w + sign * x;
      for (const Constraint& row :
           {expression >= 0, expression > 0, expression == 0}) {
        if (shape.relation_with(row) !=
            Poly_Con_Relation::strictly_intersects()) {
          return false;
        }
      }
    }
    if (shape.relation_with(c - w <= k) != Poly_Con_Relation::is_included() ||
        shape.relation_with(c - w > k) != Poly_Con_Relation::is_disjoint() ||
        !shape.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001157
*/
template <typename T>
bool
one_unary_constraint_masks() {
  const Variable x(0), y(1);
  for (const Variable& bounded : {x, y}) {
    for (int sign : {-1, 1}) {
      for (bool correlated : {false, true}) {
        Octagonal_Shape<T> halfspace(2);
        halfspace.add_constraint(sign * bounded <= 1);
        if (correlated) {
          halfspace.add_constraint(x + y <= 1);
        }
        // The origin has an open neighborhood in either source. Every
        // nonzero signed normal below therefore takes both signs, so each
        // equality, strict or weak comparison with zero strictly intersects.
        // Correlation supplies a finite binary row even when a contributing
        // unary bound is missing.
        for (int a : {-1, 1}) {
          for (int b : {-1, 1}) {
            const Linear_Expression expression = a * x + b * y;
            for (const Constraint& row :
                 {expression >= 0, expression > 0, expression == 0}) {
              if (halfspace.relation_with(row) !=
                  Poly_Con_Relation::strictly_intersects()) {
                return false;
              }
            }
          }
        }
        if (!halfspace.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001157
*/
template <typename T>
bool
half_integral_unbounded_endpoints() {
  const Variable x(0), y(1);
  for (int doubled_upper : {1, 2}) {
    for (int sign : {-1, 1}) {
      Octagonal_Shape<T> orthant(2);
      orthant.add_constraint(sign * 2 * x <= doubled_upper);
      orthant.add_constraint(sign * y <= 1);
      // The image of 4*sign*(x+y) is (-infinity,2*doubled_upper+4],
      // attained at (sign*doubled_upper/2,sign). Binary support3/2 is
      // rounded to2 in integral caches, whereas support2 is already exact.
      const int maximum = 2 * doubled_upper + 4;
      for (int offset : {-1, 0, 1}) {
        const int threshold = maximum + offset;
        const Linear_Expression expression =
          sign * 4 * x + sign * 4 * y - threshold;
        const auto intersects = Poly_Con_Relation::strictly_intersects();
        const auto disjoint = Poly_Con_Relation::is_disjoint();
        const auto included = Poly_Con_Relation::is_included();
        if (orthant.relation_with(expression == 0) !=
              (threshold > maximum ? disjoint : intersects) ||
            orthant.relation_with(expression > 0) !=
              (threshold >= maximum ? disjoint : intersects) ||
            orthant.relation_with(expression >= 0) !=
              (threshold > maximum ? disjoint : intersects) ||
            orthant.relation_with(expression <= 0) !=
              (threshold >= maximum ? included : intersects) ||
            orthant.relation_with(expression < 0) !=
              (threshold > maximum ? included : intersects)) {
          return false;
        }
      }
      if (!orthant.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001157
*/
template <typename T>
bool
half_rectangles() {
  const Variable x(0), y(1);
  for (int sign : {-1, 1}) {
    Octagonal_Shape<T> shape(2);
    shape.add_constraint(2 * x >= (sign < 0 ? -1 : 0));
    shape.add_constraint(2 * x <= (sign < 0 ? 0 : 1));
    shape.add_constraint(y >= (sign < 0 ? -1 : 0));
    shape.add_constraint(y <= (sign < 0 ? 0 : 1));
    Points corners;
    for (int a : {0, 1}) {
      for (int b : {0, 1}) {
        corners.push_back({half(sign * a), mpq_class(sign * b)});
      }
    }
    for (int a : {-1, 0, 1}) {
      for (int b : {-1, 0, 1}) {
        for (int k = -4; k <= 4; ++k) {
          const Linear_Expression expression = 2 * a * x + 2 * b * y + k;
          for (const Constraint& row :
               {expression >= 0, expression > 0, expression == 0}) {
            if (!matches_corners(shape, row, corners)) {
              return false;
            }
          }
        }
      }
    }
    if (!shape.OK() || shape.space_dimension() != 2) {
      return false;
    }
  }
  return one_unary_constraint_masks<T>() &&
         half_integral_unbounded_endpoints<T>();
}

/*! @verifies PPL-SPEC-001157 Checks all octagonal signs, strict/weak/equality
 * rows and both signs of half-integral endpoints against rational corners. */
bool
exact_relations_on_half_integral_rectangles() {
  bool ok = half_rectangles<signed char>() && half_rectangles<mpz_class>() &&
            half_rectangles<mpq_class>();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Upward_Rounding rounding;
#if PPL_SUPPORTED_FLOAT
  ok = half_rectangles<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = half_rectangles<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = half_rectangles<long double>() && ok;
#endif
#endif
  return ok;
}

/*!
  @verifies PPL-SPEC-001157
*/
template <typename T>
bool
half_singletons() {
  const Variable x(0), y(1);
  for (int sign : {-1, 1}) {
    Octagonal_Shape<T> point(2);
    point.add_constraint(2 * x == sign);
    point.add_constraint(y == sign);
    const Points corners{{half(sign), mpq_class(sign)}};
    for (const Constraint& row :
         {2 * x + 2 * y == 3 * sign, 2 * x + 2 * y > 3 * sign,
          2 * x - 2 * y == -sign, 2 * x == sign, 2 * x > sign}) {
      if (!matches_corners(point, row, corners)) {
        return false;
      }
    }
    if (!point.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001157 Checks binary half-point saturation and the
 * unchanged exact doubled-unary classification in integral caches. */
bool
half_integral_singletons_preserve_saturation() {
  return half_singletons<signed char>() && half_singletons<mpz_class>() &&
         half_singletons<mpq_class>();
}

/*!
  @verifies PPL-SPEC-001157
*/
template <typename T>
bool
one_sided_half_sum_relations(Coefficient_traits::const_reference h) {
  const Variable x(0), y(1);
  for (int sign : {-1, 1}) {
    Octagonal_Shape<T> orthant(2);
    orthant.add_constraint(sign * x <= h);
    orthant.add_constraint(sign * y <= h);
    // The image of sign*(x+y) is exactly (-infinity,2H]: each point
    // below 2H is obtained by holding one coordinate at its endpoint.
    // With no opposite unary bounds, the two graph components have no
    // connecting finite path; only the exact strong half-sum supplies 2H.
    for (int offset : {-1, 0, 1}) {
      const Linear_Expression expression =
        sign * x + sign * y - (2 * h + offset);
      const auto intersects = Poly_Con_Relation::strictly_intersects();
      const auto disjoint = Poly_Con_Relation::is_disjoint();
      const auto included = Poly_Con_Relation::is_included();
      if (orthant.relation_with(expression == 0) !=
            (offset > 0 ? disjoint : intersects) ||
          orthant.relation_with(expression > 0) !=
            (offset >= 0 ? disjoint : intersects) ||
          orthant.relation_with(expression >= 0) !=
            (offset > 0 ? disjoint : intersects) ||
          orthant.relation_with(expression <= 0) !=
            (offset >= 0 ? included : intersects) ||
          orthant.relation_with(expression < 0) !=
            (offset > 0 ? included : intersects)) {
        return false;
      }
    }
    if (!orthant.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001157 Checks exact half-sum supports when
 * native strengthening cannot store the intermediate sum of unary rows. */
bool
missing_direct_bounds_use_exact_half_sums() {
  const Variable x(0), y(1);
  for (int sign : {-1, 1}) {
    Octagonal_Shape<signed char> square(2);
    for (const Variable& variable : {x, y}) {
      square.add_constraint(variable >= (sign < 0 ? -60 : 0));
      square.add_constraint(variable <= (sign < 0 ? 0 : 60));
    }
    Points corners;
    for (int a : {0, 60}) {
      for (int b : {0, 60}) {
        corners.push_back({mpq_class(sign * a), mpq_class(sign * b)});
      }
    }
    // Each doubled unary bound fits the cache, whereas their sum 240
    // does not. The real sum endpoint remains exactly +120 or -120.
    for (int threshold : {119, 120, 121}) {
      const Linear_Expression expression = x + y - sign * threshold;
      for (const Constraint& row :
           {expression >= 0, expression > 0, expression == 0}) {
        if (!matches_corners(square, row, corners)) {
          return false;
        }
      }
    }
    if (!square.OK()) {
      return false;
    }
  }
  return one_sided_half_sum_relations<signed char>(60) &&
         bounded_hidden_unary_lower_endpoint() &&
         first_arm_graph_relaxations<signed char>(100, 100, 110) &&
         first_arm_graph_relaxations<signed char>(-100, -100, -50);
}

/*! @verifies PPL-SPEC-001160 Checks finite real bounds hidden by native
 * doubled-unary/path overflow and both unary reachability alternatives. */
bool
bounded_cache_overflow_keeps_finite_bounds() {
  const Variable x(0), y(1), z(2);
  Octagonal_Shape<signed char> upper(2);
  upper.add_constraint(x <= 60);
  upper.add_constraint(y <= 60);
  // sup(x+y)=120. Computing it through (120+120)/2 overflows
  // signed-char cache arithmetic before the division; no lower bound exists.
  if (!upper.bounds_from_above(x + y) || upper.bounds_from_below(x + y) ||
      !upper.bounds_from_above(x) || !upper.bounds_from_above(y)) {
    return false;
  }
  Octagonal_Shape<signed char> lower(2);
  lower.add_constraint(x >= -60);
  lower.add_constraint(y >= -60);
  if (!lower.bounds_from_below(x + y) || lower.bounds_from_above(x + y)) {
    return false;
  }
  for (const Variable& bounded : {x, y}) {
    Octagonal_Shape<signed char> one_sided(2);
    one_sided.add_constraint(bounded <= 60);
    if (one_sided.bounds_from_above(x + y) ||
        one_sided.bounds_from_below(x + y) || !one_sided.OK()) {
      return false;
    }
  }
  Octagonal_Shape<signed char> chain(3);
  chain.add_constraint(x - y <= 100);
  chain.add_constraint(y - z <= 100);
  chain.add_constraint(z <= 1);
  // Literal row addition gives x<=201, a finite real upper bound even
  // though neither the intermediate 200 nor doubled 402 fits the cache.
  return chain.bounds_from_above(x) && !chain.bounds_from_below(x) &&
         upper.OK() && lower.OK() && chain.OK();
}

/*!
  @verifies PPL-SPEC-001160
*/
template <typename T>
bool
exact_cached_bound_cases() {
  const Variable x(0), y(1);
  Octagonal_Shape<T> upper(2);
  upper.add_constraint(x <= 2);
  upper.add_constraint(y <= 3);
  if (!upper.bounds_from_above(x + y) || upper.bounds_from_below(x + y) ||
      !upper.bounds_from_above(x) || !upper.bounds_from_below(-x) ||
      !upper.bounds_from_above(x + 2 * y) ||
      upper.bounds_from_below(x + 2 * y) ||
      !upper.bounds_from_above(Linear_Expression(1)) ||
      !upper.bounds_from_below(Linear_Expression(1))) {
    return false;
  }
  upper.add_constraint(x >= 0);
  upper.add_constraint(y >= 0);
  return upper.bounds_from_above(x + y) && upper.bounds_from_below(x + y) &&
         upper.bounds_from_above(x + 2 * y) &&
         upper.bounds_from_below(x + 2 * y) && upper.OK();
}

/*! @verifies PPL-SPEC-001160 Checks exact-unbounded cached answers and
 * the unchanged solver path for a non-octagonal affine objective. */
bool
exact_unbounded_caches_keep_bound_decisions() {
  return exact_cached_bound_cases<mpz_class>() &&
         exact_cached_bound_cases<mpq_class>();
}

#if PPL_COEFFICIENT_BITS == 0
/*!
  @verifies PPL-SPEC-001160
*/
template <typename T>
bool
overflowing_floating_bound() {
  const Variable x(0), y(1);
  Coefficient h = 1;
  mul_2exp_assign(h, h, std::numeric_limits<T>::max_exponent - 2);
  Octagonal_Shape<T> shape(2);
  shape.add_constraint(x - y <= 2 * h);
  shape.add_constraint(y <= h);
  // x <= 3H is finite, while its doubled unary bound 6H overflows.
  if (!shape.bounds_from_above(x) || shape.bounds_from_below(x) ||
      !shape.bounds_from_above(x - y) || !shape.OK()) {
    return false;
  }
  Octagonal_Shape<T> upper(2), lower(2);
  upper.add_constraint(x <= h);
  upper.add_constraint(y <= h);
  lower.add_constraint(x >= -h);
  lower.add_constraint(y >= -h);
  if (!upper.bounds_from_above(x + y) || upper.bounds_from_below(x + y) ||
      !lower.bounds_from_below(x + y) || lower.bounds_from_above(x + y)) {
    return false;
  }
  for (const Variable& bounded : {x, y}) {
    Octagonal_Shape<T> one_sided(2);
    one_sided.add_constraint(bounded <= h);
    if (one_sided.bounds_from_above(x + y) ||
        one_sided.bounds_from_below(x + y) || !one_sided.OK()) {
      return false;
    }
  }
  return upper.OK() && lower.OK();
}
#endif

/*! @verifies PPL-SPEC-001160 Checks finite-path boundedness after overflow
 * for each available native floating format. */
bool
floating_cache_overflow_keeps_finite_bounds() {
#if PPL_COEFFICIENT_BITS == 0 &&                                             \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
  Upward_Rounding rounding;
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = overflowing_floating_bound<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = overflowing_floating_bound<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = overflowing_floating_bound<long double>() && ok;
#endif
  return ok;
#else
  return true;
#endif
}

#if PPL_COEFFICIENT_BITS == 0
/*!
  @verifies PPL-SPEC-001157
*/
template <typename T>
bool
floating_singleton() {
  const Variable x(0), y(1);
  Coefficient h = 1;
  mul_2exp_assign(h, h, std::numeric_limits<T>::digits + 2);
  for (int sign : {-1, 1}) {
    Octagonal_Shape<T> point(2);
    point.add_constraint(x == sign * h);
    point.add_constraint(y == sign);
    const Points corners{{sign * exact(h), mpq_class(sign)}};
    for (const Constraint& row :
         {x + y == sign * (h + 1), x + y > sign * (h + 1),
          x - y == sign * (h - 1), x + y >= h + 2, x + y <= -h - 2}) {
      if (!matches_corners(point, row, corners)) {
        return false;
      }
    }
    if (!point.OK()) {
      return false;
    }
  }
  return true;
}
#endif

/*! @verifies PPL-SPEC-001157 Checks exact singleton relations when rounded
 * cache endpoints straddle the unique sum H+1. */
bool
floating_singletons_have_exact_relations() {
#if PPL_COEFFICIENT_BITS == 0 &&                                             \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
  Upward_Rounding rounding;
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = floating_singleton<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = floating_singleton<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = floating_singleton<long double>() && ok;
#endif
  return ok;
#else
  return true;
#endif
}

#if PPL_COEFFICIENT_BITS == 0
/*!
  @verifies PPL-SPEC-001157
*/
template <typename T>
bool
floating_half_sum_rectangles() {
  const Variable x(0), y(1);
  Coefficient h = 1;
  mul_2exp_assign(h, h, std::numeric_limits<T>::max_exponent - 2);
  for (int sign : {-1, 1}) {
    Octagonal_Shape<T> rectangle(2);
    for (const Variable& variable : {x, y}) {
      rectangle.add_constraint(variable >= (sign < 0 ? -h : Coefficient(0)));
      rectangle.add_constraint(variable <= (sign < 0 ? Coefficient(0) : h));
    }
    const mpq_class endpoint = exact(h);
    Points corners;
    for (int a : {0, 1}) {
      for (int b : {0, 1}) {
        corners.push_back({sign * a * endpoint, sign * b * endpoint});
      }
    }
    // Each doubled unary entry is finite. Their intermediate sum 4H
    // overflows, but the exact support 2H and adjacent rational thresholds
    // distinguish inclusion, tangency, disjointness and intersection.
    for (int a : {-1, 1}) {
      for (int b : {-1, 1}) {
        for (int endpoint_sign : {-1, 1}) {
          for (int offset : {-1, 0, 1}) {
            const Coefficient threshold = endpoint_sign * 2 * h + offset;
            const Linear_Expression expression = a * x + b * y - threshold;
            for (const Constraint& row :
                 {expression >= 0, expression > 0, expression == 0}) {
              if (!matches_corners(rectangle, row, corners)) {
                return false;
              }
            }
          }
        }
      }
    }
    if (!rectangle.OK()) {
      return false;
    }
  }
  Octagonal_Shape<T> hidden(2);
  hidden.add_constraint(x - y <= 2 * h);
  hidden.add_constraint(y <= h);
  // Its image x=(-infinity,3H] is exact even when doubled6H overflows.
  if (!unary_image_crosses_zero(hidden) ||
      !exact_unary_upper_boundary(hidden, Coefficient(3 * h))) {
    return false;
  }
  Coefficient cancellation_h = 1;
  mul_2exp_assign(cancellation_h, cancellation_h,
                  std::numeric_limits<T>::digits + 2);
  return one_sided_half_sum_relations<T>(h) &&
         first_arm_graph_relaxations<T>(cancellation_h, 1, 2);
}
#endif

/*! @verifies PPL-SPEC-001157 Checks finite rational half-sum endpoints
 * after native intermediate overflow against independently enumerated
 * corners. */
bool
floating_half_sums_preserve_exact_constraint_relations() {
#if PPL_COEFFICIENT_BITS == 0 &&                                             \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
  Upward_Rounding rounding;
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = floating_half_sum_rectangles<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = floating_half_sum_rectangles<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = floating_half_sum_rectangles<long double>() && ok;
#endif
  return ok;
#else
  return true;
#endif
}

/*!
  @verifies PPL-SPEC-001157
*/
template <typename T>
bool
general_cube_queries() {
  const Variable x(0), y(1), z(2);
  Octagonal_Shape<T> cube(3);
  for (const Variable& variable : {x, y, z}) {
    cube.add_constraint(variable >= 0);
    cube.add_constraint(variable <= 1);
  }
  Points corners;
  for (int a : {0, 1}) {
    for (int b : {0, 1}) {
      for (int c : {0, 1}) {
        corners.push_back({mpq_class(a), mpq_class(b), mpq_class(c)});
      }
    }
  }
  for (int k : {-7, -6, -1, 0, 1, 6, 7}) {
    const Linear_Expression expression = x + 2 * y + 3 * z + k;
    for (const Constraint& row :
         {expression >= 0, expression > 0, expression == 0}) {
      if (!matches_corners(cube, row, corners)) {
        return false;
      }
    }
  }
  return cube.OK();
}

/*! @verifies PPL-SPEC-001157 Checks the unchanged non-octagonal optimization
 * path against independently enumerated vertices of a three-dimensional cube.
 */
bool
general_constraints_use_exact_extrema() {
  return general_cube_queries<signed char>() &&
         general_cube_queries<mpz_class>() &&
         general_cube_queries<mpq_class>();
}

/*! @verifies PPL-SPEC-001157
 * @verifies PPL-SPEC-001160 Checks empty, constant and zero-dimensional
 * meanings and dimension rejection before modifying an operand. */
bool
empty_constant_and_dimension_queries() {
  const Variable x(0), y(1), z(2);
  Octagonal_Shape<mpq_class> empty(2, EMPTY), zero(0), universe(2);
  const auto empty_flags = Poly_Con_Relation::saturates() &&
                           Poly_Con_Relation::is_included() &&
                           Poly_Con_Relation::is_disjoint();
  if (!empty.bounds_from_above(x + y) || !empty.bounds_from_below(x - y) ||
      empty.relation_with(x > 0) != empty_flags ||
      !zero.bounds_from_above(Linear_Expression(0)) ||
      !zero.bounds_from_below(Linear_Expression(1)) ||
      zero.relation_with(Linear_Expression(0) > 0) !=
        (Poly_Con_Relation::saturates() &&
         Poly_Con_Relation::is_disjoint()) ||
      zero.relation_with(Linear_Expression(0) == 0) !=
        (Poly_Con_Relation::saturates() &&
         Poly_Con_Relation::is_included()) ||
      universe.bounds_from_above(x + y) ||
      universe.bounds_from_below(x - y) ||
      universe.relation_with(x > 0) !=
        Poly_Con_Relation::strictly_intersects()) {
    return false;
  }
  bool above = false, below = false, relation = false;
  try {
    (void)universe.bounds_from_above(z);
  } catch (const std::invalid_argument&) {
    above = true;
  }
  try {
    (void)universe.bounds_from_below(z);
  } catch (const std::invalid_argument&) {
    below = true;
  }
  try {
    (void)universe.relation_with(z >= 0);
  } catch (const std::invalid_argument&) {
    relation = true;
  }
  return above && below && relation && universe.is_universe() &&
         universe.OK() && empty.OK() && zero.OK();
}

/*! @verifies PPL-SPEC-001160 Checks the reachability helper's target exit,
 * complete failed-pass flags and second-pass reuse of the same two buffers.
 */
bool
reachability_stops_and_reuses_buffers() {
  using N = Checked_Number<signed char, Extended_Number_Policy>;
  N edges[4][4];
  for (auto& row : edges) {
    for (auto& cell : row) {
      assign_r(cell, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
  }
  assign_r(edges[0][1], 1, ROUND_NOT_NEEDED);
  assign_r(edges[3][2], 1, ROUND_NOT_NEEDED);
  unsigned reads = 0;
  const auto get_bound = [&](dimension_type i, dimension_type j) -> const N& {
    ++reads;
    return edges[i][j];
  };
  std::vector<bool> reached;
  std::vector<dimension_type> pending;
  using Implementation::Shape_Congruence_Queries::finite_reachability;
  if (!finite_reachability(4, get_bound, 0, 1, reached, pending) ||
      reads != 1 || pending.size() != 1 || reached[2] || reached[3]) {
    return false;
  }
  reads = 0;
  if (finite_reachability(4, get_bound, 0, 2, reached, pending)) {
    return false;
  }
  const bool unary_path = reached[1];
  if (!unary_path || !reached[0] || reached[2] || reached[3]) {
    return false;
  }
  const auto flag_capacity = reached.capacity();
  const auto queue_capacity = pending.capacity();
  const auto* const queue_storage = pending.data();
  reads = 0;
  if (!(unary_path &&
        finite_reachability(4, get_bound, 3, 2, reached, pending) &&
        reads == 3 && pending.size() == 1 && !reached[0] && !reached[1] &&
        reached[2] && reached[3] && reached.capacity() == flag_capacity &&
        pending.capacity() == queue_capacity &&
        pending.data() == queue_storage)) {
    return false;
  }
  reads = 0;
  return finite_reachability(4, get_bound, 2, 2, reached, pending) &&
         reads == 0 && pending.empty() && reached[2] && !reached[0] &&
         !reached[1] && !reached[3];
}

/*!
  @verifies PPL-SPEC-001158
*/
template <typename T>
bool
proper_congruences() {
  const Variable x(0), y(1);
  Octagonal_Shape<T> halfline(2);
  halfline.add_constraint(x >= 1);
  if (halfline.relation_with((x + y %= 0) / 2) !=
      Poly_Con_Relation::strictly_intersects()) {
    return false;
  }
  Octagonal_Shape<T> point(2);
  point.add_constraint(2 * x == 1);
  point.add_constraint(2 * y == 3);
  Octagonal_Shape<T> fractional(2);
  fractional.add_constraint(2 * x == 1);
  fractional.add_constraint(y == 1);
  Octagonal_Shape<T> unary(2);
  unary.add_constraint(2 * x >= 1);
  unary.add_constraint(2 * x <= 3);
  // The free second coordinate prevents a complete finite cached endpoint
  // witness. Unary image endpoints are still exactly 1/2 and 3/2; scaling
  // by two gives [1,3], which meets and excludes odd integers modulo two.
  if (unary.relation_with((x %= 1) / 2) !=
        Poly_Con_Relation::strictly_intersects() ||
      unary.relation_with((-x %= 1) / 2) !=
        Poly_Con_Relation::strictly_intersects() ||
      unary.relation_with((2 * x %= 1) / 2) !=
        Poly_Con_Relation::strictly_intersects() ||
      unary.relation_with((-2 * x %= 1) / 2) !=
        Poly_Con_Relation::strictly_intersects() ||
      !unary.OK()) {
    return false;
  }
  // The sole sum 3/2 is not congruent to zero modulo one. Integral
  // cache bounds [1,2] alone cannot establish this disjointness.
  return point.relation_with((x + y %= 0) / 2) ==
           (Poly_Con_Relation::is_included() &&
            Poly_Con_Relation::saturates()) &&
         point.relation_with((x + y %= 1) / 2) ==
           Poly_Con_Relation::is_disjoint() &&
         fractional.relation_with((x + y %= 0) / 1) ==
           Poly_Con_Relation::is_disjoint() &&
         halfline.OK() && point.OK() && fractional.OK();
}

/*! @verifies PPL-SPEC-001158 Checks unchanged proper-congruence
 * classification through the shared exact endpoint machinery. */
bool
proper_congruences_keep_exact_endpoint_flags() {
  return proper_congruences<signed char>() &&
         proper_congruences<mpz_class>() && proper_congruences<mpq_class>();
}

/*! @verifies PPL-SPEC-001157 Checks the borrowed graph workspace with
 * literal constant objectives and an inconsistent two-edge cycle. */
bool
exact_endpoint_helpers_preserve_feasibility_exits() {
  using N = Checked_Number<signed char, Extended_Number_Policy>;
  N edges[2][2];
  for (auto& row : edges) {
    for (auto& cell : row) {
      assign_r(cell, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
  }
  const auto get_bound = [&](dimension_type i, dimension_type j) -> const N& {
    return edges[i][j];
  };
  unsigned classified = 0;
  const auto classify = [&](const mpq_class* lower, const mpq_class* upper) {
    ++classified;
    return Implementation::Shape_Congruence_Queries::
      constraint_endpoint_relation(lower, upper, false, false);
  };
  mpq_class weight, candidate, lower, upper, factor;
  using Implementation::Shape_Congruence_Queries::graph_endpoint_relation;
  if (graph_endpoint_relation<true>(2, get_bound, 0, 0, 0, Coefficient_one(),
                                    Coefficient_zero(), classify, weight,
                                    candidate, lower, upper, factor) !=
        (Poly_Con_Relation::saturates() &&
         Poly_Con_Relation::is_included()) ||
      classified != 1) {
    return false;
  }
  if (graph_endpoint_relation<true>(2, get_bound, 0, 0, 0, Coefficient_one(),
                                    Coefficient(-1), classify, weight,
                                    candidate, lower, upper, factor) !=
        Poly_Con_Relation::is_disjoint() ||
      classified != 2) {
    return false;
  }
  assign_r(edges[0][1], -1, ROUND_NOT_NEEDED);
  assign_r(edges[1][0], 0, ROUND_NOT_NEEDED);
  return graph_endpoint_relation<true>(
           2, get_bound, 1, 0, 1, Coefficient_one(), Coefficient_zero(),
           classify, weight, candidate, lower, upper,
           factor) == (Poly_Con_Relation::saturates() &&
                       Poly_Con_Relation::is_included() &&
                       Poly_Con_Relation::is_disjoint()) &&
         classified == 2;
}

} // namespace

BEGIN_MAIN
DO_TEST(exact_relations_on_half_integral_rectangles);
DO_TEST(half_integral_singletons_preserve_saturation);
DO_TEST(missing_direct_bounds_use_exact_half_sums);
DO_TEST(bounded_cache_overflow_keeps_finite_bounds);
DO_TEST(floating_cache_overflow_keeps_finite_bounds);
DO_TEST(exact_unbounded_caches_keep_bound_decisions);
DO_TEST(floating_singletons_have_exact_relations);
DO_TEST(floating_half_sums_preserve_exact_constraint_relations);
DO_TEST(general_constraints_use_exact_extrema);
DO_TEST(empty_constant_and_dimension_queries);
DO_TEST(reachability_stops_and_reuses_buffers);
DO_TEST(proper_congruences_keep_exact_endpoint_flags);
DO_TEST(exact_endpoint_helpers_preserve_feasibility_exits);
END_MAIN

/* Generator-distance workspace and stored-ordering tests.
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
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
*/
using Q = Checked_Number<mpq_class, Extended_Number_Policy>;

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
*/
template <typename Work>
bool
distance(unsigned metric, Q& result, const Generator& x, const Generator& y,
         Rounding_Dir dir, Work& a, Work& b, Work& c) {
  if (metric == 0) {
    return rectilinear_distance_assign(result, x, y, dir, a, b, c);
  }
  if (metric == 1) {
    return euclidean_distance_assign(result, x, y, dir, a, b, c);
  }
  return l_infinity_distance_assign(result, x, y, dir, a, b, c);
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
*/
bool
bound(const Q& result, unsigned metric, Rounding_Dir dir) {
  const mpq_class value = result.raw_value();
  if (value < 0) {
    return false;
  }
  const mpq_class observed = metric == 1 ? mpq_class(value * value) : value;
  const mpq_class expected = metric == 0 ? 7 : metric == 1 ? 25 : 4;
  return round_down(dir) ? observed <= expected : observed >= expected;
}

/*! @verifies PPL-SPEC-001579
    @verifies PPL-SPEC-001580
    @verifies PPL-SPEC-001581
    @verifies PPL-SPEC-001582 */
bool
output_aliases_each_raw_and_checked_workspace() {
  const Variable a(0), b(1);
  for (Representation storage : {DENSE, SPARSE}) {
    const Generator x = point(3 * a + 4 * b, 2, storage);
    const Generator y = closure_point(-3 * a - 4 * b, 2, storage);
    const Generator saved_x(x), saved_y(y);
    for (Rounding_Dir dir :
         {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
          ROUND_UP | ROUND_STRICT_RELATION}) {
      for (unsigned metric = 0; metric != 3; ++metric) {
        for (unsigned alias = 0; alias != 3; ++alias) {
          Q result;
          result.raw_value() = 17;
          mpq_class first = 19, second = 23;
          mpq_class* raw[] = {&first, &second, &result.raw_value()};
          std::swap(raw[alias], raw[2]);
          if (!distance(metric, result, x, y, dir, *raw[0], *raw[1],
                        *raw[2]) ||
              !bound(result, metric, dir)) {
            return false;
          }
          Q c0, c1, c2;
          Q* checked[] = {&c0, &c1, &c2};
          if (!distance(metric, *checked[alias], x, y, dir, c0, c1, c2) ||
              !bound(*checked[alias], metric, dir)) {
            return false;
          }
        }
      }
    }
    if (!x.is_equal_to(saved_x) || !y.is_equal_to(saved_y) ||
        x.representation() != storage || y.representation() != storage) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001582 */
bool
rejection_preserves_output_and_every_workspace() {
  const Variable a(0), b(1);
  for (Representation storage : {DENSE, SPARSE}) {
    const std::vector<Generator> values = {
      point(a, 2, storage),  closure_point(a, 3, storage), ray(a, storage),
      line(a, storage),      point(a + 0 * b, 1, storage), point(storage),
      closure_point(storage)};
    for (const Generator& x : values) {
      for (const Generator& y : values) {
        const bool admitted = !x.is_line_or_ray() && !y.is_line_or_ray() &&
                              x.space_dimension() == y.space_dimension();
        if (admitted) {
          continue;
        }
        const Generator saved_x(x), saved_y(y);
        for (unsigned metric = 0; metric != 3; ++metric) {
          for (Rounding_Dir dir :
               {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED}) {
            Q result;
            result.raw_value() = 29;
            mpq_class first = 31, second = 37, third = 41;
            if (distance(metric, result, x, y, dir, first, second, third) ||
                result.raw_value() != 29 || first != 31 || second != 37 ||
                third != 41) {
              return false;
            }
            for (unsigned alias = 0; alias != 3; ++alias) {
              Q c0, c1, c2;
              c0.raw_value() = 31;
              c1.raw_value() = 37;
              c2.raw_value() = 41;
              Q* work[] = {&c0, &c1, &c2};
              if (distance(metric, *work[alias], x, y, dir, c0, c1, c2) ||
                  c0.raw_value() != 31 || c1.raw_value() != 37 ||
                  c2.raw_value() != 41) {
                return false;
              }
            }
          }
        }
        if (!x.is_equal_to(saved_x) || !y.is_equal_to(saved_y)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001583
*/
Generator
nnc(const Generator& source) {
  Generator_System system(source.representation());
  system.insert(source);
  Linear_Expression zero(source.representation());
  zero.set_space_dimension(source.space_dimension());
  system.insert(closure_point(zero, 1, source.representation()));
  for (const Generator& value : system) {
    if (value.type() == source.type()) {
      return value;
    }
  }
  throw std::logic_error("Missing promoted generator.");
}

/*!
  @verifies PPL-SPEC-001583
*/
bool
ordered(const Generator& x, const Generator& y, int expected) {
  const Generator saved_x(x), saved_y(y);
  return compare(x, y) == expected && compare(y, x) == -expected &&
         compare(x, x) == 0 && compare(y, y) == 0 && x.is_equal_to(saved_x) &&
         y.is_equal_to(saved_y) &&
         x.representation() == saved_x.representation() &&
         y.representation() == saved_y.representation();
}

/*! @verifies PPL-SPEC-001583 */
bool
stored_ordering_uses_kinds_coefficients_divisors_and_epsilon() {
  const Variable a(0), b(1);
  for (Representation storage : {DENSE, SPARSE}) {
    const Representation other = storage == DENSE ? SPARSE : DENSE;
    const Generator line_a = line(a, storage);
    const Generator ray_a = ray(a, other);
    const Generator p = point(a, 2, storage);
    const Generator q = point(a, 3, other);
    const Generator cp = closure_point(a, 2, other);
    const Generator padded(p, dimension_type(3));
    if (!ordered(line_a, ray(-a, other), -2) ||
        !ordered(ray_a, point(a, 1, storage), -1) || !ordered(p, q, -1) ||
        !ordered(p, padded, 0) ||
        !ordered(point(a, 2, storage), point(2 * a, 3, other), -2) ||
        !ordered(point(a, 2, storage), point(a + b, 2, other), -2) ||
        !ordered(nnc(line_a), nnc(ray_a), -2) ||
        !ordered(nnc(ray_a), cp, -1) || !ordered(nnc(p), nnc(q), -1) ||
        !ordered(cp, nnc(p), -1) ||
        !ordered(nnc(line_a), nnc(line(a, other)), 0) ||
        !ordered(nnc(ray_a), nnc(ray(a, storage)), 0)) {
      return false;
    }
    // A smaller divisor follows the larger one geometrically, while stored
    // comparison orders the divisor itself: 1/2 > 1/3, but row p < row q.
    if (mpq_class(1, 2) <= mpq_class(1, 3)) {
      return false;
    }
    const std::vector<Generator> catalog = {nnc(line_a),
                                            nnc(line(b, other)),
                                            nnc(ray(-a, storage)),
                                            nnc(ray_a),
                                            closure_point(a, 3, storage),
                                            cp,
                                            nnc(q),
                                            nnc(p),
                                            nnc(point(a + b, 2, other))};
    for (const Generator& x : catalog) {
      for (const Generator& y : catalog) {
        for (const Generator& z : catalog) {
          if (compare(x, y) < 0 && compare(y, z) < 0 && compare(x, z) >= 0) {
            return false;
          }
        }
      }
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(output_aliases_each_raw_and_checked_workspace);
DO_TEST(rejection_preserves_output_and_every_workspace);
DO_TEST(stored_ordering_uses_kinds_coefficients_divisors_and_epsilon);
END_MAIN

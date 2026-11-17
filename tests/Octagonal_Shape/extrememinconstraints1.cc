/* Test octagonal reduction at finite arithmetic boundaries.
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
#include <limits>
#include <vector>

namespace {

// Powers of two keep every input bound exact. Floating coefficients reach
// the signed word boundary used by fast reduction certificates; bounded
// integer coefficients and bounded global coefficients use smaller scales
// so the literal bounds and the exact reconstruction oracle fit.
/*!
  @verifies PPL-SPEC-001154
*/
template <typename Shape>
Coefficient
extreme_scale() {
  using N = typename Shape::coefficient_type;
  unsigned power = 130;
  if constexpr (std::numeric_limits<N>::is_bounded) {
    if constexpr (std::numeric_limits<N>::is_integer) {
      power = static_cast<unsigned>(std::numeric_limits<N>::digits - 5);
    } else {
      power = 63;
#if defined(__SIZEOF_INT128__)
      if constexpr (std::numeric_limits<N>::digits > 53 &&
                    std::numeric_limits<__int128_t>::is_specialized &&
                    std::numeric_limits<__uint128_t>::is_specialized) {
        power = 127;
      }
#endif // defined(__SIZEOF_INT128__)
    }
  }
  Coefficient scale = 1;
  mul_2exp_assign(scale, scale,
                  std::numeric_limits<Coefficient>::is_bounded
                    ? 1U : power);
  return scale;
}

/*!
  @verifies PPL-SPEC-001154
*/
template <typename Shape>
bool
check_extreme_reconstruction(Shape& shape, const C_Polyhedron& literal) {
  const dimension_type dim = shape.space_dimension();
  const Shape saved(shape);
  // Do not query the shape before reduction: that could bypass the intended
  // initially lazy state. The oracle is built only from literal constraints.
  const Constraint_System reduced = shape.minimized_constraints();
  C_Polyhedron exported(dim);
  exported.add_constraints(reduced);
  bool ok = !literal.is_empty() && literal.affine_dimension() == dim &&
            exported == literal &&
            C_Polyhedron(shape.constraints()) == literal &&
            C_Polyhedron(saved.constraints()) == literal && shape.OK();
  Shape rebuilt(dim);
  rebuilt.add_constraints(reduced);
  const Constraint_System repeated = rebuilt.minimized_constraints();
  C_Polyhedron reconstructed(dim);
  reconstructed.add_constraints(repeated);
  ok = reconstructed == literal && rebuilt.OK() && ok;
  // The contract permits different irredundant bases. Every returned row
  // must matter, without prescribing its order, scaling or cardinality.
  for (auto omitted = reduced.begin(); omitted != reduced.end(); ++omitted) {
    C_Polyhedron without(dim);
    for (auto i = reduced.begin(); i != reduced.end(); ++i) {
      if (i != omitted) {
        without.add_constraint(*i);
      }
    }
    ok = without.contains(literal) && without != literal && ok;
  }
  if (!ok) {
    print_constraints(reduced, "*** extreme reduced system ***");
    print_constraints(literal, "*** independent literal geometry ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001154
*/
template <typename Shape>
bool
extreme_reduction_case(unsigned family) {
  using N = typename Shape::coefficient_type;
  const Variable A(0), B(1), C(2), D(3);
  const Coefficient h = extreme_scale<Shape>();
  const Coefficient half = h / 2;
  const dimension_type dim = family == 5 ? 4 : 3;
  Constraint_System input;
  switch (family) {
  case 1:
    input.insert(A - B <= -h);
    break;
  case 2:
    input.insert(A + C <= -h);
    break;
  case 3:
    input.insert(B - C <= h);
    break;
  case 4:
    input.insert(A - B >= -3 * h);
    input.insert(A - B <= -h);
    break;
  case 5: {
    const Coefficient q = std::numeric_limits<N>::is_integer ? 1
      : (std::numeric_limits<Coefficient>::is_bounded ? 2 : 8);
    input.insert(A - B <= -h);
    input.insert(q * (C - D) <= -1);
    break;
  }
  case 6:
    input.insert(A - B <= -half);
    input.insert(B - C <= -half);
    input.insert(A - C <= -h);
    break;
  case 7:
    input.insert(A - B >= -h);
    input.insert(A - B <= h);
    input.insert(A + C >= -h);
    input.insert(A + C <= h);
    break;
  case 8:
    input.insert(A - B <= -h);
    input.insert(B - C <= half);
    break;
  default:
    return false;
  }
  C_Polyhedron literal(dim);
  literal.add_constraints(input);
  std::vector<Constraint> rows;
  for (const Constraint& row : input) {
    rows.push_back(row);
  }
  bool ok = true;
  for (bool reverse : {false, true}) {
    Shape shape(dim);
    for (std::size_t i = 0; i != rows.size(); ++i) {
      shape.add_constraint(rows[reverse ? rows.size() - 1 - i : i]);
    }
    ok = check_extreme_reconstruction(shape, literal) && ok;
    if (family == 8) {
      // Together, A-C <= -h/2 and C-A <= 2h form a proper band.
      // Its width is 3h/2, so this remains full-dimensional and nonempty.
      C_Polyhedron clipped(literal);
      clipped.add_constraint(C - A <= 2 * h);
      shape.add_constraint(C - A <= 2 * h);
      ok = check_extreme_reconstruction(shape, clipped) && ok;
    }
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
extreme_negative_difference() {
  return extreme_reduction_case<TOctagonal_Shape>(1);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
extreme_negative_sum() {
  return extreme_reduction_case<TOctagonal_Shape>(2);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
extreme_positive_difference() {
  return extreme_reduction_case<TOctagonal_Shape>(3);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
extreme_translated_band() {
  return extreme_reduction_case<TOctagonal_Shape>(4);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
extreme_disconnected_dyadic_scales() {
  return extreme_reduction_case<TOctagonal_Shape>(5);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
extreme_negative_chain() {
  return extreme_reduction_case<TOctagonal_Shape>(6);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
extreme_crossing_bands() {
  return extreme_reduction_case<TOctagonal_Shape>(7);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
extreme_reduced_then_clipped() {
  return extreme_reduction_case<TOctagonal_Shape>(8);
}

} // namespace

BEGIN_MAIN
DO_TEST(extreme_negative_difference);
DO_TEST(extreme_negative_sum);
DO_TEST(extreme_positive_difference);
DO_TEST(extreme_translated_band);
DO_TEST(extreme_disconnected_dyadic_scales);
DO_TEST(extreme_negative_chain);
DO_TEST(extreme_crossing_bands);
DO_TEST(extreme_reduced_then_clipped);
END_MAIN

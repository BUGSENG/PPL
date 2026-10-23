/* Test Box::Box(const BD_Shape&, Complexity_Class).
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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

/*! @verifies PPL-SPEC-001047 */
bool
derive_upper_bounds_from_difference_closure() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bd(2);
  bd.add_constraint(x <= 1);
  bd.add_constraint(x - y <= 2);
  bd.add_constraint(y - x <= 7);

  print_constraints(bd, "*** bd ***");

  TBox box(bd, SIMPLEX_COMPLEXITY);

  Rational_Box known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y <= 8);

  bool ok = check_result(box, known_result);

  print_constraints(known_result, "*** known_result ***");
  print_constraints(box, "*** box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001047 */
bool
derive_both_coordinate_endpoints_from_difference_bounds() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bd(2);
  bd.add_constraint(x - y <= 2);
  bd.add_constraint(-x <= 3);
  bd.add_constraint(x <= 0);
  bd.add_constraint(y - x <= 2);

  print_constraints(bd, "*** bd ***");

  TBox box(bd, SIMPLEX_COMPLEXITY);

  Rational_Box known_result(2);
  known_result.add_constraint(x >= -3);
  known_result.add_constraint(x <= 0);
  known_result.add_constraint(y >= -5);
  known_result.add_constraint(y <= 2);

  bool ok = check_result(box, known_result);

  print_constraints(known_result, "*** known_result ***");
  print_constraints(box, "*** box ***");

  return ok;
}


template <typename Shape>
/*! @verifies PPL-SPEC-001047
    @verifies PPL-SPEC-001048 */
bool
shape_box_degenerate_histories() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      for (Complexity_Class complexity :
           {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
        const Shape source(dim, kind);
        const TBox box(source, complexity);
        if (!box.OK() || !source.OK()
            || C_Polyhedron(box) != C_Polyhedron(dim, kind))
          return false;
      }
    }
  }
  Shape pending(3);
  pending.add_constraint(Variable(0) >= 0);
  pending.add_constraint(Variable(0) <= -1);
  const TBox empty(pending);
  return empty.OK() && C_Polyhedron(empty) == C_Polyhedron(3, EMPTY)
    && pending.OK() && pending.is_empty();
}

/*! @verifies PPL-SPEC-001047
    @verifies PPL-SPEC-001048 */
bool
shape_box_construction_preserves_empty_and_zero_dimensional_histories() {
  return shape_box_degenerate_histories<BD_Shape<mpq_class>>()
    && shape_box_degenerate_histories<Octagonal_Shape<mpq_class>>();
}

/*! @verifies PPL-SPEC-001047
    @verifies PPL-SPEC-001048 */
bool
closed_shape_conversion_uses_transitive_coordinate_bounds() {
  const Variable A(0), B(1), C(2);
  for (Complexity_Class complexity :
       {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    BD_Shape<mpq_class> bd(3);
    bd.add_constraint(B >= -2); bd.add_constraint(B <= 3);
    bd.add_constraint(A-B == 1);
    bd.add_constraint(C-A <= 4); bd.add_constraint(C >= -5);
    const TBox from_bd(bd, complexity);
    C_Polyhedron bd_hull(3);
    bd_hull.add_constraint(A >= -1); bd_hull.add_constraint(A <= 4);
    bd_hull.add_constraint(B >= -2); bd_hull.add_constraint(B <= 3);
    bd_hull.add_constraint(C >= -5); bd_hull.add_constraint(C <= 8);
    Octagonal_Shape<mpq_class> oct(3);
    oct.add_constraint(B >= -2); oct.add_constraint(B <= 3);
    oct.add_constraint(A+B == 1);
    oct.add_constraint(C-A <= 4); oct.add_constraint(C >= -5);
    const TBox from_oct(oct, complexity);
    C_Polyhedron oct_hull(3);
    oct_hull.add_constraint(A >= -2); oct_hull.add_constraint(A <= 3);
    oct_hull.add_constraint(B >= -2); oct_hull.add_constraint(B <= 3);
    oct_hull.add_constraint(C >= -5); oct_hull.add_constraint(C <= 7);
    if (!from_bd.OK() || !from_oct.OK()
        || C_Polyhedron(from_bd) != bd_hull
        || C_Polyhedron(from_oct) != oct_hull)
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001047
    @verifies PPL-SPEC-001048 */
bool
shape_conversion_retains_exact_dyadic_endpoints_and_free_axes() {
  const Variable A(0), B(1), C(2);
  BD_Shape<mpq_class> bd(3);
  bd.add_constraint(2*A >= 1); bd.add_constraint(2*A <= 5);
  bd.add_constraint(B-A == 2);
  const TBox from_bd(bd);
  C_Polyhedron bd_hull(3);
  bd_hull.add_constraint(2*A >= 1); bd_hull.add_constraint(2*A <= 5);
  bd_hull.add_constraint(2*B >= 5); bd_hull.add_constraint(2*B <= 9);
  Octagonal_Shape<mpq_class> oct(3);
  oct.add_constraint(2*A >= 1); oct.add_constraint(2*A <= 5);
  oct.add_constraint(A+B == 1);
  const TBox from_oct(oct);
  C_Polyhedron oct_hull(3);
  oct_hull.add_constraint(2*A >= 1); oct_hull.add_constraint(2*A <= 5);
  oct_hull.add_constraint(2*B >= -3); oct_hull.add_constraint(2*B <= 1);
  return from_bd.OK() && from_oct.OK()
    && C_Polyhedron(from_bd) == bd_hull
    && C_Polyhedron(from_oct) == oct_hull
    && !from_bd.constrains(C) && !from_oct.constrains(C);
}

/*! @verifies PPL-SPEC-001047 */
bool
shape_conversion_forgets_correlations_without_changing_its_source() {
  const Variable A(0), B(1), C(2);
  Constraint_System bd_rows;
  bd_rows.insert(A-B == 1); bd_rows.insert(C == -3);
  const BD_Shape<mpq_class> bd(bd_rows);
  TBox box(bd);
  C_Polyhedron hull(3);
  hull.add_constraint(C == -3);
  if (C_Polyhedron(box) != hull)
    return false;
  box.add_constraint(A == 0);
  box.add_constraint(B == 0);
  return box.OK() && bd.OK() && C_Polyhedron(bd) == C_Polyhedron(bd_rows);
}

} // namespace

BEGIN_MAIN
  DO_TEST(derive_upper_bounds_from_difference_closure);
  DO_TEST(derive_both_coordinate_endpoints_from_difference_bounds);
  DO_TEST(shape_box_construction_preserves_empty_and_zero_dimensional_histories);
  DO_TEST(closed_shape_conversion_uses_transitive_coordinate_bounds);
  DO_TEST(shape_conversion_retains_exact_dyadic_endpoints_and_free_axes);
  DO_TEST(shape_conversion_forgets_correlations_without_changing_its_source);
END_MAIN

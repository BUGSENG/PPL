/* Test Octagonal_Shape::Octagonal_Shape(const Box<Interval>&).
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

#include "bdshapeconversionoracle.hh"

namespace Parma_Polyhedra_Library {
struct Octagonal_Shape_Status_Test_Access {
  /*!
    @verifies PPL-SPEC-001164
  */
  struct Axis {
    bool lower_infinite;
    bool upper_infinite;
    mpq_class lower;
    mpq_class upper;
  };
  /*!
    @verifies PPL-SPEC-001164
  */
  template <typename T>
  static bool matches_box_supports(const Octagonal_Shape<T>& value,
                                   const std::vector<Axis>& axes) {
    const dimension_type n = axes.size();
    if (value.space_dimension() != n || value.marked_empty()) return false;
    for (dimension_type i = 0; i != 2*n; ++i)
      for (dimension_type j = 0; j != i + 2 - i % 2; ++j) {
        if (i == j) continue;
        // Entry (i,j) denotes sj*x[j/2] - si*x[i/2] <= bound.
        // Conjugate indices give the doubled unary normal automatically.
        std::vector<int> normal(n, 0);
        normal[j/2] += j % 2 ? -1 : 1;
        normal[i/2] -= i % 2 ? -1 : 1;
        mpq_class support = 0;
        bool unbounded = false;
        for (dimension_type k = 0; k != n; ++k) {
          const int a = normal[k];
          if (a == 0) continue;
          const Axis& axis = axes[k];
          unbounded |= a > 0 ? axis.upper_infinite : axis.lower_infinite;
          support += a * (a > 0 ? axis.upper : axis.lower);
        }
        const auto& bound = value.matrix[i][j];
        if (unbounded) {
          if (!is_plus_infinity(bound)) return false;
          continue;
        }
        const mpq_class expected = BD_Shape_Conversion_Oracle::upper_bound<T>(support);
        mpq_class actual;
        if (is_plus_infinity(bound)
            || assign_r(actual, bound, ROUND_NOT_NEEDED) != V_EQ
            || actual != expected) {
          nout << "support entry " << i << ',' << j << ": expected "
               << expected << ", got " << actual << '\n';
          return false;
        }
      }
    return value.OK();
  }
};
} // namespace Parma_Polyhedra_Library


namespace {

// Universe box.
/*! @verifies PPL-SPEC-001164 */
bool
box_universe_converts_to_octagonal_universe() {
  Rational_Box box(2);

  TOctagonal_Shape oct(box);

  TOctagonal_Shape known_oct(2);

  bool ok = (oct == known_oct);

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}

// A 2D box which is a line parallel to the x axis.
/*! @verifies PPL-SPEC-001164 */
bool
positive_fractional_fixed_coordinate_survives_box_conversion() {
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(3*B == 2);

  TOctagonal_Shape oct(box);

  TOctagonal_Shape known_oct(2);
  known_oct.add_constraint(3*B == 2);

  bool ok = (oct == known_oct);

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}

// A 2D box that is a point, with divisors.
/*! @verifies PPL-SPEC-001164 */
bool
negative_fixed_coordinates_survive_box_conversion() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(3*A == -2);
  box.add_constraint(B == -10);

  TOctagonal_Shape oct(box);

  TOctagonal_Shape known_oct(2);
  known_oct.add_constraint(3*A == -2);
  known_oct.add_constraint(B == -10);

  bool ok = (oct == known_oct);

  print_constraints(oct, "*** oct(box) ***");
  print_constraints(known_oct, "*** oct(box) ***");

  return ok;
}

// A 3D box which is a 2D plane.
/*! @verifies PPL-SPEC-001164 */
bool
fixed_last_coordinate_preserves_free_prefix_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Rational_Box box(3);
  box.add_constraint(5*C == 15);

  TOctagonal_Shape oct(box);

  TOctagonal_Shape known_oct(3);
  known_oct.add_constraint(5*C == 15);

  bool ok = (oct == known_oct);

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}

// Zero-dimensional box.
/*! @verifies PPL-SPEC-001164 */
bool
zero_dimensional_box_universe_converts_to_universe() {
  Rational_Box box(0);

  TOctagonal_Shape oct(box);

  TOctagonal_Shape known_oct;

  bool ok = (oct == known_oct);

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}

// Empty box in 2D.
/*! @verifies PPL-SPEC-001164 */
bool
explicit_empty_box_converts_to_empty_octagon() {
  Rational_Box box(2);
  box.set_empty();

  TOctagonal_Shape oct(box);

  TOctagonal_Shape known_oct(2, EMPTY);

  bool ok = (oct == known_oct);

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}

// A 4D box containing a single 3D space.
/*! @verifies PPL-SPEC-001164 */
bool
four_dimensional_box_preserves_a_fixed_last_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Rational_Box box(4);
  box.add_constraint(D == 4);

  TOctagonal_Shape oct(box);

  TOctagonal_Shape known_oct(4);
  known_oct.add_constraint(D == 4);

  bool ok = (oct == known_oct);

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}

// Unit square.
/*! @verifies PPL-SPEC-001164 */
bool
unit_square_box_converts_to_the_same_octagon() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 1);
  box.add_constraint(B >= 0);
  box.add_constraint(B <= 1);

  TOctagonal_Shape oct(box);

  TOctagonal_Shape known_oct(2);
  known_oct.add_constraint(A >= 0);
  known_oct.add_constraint(A <= 1);
  known_oct.add_constraint(B >= 0);
  known_oct.add_constraint(B <= 1);

  bool ok = (oct == known_oct);

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}

// Simple box with divisor and an interval bounded only from below.
/*! @verifies PPL-SPEC-001164 */
bool
halfline_and_fractional_fixed_coordinate_survive_box_conversion() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(2*B == 1);

  TOctagonal_Shape oct(box);

  TOctagonal_Shape known_oct(2);
  known_oct.add_constraint(A >= 0);
  known_oct.add_constraint(2*B == 1);

  bool ok = (oct == known_oct);

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}

// Box with a dimension bounded only from above.
/*! @verifies PPL-SPEC-001164 */
bool
fractional_upper_bound_and_fixed_coordinate_survive_box_conversion() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(7*A <= 3);
  box.add_constraint(2*B == 1);

  TOctagonal_Shape oct(box);

  bool ok;
  if constexpr (std::is_same<TOctagonal_Shape::coefficient_type_base,
                             mpq_class>::value) {
    TOctagonal_Shape known_oct(2);
    known_oct.add_constraint(7*A <= 3);
    known_oct.add_constraint(2*B == 1);
    ok = (oct == known_oct);
  }
  else {
    // Form exact source supports before rounding each complete normal once.
    // Refining separate rounded unary constraints is a weaker reference.
    const std::vector<Octagonal_Shape_Status_Test_Access::Axis> axes = {
      {true, false, 0, mpq_class(3, 7)},
      {false, false, mpq_class(1, 2), mpq_class(1, 2)}};
    ok = Octagonal_Shape_Status_Test_Access::matches_box_supports(oct, axes);
  }

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}

// A box having a dimension with an open bound, where
// the open bound makes the box empty.
/*! @verifies PPL-SPEC-001164 */
bool
inconsistent_fractional_box_converts_to_empty_octagon() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(7*A == 3);
  box.add_constraint(2*B >= 1);
  box.add_constraint(2*B <= 0);

  TOctagonal_Shape oct(box);

  TOctagonal_Shape known_oct(2);
  known_oct.add_constraint(7*A == 3);
  known_oct.add_constraint(2*B >= 1);
  known_oct.add_constraint(2*B <= 0);

  bool ok = (oct == known_oct);

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}

// Zero-dimensional empty box.
/*! @verifies PPL-SPEC-001164 */
bool
zero_dimensional_empty_box_converts_to_empty_octagon() {
  Rational_Box box(0);
  box.set_empty();

  TOctagonal_Shape oct(box);

  TOctagonal_Shape known_oct(0, EMPTY);

  bool ok = (oct == known_oct);

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}

// A box from a higher dimension.
/*! @verifies PPL-SPEC-001164 */
bool
mixed_signed_fractional_singletons_survive_box_conversion() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);

  Rational_Box box(6);
  box.add_constraint(3*A == -2);
  box.add_constraint(4*B == -11);
  box.add_constraint(3*D == 18);
  box.add_constraint(7*E == 15);
  box.add_constraint(7*F == -15);

  TOctagonal_Shape oct(box);

  bool ok;
  if constexpr (std::is_same<TOctagonal_Shape::coefficient_type_base,
                             mpq_class>::value) {
    TOctagonal_Shape known_oct(6);
    known_oct.add_constraint(3*A == -2);
    known_oct.add_constraint(4*B == -11);
    known_oct.add_constraint(3*D == 18);
    known_oct.add_constraint(7*E == 15);
    known_oct.add_constraint(7*F == -15);
    ok = (oct == known_oct);
  }
  else {
    // Form exact source supports before rounding each complete normal once.
    // Refining separate rounded unary constraints is a weaker reference.
    const std::vector<Octagonal_Shape_Status_Test_Access::Axis> axes = {
      {false, false, mpq_class(-2, 3), mpq_class(-2, 3)},
      {false, false, mpq_class(-11, 4), mpq_class(-11, 4)},
      {true, true, 0, 0}, {false, false, 6, 6},
      {false, false, mpq_class(15, 7), mpq_class(15, 7)},
      {false, false, mpq_class(-15, 7), mpq_class(-15, 7)}};
    ok = Octagonal_Shape_Status_Test_Access::matches_box_supports(oct, axes);
  }

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}

// A box having a dimension with an open bound, where
// the open bound does not make the box empty.
/*! @verifies PPL-SPEC-001164 */
bool
stronger_integral_lower_bound_survives_fractional_box_conversion() {
  Variable A(0);
  Variable B(1);

  Rational_Box box(2);
  box.add_constraint(7*A == 3);
  box.add_constraint(2*B >= 1);
  box.add_constraint(B >= 1);

  TOctagonal_Shape oct(box);

  TOctagonal_Shape known_oct(2);
  known_oct.add_constraint(7*A == 3);
  known_oct.add_constraint(2*B >= 1);
  known_oct.add_constraint(B >= 1);

  bool ok = (oct == known_oct);

  print_constraints(oct, "*** oct(box) ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-001164
*/
template <typename Interval_Type>
bool open_box_product_closure_model() {
  const Variable A(0), B(1), C(2);
  for (unsigned flags = 0; flags != 16; ++flags) {
    Box<Interval_Type> source(4);
    source.add_constraint((flags & 1) != 0 ? A > -2 : A >= -2);
    source.add_constraint((flags & 2) != 0 ? A < 3 : A <= 3);
    source.add_constraint((flags & 4) != 0 ? B > -1 : B >= -1);
    source.add_constraint((flags & 8) != 0 ? B < 2 : B <= 2);
    source.add_constraint(C == 1);
    const Box<Interval_Type> saved(source);
    TOctagonal_Shape expected(4);
    expected.add_constraint(A >= -2); expected.add_constraint(A <= 3);
    expected.add_constraint(B >= -1); expected.add_constraint(B <= 2);
    expected.add_constraint(C == 1);
    for (Complexity_Class policy : {POLYNOMIAL_COMPLEXITY,
                                   SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
      const TOctagonal_Shape actual(source, policy);
      if (!actual.OK() || actual != expected) return false;
      // The closure contains every corner, including those excluded by
      // the source's strict bounds. D remains a completely free real axis.
      for (int a : {-2, 3})
        for (int b : {-1, 2}) {
          const Linear_Expression corner(a*A + b*B + C);
          if (!actual.relation_with(point(corner)).implies(
                 Poly_Gen_Relation::subsumes())) return false;
        }
    }
    if (source != saved) return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001164 */
bool strict_box_products_have_literal_closed_corners() {
  return open_box_product_closure_model<Rational_Interval>()
    && open_box_product_closure_model<rt_r_oc>();
}

/*!
  @verifies PPL-SPEC-001164
*/
template <typename Interval_Type>
bool signed_box_rays_model() {
  const Variable A(0), B(1), C(2);
  for (bool open_a : {false, true})
    for (bool open_b : {false, true}) {
      Box<Interval_Type> source(4);
      source.add_constraint(open_a ? A > -3 : A >= -3);
      source.add_constraint(open_b ? B < 2 : B <= 2);
      source.add_constraint(C == -1);
      TOctagonal_Shape expected(4);
      expected.add_constraint(A >= -3); expected.add_constraint(B <= 2);
      expected.add_constraint(C == -1);
      for (Complexity_Class policy : {POLYNOMIAL_COMPLEXITY,
                                     SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
        const TOctagonal_Shape actual(source, policy);
        if (!actual.OK() || actual != expected
            || !actual.relation_with(point(-3*A + 2*B - C)).implies(
                 Poly_Gen_Relation::subsumes())
            || !actual.relation_with(point(7*A - 5*B - C)).implies(
                 Poly_Gen_Relation::subsumes())) return false;
      }
    }
  return true;
}
/*! @verifies PPL-SPEC-001164 */
bool mixed_box_rays_and_free_axes_keep_signed_integer_bounds() {
  return signed_box_rays_model<Rational_Interval>()
    && signed_box_rays_model<rt_r_oc>();
}

/*!
  @verifies PPL-SPEC-001164
*/
template <typename Interval_Type>
bool latent_box_empty_conversion_model() {
  const Variable A(0), B(1);
  for (bool strict : {false, true}) {
    Box<Interval_Type> source(4);
    source.add_constraint(B == -2);
    source.add_constraint(strict ? A > 1 : A >= 2);
    source.add_constraint(A <= 1);
    // Do not query emptiness before conversion. Closing each endpoint in
    // isolation would incorrectly turn the strict case into A=1; the
    // product is empty already and its closure remains empty.
    for (Complexity_Class policy : {POLYNOMIAL_COMPLEXITY,
                                   SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
      const TOctagonal_Shape actual(source, policy), expected(4, EMPTY);
      if (!actual.OK() || actual != expected) return false;
    }
    if (!source.is_empty()) return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001164 */
bool empty_open_touching_box_is_not_replaced_by_its_endpoint() {
  return latent_box_empty_conversion_model<Rational_Interval>()
    && latent_box_empty_conversion_model<rt_r_oc>();
}

/*!
  @verifies PPL-SPEC-001164
*/
template <typename Interval_Type>
bool owned_box_conversion_model() {
  const Variable A(0), B(1), C(2);
  TOctagonal_Shape owned(4, EMPTY), expected(4);
  expected.add_constraint(A >= -2); expected.add_constraint(A <= 3);
  expected.add_constraint(B >= 1); expected.add_constraint(B <= 4);
  expected.add_constraint(C == 7);
  {
    Box<Interval_Type> source(4);
    source.add_constraint(A > -2); source.add_constraint(A < 3);
    source.add_constraint(B >= 1); source.add_constraint(B < 4);
    source.add_constraint(C == 7);
    const TOctagonal_Shape first(source, SIMPLEX_COMPLEXITY);
    owned = first;
    source.affine_image(A, A + 1);
    source.remove_higher_space_dimensions(3);
    TOctagonal_Shape changed(3);
    changed.add_constraint(A >= -1); changed.add_constraint(A <= 4);
    changed.add_constraint(B >= 1); changed.add_constraint(B <= 4);
    changed.add_constraint(C == 7);
    const TOctagonal_Shape converted_again(source, POLYNOMIAL_COMPLEXITY);
    if (converted_again != changed || first != expected) return false;
  }
  const TOctagonal_Shape copied(owned);
  owned.add_constraint(A <= 0);
  TOctagonal_Shape cut(expected); cut.add_constraint(A <= 0);
  return owned.OK() && copied.OK() && owned == cut && copied == expected;
}
/*! @verifies PPL-SPEC-001164 */
bool box_conversion_results_own_bounds_after_donor_edits_and_destruction() {
  return owned_box_conversion_model<Rational_Interval>()
    && owned_box_conversion_model<rt_r_oc>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(box_universe_converts_to_octagonal_universe);
  DO_TEST(positive_fractional_fixed_coordinate_survives_box_conversion);
  DO_TEST(negative_fixed_coordinates_survive_box_conversion);
  DO_TEST(fixed_last_coordinate_preserves_free_prefix_coordinates);
  DO_TEST(zero_dimensional_box_universe_converts_to_universe);
  DO_TEST(explicit_empty_box_converts_to_empty_octagon);
  DO_TEST(four_dimensional_box_preserves_a_fixed_last_coordinate);
  DO_TEST(unit_square_box_converts_to_the_same_octagon);
  DO_TEST(halfline_and_fractional_fixed_coordinate_survive_box_conversion);
  DO_TEST(fractional_upper_bound_and_fixed_coordinate_survive_box_conversion);
  DO_TEST(inconsistent_fractional_box_converts_to_empty_octagon);
  DO_TEST(zero_dimensional_empty_box_converts_to_empty_octagon);
  DO_TEST(mixed_signed_fractional_singletons_survive_box_conversion);
  DO_TEST(stronger_integral_lower_bound_survives_fractional_box_conversion);
  DO_TEST(strict_box_products_have_literal_closed_corners);
  DO_TEST(mixed_box_rays_and_free_axes_keep_signed_integer_bounds);
  DO_TEST(empty_open_touching_box_is_not_replaced_by_its_endpoint);
  DO_TEST(box_conversion_results_own_bounds_after_donor_edits_and_destruction);
END_MAIN

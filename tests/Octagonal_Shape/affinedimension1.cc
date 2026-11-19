/* Test Octagonal_Shape::affine_dimension().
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
#include <array>
#include <limits>
#include <type_traits>

namespace {

/*!
    @verifies PPL-SPEC-001153
*/
bool
one_equality_in_three_coordinates_has_affine_dimension_two() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(3);

  oct.add_constraint(x <= 2);
  oct.add_constraint(x - y == 3);
  oct.add_constraint(y <= 2);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
two_independent_equalities_in_five_coordinates_have_rank_two() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);

  oct.add_constraint(A <= 5);
  oct.add_constraint(A - B == 3);
  oct.add_constraint(C <= 2);
  oct.add_constraint(E - D == 2);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 3);

  return ok;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
fixed_coordinate_adds_rank_to_two_independent_equalities() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);

  oct.add_constraint(A == 5);
  oct.add_constraint(A - B == 3);
  oct.add_constraint(C <= 2);
  oct.add_constraint(E - D == 2);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
implicit_singleton_has_affine_dimension_zero() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 3);
  oct.add_constraint(B - A <= -5);
  oct.add_constraint(-B <= 2);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 0);

  return ok;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
empty_octagon_has_affine_dimension_zero() {
  TOctagonal_Shape oct(2, EMPTY);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 0);

  return ok;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
universe_has_full_affine_dimension() {
  TOctagonal_Shape oct(2);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
equality_between_nonadjacent_coordinates_reduces_affine_dimension() {
  Variable A(0);
  Variable B(1);
  Variable D(3);

  TOctagonal_Shape oct(4);
  oct.add_constraint(A <= 1);
  oct.add_constraint(A - D == 8);
  oct.add_constraint(B <= 7);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 3);

  return ok;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
two_fixed_coordinates_and_one_difference_equality_reduce_dimension() {
  Variable A(0);
  Variable B(1);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);
  oct.add_constraint(A == 1);
  oct.add_constraint(E == 1);
  oct.add_constraint(A - D == 8);
  oct.add_constraint(B <= 7);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
explicit_singleton_has_affine_dimension_zero() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A == 0);
  oct.add_constraint(B == 2);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

  bool ok = (affine_dim == 0);

  return ok;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
inconsistent_bounds_have_affine_dimension_zero() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(7);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B == 2);
  oct.add_constraint(B - A <= -6);

  print_constraints(oct, "*** oct ***");

  dimension_type affine_dim = oct.affine_dimension();

  nout << endl
       << "The affine dimension of a system of `oct' is:"
       << endl
       << affine_dim
       << endl;

   bool ok = (affine_dim == 0);

  return ok;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
zero_dimensional_universe_has_affine_dimension_zero() {
  TOctagonal_Shape oct(0, UNIVERSE);

  const dimension_type affine_dim = oct.affine_dimension();

  print_constraints(oct, "*** oct ***");

  return affine_dim == 0;
}

// Literal generators and a separately proved equality rank are the oracle.
/*!
  @verifies PPL-SPEC-001153
*/
bool
check_signed_affine_dimension(const TOctagonal_Shape& source,
                               const C_Polyhedron& literal,
                               dimension_type expected_dimension) {
  const TOctagonal_Shape saved(source);
  TOctagonal_Shape first(source);
  const dimension_type first_dimension = first.affine_dimension();
  const bool first_ok = first_dimension == expected_dimension;
  const C_Polyhedron actual(first);
  TOctagonal_Shape copied(first);
  const dimension_type repeated_dimension = copied.affine_dimension();
  return first_ok && repeated_dimension == expected_dimension
    && first.OK() && copied.OK() && saved.OK() && literal.OK()
    && first.space_dimension() == literal.space_dimension()
    && actual == literal && C_Polyhedron(copied) == literal
    && C_Polyhedron(source) == literal && source == saved;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
signed_chain_and_free_tail() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B == 1);
  source.add_constraint(A + C == 4);
  source.add_constraint(2*D == 1);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(2*A + 6*C + D, 2));
  literal.add_generator(line(A + B - C));
  literal.add_generator(line(E));
  return check_signed_affine_dimension(source, literal, 2);
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
two_free_signed_classes() {
  const Variable A(0), B(1), C(2), D(3), E(4), F(5);
  TOctagonal_Shape source(6);
  source.add_constraint(A - B == 2);
  source.add_constraint(C + D == -1);
  source.add_constraint(2*E == 3);
  C_Polyhedron literal(6, EMPTY);
  literal.add_generator(point(4*A - 2*C + 3*E, 2));
  literal.add_generator(line(A + B));
  literal.add_generator(line(C - D));
  literal.add_generator(line(F));
  return check_signed_affine_dimension(source, literal, 3);
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
signed_class_with_two_fixed_coordinates() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B == 1);
  source.add_constraint(A + C == 4);
  source.add_constraint(2*D == 1);
  source.add_constraint(2*E == -3);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(2*A + 6*C + D - 3*E, 2));
  literal.add_generator(line(A + B - C));
  return check_signed_affine_dimension(source, literal, 1);
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
anchored_reflected_class() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B == 1);
  source.add_constraint(A + C == 4);
  source.add_constraint(2*A == 3);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(3*A + B + 5*C, 2));
  literal.add_generator(line(D));
  literal.add_generator(line(E));
  return check_signed_affine_dimension(source, literal, 2);
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
sparse_signed_class_and_free_axes() {
  const Variable A(0), B(1), C(2), D(3), E(4), F(5), G(6);
  TOctagonal_Shape source(7);
  source.add_constraint(E + B == 3);
  source.add_constraint(G - E == -2);
  source.add_constraint(2*D == 1);
  C_Polyhedron literal(7, EMPTY);
  literal.add_generator(point(6*E + 2*G + D, 2));
  literal.add_generator(line(-B + E + G));
  literal.add_generator(line(A));
  literal.add_generator(line(C));
  literal.add_generator(line(F));
  return check_signed_affine_dimension(source, literal, 4);
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
coupled_equality_class_slab() {
  const Variable A(0), B(1), C(2), D(3), E(4), F(5);
  TOctagonal_Shape source(6);
  source.add_constraint(A - B == 2);
  source.add_constraint(C + D == -1);
  source.add_constraint(2*E == 3);
  source.add_constraint(B + C >= -2);
  source.add_constraint(B + C <= 4);
  C_Polyhedron literal(6, EMPTY);
  literal.add_generator(point(4*A - 4*C + 2*D + 3*E, 2));
  literal.add_generator(point(4*A + 8*C - 10*D + 3*E, 2));
  literal.add_generator(line(A + B - C + D));
  literal.add_generator(line(F));
  return check_signed_affine_dimension(source, literal, 3);
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
queried_class_then_fixed_dimension() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B == 1);
  source.add_constraint(A + C == 4);
  source.add_constraint(2*D == 1);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(2*A + 6*C + D, 2));
  literal.add_generator(line(A + B - C));
  literal.add_generator(line(E));
  bool ok = check_signed_affine_dimension(source, literal, 2);
  TOctagonal_Shape fixed(source);
  fixed.add_constraint(2*B == 1);
  C_Polyhedron fixed_literal(5, EMPTY);
  fixed_literal.add_generator(point(3*A + B + 5*C + D, 2));
  fixed_literal.add_generator(line(E));
  ok &= check_signed_affine_dimension(fixed, fixed_literal, 1);
  ok &= check_signed_affine_dimension(source, literal, 2);
  return ok;
}

// These literal dyadic polyhedra have full affine dimension. Query both
// orders on independent owners, including repeated queries after closure.
/* @verifies PPL-SPEC-001153 */
template <typename T>
[[maybe_unused]] bool
check_binary128_affine_histories(const Octagonal_Shape<T>& source,
                                 const C_Polyhedron& literal) {
  const dimension_type dim = source.space_dimension();
  Octagonal_Shape<T> dimension_first(source);
  Octagonal_Shape<T> congruences_first(source);
  const Grid universe(dim, UNIVERSE);
  if (dimension_first.affine_dimension() != dim
      || Grid(dimension_first.minimized_congruences()) != universe
      || Grid(congruences_first.minimized_congruences()) != universe
      || congruences_first.affine_dimension() != dim) {
    return false;
  }
  const Octagonal_Shape<T> copied(dimension_first);
  return copied.affine_dimension() == dim
    && Grid(copied.minimized_congruences()) == universe
    && C_Polyhedron(source.constraints()) == literal
    && C_Polyhedron(dimension_first.constraints()) == literal
    && C_Polyhedron(congruences_first.constraints()) == literal
    && C_Polyhedron(copied.constraints()) == literal
    && source.OK() && dimension_first.OK() && congruences_first.OK()
    && copied.OK();
}

/*!
  @verifies PPL-SPEC-001153
*/
enum Binary128_Affine_Geometry {
  SIGNED_QUARTER_RECTANGLES,
  THIN_SIGNED_INTERVALS,
  MIDPOINT_ON_TRIANGLE_FACET,
  QUARTER_CANDIDATE_RANGE_BOUNDARY
};

/*!
  @verifies PPL-SPEC-001153
*/
template <typename T>
bool
binary128_affine_geometry(Binary128_Affine_Geometry geometry) {
#if PPL_SUPPORTED_DOUBLE
  if constexpr (std::is_floating_point<T>::value
                && std::numeric_limits<T>::is_iec559
                && std::numeric_limits<T>::radix == 2
                && std::numeric_limits<T>::digits > 64) {
    if constexpr (std::is_same<typename Float<T>::Binary,
                               float_ieee754_quad>::value
                  && std::is_same<typename Float<double>::Binary,
                                  float_ieee754_double>::value
                  && std::numeric_limits<double>::is_iec559
                  && std::numeric_limits<double>::radix == 2
                  && std::numeric_limits<double>::digits == 53
                  && sizeof(T) == sizeof(float_ieee754_quad)
                  && sizeof(double) == sizeof(float_ieee754_double)) {
      const Variable A(0), B(1);
      if (geometry == SIGNED_QUARTER_RECTANGLES) {
        // Endpoints are scaled by four. The two midpoint pairs are
        // (3/4, -5/4) and (3/2, 0), respectively.
        const std::array<std::array<int, 4>, 2> endpoints{{
          {{1, 5, -7, -3}},
          {{4, 8, -4, 4}}
        }};
        for (const auto& e : endpoints) {
          Octagonal_Shape<T> shape(2);
          shape.add_constraint(4*A >= e.at(0));
          shape.add_constraint(4*A <= e.at(1));
          shape.add_constraint(4*B >= e.at(2));
          shape.add_constraint(4*B <= e.at(3));
          C_Polyhedron literal(2, EMPTY);
          literal.add_generator(point(e.at(0)*A + e.at(2)*B, 4));
          literal.add_generator(point(e.at(1)*A + e.at(2)*B, 4));
          literal.add_generator(point(e.at(0)*A + e.at(3)*B, 4));
          literal.add_generator(point(e.at(1)*A + e.at(3)*B, 4));
          if (!check_binary128_affine_histories(shape, literal)) {
            return false;
          }
        }
      }
      else if (geometry == THIN_SIGNED_INTERVALS) {
        // The exact midpoint is +/-1/8. Rounding it to a quarter gives
        // +/-1/4 outside the interval, while the interval still has width 1/8.
        for (const int sign : {1, -1}) {
          Octagonal_Shape<T> shape(1);
          shape.add_constraint(16*sign*A >= 1);
          shape.add_constraint(16*sign*A <= 3);
          C_Polyhedron literal(1, EMPTY);
          literal.add_generator(point(sign*A, 16));
          literal.add_generator(point(3*sign*A, 16));
          if (!check_binary128_affine_histories(shape, literal)) {
            return false;
          }
        }
      }
      else if (geometry == MIDPOINT_ON_TRIANGLE_FACET) {
        // The bounding-box midpoint lies on the diagonal facet. The
        // three literal vertices are affinely independent nevertheless.
        for (const int sign : {1, -1}) {
          Octagonal_Shape<T> shape(2);
          shape.add_constraint(sign*A >= 1);
          shape.add_constraint(sign*A <= 2);
          shape.add_constraint(sign*B >= 1);
          shape.add_constraint(sign*B <= 2);
          shape.add_constraint(sign*A + sign*B <= 3);
          C_Polyhedron literal(2, EMPTY);
          literal.add_generator(point(sign*A + sign*B));
          literal.add_generator(point(2*sign*A + sign*B));
          literal.add_generator(point(sign*A + 2*sign*B));
          if (!check_binary128_affine_histories(shape, literal)) {
            return false;
          }
        }
      }
      else {
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64
        // Width stays 2. The centers are +/-2^50 and +/- (2^50+1):
        // a finite boundary case and its neighboring range-gate control.
        Coefficient h = 1;
        mul_2exp_assign(h, h, 50);
        for (const int offset : {-1, 0}) {
          const Coefficient lower = h + offset;
          for (const int sign : {1, -1}) {
            Octagonal_Shape<T> shape(1);
            shape.add_constraint(sign*A >= lower);
            shape.add_constraint(sign*A <= lower + 2);
            C_Polyhedron literal(1, EMPTY);
            literal.add_generator(point(sign*lower*A));
            literal.add_generator(point(sign*(lower + 2)*A));
            if (!check_binary128_affine_histories(shape, literal)) {
              return false;
            }
          }
        }
#endif // PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64
      }
    }
  }
#else
  (void) geometry;
#endif // PPL_SUPPORTED_DOUBLE
  return true;
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
binary128_signed_quarter_rectangles_preserve_affine_hulls() {
#if PPL_SUPPORTED_LONG_DOUBLE
  return binary128_affine_geometry<long double>(SIGNED_QUARTER_RECTANGLES);
#else
  return true;
#endif // PPL_SUPPORTED_LONG_DOUBLE
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
binary128_thin_signed_intervals_preserve_affine_hulls() {
#if PPL_SUPPORTED_LONG_DOUBLE
  return binary128_affine_geometry<long double>(THIN_SIGNED_INTERVALS);
#else
  return true;
#endif // PPL_SUPPORTED_LONG_DOUBLE
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
binary128_triangle_midpoints_preserve_full_affine_dimension() {
#if PPL_SUPPORTED_LONG_DOUBLE
  return binary128_affine_geometry<long double>(MIDPOINT_ON_TRIANGLE_FACET);
#else
  return true;
#endif // PPL_SUPPORTED_LONG_DOUBLE
}

/*!
    @verifies PPL-SPEC-001153
*/
bool
binary128_bounded_intervals_cross_the_quarter_candidate_range() {
#if PPL_SUPPORTED_LONG_DOUBLE
  return binary128_affine_geometry<long double>(QUARTER_CANDIDATE_RANGE_BOUNDARY);
#else
  return true;
#endif // PPL_SUPPORTED_LONG_DOUBLE
}

} // namespace

BEGIN_MAIN
  DO_TEST(one_equality_in_three_coordinates_has_affine_dimension_two);
  DO_TEST(two_independent_equalities_in_five_coordinates_have_rank_two);
  DO_TEST(fixed_coordinate_adds_rank_to_two_independent_equalities);
  DO_TEST(implicit_singleton_has_affine_dimension_zero);
  DO_TEST(empty_octagon_has_affine_dimension_zero);
  DO_TEST(universe_has_full_affine_dimension);
  DO_TEST(equality_between_nonadjacent_coordinates_reduces_affine_dimension);
  DO_TEST(two_fixed_coordinates_and_one_difference_equality_reduce_dimension);
  DO_TEST(explicit_singleton_has_affine_dimension_zero);
  DO_TEST(inconsistent_bounds_have_affine_dimension_zero);
  DO_TEST(zero_dimensional_universe_has_affine_dimension_zero);
  DO_TEST(signed_chain_and_free_tail);
  DO_TEST(two_free_signed_classes);
  DO_TEST(signed_class_with_two_fixed_coordinates);
  DO_TEST(anchored_reflected_class);
  DO_TEST(sparse_signed_class_and_free_axes);
  DO_TEST(coupled_equality_class_slab);
  DO_TEST(queried_class_then_fixed_dimension);
  DO_TEST(binary128_signed_quarter_rectangles_preserve_affine_hulls);
  DO_TEST(binary128_thin_signed_intervals_preserve_affine_hulls);
  DO_TEST(binary128_triangle_midpoints_preserve_full_affine_dimension);
  DO_TEST(binary128_bounded_intervals_cross_the_quarter_candidate_range);
END_MAIN


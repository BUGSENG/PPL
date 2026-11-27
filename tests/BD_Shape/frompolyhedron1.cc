/* Test BD_Shape::BD_Shape(const C_Polyhedron&).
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

namespace {

/*! @verifies PPL-SPEC-001073 */
bool
simplex_and_generator_conversions_agree_on_rational_hull() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  // The narrow intersection still has the fractional extreme A = 5/2,
  // with small coefficients for both polyhedron conversion algorithms.
  if constexpr (PPL_COEFFICIENT_BITS == 8) {
    cs.insert(A + B <= 4);
    cs.insert(A + B >= -4);
    cs.insert(A >= 0);
    cs.insert(B <= 7);
    cs.insert(A - B <= 1);
  }
  else {
    cs.insert(A + 2*B <= 5);
    cs.insert(A + 2*B >= -10);
    cs.insert(A >= 0);
    cs.insert(B <= 7);
    cs.insert(3*A - 5*B <= 18);
  }
  C_Polyhedron ph(cs);

  TBD_Shape bds1(ph, SIMPLEX_COMPLEXITY);
  TBD_Shape bds2(ph, ANY_COMPLEXITY);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  if constexpr (PPL_COEFFICIENT_BITS == 8) {
    known_result.add_constraint(2*A <= 5);
    known_result.add_constraint(B <= 4);
    known_result.add_constraint(B >= -1);
    known_result.add_constraint(A - B <= 1);
  }
  else {
    known_result.add_constraint(11*A <= 61);
    known_result.add_constraint(2*B <= 5);
    known_result.add_constraint(5*B >= -18);
    known_result.add_constraint(11*A - 11*B <= 64);
  }

  bool ok = (bds1 == bds2
             && check_result(bds1, known_result,
                             "7.50e-7", "4.89e-7", "4.34e-7"));

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  return ok;
}


// Literal rational hulls distinguish exact conversion from conservative
// complexity-limited conversion without using a second domain as the oracle.
/*!
  @verifies PPL-SPEC-001073
*/
typedef BD_Shape<mpq_class> Rational_BD_Shape;

/*!
  @verifies PPL-SPEC-001073
*/
bool
check_constructor_hull(const Polyhedron& source,
                       const Rational_BD_Shape& expected) {
  bool ok = true;
  for (Complexity_Class complexity : {POLYNOMIAL_COMPLEXITY,
                                     SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    const Rational_BD_Shape actual(source, complexity);
    const bool match = actual == expected;
    print_constraints(actual, "*** converted rational BD shape ***");
    ok = match && ok;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001073 */
bool
constructor_zero_dimension() {
  return check_constructor_hull(C_Polyhedron(0, UNIVERSE),
                                Rational_BD_Shape(0, UNIVERSE))
    && check_constructor_hull(C_Polyhedron(0, EMPTY),
                              Rational_BD_Shape(0, EMPTY))
    && check_constructor_hull(NNC_Polyhedron(0, UNIVERSE),
                              Rational_BD_Shape(0, UNIVERSE))
    && check_constructor_hull(NNC_Polyhedron(0, EMPTY),
                              Rational_BD_Shape(0, EMPTY));
}

/*! @verifies PPL-SPEC-001073 */
bool
constructor_fractional_strip() {
  const Variable A(0), B(1);
  C_Polyhedron source(3);
  source.add_constraint(2*A - 2*B >= 1);
  source.add_constraint(3*A - 3*B <= 4);
  Rational_BD_Shape expected(3);
  expected.add_constraint(2*A - 2*B >= 1);
  expected.add_constraint(3*A - 3*B <= 4);
  return check_constructor_hull(source, expected);
}

/*! @verifies PPL-SPEC-001073 */
bool
constructor_nnc_triangle_closure() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(2);
  source.add_constraint(A > 0);
  source.add_constraint(B >= 0);
  source.add_constraint(A + B < 3);
  Rational_BD_Shape expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 3);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 3);
  const Rational_BD_Shape simplex(source, SIMPLEX_COMPLEXITY);
  const Rational_BD_Shape unrestricted(source, ANY_COMPLEXITY);
  const Rational_BD_Shape polynomial(source, POLYNOMIAL_COMPLEXITY);
  // The complexity-limited algorithm may ignore A+B<3.  Its result must
  // contain the exact hull; it is not required to compute that hull.
  return simplex == expected && unrestricted == expected
    && polynomial.contains(expected);
}

/*! @verifies PPL-SPEC-001073 */
bool
constructor_inconsistent_simplex() {
  const Variable A(0), B(1);
  C_Polyhedron source(2);
  source.add_constraint(2*A + B <= 0);
  source.add_constraint(2*A + B >= 1);
  // No individual constraint is inconsistent: infeasibility requires
  // combining the two bounds.  Do not first populate the generator cache.
  const Rational_BD_Shape simplex(source, SIMPLEX_COMPLEXITY);
  const Rational_BD_Shape unrestricted(source, ANY_COMPLEXITY);
  return simplex.is_empty() && unrestricted.is_empty();
}

/*! @verifies PPL-SPEC-001073 */
bool
constructor_diagonal_ray() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(point(A, 2));
  generators.insert(ray(A + B));
  const C_Polyhedron source(generators);
  Rational_BD_Shape expected(2);
  expected.add_constraint(2*A - 2*B == 1);
  expected.add_constraint(B >= 0);
  return check_constructor_hull(source, expected);
}

/*! @verifies PPL-SPEC-001073 */
bool
constructor_cached_bounds() {
  const Variable A(0), B(1);
  C_Polyhedron source(3);
  source.add_constraint(2*A - 2*B == 1);
  source.add_constraint(B >= -2);
  source.add_constraint(B <= 1);
  Rational_BD_Shape expected(3);
  expected.add_constraint(2*A - 2*B == 1);
  expected.add_constraint(B >= -2);
  expected.add_constraint(B <= 1);
  bool ok = check_constructor_hull(source, expected);
  source.minimized_constraints();
  ok = check_constructor_hull(source, expected) && ok;
  source.minimized_generators();
  return check_constructor_hull(source, expected) && ok;
}

/*! @verifies PPL-SPEC-001073 */
bool
constructor_nnc_mixed_slice() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(2);
  source.add_constraint(3*A > 1);
  source.add_constraint(2*A < 3);
  source.add_constraint(2*B == 1);
  Rational_BD_Shape expected(2);
  expected.add_constraint(3*A >= 1);
  expected.add_constraint(2*A <= 3);
  expected.add_constraint(2*B == 1);
  return check_constructor_hull(source, expected);
}


// All finite extrema in these models are integers of magnitude at most 16.
// Thus even the narrowest stock coefficient type represents every literal
// bound exactly; the polynomial algorithm is only required to enclose the
// independently derived hull when the input has non-domain constraints.
/*!
  @verifies PPL-SPEC-001073
*/
bool literal_policy_hulls(const Polyhedron& source,
                          const TBD_Shape& expected,
                          bool polynomial_is_exact = true) {
  bool ok = true;
  for (Complexity_Class policy : {POLYNOMIAL_COMPLEXITY,
                                 SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    const TBD_Shape actual(source, policy);
    const bool exact = policy != POLYNOMIAL_COMPLEXITY || polynomial_is_exact;
    ok = actual.OK() && actual.space_dimension() == expected.space_dimension()
      && (exact ? actual == expected : actual.contains(expected)) && ok;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001073 */
bool typed_explicit_false_constraint_system_keeps_ambient_dimension() {
  const Variable A(0), B(1);
  Constraint_System constraints;
  constraints.set_space_dimension(4);
  constraints.insert(A - 2*B <= 3);
  constraints.insert(Linear_Expression(-1) >= 0);
  // Construct directly from the rows: do not first ask the polyhedra to
  // discover emptiness or populate their generator caches.
  const C_Polyhedron closed(constraints);
  const NNC_Polyhedron nnc(constraints);
  const TBD_Shape expected(4, EMPTY);
  return literal_policy_hulls(closed, expected)
    && literal_policy_hulls(nnc, expected) && constraints.OK();
}

/*! @verifies PPL-SPEC-001073 */
bool typed_zero_and_positive_dimensional_conversions_keep_origin_and_embedding_distinct() {
  const Variable A(0), B(1), C(2);
  // A fresh positive-dimensional universe has minimized constraints before
  // a generator cache is requested. Convert it before any dual query.
  if (!literal_policy_hulls(C_Polyhedron(4, UNIVERSE), TBD_Shape(4, UNIVERSE))
      || !literal_policy_hulls(NNC_Polyhedron(4, UNIVERSE), TBD_Shape(4, UNIVERSE)))
    return false;
  for (Complexity_Class policy : {POLYNOMIAL_COMPLEXITY,
                                 SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const C_Polyhedron closed(0, kind);
      const NNC_Polyhedron nnc(0, kind);
      TBD_Shape from_closed(closed, policy), from_nnc(nnc, policy);
      const TBD_Shape zero(0, kind);
      if (from_closed != zero || from_nnc != zero) return false;
      from_closed.add_space_dimensions_and_project(3);
      from_nnc.add_space_dimensions_and_embed(3);
      TBD_Shape projected(3, kind), embedded(3, kind);
      if (kind == UNIVERSE) {
        projected.add_constraint(A == 0);
        projected.add_constraint(B == 0);
        projected.add_constraint(C == 0);
      }
      if (!from_closed.OK() || !from_nnc.OK()
          || from_closed != projected || from_nnc != embedded) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001073 */
bool typed_strict_relational_chain_has_literal_closed_hull() {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron source(4);
  source.add_constraint(A - B > 1);
  source.add_constraint(A - B < 3);
  source.add_constraint(B - C == 2);
  source.add_constraint(C >= -1);
  source.add_constraint(C <= 1);
  TBD_Shape expected(4);
  expected.add_constraint(A - B >= 1);
  expected.add_constraint(A - B <= 3);
  expected.add_constraint(B - C == 2);
  expected.add_constraint(C >= -1);
  expected.add_constraint(C <= 1);
  return literal_policy_hulls(source, expected);
}

/*! @verifies PPL-SPEC-001073 */
bool typed_coupled_rows_distinguish_optimal_and_polynomial_hulls() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron source(4);
  source.add_constraint(2*A + 3*B >= -1);
  source.add_constraint(2*A + 3*B <= 11);
  source.add_constraint(B == 1);
  source.add_constraint(C - B == 2);
  TBD_Shape expected(4);
  // Substitution gives -1 <= 2*A+3 <= 11, hence -2 <= A <= 4.
  // D is free; no domain relationship is lost in this literal box slice.
  expected.add_constraint(A >= -2);
  expected.add_constraint(A <= 4);
  expected.add_constraint(B == 1);
  expected.add_constraint(C == 3);
  return literal_policy_hulls(source, expected, false);
}

/*! @verifies PPL-SPEC-001073 */
bool typed_generator_ray_and_lineality_have_literal_signed_hull() {
  const Variable A(0), B(1), C(2), D(3);
  Generator_System generators;
  generators.insert(point(2*A - 3*B + C + 0*D));
  generators.insert(ray(A + B));
  generators.insert(line(C));
  generators.insert(line(D));
  const C_Polyhedron source(generators);
  TBD_Shape expected(4);
  expected.add_constraint(A - B == 5);
  expected.add_constraint(B >= -3);
  return literal_policy_hulls(source, expected) && generators.OK();
}

/*! @verifies PPL-SPEC-001073 */
bool typed_nnc_closure_point_donors_leave_owned_closed_results() {
  const Variable A(0), B(1), C(2), D(3);
  TBD_Shape expected(4);
  expected.add_constraint(A - B == 2);
  expected.add_constraint(B >= -2);
  expected.add_constraint(B <= 2);
  expected.add_constraint(C == 3);
  for (Complexity_Class policy : {POLYNOMIAL_COMPLEXITY,
                                 SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    TBD_Shape owned(4, EMPTY);
    {
      Generator_System generators;
      generators.insert(closure_point(-2*B + 3*C + 0*D));
      generators.insert(point(2*A + 3*C + 0*D));
      generators.insert(closure_point(4*A + 2*B + 3*C + 0*D));
      generators.insert(line(D));
      NNC_Polyhedron source(generators);
      const TBD_Shape converted(source, policy);
      owned = converted;
      source.add_generator(point(8*A + 3*C + 0*D));
      if (converted != expected || !source.OK()) return false;
    }
    // Every donor, its generators and the first converted value are gone.
    if (!owned.OK() || owned != expected) return false;
    const TBD_Shape copied(owned);
    owned.add_constraint(B >= 0);
    TBD_Shape cut(expected); cut.add_constraint(B >= 0);
    if (owned != cut || copied != expected) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001073 */
bool typed_cache_and_cut_histories_preserve_preconversion_values() {
  const Variable A(0), B(1), C(2);
  Constraint_System rows;
  rows.set_space_dimension(4);
  rows.insert(A - B == -3);
  rows.insert(B - C == 2);
  rows.insert(C >= -1);
  rows.insert(C <= 1);
  C_Polyhedron source(rows);
  TBD_Shape expected(4);
  expected.add_constraint(A - B == -3);
  expected.add_constraint(B - C == 2);
  expected.add_constraint(C >= -1);
  expected.add_constraint(C <= 1);
  if (!literal_policy_hulls(source, expected)) return false;
  source.minimized_constraints();
  if (!literal_policy_hulls(source, expected)) return false;
  source.minimized_generators();
  if (!literal_policy_hulls(source, expected)) return false;
  const TBD_Shape saved(source, POLYNOMIAL_COMPLEXITY);
  source.add_constraint(C >= 0);
  TBD_Shape cut(expected); cut.add_constraint(C >= 0);
  return literal_policy_hulls(source, cut) && saved == expected && source.OK();
}

/*! @verifies PPL-SPEC-001073 */
bool typed_opposite_sign_slice_uses_the_documented_domain_hull() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(3);
  source.add_constraint(A + B == 2);
  source.add_constraint(A > 0);
  source.add_constraint(A < 2);
  TBD_Shape expected(3);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 2);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 2);
  // The closure is the segment (a,2-a), 0 <= a <= 2, with C free.
  // The BD hull loses the sum equality; the octagonal hull retains it.
  return literal_policy_hulls(source, expected, false);
}

} // namespace

BEGIN_MAIN
  DO_TEST(simplex_and_generator_conversions_agree_on_rational_hull);
  DO_TEST(constructor_zero_dimension);
  DO_TEST(constructor_fractional_strip);
  DO_TEST(constructor_nnc_triangle_closure);
  DO_TEST(constructor_inconsistent_simplex);
  DO_TEST(constructor_diagonal_ray);
  DO_TEST(constructor_cached_bounds);
  DO_TEST(constructor_nnc_mixed_slice);
  DO_TEST(typed_explicit_false_constraint_system_keeps_ambient_dimension);
  DO_TEST(typed_zero_and_positive_dimensional_conversions_keep_origin_and_embedding_distinct);
  DO_TEST(typed_strict_relational_chain_has_literal_closed_hull);
  DO_TEST(typed_coupled_rows_distinguish_optimal_and_polynomial_hulls);
  DO_TEST(typed_generator_ray_and_lineality_have_literal_signed_hull);
  DO_TEST(typed_nnc_closure_point_donors_leave_owned_closed_results);
  DO_TEST(typed_cache_and_cut_histories_preserve_preconversion_values);
  DO_TEST(typed_opposite_sign_slice_uses_the_documented_domain_hull);
END_MAIN

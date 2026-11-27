/* Test Octagonal_Shape::Octagonal_Shape(const C_Polyhedron&).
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

/*! @verifies PPL-SPEC-001163 */
bool
simplex_and_unrestricted_conversion_find_tight_fractional_octagonal_bounds() {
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

  TOctagonal_Shape oct1(ph, SIMPLEX_COMPLEXITY);
  TOctagonal_Shape oct2(ph, ANY_COMPLEXITY);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  if constexpr (PPL_COEFFICIENT_BITS == 8) {
    known_result.add_constraint(2*A <= 5);
    known_result.add_constraint(B <= 4);
    known_result.add_constraint(B >= -1);
    known_result.add_constraint(A - B <= 1);
    known_result.add_constraint(A + B <= 4);
  }
  else {
    known_result.add_constraint(11*A <= 61);
    known_result.add_constraint(2*B <= 5);
    known_result.add_constraint(5*B >= -18);
    known_result.add_constraint(11*A - 11*B <= 64);
    known_result.add_constraint(11*A + 11*B <= 58);
  }

  bool ok = (oct1 == oct2
             && check_result(oct1, known_result,
                             "1.21e-6", "5.76e-7", "3.91e-7"));

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001163 */
bool
explicit_empty_polyhedron_converts_to_empty_octagon() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);

  TOctagonal_Shape oct1(ph, SIMPLEX_COMPLEXITY);
  TOctagonal_Shape oct2(ph, ANY_COMPLEXITY);

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (oct1 == oct2
             && check_result(oct1, known_result));

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001163 */
bool
zero_dimensional_polyhedral_universe_converts_to_universe() {
  C_Polyhedron ph(0, UNIVERSE);

  TOctagonal_Shape oct1(ph, SIMPLEX_COMPLEXITY);
  TOctagonal_Shape oct2(ph, ANY_COMPLEXITY);

  Octagonal_Shape<mpq_class> known_result(0);

  bool ok = (oct1 == oct2
             && check_result(oct1, known_result));

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001163 */
bool
positive_dimensional_polyhedral_universe_converts_to_universe() {
//   Variable A(0);
//   Variable B(1);
//   Variable C(2);
//   Variable D(3);

  C_Polyhedron ph(4, UNIVERSE);

  TOctagonal_Shape oct1(ph, SIMPLEX_COMPLEXITY);
  TOctagonal_Shape oct2(ph, ANY_COMPLEXITY);

  Octagonal_Shape<mpq_class> known_result(4);

  bool ok = (oct1 == oct2
             && check_result(oct1, known_result));

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001163 */
bool
inconsistent_constant_constraints_convert_to_empty_octagon() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(2*A - 3*B >= 4);
  cs.insert(Linear_Expression(-3) >= 0);
  cs.insert(Linear_Expression(7) == 0);
  C_Polyhedron ph(cs);

  TOctagonal_Shape oct1(ph, SIMPLEX_COMPLEXITY);
  TOctagonal_Shape oct2(ph, ANY_COMPLEXITY);

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (oct1 == oct2
             && check_result(oct1, known_result));

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001163 */
bool
nnc_polyhedron_conversion_closes_strict_octagonal_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(A - B >= 4);
  cs.insert(-C - D >= 0);
  cs.insert(A + B - C == 0);
  cs.insert(-A + B - C < 4);
  cs.insert(A - B - C + D > 1);
  NNC_Polyhedron ph(cs);

  TOctagonal_Shape oct1(ph, SIMPLEX_COMPLEXITY);
  TOctagonal_Shape oct2(ph, ANY_COMPLEXITY);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A >= -2);
  known_result.add_constraint(4*B <= -5);
  known_result.add_constraint(A - B >= 4);
  known_result.add_constraint(4*(A - C) >= 5);
  known_result.add_constraint(B + D <= 2);
  known_result.add_constraint(B - C <= 2);
  known_result.add_constraint(C + D <= 0);

  bool ok = (oct1 == oct2
             && check_result(oct1, known_result));

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001163 */
bool
polynomial_conversion_keeps_the_octagonal_constraint_approximation() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(2*A - 3*B >= 4);
  cs.insert(-3*A >= 0);
  cs.insert(B + 2 == 0);
  C_Polyhedron ph(cs);

  TOctagonal_Shape oct1(ph, POLYNOMIAL_COMPLEXITY);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(B == -2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001163 */
bool
inconsistent_unary_polyhedral_bounds_convert_to_empty_octagon() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 4);
  cs.insert(B >= 10);
  cs.insert(B <= 0);
  C_Polyhedron ph(cs);

  TOctagonal_Shape oct1(ph, SIMPLEX_COMPLEXITY);
  TOctagonal_Shape oct2(ph, ANY_COMPLEXITY);

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (oct1 == oct2
             && Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  return ok;
}


// All finite extrema in these models are integers of magnitude at most 16.
// Thus even the narrowest stock coefficient type represents every literal
// bound exactly; the polynomial algorithm is only required to enclose the
// independently derived hull when the input has non-domain constraints.
/*!
  @verifies PPL-SPEC-001163
*/
bool literal_policy_hulls(const Polyhedron& source,
                          const TOctagonal_Shape& expected,
                          bool polynomial_is_exact = true) {
  bool ok = true;
  for (Complexity_Class policy : {POLYNOMIAL_COMPLEXITY,
                                 SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    const TOctagonal_Shape actual(source, policy);
    const bool exact = policy != POLYNOMIAL_COMPLEXITY || polynomial_is_exact;
    ok = actual.OK() && actual.space_dimension() == expected.space_dimension()
      && (exact ? actual == expected : actual.contains(expected)) && ok;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001163 */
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
  const TOctagonal_Shape expected(4, EMPTY);
  return literal_policy_hulls(closed, expected)
    && literal_policy_hulls(nnc, expected) && constraints.OK();
}

/*! @verifies PPL-SPEC-001163 */
bool typed_zero_and_positive_dimensional_conversions_keep_origin_and_embedding_distinct() {
  const Variable A(0), B(1), C(2);
  // A fresh positive-dimensional universe has minimized constraints before
  // a generator cache is requested. Convert it before any dual query.
  if (!literal_policy_hulls(C_Polyhedron(4, UNIVERSE), TOctagonal_Shape(4, UNIVERSE))
      || !literal_policy_hulls(NNC_Polyhedron(4, UNIVERSE), TOctagonal_Shape(4, UNIVERSE)))
    return false;
  for (Complexity_Class policy : {POLYNOMIAL_COMPLEXITY,
                                 SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const C_Polyhedron closed(0, kind);
      const NNC_Polyhedron nnc(0, kind);
      TOctagonal_Shape from_closed(closed, policy), from_nnc(nnc, policy);
      const TOctagonal_Shape zero(0, kind);
      if (from_closed != zero || from_nnc != zero) return false;
      from_closed.add_space_dimensions_and_project(3);
      from_nnc.add_space_dimensions_and_embed(3);
      TOctagonal_Shape projected(3, kind), embedded(3, kind);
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

/*! @verifies PPL-SPEC-001163 */
bool typed_strict_relational_chain_has_literal_closed_hull() {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron source(4);
  source.add_constraint(A + B > 1);
  source.add_constraint(A + B < 3);
  source.add_constraint(B - C == 2);
  source.add_constraint(C >= -1);
  source.add_constraint(C <= 1);
  TOctagonal_Shape expected(4);
  expected.add_constraint(A + B >= 1);
  expected.add_constraint(A + B <= 3);
  expected.add_constraint(B - C == 2);
  expected.add_constraint(C >= -1);
  expected.add_constraint(C <= 1);
  return literal_policy_hulls(source, expected);
}

/*! @verifies PPL-SPEC-001163 */
bool typed_coupled_rows_distinguish_optimal_and_polynomial_hulls() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron source(4);
  source.add_constraint(2*A + 3*B >= -1);
  source.add_constraint(2*A + 3*B <= 11);
  source.add_constraint(B == 1);
  source.add_constraint(C - B == 2);
  TOctagonal_Shape expected(4);
  // Substitution gives -1 <= 2*A+3 <= 11, hence -2 <= A <= 4.
  // D is free; no domain relationship is lost in this literal box slice.
  expected.add_constraint(A >= -2);
  expected.add_constraint(A <= 4);
  expected.add_constraint(B == 1);
  expected.add_constraint(C == 3);
  return literal_policy_hulls(source, expected, false);
}

/*! @verifies PPL-SPEC-001163 */
bool typed_generator_ray_and_lineality_have_literal_signed_hull() {
  const Variable A(0), B(1), C(2), D(3);
  Generator_System generators;
  generators.insert(point(2*A - 3*B + C + 0*D));
  generators.insert(ray(A - B));
  generators.insert(line(C));
  generators.insert(line(D));
  const C_Polyhedron source(generators);
  TOctagonal_Shape expected(4);
  expected.add_constraint(A + B == -1);
  expected.add_constraint(B <= -3);
  return literal_policy_hulls(source, expected) && generators.OK();
}

/*! @verifies PPL-SPEC-001163 */
bool typed_nnc_closure_point_donors_leave_owned_closed_results() {
  const Variable A(0), B(1), C(2), D(3);
  TOctagonal_Shape expected(4);
  expected.add_constraint(A + B == 2);
  expected.add_constraint(B >= -2);
  expected.add_constraint(B <= 2);
  expected.add_constraint(C == 3);
  for (Complexity_Class policy : {POLYNOMIAL_COMPLEXITY,
                                 SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    TOctagonal_Shape owned(4, EMPTY);
    {
      Generator_System generators;
      generators.insert(closure_point(4*A - 2*B + 3*C + 0*D));
      generators.insert(point(2*A + 3*C + 0*D));
      generators.insert(closure_point(2*B + 3*C + 0*D));
      generators.insert(line(D));
      NNC_Polyhedron source(generators);
      const TOctagonal_Shape converted(source, policy);
      owned = converted;
      source.add_generator(point(8*A + 3*C + 0*D));
      if (converted != expected || !source.OK()) return false;
    }
    // Every donor, its generators and the first converted value are gone.
    if (!owned.OK() || owned != expected) return false;
    const TOctagonal_Shape copied(owned);
    owned.add_constraint(B >= 0);
    TOctagonal_Shape cut(expected); cut.add_constraint(B >= 0);
    if (owned != cut || copied != expected) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001163 */
bool typed_cache_and_cut_histories_preserve_preconversion_values() {
  const Variable A(0), B(1), C(2);
  Constraint_System rows;
  rows.set_space_dimension(4);
  rows.insert(A + B == -3);
  rows.insert(B - C == 2);
  rows.insert(C >= -1);
  rows.insert(C <= 1);
  C_Polyhedron source(rows);
  TOctagonal_Shape expected(4);
  expected.add_constraint(A + B == -3);
  expected.add_constraint(B - C == 2);
  expected.add_constraint(C >= -1);
  expected.add_constraint(C <= 1);
  if (!literal_policy_hulls(source, expected)) return false;
  source.minimized_constraints();
  if (!literal_policy_hulls(source, expected)) return false;
  source.minimized_generators();
  if (!literal_policy_hulls(source, expected)) return false;
  const TOctagonal_Shape saved(source, POLYNOMIAL_COMPLEXITY);
  source.add_constraint(C >= 0);
  TOctagonal_Shape cut(expected); cut.add_constraint(C >= 0);
  return literal_policy_hulls(source, cut) && saved == expected && source.OK();
}

/*! @verifies PPL-SPEC-001163 */
bool typed_opposite_sign_slice_uses_the_documented_domain_hull() {
  const Variable A(0), B(1);
  NNC_Polyhedron source(3);
  source.add_constraint(A + B == 2);
  source.add_constraint(A > 0);
  source.add_constraint(A < 2);
  TOctagonal_Shape expected(3);
  expected.add_constraint(A + B == 2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 2);
  // The closure is the segment (a,2-a), 0 <= a <= 2, with C free.
  // The BD hull loses the sum equality; the octagonal hull retains it.
  return literal_policy_hulls(source, expected, true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(simplex_and_unrestricted_conversion_find_tight_fractional_octagonal_bounds);
  DO_TEST(explicit_empty_polyhedron_converts_to_empty_octagon);
  DO_TEST(zero_dimensional_polyhedral_universe_converts_to_universe);
  DO_TEST(positive_dimensional_polyhedral_universe_converts_to_universe);
  DO_TEST(inconsistent_constant_constraints_convert_to_empty_octagon);
  DO_TEST(nnc_polyhedron_conversion_closes_strict_octagonal_bounds);
  DO_TEST(polynomial_conversion_keeps_the_octagonal_constraint_approximation);
  DO_TEST(inconsistent_unary_polyhedral_bounds_convert_to_empty_octagon);
  DO_TEST(typed_explicit_false_constraint_system_keeps_ambient_dimension);
  DO_TEST(typed_zero_and_positive_dimensional_conversions_keep_origin_and_embedding_distinct);
  DO_TEST(typed_strict_relational_chain_has_literal_closed_hull);
  DO_TEST(typed_coupled_rows_distinguish_optimal_and_polynomial_hulls);
  DO_TEST(typed_generator_ray_and_lineality_have_literal_signed_hull);
  DO_TEST(typed_nnc_closure_point_donors_leave_owned_closed_results);
  DO_TEST(typed_cache_and_cut_histories_preserve_preconversion_values);
  DO_TEST(typed_opposite_sign_slice_uses_the_documented_domain_hull);
END_MAIN

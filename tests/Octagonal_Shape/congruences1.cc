/* Test Octagonal_Shape::congruences(): we compute the system of
   congruences of an octagon  that is defined by a system of
   congruences that contains only a trivially false congruence.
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
#include <utility>

namespace {

/*!
    @verifies PPL-SPEC-001152
    @verifies PPL-SPEC-001154
    @verifies PPL-SPEC-001168
*/
bool
inconsistent_equality_congruence_round_trip_preserves_emptiness() {
  Variable A(0);

  TOctagonal_Shape oct1(2);
  oct1.add_congruence((0*A %= 1) / 0);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Constraint_System cs = oct1.minimized_constraints();

  print_constraints(cs, "*** cs ***");

  Congruence_System cgs = oct1.congruences();
  TOctagonal_Shape oct2(cgs);

  print_constraints(oct2, "*** oct2 ***");

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_congruences(cgs, "*** cgs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001152
    @verifies PPL-SPEC-001154
*/
bool
explicit_empty_congruences_round_trip_preserves_dimension() {
  TOctagonal_Shape oct1(3, EMPTY);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Congruence_System cgs = oct1.congruences();
  TOctagonal_Shape oct2(cgs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_congruences(cgs, "*** cgs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001154
    @verifies PPL-SPEC-001168
*/
bool
fixed_coordinate_round_trips_through_exported_congruences() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct1(3);
  oct1.add_congruence((x %= 1) / 0);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Congruence_System cgs = oct1.congruences();
  TOctagonal_Shape oct2(3);
  oct2.add_congruences(cgs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(oct2, "*** oct2 ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
zero_dimensional_empty_congruences_preserve_emptiness() {
  TOctagonal_Shape oct1(0, EMPTY);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Congruence_System cgs = oct1.congruences();
  print_constraints(oct1, "*** oct1 ***");
  TOctagonal_Shape oct2(cgs.space_dimension(), EMPTY);


  print_constraints(oct2, "*** oct2 ***");

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_congruences(cgs, "*** cgs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001152
    @verifies PPL-SPEC-001154
*/
bool
zero_dimensional_universe_round_trips_through_congruences() {
  TOctagonal_Shape oct1(0);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Congruence_System cgs = oct1.congruences();
  TOctagonal_Shape oct2(cgs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_congruences(cgs, "*** cgs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001170
*/
bool
proper_congruence_refinement_retains_only_equality_information() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct1(3);
  oct1.refine_with_congruence((x %= 1) / 0);
  oct1.refine_with_congruence((y %= 3) / 2);
  oct1.refine_with_congruence((y + z %= 0) / 3);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Congruence_System cgs = oct1.congruences();
  TOctagonal_Shape oct2(3);
  oct2.refine_with_congruences(cgs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(oct2, "*** oct2 ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001154
    @verifies PPL-SPEC-001170
*/
bool
sum_equality_round_trips_through_refined_congruences() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct1(2);
  oct1.refine_with_congruence((x + y %= 3) / 0);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Congruence_System cgs = oct1.congruences();

  TOctagonal_Shape oct2(2);
  oct2.refine_with_congruences(cgs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(oct2, "*** oct2 ***");

  return ok;
}

// A congruence system describes the affine hull, rather than any bounded
// parameter interval inside it. Literal generators independently define both.
/*!
  @verifies PPL-SPEC-001154
*/
bool
check_signed_affine_congruences(const TOctagonal_Shape& source,
                                 const C_Polyhedron& literal,
                                 dimension_type expected_dimension) {
  const TOctagonal_Shape saved(source);
  const Grid expected(literal);
  TOctagonal_Shape first(source);
  const Congruence_System ordinary = first.congruences();
  TOctagonal_Shape fresh(source);
  const Congruence_System minimal = fresh.minimized_congruences();
  bool equalities = true;
  for (const auto& congruence : std::as_const(ordinary))
    equalities &= congruence.is_equality();
  dimension_type minimal_count = 0;
  for (const auto& congruence : std::as_const(minimal)) {
    equalities &= congruence.is_equality();
    ++minimal_count;
  }
  const Congruence_System repeated = fresh.congruences();
  return equalities && ordinary.OK() && minimal.OK() && repeated.OK()
    && ordinary.space_dimension() == source.space_dimension()
    && minimal.space_dimension() == source.space_dimension()
    && Grid(ordinary) == expected && Grid(minimal) == expected
    && Grid(repeated) == expected
    && minimal_count == source.space_dimension() - expected_dimension
    && first.affine_dimension() == expected_dimension
    && fresh.affine_dimension() == expected_dimension
    && first.OK() && fresh.OK() && expected.OK() && literal.OK()
    && C_Polyhedron(first) == literal && C_Polyhedron(fresh) == literal
    && source == saved;
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
signed_chain_equality_congruences() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B == 1);
  source.add_constraint(A + C == 4);
  source.add_constraint(2*D == 1);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(2*A + 6*C + D, 2));
  literal.add_generator(line(A + B - C));
  literal.add_generator(line(E));
  return check_signed_affine_congruences(source, literal, 2);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
disconnected_signed_class_congruences() {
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
  return check_signed_affine_congruences(source, literal, 3);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
multiple_fixed_coordinate_congruences() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B == 1);
  source.add_constraint(A + C == 4);
  source.add_constraint(2*D == 1);
  source.add_constraint(2*E == -3);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(2*A + 6*C + D - 3*E, 2));
  literal.add_generator(line(A + B - C));
  return check_signed_affine_congruences(source, literal, 1);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
tight_cycle_equality_congruences() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B <= 1);
  source.add_constraint(B - C <= 2);
  source.add_constraint(C - A <= -3);
  source.add_constraint(2*D == 1);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(6*A + 4*B + D, 2));
  literal.add_generator(line(A + B + C));
  literal.add_generator(line(E));
  return check_signed_affine_congruences(source, literal, 2);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
bounded_segment_affine_congruences() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B == 1);
  source.add_constraint(A + C == 4);
  source.add_constraint(2*D == 1);
  source.add_constraint(B >= -2);
  source.add_constraint(B <= 2);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(-2*A - 4*B + 10*C + D, 2));
  literal.add_generator(point(6*A + 4*B + 2*C + D, 2));
  literal.add_generator(line(E));
  return check_signed_affine_congruences(source, literal, 2);
}

/*!
    @verifies PPL-SPEC-001154
*/
bool
queried_class_then_fixed_congruences() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  TOctagonal_Shape source(5);
  source.add_constraint(A - B == 1);
  source.add_constraint(A + C == 4);
  source.add_constraint(2*D == 1);
  C_Polyhedron literal(5, EMPTY);
  literal.add_generator(point(2*A + 6*C + D, 2));
  literal.add_generator(line(A + B - C));
  literal.add_generator(line(E));
  bool ok = check_signed_affine_congruences(source, literal, 2);
  TOctagonal_Shape fixed(source);
  fixed.add_constraint(2*B == 1);
  C_Polyhedron fixed_literal(5, EMPTY);
  fixed_literal.add_generator(point(3*A + B + 5*C + D, 2));
  fixed_literal.add_generator(line(E));
  ok &= check_signed_affine_congruences(fixed, fixed_literal, 1);
  ok &= check_signed_affine_congruences(source, literal, 2);
  return ok;
}


namespace {
/*!
  @verifies PPL-SPEC-001148
  @verifies PPL-SPEC-001168
*/
TOctagonal_Shape closed_ownership_shape(int upper) {
  const Variable A(0), B(1), C(2);
  TOctagonal_Shape result(4);
  result.add_constraint(C >= 0); result.add_constraint(C <= upper);
  {
    Congruence_System donor;
    donor.insert((A - B == 1)/0); donor.insert((A + C == 4)/0);
    result.add_recycled_congruences(donor);
  }
  return result;
}
/*!
  @verifies PPL-SPEC-001148
  @verifies PPL-SPEC-001168
*/
C_Polyhedron closed_ownership_literal_segment() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron result(4, EMPTY);
  result.add_generator(point(4*A + 3*B)); result.add_generator(point(2*A + B + 2*C));
  result.add_generator(line(D));
  return result;
}
/*!
  \brief Check octagonal recycled equalities outlive donors in closed
  segment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001152
  @verifies PPL-SPEC-001216
*/
bool octagonal_recycled_equalities_outlive_donors_in_closed_segment() {
  TOctagonal_Shape result = closed_ownership_shape(2);
  // Every represented halfspace is non-strict; its finite intersection is
  // closed. This query/closure is legal before materializing constraints.
  if (!result.is_topologically_closed()) return false;
  result.topological_closure_assign();
  const TOctagonal_Shape owned(result);
  return C_Polyhedron(result.constraints()) == closed_ownership_literal_segment()
    && result == owned && result.hash_code() == owned.hash_code() && result.OK();
}
/*!
    @verifies PPL-SPEC-001148
    @verifies PPL-SPEC-001168
*/
bool octagonal_recycled_contradiction_and_assignment_keep_closed_empty_states() {
  const Variable A(0), B(1);
  TOctagonal_Shape result = closed_ownership_shape(2);
  const TOctagonal_Shape owned(result);
  {
    Congruence_System donor; donor.insert((A - B == 2)/0);
    result.add_recycled_congruences(donor);
  }
  if (!result.is_topologically_closed()) return false;
  result.topological_closure_assign();
  if (!result.is_empty()) return false;
  const TOctagonal_Shape empty(result);
  result = owned;
  return empty.is_empty() && empty.is_topologically_closed()
    && C_Polyhedron(result.constraints()) == closed_ownership_literal_segment()
    && empty.OK() && result.OK();
}
/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001152
    @verifies PPL-SPEC-001156
*/
bool octagonal_recycling_capabilities_and_degenerate_closure_lifetimes() {
  if (TOctagonal_Shape::can_recycle_constraint_systems() || TOctagonal_Shape::can_recycle_congruence_systems()) return false;
  for (dimension_type dim : {dimension_type(0), dimension_type(3)})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      TOctagonal_Shape result(dim, kind); const TOctagonal_Shape before(result);
      result.topological_closure_assign();
      result.topological_closure_assign();
      if (!result.is_topologically_closed() || result != before
          || result.hash_code() != before.hash_code() || !result.OK()) return false;
    }
  return true;
}
/*!
  \brief Check octagonal default widening preserves stable closed models and
  growth soundness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001152
  @verifies PPL-SPEC-001216
*/
bool octagonal_default_widening_preserves_stable_closed_models_and_growth_soundness() {
  const TOctagonal_Shape old = closed_ownership_shape(2), saved(old);
  TOctagonal_Shape stable(old);
  stable.widening_assign(old);
  if (stable != old || C_Polyhedron(stable.constraints()) != closed_ownership_literal_segment()) return false;
  TOctagonal_Shape growing = closed_ownership_shape(3);
  const TOctagonal_Shape before(growing);
  growing.widening_assign(old);
  // Growth soundness is required here; no unpromised precision equality is
  // imposed on the component's general widening algorithm.
  return growing.contains(before) && growing.contains(old)
    && growing.is_topologically_closed() && old == saved
    && growing.OK() && old.OK();
}
} // namespace

} // namespace

BEGIN_MAIN
  DO_TEST(inconsistent_equality_congruence_round_trip_preserves_emptiness);
  DO_TEST(explicit_empty_congruences_round_trip_preserves_dimension);
  DO_TEST(fixed_coordinate_round_trips_through_exported_congruences);
  DO_TEST(zero_dimensional_empty_congruences_preserve_emptiness);
  DO_TEST(zero_dimensional_universe_round_trips_through_congruences);
  DO_TEST(proper_congruence_refinement_retains_only_equality_information);
  DO_TEST(sum_equality_round_trips_through_refined_congruences);
  DO_TEST(signed_chain_equality_congruences);
  DO_TEST(disconnected_signed_class_congruences);
  DO_TEST(multiple_fixed_coordinate_congruences);
  DO_TEST(tight_cycle_equality_congruences);
  DO_TEST(bounded_segment_affine_congruences);
  DO_TEST(queried_class_then_fixed_congruences);
  DO_TEST(octagonal_recycled_equalities_outlive_donors_in_closed_segment);
  DO_TEST(octagonal_recycled_contradiction_and_assignment_keep_closed_empty_states);
  DO_TEST(octagonal_recycling_capabilities_and_degenerate_closure_lifetimes);
  DO_TEST(octagonal_default_widening_preserves_stable_closed_models_and_growth_soundness);
END_MAIN


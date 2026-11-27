/* Test Octagonal_Shape::constraints(): we compute the system of
   constraints of an octagon  that is defined by a system of
   constraints that contains only a trivially false constraint.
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
#include "octagonalshapevalueoracle.hh"
#include <initializer_list>

namespace {

/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
*/
bool
exporting_an_inconsistent_octagon_preserves_emptiness() {
  Variable A(0);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(0*A == 1);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Constraint_System cs = oct1.constraints();
  TOctagonal_Shape oct2(cs);

  print_constraints(oct2, "*** oct2 ***");

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
*/
bool
exporting_an_explicitly_empty_octagon_preserves_dimension() {
  TOctagonal_Shape oct1(3, EMPTY);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Constraint_System cs = oct1.constraints();
  TOctagonal_Shape oct2(cs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
*/
bool
constraint_round_trip_preserves_unary_and_binary_relations() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct1(3);
  oct1.add_constraint(x == 1);
  oct1.add_constraint(y <= 3);
  oct1.add_constraint(y - x >= 5);
  oct1.add_constraint(z + x == 2);
  oct1.add_constraint(z - y <= 7);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Constraint_System cs = oct1.constraints();
  TOctagonal_Shape oct2(cs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
*/
bool
zero_dimensional_empty_constraints_preserve_emptiness() {
  TOctagonal_Shape oct1(0, EMPTY);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Constraint_System cs = oct1.constraints();
  TOctagonal_Shape oct2(cs.space_dimension(), EMPTY);


  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
*/
bool
zero_dimensional_universe_round_trips_through_constraints() {
  TOctagonal_Shape oct1(0);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Constraint_System cs = oct1.constraints();
  TOctagonal_Shape oct2(cs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
*/
bool
positive_orthant_round_trips_through_constraints() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);

  oct1.add_constraint(A >= 0);
  oct1.add_constraint(B >= 0);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Constraint_System cs = oct1.constraints();
  TOctagonal_Shape oct2(cs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
*/
bool
fixed_coordinate_and_halfline_round_trip_through_constraints() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);

  oct1.add_constraint(A == 0);
  oct1.add_constraint(B >= 1);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Constraint_System cs = oct1.constraints();
  TOctagonal_Shape oct2(cs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
*/
bool
sum_equality_round_trips_with_a_unary_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);

  oct1.add_constraint(A + B == 0);
  oct1.add_constraint(B <= 1);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Constraint_System cs = oct1.constraints();
  TOctagonal_Shape oct2(cs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
*/
bool
difference_equality_round_trips_with_a_sum_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct1(3);

  oct1.add_constraint(A - B == 0);
  oct1.add_constraint(B <= 1);
  oct1.add_constraint(C + A <= 2);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Constraint_System cs = oct1.constraints();
  TOctagonal_Shape oct2(cs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
*/
bool
constraint_round_trip_preserves_linked_equalities_and_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct1(5);
  oct1.add_constraint(A == 1);
  oct1.add_constraint(B + C == 1);
  oct1.add_constraint(E - D == 1);
  oct1.add_constraint(A + C <= 1);
  oct1.add_constraint(B - D <= 1);
  oct1.add_constraint(E + C >= -1);
  oct1.add_constraint(A - D >= -1);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Constraint_System cs = oct1.constraints();
  TOctagonal_Shape oct2(cs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
*/
bool
difference_equality_round_trips_with_a_negative_sum_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct1(3);

  oct1.add_constraint(A - B == 0);
  oct1.add_constraint(B <= 1);
  oct1.add_constraint(-C - A <= 2);

  print_constraints(oct1, "*** oct1 ***");

  Octagonal_Shape<mpq_class> known_result(oct1);

  Constraint_System cs = oct1.constraints();
  TOctagonal_Shape oct2(cs);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001167
*/
bool
inconsistent_constant_equality_empties_the_zero_dimensional_universe() {

  TOctagonal_Shape oct1(0);
  oct1.add_constraint(Linear_Expression(1) == 0);

  TOctagonal_Shape oct2(0, EMPTY);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  Octagonal_Shape<mpq_class> known_result(oct2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  return ok;
}

/*!
    @verifies PPL-SPEC-001169
*/
bool
single_strict_refinements_close_octagonal_relations_and_ignore_nonoctagonal_ones() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(3);

  oct.refine_with_constraint(A > 0);
  oct.refine_with_constraint(B < 0);
  oct.refine_with_constraint(A + B > 1);
  oct.refine_with_constraint(A + 2*B > 1);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(A + B >= 1);

  bool ok = check_result(oct, known_result);

  print_constraints(oct, "*** oct ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001169
*/
bool
strict_constraint_system_refinement_closes_octagonal_relations() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A > 0);
  cs.insert(B < 0);
  cs.insert(A + B > 1);
  cs.insert(A + 2*B > 1);

  TOctagonal_Shape oct(3);
  oct.refine_with_constraints(cs);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(A + B >= 1);

  bool ok = check_result(oct, known_result);

  print_constraints(oct, "*** oct ***");

  return ok;
}


// Binary extraction must keep its signed indices in the stored coherent
// matrix half regardless of coefficient signs or input variable order.
/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
    @verifies PPL-SPEC-001167
    @verifies PPL-SPEC-001169
*/
bool
all_signed_octagonal_rows_round_trip_and_match_polyhedra() {
  const Variable A(0), C(2);
  for (int first_sign : {-1, 1}) {
    for (int second_sign : {-1, 1}) {
      const Linear_Expression expression = first_sign*A + second_sign*C;
      for (bool equality : {false, true}) {
        TOctagonal_Shape actual(3);
        const Constraint constraint
          = equality ? expression == 3 : expression <= 3;
        actual.add_constraint(constraint);
        C_Polyhedron expected(3);
        expected.add_constraint(constraint);
        if (!actual.OK() || C_Polyhedron(actual) != expected
            || !actual.relation_with(constraint)
                .implies(Poly_Con_Relation::is_included())) {
          return false;
        }
        TOctagonal_Shape refined(3);
        refined.refine_with_constraint(constraint);
        if (!refined.OK() || C_Polyhedron(refined) != expected) {
          return false;
        }
        const Constraint_System exported = actual.constraints();
        const TOctagonal_Shape round_trip(exported);
        if (!round_trip.OK() || round_trip != actual) {
          return false;
        }
      }
    }
  }
  // The unary case also occupies stored rows for either coefficient sign.
  for (int sign : {-1, 1}) {
    TOctagonal_Shape actual(3);
    actual.add_constraint(sign*C <= 3);
    C_Polyhedron expected(3);
    expected.add_constraint(sign*C <= 3);
    if (!actual.OK() || C_Polyhedron(actual) != expected) {
      return false;
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001154
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001168
*/
template <typename Domain>
bool
admission_matches(const Domain& actual, const NNC_Polyhedron& expected) {
  return actual.OK() && NNC_Polyhedron(actual) == expected;
}

/*!
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001168
*/
NNC_Polyhedron
admission_literal_base(dimension_type dim, Degenerate_Element kind) {
  NNC_Polyhedron literal(dim,kind);
  if (kind == UNIVERSE && dim != 0) {
    const Variable A(0), B(1);
    literal.add_constraint(A >= -2); literal.add_constraint(A <= 3);
    literal.add_constraint(B == 1);
  }
  return literal;
}

/*!
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001168
*/
template <typename Domain>
Domain
admission_base(dimension_type dim, Degenerate_Element kind) {
  Domain actual(dim,kind);
  if (kind == UNIVERSE && dim != 0) {
    const Variable A(0), B(1);
    actual.add_constraint(A >= -2); actual.add_constraint(A <= 3);
    actual.add_constraint(B == 1);
  }
  return actual;
}

/*!
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001154
    @verifies PPL-SPEC-001167
*/
bool
octagonal_constraint_system_paths_match_literal_generators() {
  const Variable A(0), B(1), C(2);
  Constraint_System source;
  source.insert(A >= -2); source.insert(A <= 3);
  source.insert(B >= -1); source.insert(B <= 4);
  source.insert(A+B <= 2); source.insert(B-A <= 1); source.insert(C == 1);
  Generator_System generators;
  generators.insert(point(-2*A-B+C)); generators.insert(point(3*A-B+C));
  generators.insert(point(A+3*B+2*C,2));
  const NNC_Polyhedron expected(generators);
  const TOctagonal_Shape constructed(source);
  TOctagonal_Shape added(3); added.add_constraints(source);
  Constraint_System recyclable(source);
  TOctagonal_Shape recycled(3); recycled.add_recycled_constraints(recyclable);
  const Constraint_System exported = added.constraints();
  const TOctagonal_Shape roundtrip(exported);
  return admission_matches(constructed,expected) && admission_matches(added,expected)
    && admission_matches(recycled,expected) && admission_matches(roundtrip,expected)
    && NNC_Polyhedron(source) == expected;
}

/*!
    @verifies PPL-SPEC-001167
*/
bool
octagonal_unsupported_constraint_forms_reject_before_empty_shortcuts() {
  const Variable A(0), B(1), C(2);
  for (Degenerate_Element kind : {EMPTY,UNIVERSE})
    for (const Constraint& unsupported : {A+2*B <= 3, A+B+C <= 1, A-2*B == 0}) {
      TOctagonal_Shape actual = admission_base<TOctagonal_Shape>(3,kind);
      const NNC_Polyhedron before = admission_literal_base(3,kind);
      bool caught = false;
      try { actual.add_constraint(unsupported); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
      actual.add_constraint(A+B <= 2);
      NNC_Polyhedron expected(before); expected.add_constraint(A+B <= 2);
      if (!admission_matches(actual,expected))
        return false;
    }
  return true;
}

/*!
    @verifies PPL-SPEC-001167
*/
bool
octagonal_strict_constants_and_nontrivial_boundaries_obey_admission() {
  const Variable A(0);
  for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    for (const Constraint& strict : {A > 0, A < 1}) {
      TOctagonal_Shape actual = admission_base<TOctagonal_Shape>(3,kind);
      const NNC_Polyhedron before = admission_literal_base(3,kind);
      bool caught = false;
      try { actual.add_constraint(strict); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
    }
    for (dimension_type dim : {0U,3U}) {
      TOctagonal_Shape tautology = admission_base<TOctagonal_Shape>(dim,kind);
      tautology.add_constraint(Linear_Expression(1) > 0);
      if (!admission_matches(tautology,admission_literal_base(dim,kind)))
        return false;
      for (const Constraint& falsehood :
           {Linear_Expression(0) > 0, Linear_Expression(-1) > 0,
            Linear_Expression(1) == 0}) {
        TOctagonal_Shape actual = admission_base<TOctagonal_Shape>(dim,kind);
        actual.add_constraint(falsehood);
        if (!admission_matches(actual,NNC_Polyhedron(dim,EMPTY)))
          return false;
      }
    }
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001168
*/
bool
octagonal_proper_congruences_require_truth_or_inconsistency() {
  const Variable A(0), B(1);
  for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    TOctagonal_Shape actual(3,kind);
    actual.add_congruence((Linear_Expression(6) %= 0)/3);
    if (!admission_matches(actual,NNC_Polyhedron(3,kind)))
      return false;
    bool caught = false;
    try { actual.add_congruence((A %= 0)/3); }
    catch (const std::invalid_argument&) { caught = true; }
    if (!caught || !admission_matches(actual,NNC_Polyhedron(3,kind)))
      return false;
    actual.add_congruence((A %= 1)/0);
    actual.add_congruence((A+B %= 3)/0);
    NNC_Polyhedron expected(3,kind);
    expected.add_constraint(A == 1); expected.add_constraint(B == 2);
    if (!admission_matches(actual,expected))
      return false;
    actual.add_congruence((Linear_Expression(1) %= 0)/2);
    if (!admission_matches(actual,NNC_Polyhedron(3,EMPTY)))
      return false;
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001167
    @verifies PPL-SPEC-001168
*/
bool
octagonal_dimension_guards_check_oversized_constants_and_visible_rows() {
  for (dimension_type dim : {0U,3U})
    for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
      TOctagonal_Shape actual = admission_base<TOctagonal_Shape>(dim,kind);
      const NNC_Polyhedron before = admission_literal_base(dim,kind);
      Constraint oversized = Linear_Expression(0) >= 0;
      oversized.set_space_dimension(dim+1);
      bool caught = false;
      try { actual.add_constraint(oversized); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
      Congruence large = (Linear_Expression(0) %= 0)/3;
      large.set_space_dimension(dim+1);
      caught = false;
      try { actual.add_congruence(large); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
      const Constraint_System visible(Variable(dim) >= 0);
      caught = false;
      try { actual.add_constraints(visible); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
      actual.add_constraint(Linear_Expression(0) >= 0);
      if (!admission_matches(actual,before))
        return false;
    }
  return true;
}

} // namespace


namespace {

/*!
  @verifies PPL-SPEC-001169
  @verifies PPL-SPEC-001170
*/
template <typename Domain>
bool
refinement_literal_matches(const Domain& actual, const C_Polyhedron& expected) {
  return actual.OK() && C_Polyhedron(actual) == expected;
}

/*!
  @verifies PPL-SPEC-001169
  @verifies PPL-SPEC-001170
*/
template <typename Domain>
Domain
refinement_truth_base(dimension_type dim, Degenerate_Element kind) {
  Domain actual(dim, kind);
  if (dim != 0 && kind == UNIVERSE) {
    actual.add_constraint(Variable(1) == -3);
  }
  return actual;
}

/*!
  @verifies PPL-SPEC-001169
  @verifies PPL-SPEC-001170
*/
C_Polyhedron
refinement_truth_literal(dimension_type dim, Degenerate_Element kind) {
  C_Polyhedron expected(dim, kind);
  if (dim != 0 && kind == UNIVERSE) {
    expected.add_constraint(Variable(1) == -3);
  }
  return expected;
}

/*!
    @verifies PPL-SPEC-001169
*/
bool
constant_equality_refinement_obeys_zero_and_nonzero_truth() {
  for (dimension_type dim : {0U, 3U})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE})
      for (bool warm : {false, true})
        for (int term : {-7, 0, 7}) {
          TOctagonal_Shape actual = refinement_truth_base<TOctagonal_Shape>(dim, kind);
          if (warm) (void) actual.is_empty();
          actual.refine_with_constraint(Linear_Expression(term) == 0);
          const C_Polyhedron expected
            = refinement_truth_literal(dim, term == 0 ? kind : EMPTY);
          if (!refinement_literal_matches(actual, expected)) return false;
        }
  return true;
}

/*!
    @verifies PPL-SPEC-001169
*/
bool
constant_nonstrict_refinement_obeys_negative_zero_and_positive_truth() {
  for (dimension_type dim : {0U, 3U})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE})
      for (bool warm : {false, true})
        for (int term : {-7, 0, 7}) {
          TOctagonal_Shape actual = refinement_truth_base<TOctagonal_Shape>(dim, kind);
          if (warm) (void) actual.is_empty();
          actual.refine_with_constraint(Linear_Expression(term) >= 0);
          const C_Polyhedron expected
            = refinement_truth_literal(dim, term >= 0 ? kind : EMPTY);
          if (!refinement_literal_matches(actual, expected)) return false;
        }
  return true;
}

/*!
    @verifies PPL-SPEC-001169
*/
bool
constant_strict_refinement_obeys_negative_zero_and_positive_truth() {
  for (dimension_type dim : {0U, 3U})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE})
      for (bool warm : {false, true})
        for (int term : {-7, 0, 7}) {
          TOctagonal_Shape actual = refinement_truth_base<TOctagonal_Shape>(dim, kind);
          if (warm) (void) actual.is_empty();
          actual.refine_with_constraint(Linear_Expression(term) > 0);
          const C_Polyhedron expected
            = refinement_truth_literal(dim, term > 0 ? kind : EMPTY);
          if (!refinement_literal_matches(actual, expected)) return false;
        }
  return true;
}

/*!
    @verifies PPL-SPEC-001169
*/
bool
scaled_difference_equalities_refine_both_orientations_after_closure() {
  const Variable A(0), B(2), untouched(1);
  for (int sign : {-1, 1})
    for (int scale : {1, 3})
      for (bool warm : {false, true})
        for (bool first_upper : {false, true}) {
          const Linear_Expression expression = sign*(A-B);
          TOctagonal_Shape actual(3);
          actual.add_constraint(untouched == -3);
          actual.add_constraint(first_upper ? expression <= 3 : expression >= 3);
          if (warm) (void) actual.is_empty();
          C_Polyhedron expected(3);
          expected.add_constraint(untouched == -3);
          expected.add_constraint(expression == 3);
          for (unsigned repeat = 0; repeat != 3; ++repeat) {
            actual.refine_with_constraint(scale*expression == 3*scale);
            if (!refinement_literal_matches(actual, expected)) return false;
          }
        }
  return true;
}

} // namespace

namespace {

/*!
    @verifies PPL-SPEC-001169
*/
bool
unary_equality_refinement_completes_only_the_missing_orientation() {
  const Variable target(2), untouched(1);
  for (int sign : {-1, 1})
    for (int scale : {1, 3})
      for (bool warm : {false, true})
        for (bool first_upper : {false, true}) {
          const Linear_Expression expression = sign*target;
          TOctagonal_Shape actual(3);
          actual.add_constraint(untouched == -3);
          actual.add_constraint(first_upper ? expression <= 3 : expression >= 3);
          if (warm) (void) actual.is_empty();
          C_Polyhedron expected(3);
          expected.add_constraint(untouched == -3);
          expected.add_constraint(expression == 3);
          for (unsigned repeat = 0; repeat != 3; ++repeat) {
            actual.refine_with_constraint(scale*expression == 3*scale);
            if (!refinement_literal_matches(actual, expected)) return false;
          }
        }
  return true;
}

/*!
    @verifies PPL-SPEC-001169
*/
bool
incompatible_equality_refinements_preserve_bottom_and_dimension() {
  const Variable A(0), B(2), untouched(1);
  for (int sign : {-1, 1})
    for (bool warm : {false, true}) {
      TOctagonal_Shape actual(3);
      actual.add_constraint(untouched == -3);
      actual.add_constraint(sign*(A-B) == 3);
      if (warm) (void) actual.is_empty();
      actual.refine_with_constraint(2*sign*(A-B) == 4);
      if (!refinement_literal_matches(actual, C_Polyhedron(3, EMPTY)))
        return false;
      actual.refine_with_constraint(A == 9);
      if (!refinement_literal_matches(actual, C_Polyhedron(3, EMPTY)))
        return false;
    }
  return true;
}

/*!
    @verifies PPL-SPEC-001169
*/
bool
bulk_constraint_refinement_matches_closed_literals_and_owns_its_rows() {
  const Variable A(0), B(2), untouched(1);
  for (bool warm : {false, true})
    for (bool with_ignored : {false, true}) {
      TOctagonal_Shape actual(3);
      actual.add_constraint(untouched == -3);
      if (warm) (void) actual.is_empty();
      Constraint_System source;
      source.insert(A > -2); source.insert(A < 4);
      source.insert(B >= -1); source.insert((A+B) <= 3);
      if (with_ignored) source.insert((A+2*B) == 11);
      source.insert(Linear_Expression(7) > 0);
      actual.refine_with_constraints(source);
      C_Polyhedron expected(3);
      expected.add_constraint(untouched == -3);
      expected.add_constraint(A >= -2); expected.add_constraint(A <= 4);
      expected.add_constraint(B >= -1); expected.add_constraint((A+B) <= 3);
      if (!refinement_literal_matches(actual, expected)) return false;
      source.insert(Linear_Expression(0) > 0);
      source.set_space_dimension(7);
      if (!refinement_literal_matches(actual, expected)) return false;
    }
  return true;
}

/*!
    @verifies PPL-SPEC-001170
*/
bool
proper_congruence_refinement_ignores_periodicity_but_detects_false_constants() {
  const Variable A(0), B(2);
  for (dimension_type dim : {0U, 3U})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE})
      for (bool warm : {false, true}) {
        TOctagonal_Shape actual = refinement_truth_base<TOctagonal_Shape>(dim, kind);
        const C_Polyhedron expected = refinement_truth_literal(dim, kind);
        if (warm) (void) actual.is_empty();
        actual.refine_with_congruence((Linear_Expression(6) %= 0)/3);
        if (!refinement_literal_matches(actual, expected)) return false;
        if (dim != 0) {
          actual.refine_with_congruence((A %= 1)/3);
          actual.refine_with_congruence((A+2*B %= 2)/5);
          if (!refinement_literal_matches(actual, expected)) return false;
        }
        actual.refine_with_congruence((Linear_Expression(1) %= 0)/2);
        if (!refinement_literal_matches(actual, C_Polyhedron(dim, EMPTY)))
          return false;
      }
  return true;
}

/*!
    @verifies PPL-SPEC-001170
*/
bool
zero_modulus_refinement_keeps_supported_equalities_and_ignores_other_forms() {
  const Variable A(0), B(2), untouched(1);
  for (int sign : {-1, 1})
    for (int scale : {1, 3})
      for (bool warm : {false, true}) {
        TOctagonal_Shape actual(3);
        actual.add_constraint(untouched == -3);
        if (warm) (void) actual.is_empty();
        C_Polyhedron expected(3); expected.add_constraint(untouched == -3);
        actual.refine_with_congruence(((A+2*B) %= 11)/0);
        if (!refinement_literal_matches(actual, expected)) return false;
        actual.refine_with_congruence((scale*sign*(A+B) %= 3*scale)/0);
        expected.add_constraint(sign*(A+B) == 3);
        if (!refinement_literal_matches(actual, expected)) return false;
        actual.refine_with_congruence((2*scale*sign*(A+B) %= 6*scale)/0);
        if (!refinement_literal_matches(actual, expected)) return false;
      }
  return true;
}

/*!
    @verifies PPL-SPEC-001170
*/
bool
bulk_congruence_refinement_retains_owned_equalities_and_stops_at_bottom() {
  const Variable A(0), B(2), untouched(1);
  for (bool warm : {false, true})
    for (bool contradictory : {false, true}) {
      TOctagonal_Shape actual(3);
      actual.add_constraint(untouched == -3);
      if (warm) (void) actual.is_empty();
      Congruence_System source;
      source.insert((A %= 1)/3);
      source.insert(((A+2*B) %= 11)/0);
      source.insert(((A+B) %= 3)/0);
      source.insert((Linear_Expression(6) %= 0)/3);
      if (contradictory) source.insert((Linear_Expression(1) %= 0)/2);
      actual.refine_with_congruences(source);
      C_Polyhedron expected(3, contradictory ? EMPTY : UNIVERSE);
      expected.add_constraint(untouched == -3);
      expected.add_constraint((A+B) == 3);
      if (!refinement_literal_matches(actual, expected)) return false;
      source.insert((A %= 17)/0);
      if (!refinement_literal_matches(actual, expected)) return false;
      if (contradictory) {
        actual.refine_with_congruences(source);
        if (!refinement_literal_matches(actual, expected)) return false;
      }
    }
  return true;
}

/*!
    @verifies PPL-SPEC-001169
    @verifies PPL-SPEC-001170
*/
bool
refinement_dimension_errors_precede_empty_shortcuts_and_allow_recovery() {
  for (dimension_type dim : {0U, 3U})
    for (Degenerate_Element kind : {EMPTY, UNIVERSE})
      for (bool warm : {false, true}) {
        TOctagonal_Shape actual = refinement_truth_base<TOctagonal_Shape>(dim, kind);
        const C_Polyhedron before = refinement_truth_literal(dim, kind);
        if (warm) (void) actual.is_empty();
        Constraint row = Linear_Expression(0) >= 0;
        row.set_space_dimension(dim+1);
        Congruence congruence = (Linear_Expression(0) %= 0)/3;
        congruence.set_space_dimension(dim+1);
        Constraint_System rows(Variable(dim) >= 0);
        Congruence_System congruences((Variable(dim) %= 0)/3);
        for (unsigned entry = 0; entry != 4; ++entry) {
          bool caught = false;
          try {
            switch (entry) {
            case 0: actual.refine_with_constraint(row); break;
            case 1: actual.refine_with_constraints(rows); break;
            case 2: actual.refine_with_congruence(congruence); break;
            default: actual.refine_with_congruences(congruences); break;
            }
          }
          catch (const std::invalid_argument&) { caught = true; }
          if (!caught || !refinement_literal_matches(actual, before)) return false;
        }
        C_Polyhedron expected(before);
        if (dim != 0) {
          actual.refine_with_constraint(Variable(0) == 2);
          expected.add_constraint(Variable(0) == 2);
        }
        else actual.refine_with_constraint(Linear_Expression(0) == 0);
        if (!refinement_literal_matches(actual, expected)) return false;
      }
  return true;
}

/*!
    @verifies PPL-SPEC-001169
    @verifies PPL-SPEC-001170
*/
bool
empty_bulk_refinements_preserve_geometry_across_closure_and_copy_histories() {
  const Variable A(0), B(2), untouched(1);
  for (Degenerate_Element kind : {EMPTY, UNIVERSE})
    for (bool warm : {false, true}) {
      TOctagonal_Shape source(3, kind);
      source.add_constraint(untouched == -3);
      source.add_constraint((A+B) <= 3);
      if (warm) (void) source.is_empty();
      TOctagonal_Shape actual(source);
      C_Polyhedron expected(3, kind);
      expected.add_constraint(untouched == -3);
      expected.add_constraint((A+B) <= 3);
      Constraint_System rows; rows.set_space_dimension(3);
      Congruence_System congruences; congruences.set_space_dimension(3);
      actual.refine_with_constraints(rows);
      actual.refine_with_congruences(congruences);
      if (!refinement_literal_matches(actual, expected)) return false;
      source.refine_with_constraint(Linear_Expression(0) > 0);
      if (!refinement_literal_matches(actual, expected)) return false;
      actual.refine_with_constraint((A+B) <= 4);
      if (!refinement_literal_matches(actual, expected)) return false;
    }
  return true;
}

/*!
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001169
*/
bool
unary_constraint_bounds_use_the_matrix_range() {
  namespace V = Octagonal_Shape_Value_Oracle;
  using Octagon = Octagonal_Shape<int64_t>;
  const auto matches = [](const Octagon& value, int lo, int hi) {
    const auto observed = V::observe(value);
    const auto range = V::range(1, observed.rows, {{1}, 0, 1});
    return value.OK() && !range.empty
      && !range.axis.lower_infinite && range.axis.lower == lo
      && !range.axis.upper_infinite && range.axis.upper == hi;
  };

  const Variable x(0);
  const Constraint equality = x == 70;
  Octagon added(1), refined(1), inequalities(1);
  added.add_constraint(equality);
  refined.refine_with_constraint(equality);
  inequalities.add_constraint(x >= 70);
  inequalities.add_constraint(x <= 72);
  Constraint_System rows;
  rows.insert(equality);
  return matches(added, 70, 70) && matches(refined, 70, 70)
    && matches(inequalities, 70, 72) && matches(Octagon(rows), 70, 70);
}

} // namespace

BEGIN_MAIN
  DO_TEST(exporting_an_inconsistent_octagon_preserves_emptiness);
  DO_TEST(exporting_an_explicitly_empty_octagon_preserves_dimension);
  DO_TEST(constraint_round_trip_preserves_unary_and_binary_relations);
  DO_TEST(zero_dimensional_empty_constraints_preserve_emptiness);
  DO_TEST(zero_dimensional_universe_round_trips_through_constraints);
  DO_TEST(positive_orthant_round_trips_through_constraints);
  DO_TEST(fixed_coordinate_and_halfline_round_trip_through_constraints);
  DO_TEST(sum_equality_round_trips_with_a_unary_bound);
  DO_TEST(difference_equality_round_trips_with_a_sum_bound);
  DO_TEST(constraint_round_trip_preserves_linked_equalities_and_bounds);
  DO_TEST(difference_equality_round_trips_with_a_negative_sum_bound);
  DO_TEST(inconsistent_constant_equality_empties_the_zero_dimensional_universe);
  DO_TEST(single_strict_refinements_close_octagonal_relations_and_ignore_nonoctagonal_ones);
  DO_TEST(strict_constraint_system_refinement_closes_octagonal_relations);
  DO_TEST(all_signed_octagonal_rows_round_trip_and_match_polyhedra);
  DO_TEST(octagonal_constraint_system_paths_match_literal_generators);
  DO_TEST(octagonal_unsupported_constraint_forms_reject_before_empty_shortcuts);
  DO_TEST(octagonal_strict_constants_and_nontrivial_boundaries_obey_admission);
  DO_TEST(octagonal_proper_congruences_require_truth_or_inconsistency);
  DO_TEST(octagonal_dimension_guards_check_oversized_constants_and_visible_rows);
  DO_TEST(constant_equality_refinement_obeys_zero_and_nonzero_truth);
  DO_TEST(constant_nonstrict_refinement_obeys_negative_zero_and_positive_truth);
  DO_TEST(constant_strict_refinement_obeys_negative_zero_and_positive_truth);
  DO_TEST(scaled_difference_equalities_refine_both_orientations_after_closure);
  DO_TEST(unary_equality_refinement_completes_only_the_missing_orientation);
  DO_TEST(incompatible_equality_refinements_preserve_bottom_and_dimension);
  DO_TEST(bulk_constraint_refinement_matches_closed_literals_and_owns_its_rows);
  DO_TEST(proper_congruence_refinement_ignores_periodicity_but_detects_false_constants);
  DO_TEST(zero_modulus_refinement_keeps_supported_equalities_and_ignores_other_forms);
  DO_TEST(bulk_congruence_refinement_retains_owned_equalities_and_stops_at_bottom);
  DO_TEST(refinement_dimension_errors_precede_empty_shortcuts_and_allow_recovery);
  DO_TEST(empty_bulk_refinements_preserve_geometry_across_closure_and_copy_histories);
  DO_TEST(unary_constraint_bounds_use_the_matrix_range);
END_MAIN


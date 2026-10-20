/* Test Octagonal_Shape::constraints(): we compute the system of
   constraints of an octagon  that is defined by a system of
   constraints that contains only a trivially false constraint.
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
#include <initializer_list>

namespace {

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


template <typename Domain>
bool
admission_matches(const Domain& actual, const NNC_Polyhedron& expected) {
  return actual.OK() && NNC_Polyhedron(actual) == expected;
}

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
END_MAIN


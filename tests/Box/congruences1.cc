/* Test Box::Box(const Congruence_System&).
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
#include <initializer_list>

namespace {

/*!
  \brief Universe Box constructed from empty congruences
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001045
*/
bool
empty_congruence_system_constructs_zero_dimensional_universe() {
  Congruence_System cgs;
  TBox box(cgs);

  Rational_Box known_result(0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

/*!
  \brief Box constructed from empty congruences and add_congruences()
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001045
*/
bool
tautological_congruence_preserves_ambient_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Congruence_System cgs;
  cgs.insert(0*D %= 0);
  TBox box(cgs);

  Rational_Box known_result(4);
  known_result.add_congruences(cgs);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

/*!
  \brief Box constructed from non-empty congruences
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001045
*/
bool
equality_congruence_fixes_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((C %= 7) / 0);

  TBox box(cgs);

  Rational_Box known_result(3);
  known_result.add_constraint(C == 7);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

/*!
  \brief add_recycled_congruences()
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001017
  @verifies PPL-SPEC-001019
*/
bool
recycled_congruence_fixes_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 7) / 0);

  TBox box(3);
  box.add_recycled_congruences(cgs);
  bool ok = !box.is_empty();

  Rational_Box known_result(3);
  known_result.add_constraint(A == 7);

  ok = ok && check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

// Box constructed from non-empty congruences; congruences().
/*! @verifies PPL-SPEC-001031 */
bool
fixed_coordinate_congruences_roundtrip() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A + 0*C %= 7) / 0);

  TBox box(cgs);

  TBox box1(box.congruences());

  Rational_Box known_result(3);
  known_result.add_constraint(A == 7);

  bool ok = check_result(box1, known_result);

  print_constraints(box, "*** box ***");
  print_constraints(box1, "*** box1(box.congruences()) ***");

  return ok;
}

/*!
  \brief Box constructed from non-empty congruences.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001017
  @verifies PPL-SPEC-001019
*/
bool
relational_equality_contradiction_is_detected_during_refinement() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 7) / 0);
  cgs.insert((B %= 3) / 0);
  // This inconsistent equality is not ignored when refining.
  cgs.insert((A + B %= 0) / 0);
  cgs.insert(C %= 7);

  TBox box(cgs.space_dimension(), UNIVERSE);
  box.refine_with_congruences(cgs);

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

/*!
  \brief add_congruences() for inconsistent equality congruences
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001017
  @verifies PPL-SPEC-001019
*/
bool
contradictory_equality_system_makes_box_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 7) / 0);
  cgs.insert((B %= 3) / 0);
  cgs.insert((A %= 0) / 0);

  TBox box(3);
  box.add_congruences(cgs);
  bool ok = box.is_empty();

  Rational_Box known_result(3, EMPTY);

  ok = ok && check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

/*!
  \brief add_congruence()
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001017
  @verifies PPL-SPEC-001019
*/
bool
successive_inconsistent_equalities_make_box_empty() {
  Variable A(0);

  TBox box(1);
  box.add_congruence((A %= 7) / 0);
  bool ok = !box.is_empty();
  box.add_congruence((A %= 2) / 0);
  ok = ok && box.is_empty();

  Rational_Box known_result(1, EMPTY);

  ok = ok && check_result(box, known_result);

  print_constraints(box, "*** box ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

// Non-empty Box; minimized_congruences().
/*! @verifies PPL-SPEC-001031 */
bool
minimized_congruences_preserve_fixed_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 7) / 0);
  cgs.insert((C %= 3) / 0);

  TBox box(cgs);
  TBox box1(box.minimized_congruences());

  Rational_Box known_result(3);
  known_result.add_constraint(A == 7);
  known_result.add_constraint(C == 3);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1(box.congruences()) ***");

  return ok;
}

// Empty Box; minimized_congruences().
/*! @verifies PPL-SPEC-001031 */
bool
minimized_congruences_preserve_emptiness() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 7) / 0);
  cgs.insert((B %= 3) / 0);
  cgs.insert((A %= 0) / 0);

  TBox box(3);
  box.add_congruences(cgs);

  TBox box1(box.minimized_congruences());

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1(box.congruences()) ***");

  return ok;
}

// Zero dimension universe; congruences()
/*! @verifies PPL-SPEC-001031 */
bool
zero_dimensional_universe_congruences_roundtrip() {
  TBox box(0);
  TBox box1(box.congruences());

  Rational_Box known_result(0);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1(box.congruences()) ***");

  return ok;
}

// Zero dimension empty; congruences()
/*! @verifies PPL-SPEC-001031 */
bool
zero_dimensional_empty_congruences_roundtrip() {
  TBox box(0, EMPTY);
  TBox box1(box.congruences());

  Rational_Box known_result(0, EMPTY);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1(box.congruences()) ***");

  return ok;
}

/*!
  \brief Check box congruence dimension guards.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001017
*/
bool
reject_high_dimensional_relational_congruence() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box1(2);

  try {
    box1.add_congruence((x %= 0) / 0);
    // This is an invalid use of method
    // Box::add_congruence: it is illegal
    // to add a congruence with bigger dimension.
    box1.add_congruence(y - x + z %= 0);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check box congruence dimension guards.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001017
*/
bool
reject_dimension_incompatible_congruence_system() {
  Variable x(0);
  Variable y(1);

  TBox box(1);

  try {
    // This is an invalid use of the method
    // Box::add_congruences(cs): it is illegal to
    // add a system of congruences that is dimensional incompatible
    // with the box.
    Congruence_System cgs;
    cgs.insert(x - y %= 0);
    box.add_congruences(cgs);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check box congruence dimension guards.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001017
*/
bool
reject_out_of_space_equality_congruence() {
  Variable y(1);

  TBox box(1);

  try {
    // This is an invalid use of the method
    // Box::add_congruence(c): it is illegal to insert a
    // congruence that contains a variable that is not in the space
    // of the box.
    box.add_congruence((y %= 0) / 0);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}


/*!
  \brief Check box congruence admission and exact equality construction.
  \tparam Domain Interval or geometric-domain type selected for the reference
    comparison.
  \param actual Observed value to compare with the independent expectation.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001017
  @verifies PPL-SPEC-001045
*/
template <typename Domain>
bool
admission_matches(const Domain& actual, const NNC_Polyhedron& expected) {
  return actual.OK() && NNC_Polyhedron(actual) == expected;
}

/*!
  \brief Check box congruence admission and exact equality construction.
  \param dim Ambient dimension of the independent geometric model.
  \param kind Selected finite or special value class.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001017
  @verifies PPL-SPEC-001045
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
  \brief Check box congruence admission and exact equality construction.
  \tparam Domain Interval or geometric-domain type selected for the reference
    comparison.
  \param dim Ambient dimension of the independent geometric model.
  \param kind Selected finite or special value class.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001017
  @verifies PPL-SPEC-001045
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
  \brief Check box congruence admission and exact equality construction.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001017
  @verifies PPL-SPEC-001045
*/
bool
box_trivial_proper_congruences_distinguish_truth_and_contradiction() {
  for (dimension_type dim : {0U,3U})
    for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
      for (const Congruence& tautology :
           {(Linear_Expression(0) %= 0)/3, (Linear_Expression(6) %= 0)/3}) {
        TBox actual = admission_base<TBox>(dim,kind);
        actual.add_congruence(tautology);
        if (!admission_matches(actual,admission_literal_base(dim,kind)))
          return false;
      }
      for (const Congruence& contradiction :
           {(Linear_Expression(1) %= 0)/2, (Linear_Expression(1) %= 0)/0}) {
        TBox actual = admission_base<TBox>(dim,kind);
        actual.add_congruence(contradiction);
        if (!admission_matches(actual,NNC_Polyhedron(dim,EMPTY)))
          return false;
      }
    }
  return true;
}

/*!
  \brief Check box congruence admission and exact equality construction.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001017
  @verifies PPL-SPEC-001045
*/
bool
box_congruence_admission_rejects_noninterval_forms_and_recovers() {
  const Variable A(0), B(1);
  for (Degenerate_Element kind : {EMPTY,UNIVERSE})
    for (const Congruence& unsupported : {(A %= 0)/2, (A-B %= 1)/0}) {
      const Congruence_System source(unsupported);
      bool constructor_caught = false;
      try { const TBox constructed(source); }
      catch (const std::invalid_argument&) { constructor_caught = true; }
      if (!constructor_caught)
        return false;
      Congruence_System recyclable(source);
      constructor_caught = false;
      try { const TBox constructed(std::move(recyclable)); }
      catch (const std::invalid_argument&) { constructor_caught = true; }
      if (!constructor_caught)
        return false;
      TBox actual = admission_base<TBox>(3,kind);
      const NNC_Polyhedron before = admission_literal_base(3,kind);
      bool caught = false;
      try { actual.add_congruence(unsupported); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
      actual.add_congruence((2*A %= 1)/0);
      NNC_Polyhedron expected(before); expected.add_constraint(2*A == 1);
      if (!admission_matches(actual,expected))
        return false;
    }
  return true;
}

/*!
  \brief Check box congruence admission and exact equality construction.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001017
  @verifies PPL-SPEC-001045
*/
bool
box_congruence_constructors_and_recycling_keep_literal_equalities() {
  const Variable A(0), B(1);
  for (bool reverse : {false,true}) {
    Congruence_System source;
    source.set_space_dimension(4);
    if (reverse) { source.insert((2*B %= -3)/0); source.insert((2*A %= 1)/0); }
    else { source.insert((2*A %= 1)/0); source.insert((2*B %= -3)/0); }
    source.insert((Linear_Expression(0) %= 0)/3);
    NNC_Polyhedron expected(4);
    expected.add_constraint(2*A == 1); expected.add_constraint(2*B == -3);
    const TBox constructed(source);
    TBox added(4); added.add_congruences(source);
    Congruence_System recyclable(source);
    TBox recycled(std::move(recyclable));
    Congruence_System reusable(source);
    TBox recycled_added(4); recycled_added.add_recycled_congruences(reusable);
    if (!admission_matches(constructed,expected) || !admission_matches(added,expected)
        || !admission_matches(recycled,expected)
        || !admission_matches(recycled_added,expected))
      return false;
  }
  return true;
}

/*!
  \brief Check box congruence admission and exact equality construction.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001017
  @verifies PPL-SPEC-001045
*/
bool
box_congruence_systems_check_unsupported_rows_even_if_empty() {
  const Variable A(0), B(1);
  for (bool reverse : {false,true}) {
    Congruence_System source;
    source.set_space_dimension(3);
    if (reverse) {
      source.insert((A-B %= 1)/0); source.insert((Linear_Expression(1) %= 0)/0);
    }
    else {
      source.insert((Linear_Expression(1) %= 0)/0); source.insert((A-B %= 1)/0);
    }
    bool caught = false;
    try { const TBox constructed(source); }
    catch (const std::invalid_argument&) { caught = true; }
    if (!caught)
      return false;
    for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
      caught = false;
      try { TBox destination(3,kind); destination.add_congruences(source); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught)
        return false;
      // A failed batch may have partially changed its destination; do not
      // inspect that object or any recycled input after the exception.
    }
  }
  return true;
}

/*!
  \brief Check congruence-built box dimensions and independent donor
    lifetimes.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001045
  @verifies PPL-SPEC-001017
*/
bool
box_congruence_dimensions_check_constants_and_preserve_ambient_space() {
  for (dimension_type dim : {0U,3U})
    for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
      Congruence oversized = (Linear_Expression(0) %= 0)/3;
      oversized.set_space_dimension(dim+1);
      TBox actual = admission_base<TBox>(dim,kind);
      const NNC_Polyhedron before = admission_literal_base(dim,kind);
      bool caught = false;
      try { actual.add_congruence(oversized); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
      Congruence_System empty_rows;
      empty_rows.set_space_dimension(dim+1);
      caught = false;
      try { actual.add_congruences(empty_rows); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
      const TBox constructed(empty_rows);
      if (!admission_matches(constructed,NNC_Polyhedron(dim+1)))
        return false;
    }
  return true;
}


/*!
  \brief Check congruence-built box dimensions and independent donor
    lifetimes.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001045
  @verifies PPL-SPEC-001017
*/
bool recycled_box_equalities_outlive_mutable_donor_and_keep_free_axis() {
  const Variable A(0), B(1);
  TBox result(3);
  result.add_constraint(A >= 0); result.add_constraint(A <= 5);
  {
    Congruence_System donor;
    donor.insert((A == 2)/0); donor.insert((B == -3)/0);
    result.add_recycled_congruences(donor);
    // The consuming API promises only safe donor destruction afterwards.
  }
  NNC_Polyhedron expected(3);
  expected.add_constraint(A == 2); expected.add_constraint(B == -3);
  return NNC_Polyhedron(result.constraints()) == expected
    && result.bounds_from_above(A) && !result.bounds_from_above(Variable(2))
    && result.is_topologically_closed() && result.OK();
}
/*!
  \brief Check congruence-built box dimensions and independent donor
    lifetimes.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001045
  @verifies PPL-SPEC-001017
*/
bool recycled_box_contradiction_is_closed_empty_and_copy_stable() {
  const Variable A(0);
  TBox result(3); result.add_constraint(A == 2);
  const TBox saved(result);
  {
    Congruence_System donor; donor.insert((A == 3)/0);
    result.add_recycled_congruences(donor);
  }
  if (!result.is_empty() || !result.is_topologically_closed() || result == saved) return false;
  result.topological_closure_assign();
  const TBox empty_copy(result);
  result = saved;
  return empty_copy.is_empty() && empty_copy.OK() && result == saved
    && result.hash_code() == saved.hash_code() && result.OK();
}
/*!
  \brief Check recycled descriptor construction owns its resulting box value.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001045
*/
bool recycled_box_constraint_donors_keep_literal_open_and_closed_bounds() {
  const Variable A(0), B(1);
  TBox result(3);
  {
    Constraint_System donor;
    donor.insert(A > -2); donor.insert(A <= 3);
    donor.insert(B >= 1); donor.insert(B < 5);
    result.add_recycled_constraints(donor);
  }
  NNC_Polyhedron open(3);
  open.add_constraint(A > -2); open.add_constraint(A <= 3);
  open.add_constraint(B >= 1); open.add_constraint(B < 5);
  if (NNC_Polyhedron(result.constraints()) != open || result.is_topologically_closed()) return false;
  const TBox unchanged(result);
  result.topological_closure_assign();
  NNC_Polyhedron closed(3);
  closed.add_constraint(A >= -2); closed.add_constraint(A <= 3);
  closed.add_constraint(B >= 1); closed.add_constraint(B <= 5);
  return NNC_Polyhedron(result.constraints()) == closed && result.is_topologically_closed()
    && NNC_Polyhedron(unchanged.constraints()) == open && unchanged.OK() && result.OK();
}
/*!
  \brief Check recycled descriptor construction owns its resulting box value.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001045
*/
bool box_recycling_capabilities_support_independent_donor_lifetimes() {
  const Variable A(0), B(1);
  if (TBox::can_recycle_constraint_systems() || TBox::can_recycle_congruence_systems()) return false;
  TBox result(3);
  {
    Constraint_System donor; donor.insert(A >= -2); donor.insert(A <= 3);
    result.add_recycled_constraints(donor);
  }
  {
    Congruence_System donor; donor.insert((B == 4)/0);
    result.add_recycled_congruences(donor);
  }
  const TBox owned(result);
  NNC_Polyhedron expected(3);
  expected.add_constraint(A >= -2); expected.add_constraint(A <= 3); expected.add_constraint(B == 4);
  result.unconstrain(B);
  return NNC_Polyhedron(owned.constraints()) == expected
    && owned.bounds_from_above(B) && !result.bounds_from_above(B)
    && owned.hash_code() == TBox(owned).hash_code() && owned.OK() && result.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_congruence_system_constructs_zero_dimensional_universe);
  DO_TEST(tautological_congruence_preserves_ambient_dimension);
  DO_TEST(equality_congruence_fixes_coordinate);
  DO_TEST(recycled_congruence_fixes_coordinate);
  DO_TEST(fixed_coordinate_congruences_roundtrip);
  DO_TEST(relational_equality_contradiction_is_detected_during_refinement);
  DO_TEST(contradictory_equality_system_makes_box_empty);
  DO_TEST(successive_inconsistent_equalities_make_box_empty);
  DO_TEST(minimized_congruences_preserve_fixed_coordinates);
  DO_TEST(minimized_congruences_preserve_emptiness);
  DO_TEST(zero_dimensional_universe_congruences_roundtrip);
  DO_TEST(zero_dimensional_empty_congruences_roundtrip);
  DO_TEST(reject_high_dimensional_relational_congruence);
  DO_TEST(reject_dimension_incompatible_congruence_system);
  DO_TEST(reject_out_of_space_equality_congruence);
  DO_TEST(box_trivial_proper_congruences_distinguish_truth_and_contradiction);
  DO_TEST(box_congruence_admission_rejects_noninterval_forms_and_recovers);
  DO_TEST(box_congruence_constructors_and_recycling_keep_literal_equalities);
  DO_TEST(box_congruence_systems_check_unsupported_rows_even_if_empty);
  DO_TEST(box_congruence_dimensions_check_constants_and_preserve_ambient_space);
  DO_TEST(recycled_box_equalities_outlive_mutable_donor_and_keep_free_axis);
  DO_TEST(recycled_box_contradiction_is_closed_empty_and_copy_stable);
  DO_TEST(recycled_box_constraint_donors_keep_literal_open_and_closed_bounds);
  DO_TEST(box_recycling_capabilities_support_independent_donor_lifetimes);
END_MAIN

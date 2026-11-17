/* Test BD_Shape::add_constraints().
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
#include <initializer_list>

namespace {

/*! @verifies PPL-SPEC-001090 */
bool
add_unary_and_equality_constraints() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B == 5);

  TBD_Shape bds(2);
  bds.add_constraints(cs);

  print_constraints(bds, "*** bds.add_constraints(cs) ***");

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B == 5);
  known_result.add_constraint(B - A <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*! @verifies PPL-SPEC-001090 */
bool
reject_strict_inequality() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);

  try {
    // This is an invalid use of method
    // BD_Shape::add_constraint: it is illegal
    // to add a strict inequality.
    bds.add_constraint(x <= 0);
    bds.add_constraint(y < 0);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001090 */
bool
reject_ternary_constraint_dimension() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(2);

  try {
    // This is an invalid use of method
    // BD_Shape::add_constraint: it is illegal
    // to add a constraint with bigger dimension.
    bds.add_constraint(x <= 0);
    bds.add_constraint(y - x + z >= 0);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001090 */
bool
reject_inequality_system_dimension() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(1);

  try {
    // This is an invalid use of the method
    // BD_Shape::add_constraints(cs): it is illegal to
    // add a system of constraints that is not dimensional incompatible
    // with the polyhedron.
    Constraint_System cs;
    cs.insert(x - y >= 0);
    bds.add_constraints(cs);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001090 */
bool
reject_out_of_space_variable() {
  Variable y(1);

  TBD_Shape bds(1);

  try {
    // This is an invalid use of the method
    // BD_Shape::add_constraint(c): it is illegal to insert a
    // constraints that contains a variable that is not in the space
    // of the polyhedron.
    bds.add_constraint(y >= 0);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001090 */
bool
reject_equality_system_dimension() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(1);

  try {
    // This is an invalid use of the method
    // BD_Shape::add_constraints(cs): it is illegal to add a system
    // of constraints that is dimensional incompatible with the
    // polyhedron.
    Constraint_System cs;
    cs.insert(x - y == 0);
    bds.add_constraints(cs);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}


/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
*/
template <typename Domain>
bool
admission_matches(const Domain& actual, const NNC_Polyhedron& expected) {
  return actual.OK() && NNC_Polyhedron(actual) == expected;
}

/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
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
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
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

/*! @verifies PPL-SPEC-001090 */
bool
bd_constraint_system_paths_match_literal_generators() {
  const Variable A(0), B(1), C(2);
  Constraint_System source;
  source.insert(A >= -2); source.insert(A <= 3);
  source.insert(B-A == 1); source.insert(B <= 2);
  source.set_space_dimension(3);
  Generator_System generators;
  generators.insert(point(-2*A-B)); generators.insert(point(A+2*B));
  generators.insert(line(C));
  const NNC_Polyhedron expected(generators);
  const TBD_Shape constructed(source);
  TBD_Shape added(3); added.add_constraints(source);
  Constraint_System recyclable(source);
  TBD_Shape recycled(3); recycled.add_recycled_constraints(recyclable);
  const Constraint_System exported = added.constraints();
  const TBD_Shape roundtrip(exported);
  return admission_matches(constructed,expected) && admission_matches(added,expected)
    && admission_matches(recycled,expected) && admission_matches(roundtrip,expected)
    && NNC_Polyhedron(source) == expected;
}

/*! @verifies PPL-SPEC-001090 */
bool
bd_unsupported_constraint_forms_reject_before_empty_shortcuts() {
  const Variable A(0), B(1), C(2);
  for (Degenerate_Element kind : {EMPTY,UNIVERSE})
    for (const Constraint& unsupported : {A+B <= 1, 2*A-B <= 2, A+B+C == 0}) {
      TBD_Shape actual = admission_base<TBD_Shape>(3,kind);
      const NNC_Polyhedron before = admission_literal_base(3,kind);
      bool caught = false;
      try { actual.add_constraint(unsupported); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
      actual.add_constraint(B-A <= 1);
      NNC_Polyhedron expected(before); expected.add_constraint(B-A <= 1);
      if (!admission_matches(actual,expected))
        return false;
    }
  return true;
}

/*! @verifies PPL-SPEC-001090 */
bool
bd_strict_constants_and_nontrivial_boundaries_obey_admission() {
  const Variable A(0);
  for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    for (const Constraint& strict : {A > 0, A < 1}) {
      TBD_Shape actual = admission_base<TBD_Shape>(3,kind);
      const NNC_Polyhedron before = admission_literal_base(3,kind);
      bool caught = false;
      try { actual.add_constraint(strict); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
    }
    for (dimension_type dim : {0U,3U}) {
      TBD_Shape tautology = admission_base<TBD_Shape>(dim,kind);
      tautology.add_constraint(Linear_Expression(1) > 0);
      if (!admission_matches(tautology,admission_literal_base(dim,kind)))
        return false;
      for (const Constraint& falsehood :
           {Linear_Expression(0) > 0, Linear_Expression(-1) > 0,
            Linear_Expression(1) == 0}) {
        TBD_Shape actual = admission_base<TBD_Shape>(dim,kind);
        actual.add_constraint(falsehood);
        if (!admission_matches(actual,NNC_Polyhedron(dim,EMPTY)))
          return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001090
    @verifies PPL-SPEC-001091 */
bool
bd_proper_congruences_require_truth_or_inconsistency() {
  const Variable A(0), B(1);
  for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    TBD_Shape actual(3,kind);
    actual.add_congruence((Linear_Expression(6) %= 0)/3);
    if (!admission_matches(actual,NNC_Polyhedron(3,kind)))
      return false;
    bool caught = false;
    try { actual.add_congruence((A %= 0)/3); }
    catch (const std::invalid_argument&) { caught = true; }
    if (!caught || !admission_matches(actual,NNC_Polyhedron(3,kind)))
      return false;
    actual.add_congruence((A %= 1)/0);
    actual.add_congruence((B-A %= 1)/0);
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

/*! @verifies PPL-SPEC-001090
    @verifies PPL-SPEC-001091 */
bool
bd_dimension_guards_check_oversized_constants_and_visible_rows() {
  for (dimension_type dim : {0U,3U})
    for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
      TBD_Shape actual = admission_base<TBD_Shape>(dim,kind);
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
  DO_TEST(add_unary_and_equality_constraints);
  DO_TEST(reject_strict_inequality);
  DO_TEST(reject_ternary_constraint_dimension);
  DO_TEST(reject_inequality_system_dimension);
  DO_TEST(reject_out_of_space_variable);
  DO_TEST(reject_equality_system_dimension);
  DO_TEST(bd_constraint_system_paths_match_literal_generators);
  DO_TEST(bd_unsupported_constraint_forms_reject_before_empty_shortcuts);
  DO_TEST(bd_strict_constants_and_nontrivial_boundaries_obey_admission);
  DO_TEST(bd_proper_congruences_require_truth_or_inconsistency);
  DO_TEST(bd_dimension_guards_check_oversized_constants_and_visible_rows);
END_MAIN

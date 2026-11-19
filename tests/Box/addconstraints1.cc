/* Test Box::add_constraints().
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
  @verifies PPL-SPEC-001016
*/
bool
add_redundant_unary_bounds_and_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(B >= 0);
  cs.insert(A >= 0);
  cs.insert(B == 5);
  cs.insert(B <= 7);

  TBox box(2);
  box.add_constraints(cs);

  print_constraints(box, "*** box.add_constraints(cs) ***");

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B == 5);

  bool ok = check_result(box, known_result);

  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001016
*/
bool
reject_ternary_constraint_dimension() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(2);

  try {
    // This is an invalid use of method
    // Box::add_constraint: it is illegal
    // to add a constraint with bigger dimension.
    box.add_constraint(x <= 0);
    box.add_constraint(y - x + z >= 0);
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
  @verifies PPL-SPEC-001016
*/
bool
reject_inequality_system_dimension() {
  Variable x(0);
  Variable y(1);

  TBox box(1);

  try {
    // This is an invalid use of the method
    // Box::add_constraints(cs): it is illegal to
    // add a system of constraints that is not dimensional incompatible
    // with the polyhedron.
    Constraint_System cs;
    cs.insert(x - y >= 0);
    box.add_constraints(cs);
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
  @verifies PPL-SPEC-001016
*/
bool
reject_out_of_space_variable() {
  Variable y(1);

  TBox box(1);

  try {
    // This is an invalid use of the method
    // Box::add_constraint(c): it is illegal to insert a
    // constraints that contains a variable that is not in the space
    // of the polyhedron.
    box.add_constraint(y >= 0);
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
  @verifies PPL-SPEC-001016
*/
bool
reject_equality_system_dimension() {
  Variable x(0);
  Variable y(1);

  TBox box(1);

  try {
    // This is an invalid use of the method
    // Box::add_constraints(cs): it is illegal to add a system
    // of constraints that is dimensional incompatible with the
    // polyhedron.
    Constraint_System cs;
    cs.insert(x - y == 0);
    box.add_constraints(cs);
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
  @verifies PPL-SPEC-001016
*/
bool
detect_singleton_after_opposing_bounds() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= 5);
  cs.insert(B <= 5);

  TBox box(2);
  box.add_constraints(cs);
  bool ok = !box.is_empty();

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B == 5);

  ok = ok && check_result(box, known_result);

  print_constraints(box, "*** box.add_constraints(cs) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001016
*/
bool
recycle_opposing_bounds_into_singleton() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= 5);
  cs.insert(B <= 5);

  TBox box(2);
  box.add_recycled_constraints(cs);

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B == 5);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.add_constraints(cs) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001016
*/
bool
recycled_bounds_remain_nonempty() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= 5);
  cs.insert(B <= 5);

  TBox box(2);
  box.add_recycled_constraints(cs);
  bool ok = !box.is_empty();

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B == 5);

  ok = ok && check_result(box, known_result);

  print_constraints(box, "*** box.add_constraints(cs) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001016
*/
bool
detect_contradictory_unary_bounds() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= 5);
  cs.insert(B <= 4);

  TBox box(2);
  box.add_constraints(cs);
  bool ok = box.is_empty();

  Rational_Box known_result(2, EMPTY);

  ok = ok && check_result(box, known_result);

  print_constraints(box, "*** box.add_constraints(cs) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001016
*/
bool
recycled_bounds_detect_empty_coordinate() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= 5);
  cs.insert(B <= 5);
  cs.insert(A + 3 <= 2);

  TBox box(2);
  box.add_recycled_constraints(cs);
  bool ok = box.is_empty();

  Rational_Box known_result(2, EMPTY);

  ok = ok && check_result(box, known_result);

  print_constraints(box, "*** box.add_constraints(cs) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-001016
*/
template <typename Domain>
bool
admission_matches(const Domain& actual, const NNC_Polyhedron& expected) {
  return actual.OK() && NNC_Polyhedron(actual) == expected;
}

/*!
  @verifies PPL-SPEC-001016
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
  @verifies PPL-SPEC-001016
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
  \brief Closed rational box policy for exact constraint-admission controls.
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001044
*/
struct Admission_Closed_Rational_Policy
  : public Rational_Real_Open_Interval_Info_Policy {
  static constexpr bool store_open = false;
};
/*!
  @verifies PPL-SPEC-001016
*/
using Admission_Closed_Rational_Info =
  Interval_Info_Bitset<unsigned int,Admission_Closed_Rational_Policy>;
/*!
  @verifies PPL-SPEC-001016
*/
using Admission_Closed_Rational_Box =
  Box<Interval<mpq_class,Admission_Closed_Rational_Info>>;

/*!
  @verifies PPL-SPEC-001016
*/
bool
closed_box_admission_rejects_nontrivial_strict_boundaries() {
  const Variable A(0);
  for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    for (const Constraint& strict : {A > 0, A < 1}) {
      Admission_Closed_Rational_Box actual =
        admission_base<Admission_Closed_Rational_Box>(3,kind);
      const NNC_Polyhedron before = admission_literal_base(3,kind);
      bool caught = false;
      try { actual.add_constraint(strict); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
      actual.add_constraint(A <= 2);
      NNC_Polyhedron expected(before); expected.add_constraint(A <= 2);
      if (!admission_matches(actual,expected))
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001016
*/
bool
box_admission_rejects_relations_before_empty_shortcuts() {
  const Variable A(0), B(1);
  for (Degenerate_Element kind : {EMPTY,UNIVERSE})
    for (const Constraint& unsupported : {A+B <= 1, A-B == 0, 2*A+B >= 0}) {
      const Constraint_System source(unsupported);
      bool constructor_caught = false;
      try { const TBox constructed(source); }
      catch (const std::invalid_argument&) { constructor_caught = true; }
      if (!constructor_caught)
        return false;
      Constraint_System recyclable(source);
      constructor_caught = false;
      try { const TBox constructed(std::move(recyclable)); }
      catch (const std::invalid_argument&) { constructor_caught = true; }
      if (!constructor_caught)
        return false;
      TBox actual = admission_base<TBox>(3,kind);
      const NNC_Polyhedron before = admission_literal_base(3,kind);
      bool caught = false;
      try { actual.add_constraint(unsupported); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
      actual.add_constraint(A >= 0);
      NNC_Polyhedron expected(before); expected.add_constraint(A >= 0);
      if (!admission_matches(actual,expected))
        return false;
    }
  return true;
}

/*!
  @verifies PPL-SPEC-001016
*/
bool
box_constant_constraint_admission_has_literal_truth_values() {
  for (dimension_type dim : {0U,3U})
    for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
      for (const Constraint& tautology :
           {Linear_Expression(0) == 0, Linear_Expression(1) >= 0,
            Linear_Expression(1) > 0}) {
        TBox actual = admission_base<TBox>(dim,kind);
        actual.add_constraint(tautology);
        if (!admission_matches(actual,admission_literal_base(dim,kind)))
          return false;
      }
      for (const Constraint& contradiction :
           {Linear_Expression(1) == 0, Linear_Expression(-1) >= 0,
            Linear_Expression(0) > 0}) {
        TBox actual = admission_base<TBox>(dim,kind);
        actual.add_constraint(contradiction);
        if (!admission_matches(actual,NNC_Polyhedron(dim,EMPTY)))
          return false;
      }
    }
  return true;
}

/*!
  @verifies PPL-SPEC-001016
*/
bool
box_constraint_system_paths_keep_exact_dyadic_coordinate_bounds() {
  const Variable A(0), B(1);
  for (bool reverse : {false,true}) {
    Constraint_System source;
    source.set_space_dimension(4);
    if (reverse) {
      source.insert(B == 1); source.insert(2*A <= 5); source.insert(2*A >= -3);
    }
    else {
      source.insert(2*A >= -3); source.insert(2*A <= 5); source.insert(B == 1);
    }
    NNC_Polyhedron expected(4);
    expected.add_constraint(2*A >= -3); expected.add_constraint(2*A <= 5);
    expected.add_constraint(B == 1);
    const TBox constructed(source);
    TBox added(4); added.add_constraints(source);
    Constraint_System recyclable(source);
    TBox recycled(4); recycled.add_recycled_constraints(recyclable);
    // No postcondition is required of the recycled source.
    if (!admission_matches(constructed,expected)
        || !admission_matches(added,expected)
        || !admission_matches(recycled,expected)
        || NNC_Polyhedron(source) != expected)
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001016
*/
bool
box_constraint_dimensions_reject_oversized_constants_and_rows() {
  for (dimension_type dim : {0U,3U})
    for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
      Constraint oversized = Linear_Expression(0) >= 0;
      oversized.set_space_dimension(dim+1);
      TBox actual = admission_base<TBox>(dim,kind);
      const NNC_Polyhedron before = admission_literal_base(dim,kind);
      bool caught = false;
      try { actual.add_constraint(oversized); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || !admission_matches(actual,before))
        return false;
      const Constraint_System rows(Variable(dim) >= 0);
      caught = false;
      try { actual.add_constraints(rows); }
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
  DO_TEST(add_redundant_unary_bounds_and_equality);
  DO_TEST(reject_ternary_constraint_dimension);
  DO_TEST(reject_inequality_system_dimension);
  DO_TEST(reject_out_of_space_variable);
  DO_TEST(reject_equality_system_dimension);
  DO_TEST(detect_singleton_after_opposing_bounds);
  DO_TEST(recycle_opposing_bounds_into_singleton);
  DO_TEST(recycled_bounds_remain_nonempty);
  DO_TEST(detect_contradictory_unary_bounds);
  DO_TEST(recycled_bounds_detect_empty_coordinate);
  DO_TEST(closed_box_admission_rejects_nontrivial_strict_boundaries);
  DO_TEST(box_admission_rejects_relations_before_empty_shortcuts);
  DO_TEST(box_constant_constraint_admission_has_literal_truth_values);
  DO_TEST(box_constraint_system_paths_keep_exact_dyadic_coordinate_bounds);
  DO_TEST(box_constraint_dimensions_reject_oversized_constants_and_rows);
END_MAIN

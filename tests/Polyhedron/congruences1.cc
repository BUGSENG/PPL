/* Test C_Polyhedron(Congruence_System&).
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

// Empty polyhedron.
/*!
 * @verifies PPL-SPEC-001328
 */
bool
congruence_export_roundtrips_empty() {
  C_Polyhedron ph1(7, EMPTY);

  C_Polyhedron known_ph = ph1;

  Congruence_System cgs = ph1.congruences();

  C_Polyhedron ph2(cgs);

  bool ok = (ph2 == known_ph);

  print_congruences(cgs, "*** cgs ***");
  print_constraints(ph2, "*** ph2(cgs) ***");

  return ok;
}

// Universe polyhedron.
/*!
 * @verifies PPL-SPEC-001328
 */
bool
congruence_export_roundtrips_universe() {
  C_Polyhedron ph1(7);

  C_Polyhedron known_ph = ph1;

  Congruence_System cgs = ph1.congruences();

  C_Polyhedron ph2(7);
  ph2.add_congruences(cgs);

  bool ok = (ph2 == known_ph);

  print_congruences(cgs, "*** cgs ***");
  print_constraints(ph2, "*** ph2(cgs) ***");

  return ok;
}

// Zero dimension empty polyhedron.
/*!
 * @verifies PPL-SPEC-001328
 */
bool
zero_dimensional_empty_congruences() {
  C_Polyhedron ph1(0, EMPTY);

  Congruence_System cgs = ph1.congruences();

  C_Polyhedron known_ph(Congruence_System::zero_dim_empty());

  bool ok = (ph1 == known_ph);

  print_constraints(ph1, "*** ph1 ***");

  return ok;
}

// Zero dimension universe polyhedron.
/*!
 * @verifies PPL-SPEC-001328
 */
bool
zero_dimensional_universe_congruences() {
  C_Polyhedron ph1(0);

  C_Polyhedron known_ph = ph1;

  Congruence_System cgs = ph1.congruences();

  C_Polyhedron ph2(0);
  ph2.add_congruences(cgs);

  bool ok = (ph2 == known_ph);

  print_congruences(cgs, "*** cgs ***");
  print_constraints(ph2, "*** ph2(cgs) ***");

  return ok;
}

// Polyhedron in 3D.
/*!
 * @verifies PPL-SPEC-001328
 */
bool
export_explicit_affine_equality() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(3);
  ph1.add_constraint(A + B >= 3);
  ph1.add_constraint(A == 0);

  C_Polyhedron known_ph = ph1;

  Congruence_System cgs = ph1.congruences();

  C_Polyhedron ph2(3);
  ph2.add_congruences(cgs);
  ph2.add_constraint(A + B >= 3);

  bool ok = (ph2 == known_ph);

  print_congruences(cgs, "*** cgs ***");
  print_constraints(ph2, "*** ph2(cgs) ***");

  return ok;
}

// Polyhedron in 3D with implied equality.
/*!
 * @verifies PPL-SPEC-001328
 */
bool
export_implied_affine_equalities() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(3);
  ph1.add_constraint(A + B >= 3);
  ph1.add_constraint(A + B <= 3);
  ph1.add_constraint(A == 0);

  C_Polyhedron known_ph = ph1;

  Congruence_System cgs = ph1.congruences();

  C_Polyhedron ph2(3);
  ph2.add_congruences(cgs);

  bool ok = (ph2 == known_ph);

  print_congruences(cgs, "*** cgs ***");
  print_constraints(ph2, "*** ph2(cgs) ***");

  return ok;
}

// Empty polyhedron.
/*!
 * @verifies PPL-SPEC-001328
 */
bool
minimized_congruence_export_roundtrips_empty() {
  C_Polyhedron ph1(7, EMPTY);

  C_Polyhedron known_ph = ph1;

  Congruence_System cgs = ph1.minimized_congruences();

  C_Polyhedron ph2(cgs);

  bool ok = (ph2 == known_ph);

  print_congruences(cgs, "*** cgs ***");
  print_constraints(ph2, "*** ph2(cgs) ***");

  return ok;
}

// Universe polyhedron.
/*!
 * @verifies PPL-SPEC-001328
 */
bool
minimized_congruence_export_roundtrips_universe() {
  C_Polyhedron ph1(7);

  C_Polyhedron known_ph = ph1;

  Congruence_System cgs = ph1.minimized_congruences();

  C_Polyhedron ph2(7);
  ph2.add_congruences(cgs);

  bool ok = (ph2 == known_ph);

  print_congruences(cgs, "*** cgs ***");
  print_constraints(ph2, "*** ph2(cgs) ***");

  return ok;
}

// Zero dimension empty polyhedron.
/*!
 * @verifies PPL-SPEC-001328
 */
bool
minimized_zero_dimensional_empty_congruences() {
  C_Polyhedron ph1(0, EMPTY);

  Congruence_System cgs = ph1.minimized_congruences();

  C_Polyhedron known_ph(Congruence_System::zero_dim_empty());

  bool ok = (ph1 == known_ph);

  print_constraints(ph1, "*** ph1 ***");

  return ok;
}

// Zero dimension universe polyhedron.
/*!
 * @verifies PPL-SPEC-001328
 */
bool
minimized_zero_dimensional_universe_congruences() {
  C_Polyhedron ph1(0);

  C_Polyhedron known_ph = ph1;

  Congruence_System cgs = ph1.minimized_congruences();

  C_Polyhedron ph2(0);
  ph2.add_congruences(cgs);

  bool ok = (ph2 == known_ph);

  print_congruences(cgs, "*** cgs ***");
  print_constraints(ph2, "*** ph2(cgs) ***");

  return ok;
}

// Polyhedron in 3D.
/*!
 * @verifies PPL-SPEC-001328
 */
bool
minimized_export_explicit_affine_equality() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(3);
  ph1.add_constraint(A + B >= 3);
  ph1.add_constraint(A == 0);

  C_Polyhedron known_ph = ph1;

  Congruence_System cgs = ph1.minimized_congruences();

  C_Polyhedron ph2(3);
  ph2.add_congruences(cgs);
  ph2.add_constraint(A + B >= 3);

  bool ok = (ph2 == known_ph);

  print_congruences(cgs, "*** cgs ***");
  print_constraints(ph2, "*** ph2(cgs) ***");

  return ok;
}

// Polyhedron in 3D with implied equality.
/*!
 * @verifies PPL-SPEC-001328
 */
bool
minimized_export_implied_affine_equalities() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(3);
  ph1.add_constraint(A + B >= 3);
  ph1.add_constraint(A + B <= 3);
  ph1.add_constraint(A == 0);

  C_Polyhedron known_ph = ph1;

  Congruence_System cgs = ph1.minimized_congruences();

  C_Polyhedron ph2(3);
  ph2.add_congruences(cgs);

  bool ok = (ph2 == known_ph);

  print_congruences(cgs, "*** cgs ***");
  print_constraints(ph2, "*** ph2(cgs) ***");

  return ok;
}

/*!
  \brief Check ignore proper constant congruence beside equality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001321
  @verifies PPL-SPEC-001339
*/
bool ignore_proper_constant_congruence_beside_equality() {
  Variable x(0);
  Variable y(1);

  Congruence_System cgs;
  cgs.insert(0*x %= 3);
  cgs.insert(y == 3);

  C_Polyhedron ph(cgs);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(2);
  known_result.add_constraint(y == 3);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after add_congruences ***");

  return ok;
}

/*!
  \brief Check proper congruence constraint conversion is universal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000120
*/
bool proper_congruence_constraint_conversion_is_universal() {
  Variable x(0);
  Variable y(1);

  Congruence_System cgs;
  cgs.insert((2*y %= 2) / 3);

  Constraint_System cs(cgs);
  print_constraints(cs, "*** cs ***");

  cs.insert(0*x > -1);
  print_constraints(cs, "*** cs.insert(0*x > -1) ***");

  C_Polyhedron ph(cs);

  bool ok = ph.is_universe();

  print_constraints(ph, "*** ph(cs) ***");

  return ok;
}

// A similar test to the previous test but with 0 dimensions.
/*!
  \brief Check empty congruence constraint conversion is universal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000120
*/
bool empty_congruence_constraint_conversion_is_universal() {
  Variable x(0);

  Congruence_System cgs;

  Constraint_System cs(cgs);
  print_constraints(cs, "*** cs ***");

  cs.insert(0*x > -1);
  print_constraints(cs, "*** cs.insert(0*x > -1) ***");

  C_Polyhedron ph(cs);

  bool ok = ph.is_universe();

  print_constraints(ph, "*** ph(cs) ***");

  return ok;
}

/* @verifies PPL-SPEC-001321
   @verifies PPL-SPEC-001339 */
template <typename Polyhedron_Type>
bool
recycled_congruence_equalities_and_donor_reuse() {
  const Variable A(0), B(1);
  for (Representation rep : {DENSE, SPARSE}) {
    Congruence_System input(3, rep);
    input.insert((A - 2*B %= 3) / 0);
    input.insert((3*B %= 2) / 0);
    const Polyhedron_Type actual(std::move(input));
    Polyhedron_Type expected(3);
    // B=2/3 and A=3+2B=13/3; the third dimension remains free.
    expected.add_constraint(3*A == 13);
    expected.add_constraint(3*B == 2);
    if (actual != expected || actual.affine_dimension() != 1
        || !actual.OK() || !input.OK())
      return false;
    // The consumed system's contents are unspecified; clear before reusing it.
    input.clear();
    input.set_space_dimension(2);
    input.insert((A + B %= 0) / 0);
    const Polyhedron_Type replacement(std::move(input));
    Polyhedron_Type known(2);
    known.add_constraint(A + B == 0);
    if (replacement != known || !replacement.OK() || actual != expected)
      return false;
  }
  return true;
}

/* @verifies PPL-SPEC-001321
   @verifies PPL-SPEC-001339 */
template <typename Polyhedron_Type>
bool
recycled_congruence_empty_and_universe() {
  for (Representation rep : {DENSE, SPARSE}) {
    for (dimension_type dimension : {dimension_type(0), dimension_type(3)}) {
      Congruence_System empty_system(dimension, rep);
      const Polyhedron_Type universe(std::move(empty_system));
      if (!universe.is_universe() || universe.space_dimension() != dimension
          || !universe.OK() || !empty_system.OK())
        return false;
      Congruence_System inconsistent(dimension, rep);
      inconsistent.insert(Congruence::zero_dim_false());
      const Polyhedron_Type empty(std::move(inconsistent));
      if (!empty.is_empty() || empty.space_dimension() != dimension
          || !empty.OK() || !inconsistent.OK())
        return false;
    }
  }
  return true;
}

/*!
  \brief Check closed recycled congruence equalities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001321
  @verifies PPL-SPEC-001339
*/
bool
closed_recycled_congruence_equalities() {
  return recycled_congruence_equalities_and_donor_reuse<C_Polyhedron>();
}

/*!
  \brief Check nnc recycled congruence equalities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001321
  @verifies PPL-SPEC-001339
*/
bool
nnc_recycled_congruence_equalities() {
  return recycled_congruence_equalities_and_donor_reuse<NNC_Polyhedron>();
}

/*!
  \brief Check closed recycled congruence empty and universe.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001321
  @verifies PPL-SPEC-001339
*/
bool
closed_recycled_congruence_empty_and_universe() {
  return recycled_congruence_empty_and_universe<C_Polyhedron>();
}

/*!
  \brief Check nnc recycled congruence empty and universe.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001321
  @verifies PPL-SPEC-001339
*/
bool
nnc_recycled_congruence_empty_and_universe() {
  return recycled_congruence_empty_and_universe<NNC_Polyhedron>();
}


// The capability flags choose ownership correctly in generic domain code.
/*!
  \brief Check capability dispatched exact system intersection.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001338
  @verifies PPL-SPEC-001339
*/
bool
capability_dispatched_exact_system_intersection() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    C_Polyhedron actual(3);
    {
      Constraint_System input(representation);
      input.set_space_dimension(3);
      input.insert(3*x == 1);
      input.insert(2*y == -1);
      if (C_Polyhedron::can_recycle_constraint_systems())
        actual.add_recycled_constraints(input);
      else
        actual.add_constraints(input);
      // A recycled donor is used only for destruction after the call.
    }
    Congruence_System equalities(3, representation);
    equalities.insert((3*z %= 2) / 0);
    equalities.insert((3*x %= 1) / 0);
    const Congruence_System saved(equalities);
    if (C_Polyhedron::can_recycle_congruence_systems())
      actual.add_recycled_congruences(equalities);
    else {
      actual.add_congruences(equalities);
      if (!equalities.is_equal_to(saved)) return false;
    }
    Generator_System singleton;
    singleton.insert(point(2*x - 3*y + 4*z, 6));
    if (actual != C_Polyhedron(singleton) || !actual.OK()
        || !actual.relation_with(point(2*x - 3*y + 4*z, 6))
              .implies(Poly_Gen_Relation::subsumes())
        || actual.relation_with(point(2*x - 3*y + 5*z, 6))
              .implies(Poly_Gen_Relation::subsumes()))
      return false;
  }
  return true;
}

/*!
  \brief Check proper congruence rejection preserves receiver.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001321
  @verifies PPL-SPEC-001339
*/
bool
proper_congruence_rejection_preserves_receiver() {
  const Variable x(0), y(1);
  for (const bool empty : {false, true}) {
    for (const bool recycle : {false, true}) {
      C_Polyhedron actual(2, empty ? EMPTY : UNIVERSE);
      if (!empty) {
        actual.add_constraint(x >= -1);
        actual.add_constraint(x <= 2);
        actual.add_constraint(y == 4);
      }
      const C_Polyhedron saved(actual);
      Congruence_System input;
      input.insert((2*x %= 1) / 3);
      const Congruence_System saved_input(input);
      bool rejected = false;
      try {
        if (recycle) actual.add_recycled_congruences(input);
        else actual.add_congruences(input);
      }
      catch (const std::invalid_argument&) { rejected = true; }
      catch (...) { return false; }
      if (!rejected || actual != saved || !actual.OK()
          || (!recycle && !input.is_equal_to(saved_input)))
        return false;
      // The recycled donor has no postcondition beyond safe destruction.
    }
  }
  return true;
}

/*!
  \brief Check congruence dimension rejection preserves receiver.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001321
  @verifies PPL-SPEC-001339
*/
bool
congruence_dimension_rejection_preserves_receiver() {
  const Variable z(2);
  for (const Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    for (const bool recycle : {false, true}) {
      C_Polyhedron actual(2, kind);
      const C_Polyhedron saved(actual);
      Congruence_System input;
      input.insert((z %= 1) / 0);
      const Congruence_System saved_input(input);
      bool rejected = false;
      try {
        if (recycle) actual.add_recycled_congruences(input);
        else actual.add_congruences(input);
      }
      catch (const std::invalid_argument&) { rejected = true; }
      catch (...) { return false; }
      if (!rejected || actual != saved || actual.space_dimension() != 2
          || !actual.OK()
          || (!recycle && !input.is_equal_to(saved_input)))
        return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001328
 */
bool
congruence_queries_describe_the_affine_hull() {
  const Variable x(0), y(1), z(2);
  C_Polyhedron source(3);
  source.add_constraint(x + y >= 1);
  source.add_constraint(x + y <= 1);
  source.add_constraint(x >= 0);
  source.add_constraint(x <= 1);
  const C_Polyhedron saved(source);
  const Congruence_System ordinary = source.congruences();
  const Congruence_System minimized = source.minimized_congruences();
  C_Polyhedron expected(3);
  expected.add_constraint(x + y == 1);
  for (const Congruence_System* equations : {&ordinary, &minimized}) {
    C_Polyhedron actual(*equations);
    // x=2,y=-1 satisfies the affine hull but not the original segment.
    if (actual != expected || actual.affine_dimension() != 2
        || actual == source || actual.space_dimension() != 3 || !actual.OK()
        || !actual.relation_with(point(2*x - y + 17*z))
              .implies(Poly_Gen_Relation::subsumes())
        || actual.relation_with(point(x + y))
              .implies(Poly_Gen_Relation::subsumes()))
      return false;
  }
  return source == saved && source.OK();
}

/*!
  @verifies PPL-SPEC-001328
*/
template <typename Poly>
bool
equality_system_insertion_owns_transferred_rows_vectors() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    for (unsigned history = 0; history != 3; ++history) {
      Poly actual(3);
      actual.add_constraint(z >= 0);
      actual.add_constraint(z <= 3);
      if (history == 1)
        (void) actual.minimized_constraints();
      else if (history == 2)
        actual = Poly(actual.generators());
      Congruence_System input(3, representation);
      input.insert((2*x %= 2) / 0);
      input.insert((x+y %= 2) / 0);
      input.insert((6*y %= 6) / 0);
      std::ostringstream before;
      input.ascii_dump(before);
      actual.add_congruences(input);
      std::ostringstream after;
      input.ascii_dump(after);
      if (before.str() != after.str() || input.representation() != representation)
        return false;
      Poly expected(3);
      expected.add_constraint(x == 1);
      expected.add_constraint(y == 1);
      expected.add_constraint(z >= 0);
      expected.add_constraint(z <= 3);
      if (actual != expected || !actual.OK())
        return false;
      // Reusing the source cannot change the rows owned by the result.
      input.clear();
      input.insert((x %= 7) / 0);
      if (actual != expected || actual.space_dimension() != 3 || !actual.OK())
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001328 Checks source preservation and independent
    ownership for repeated equalities, dense/sparse inputs and cache histories. */
bool
equality_system_insertion_owns_transferred_rows() {
  return equality_system_insertion_owns_transferred_rows_vectors<C_Polyhedron>()
    && equality_system_insertion_owns_transferred_rows_vectors<NNC_Polyhedron>();
}

/*!
  @verifies PPL-SPEC-001328
*/
template <typename Poly>
bool
equality_prefix_then_proper_congruence_rejection_vectors() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Poly actual(3);
    actual.add_constraint(z >= 0);
    actual.add_constraint(z <= 3);
    const Poly saved(actual);
    Congruence_System input(3, representation);
    input.insert((x %= 1) / 0);
    input.insert((y %= 0) / 2);
    std::ostringstream before;
    input.ascii_dump(before);
    bool rejected = false;
    try { actual.add_congruences(input); }
    catch (const std::invalid_argument&) { rejected = true; }
    std::ostringstream after;
    input.ascii_dump(after);
    if (!rejected || actual != saved || !actual.OK()
        || before.str() != after.str() || input.representation() != representation)
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001328 Checks rejection after a valid equality prefix
    preserves the receiver and the complete source congruence system. */
bool
equality_prefix_then_proper_congruence_rejection_preserves_inputs() {
  return equality_prefix_then_proper_congruence_rejection_vectors<C_Polyhedron>()
    && equality_prefix_then_proper_congruence_rejection_vectors<NNC_Polyhedron>();
}

/*!
  @verifies PPL-SPEC-001328
*/
template <typename Poly>
bool
inconsistent_proper_congruence_after_equality_empties_receiver_vectors() {
  const Variable x(0), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Poly actual(3);
    actual.add_constraint(z >= 0);
    actual.add_constraint(z <= 3);
    Congruence_System input(3, representation);
    input.insert((x %= 1) / 0);
    input.insert((Linear_Expression(1) %= 0) / 2);
    std::ostringstream before;
    input.ascii_dump(before);
    actual.add_congruences(input);
    std::ostringstream after;
    input.ascii_dump(after);
    if (!actual.is_empty() || actual.space_dimension() != 3 || !actual.OK()
        || before.str() != after.str() || input.representation() != representation)
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001328 Checks inconsistent proper congruences after a valid equality prefix. */
bool
inconsistent_proper_congruence_after_equality_empties_receiver() {
  return inconsistent_proper_congruence_after_equality_empties_receiver_vectors<C_Polyhedron>()
    && inconsistent_proper_congruence_after_equality_empties_receiver_vectors<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(inconsistent_proper_congruence_after_equality_empties_receiver);
  DO_TEST(equality_prefix_then_proper_congruence_rejection_preserves_inputs);
  DO_TEST(equality_system_insertion_owns_transferred_rows);
  DO_TEST(congruence_export_roundtrips_empty);
  DO_TEST(congruence_export_roundtrips_universe);
  DO_TEST(zero_dimensional_empty_congruences);
  DO_TEST(zero_dimensional_universe_congruences);
  DO_TEST(export_explicit_affine_equality);
  DO_TEST(export_implied_affine_equalities);
  DO_TEST(minimized_congruence_export_roundtrips_empty);
  DO_TEST(minimized_congruence_export_roundtrips_universe);
  DO_TEST(minimized_zero_dimensional_empty_congruences);
  DO_TEST(minimized_zero_dimensional_universe_congruences);
  DO_TEST(minimized_export_explicit_affine_equality);
  DO_TEST(minimized_export_implied_affine_equalities);
  DO_TEST(ignore_proper_constant_congruence_beside_equality);
  DO_TEST(proper_congruence_constraint_conversion_is_universal);
  DO_TEST(empty_congruence_constraint_conversion_is_universal);
  DO_TEST(closed_recycled_congruence_equalities);
  DO_TEST(nnc_recycled_congruence_equalities);
  DO_TEST(closed_recycled_congruence_empty_and_universe);
  DO_TEST(nnc_recycled_congruence_empty_and_universe);
  DO_TEST(capability_dispatched_exact_system_intersection);
  DO_TEST(proper_congruence_rejection_preserves_receiver);
  DO_TEST(congruence_dimension_rejection_preserves_receiver);
  DO_TEST(congruence_queries_describe_the_affine_hull);
END_MAIN

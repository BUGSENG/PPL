/* Different ways of creating an empty polyhedron.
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
#include <sstream>

namespace {

/*!
 * @verifies PPL-SPEC-001329
 */
bool
zero_dimensional_empty_matches_empty_generator_system() {
  // This is the easy way to create
  // the empty polyhedron in the zero-dimension space.
  C_Polyhedron ph1(0, EMPTY);

  // This is a more convoluted way of doing the same thing
  // using an empty system of generators.
  Generator_System gs;
  C_Polyhedron ph2(gs);

  bool ok = (ph1 == ph2 && ph1.is_empty() && ph2.is_empty());

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-001329
*/
class Scoped_Check_Diagnostics {
  std::ostringstream text_;
  std::streambuf* previous_;
public:
  /*! \brief
    Redirect standard-error diagnostics into this fixture buffer.

    @verifies PPL-SPEC-001329
  */
  Scoped_Check_Diagnostics() : previous_(std::cerr.rdbuf(text_.rdbuf())) {}
  /* @verifies PPL-SPEC-001375 */
  ~Scoped_Check_Diagnostics() { std::cerr.rdbuf(previous_); }
  /* @verifies PPL-SPEC-001375 */
  Scoped_Check_Diagnostics(const Scoped_Check_Diagnostics&) = delete;
  /* @verifies PPL-SPEC-001375 */
  Scoped_Check_Diagnostics& operator=(const Scoped_Check_Diagnostics&) = delete;
  /*!
    @verifies PPL-SPEC-001326
    @verifies PPL-SPEC-001329
  */
  std::string str() const { return text_.str(); }
};

/*!
  @verifies PPL-SPEC-001326
  @verifies PPL-SPEC-001329
*/
template <typename Domain>
bool check_optional_nonemptiness(const Domain& value, bool require_nonempty,
                                  bool expected, const char* explanation) {
  bool actual;
  std::string diagnostic;
  {
    Scoped_Check_Diagnostics capture;
    actual = value.OK(require_nonempty);
    diagnostic = capture.str();
  }
  if (actual != expected) {
    nout << "unexpected OK(" << require_nonempty << ") result: "
         << actual << "\n" << diagnostic;
    return false;
  }
  if (expected) return diagnostic.empty();
  nout << "expected nonemptiness diagnostic:\n" << diagnostic;
#ifndef NDEBUG
  return diagnostic.find(explanation) != std::string::npos;
#else /* defined(NDEBUG) */
  PPL_USED(explanation);
  return diagnostic.empty();
#endif /* !defined(NDEBUG) */
}

/*!
 * @verifies PPL-SPEC-001326
 * @verifies PPL-SPEC-001329
 */
bool marked_empty_polyhedron_nonemptiness_checks() {
  for (dimension_type dimension : {0u, 1u, 3u}) {
    C_Polyhedron actual(dimension, EMPTY);
    if (!check_optional_nonemptiness(actual, false, true, "")
        || !check_optional_nonemptiness(actual, true, false, "Empty polyhedron")
        || actual.space_dimension() != dimension || !actual.is_empty())
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001326
 * @verifies PPL-SPEC-001329
 */
bool satisfiable_polyhedron_nonemptiness_checks() {
  const Variable x(0), y(1);
  for (dimension_type dimension : {0u, 1u, 3u}) {
    C_Polyhedron universe(dimension);
    if (!check_optional_nonemptiness(universe, true, true, "")
        || universe.space_dimension() != dimension || !universe.is_universe())
      return false;
  }
  Generator_System point_generators;
  point_generators.insert(point(2*x - 3*y));
  C_Polyhedron singleton(point_generators);
  C_Polyhedron expected(2);
  expected.add_constraint(x == 2);
  expected.add_constraint(y == -3);
  if (!check_optional_nonemptiness(singleton, true, true, "")
      || singleton != expected) return false;
  point_generators.insert(line(x));
  C_Polyhedron free_x(point_generators);
  C_Polyhedron expected_line(2);
  expected_line.add_constraint(y == -3);
  return check_optional_nonemptiness(free_x, true, true, "")
    && free_x == expected_line
    && free_x.relation_with(point(100*x - 3*y))
         .implies(Poly_Gen_Relation::subsumes())
    && !free_x.relation_with(point(100*x + y))
          .implies(Poly_Gen_Relation::subsumes());
}

/*!
 * @verifies PPL-SPEC-001326
 * @verifies PPL-SPEC-001329
 */
bool latent_empty_polyhedron_check_and_normalization() {
  const Variable x(0), y(1);
  C_Polyhedron actual(2);
  actual.add_constraint(x >= 1);
  actual.add_constraint(x <= 0);
  // A deferred empty representation can still satisfy every invariant.
  // Do not require OK(true) to solve pending constraints: normalize publicly
  // before checking the already established nonemptiness condition.
  if (!check_optional_nonemptiness(actual, false, true, "")
      || actual.space_dimension() != 2 || !actual.is_empty()) return false;
  return check_optional_nonemptiness(actual, true, false, "Empty polyhedron")
    && actual.is_empty() && actual.space_dimension() == 2;
}

/*!
 * @verifies PPL-SPEC-001326
 * @verifies PPL-SPEC-001329
 */
bool polyhedron_check_after_replacement_histories() {
  const Variable x(0);
  C_Polyhedron actual(3, EMPTY);
  if (!check_optional_nonemptiness(actual, true, false, "Empty polyhedron"))
    return false;
  actual = C_Polyhedron(1);
  if (!check_optional_nonemptiness(actual, true, true, "")
      || actual.space_dimension() != 1 || !actual.is_universe()) return false;
  actual.add_constraint(x == 5);
  if (!check_optional_nonemptiness(actual, true, true, "")
      || !actual.relation_with(point(5*x)).implies(Poly_Gen_Relation::subsumes())
      || actual.relation_with(point(4*x)).implies(Poly_Gen_Relation::subsumes()))
    return false;
  actual = C_Polyhedron(0, EMPTY);
  if (!check_optional_nonemptiness(actual, true, false, "Empty polyhedron")
      || actual.space_dimension() != 0 || !actual.is_empty()) return false;
  actual = C_Polyhedron(0);
  return check_optional_nonemptiness(actual, true, true, "")
    && actual.space_dimension() == 0 && actual.is_universe();
}


// These calls deliberately precede is_empty(), equality, output helpers and
// any query that could materialize a dual representation.
/*!
  @verifies PPL-SPEC-001326
  @verifies PPL-SPEC-001329
*/
template <typename Domain>
bool check_deferred_nonemptiness_without_mutation(const Domain& value,
                                                bool expected,
                                                const char* explanation,
                                                const char* dump_heading) {
  std::ostringstream before, after;
  value.ascii_dump(before);
  bool actual;
  std::string diagnostic;
  {
    Scoped_Check_Diagnostics capture;
    actual = value.OK(true);
    diagnostic = capture.str();
  }
  value.ascii_dump(after);
  std::string expected_diagnostic;
#ifndef NDEBUG
  if (!expected)
    expected_diagnostic = std::string(explanation) + "\n" + dump_heading
      + "\n" + before.str();
#else /* defined(NDEBUG) */
  PPL_USED(explanation);
  PPL_USED(dump_heading);
#endif /* !defined(NDEBUG) */
  if (actual != expected || diagnostic != expected_diagnostic
      || after.str() != before.str()) {
    nout << "unexpected deferred OK(true) result=" << actual
         << ", expected=" << expected << "\nactual diagnostic:\n" << diagnostic
         << "expected diagnostic:\n" << expected_diagnostic;
    return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001326
 * @verifies PPL-SPEC-001329
 */
template <typename Domain>
bool constructor_constraint_conflict_model(bool strict) {
  const Variable A(0);
  Constraint_System impossible, satisfiable;
  impossible.set_space_dimension(3);
  satisfiable.set_space_dimension(3);
  impossible.insert(strict ? A > 0 : A >= 1);
  impossible.insert(A <= 0);
  satisfiable.insert(strict ? A > 0 : A >= 0);
  satisfiable.insert(strict ? A < 2 : A <= 2);
  Domain bad(impossible), good(satisfiable);
  // Both lower/upper pairs are contradictory; A=1 witnesses the neighbor.
  if (!check_deferred_nonemptiness_without_mutation(bad, false,
        "Unsatisfiable system of constraints!", "Here is the guilty polyhedron:")
      || !check_deferred_nonemptiness_without_mutation(good, true, "", ""))
    return false;
  return bad.is_empty() && bad.space_dimension() == 3
    && good.relation_with(point(A)).implies(Poly_Gen_Relation::subsumes())
    && !good.relation_with(point(3*A)).implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001329
*/
bool constructor_constraint_conflicts_are_checked_without_normalizing_input() {
  return constructor_constraint_conflict_model<C_Polyhedron>(false)
    && constructor_constraint_conflict_model<NNC_Polyhedron>(true);
}

/*!
 * @verifies PPL-SPEC-001326
 * @verifies PPL-SPEC-001329
 */
template <typename Domain>
bool incremental_constraint_conflict_model(bool strict) {
  const Variable A(0), B(1);
  Domain bad(3), good(3);
  bad.add_constraint(strict ? A - B > 2 : A - B >= 2);
  bad.add_constraint(strict ? A - B <= 2 : A - B <= 1);
  good.add_constraint(strict ? A - B > 2 : A - B >= 2);
  good.add_constraint(strict ? A - B < 4 : A - B <= 4);
  // No dual has been minimized, so these rows are integrated, not pending.
  // A-B=3 witnesses the good strip; no real difference satisfies the bad pair.
  if (!check_deferred_nonemptiness_without_mutation(bad, false,
        "Unsatisfiable system of constraints!", "Here is the guilty polyhedron:")
      || !check_deferred_nonemptiness_without_mutation(good, true, "", ""))
    return false;
  return bad.is_empty() && bad.space_dimension() == 3
    && good.relation_with(point(3*A)).implies(Poly_Gen_Relation::subsumes())
    && !good.relation_with(point(A)).implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001329
*/
bool incremental_constraint_conflicts_are_checked_without_normalizing_input() {
  return incremental_constraint_conflict_model<C_Polyhedron>(false)
    && incremental_constraint_conflict_model<NNC_Polyhedron>(true);
}


/*!
 * @verifies PPL-SPEC-001326
 * @verifies PPL-SPEC-001329
 */
template <typename Domain>
bool recycled_constraint_conflict_model(bool strict) {
  const Variable A(0), B(1);
  Constraint_System impossible, satisfiable;
  impossible.insert(2*A == 1);
  impossible.insert(strict ? A > 1 : A >= 1);
  satisfiable.insert(2*A == 1);
  satisfiable.insert(strict ? B > -2 : B >= -2);
  impossible.set_space_dimension(3);
  satisfiable.set_space_dimension(3);
  Domain bad(std::move(impossible)), good(std::move(satisfiable));
  // A=1/2 contradicts A>=1 (or A>1); (A,B,C)=(1/2,0,0) is a good witness.
  if (!impossible.OK() || !satisfiable.OK()
      || !check_deferred_nonemptiness_without_mutation(bad, false,
        "Unsatisfiable system of constraints!", "Here is the guilty polyhedron:")
      || !check_deferred_nonemptiness_without_mutation(good, true, "", ""))
    return false;
  return bad.is_empty() && bad.space_dimension() == 3
    && good.relation_with(point(A, 2)).implies(Poly_Gen_Relation::subsumes())
    && !good.relation_with(point(A)).implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001329
*/
bool recycled_rational_constraint_conflicts_preserve_valid_donors() {
  return recycled_constraint_conflict_model<C_Polyhedron>(false)
    && recycled_constraint_conflict_model<NNC_Polyhedron>(true);
}

/*!
 * @verifies PPL-SPEC-001326
 * @verifies PPL-SPEC-001329
 */
template <typename Domain>
bool deferred_constraint_conflict_owner_model(bool strict) {
  const Variable A(0), B(1);
  Constraint_System rows;
  rows.insert(strict ? A - B > 0 : A - B >= 1);
  rows.insert(A - B <= 0);
  rows.set_space_dimension(3);
  Domain original(rows), copy(original), replacement(3);
  replacement.add_constraint(A == 4);
  copy.m_swap(replacement);
  if (!check_deferred_nonemptiness_without_mutation(original, false,
        "Unsatisfiable system of constraints!", "Here is the guilty polyhedron:")
      || !check_deferred_nonemptiness_without_mutation(replacement, false,
        "Unsatisfiable system of constraints!", "Here is the guilty polyhedron:")
      || !check_deferred_nonemptiness_without_mutation(copy, true, "", ""))
    return false;
  if (!copy.relation_with(point(4*A + 9*B)).implies(Poly_Gen_Relation::subsumes())
      || copy.relation_with(point(3*A)).implies(Poly_Gen_Relation::subsumes()))
    return false;
  original = Domain(1);
  original.add_constraint(A == -7);
  return replacement.is_empty() && replacement.space_dimension() == 3
    && copy.relation_with(point(4*A - 2*B)).implies(Poly_Gen_Relation::subsumes())
    && original.relation_with(point(-7*A)).implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001329
*/
bool deferred_constraint_conflict_copies_and_swaps_keep_independent_owners() {
  return deferred_constraint_conflict_owner_model<C_Polyhedron>(false)
    && deferred_constraint_conflict_owner_model<NNC_Polyhedron>(true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_empty_matches_empty_generator_system);
  DO_TEST(marked_empty_polyhedron_nonemptiness_checks);
  DO_TEST(satisfiable_polyhedron_nonemptiness_checks);
  DO_TEST(latent_empty_polyhedron_check_and_normalization);
  DO_TEST(polyhedron_check_after_replacement_histories);
  DO_TEST(constructor_constraint_conflicts_are_checked_without_normalizing_input);
  DO_TEST(incremental_constraint_conflicts_are_checked_without_normalizing_input);
  DO_TEST(recycled_rational_constraint_conflicts_preserve_valid_donors);
  DO_TEST(deferred_constraint_conflict_copies_and_swaps_keep_independent_owners);
END_MAIN

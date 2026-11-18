/* Test Grid::is_empty().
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

// One dimension.
/*!
  @verifies PPL-SPEC-001249
*/
bool
one_dimensional_empty_grid_reports_empty() {
  Grid gr(1, EMPTY);

  bool ok = (gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Many dimensions.
/*!
  @verifies PPL-SPEC-001249
*/
bool
multidimensional_empty_grid_reports_empty() {
  Grid gr(6, EMPTY);

  bool ok = (gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension empty.
/*!
  @verifies PPL-SPEC-001249
*/
bool
zero_dimensional_empty_grid_reports_empty() {
  Grid gr(0, EMPTY);

  bool ok = (gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension universe.
/*!
  @verifies PPL-SPEC-001249
*/
bool
zero_dimensional_universe_reports_nonempty() {
  Grid gr(0);

  bool ok = (!gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Universe grid.

/*!
  @verifies PPL-SPEC-001249
*/
bool
positive_dimensional_universe_reports_nonempty() {
  Grid gr(2);

  bool ok = (!gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Grid of congruences.
/*!
  @verifies PPL-SPEC-001249
*/
bool
consistent_proper_congruence_grid_reports_nonempty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A + B + C %= 0) / 3);

  Grid gr(cgs);

  bool ok = (!gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Empty grid of congruences.
/*!
  @verifies PPL-SPEC-001249
*/
bool
false_constant_congruence_grid_reports_empty() {
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((0*C %= 4) / 3);

  Grid gr(cgs);

  bool ok = (gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Grid of generators.
/*!
  @verifies PPL-SPEC-001249
*/
bool
point_generator_grid_reports_nonempty() {
  Variable A(0);
  Variable E(4);
  Grid_Generator_System gs;
  gs.insert(grid_point(A + 3*E));

  Grid gr(gs);

  bool ok = (!gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Universe grid of generators.
/*!
  @verifies PPL-SPEC-001249
*/
bool
line_generated_universe_reports_nonempty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  Grid_Generator_System gs;
  gs.insert(grid_point(A + 3*E));
  gs.insert(grid_line(A));
  gs.insert(grid_line(B));
  gs.insert(grid_line(C));
  gs.insert(grid_line(D));
  gs.insert(grid_line(E));

  Grid gr(5);
  gr.add_grid_generators(gs);

  bool ok = (!gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Minimized congruences.
/*!
  @verifies PPL-SPEC-001249
*/
bool
minimized_consistent_congruences_report_nonempty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A + B + C %= 0) / 3);

  Grid gr(cgs);

  // Minimize the congruences.
  gr.minimized_congruences();

  bool ok = (!gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Minimized empty congruences.
/*!
  @verifies PPL-SPEC-001249
*/
bool
minimized_false_congruence_reports_empty() {
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((0*C %= 4) / 3);

  Grid gr(cgs);

  // Minimize the congruences.
  gr.minimized_congruences();

  bool ok = (gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Minimized universe congruences.

/*!
  @verifies PPL-SPEC-001249
*/
bool
minimized_tautological_congruence_reports_nonempty() {
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((0*C %= 4) / 2);

  Grid gr(cgs);

  // Minimize the congruences.
  gr.minimized_congruences();

  bool ok = (!gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Universe after remove_space_dimensions.
/*!
  @verifies PPL-SPEC-001249
*/
bool
dimension_removal_preserves_nonempty_projection() {
  Variable A(0);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A + 0*C %= 4) / 2);

  Grid gr(cgs);

  Variables_Set vars;
  vars.insert(A);

  gr.remove_space_dimensions(vars);

  // Minimize the congruences.
  gr.minimized_congruences();

  bool ok = (!gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Empty from a simple constraint.
/*!
  @verifies PPL-SPEC-001249
*/
bool
false_constant_equality_reports_empty() {
  Variable C(2);

  Congruence_System cgs;
  cgs.insert(0*C == 1);

  Grid gr(cgs);

  // Minimize the congruences.

  bool ok = (gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-001249
*/
class Scoped_Check_Diagnostics {
  std::ostringstream text_;
  std::streambuf* previous_;
public:
  /*!
    @verifies PPL-SPEC-001249
  */
  Scoped_Check_Diagnostics() : previous_(std::cerr.rdbuf(text_.rdbuf())) {}
  /*! \brief
    Restore the standard-error stream buffer saved before diagnostic
    capture.

    @verifies PPL-SPEC-001249
  */
  ~Scoped_Check_Diagnostics() { std::cerr.rdbuf(previous_); }
  /*!
    @verifies PPL-SPEC-001249
  */
  Scoped_Check_Diagnostics(const Scoped_Check_Diagnostics&) = delete;
  /*!
    @verifies PPL-SPEC-001249
  */
  Scoped_Check_Diagnostics& operator=(const Scoped_Check_Diagnostics&) = delete;
  /*!
    @verifies PPL-SPEC-001249
  */
  std::string str() const { return text_.str(); }
};

/*!
  @verifies PPL-SPEC-001249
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
  @verifies PPL-SPEC-001249
*/
bool marked_empty_grid_nonemptiness_checks() {
  for (dimension_type dimension : {0u, 1u, 3u}) {
    Grid actual(dimension, EMPTY);
    if (!check_optional_nonemptiness(actual, false, true, "")
        || !check_optional_nonemptiness(actual, true, false, "Empty grid")
        || actual.space_dimension() != dimension || !actual.is_empty())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001249
*/
bool satisfiable_grid_nonemptiness_checks() {
  const Variable x(0), y(1);
  for (dimension_type dimension : {0u, 1u, 3u}) {
    Grid universe(dimension);
    if (!check_optional_nonemptiness(universe, true, true, "")
        || universe.space_dimension() != dimension || !universe.is_universe())
      return false;
  }
  Grid_Generator_System generators;
  generators.insert(grid_point(x - 3*y, 2));
  generators.insert(parameter(2*x));
  generators.insert(grid_line(y));
  Grid actual(generators);
  // x=1/2+2*k, k integer, and y is arbitrary: 2*x == 1 modulo4.
  Grid expected(2);
  expected.add_congruence((2*x %= 1) / 4);
  return check_optional_nonemptiness(actual, true, true, "")
    && actual == expected && actual.space_dimension() == 2
    && actual.relation_with(grid_point(5*x + 2*y, 2))
         .implies(Poly_Gen_Relation::subsumes())
    && !actual.relation_with(grid_point(3*x, 2))
          .implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001249
*/
bool latent_empty_grid_check_and_normalization() {
  const Variable x(0);
  Congruence_System inconsistent;
  inconsistent.insert((x %= 0) / 2);
  inconsistent.insert((x %= 1) / 2);
  Grid actual(inconsistent);
  // x cannot be both even and odd. First check the valid deferred
  // representation, then establish emptiness using the public query.
  if (!check_optional_nonemptiness(actual, false, true, "")
      || actual.space_dimension() != 1 || !actual.is_empty()) return false;
  return check_optional_nonemptiness(actual, true, false, "Empty grid")
    && actual.is_empty() && actual.space_dimension() == 1;
}

/*!
  @verifies PPL-SPEC-001249
*/
bool grid_check_after_replacement_histories() {
  const Variable x(0);
  Grid actual(3, EMPTY);
  if (!check_optional_nonemptiness(actual, true, false, "Empty grid"))
    return false;
  actual = Grid(1);
  if (!check_optional_nonemptiness(actual, true, true, "")
      || actual.space_dimension() != 1 || !actual.is_universe()) return false;
  actual.add_congruence(Congruence(x == 5));
  if (!check_optional_nonemptiness(actual, true, true, "")
      || !actual.relation_with(grid_point(5*x)).implies(Poly_Gen_Relation::subsumes())
      || actual.relation_with(grid_point(4*x)).implies(Poly_Gen_Relation::subsumes()))
    return false;
  actual = Grid(0, EMPTY);
  if (!check_optional_nonemptiness(actual, true, false, "Empty grid")
      || actual.space_dimension() != 0 || !actual.is_empty()) return false;
  actual = Grid(0);
  return check_optional_nonemptiness(actual, true, true, "")
    && actual.space_dimension() == 0 && actual.is_universe();
}


// These calls deliberately precede is_empty(), equality, output helpers and
// any query that could materialize a dual representation.
/*!
  @verifies PPL-SPEC-001249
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
  @verifies PPL-SPEC-001249
*/
bool constructor_congruence_conflicts_are_checked_without_normalizing_input() {
  const Variable A(0);
  Congruence_System impossible, satisfiable;
  impossible.insert((A %= 0) / 2);
  impossible.insert((A %= 1) / 2);
  satisfiable.insert((A %= 1) / 2);
  satisfiable.insert((A %= 3) / 2);
  Grid bad(impossible), good(satisfiable);
  // A cannot be both even and odd; A=1 witnesses the neighboring system.
  if (!check_deferred_nonemptiness_without_mutation(bad, false,
        "Unsatisfiable system of congruences!", "Here is the grid under check:")
      || !check_deferred_nonemptiness_without_mutation(good, true, "", ""))
    return false;
  return bad.is_empty() && bad.space_dimension() == 1
    && good.relation_with(grid_point(A)).implies(Poly_Gen_Relation::subsumes())
    && !good.relation_with(grid_point(0*A)).implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001249
*/
bool incremental_congruence_conflicts_are_checked_without_normalizing_input() {
  const Variable A(0), B(1);
  Grid bad(3), good(3);
  bad.add_congruence((A - B %= 0) / 2);
  bad.add_congruence((A - B %= 1) / 2);
  good.add_congruence((A - B %= 1) / 2);
  good.add_congruence((A - B %= 3) / 2);
  // A-B cannot be both even and odd. (A,B,C)=(1,0,0) is a good witness.
  if (!check_deferred_nonemptiness_without_mutation(bad, false,
        "Unsatisfiable system of congruences!", "Here is the grid under check:")
      || !check_deferred_nonemptiness_without_mutation(good, true, "", ""))
    return false;
  return bad.is_empty() && bad.space_dimension() == 3
    && good.relation_with(grid_point(A)).implies(Poly_Gen_Relation::subsumes())
    && !good.relation_with(grid_point(A + B)).implies(Poly_Gen_Relation::subsumes());
}


/*!
  @verifies PPL-SPEC-001249
*/
bool recycled_rational_congruence_conflicts_preserve_valid_donors() {
  const Variable A(0);
  Congruence_System impossible, satisfiable;
  impossible.insert(Congruence(2*A == 1));
  impossible.insert((A %= 0) / 1);
  satisfiable.insert(Congruence(2*A == 1));
  satisfiable.insert((2*A %= 1) / 4);
  impossible.set_space_dimension(2);
  satisfiable.set_space_dimension(2);
  Grid bad(std::move(impossible)), good(std::move(satisfiable));
  // A=1/2 cannot also be an integer. The neighbor permits A=1/2, any B.
  // Recycling promises donor validity, not preservation of donor contents.
  if (!impossible.OK() || !satisfiable.OK()
      || !check_deferred_nonemptiness_without_mutation(bad, false,
        "Unsatisfiable system of congruences!", "Here is the grid under check:")
      || !check_deferred_nonemptiness_without_mutation(good, true, "", ""))
    return false;
  return bad.is_empty() && bad.space_dimension() == 2
    && good.relation_with(grid_point(A, 2)).implies(Poly_Gen_Relation::subsumes())
    && !good.relation_with(grid_point(A)).implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001249
*/
bool deferred_congruence_conflict_copies_and_swaps_keep_independent_owners() {
  const Variable A(0), B(1);
  Congruence_System rows;
  rows.insert((A - B %= 0) / 2);
  rows.insert((A - B %= 1) / 2);
  rows.set_space_dimension(3);
  Grid original(rows), copy(original), replacement(3);
  replacement.add_congruence(Congruence(A == 4));
  copy.m_swap(replacement);
  if (!check_deferred_nonemptiness_without_mutation(original, false,
        "Unsatisfiable system of congruences!", "Here is the grid under check:")
      || !check_deferred_nonemptiness_without_mutation(replacement, false,
        "Unsatisfiable system of congruences!", "Here is the grid under check:")
      || !check_deferred_nonemptiness_without_mutation(copy, true, "", ""))
    return false;
  // The surviving cylinder is A=4, with independently arbitrary B and C.
  if (!copy.relation_with(grid_point(4*A + 9*B)).implies(Poly_Gen_Relation::subsumes())
      || copy.relation_with(grid_point(3*A)).implies(Poly_Gen_Relation::subsumes()))
    return false;
  original = Grid(1);
  original.add_congruence(Congruence(A == -7));
  return replacement.is_empty() && replacement.space_dimension() == 3
    && copy.relation_with(grid_point(4*A - 2*B)).implies(Poly_Gen_Relation::subsumes())
    && original.relation_with(grid_point(-7*A)).implies(Poly_Gen_Relation::subsumes());
}

} // namespace

BEGIN_MAIN
  DO_TEST(one_dimensional_empty_grid_reports_empty);
  DO_TEST(multidimensional_empty_grid_reports_empty);
  DO_TEST(zero_dimensional_empty_grid_reports_empty);
  DO_TEST(zero_dimensional_universe_reports_nonempty);
  DO_TEST(positive_dimensional_universe_reports_nonempty);
  DO_TEST(consistent_proper_congruence_grid_reports_nonempty);
  DO_TEST(false_constant_congruence_grid_reports_empty);
  DO_TEST(point_generator_grid_reports_nonempty);
  DO_TEST(line_generated_universe_reports_nonempty);
  DO_TEST(minimized_consistent_congruences_report_nonempty);
  DO_TEST(minimized_false_congruence_reports_empty);
  DO_TEST(minimized_tautological_congruence_reports_nonempty);
  DO_TEST(dimension_removal_preserves_nonempty_projection);
  DO_TEST(false_constant_equality_reports_empty);
  DO_TEST(marked_empty_grid_nonemptiness_checks);
  DO_TEST(satisfiable_grid_nonemptiness_checks);
  DO_TEST(latent_empty_grid_check_and_normalization);
  DO_TEST(grid_check_after_replacement_histories);
  DO_TEST(constructor_congruence_conflicts_are_checked_without_normalizing_input);
  DO_TEST(incremental_congruence_conflicts_are_checked_without_normalizing_input);
  DO_TEST(recycled_rational_congruence_conflicts_preserve_valid_donors);
  DO_TEST(deferred_congruence_conflict_copies_and_swaps_keep_independent_owners);
END_MAIN

/* Test Grid::is_empty().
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
#include <sstream>

namespace {

// One dimension.
bool
test01() {
  Grid gr(1, EMPTY);

  bool ok = (gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Many dimensions.
bool
test02() {
  Grid gr(6, EMPTY);

  bool ok = (gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension empty.
bool
test03() {
  Grid gr(0, EMPTY);

  bool ok = (gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension universe.
bool
test04() {
  Grid gr(0);

  bool ok = (!gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Universe grid.

bool
test05() {
  Grid gr(2);

  bool ok = (!gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Grid of congruences.
bool
test06() {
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
bool
test07() {
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((0*C %= 4) / 3);

  Grid gr(cgs);

  bool ok = (gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Grid of generators.
bool
test08() {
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
bool
test09() {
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
bool
test10() {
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
bool
test11() {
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

bool
test12() {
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
bool
test13() {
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
bool
test14() {
  Variable C(2);

  Congruence_System cgs;
  cgs.insert(0*C == 1);

  Grid gr(cgs);

  // Minimize the congruences.

  bool ok = (gr.is_empty());

  print_congruences(gr, "*** gr ***");

  return ok;
}


class Scoped_Check_Diagnostics {
  std::ostringstream text_;
  std::streambuf* previous_;
public:
  Scoped_Check_Diagnostics() : previous_(std::cerr.rdbuf(text_.rdbuf())) {}
  ~Scoped_Check_Diagnostics() { std::cerr.rdbuf(previous_); }
  Scoped_Check_Diagnostics(const Scoped_Check_Diagnostics&) = delete;
  Scoped_Check_Diagnostics& operator=(const Scoped_Check_Diagnostics&) = delete;
  std::string str() const { return text_.str(); }
};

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

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST(test10);
  DO_TEST(test11);
  DO_TEST(test12);
  DO_TEST(test13);
  DO_TEST(test14);
  DO_TEST(marked_empty_grid_nonemptiness_checks);
  DO_TEST(satisfiable_grid_nonemptiness_checks);
  DO_TEST(latent_empty_grid_check_and_normalization);
  DO_TEST(grid_check_after_replacement_histories);
END_MAIN

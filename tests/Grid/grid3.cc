/* Test construction of grids from constraints.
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

namespace {

// Grid(cs)
bool
construct_grid_from_equality_constraint_system() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(B == 0);

  Grid gr(cs);

  Grid known_gr(2);
  known_gr.add_constraint(B == 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(cs) ***");

  return ok;
}


// Building from an inequality exception.
bool
reject_grid_construction_from_inequality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;

  cs.insert(A >= B);

  try {
    Grid gr(cs);
   }
  catch (const std::invalid_argument& e) {
    nout << "cs contains an inequality constraint: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Grid(cs), cs empty and resulting grid universe.
bool
empty_constraint_system_constructs_zero_dimensional_universe() {

  Constraint_System cs;
  print_constraints(cs, "*** cs ***");

  Grid gr(cs);

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(cs) ***");

  return ok;
}

// Grid(const cs)
bool
construct_grid_from_const_equality_system() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(2*B == A);
  cs.insert(0*C == 0);

  const Constraint_System ccs = cs;

  Grid gr(ccs);

  Grid known_gr(3);
  known_gr.add_constraint(2*B == A);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(ccs) ***");

  return ok;
}

// Grid(const cs), resulting grid empty.
bool
inconsistent_const_equalities_construct_empty_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(2*B == A);
  cs.insert(2*B == 0);
  cs.insert(A == 1);
  cs.insert(C == 4);

  const Congruence_System cgs(cs);

  Grid gr(cgs);

  Grid known_gr(3, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(cgs) ***");

  return ok;
}

// Space dimension exception.
bool
reject_grid_dimension_above_constraint_system_capacity() {
  try {
    Grid gr(Constraint_System::max_space_dimension() + 1);
  }
  catch (const std::length_error& e) {
    nout << "length_error: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Assignment of universe grid, zero dimensions.
bool
assign_zero_dimensional_universe_to_empty_grid() {
  Grid gr(0, EMPTY);

  gr = Grid(0);

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr ***");

  return ok;
}

// Space dimension exception.
bool
reject_grid_dimension_above_grid_capacity() {
  try {
    Grid gr(Grid::max_space_dimension() + 1);
  }
  catch (const std::length_error& e) {
    nout << "length_error: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Create grid from empty zero dimension constraint system.
bool
false_constraint_system_constructs_zero_dimensional_empty_grid() {
  Constraint_System cs(Constraint::zero_dim_false());

  Grid gr(cs);

  print_congruences(gr, "*** gr(cs) ***");

  Grid known_gr(0, EMPTY);

  print_congruences(known_gr, "*** known_gr ***");

  bool ok = (gr == known_gr);

  return ok;
}

// Create grid from universe zero dimension constraint system.
bool
trivial_constraint_system_constructs_zero_dimensional_universe() {
  Constraint_System cs(Constraint::zero_dim_positivity());

  Grid gr(cs);

  print_congruences(gr, "*** gr(cs) ***");

  Grid known_gr(0);

  print_congruences(known_gr, "*** known_gr ***");

  bool ok = (gr == known_gr);

  return ok;
}

// Create grid from const empty zero dimension constraint system.
bool
const_false_constraint_system_constructs_zero_dimensional_empty_grid() {
  const Constraint_System cs(Constraint::zero_dim_false());

  Grid gr(cs);

  print_congruences(gr, "*** gr(cs) ***");

  Grid known_gr(0, EMPTY);

  print_congruences(known_gr, "*** known_gr ***");

  bool ok = (gr == known_gr);

  return ok;
}

// Create grid from const universe zero dimension constraint system.
bool
const_trivial_constraint_system_constructs_zero_dimensional_universe() {
  const Constraint_System cs(Constraint::zero_dim_positivity());

  Grid gr(cs);

  print_congruences(gr, "*** gr(cs) ***");

  Grid known_gr(0);

  print_congruences(known_gr, "*** known_gr ***");

  bool ok = (gr == known_gr);

  return ok;
}


// Recyclable equality systems retain their ambient dimension and exact set.
bool
recycled_constraint_geometry() {
  Variable A(0), B(1), C(2);
  Constraint_System equations;
  equations.insert(A + B == 3);
  equations.insert(B - C == 1);
  Grid actual(equations, Recycle_Input());

  Grid_Generator_System generators;
  generators.insert(grid_point(2*A + B));
  generators.insert(grid_line(-A + B + C));
  Grid expected(generators);
  if (actual.space_dimension() != 3 || actual != expected || !actual.OK()) {
    return false;
  }
  actual.minimized_congruences();
  actual.minimized_grid_generators();
  if (actual != expected || !actual.OK()) {
    return false;
  }

  Constraint_System contradiction;
  contradiction.insert(A == 1);
  contradiction.insert(A == 2);
  contradiction.insert(C == 0);
  Grid empty(contradiction, Recycle_Input());
  return empty.space_dimension() == 3 && empty == Grid(3, EMPTY)
    && empty.OK();
}

bool
recycled_zero_dim_constraints() {
  Constraint_System no_constraints;
  Grid universe(no_constraints, Recycle_Input());
  Constraint_System tautology(Linear_Expression(0) == 0);
  Grid also_universe(tautology, Recycle_Input());
  Constraint_System contradiction(Linear_Expression(0) == 1);
  Grid empty(contradiction, Recycle_Input());
  return universe.space_dimension() == 0
    && universe == Grid(0, UNIVERSE) && universe.OK()
    && also_universe.space_dimension() == 0
    && also_universe == Grid(0, UNIVERSE) && also_universe.OK()
    && empty.space_dimension() == 0 && empty == Grid(0, EMPTY) && empty.OK();
}

bool
recycled_inequality_rejected() {
  Variable A(0), B(1);
  Constraint_System invalid;
  invalid.insert(B == 2);
  invalid.insert(A <= 1);
  try {
    Grid unexpected(invalid, Recycle_Input());
  }
  catch (const std::invalid_argument&) {
    return true;
  }
  catch (...) {
  }
  return false;
}

} // namespace

BEGIN_MAIN
  DO_TEST(construct_grid_from_equality_constraint_system);
  DO_TEST(reject_grid_construction_from_inequality);
  DO_TEST(empty_constraint_system_constructs_zero_dimensional_universe);
  DO_TEST(construct_grid_from_const_equality_system);
  DO_TEST(inconsistent_const_equalities_construct_empty_grid);
  DO_TEST(reject_grid_dimension_above_constraint_system_capacity);
  DO_TEST(assign_zero_dimensional_universe_to_empty_grid);
  DO_TEST(reject_grid_dimension_above_grid_capacity);
  DO_TEST(false_constraint_system_constructs_zero_dimensional_empty_grid);
  DO_TEST(trivial_constraint_system_constructs_zero_dimensional_universe);
  DO_TEST(const_false_constraint_system_constructs_zero_dimensional_empty_grid);
  DO_TEST(const_trivial_constraint_system_constructs_zero_dimensional_universe);
  DO_TEST(recycled_constraint_geometry);
  DO_TEST(recycled_zero_dim_constraints);
  DO_TEST(recycled_inequality_rejected);
END_MAIN

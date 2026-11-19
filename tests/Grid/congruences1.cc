/* Test Grid::congruences().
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
#include <vector>
#include <sstream>
#include <cstdint>
#include <limits>

namespace {

// Empty grid.
/*!
  \brief Check roundtrip empty grid through congruences.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_empty_grid_through_congruences() {
  Grid gr1(7, EMPTY);

  Grid known_gr = gr1;

  Congruence_System cgs = gr1.congruences();

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(cgs, "*** cgs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Universe grid.
/*!
  \brief Check roundtrip universe grid through congruences.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_universe_grid_through_congruences() {
  Grid gr1(7);

  Grid known_gr = gr1;

  Congruence_System cgs = gr1.congruences();

  print_congruences(cgs, "*** cgs ***");

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Zero dimension empty grid.
/*!
  \brief Check roundtrip empty zero dimensional grid through congruences.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_empty_zero_dimensional_grid_through_congruences() {
  Grid gr1(0, EMPTY);

  Grid known_gr = gr1;

  Congruence_System cgs = gr1.congruences();

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(cgs, "*** cgs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Zero dimension universe grid.
/*!
  \brief Check roundtrip zero dimensional universe through congruences.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_zero_dimensional_universe_through_congruences() {
  Grid gr1(0);

  Grid known_gr = gr1;

  Congruence_System cgs = gr1.congruences();

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(cgs, "*** cgs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Skew grid in 3D.
/*!
  \brief Check roundtrip skew grid through congruences.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_skew_grid_through_congruences() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_congruence((A + B %= 3) / 7);
  gr1.add_congruence((A %= 0) / 5);

  Grid known_gr = gr1;

  Congruence_System cgs = gr1.congruences();

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(cgs, "*** cgs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// 3D rectilinear grid defined by generators.
/*!
  \brief Check roundtrip congruences after rectilinear generator additions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_congruences_after_rectilinear_generator_additions() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_grid_generator(grid_point(10*B));
  gr1.add_grid_generator(grid_point(10*A + 10*B));

  Grid known_gr = gr1;

  Congruence_System cgs = gr1.congruences();

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(cgs, "*** cgs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// Get a reference to the congruences, empty the grid, use the
// reference to create a new grid.
/*!
  \brief Check borrowed congruence system tracks grid becoming empty.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
borrowed_congruence_system_tracks_grid_becoming_empty() {
  Grid gr1(3);
  gr1.add_congruence(Congruence::zero_dim_integrality());

  const Congruence_System& cgs = gr1.congruences();

  // Empty the grid.  The idea is to check that `cgs' still refers to
  // a congruence system that matches the grid.
  gr1.add_congruence(Congruence::zero_dim_false());

  Grid known_gr = gr1;

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(cgs, "*** cgs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// In zero dimensions get a reference to the universe congruences,
// empty the grid, use the reference to create a new grid.
/*!
  \brief Check borrowed zero dimensional congruences track emptiness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
borrowed_zero_dimensional_congruences_track_emptiness() {
  Grid gr1(0);
  gr1.add_congruence(Congruence::zero_dim_integrality());

  const Congruence_System& cgs = gr1.congruences();

  // Empty the grid.  The idea is to check that `cgs' still refers to
  // a congruence system that matches the grid.
  gr1.add_congruence(Congruence::zero_dim_false());

  Grid known_gr = gr1;

  Grid gr2(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(cgs, "*** cgs ***");
  print_congruences(gr2, "*** gr2(cgs) ***");

  return ok;
}

// add congruence systems to a congruence system with smaller space
// dimension.
// This test showed a bug in Congruence_System insert(), now corrected.
/*!
  \brief Check insert larger dimensional congruence system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
insert_larger_dimensional_congruence_system() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  Congruence_System cgs1;
  cgs1.insert((A %= 0) / 2);
  cgs.insert(cgs1);
  cgs1.insert((A + B %= 0) / 2);
  cgs.insert(std::move(cgs1));

  Grid gr(2);

  print_congruences(gr, "*** gr ***");

  gr.add_recycled_congruences(cgs);

  Grid known_gr(2);
  known_gr.add_congruence((A %= 0) / 2);
  known_gr.add_congruence((A + B %= 0) / 2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_recycled_congruences(cgs) ***");

  return ok;
}

// add congruence systems to a congruence system
// with larger space dimension.
/*!
  \brief Check insert smaller dimensional congruence system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
insert_smaller_dimensional_congruence_system() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  Congruence_System cgs1;
  cgs.insert((A + B %= 0) / 2);
  cgs1.insert((A %= 0) / 2);
  cgs.insert(cgs1);
  print_congruences(cgs, "*** cgs ***");
  print_congruences(cgs1, "*** cgs1 ***");

  Grid gr(2);

  print_congruences(gr, "*** gr ***");

  gr.add_recycled_congruences(cgs);

  Grid known_gr(2);
  known_gr.add_congruence((A %= 0) / 2);
  known_gr.add_congruence((A + B %= 0) / 2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_recycled_congruences(cgs) ***");

  return ok;
}

// Test is_equal_to() for same congruence systems.
/*!
  \brief Check identical congruence systems compare equal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
identical_congruence_systems_compare_equal() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs1;
  cgs1.insert((A %= 0) / 2);
  cgs1.insert((A + B %= 0) / 2);
  Congruence_System cgs(cgs1);
  bool ok = cgs.is_equal_to(cgs1);
  print_congruences(cgs, "*** cgs ***");
  print_congruences(cgs1, "*** cgs1 ***");

  return ok;
}

// Test is_equal_to() for congruence systems with different numbers
// numbers of congruences.
// This test showed a bug in Congruence_System is_equal_to(), now corrected.
/*!
  \brief Check different congruence row counts compare unequal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
different_congruence_row_counts_compare_unequal() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs1;
  cgs1.insert((A %= 0) / 2);
  cgs1.insert((A + B %= 0) / 2);
  Congruence_System cgs(cgs1);
  cgs1.insert((B %= 0) / 2);

  bool ok = !cgs.is_equal_to(cgs1);
  print_congruences(cgs, "*** cgs ***");
  print_congruences(cgs1, "*** cgs1 ***");

  return ok;
}

// Test is_equal_to() for different congruence systems with the same
// number of congruences.
/*!
  \brief Check different equal sized congruence systems compare unequal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
different_equal_sized_congruence_systems_compare_unequal() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs1;
  Congruence_System cgs2;
  cgs1.insert((A %= 0) / 2);
  cgs1.insert((A + B %= 0) / 2);
  cgs2.insert((B %= 0) / 2);
  cgs2.insert((A + B %= 0) / 2);
  bool ok = !cgs1.is_equal_to(cgs2);
  print_congruences(cgs1, "*** cgs1 ***");
  print_congruences(cgs2, "*** cgs2 ***");

  return ok;
}

// Test has_linear_equalities() for congruence systems.
/*!
  \brief Check detect linear equality in congruence system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
detect_linear_equality_in_congruence_system() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A + B %= 0) / 2);
  print_congruences(cgs, "*** cgs.insert((A + B %= 0) / 2) ***");
  bool ok = !cgs.has_linear_equalities();

  cgs.insert(A == 0);
  print_congruences(cgs, "*** cgs.insert(A == 0) ***");
  ok &= cgs.has_linear_equalities();

  return ok;
}

// Test num_equalities() for congruence systems.
/*!
  \brief Check count equalities and proper congruences.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
count_equalities_and_proper_congruences() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A + B %= 0) / 2);
  cgs.insert(A == 0);
  print_congruences(cgs, "*** cgs ***");

  bool ok = ((cgs.num_equalities() == 1)
               && (cgs.num_proper_congruences() == 1));

  return ok;
}

// Add to a non-empty congruence system a nonempty constraint system
/*!
  \brief Check insert constraints into nonempty congruence system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
insert_constraints_into_nonempty_congruence_system() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert(A %= 0);
  cgs.insert(B == 0);

  Congruence_System known_cgs;
  known_cgs.insert(B == 0);
  known_cgs.insert(A %= 0);

  print_congruences(cgs, "*** cgs ***");

  Grid gr(cgs);
  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  return ok;
}


// Exchange two columns in a rational affine lattice, leaving a free column.
/*!
  \brief Check swap rational congruence columns.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
swap_rational_congruence_columns() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Congruence_System cgs;
  cgs.insert(3*A - 6*B == 1);
  cgs.insert((2*B %= 1) / 4);
  cgs.insert(D == 7);
  const Congruence_System saved(cgs);

  Grid original(4);
  original.add_congruence((3*A - 6*B %= 1) / 0);
  original.add_congruence((2*B %= 1) / 4);
  original.add_congruence((D %= 7) / 0);
  Grid expected(4);
  expected.add_congruence((3*C - 6*B %= 1) / 0);
  expected.add_congruence((2*B %= 1) / 4);
  expected.add_congruence((D %= 7) / 0);

  cgs.swap_space_dimensions(A, C);
  Grid exchanged(cgs);
  bool ok = exchanged == expected && exchanged.OK() && cgs.OK();
  ok &= Grid(saved) == original;
  cgs.swap_space_dimensions(A, C);
  Grid restored(cgs);
  ok &= restored == original && restored.OK();
  cgs.swap_space_dimensions(B, B);
  Grid unchanged(cgs);
  ok &= unchanged == original && unchanged.OK() && cgs.OK();
  print_congruences(exchanged, "*** rational column exchange ***");
  return ok;
}

// A three-cycle moves both a rational anchor and a proper congruence.
/*!
  \brief Check three cycle rational system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
three_cycle_rational_system() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Congruence_System cgs;
  cgs.insert((2*A %= 1) / 4);
  cgs.insert(3*B - 3*A == 1);
  cgs.insert(5*C == -2);
  cgs.set_space_dimension(D.space_dimension());
  const Congruence_System saved(cgs);
  std::vector<Variable> cycle;
  cycle.push_back(A);
  cycle.push_back(B);
  cycle.push_back(C);
  cgs.permute_space_dimensions(cycle);

  Grid expected(4);
  expected.add_congruence((2*B %= 1) / 4);
  expected.add_congruence((3*C - 3*B %= 1) / 0);
  expected.add_congruence((5*A %= -2) / 0);
  Grid original(4);
  original.add_congruence((2*A %= 1) / 4);
  original.add_congruence((3*B - 3*A %= 1) / 0);
  original.add_congruence((5*C %= -2) / 0);
  Grid actual(cgs);
  bool ok = actual == expected && actual.OK() && cgs.OK();
  ok &= Grid(saved) == original && saved.OK();
  print_congruences(actual, "*** rational three-cycle ***");
  return ok;
}

// Cropping coefficients substitutes zero; existential Grid projection differs.
/*!
  \brief Check coefficient crop and existential projection.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
coefficient_crop_and_existential_projection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Congruence_System cgs;
  cgs.insert(3*A - 6*C == 1);
  cgs.insert((2*B %= 1) / 2);
  const Congruence_System saved(cgs);
  Grid projected(cgs);
  cgs.set_space_dimension(2);
  Grid cropped(cgs);
  projected.remove_higher_space_dimensions(2);

  Grid expected_crop(2);
  expected_crop.add_congruence((3*A %= 1) / 0);
  expected_crop.add_congruence((2*B %= 1) / 2);
  Grid expected_projection(2);
  expected_projection.add_congruence((2*B %= 1) / 2);
  Grid original(3);
  original.add_congruence((3*A - 6*C %= 1) / 0);
  original.add_congruence((2*B %= 1) / 2);
  Grid witness(2, EMPTY);
  witness.add_grid_generator(grid_point(8*A + 3*B, 6));

  bool ok = cropped == expected_crop && projected == expected_projection;
  ok &= projected.contains(witness) && !cropped.contains(witness);
  ok &= cropped.OK() && projected.OK() && cgs.OK();
  ok &= Grid(saved) == original && saved.OK();
  print_congruences(cropped, "*** cropped coefficients ***");
  print_congruences(projected, "*** existential projection ***");
  return ok;
}

// A discarded fixed suffix can make a cropped system false, without making
// its existential projection empty.
/*!
  \brief Check cropped fixed suffix is inconsistent.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
cropped_fixed_suffix_is_inconsistent() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Congruence_System cgs;
  cgs.insert(2*C == 1);
  cgs.insert((2*A %= 1) / 4);
  cgs.insert(3*B - 6*A == -1);
  const Congruence_System saved(cgs);
  Grid projected(cgs);
  cgs.set_space_dimension(2);
  Grid cropped(cgs);
  projected.remove_higher_space_dimensions(2);

  Grid expected(2);
  expected.add_congruence((2*A %= 1) / 4);
  expected.add_congruence((3*B - 6*A %= -1) / 0);
  Grid original(3);
  original.add_congruence((2*C %= 1) / 0);
  original.add_congruence((2*A %= 1) / 4);
  original.add_congruence((3*B - 6*A %= -1) / 0);
  Grid witness(2, EMPTY);
  witness.add_grid_generator(grid_point(3*A + 4*B, 6));

  bool ok = cropped.is_empty() && cropped.space_dimension() == 2;
  ok &= projected == expected && projected.contains(witness);
  ok &= cropped.OK() && projected.OK() && cgs.OK();
  ok &= Grid(saved) == original && saved.OK();
  print_congruences(cropped, "*** false cropped suffix ***");
  print_congruences(projected, "*** projected fixed suffix ***");
  return ok;
}

// These independent generators specify
// (A,B,C) = (1/2,-1/3,0) + (2*m,n,t), m,n in Z and t in R.
/* @verifies PPL-SPEC-001245
   @verifies PPL-SPEC-001250 */
Grid
rectangular_rational_lattice() {
  const Variable A(0), B(1), C(2);
  Grid expected(3, EMPTY);
  expected.add_grid_generator(grid_point(3*A - 2*B, 6));
  expected.add_grid_generator(parameter(2*A));
  expected.add_grid_generator(parameter(B));
  expected.add_grid_generator(grid_line(C));
  return expected;
}

/* @verifies PPL-SPEC-001245
   @verifies PPL-SPEC-001250 */
Congruence_System
rectangular_rational_congruences(Representation rep) {
  const Variable A(0), B(1);
  Congruence_System result(3, rep);
  result.insert((2*A %= 1) / 4);
  result.insert((3*B %= -1) / 3);
  return result;
}

/*!
  \brief Check congruence system representation preserves rational lattice.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
congruence_system_representation_preserves_rational_lattice() {
  const Grid expected = rectangular_rational_lattice();
  for (Representation initial : {DENSE, SPARSE}) {
    Congruence_System source = rectangular_rational_congruences(initial);
    const Congruence_System saved(source);
    const Representation other = initial == DENSE ? SPARSE : DENSE;
    for (Representation rep : {initial, other, other, initial}) {
      source.set_representation(rep);
      if (source.representation() != rep || source.space_dimension() != 3
          || source.empty() || !source.OK() || Grid(source) != expected)
        return false;
      unsigned rows = 0;
      for (const Congruence& row : source) {
        if (row.representation() != rep || row.space_dimension() != 3
            || row.is_tautological() || !row.OK())
          return false;
        ++rows;
      }
      if (rows != 2)
        return false;
    }
    if (saved.representation() != initial || !saved.OK()
        || Grid(saved) != expected)
      return false;
  }
  return true;
}

/*!
  \brief Check congruence system represented copy is independent.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
congruence_system_represented_copy_is_independent() {
  const Grid expected = rectangular_rational_lattice();
  for (Representation rep : {DENSE, SPARSE}) {
    Congruence_System donor = rectangular_rational_congruences(rep);
    const Representation other = rep == DENSE ? SPARSE : DENSE;
    Congruence_System copy(donor, other);
    donor.clear();
    donor.insert(Congruence::zero_dim_false());
    copy.set_representation(rep);
    const Congruence_System& alias = copy;
    copy = alias;
    if (!donor.OK() || !Grid(donor).is_empty()
        || copy.space_dimension() != 3 || copy.representation() != rep
        || !copy.OK() || Grid(copy) != expected)
      return false;
  }
  return true;
}

/*!
  \brief Check congruence iterator assignment rebinds owner and position.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
congruence_iterator_assignment_rebinds_owner_and_position() {
  const Variable A(0), D(3);
  Congruence_System first = rectangular_rational_congruences(DENSE);
  first.insert(Linear_Expression::zero() == 0);
  Congruence_System second(SPARSE);
  second.insert((D %= 3) / 5);
  Congruence_System::const_iterator assigned;
  unsigned rows = 0;
  for (Congruence_System::const_iterator i = first.begin();
       i != first.end(); ++i) {
    if (&(assigned = i) != &assigned || assigned != i
        || &*assigned != assigned.operator->()
        || !(*assigned == *i))
      return false;
    const Congruence_System::const_iterator& alias = assigned;
    assigned = alias;
    if (assigned != i || assigned->is_tautological())
      return false;
    Congruence_System::const_iterator next = assigned;
    const Congruence_System::const_iterator previous = next++;
    if (previous != i)
      return false;
    ++assigned;
    if (assigned != next)
      return false;
    ++rows;
  }
  if (rows != 2)
    return false;
  assigned = second.begin();
  if (assigned->space_dimension() != 4 || assigned->coefficient(D) != 1
      || assigned->coefficient(A) != 0 || assigned->modulus() != 5)
    return false;
  ++assigned;
  if (assigned != second.end())
    return false;
  assigned = first.end();
  return assigned == first.end() && first.OK() && second.OK();
}

/*!
  \brief Check congruence system empty uses visible rows and preserves
  dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
congruence_system_empty_uses_visible_rows_and_preserves_dimension() {
  for (Representation initial : {DENSE, SPARSE}) {
    Congruence_System no_rows(3, initial);
    Congruence_System truth(3, initial);
    truth.insert(Linear_Expression::zero() == 0);
    Congruence_System falsehood(3, initial);
    falsehood.insert(Congruence::zero_dim_false());
    for (Representation rep : {SPARSE, DENSE}) {
      no_rows.set_representation(rep);
      truth.set_representation(rep);
      falsehood.set_representation(rep);
      if (!no_rows.empty() || !truth.empty() || falsehood.empty()
          || no_rows.begin() != no_rows.end() || truth.begin() != truth.end()
          || no_rows.space_dimension() != 3 || truth.space_dimension() != 3
          || falsehood.space_dimension() != 3 || !no_rows.OK() || !truth.OK()
          || !falsehood.OK() || !Grid(no_rows).is_universe()
          || !Grid(truth).is_universe() || !Grid(falsehood).is_empty())
        return false;
    }
  }
  return true;
}


/*!
  \brief Check capability dispatched rational lattice intersection.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
capability_dispatched_rational_lattice_intersection() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Grid actual(3);
    {
      Constraint_System input(representation);
      input.set_space_dimension(3);
      input.insert(2*x == 1);
      input.insert(3*y == 2);
      if (Grid::can_recycle_constraint_systems())
        actual.add_recycled_constraints(input);
      else
        actual.add_constraints(input);
    }
    {
      Congruence_System input(3, representation);
      input.insert((2*z %= 1) / 3);
      if (Grid::can_recycle_congruence_systems())
        actual.add_recycled_congruences(input);
      else
        actual.add_congruences(input);
    }
    // x=1/2, y=2/3, z=1/2+3*k/2, k integer.
    Grid_Generator_System generators;
    generators.insert(grid_point(3*x + 4*y + 3*z, 6));
    generators.insert(parameter(3*z, 2));
    if (actual != Grid(generators) || !actual.OK()
        || !actual.relation_with(grid_point(3*x + 4*y + 12*z, 6))
              .implies(Poly_Gen_Relation::subsumes())
        || actual.relation_with(grid_point(3*x + 4*y + 6*z, 6))
              .implies(Poly_Gen_Relation::subsumes()))
      return false;
  }
  return true;
}

/*!
  \brief Check recycled constant congruences preserve dimension and empty.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
recycled_constant_congruences_preserve_dimension_and_empty() {
  for (const dimension_type dimension : {0u, 3u}) {
    for (const Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      Grid actual(dimension, kind);
      {
        Congruence_System input(dimension, SPARSE);
        input.insert((Linear_Expression::zero() %= 0) / 2);
        actual.add_recycled_congruences(input);
      }
      if (actual != Grid(dimension, kind) || !actual.OK()) return false;
      {
        Congruence_System input(dimension, DENSE);
        // No real point satisfies 0 == 1 (modulo 2).
        input.insert((Linear_Expression::zero() %= 1) / 2);
        actual.add_recycled_congruences(input);
      }
      if (!actual.is_empty() || actual.space_dimension() != dimension
          || !actual.OK()) return false;
    }
  }
  return true;
}

/*!
  \brief Check grid congruence dimension rejection preserves receiver.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
grid_congruence_dimension_rejection_preserves_receiver() {
  for (const dimension_type dimension : {0u, 2u}) {
    for (const Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      for (const bool recycle : {false, true}) {
        Grid actual(dimension, kind);
        const Grid saved(actual);
        Congruence_System input;
        input.insert((Variable(dimension) %= 1) / 0);
        const Congruence_System saved_input(input);
        bool rejected = false;
        try {
          if (recycle) actual.add_recycled_congruences(input);
          else actual.add_congruences(input);
        }
        catch (const std::invalid_argument&) { rejected = true; }
        catch (...) { return false; }
        if (!rejected || actual != saved || !actual.OK()
            || actual.space_dimension() != dimension
            || (!recycle && !input.is_equal_to(saved_input)))
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check copied congruence queries survive grid replacement.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
copied_congruence_queries_survive_grid_replacement() {
  const Variable x(0), y(1), z(2);
  Grid source(3);
  source.add_congruence((2*x %= 1) / 4);
  source.add_congruence((3*z %= 2) / 0);
  const Congruence_System periodic_copy = source.congruences();
  source.add_congruence((2*x %= 1) / 0);
  const Congruence_System fixed_copy = source.minimized_congruences();
  source = Grid(0);
  Grid_Generator_System periodic_generators;
  periodic_generators.insert(grid_point(3*x + 4*z, 6));
  periodic_generators.insert(parameter(2*x));
  periodic_generators.insert(grid_line(y));
  Grid_Generator_System fixed_generators;
  fixed_generators.insert(grid_point(3*x + 4*z, 6));
  fixed_generators.insert(grid_line(y));
  const Grid periodic(periodic_copy), fixed(fixed_copy);
  return periodic == Grid(periodic_generators) && fixed == Grid(fixed_generators)
    && periodic != fixed && periodic.space_dimension() == 3
    && fixed.space_dimension() == 3 && periodic.OK() && fixed.OK()
    && periodic.relation_with(grid_point(27*x + 18*y + 4*z, 6))
         .implies(Poly_Gen_Relation::subsumes())
    && !fixed.relation_with(grid_point(27*x + 18*y + 4*z, 6))
          .implies(Poly_Gen_Relation::subsumes())
    && source.space_dimension() == 0 && source.is_universe() && source.OK();
}

/*!
  \brief Check minimized queries solve rational residue intersections.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
minimized_queries_solve_rational_residue_intersections() {
  const Variable x(0), y(1);
  Grid_Generator_System generators;
  generators.insert(grid_point(x - y, 2));
  generators.insert(parameter(3*x, 2));
  generators.insert(grid_line(y));
  Grid actual(generators);
  actual.add_congruence((x %= 0) / 1);
  // 1/2+3*k/2 is integral exactly for odd k, giving x=2+3*m.
  const Congruence_System saved = actual.minimized_congruences();
  Grid expected(2);
  expected.add_congruence((x %= 2) / 3);
  if (actual != expected || Grid(saved) != expected || !actual.OK())
    return false;
  actual.add_congruence((x %= 0) / 3);
  const Congruence_System impossible = actual.minimized_congruences();
  return actual.is_empty() && Grid(impossible).is_empty()
    && actual.space_dimension() == 2 && Grid(saved) == expected
    && saved.OK() && impossible.OK() && actual.OK();
}

// These valid, non-normalized records also occur during equality elimination.
// Loading them verbatim keeps the constant arithmetic that exposed the defect.
/*! @verifies PPL-SPEC-001241
    @verifies PPL-SPEC-001245 */
bool
proper_congruence_equality_reduction_uses_a_representable_residue() {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int sign : {-1, 1}) {
      std::ostringstream record;
      record << "2 x 3 DENSE\nsize 4 " << sign*117
             << " 36 36 -18 m 108\nsize 4 " << sign*4
             << " 0 0 1 m 0\n";
      std::istringstream input(record.str());
      Congruence_System rows;
      if (!rows.ascii_load(input)) {
        return false;
      }
      rows.set_representation(representation);
      const Congruence_System saved(rows);
      Grid actual(rows);
      (void) actual.minimized_grid_generators();
      // C=-4*sign and A+B=-9*sign/4+3*k. The raw constant
      // after eliminating C is 189*sign, outside int8; its residue fits.
      Grid_Generator_System generators;
      generators.insert(grid_point(-sign*9*A - sign*16*C, 4));
      generators.insert(parameter(3*A));
      generators.insert(grid_line(A - B));
      const Grid expected(generators);
      if (actual != expected || rows != saved || !actual.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001241
    @verifies PPL-SPEC-001245 */
bool
equal_pivot_coefficients_reduce_wide_constant_differences() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int sign : {-1, 1}) {
      std::ostringstream record;
      record << "2 x 2 DENSE\nsize 3 " << sign*117
             << " 1 1 m 108\nsize 3 " << -sign*117 << " 0 1 m 0\n";
      std::istringstream input(record.str());
      Congruence_System rows;
      if (!rows.ascii_load(input)) {
        return false;
      }
      rows.set_representation(representation);
      Grid actual(rows);
      (void) actual.minimized_grid_generators();
      // B=117*sign, so A+234*sign is a multiple of 108.
      Grid_Generator_System generators;
      generators.insert(grid_point(-sign*18*A + sign*117*B));
      generators.insert(parameter(108*A));
      const Grid expected(generators);
      if (actual != expected || !actual.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001241
    @verifies PPL-SPEC-001245 */
bool
proper_congruence_constant_products_can_exceed_the_coefficient_range() {
  const Variable A(0), B(1);
  // These products exceed the selected native width. The 64-bit case also
  // exceeds the fast carrier and requires the unbounded residue fallback.
  const int digits = std::numeric_limits<Coefficient>::digits;
  const int64_t magnitude
    = !std::numeric_limits<Coefficient>::is_bounded || digits >= 63
      ? INT64_C(4294967297) : digits >= 31 ? INT64_C(65537)
                                         : digits >= 15 ? 257 : 127;
  const mpz_class m(std::to_string(magnitude));
  const mpz_class remainder = (m*m - m) % 108;
  Coefficient expected_a, point_magnitude;
  assign_r(expected_a, remainder, ROUND_NOT_NEEDED);
  assign_r(point_magnitude, m, ROUND_NOT_NEEDED);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int sign : {-1, 1}) {
      std::ostringstream record;
      record << "2 x 2 DENSE\nsize 3 " << sign*magnitude
             << " 1 " << magnitude << " m 108\nsize 3 " << sign*magnitude << " 0 1 m 0\n";
      std::istringstream input(record.str());
      Congruence_System rows;
      if (!rows.ascii_load(input)) {
        return false;
      }
      rows.set_representation(representation);
      Grid actual(rows);
      (void) actual.minimized_grid_generators();
      // B=-m*sign, so A-(m*m-m)*sign is a multiple of 108.
      // The exact unbounded oracle supplies the supporting A residue.
      Grid_Generator_System generators;
      generators.insert(grid_point(sign*expected_a*A - sign*point_magnitude*B));
      generators.insert(parameter(108*A));
      const Grid expected(generators);
      if (actual != expected || !actual.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001241
    @verifies PPL-SPEC-001245 */
bool
common_congruence_factors_avoid_generator_scaling_overflow() {
  const Variable A(0), B(1), C(2);
  mpz_class maximum;
  if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
    assign_r(maximum, std::numeric_limits<Coefficient>::max(), ROUND_NOT_NEEDED);
  }
  else {
    maximum = mpz_class("9223372036854775807");
  }
  const mpz_class factor = maximum/36;
  const mpz_class modulus = 36*factor;
  const mpz_class diagonal = 12*factor;
  for (Representation representation : {DENSE, SPARSE}) {
    for (int sign : {-1, 1}) {
      std::ostringstream record;
      record << "4 x 3 DENSE\nsize 4 " << -sign*4
             << " 0 0 1 m 0\nsize 4 " << sign*4*factor
             << " 0 " << diagonal << " 0 m " << modulus
             << "\nsize 4 " << sign*5*factor << ' ' << diagonal
             << " 0 0 m " << modulus << "\nsize 4 " << modulus
             << " 0 0 0 m " << modulus << '\n';
      std::istringstream input(record.str());
      Congruence_System rows;
      if (!rows.ascii_load(input)) {
        return false;
      }
      rows.set_representation(representation);
      const Congruence_System saved(rows);
      Grid actual(rows);
      (void) actual.minimized_grid_generators();
      // A=-5*sign/12+3*k, B=-sign/3+3*l, C=4*sign.
      // At int8 the old conversion forms 15*12 and 12*12 before division.
      // At wider widths the same products exceed their native ranges.
      // Cancel factor from the proper rows; retain the equality C=4*sign.
      Grid_Generator_System generators;
      generators.insert(grid_point(-sign*5*A - sign*4*B + sign*48*C, 12));
      generators.insert(parameter(3*A));
      generators.insert(parameter(3*B));
      const Grid expected(generators);
      if (actual != expected || rows != saved || !actual.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001241
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001246
*/
mpz_class
large_conversion_scale() {
  constexpr unsigned bits = std::numeric_limits<Coefficient>::is_bounded
    ? std::numeric_limits<Coefficient>::digits + 1 : 64;
  mpz_class scale = 1;
  scale <<= bits - 2;
  return scale;
}

/*! @verifies PPL-SPEC-001241
    @verifies PPL-SPEC-001245 */
bool
large_diagonal_lcms_store_representable_generator_quotients() {
  const Variable A(0);
  const mpz_class scale = large_conversion_scale();
  const mpz_class diagonal = 3*(scale/2);
  for (Representation representation : {DENSE, SPARSE}) {
    std::ostringstream record;
    record << "2 x 1 DENSE\nsize 2 0 " << diagonal << " m " << scale
           << "\nsize 2 " << scale << " 0 m " << scale << '\n';
    std::istringstream input(record.str());
    Congruence_System rows;
    if (!rows.ascii_load(input)) {
      return false;
    }
    rows.set_representation(representation);
    Grid actual(rows);
    (void) actual.minimized_grid_generators();
    // (3*scale/2)*A is a multiple of scale: A=2*k/3.
    // The LCM is 3*scale, beyond native storage; its quotients are 3 and 2.
    Grid_Generator_System generators;
    generators.insert(grid_point());
    generators.insert(parameter(2*A, 3));
    const Grid expected(generators);
    if (actual != expected || !actual.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001241
    @verifies PPL-SPEC-001246 */
bool
large_diagonal_lcms_store_representable_congruence_quotients() {
  const Variable A(0);
  const mpz_class scale = large_conversion_scale();
  const mpz_class divisor = 3*(scale/2);
  for (Representation representation : {DENSE, SPARSE}) {
    std::ostringstream record;
    record << "topology NECESSARILY_CLOSED\n2 x 1 DENSE (not_sorted)\n"
           << "index_first_pending 2\nsize 3 " << divisor
           << " 0 0 P\nsize 3 0 " << scale << ' ' << divisor << " Q\n";
    std::istringstream input(record.str());
    Grid_Generator_System generators;
    if (!generators.ascii_load(input)) {
      return false;
    }
    generators.set_representation(representation);
    std::ostringstream saved;
    generators.ascii_dump(saved);
    Grid actual(generators);
    (void) actual.minimized_congruences();
    // The stored parameter is scale/(3*scale/2)=2/3.
    // Again the LCM is 3*scale, but only 3 and 2 are stored in the result.
    Grid expected(1);
    expected.add_congruence((3*A %= 0) / 2);
    std::ostringstream after;
    generators.ascii_dump(after);
    if (actual != expected || after.str() != saved.str() || !actual.OK()) {
      return false;
    }
  }
  return true;
}

// Both descriptions denote Z because gcd(a,b)=1. The oracle uses only
// the primitive congruence A=0 mod 1, independently of row elimination.
/*!
  @verifies PPL-SPEC-001241
*/
bool
check_coprime_pivot_reduction(const mpz_class& a, const mpz_class& b) {
  const Variable A(0);
  Grid expected(1);
  expected.add_congruence((A %= 0) / 1);
  for (Representation representation : {DENSE, SPARSE}) {
    for (bool reverse : {false, true}) {
      const Coefficient first(reverse ? b : a), second(reverse ? a : b);
      Congruence_System rows(representation);
      rows.insert((first*A %= 0) / 1);
      rows.insert((second*A %= 0) / 1);
      Grid from_rows(rows);
      (void) from_rows.minimized_congruences();
      if (from_rows != expected || !from_rows.OK()) {
        return false;
      }
      Grid_Generator_System generators;
      generators.set_representation(representation);
      generators.insert(grid_point());
      generators.insert(parameter(first*A));
      generators.insert(parameter(second*A));
      Grid from_generators(generators);
      (void) from_generators.minimized_grid_generators();
      if (from_generators != expected || !from_generators.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001241 */
bool
known_eliminated_columns_do_not_require_large_cancelling_products() {
  const mpz_class scale = large_conversion_scale();
  // Consecutive integers are coprime. Their product exceeds every bounded
  // coefficient width exercised here, but no such product need be stored.
  return check_coprime_pivot_reduction(scale, mpz_class(scale + 1));
}

/*! @verifies PPL-SPEC-001241 */
bool
bezout_assertions_admit_large_cancelling_products() {
  mpz_class maximum;
  if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
    assign_r(maximum, std::numeric_limits<Coefficient>::max(), ROUND_NOT_NEEDED);
  }
  else {
    maximum = mpz_class("9223372036854775807");
  }
  // Consecutive Fibonacci numbers are coprime. The extended-GCD identity
  // has large opposing products even though their sum is exactly one.
  mpz_class a = 1, b = 1;
  while (mpz_class(a + b) <= maximum) {
    const mpz_class next = a + b;
    a = b;
    b = next;
  }
  return check_coprime_pivot_reduction(a, b);
}

// Coprime multiples of A+sign*B impose the primitive congruence, while
// coprime parameter multiples generate the primitive discrete diagonal.
// These independent oracles also distinguish integer parameters from lines.
/*!
  @verifies PPL-SPEC-001241
*/
bool
check_coupled_coprime_combinations(const mpz_class& a, const mpz_class& b) {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int sign : {-1, 1}) {
      for (bool reverse : {false, true}) {
        const Coefficient first(reverse ? b : a), second(reverse ? a : b);
        const Linear_Expression direction = A + sign*B;
        Congruence_System rows(representation);
        rows.insert((first*direction %= 0) / 1);
        rows.insert((second*direction %= 0) / 1);
        Grid from_rows(rows);
        (void) from_rows.minimized_congruences();
        Grid expected_rows(2);
        expected_rows.add_congruence((direction %= 0) / 1);
        if (from_rows != expected_rows || !from_rows.OK()) {
          return false;
        }
        Grid_Generator_System generators;
        generators.set_representation(representation);
        generators.insert(grid_point());
        generators.insert(parameter(first*direction));
        generators.insert(parameter(second*direction));
        Grid from_generators(generators);
        (void) from_generators.minimized_grid_generators();
        Grid expected_generators(2);
        expected_generators.add_constraint(A - sign*B == 0);
        expected_generators.add_congruence((A %= 0) / 1);
        if (from_generators != expected_generators || !from_generators.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001241 */
bool
nonpivot_homogeneous_combinations_cancel_large_products_exactly() {
  const mpz_class scale = large_conversion_scale();
  return check_coupled_coprime_combinations(scale, mpz_class(scale + 1));
}

/*! @verifies PPL-SPEC-001241 */
bool
nonpivot_bezout_combinations_can_exceed_the_native_carrier() {
  mpz_class maximum;
  if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
    assign_r(maximum, std::numeric_limits<Coefficient>::max(), ROUND_NOT_NEEDED);
  }
  else {
    maximum = mpz_class("9223372036854775807");
  }
  mpz_class a = 1, b = 1;
  while (mpz_class(a + b) <= maximum) {
    const mpz_class next = a + b;
    a = b;
    b = next;
  }
  return check_coupled_coprime_combinations(a, b);
}

/*! @verifies PPL-SPEC-001241 */
bool
nonpivot_constants_use_exact_residues_after_wide_products() {
  const Variable A(0);
  const mpz_class a = large_conversion_scale(), b = a + 1;
  for (Representation representation : {DENSE, SPARSE}) {
    for (int point : {-3, 3}) {
      // a and b are coprime. These rows are equivalent to A=point mod 11.
      // Complete constant combinations have magnitude about 3*a or 8*a:
      // beyond storage at every checked width, and beyond int64 at 64 bits.
      const mpz_class a_residue = (a*point) % 11;
      const mpz_class b_residue = (b*point) % 11;
      for (bool reverse : {false, true}) {
        const Coefficient first(reverse ? b : a), second(reverse ? a : b);
        const Coefficient first_residue(reverse ? b_residue : a_residue);
        const Coefficient second_residue(reverse ? a_residue : b_residue);
        Congruence_System rows(representation);
        rows.insert((first*A %= first_residue) / 11);
        rows.insert((second*A %= second_residue) / 11);
        Grid actual(rows);
        (void) actual.minimized_congruences();
        Grid expected(1);
        expected.add_congruence((A %= point) / 11);
        if (actual != expected || !actual.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001241 */
bool
nonpivot_results_still_require_representable_homogeneous_coefficients() {
  const Variable A(0), B(1);
  const mpz_class scale = large_conversion_scale();
  const Coefficient a(scale), b(mpz_class(scale - 1));
  for (Representation representation : {DENSE, SPARSE}) {
    for (bool reverse : {false, true}) {
      const Congruence first = (a*A + 2*B %= 0) / 1;
      const Congruence second = (b*A - 3*B %= 0) / 1;
      Congruence_System rows(representation);
      rows.insert(reverse ? second : first);
      rows.insert(reverse ? first : second);
      bool overflow = false;
      try {
        Grid actual(rows);
        (void) actual.minimized_congruences();
        if constexpr (!std::numeric_limits<Coefficient>::is_bounded) {
          // Eliminate B: (5*a-2)*A is integral. The other primitive
          // restriction is B-(2*a-1)*A integral. Neither is reduced mod 1.
          const Coefficient determinant(mpz_class(5*scale - 2));
          const Coefficient transverse(mpz_class(2*scale - 1));
          Grid expected(2);
          expected.add_congruence((determinant*A %= 0) / 1);
          expected.add_congruence((B - transverse*A %= 0) / 1);
          if (actual != expected || !actual.OK()) {
            return false;
          }
        }
      }
      catch (const std::overflow_error&) {
        overflow = true;
      }
      if (overflow != std::numeric_limits<Coefficient>::is_bounded) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(nonpivot_homogeneous_combinations_cancel_large_products_exactly);
  DO_TEST(nonpivot_bezout_combinations_can_exceed_the_native_carrier);
  DO_TEST(nonpivot_constants_use_exact_residues_after_wide_products);
  DO_TEST(nonpivot_results_still_require_representable_homogeneous_coefficients);
  DO_TEST(known_eliminated_columns_do_not_require_large_cancelling_products);
  DO_TEST(bezout_assertions_admit_large_cancelling_products);
  DO_TEST(common_congruence_factors_avoid_generator_scaling_overflow);
  DO_TEST(large_diagonal_lcms_store_representable_generator_quotients);
  DO_TEST(large_diagonal_lcms_store_representable_congruence_quotients);
  DO_TEST(proper_congruence_equality_reduction_uses_a_representable_residue);
  DO_TEST(equal_pivot_coefficients_reduce_wide_constant_differences);
  DO_TEST(proper_congruence_constant_products_can_exceed_the_coefficient_range);
  DO_TEST(roundtrip_empty_grid_through_congruences);
  DO_TEST(roundtrip_universe_grid_through_congruences);
  DO_TEST(roundtrip_empty_zero_dimensional_grid_through_congruences);
  DO_TEST(roundtrip_zero_dimensional_universe_through_congruences);
  DO_TEST(roundtrip_skew_grid_through_congruences);
  DO_TEST(roundtrip_congruences_after_rectilinear_generator_additions);
  DO_TEST(borrowed_congruence_system_tracks_grid_becoming_empty);
  DO_TEST(borrowed_zero_dimensional_congruences_track_emptiness);
  DO_TEST(insert_larger_dimensional_congruence_system);
  DO_TEST(insert_smaller_dimensional_congruence_system);
  DO_TEST(identical_congruence_systems_compare_equal);
  DO_TEST(different_congruence_row_counts_compare_unequal);
  DO_TEST(different_equal_sized_congruence_systems_compare_unequal);
  DO_TEST(detect_linear_equality_in_congruence_system);
  DO_TEST(count_equalities_and_proper_congruences);
  DO_TEST(insert_constraints_into_nonempty_congruence_system);
  DO_TEST(swap_rational_congruence_columns);
  DO_TEST(three_cycle_rational_system);
  DO_TEST(coefficient_crop_and_existential_projection);
  DO_TEST(cropped_fixed_suffix_is_inconsistent);
  DO_TEST(congruence_system_representation_preserves_rational_lattice);
  DO_TEST(congruence_system_represented_copy_is_independent);
  DO_TEST(congruence_iterator_assignment_rebinds_owner_and_position);
  DO_TEST(congruence_system_empty_uses_visible_rows_and_preserves_dimension);
  DO_TEST(capability_dispatched_rational_lattice_intersection);
  DO_TEST(recycled_constant_congruences_preserve_dimension_and_empty);
  DO_TEST(grid_congruence_dimension_rejection_preserves_receiver);
  DO_TEST(copied_congruence_queries_survive_grid_replacement);
  DO_TEST(minimized_queries_solve_rational_residue_intersections);
END_MAIN

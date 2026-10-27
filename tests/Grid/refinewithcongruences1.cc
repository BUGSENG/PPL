/* Test refine_with_congruence() and refine_with_congruences().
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

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

// refine_with_congruence()
/*! refinewithcongruences1 behavior checks.
 * @verifies PPL-SPEC-001274
 * @verifies PPL-SPEC-001275
 */
bool
refine_grid_with_independent_periodic_congruences() {

  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 2);
  cgs.insert((B %= 1) / 2);

  Grid gr(2);

  print_congruences(gr, "*** gr ***");

  gr.refine_with_congruence((A %= 0) / 2);
  gr.refine_with_congruence((B %= 1) / 2);

  Grid known_gr(cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.refine_with_congruence() ***");

  return ok;
}

// refine_with_congruences()
/*! refinewithcongruences1 behavior checks.
 * @verifies PPL-SPEC-001274
 * @verifies PPL-SPEC-001275
 */
bool
refine_grid_with_coupled_congruence_system() {

  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 2);
  cgs.insert((B %= 4) / 2);

  Grid gr(2);

  print_congruences(gr, "*** gr ***");

  gr.refine_with_congruences(cgs);

  Grid known_gr(2);
  known_gr.add_congruence((A %= 0) / 2);
  known_gr.add_congruence((B %= 4) / 2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.refine_with_congruences(cgs) ***");

  return ok;
}

// Space dimension exception.
/*! refinewithcongruences1 behavior checks.
 * @verifies PPL-SPEC-001274
 * @verifies PPL-SPEC-001275
 */
bool
single_congruence_refinement_rejects_dimension_mismatch() {
  Variable A(0);
  Variable C(2);

  Grid gr(2);

  try {
    gr.refine_with_congruence(A + C %= 0);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Space dimension exception.
/*! refinewithcongruences1 behavior checks.
 * @verifies PPL-SPEC-001274
 * @verifies PPL-SPEC-001275
 */
bool
congruence_system_refinement_rejects_dimension_mismatch() {
  Variable A(0);
  Variable B(2);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 2);
  cgs.insert((B %= 4) / 2);

  Grid gr(1);

  try {
    gr.refine_with_congruences(cgs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// refine_with_constraint()
/*! refinewithcongruences1 behavior checks.
 * @verifies PPL-SPEC-001274
 * @verifies PPL-SPEC-001275
 */
bool
incompatible_single_congruence_refinement_makes_grid_empty() {

  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((B %= 1) / 2);

  Grid gr(cgs);

  print_congruences(gr, "*** gr ***");

  gr.refine_with_congruence((B %= 2) / 0);

  Grid known_gr(2, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.refine_with_constraint() ***");

  return ok;
}

// refine_with_constraints()
/*! refinewithcongruences1 behavior checks.
 * @verifies PPL-SPEC-001274
 * @verifies PPL-SPEC-001275
 */
bool
false_congruence_system_refinement_makes_grid_empty() {

  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((0*A %= 3) / 0);

  Grid gr(2);

  print_congruences(gr, "*** gr ***");

  gr.refine_with_congruences(cgs);

  Grid known_gr(2, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.refine_with_congruences(cs) ***");

  return ok;
}

// refine_with_constraints()
/*! refinewithcongruences1 behavior checks.
 * @verifies PPL-SPEC-001274
 * @verifies PPL-SPEC-001275
 */
bool
false_constant_congruence_refinement_makes_grid_empty() {

  Variable A(0);
  Variable B(1);

  Grid gr(2);

  print_congruences(gr, "*** gr ***");

  gr.refine_with_congruence((Linear_Expression(1) %= 0) / 0);

  Grid known_gr(2, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.refine_with_constraints(cs) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(refine_grid_with_independent_periodic_congruences);
  DO_TEST(refine_grid_with_coupled_congruence_system);
  DO_TEST(single_congruence_refinement_rejects_dimension_mismatch);
  DO_TEST(congruence_system_refinement_rejects_dimension_mismatch);
  DO_TEST(incompatible_single_congruence_refinement_makes_grid_empty);
  DO_TEST(false_congruence_system_refinement_makes_grid_empty);
  DO_TEST(false_constant_congruence_refinement_makes_grid_empty);
END_MAIN

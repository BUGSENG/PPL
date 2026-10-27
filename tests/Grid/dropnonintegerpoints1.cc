/* Test Grid::drop_some_non_integer_points().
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

// Universe and empty grid.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
integer_restriction_preserves_empty_and_integralizes_universe() {
  Variable A(0);

  Grid gr1(1);

  Grid gr2(1, EMPTY);

  gr1.drop_some_non_integer_points(ANY_COMPLEXITY);
  gr2.drop_some_non_integer_points(ANY_COMPLEXITY);
  Grid known_gr1(1);
  known_gr1.add_congruence(A %= 0);
  bool ok = (gr2.is_empty() && gr1 == known_gr1);
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// 0-dimension grids.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
integer_restriction_preserves_zero_dimensional_grids() {
  Grid gr1(0);

  Grid gr2(0, EMPTY);

  gr1.drop_some_non_integer_points(ANY_COMPLEXITY);
  gr2.drop_some_non_integer_points(ANY_COMPLEXITY);
  bool ok = (gr2.is_empty() && gr1.is_universe());
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// Non-relational test.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
integer_restriction_strengthens_scalar_periods() {
  Variable A(0);

  Grid gr1(1);
  Grid gr2(1);
  gr1.add_congruence(2*A %= 0);
  gr2.add_congruence((A %= 1) / 2);
  Grid known_gr1(1);
  known_gr1.add_congruence(A %= 0);
  Grid known_gr2(1);
  known_gr2.add_congruence((A %= 1) / 2);

  gr1.drop_some_non_integer_points(ANY_COMPLEXITY);
  gr2.drop_some_non_integer_points(ANY_COMPLEXITY);
  bool ok = (gr1 == known_gr1 && gr2 == known_gr2);
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
integer_restriction_strengthens_independent_coordinate_periods() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  Grid gr2(2);
  gr1.add_congruence(2*A %= 0);
  gr2.add_congruence((A %= 1) / 2);
  Grid known_gr1(2);
  Grid known_gr2(2);
  known_gr1.add_congruence(A %= 0);
  known_gr1.add_congruence(B %= 0);
  known_gr2.add_congruence((A %= 1) / 2);
  known_gr2.add_congruence(B %= 0);

  gr1.drop_some_non_integer_points(ANY_COMPLEXITY);
  gr2.drop_some_non_integer_points(ANY_COMPLEXITY);
  bool ok = (gr1 == known_gr1 && gr2 == known_gr2);

  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
integer_restriction_preserves_odd_coordinate_lattice() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence((A %= 1) / 2);
  gr.add_congruence((B %= 1) / 2);
  Grid known_gr(2);
  known_gr.add_congruence((A %= 1) / 2);
  known_gr.add_congruence((B %= 1) / 2);
  gr.drop_some_non_integer_points(ANY_COMPLEXITY);
  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr ***");

  return ok;
}

/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
integer_restriction_of_rational_relational_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(4, EMPTY);
  gr.add_grid_generator(grid_point((-2*A - C + 2*D), 2));
  gr.add_grid_generator(parameter(10*A, 2));
  gr.add_grid_generator(grid_line(2*B + C));
  gr.add_grid_generator(parameter(5*C, 2));
  gr.add_grid_generator(parameter(10*D, 2));
  Grid known_gr(gr);
  known_gr.add_congruence(A %= 0);
  known_gr.add_congruence(B %= 0);
  known_gr.add_congruence(C %= 0);
  known_gr.add_congruence(D %= 0);

  gr.drop_some_non_integer_points(ANY_COMPLEXITY);
  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr ***");

  return ok;
}

// Universe and empty grid with variable set A.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
selected_integer_restriction_integralizes_universe_axis() {
  Variable A(0);

  Grid gr1(1);

  Grid gr2(1, EMPTY);

  Variables_Set vars;
  vars.insert(A);

  gr1.drop_some_non_integer_points(vars, ANY_COMPLEXITY);
  gr2.drop_some_non_integer_points(vars, ANY_COMPLEXITY);
  Grid known_gr1(1);
  known_gr1.add_congruence(A %= 0);
  bool ok = (gr2.is_empty() && gr1 == known_gr1);
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// 0-dimension grids with empty variable set.

/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
empty_selection_preserves_zero_dimensional_grids() {
  Grid gr1(0);

  Grid gr2(0, EMPTY);

  Variables_Set vars;

  gr1.drop_some_non_integer_points(vars, ANY_COMPLEXITY);
  gr2.drop_some_non_integer_points(vars, ANY_COMPLEXITY);
  bool ok = (gr2.is_empty() && gr1.is_universe());
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// Non-relational test with variable set A.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
selected_integer_restriction_strengthens_scalar_periods() {
  Variable A(0);

  Grid gr1(1);
  Grid gr2(1);
  gr1.add_congruence(2*A %= 0);
  gr2.add_congruence((A %= 1) / 2);
  Grid known_gr1(1);
  known_gr1.add_congruence(A %= 0);
  Grid known_gr2(1);
  known_gr2.add_congruence((A %= 1) / 2);

  Variables_Set vars;
  vars.insert(A);

  gr1.drop_some_non_integer_points(vars, ANY_COMPLEXITY);
  gr2.drop_some_non_integer_points(vars, ANY_COMPLEXITY);
  bool ok = (gr1 == known_gr1 && gr2 == known_gr2);
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// Non-relational test with variable set A.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
selected_integer_restriction_preserves_unselected_coordinate() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  Grid gr2(2);
  gr1.add_congruence(2*A %= 0);
  gr2.add_congruence((A %= 1) / 2);
  Grid known_gr1(2);
  Grid known_gr2(2);
  known_gr1.add_congruence(A %= 0);
  known_gr2.add_congruence((A %= 1) / 2);

  Variables_Set vars;
  vars.insert(A);

  gr1.drop_some_non_integer_points(vars, ANY_COMPLEXITY);
  gr2.drop_some_non_integer_points(vars, ANY_COMPLEXITY);
  bool ok = (gr1 == known_gr1 && gr2 == known_gr2);

  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// Non-relational test with variable set A.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
selected_integrality_keeps_odd_unselected_coordinate() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence((B %= 1) / 2);
  Grid known_gr(2);
  known_gr.add_congruence(A %= 1);
  known_gr.add_congruence((B %= 1) / 2);

  Variables_Set vars;
  vars.insert(A);

  gr.drop_some_non_integer_points(vars, ANY_COMPLEXITY);
  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Relational test with variable set {A, C}.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
sparse_integrality_restricts_rational_relational_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(4, EMPTY);
  gr.add_grid_generator(grid_point((-2*A - C + 2*D), 2));
  gr.add_grid_generator(parameter(10*A, 2));
  gr.add_grid_generator(grid_line(2*B + C));
  gr.add_grid_generator(parameter(5*C, 2));
  gr.add_grid_generator(parameter(10*D, 2));
  Grid known_gr(gr);
  known_gr.add_congruence(A %= 0);
  known_gr.add_congruence(C %= 0);

  Variables_Set vars;
  vars.insert(A);
  vars.insert(C);

  gr.drop_some_non_integer_points(vars, ANY_COMPLEXITY);
  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr ***");

  return ok;
}

// Scalar residues are solved in the parameter, rather than by rounding points.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
scalar_integer_restriction_solves_parameter_residue() {
  Variable A(0);
  const Complexity_Class modes[] = {
    POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY
  };
  for (const auto mode : modes) {
    Grid odd_parameter(1, EMPTY);
    odd_parameter.add_grid_generator(grid_point(A, 2));
    odd_parameter.add_grid_generator(parameter(3*A, 2));
    Grid known_odd(1, EMPTY);
    known_odd.add_grid_generator(grid_point(2*A));
    known_odd.add_grid_generator(parameter(3*A));

    Grid ternary(1, EMPTY);
    ternary.add_grid_generator(grid_point(A, 3));
    ternary.add_grid_generator(parameter(2*A, 3));
    Grid known_ternary(1, EMPTY);
    known_ternary.add_grid_generator(grid_point(A));
    known_ternary.add_grid_generator(parameter(2*A));

    Grid reflected(1, EMPTY);
    reflected.add_grid_generator(grid_point(-A, 2));
    reflected.add_grid_generator(parameter(3*A, 2));
    Grid known_reflected(1, EMPTY);
    known_reflected.add_grid_generator(grid_point(A));
    known_reflected.add_grid_generator(parameter(3*A));

    Grid impossible(1, EMPTY);
    impossible.add_grid_generator(grid_point(A, 2));
    impossible.add_grid_generator(parameter(A));

    odd_parameter.drop_some_non_integer_points(mode);
    ternary.drop_some_non_integer_points(mode);
    reflected.drop_some_non_integer_points(mode);
    impossible.drop_some_non_integer_points(mode);
    if (odd_parameter != known_odd || ternary != known_ternary
        || reflected != known_reflected || !impossible.is_empty()) {
      return false;
    }
  }
  return true;
}

// The shared parameter satisfies n == 1 (mod 2) and n == 1 (mod 3).
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
shared_parameter_integer_restriction_combines_coprime_residues() {
  Variable A(0);
  Variable B(1);
  Grid source(2, EMPTY);
  source.add_grid_generator(grid_point(3*A + 2*B, 6));
  source.add_grid_generator(parameter(9*A + 4*B, 6));
  Grid known_a(2, EMPTY);
  known_a.add_grid_generator(grid_point(2*A + B));
  known_a.add_grid_generator(parameter(9*A + 4*B, 3));
  Grid known_b(2, EMPTY);
  known_b.add_grid_generator(grid_point(2*A + B));
  known_b.add_grid_generator(parameter(9*A + 4*B, 2));
  Grid known_all(2, EMPTY);
  known_all.add_grid_generator(grid_point(2*A + B));
  known_all.add_grid_generator(parameter(9*A + 4*B));
  const Grid saved(source);
  const Complexity_Class modes[] = {
    POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY
  };
  for (const auto mode : modes) {
    Grid only_a(source);
    Grid only_b(source);
    Grid all(source);
    only_a.drop_some_non_integer_points(Variables_Set(A), mode);
    only_b.drop_some_non_integer_points(Variables_Set(B), mode);
    all.drop_some_non_integer_points(mode);
    if (only_a != known_a || only_b != known_b || all != known_all) {
      return false;
    }
    only_a.drop_some_non_integer_points(Variables_Set(B), mode);
    only_b.drop_some_non_integer_points(Variables_Set(A), mode);
    all.drop_some_non_integer_points(mode);
    if (only_a != known_all || only_b != known_all || all != known_all) {
      return false;
    }
  }
  return source == saved;
}

// Each coordinate can be integral separately, but their parities conflict.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
incompatible_coordinate_parities_make_integer_restriction_empty() {
  Variable A(0);
  Variable B(1);
  Grid source(2, EMPTY);
  source.add_grid_generator(grid_point(A, 2));
  source.add_grid_generator(parameter(A + B, 2));
  Grid known_a(2, EMPTY);
  known_a.add_grid_generator(grid_point(2*A + B, 2));
  known_a.add_grid_generator(parameter(A + B));
  Grid known_b(2, EMPTY);
  known_b.add_grid_generator(grid_point(A, 2));
  known_b.add_grid_generator(parameter(A + B));
  Grid only_a(source);
  Grid only_b(source);
  only_a.drop_some_non_integer_points(Variables_Set(A));
  only_b.drop_some_non_integer_points(Variables_Set(B));
  bool ok = (only_a == known_a && only_b == known_b);
  only_a.drop_some_non_integer_points(Variables_Set(B));
  only_b.drop_some_non_integer_points(Variables_Set(A));
  Grid all(source);
  all.drop_some_non_integer_points();
  return ok && only_a.is_empty() && only_b.is_empty() && all.is_empty();
}

// Integrality changes continuous support into an integer lattice.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
integer_restriction_turns_continuous_support_into_lattice() {
  Variable A(0);
  Variable B(1);
  Grid source(2, EMPTY);
  source.add_grid_generator(grid_point(A + B, 6));
  source.add_grid_generator(parameter(A + B, 3));
  source.add_grid_generator(grid_line(A - B));
  // A + B ranges over (1 + 2*n)/3.  If both coordinates are integral,
  // n == 1 (mod 3), so the sum is odd.
  Grid known_all(2, EMPTY);
  known_all.add_grid_generator(grid_point(A));
  known_all.add_grid_generator(parameter(A - B));
  known_all.add_grid_generator(parameter(2*A));
  // With only A integral, A=k and B=1/3-k+2*n/3.
  Grid known_a(2, EMPTY);
  known_a.add_grid_generator(grid_point(B, 3));
  known_a.add_grid_generator(parameter(A - B));
  known_a.add_grid_generator(parameter(2*B, 3));
  Grid only_a(source);
  Grid all(source);
  only_a.drop_some_non_integer_points(Variables_Set(A));
  all.drop_some_non_integer_points();
  bool ok = (only_a == known_a && all == known_all);
  only_a.drop_some_non_integer_points(Variables_Set(B));
  return ok && only_a == known_all;
}

// A sparse variable selection must preserve the unselected frame.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
sparse_integer_selection_preserves_unselected_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Grid source(4, EMPTY);
  source.add_grid_generator(grid_point(3*A + 3*B + 2*C, 6));
  source.add_grid_generator(parameter(9*A + 4*C, 6));
  source.add_grid_generator(grid_line(D));
  Grid known(4, EMPTY);
  known.add_grid_generator(grid_point(4*A + B + 2*C, 2));
  known.add_grid_generator(parameter(9*A + 4*C));
  known.add_grid_generator(grid_line(D));
  Variables_Set selected;
  selected.insert(A);
  selected.insert(C);
  Grid restricted(source);
  restricted.drop_some_non_integer_points(selected);
  bool ok = (restricted == known);
  restricted.drop_some_non_integer_points(Variables_Set(B));
  Grid all(source);
  all.drop_some_non_integer_points();
  return ok && restricted.is_empty() && all.is_empty()
    && source.space_dimension() == 4;
}

// Pending compatible and incompatible congruences after both caches exist.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
pending_congruences_change_integer_restriction_feasibility() {
  Variable A(0);
  Variable B(1);
  Grid source(2, EMPTY);
  source.add_grid_generator(grid_point(3*A + 2*B, 6));
  source.add_grid_generator(parameter(9*A + 4*B, 6));
  source.minimized_congruences();
  source.minimized_grid_generators();
  const Grid saved(source);
  Grid compatible(source);
  compatible.add_congruence((B %= 1) / 2);
  compatible.drop_some_non_integer_points();
  Grid known(2, EMPTY);
  known.add_grid_generator(grid_point(2*A + B));
  known.add_grid_generator(parameter(9*A + 4*B));
  Grid incompatible(source);
  incompatible.add_congruence((B %= 0) / 2);
  incompatible.drop_some_non_integer_points();
  // B=(1+2*n)/3 can be an odd integer but never an even integer.
  return compatible == known && incompatible.is_empty() && source == saved;
}

// Empty selections are identities; invalid selections throw even on emptiness.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
empty_integer_selection_is_identity_and_invalid_selection_throws() {
  Variable A(0);
  Variable B(1);
  Grid source(1, EMPTY);
  source.add_grid_generator(grid_point(A, 2));
  source.add_grid_generator(parameter(3*A, 2));
  const Grid saved(source);
  source.drop_some_non_integer_points(Variables_Set());
  bool ok = (source == saved);
  for (const auto kind : {EMPTY, UNIVERSE}) {
    Grid gr(1, kind);
    const Grid before(gr);
    bool caught = false;
    try {
      gr.drop_some_non_integer_points(Variables_Set(B));
    }
    catch (const std::invalid_argument&) {
      caught = true;
    }
    ok = ok && caught && gr.space_dimension() == 1 && gr == before;
  }
  bool caught = false;
  try {
    source.drop_some_non_integer_points(Variables_Set(B));
  }
  catch (const std::invalid_argument&) {
    caught = true;
  }
  return ok && caught && source == saved;
}

// Two independent parameters: n == 1 (mod 6), and m must be even.
/*! dropnonintegerpoints1 behavior checks.
 * @verifies PPL-SPEC-001304
 */
bool
independent_parameter_restrictions_commute() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Grid source(3, EMPTY);
  source.add_grid_generator(grid_point(3*A + 2*B, 6));
  source.add_grid_generator(parameter(9*A + 4*B, 6));
  source.add_grid_generator(parameter(B + C, 2));
  Grid known(3, EMPTY);
  known.add_grid_generator(grid_point(2*A + B));
  known.add_grid_generator(parameter(9*A + 4*B));
  known.add_grid_generator(parameter(B + C));
  Grid all(source);
  all.drop_some_non_integer_points();
  Grid forward(source);
  forward.drop_some_non_integer_points(Variables_Set(A));
  forward.drop_some_non_integer_points(Variables_Set(B));
  Grid backward(source);
  backward.drop_some_non_integer_points(Variables_Set(C));
  backward.drop_some_non_integer_points(Variables_Set(B));
  backward.drop_some_non_integer_points(Variables_Set(A));
  return all == known && forward == known && backward == known;
}

} // namespace

BEGIN_MAIN
  DO_TEST(integer_restriction_preserves_empty_and_integralizes_universe);
  DO_TEST(integer_restriction_preserves_zero_dimensional_grids);
  DO_TEST(integer_restriction_strengthens_scalar_periods);
  DO_TEST(integer_restriction_strengthens_independent_coordinate_periods);
  DO_TEST(integer_restriction_preserves_odd_coordinate_lattice);
  DO_TEST(integer_restriction_of_rational_relational_grid);
  DO_TEST(selected_integer_restriction_integralizes_universe_axis);
  DO_TEST(empty_selection_preserves_zero_dimensional_grids);
  DO_TEST(selected_integer_restriction_strengthens_scalar_periods);
  DO_TEST(selected_integer_restriction_preserves_unselected_coordinate);
  DO_TEST(selected_integrality_keeps_odd_unselected_coordinate);
  DO_TEST(sparse_integrality_restricts_rational_relational_grid);
  DO_TEST(scalar_integer_restriction_solves_parameter_residue);
  DO_TEST(shared_parameter_integer_restriction_combines_coprime_residues);
  DO_TEST(incompatible_coordinate_parities_make_integer_restriction_empty);
  DO_TEST(integer_restriction_turns_continuous_support_into_lattice);
  DO_TEST(sparse_integer_selection_preserves_unselected_frame);
  DO_TEST(pending_congruences_change_integer_restriction_feasibility);
  DO_TEST(empty_integer_selection_is_identity_and_invalid_selection_throws);
  DO_TEST(independent_parameter_restrictions_commute);
END_MAIN

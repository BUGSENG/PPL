/* Test Grid::relation_with(g).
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

namespace {

// Empty grid and point.
/*!
  @verifies PPL-SPEC-001258
*/
bool
empty_grid_subsumes_no_grid_point() {
  Variable A(0);

  Grid gr(2, EMPTY);
  print_congruences(gr, "*** gr ***");

  bool ok = (gr.relation_with(grid_point(A)) == Poly_Gen_Relation::nothing());

  return ok;
}

// Universe and point.
/*!
  @verifies PPL-SPEC-001258
*/
bool
universe_subsumes_every_grid_point() {
  Variable A(0);

  Grid gr(2);
  print_congruences(gr, "*** gr ***");

  bool ok = (gr.relation_with(grid_point(A)) == Poly_Gen_Relation::subsumes());

  return ok;
}

// Lined grid and point.
/*!
  @verifies PPL-SPEC-001258
*/
bool
mixed_line_and_point_grid_subsumes_member_point() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_point(B));
  gs.insert(grid_line(A));

  Grid gr(gs);
  print_congruences(gr, "*** gr ***");

  bool ok
    = (gr.relation_with(grid_point(A + B)) == Poly_Gen_Relation::subsumes());

  return ok;
}

// Equality and point.
/*!
  @verifies PPL-SPEC-001258
*/
bool
coordinate_equality_excludes_nonmember_grid_point() {
  Variable A(0);

  Grid gr(2);
  gr.add_constraint(A == 0);
  print_congruences(gr, "*** gr ***");

  bool ok
    = (gr.relation_with(grid_point(2*A)) == Poly_Gen_Relation::nothing());

  return ok;
}

// Congruences and points.
/*!
  @verifies PPL-SPEC-001258
*/
bool
periodic_difference_distinguishes_grid_point_residues() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence((A - B %= 1) / 2);
  gr.add_congruence((A %= 1) / 3);
  print_congruences(gr, "*** gr ***");

  bool ok = (gr.relation_with(grid_point()) == Poly_Gen_Relation::nothing()
             && gr.relation_with(grid_point(-B)) == Poly_Gen_Relation::nothing());

  return ok;
}

// Congruence and parameter.
/*!
  @verifies PPL-SPEC-001258
*/
bool
half_integral_congruence_subsumes_matching_parameter() {
  Variable A(0);

  Grid gr(2);
  gr.add_congruence(2*A %= 0);
  print_congruences(gr, "*** gr ***");

  bool ok
    = (gr.relation_with(parameter(A, 2)) == Poly_Gen_Relation::subsumes());

  return ok;
}

// Congruence and line.
/*!
  @verifies PPL-SPEC-001258
*/
bool
periodic_congruence_does_not_subsume_continuous_grid_line() {
  Variable A(0);

  Grid gr(2);
  gr.add_congruence(2*A %= 0);
  print_congruences(gr, "*** gr ***");

  bool ok = (gr.relation_with(grid_line(A)) == Poly_Gen_Relation::nothing());

  return ok;
}

// Space dimension exception.
/*!
  @verifies PPL-SPEC-001258
*/
bool
grid_generator_relation_rejects_dimension_mismatch() {
  Variable A(0);
  Variable C(2);

  Grid gr(2);

  try {
    gr.relation_with(grid_line(A + C));
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Zero dimension universe grid.
/*!
  @verifies PPL-SPEC-001258
*/
bool
zero_dimensional_universe_subsumes_grid_origin() {
  Grid gr(0);

  bool ok = (gr.relation_with(grid_point()) == Poly_Gen_Relation::subsumes());

  return ok;
}

// Empty grid and point.
/*!
  @verifies PPL-SPEC-001259
*/
bool
empty_grid_subsumes_no_polyhedral_point() {
  Variable A(0);

  Grid gr(2, EMPTY);
  print_congruences(gr, "*** gr ***");

  bool ok = (gr.relation_with(point(A)) == Poly_Gen_Relation::nothing());

  return ok;
}

// Universe and point.
/*!
  @verifies PPL-SPEC-001259
*/
bool
universe_subsumes_every_polyhedral_point() {
  Variable A(0);

  Grid gr(2);
  print_congruences(gr, "*** gr ***");

  bool ok = (gr.relation_with(point(A)) == Poly_Gen_Relation::subsumes());

  return ok;
}

// Lined grid and point.
/*!
  @verifies PPL-SPEC-001259
*/
bool
mixed_line_and_point_grid_subsumes_polyhedral_point() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_point(B));
  gs.insert(grid_line(A));

  Grid gr(gs);
  print_congruences(gr, "*** gr ***");

  bool ok
    = (gr.relation_with(point(A + B)) == Poly_Gen_Relation::subsumes());

  return ok;
}

// Equality and point.
/*!
  @verifies PPL-SPEC-001259
*/
bool
coordinate_equality_excludes_nonmember_polyhedral_point() {
  Variable A(0);

  Grid gr(2);
  gr.add_constraint(A == 0);
  print_congruences(gr, "*** gr ***");

  bool ok
    = (gr.relation_with(point(2*A)) == Poly_Gen_Relation::nothing());

  return ok;
}

// Congruences and points.
/*!
  @verifies PPL-SPEC-001259
*/
bool
periodic_difference_distinguishes_polyhedral_point_residues() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence((A - B %= 1) / 2);
  gr.add_congruence((A %= 1) / 3);
  print_congruences(gr, "*** gr ***");

  bool ok = (gr.relation_with(point()) == Poly_Gen_Relation::nothing()
             && gr.relation_with(point(-B)) == Poly_Gen_Relation::nothing());

  return ok;
}

// Congruence and parameter.
/*!
  @verifies PPL-SPEC-001259
*/
bool
periodic_congruence_does_not_subsume_ray() {
  Variable A(0);

  Grid gr(2);
  gr.add_congruence(2*A %= 0);
  print_congruences(gr, "*** gr ***");

  bool ok
    = (gr.relation_with(ray(A)) == Poly_Gen_Relation::nothing());

  return ok;
}

// Congruence and line.
/*!
  @verifies PPL-SPEC-001259
*/
bool
periodic_congruence_does_not_subsume_polyhedral_line() {
  Variable A(0);

  Grid gr(2);
  gr.add_congruence(2*A %= 0);
  print_congruences(gr, "*** gr ***");

  bool ok = (gr.relation_with(line(A)) == Poly_Gen_Relation::nothing());

  return ok;
}

// Space dimension exception.
/*!
  @verifies PPL-SPEC-001259
*/
bool
polyhedral_generator_relation_rejects_dimension_mismatch() {
  Variable A(0);
  Variable C(2);

  Grid gr(2);

  try {
    gr.relation_with(line(A + C));
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Zero dimension universe grid.
/*!
  @verifies PPL-SPEC-001259
*/
bool
zero_dimensional_universe_subsumes_polyhedral_origin() {
  Grid gr(0);

  bool ok = (gr.relation_with(point()) == Poly_Gen_Relation::subsumes());

  return ok;
}

// Lined grid and line.
/*!
  @verifies PPL-SPEC-001259
*/
bool
line_subsumption_distinguishes_continuous_and_periodic_directions() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_point(B));
  gs.insert(grid_line(A));

  Grid gr(gs);
  print_congruences(gr, "*** gr ***");

  bool ok
    = (gr.relation_with(line(A + B)) == Poly_Gen_Relation::nothing()
       && gr.relation_with(line(A)) == Poly_Gen_Relation::subsumes());

  return ok;
}

// Lined grid and line.
/*!
  @verifies PPL-SPEC-001259
*/
bool
closure_point_subsumption_matches_grid_membership() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_point(B));
  gs.insert(grid_line(A));

  Grid gr(gs);
  print_congruences(gr, "*** gr ***");

  bool ok
    = (gr.relation_with(closure_point(A + B)) == Poly_Gen_Relation::subsumes()
       && gr.relation_with(closure_point(A)) == Poly_Gen_Relation::subsumes());

  return ok;
}


// Query before inspecting congruences: generator-built representations must
// answer from the same literal lattice as an already materialized copy.
/* @verifies PPL-SPEC-001258
   @verifies PPL-SPEC-001259 */
template <typename G>
bool
literal_grid_generator_relation(const Grid& gr, const G& g,
                                bool subsumed, const char* label) {
  if (gr.space_dimension() != g.space_dimension()) {
    nout << label << ": generator dimension differs from grid" << endl;
    return false;
  }
  const Poly_Gen_Relation expected = subsumed
    ? Poly_Gen_Relation::subsumes() : Poly_Gen_Relation::nothing();
  const Poly_Gen_Relation actual = gr.relation_with(g);
  using namespace IO_Operators;
  nout << label << ": actual=" << actual << ", expected=" << expected << endl;
  return actual == expected;
}

/* @verifies PPL-SPEC-001258
   @verifies PPL-SPEC-001259 */
bool
literal_grid_queries_preserved(const Grid& gr, const Grid& saved) {
  return gr == saved && gr.OK() && saved.OK();
}

// (A,B) = (1/2,1/3) + k*(2,3), with integral k.
/*!
  \brief Check rational rank one grid point membership.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001258
*/
bool
rational_rank_one_grid_point_membership() {
  const Variable A(0), B(1);
  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(3*A + 2*B, 6));
  gr.add_grid_generator(parameter(2*A + 3*B));
  const Grid saved(gr);
  bool ok = literal_grid_generator_relation(gr, grid_point(3*A + 2*B, 6),
                                            true, "rank-one rational anchor");
  ok &= literal_grid_generator_relation(gr, grid_point(15*A + 20*B, 6),
                                        true, "rank-one positive period");
  ok &= literal_grid_generator_relation(gr, grid_point(-9*A - 16*B, 6),
                                        true, "rank-one negative period");
  ok &= literal_grid_generator_relation(gr, grid_point(9*A + 11*B, 6),
                                        false, "rank-one half period");
  ok &= literal_grid_generator_relation(gr, grid_point(3*A + 3*B, 6),
                                        false, "rank-one off affine line");
  return literal_grid_queries_preserved(gr, saved) && ok;
}

// Relative to (1/3,1/2), x=2*m+n and y=m+3*n.
// Hence m=(3*x-y)/5 and n=(-x+2*y)/5 must both be integers.
/*!
  \brief Check skew rank two ordinary point membership.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
bool
skew_rank_two_ordinary_point_membership() {
  const Variable A(0), B(1);
  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(2*A + 3*B, 6));
  gr.add_grid_generator(parameter(2*A + B));
  gr.add_grid_generator(parameter(A + 3*B));
  const Grid saved(gr);
  bool ok = literal_grid_generator_relation(gr, point(2*A + 3*B, 6),
                                            true, "skew rational anchor");
  ok &= literal_grid_generator_relation(gr, point(14*A + 9*B, 6),
                                        true, "skew first basis translate");
  ok &= literal_grid_generator_relation(gr, closure_point(8*A + 21*B, 6),
                                        true, "skew second basis closure");
  ok &= literal_grid_generator_relation(gr, grid_point(8*A - 9*B, 6),
                                        true, "skew difference translate");
  ok &= literal_grid_generator_relation(gr, point(32*A + 3*B, 6),
                                        true, "skew determinant translate");
  ok &= literal_grid_generator_relation(gr, point(8*A + 3*B, 6),
                                        false, "skew missing first coset");
  ok &= literal_grid_generator_relation(gr, closure_point(2*A + 9*B, 6),
                                        false, "skew missing second coset");
  return literal_grid_queries_preserved(gr, saved) && ok;
}

// p=(1/2,1/3,1/5), with differences (m,m+2*n,n), m,n integral.
/*!
  \brief Check rank two rational plane membership.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
bool
rank_two_rational_plane_membership() {
  const Variable A(0), B(1), C(2);
  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(15*A + 10*B + 6*C, 30));
  gr.add_grid_generator(parameter(A + B + 0*C));
  gr.add_grid_generator(parameter(2*B + C));
  const Grid saved(gr);
  bool ok = literal_grid_generator_relation(gr, grid_point(15*A + 10*B + 6*C, 30),
                                            true, "plane rational anchor");
  ok &= literal_grid_generator_relation(gr, point(45*A + 100*B + 36*C, 30),
                                        true, "plane two integral indices");
  ok &= literal_grid_generator_relation(gr, closure_point(-15*A + 100*B + 66*C, 30),
                                        true, "plane signed integral indices");
  ok &= literal_grid_generator_relation(gr, grid_point(15*A + 40*B + 6*C, 30),
                                        false, "point outside affine plane");
  ok &= literal_grid_generator_relation(gr, point(30*A + 25*B + 6*C, 30),
                                        false, "half first plane period");
  ok &= literal_grid_generator_relation(gr, closure_point(15*A + 40*B + 21*C, 30),
                                        false, "half second plane period");
  return literal_grid_queries_preserved(gr, saved) && ok;
}

// Rational parameters add integer translates, while rays/lines add continua.
/*!
  \brief Check rational parameter divisibility and continuity.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
bool
rational_parameter_divisibility_and_continuity() {
  const Variable A(0), B(1);
  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(A - 3*B, 6));
  gr.add_grid_generator(parameter(2*A + 4*B, 3));
  const Grid saved(gr);
  bool ok = literal_grid_generator_relation(gr, parameter(2*A + 4*B, 3),
                                            true, "full rational period");
  ok &= literal_grid_generator_relation(gr, parameter(4*A + 8*B, 3),
                                        true, "multiple rational period");
  ok &= literal_grid_generator_relation(gr, parameter(-2*A - 4*B, 3),
                                        true, "negative rational period");
  ok &= literal_grid_generator_relation(gr, parameter(A + 2*B, 3),
                                        false, "proper half period");
  ok &= literal_grid_generator_relation(gr, parameter(A + 0*B),
                                        false, "off-line parameter");
  ok &= literal_grid_generator_relation(gr, ray(2*A + 4*B),
                                        false, "discrete period is not a ray");
  ok &= literal_grid_generator_relation(gr, line(2*A + 4*B),
                                        false, "discrete period is not a line");
  return literal_grid_queries_preserved(gr, saved) && ok;
}

// Differences satisfy x+y=z and z=2*k; x-y is unrestricted.
/*!
  \brief Check mixed line and period generator directions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
bool
mixed_line_and_period_generator_directions() {
  const Variable A(0), B(1), C(2);
  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(15*A + 10*B + 6*C, 30));
  gr.add_grid_generator(grid_line(A - B + 0*C));
  gr.add_grid_generator(parameter(A + B + 2*C));
  const Grid saved(gr);
  bool ok = literal_grid_generator_relation(gr, line(A - B + 0*C),
                                            true, "continuous difference line");
  ok &= literal_grid_generator_relation(gr, ray(-A + B + 0*C),
                                        true, "opposite continuous ray");
  ok &= literal_grid_generator_relation(gr, grid_line(A - B + 0*C),
                                        true, "grid line in continuous part");
  ok &= literal_grid_generator_relation(gr, parameter(2*A + 2*C),
                                        true, "period plus free line");
  ok &= literal_grid_generator_relation(gr, parameter(A - B + 0*C, 2),
                                        true, "rational part of free line");
  ok &= literal_grid_generator_relation(gr, parameter(A + B + 2*C, 2),
                                        false, "odd discrete normal coordinate");
  ok &= literal_grid_generator_relation(gr, grid_line(A + B + 2*C),
                                        false, "period not continuous");
  ok &= literal_grid_generator_relation(gr, ray(A + B + 2*C),
                                        false, "period not an ordinary ray");
  return literal_grid_queries_preserved(gr, saved) && ok;
}

// Two continuous plane directions leave z-x-y as a discrete even residue.
/*!
  \brief Check continuous plane with discrete normal points.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
bool
continuous_plane_with_discrete_normal_points() {
  const Variable A(0), B(1), C(2);
  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(15*A + 10*B + 6*C, 30));
  gr.add_grid_generator(grid_line(A + C));
  gr.add_grid_generator(grid_line(B + C));
  gr.add_grid_generator(parameter(2*C));
  const Grid saved(gr);
  bool ok = literal_grid_generator_relation(gr, point(30*A + 20*B + 31*C, 30),
                                            true, "rational continuous plane translate");
  ok &= literal_grid_generator_relation(gr, grid_point(15*A + 10*B + 66*C, 30),
                                        true, "positive discrete normal period");
  ok &= literal_grid_generator_relation(gr, closure_point(15*A + 10*B - 54*C, 30),
                                        true, "negative discrete normal period");
  ok &= literal_grid_generator_relation(gr, point(15*A + 10*B + 36*C, 30),
                                        false, "odd normal residue");
  ok &= literal_grid_generator_relation(gr, closure_point(15*A + 10*B + 21*C, 30),
                                        false, "fractional normal residue");
  ok &= literal_grid_generator_relation(gr, point(30*A + 10*B + 21*C, 30),
                                        true, "half continuous plane direction");
  return literal_grid_queries_preserved(gr, saved) && ok;
}

// A cached lattice query changes after insertion of the missing half period.
/*!
  \brief Check relation refresh after parameter extension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
bool
relation_refresh_after_parameter_extension() {
  const Variable A(0), B(1);
  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(3*A + 2*B, 6));
  gr.add_grid_generator(parameter(2*A + 3*B));
  const Grid saved(gr);
  bool ok = literal_grid_generator_relation(gr, point(9*A + 11*B, 6),
                                            false, "half period before extension");
  gr.add_grid_generator(parameter(2*A + 3*B, 2));
  ok &= literal_grid_generator_relation(gr, point(9*A + 11*B, 6),
                                        true, "half period after extension");
  ok &= literal_grid_generator_relation(gr, closure_point(12*A + 13*B, 12),
                                        false, "quarter period after extension");
  ok &= literal_grid_generator_relation(gr, parameter(2*A + 3*B, 2),
                                        true, "new half period direction");
  ok &= literal_grid_generator_relation(saved, point(9*A + 11*B, 6),
                                        false, "saved old phase remains discrete");
  Grid expected(2, EMPTY);
  expected.add_grid_generator(grid_point(3*A + 2*B, 6));
  expected.add_grid_generator(parameter(2*A + 3*B, 2));
  return gr == expected && gr.OK() && saved.OK() && ok;
}

// Adding a line permits every real translate, not only the prior integer ones.
/*!
  \brief Check relation refresh after line extension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
bool
relation_refresh_after_line_extension() {
  const Variable A(0), B(1);
  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(3*A + 2*B, 6));
  gr.add_grid_generator(parameter(2*A + 3*B));
  const Grid saved(gr);
  bool ok = literal_grid_generator_relation(gr, grid_line(2*A + 3*B),
                                            false, "discrete direction before line");
  gr.add_grid_generator(grid_line(2*A + 3*B));
  ok &= literal_grid_generator_relation(gr, ray(2*A + 3*B),
                                        true, "continuous direction after line");
  ok &= literal_grid_generator_relation(gr, point(7*A + 8*B, 6),
                                        true, "third-period point after line");
  ok &= literal_grid_generator_relation(gr, point(9*A + 2*B, 6),
                                        false, "off-line point after extension");
  ok &= literal_grid_generator_relation(gr, parameter(2*A + 3*B, 2),
                                        true, "half-period parameter after line");
  ok &= literal_grid_generator_relation(saved, ray(2*A + 3*B),
                                        false, "saved discrete ray relation");
  Grid expected(2, EMPTY);
  expected.add_grid_generator(grid_point(3*A + 2*B, 6));
  expected.add_grid_generator(grid_line(2*A + 3*B));
  return gr == expected && gr.OK() && saved.OK() && ok;
}

// The first point establishes an anchor; the second gives its exact difference.
/*!
  \brief Check empty point then lattice relation history.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
bool
empty_point_then_lattice_relation_history() {
  const Variable A(0), B(1), C(2);
  Grid gr(3, EMPTY);
  bool ok = literal_grid_generator_relation(gr, grid_point(15*A + 10*B + 6*C, 30),
                                            false, "empty rational-point relation");
  gr.add_grid_generator(grid_point(15*A + 10*B + 6*C, 30));
  const Grid singleton(gr);
  ok &= literal_grid_generator_relation(gr, closure_point(15*A + 10*B + 6*C, 30),
                                        true, "first rational point closure");
  ok &= literal_grid_generator_relation(gr, line(2*A - B + 3*C),
                                        false, "singleton has no line");
  gr.add_grid_generator(grid_point(75*A - 20*B + 96*C, 30));
  ok &= literal_grid_generator_relation(gr, grid_point(75*A - 20*B + 96*C, 30),
                                        true, "second point becomes lattice translate");
  ok &= literal_grid_generator_relation(gr, point(45*A - 5*B + 51*C, 30),
                                        false, "two-point midpoint not a lattice point");
  ok &= literal_grid_generator_relation(gr, parameter(2*A - B + 3*C),
                                        true, "difference of the two points");
  ok &= literal_grid_generator_relation(singleton, grid_point(75*A - 20*B + 96*C, 30),
                                        false, "saved singleton excludes second point");
  Grid expected(3, EMPTY);
  expected.add_grid_generator(grid_point(15*A + 10*B + 6*C, 30));
  expected.add_grid_generator(parameter(2*A - B + 3*C));
  return gr == expected && gr.OK() && singleton.OK() && ok;
}

// The continuous affine plane is C-A+B=1/30, with either direction allowed.
/*!
  \brief Check rational affine hyperplane generator orientations.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
bool
rational_affine_hyperplane_generator_orientations() {
  const Variable A(0), B(1), C(2);
  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(15*A + 10*B + 6*C, 30));
  gr.add_grid_generator(grid_line(A + C));
  gr.add_grid_generator(grid_line(B - C));
  const Grid saved(gr);
  bool ok = literal_grid_generator_relation(gr, closure_point(30*A + 20*B + 11*C, 30),
                                            true, "rational affine-plane closure");
  ok &= literal_grid_generator_relation(gr, point(-15*A + 10*B - 24*C, 30),
                                        true, "negative affine-plane translate");
  ok &= literal_grid_generator_relation(gr, closure_point(15*A + 10*B + 36*C, 30),
                                        false, "closure outside affine plane");
  ok &= literal_grid_generator_relation(gr, ray(A + C),
                                        true, "positive continuous direction");
  ok &= literal_grid_generator_relation(gr, ray(-A - C),
                                        true, "negative continuous direction");
  ok &= literal_grid_generator_relation(gr, line(B - C),
                                        true, "second continuous direction");
  ok &= literal_grid_generator_relation(gr, ray(C),
                                        false, "normal ray leaves plane");
  ok &= literal_grid_generator_relation(gr, grid_line(C),
                                        false, "normal grid line leaves plane");
  return literal_grid_queries_preserved(gr, saved) && ok;
}

} // namespace


namespace {
/*!
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
Grid coupled_rational_query_grid() {
  const Variable A(0),B(1),C(2);Grid result(3,EMPTY);
  result.add_grid_generator(grid_point(6*A+4*B-3*C,12));
  result.add_grid_generator(parameter(4*A+3*B,6));
  result.add_grid_generator(parameter(2*A-4*B+9*C,12));
  return result;
}

/*! @verifies PPL-SPEC-001258 */
bool coupled_lattice_points_have_independent_integer_coordinates_and_affine_obstructions() {
  const Variable A(0),B(1),C(2);const Grid input(coupled_rational_query_grid()),saved(input);
  for (int n : {-2,-1,0,1,2})for (int m : {-2,-1,0,1,2}) {
    const Grid_Generator member=grid_point((6+8*n+2*m)*A+(4+6*n-4*m)*B+(-3+9*m)*C,12);
    if (input.relation_with(member)!=Poly_Gen_Relation::subsumes())return false;
  }
  // Adding e_A changes27A-36B-22C from7 to34, so it leaves the plane.
  const Grid_Generator outside=grid_point(18*A+4*B-3*C,12);
  return input.relation_with(outside)==Poly_Gen_Relation::nothing()
    && input==saved && input.OK();
}
/*! @verifies PPL-SPEC-001258 */
bool rational_parameter_membership_distinguishes_integer_steps_from_continuous_lines() {
  const Variable A(0),B(1),C(2);const Grid input(coupled_rational_query_grid()),saved(input);
  for (int n : {-2,-1,0,1,2})for (int m : {-2,-1,0,1,2}) {
    const Grid_Generator step=parameter((8*n+2*m)*A+(6*n-4*m)*B+9*m*C,12);
    if (input.relation_with(step)!=Poly_Gen_Relation::subsumes())return false;
  }
  // Independent u,v coordinates force u/2 to have a noninteger first index.
  return input.relation_with(parameter(4*A+3*B,12))==Poly_Gen_Relation::nothing()
    && input.relation_with(grid_line(4*A+3*B))==Poly_Gen_Relation::nothing()
    && input.relation_with(grid_line(2*A-4*B+9*C))==Poly_Gen_Relation::nothing()
    && input==saved && input.OK();
}
/*! @verifies PPL-SPEC-001258 */
bool releasing_one_lattice_direction_leaves_the_other_index_discrete() {
  const Variable A(0),B(1),C(2);Grid input(coupled_rational_query_grid());
  input.add_grid_generator(grid_line(4*A+3*B));const Grid saved(input);
  const Grid_Generator on=grid_point(10*A+7*B-3*C,12);
  // Use integral numerators for p+v/2: (14,4,3)/24.
  const Grid_Generator half_v=grid_point(14*A+4*B+3*C,24);
  return input.relation_with(on)==Poly_Gen_Relation::subsumes()
    && input.relation_with(parameter(4*A+3*B,12))==Poly_Gen_Relation::subsumes()
    && input.relation_with(grid_line(4*A+3*B))==Poly_Gen_Relation::subsumes()
    && input.relation_with(half_v)==Poly_Gen_Relation::nothing()
    && input.relation_with(parameter(2*A-4*B+9*C,24))==Poly_Gen_Relation::nothing()
    && input==saved && input.OK();
}
/*! @verifies PPL-SPEC-001259 */
bool polyhedron_generator_queries_respect_discrete_steps_and_reject_wrong_dimensions() {
  const Variable A(0),B(1),C(2);Grid input(coupled_rational_query_grid());const Grid saved(input);
  for (bool closure : {false,true}) {
    const Generator member=closure ? closure_point(6*A+4*B-3*C,12) : point(6*A+4*B-3*C,12);
    if (input.relation_with(member)!=Poly_Gen_Relation::subsumes())return false;
  }
  if (input.relation_with(ray(4*A+3*B))!=Poly_Gen_Relation::nothing())return false;
  const Grid_Generator wrong=grid_point(Variable(3));bool caught=false;
  try { input.relation_with(wrong); }catch (const std::invalid_argument&) { caught=true; }
  if (!caught || input!=saved)return false;
  input.add_grid_generator(grid_line(4*A+3*B));
  return input.relation_with(ray(4*A+3*B))==Poly_Gen_Relation::subsumes()
    && input.relation_with(line(4*A+3*B))==Poly_Gen_Relation::subsumes() && input.OK();
}
/*! @verifies PPL-SPEC-001257 */
bool preferred_hyperplane_contract_requires_strict_grid_boundary_saturation() {
  const Variable A(0);Grid input(1);input.add_congruence((A==0)/0);const Grid saved(input);
  const Poly_Con_Relation observed=input.relation_with(A>0);
  const Poly_Con_Relation literal=Poly_Con_Relation::saturates()&&Poly_Con_Relation::is_disjoint();
  return observed==literal && input==saved && input.OK();
}
/*! @verifies PPL-SPEC-001257 */
bool independent_nnc_and_zero_dimensional_controls_follow_the_hyperplane_definition() {
  const Variable A(0);const Poly_Con_Relation literal=Poly_Con_Relation::saturates()&&Poly_Con_Relation::is_disjoint();
  for (dimension_type dim : {1U,3U}) {
    NNC_Polyhedron plane(dim);plane.add_constraint(A==0);
    if (plane.relation_with(A>0)!=literal || plane.relation_with(A<0)!=literal)return false;
  }
  return Grid(0).relation_with(Linear_Expression(0)>0)==literal;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_grid_subsumes_no_grid_point);
  DO_TEST(universe_subsumes_every_grid_point);
  DO_TEST(mixed_line_and_point_grid_subsumes_member_point);
  DO_TEST(coordinate_equality_excludes_nonmember_grid_point);
  DO_TEST(periodic_difference_distinguishes_grid_point_residues);
  DO_TEST(half_integral_congruence_subsumes_matching_parameter);
  DO_TEST(periodic_congruence_does_not_subsume_continuous_grid_line);
  DO_TEST(grid_generator_relation_rejects_dimension_mismatch);
  DO_TEST(zero_dimensional_universe_subsumes_grid_origin);
  DO_TEST(empty_grid_subsumes_no_polyhedral_point);
  DO_TEST(universe_subsumes_every_polyhedral_point);
  DO_TEST(mixed_line_and_point_grid_subsumes_polyhedral_point);
  DO_TEST(coordinate_equality_excludes_nonmember_polyhedral_point);
  DO_TEST(periodic_difference_distinguishes_polyhedral_point_residues);
  DO_TEST(periodic_congruence_does_not_subsume_ray);
  DO_TEST(periodic_congruence_does_not_subsume_polyhedral_line);
  DO_TEST(polyhedral_generator_relation_rejects_dimension_mismatch);
  DO_TEST(zero_dimensional_universe_subsumes_polyhedral_origin);
  DO_TEST(line_subsumption_distinguishes_continuous_and_periodic_directions);
  DO_TEST(closure_point_subsumption_matches_grid_membership);
  DO_TEST(rational_rank_one_grid_point_membership);
  DO_TEST(skew_rank_two_ordinary_point_membership);
  DO_TEST(rank_two_rational_plane_membership);
  DO_TEST(rational_parameter_divisibility_and_continuity);
  DO_TEST(mixed_line_and_period_generator_directions);
  DO_TEST(continuous_plane_with_discrete_normal_points);
  DO_TEST(relation_refresh_after_parameter_extension);
  DO_TEST(relation_refresh_after_line_extension);
  DO_TEST(empty_point_then_lattice_relation_history);
  DO_TEST(rational_affine_hyperplane_generator_orientations);
  DO_TEST(coupled_lattice_points_have_independent_integer_coordinates_and_affine_obstructions);
  DO_TEST(rational_parameter_membership_distinguishes_integer_steps_from_continuous_lines);
  DO_TEST(releasing_one_lattice_direction_leaves_the_other_index_discrete);
  DO_TEST(polyhedron_generator_queries_respect_discrete_steps_and_reject_wrong_dimensions);
  DO_TEST(preferred_hyperplane_contract_requires_strict_grid_boundary_saturation);
  DO_TEST(independent_nnc_and_zero_dimensional_controls_follow_the_hyperplane_definition);
END_MAIN

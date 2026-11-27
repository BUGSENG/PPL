/* Test Box::Box(const Polyhedron&, Complexity_Class).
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
#include <array>

namespace {

// The half-space x >= y has an unbounded projection on both coordinates.
// Its bounding box is the xy plane - the universal polyhedron.
/*! @verifies PPL-SPEC-001049 */
bool
relational_halfspace_has_universe_coordinate_hull() {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(x - y >= 0);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox nbox(ph);

  TBox known_box(2, UNIVERSE);

  bool ok = (nbox == known_box && pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(nbox, "*** nbox ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// A non-bounded closed polyhedron in 2D consisting of a wedge bounded
// by y >= 0 and x >= y.
/*! @verifies PPL-SPEC-001049 */
bool
nonnegative_wedge_implies_coordinate_lower_bounds() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);
  ph.add_constraint(x >= y);
  ph.add_constraint(y >= 0);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox nbox(ph);

  TBox known_box(2);
  known_box.add_constraint(x >= 0);
  known_box.add_constraint(y >= 0);

  bool ok = (nbox == known_box && pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(nbox, "*** nbox ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// A bounded non-rectangular closed polyhedron in 2D.
/*! @verifies PPL-SPEC-001049 */
bool
bounded_polygon_implies_fractional_coordinate_bounds() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);
  ph.add_constraint(3*x + y >= 2);
  ph.add_constraint(x <= 4);
  ph.add_constraint(y <= 4);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox nbox(ph);

  TBox known_box(2);
  known_box.add_constraint(3*x >= -2);
  known_box.add_constraint(x <= 4);
  known_box.add_constraint(y >= -10);
  known_box.add_constraint(y <= 4);

  bool ok = (nbox == known_box && pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(nbox, "*** nbox ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// An unbounded closed polyhedron in 4D but bounded in 2D.
/*! @verifies PPL-SPEC-001049 */
bool
partially_bounded_polyhedron_preserves_free_axis() {
  Variable x(1);
  Variable y(2);
  Variable z(3);

  C_Polyhedron ph(4);
  ph.add_constraint(3*x + y >= 2);
  ph.add_constraint(x <= 4);
  ph.add_constraint(y <= 4);
  ph.add_constraint(z >= 5);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox nbox(ph);

  TBox known_box(4);
  known_box.add_constraint(3*x >= -2);
  known_box.add_constraint(x <= 4);
  known_box.add_constraint(y >= -10);
  known_box.add_constraint(3*y <= 12);
  known_box.add_constraint(3*z >= 15);

  bool ok = (nbox == known_box && pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(nbox, "*** nbox ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// This is the universal, 2-dimensional closed polyhedron.
/*! @verifies PPL-SPEC-001049 */
bool
convert_positive_dimensional_polyhedron_universe() {
  C_Polyhedron ph(2);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox nbox(ph);

  TBox known_box(2, UNIVERSE);

  bool ok = (nbox == known_box && pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(nbox, "*** nbox ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// A zero-dimensional closed polyhedron.
/*! @verifies PPL-SPEC-001049 */
bool
convert_zero_dimensional_polyhedron_universe() {
  C_Polyhedron ph;

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox nbox(ph);

  TBox known_box(0);

  bool ok = (nbox == known_box && pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(nbox, "*** nbox ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// An empty closed polyhedron in 2D.
/*! @verifies PPL-SPEC-001049 */
bool
convert_empty_positive_dimensional_polyhedron() {
  C_Polyhedron ph(2, EMPTY);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox nbox(ph);

  TBox known_box(ph.space_dimension(), EMPTY);

  bool ok = (nbox == known_box && pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(nbox, "*** nbox ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// A bounded polyhedron that is a single point.
/*! @verifies PPL-SPEC-001049 */
bool
convert_polyhedral_singleton() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);
  ph.add_constraint(x == 2);
  ph.add_constraint(y == 4);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox nbox(ph);

  TBox known_box(2);
  known_box.add_constraint(x == 2);
  known_box.add_constraint(y == 4);

  bool ok = (nbox == known_box && pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(nbox, "*** nbox ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// A unit square closed polyhedron.
/*! @verifies PPL-SPEC-001049 */
bool
convert_unit_square_polyhedron() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(y >= 0);
  cs.insert(y <= 1);

  C_Polyhedron ph(cs);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox nbox(ph);

  TBox known_box(2);
  known_box.add_constraint(x >= 0);
  known_box.add_constraint(x <= 1);
  known_box.add_constraint(y >= 0);
  known_box.add_constraint(y <= 1);

  bool ok = (nbox == known_box && pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(nbox, "*** nbox ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// A bounded rectangular closed polyhedron;
/*! @verifies PPL-SPEC-001049 */
bool
convert_rectangle_after_generator_materialization() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);
  ph.generators();
  ph.add_constraint(x >= 1);
  ph.add_constraint(x <= 3);
  ph.add_constraint(y <= 3);
  ph.add_constraint(y >= 1);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox nbox(ph);

  TBox known_box(2);
  known_box.add_constraint(x >= 1);
  known_box.add_constraint(x <= 3);
  known_box.add_constraint(y <= 3);
  known_box.add_constraint(y >= 1);

  bool ok = (nbox == known_box && pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(nbox, "*** nbox ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// A bounded polyhedron having redundant constraints.
/*! @verifies PPL-SPEC-001049 */
bool
redundant_polyhedral_equalities_fix_singleton() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);
  ph.add_constraint(x == 3);
  ph.add_constraint(y == 1);
  ph.add_constraint(x + y == 4);
  ph.add_constraint(x - y == 2);
  ph.add_constraint(3*x + y == 10);
  ph.add_constraint(x >= 0);
  ph.add_constraint(y <= 5);
  ph.add_constraint(x + 2*y >= 5);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);

  TBox known_box(2);
  known_box.add_constraint(x == 3);
  known_box.add_constraint(y == 1);

  bool ok = (pbox == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(pbox, "*** pbox ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001049 */
bool
simplex_and_generator_conversions_agree_on_rational_bounds() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  // The narrow polygon retains the fractional extreme A = 5/2, with
  // intermediates that fit in either checked or native eight-bit arithmetic.
  if constexpr (PPL_COEFFICIENT_BITS == 8) {
    cs.insert(A + B <= 4);
    cs.insert(A + B >= -4);
    cs.insert(A >= 0);
    cs.insert(B <= 7);
    cs.insert(A - B <= 1);
  }
  else {
    cs.insert(A + 2*B <= 5);
    cs.insert(A + 2*B >= -10);
    cs.insert(A >= 0);
    cs.insert(B <= 7);
    cs.insert(3*A - 5*B <= 18);
  }
  C_Polyhedron ph(cs);

  TBox sbox(ph, SIMPLEX_COMPLEXITY);
  TBox nbox(ph, ANY_COMPLEXITY);

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 0);
  if constexpr (PPL_COEFFICIENT_BITS == 8) {
    known_result.add_constraint(2*A <= 5);
    known_result.add_constraint(B <= 4);
    known_result.add_constraint(B >= -1);
  }
  else {
    known_result.add_constraint(11*A <= 61);
    known_result.add_constraint(2*B <= 5);
    known_result.add_constraint(5*B >= -18);
  }

  bool ok = (sbox == nbox
             && check_result(sbox, known_result,
                             "7.50e-7", "4.89e-7", "4.34e-7"));

  print_constraints(sbox, "*** sbox ***");
  print_constraints(nbox, "*** nbox ***");

  return ok;
}

/*! @verifies PPL-SPEC-001049 */
bool
convert_one_dimensional_empty_polyhedron() {
  C_Polyhedron ph(1, EMPTY);

  TBox box(ph);

  TBox known_box(1, EMPTY);

  bool ok (box == known_box);

  print_constraints(ph, "*** ph ***");
  print_constraints(box, "*** box ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001049 */
bool
large_sparse_polyhedron_enclosures_preserve_literal_witnesses() {
  Variable X01(0);
  Variable X02(1);
  Variable X03(2);
  Variable X04(3);
  Variable X05(4);
  Variable X06(5);
  Variable X07(6);
  Variable X08(7);
  Variable X09(8);
  Variable X10(9);
  Variable X11(10);
  Variable X12(11);
  Variable X13(12);
  Variable X14(13);
  Variable X15(14);
  Variable X16(15);
  Variable X17(16);
  Variable X18(17);
  Variable X19(18);
  Variable X20(19);
  Variable X21(20);
  Variable X22(21);
  Variable X23(22);
  Variable X24(23);
  Variable X25(24);
  Variable X26(25);
  Variable X27(26);
  Variable X28(27);
  Variable X29(28);
  Variable X30(29);
  Variable X31(30);
  Variable X32(31);
  Variable X33(32);
  Variable X34(33);
  Variable X35(34);
  Variable X36(35);
  Variable X37(36);
  Variable X38(37);
  Variable X39(38);

  Constraint_System cs;
  cs.insert(X01 - X02 - X03 + 0*X39 == 0);
  cs.insert(Coefficient("2386907802506363")*X01 - X04 == 0);
  cs.insert(-X01 >= -80);
  cs.insert(X02 - Coefficient("3152519739159347")*X14 >= 0);
  cs.insert(X06 + X07 + X08 + X09 - X14 - X15 == 0);
  cs.insert(Coefficient("2386907802506363")*X06
            + Coefficient("2386907802506363")*X07
            + Coefficient("1080863910568919")*X08
            + Coefficient("7746191359077253")*X09
            - X16 == 0);
  cs.insert(-X06 + X10 >= -80);
  cs.insert(-X07 + X11 >= 0);
  cs.insert(-X08 + X12 >= 0);
  cs.insert(-X09 + X13 >= 0);
  cs.insert(X22 - X23 - X24 - X25 == 0);
  cs.insert(Coefficient("7746191359077253")*X22 - X26 == 0);
  cs.insert(-X22 >= -500);
  cs.insert(X23 - Coefficient("3152519739159347")*X36 >= 0);
  cs.insert(Coefficient("7746191359077253")*X28
            + Coefficient("7746191359077253")*X29
            + Coefficient("3512807709348987")*X30
            + Coefficient("3332663724254167")*X31
            - X38 == 0);
  cs.insert(X28 + X29 + X30 + X31 - X36 + X37 + X39 == 44);
  cs.insert(-X28 + X32 >= -500);
  cs.insert(-X29 + X33 >= 0);
  cs.insert(-X30 + X34 >= 0);
  cs.insert(-X31 + X35 >= 0);
  cs.insert(Coefficient("-2661627379775963")*X10
            - Coefficient("2686397177726501")*X11
            - Coefficient("5422333951354077")*X12
            - Coefficient("5469621747441467")*X13
            + X25
            - Coefficient("2466846695892189")*X32
            - Coefficient("4996743786567565")*X33
            - Coefficient("5064297780978123")*X34
            - Coefficient("641481471923585")*X35 >= 0);
  cs.insert(X03 - Coefficient("7854277750134145")*X22 >= 0);
  cs.insert(X15
            - Coefficient("7854277750134145")*X28
            - Coefficient("7782220156096217")*X29
            - Coefficient("7782220156096217")*X30
            - Coefficient("7710162562058289")*X31 >= 0);
  cs.insert(Coefficient("-5422333951354077")*X01 + X24 >= 0);
  cs.insert(X21 >= 2);
  cs.insert(-X16 - X38 >= -300);
  for (dimension_type i = X01.id(); i <= X39.id(); ++i)
    cs.insert(Variable(i) >= 0);

  C_Polyhedron ph(cs);

  TBox pbox(ph, POLYNOMIAL_COMPLEXITY);
  TBox sbox(ph, SIMPLEX_COMPLEXITY);
  TBox nbox(ph, ANY_COMPLEXITY);

  // These algorithms may differ in precision, but every returned box must
  // enclose the original polyhedron. The ANY_COMPLEXITY conversion above
  // has already materialized its generators, so the inclusion checks do
  // not add another vertex enumeration.
  bool ok = pbox.OK() && sbox.OK() && nbox.OK()
    && pbox.space_dimension() == 39 && sbox.space_dimension() == 39
    && nbox.space_dimension() == 39
    && C_Polyhedron(pbox).contains(ph)
    && C_Polyhedron(sbox).contains(ph)
    && C_Polyhedron(nbox).contains(ph);

  // All coordinates zero except X21=2 and X39=44 satisfy every row.
  // X21 appears only in X21>=2, so the positive X21 ray is also present.
  // These literal witnesses guard against vacuous empty enclosures.
  const Generator feasible = point(2*X21 + 44*X39);
  const Generator unbounded = ray(X21);
  for (const TBox* box : {&pbox, &sbox, &nbox}) {
    ok = box->relation_with(feasible).implies(Poly_Gen_Relation::subsumes())
      && box->relation_with(unbounded).implies(Poly_Gen_Relation::subsumes())
      && ok;
  }

  print_constraints(pbox, "*** pbox ***");
  print_constraints(sbox, "*** sbox ***");
  print_constraints(nbox, "*** nbox ***");

  return ok;
}


// The source is an affine image of the rectangle
//   -1 <= u <= upper_u, 0 <= v <= 3,
// with coordinates (u, v, u+2v+1, 3u-v-2, (u-v)/2), plus a free coordinate.
// The four parameter corners and the free-coordinate line independently
// describe its entire convex set. Each affine coordinate takes its extrema
// at those corners; all literal bounds below are integers or halves.
/*!
  @verifies PPL-SPEC-001049
*/
bool
check_affine_rectangle(int upper_u, bool generator_history,
                       bool reverse_equalities) {
  const Variable A(0), B(1), C(2), D(3), E(4), F(5);
  C_Polyhedron source(6);
  source.add_constraint(A >= -1);
  // Keep generator conversion intermediates within checked-int8 range,
  // including the NNC epsilon representation and the pending u<=0 cut.
  source.add_constraint(A <= 1);
  source.add_constraint(B >= 0);
  source.add_constraint(B <= 3);
  const std::array<Constraint, 3> rows = {{C == A + 2*B + 1,
                                          D == 3*A - B - 2,
                                          2*E == A - B}};
  for (std::size_t i = 0; i != rows.size(); ++i) {
    source.add_constraint(rows.at(reverse_equalities ? rows.size()-1-i : i));
  }
  if (generator_history) {
    source.generators();
  }
  if (upper_u != 1) {
    // Preserve a previously materialized description with a pending cut.
    source.add_constraint(A <= upper_u);
  }

  C_Polyhedron vertices(6, EMPTY);
  for (int u : {-1, upper_u}) {
    for (int v : {0, 3}) {
      const Linear_Expression twice_vertex
        = 2*u*A + 2*v*B + 2*(u + 2*v + 1)*C
        + 2*(3*u - v - 2)*D + (u-v)*E;
      vertices.add_generator(point(twice_vertex, 2));
    }
  }
  vertices.add_generator(line(F));

  TBox hull(6);
  hull.add_constraint(A >= -1);
  hull.add_constraint(A <= upper_u);
  hull.add_constraint(B >= 0);
  hull.add_constraint(B <= 3);
  hull.add_constraint(C >= 0);
  hull.add_constraint(C <= upper_u + 7);
  hull.add_constraint(D >= -8);
  hull.add_constraint(D <= 3*upper_u - 2);
  hull.add_constraint(E >= -2);
  hull.add_constraint(2*E <= upper_u);

  // All constructors run before comparisons can synchronize the source.
  const TBox polynomial(source, POLYNOMIAL_COMPLEXITY);
  const TBox simplex(source, SIMPLEX_COMPLEXITY);
  const TBox exact(source, ANY_COMPLEXITY);
  const bool ok = source == vertices && polynomial.OK() && simplex.OK()
    && exact.OK() && polynomial.contains(hull)
    && simplex == hull && exact == hull;
  if (!ok) {
    nout << "upper_u=" << upper_u << ", generator_history="
         << generator_history << ", reversed=" << reverse_equalities << endl;
    print_constraints(polynomial, "*** polynomial conversion ***");
    print_constraints(simplex, "*** simplex conversion ***");
    print_constraints(exact, "*** exact conversion ***");
    print_constraints(hull, "*** literal coordinate hull ***");
  }
  return ok;
}

/*! @verifies PPL-SPEC-001049 */
bool
affine_rectangle_pending_constraints() {
  for (bool reversed : {false, true}) {
    if (!check_affine_rectangle(1, false, reversed)
        || !check_affine_rectangle(0, false, reversed)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001049 */
bool
affine_rectangle_generator_histories() {
  for (bool reversed : {false, true}) {
    if (!check_affine_rectangle(1, true, reversed)
        || !check_affine_rectangle(0, true, reversed)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001049 */
bool
cyclic_propagation_enclosure() {
  const Variable A(0), B(1);
  // The coupled inequalities imply A>=2 and B>=2, but a finite
  // propagation budget need not discover all such implied bounds.
  // Require enclosure, without assuming any chosen number of passes.
  C_Polyhedron source(2);
  source.add_constraint(2*A - B >= 2);
  source.add_constraint(2*B - A >= 2);
  source.add_constraint(A <= 3);
  source.add_constraint(B <= 3);
  C_Polyhedron vertices(2, EMPTY);
  vertices.add_generator(point(2*A + 2*B));
  vertices.add_generator(point(6*A + 5*B, 2));
  vertices.add_generator(point(3*A + 3*B));
  vertices.add_generator(point(5*A + 6*B, 2));
  TBox hull(2);
  hull.add_constraint(A >= 2);
  hull.add_constraint(A <= 3);
  hull.add_constraint(B >= 2);
  hull.add_constraint(B <= 3);
  const TBox polynomial(source, POLYNOMIAL_COMPLEXITY);
  const TBox simplex(source, SIMPLEX_COMPLEXITY);
  const TBox exact(source, ANY_COMPLEXITY);
  print_constraints(polynomial, "*** cyclic propagation enclosure ***");
  return source == vertices && polynomial.OK() && polynomial.contains(hull)
    && simplex.OK() && simplex == hull && exact.OK() && exact == hull;
}

/*! @verifies PPL-SPEC-001049 */
bool
cyclic_pending_contradiction() {
  const Variable A(0), B(1);
  C_Polyhedron source(2);
  source.add_constraint(2*A - B >= 2);
  source.add_constraint(2*B - A >= 2);
  source.add_constraint(A <= 3);
  source.add_constraint(B <= 3);
  source.generators();
  // Adding both lower inequalities gives A+B>=4. The pending upper cut
  // makes the set empty, independently of how its constraints are stored.
  source.add_constraint(A + B <= 3);
  const TBox polynomial(source, POLYNOMIAL_COMPLEXITY);
  const TBox simplex(source, SIMPLEX_COMPLEXITY);
  const TBox exact(source, ANY_COMPLEXITY);
  // Polynomial propagation need not detect every empty source; its result
  // must still be a valid enclosure. The other two paths must detect this
  // closed rational contradiction.
  return polynomial.OK() && simplex.OK() && simplex.is_empty()
    && exact.OK() && exact.is_empty() && source.is_empty();
}


// A nonredundant third-coordinate facet seeds finite lower bounds without
// changing the least A and B values. This lets a coupled propagation cycle
// improve its bounds until the constructor's finite pass budget ends.
/*! @verifies PPL-SPEC-001049 */
bool
cyclic_finite_seed_enclosure() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron source(3);
  source.add_constraint(2*A - B >= 2);
  source.add_constraint(2*B - A >= 2);
  source.add_constraint(A <= 3);
  source.add_constraint(B <= 3);
  source.add_constraint(C >= 0);
  source.add_constraint(C <= 2);
  source.add_constraint(A + B + C >= 5);
  // Start with the four AB corners (2,2), (3,5/2), (3,3), (5/2,3).
  // At C=2 all four survive; at C=0 only the last three survive. The
  // clipping plane adds (2,2,1), (8/3,7/3,0), (7/3,8/3,0).
  C_Polyhedron vertices(3, EMPTY);
  vertices.add_generator(point(2*A + 2*B + 2*C));
  vertices.add_generator(point(6*A + 5*B + 4*C, 2));
  vertices.add_generator(point(3*A + 3*B + 2*C));
  vertices.add_generator(point(5*A + 6*B + 4*C, 2));
  vertices.add_generator(point(6*A + 5*B, 2));
  vertices.add_generator(point(3*A + 3*B));
  vertices.add_generator(point(5*A + 6*B, 2));
  vertices.add_generator(point(2*A + 2*B + C));
  vertices.add_generator(point(8*A + 7*B, 3));
  vertices.add_generator(point(7*A + 8*B, 3));
  TBox hull(3);
  hull.add_constraint(A >= 2);
  hull.add_constraint(A <= 3);
  hull.add_constraint(B >= 2);
  hull.add_constraint(B <= 3);
  hull.add_constraint(C >= 0);
  hull.add_constraint(C <= 2);
  const TBox polynomial(source, POLYNOMIAL_COMPLEXITY);
  const TBox simplex(source, SIMPLEX_COMPLEXITY);
  const TBox exact(source, ANY_COMPLEXITY);
  print_constraints(polynomial, "*** finitely seeded propagation cycle ***");
  return source == vertices && polynomial.OK() && polynomial.contains(hull)
    && simplex.OK() && simplex == hull && exact.OK() && exact == hull;
}

} // namespace

BEGIN_MAIN
  DO_TEST(relational_halfspace_has_universe_coordinate_hull);
  DO_TEST(nonnegative_wedge_implies_coordinate_lower_bounds);
  DO_TEST(bounded_polygon_implies_fractional_coordinate_bounds);
  DO_TEST(partially_bounded_polyhedron_preserves_free_axis);
  DO_TEST(convert_positive_dimensional_polyhedron_universe);
  DO_TEST(convert_zero_dimensional_polyhedron_universe);
  DO_TEST(convert_empty_positive_dimensional_polyhedron);
  DO_TEST(convert_polyhedral_singleton);
  DO_TEST(convert_unit_square_polyhedron);
  DO_TEST(convert_rectangle_after_generator_materialization);
  DO_TEST(redundant_polyhedral_equalities_fix_singleton);
  DO_TEST(simplex_and_generator_conversions_agree_on_rational_bounds);
  DO_TEST(convert_one_dimensional_empty_polyhedron);
  DO_TEST_F64(large_sparse_polyhedron_enclosures_preserve_literal_witnesses);
  DO_TEST(affine_rectangle_pending_constraints);
  DO_TEST(affine_rectangle_generator_histories);
  DO_TEST(cyclic_propagation_enclosure);
  DO_TEST(cyclic_pending_contradiction);
  DO_TEST(cyclic_finite_seed_enclosure);
END_MAIN

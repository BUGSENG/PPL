/* Test Product<NNC_Polyhedron, Grid>::upper_bound_assign()
   Product<NNC_Polyhedron, Grid>::upper_bound_assign_if_exact().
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
#include "partially_reduced_product_test.hh"

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001450
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// upper_bound_assign(prp2)
/*!
 * @verifies PPL-SPEC-001450
 */
bool
product_join_combines_coordinate_bounds_and_period() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs(A == 9);

  Product prp1(cs);

  Product prp2(1);
  prp2.refine_with_constraint(A == 19);

  prp1.upper_bound_assign(prp2);

  Product known_prp(1);
  known_prp.refine_with_constraint(A >= 9);
  known_prp.refine_with_constraint(A <= 19);
  known_prp.refine_with_congruence((A %= 9) / 10);

  bool ok = (prp1 == known_prp);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  return ok;
}

// upper_bound_assign(cp2)
// The first product is empty and the second a single point in 1D
/*!
 * @verifies PPL-SPEC-001450
 */
bool
joining_latent_empty_product_with_singleton_returns_singleton() {
  Variable A(0);

  Product prp1(1);
  Constraint_System cs1;
  cs1.insert(A >= 1);
  cs1.insert(A <= 0);
  prp1.refine_with_constraints(cs1);

  Product prp2(1);
  Constraint_System cs2;
  cs2.insert(A == 1);
  prp2.refine_with_constraints(cs2);

  Product prp1_copy(prp1);

  prp1.upper_bound_assign(prp2);


  bool ok = (prp1 == prp2 && prp1.OK());

  print_congruences(prp1, "*** after OK() check: prp1 congruences ***");
  print_constraints(prp1, "*** after OK() check: prp1 constraints ***");

  return ok;
}

// upper_bound_assign_if_exact()
/*!
 * @verifies PPL-SPEC-001450
 */
bool
exact_product_join_preserves_shared_coordinate_equality() {
  Variable A(0);
  Variable B(1);

  Product prp1(3);
  prp1.refine_with_constraint(B == 0);

  Product prp2(3);
  prp2.refine_with_constraint(B == 0);
  prp2.refine_with_constraint(A == 8);

  const bool exact = prp1.upper_bound_assign_if_exact(prp2);

  Product known_prp(3);
  known_prp.refine_with_constraint(B == 0);

  bool ok = exact && (prp1 == known_prp);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  return ok;
}

// upper_bound_assign_if_exact()
/*!
 * @verifies PPL-SPEC-001450
 */
bool
exact_product_join_handles_reduced_empty_components() {
  Variable A(0);
  Variable B(1);

  Product prp(3);
  prp.refine_with_congruence((A %= 0) / 2);
  prp.refine_with_congruence((B %= 0) / 2);

  Product prp1(prp);

  Product prp2(3);
  prp2.refine_with_congruence((A %= 1) / 3);
  prp2.refine_with_congruence((B %= 1) / 3);

  bool cons_ok = (!prp1.upper_bound_assign_if_exact(prp2)
                   && !prp2.upper_bound_assign_if_exact(prp1));

  if (!cons_ok) {
    print_congruences(prp1, "*** prp1 congruences ub exact ***");
    print_constraints(prp1, "*** prp1 constraints ub exact ***");
    print_congruences(prp2, "*** prp2 congruences ub exact ***");
    print_constraints(prp2, "*** prp2 constraints ub exact ***");
    return false;
  }

  cons_ok = (prp == prp1);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  if (!cons_ok)
    return false;

  prp1.refine_with_congruence((B %= 1) / 2);

  prp2.refine_with_constraint(B >= 1);
  prp2.refine_with_constraint(B <= 1);

  cons_ok = prp1.upper_bound_assign_if_exact(prp2)
   && prp2.upper_bound_assign_if_exact(prp1);

  if (!cons_ok)
    return false;

  Product known_prp(3);
  known_prp.refine_with_congruence((B %= 1) / 0);
  known_prp.refine_with_congruence((A %= 1) / 3);

  cons_ok = (prp1 == known_prp) && (prp2 == known_prp);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  return cons_ok;
}

/*!
  @verifies PPL-SPEC-001450
*/
template <typename Domain, bool Second, typename Product_Type>
const Domain&
join_component(const Product_Type& p) {
  if constexpr (Second) {
    return p.domain2();
  }
  else {
    return p.domain1();
  }
}

/*!
  @verifies PPL-SPEC-001450
*/
C_Polyhedron
join_diamond(int center) {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron p(2);
  p.add_constraint(A + B <= center + 1);
  p.add_constraint(A - B <= 1 - center);
  p.add_constraint(-A + B <= center + 1);
  p.add_constraint(-A - B <= 1 - center);
  return p;
}

/*!
  @verifies PPL-SPEC-001450
*/
C_Polyhedron
join_hexagon() {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron p(2);
  p.add_constraint(A >= -1);
  p.add_constraint(A <= 1);
  p.add_constraint(A + B <= 2);
  p.add_constraint(A - B <= 2);
  p.add_constraint(-A + B <= 2);
  p.add_constraint(-A - B <= 2);
  return p;
}

/*!
  @verifies PPL-SPEC-001450
*/
Rational_Box
join_hull_box(int b_bound) {
  const Variable A(0);
  const Variable B(1);
  Rational_Box box(2);
  box.add_constraint(A >= -1);
  box.add_constraint(A <= 1);
  box.add_constraint(B >= -b_bound);
  box.add_constraint(B <= b_bound);
  return box;
}

// Diagonal facets leave the input boxes unconstrained.  Their hexagonal
// hull has new unary facets, which reduction must share with the box.
/*!
  @verifies PPL-SPEC-001450
*/
template <typename Product_Type, bool Reverse>
bool
diamond_join_state(const char* label) {
  Product_Type first(2), second(2);
  const C_Polyhedron first_poly = join_diamond(1);
  const C_Polyhedron second_poly = join_diamond(-1);
  first.refine_with_constraints(first_poly.minimized_constraints());
  second.refine_with_constraints(second_poly.minimized_constraints());
  const Rational_Box universe(2);
  if (join_component<C_Polyhedron, Reverse>(first) != first_poly
      || join_component<C_Polyhedron, Reverse>(second) != second_poly
      || join_component<Rational_Box, !Reverse>(first) != universe
      || join_component<Rational_Box, !Reverse>(second) != universe
      || !first.OK() || !second.OK()) {
    return false;
  }
  const Product_Type saved_first(first);
  const Product_Type saved_second(second);
  nout << "product join reduction: " << label << std::endl;
  first.upper_bound_assign(second);
  // Check the lazy state before any observer can reduce the result.
  if (!first.OK() || !second.OK()) {
    return false;
  }
  const C_Polyhedron expected_poly = join_hexagon();
  const C_Polyhedron& poly = join_component<C_Polyhedron, Reverse>(first);
  const Rational_Box& box = join_component<Rational_Box, !Reverse>(first);
  print_constraints(poly, "*** joined polyhedron ***");
  print_constraints(box, "*** reduced joined box ***");
  // The exact hull box is [-1,1] x [-2,2].  Current interval propagation
  // guarantees [-1,1] x [-3,3]; allow future improvements within it.
  return poly == expected_poly && join_hull_box(3).contains(box)
    && box.contains(join_hull_box(2)) && first.OK()
    && poly.contains(join_component<C_Polyhedron, Reverse>(saved_first))
    && poly.contains(join_component<C_Polyhedron, Reverse>(saved_second))
    && second == saved_second;
}

/*!
  @verifies PPL-SPEC-001450
*/
bool
diamond_join_reduction_state() {
  typedef Domain_Product<C_Polyhedron, Rational_Box> Forward;
  typedef Domain_Product<Rational_Box, C_Polyhedron> Reverse;
  const bool constraints
    = diamond_join_state<Forward::Constraints_Product, false>
      ("constraints polyhedron/box diamond");
  const bool reverse_constraints
    = diamond_join_state<Reverse::Constraints_Product, true>
      ("constraints box/polyhedron diamond");
  const bool shape_preserving
    = diamond_join_state<Forward::Shape_Preserving_Product, false>
      ("shape preserving polyhedron/box diamond");
  const bool reverse_shape_preserving
    = diamond_join_state<Reverse::Shape_Preserving_Product, true>
      ("shape preserving box/polyhedron diamond");
  return constraints && reverse_constraints && shape_preserving
    && reverse_shape_preserving;
}

// The union of the even/even and odd/odd lattices is the checkerboard
// lattice.  Its new mixed congruence fixes A+B to zero inside this strip.
/*!
  @verifies PPL-SPEC-001450
*/
template <typename Product_Type, bool Reverse>
bool
checkerboard_join_state(const char* label, bool exact) {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron strip(2);
  strip.add_constraint(2*(A + B) >= -1);
  strip.add_constraint(2*(A + B) <= 1);
  Grid even(2), odd(2);
  even.add_congruence((A %= 0)/2);
  even.add_congruence((B %= 0)/2);
  odd.add_congruence((A %= 1)/2);
  odd.add_congruence((B %= 1)/2);
  Product_Type first(2), second(2);
  first.refine_with_constraints(strip.minimized_constraints());
  second.refine_with_constraints(strip.minimized_constraints());
  first.refine_with_congruences(even.minimized_congruences());
  second.refine_with_congruences(odd.minimized_congruences());
  if (join_component<C_Polyhedron, Reverse>(first) != strip
      || join_component<C_Polyhedron, Reverse>(second) != strip
      || join_component<Grid, !Reverse>(first) != even
      || join_component<Grid, !Reverse>(second) != odd
      || !first.OK() || !second.OK()) {
    return false;
  }
  const Product_Type saved_first(first);
  const Product_Type saved_second(second);
  nout << "product join reduction: " << label
       << (exact ? " exact" : " ordinary") << std::endl;
  if (exact) {
    if (!first.upper_bound_assign_if_exact(second)) {
      return false;
    }
  }
  else {
    first.upper_bound_assign(second);
  }
  if (!first.OK() || !second.OK()) {
    return false;
  }
  C_Polyhedron expected_poly(2);
  expected_poly.add_constraint(A + B == 0);
  Grid_Generator_System gs;
  gs.insert(grid_point(0*A));
  gs.insert(parameter(A - B));
  const Grid expected_grid(gs);
  const C_Polyhedron& poly = join_component<C_Polyhedron, Reverse>(first);
  const Grid& grid = join_component<Grid, !Reverse>(first);
  Grid first_line = join_component<Grid, !Reverse>(saved_first);
  Grid second_line = join_component<Grid, !Reverse>(saved_second);
  first_line.add_constraint(A + B == 0);
  second_line.add_constraint(A + B == 0);
  print_constraints(poly, "*** reduced joined polyhedron ***");
  print_congruences(grid, "*** reduced joined grid ***");
  // The input intersections are the even and odd integer points on the
  // same line; their union is precisely the literal generator system.
  return poly == expected_poly && grid == expected_grid && first.OK()
    && grid.contains(first_line) && grid.contains(second_line)
    && second == saved_second;
}

/*!
  @verifies PPL-SPEC-001450
*/
bool
checkerboard_join_reduction_state() {
  typedef Domain_Product<C_Polyhedron, Grid>::Congruences_Product Forward;
  typedef Domain_Product<Grid, C_Polyhedron>::Congruences_Product Reverse;
  const bool ordinary
    = checkerboard_join_state<Forward, false>
      ("congruences polyhedron/grid", false);
  const bool reverse_ordinary
    = checkerboard_join_state<Reverse, true>
      ("congruences grid/polyhedron", false);
  const bool exact
    = checkerboard_join_state<Forward, false>
      ("congruences polyhedron/grid", true);
  const bool reverse_exact
    = checkerboard_join_state<Reverse, true>
      ("congruences grid/polyhedron", true);
  return ordinary && reverse_ordinary && exact && reverse_exact;
}

// Exercise failure in either component: separated polyhedral intervals,
// or two lattice cosets whose union is not itself a grid.
/*!
  @verifies PPL-SPEC-001450
*/
template <typename Product_Type, bool Reverse>
bool
inexact_join_preservation(const char* label, bool disconnected_poly) {
  const Variable A(0);
  C_Polyhedron first_poly(1), second_poly(1);
  Grid first_grid(1), second_grid(1);
  if (disconnected_poly) {
    first_poly.add_constraint(A >= 0);
    first_poly.add_constraint(A <= 1);
    second_poly.add_constraint(A >= 2);
    second_poly.add_constraint(A <= 3);
  }
  else {
    first_grid.add_congruence((A %= 0)/2);
    second_grid.add_congruence((A %= 1)/3);
  }
  Product_Type first(1), second(1);
  first.refine_with_constraints(first_poly.constraints());
  second.refine_with_constraints(second_poly.constraints());
  first.refine_with_congruences(first_grid.congruences());
  second.refine_with_congruences(second_grid.congruences());
  if (join_component<C_Polyhedron, Reverse>(first) != first_poly
      || join_component<C_Polyhedron, Reverse>(second) != second_poly
      || join_component<Grid, !Reverse>(first) != first_grid
      || join_component<Grid, !Reverse>(second) != second_grid
      || !first.OK() || !second.OK()) {
    return false;
  }
  const Product_Type saved_first(first);
  const Product_Type saved_second(second);
  nout << "product exact join preservation: " << label
       << (disconnected_poly ? " disconnected intervals" : " lattice cosets")
       << std::endl;
  if (first.upper_bound_assign_if_exact(second)
      || !first.OK() || !second.OK()) {
    return false;
  }
  return first == saved_first && second == saved_second
    && join_component<C_Polyhedron, Reverse>(first) == first_poly
    && join_component<Grid, !Reverse>(first) == first_grid;
}

/*!
  @verifies PPL-SPEC-001450
*/
bool
inexact_join_preserves_inputs() {
  typedef Domain_Product<C_Polyhedron, Grid>::Direct_Product Forward;
  typedef Domain_Product<Grid, C_Polyhedron>::Direct_Product Reverse;
  const bool poly
    = inexact_join_preservation<Forward, false>("polyhedron/grid", true);
  const bool reverse_poly
    = inexact_join_preservation<Reverse, true>("grid/polyhedron", true);
  const bool grid
    = inexact_join_preservation<Forward, false>("polyhedron/grid", false);
  const bool reverse_grid
    = inexact_join_preservation<Reverse, true>("grid/polyhedron", false);
  return poly && reverse_poly && grid && reverse_grid;
}

// Each component union is exact, but their intersection gains point 2:
// ([0,1] intersect 2Z) union ([1,2] intersect (1+2Z)) contains only 0,1.
/*!
  @verifies PPL-SPEC-001450
*/
template <typename Product_Type, bool Reverse>
bool
componentwise_exact_join_meaning(const char* label) {
  const Variable A(0);
  Product_Type first(1), second(1);
  first.refine_with_constraint(A >= 0);
  first.refine_with_constraint(A <= 1);
  first.refine_with_congruence((A %= 0)/2);
  second.refine_with_constraint(A >= 1);
  second.refine_with_constraint(A <= 2);
  second.refine_with_congruence((A %= 1)/2);
  const Generator extra_point = point(2*A);
  if (first.relation_with(extra_point).implies(Poly_Gen_Relation::subsumes())
      || second.relation_with(extra_point).implies(Poly_Gen_Relation::subsumes())
      || !first.OK() || !second.OK()) {
    return false;
  }
  const Product_Type saved_second(second);
  nout << "product componentwise exact join: " << label << std::endl;
  if (!first.upper_bound_assign_if_exact(second)
      || !first.OK() || !second.OK()) {
    return false;
  }
  C_Polyhedron expected_poly(1);
  expected_poly.add_constraint(A >= 0);
  expected_poly.add_constraint(A <= 2);
  Grid expected_grid(1);
  expected_grid.add_congruence((A %= 0)/1);
  return join_component<C_Polyhedron, Reverse>(first) == expected_poly
    && join_component<Grid, !Reverse>(first) == expected_grid
    && first.relation_with(extra_point).implies(Poly_Gen_Relation::subsumes())
    && second == saved_second && first.OK();
}

/*!
  @verifies PPL-SPEC-001450
*/
bool
componentwise_exact_join() {
  typedef Domain_Product<C_Polyhedron, Grid>::Direct_Product Forward;
  typedef Domain_Product<Grid, C_Polyhedron>::Direct_Product Reverse;
  const bool forward
    = componentwise_exact_join_meaning<Forward, false>("polyhedron/grid");
  const bool reverse
    = componentwise_exact_join_meaning<Reverse, true>("grid/polyhedron");
  return forward && reverse;
}

} // namespace

BEGIN_MAIN
  DO_TEST(product_join_combines_coordinate_bounds_and_period);
  DO_TEST(joining_latent_empty_product_with_singleton_returns_singleton);
  DO_TEST(exact_product_join_preserves_shared_coordinate_equality);
  DO_TEST(exact_product_join_handles_reduced_empty_components);
  DO_TEST(diamond_join_reduction_state);
  DO_TEST(checkerboard_join_reduction_state);
  DO_TEST(inexact_join_preserves_inputs);
  DO_TEST(componentwise_exact_join);
END_MAIN

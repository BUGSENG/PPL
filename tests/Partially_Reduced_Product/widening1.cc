/* Test partially reduced product widening and reduction state.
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
  @verifies PPL-SPEC-001463
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// widening_assign
/*!
 * @verifies PPL-SPEC-001463
 */
bool
product_widening_preserves_stable_coordinate_period() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp_prev(3);
  prp_prev.refine_with_constraint(C == 0);
  prp_prev.refine_with_constraint(A - B >= 1);
  prp_prev.refine_with_constraint(A <= 2);
  prp_prev.refine_with_constraint(B >= 0);
  prp_prev.refine_with_congruence((B %= 0) / 2);
  prp_prev.refine_with_congruence(3*A %= 0);

  print_congruences(prp_prev, "*** prp_prev congruences ***");
  print_constraints(prp_prev, "*** prp_prev constraints ***");

  Product prp(3);
  prp.refine_with_constraint(C == 0);
  prp.refine_with_constraint(A <= 2);
  prp.refine_with_constraint(B >= 0);
  prp.refine_with_constraint(2*A - B >= 2);
  prp.refine_with_constraint(B >= 0);
  prp.refine_with_congruence(6*A %= 0);
  prp.refine_with_congruence((B %= 0) / 2);

  prp.upper_bound_assign(prp_prev);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  prp.widening_assign(prp_prev);

  Product known_prp(3);
  known_prp.refine_with_constraint(C == 0);
  known_prp.refine_with_constraint(A <= 2);
  known_prp.refine_with_constraint(B >= 0);
  known_prp.refine_with_congruence((B %= 0) / 2);

  bool ok = (prp == known_prp);

  print_congruences(prp,
                    "*** prp.widening_assign(prp_prev) congruences ***");
  print_constraints(prp,
                    "*** prp.widening_assign(prp_prev) constraints ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001463
*/
template <typename Domain, bool Second, typename Product_Type>
const Domain&
component(const Product_Type& p) {
  if constexpr (Second) {
    return p.domain2();
  }
  else {
    return p.domain1();
  }
}

// H79 widening drops the growing upper bound, whereas CC76 widening
// retains its next threshold.  Reduction must share that threshold.
/*!
  @verifies PPL-SPEC-001463
*/
template <typename Product_Type, bool Reverse>
bool
box_threshold_reduction(const char* label) {
  const Variable A(0);
  Product_Type previous(1);
  previous.refine_with_constraint(A == 0);
  Product_Type current(1);
  current.refine_with_constraint(A >= 0);
  current.refine_with_constraint(2*A <= 1);
  if (!previous.OK() || !current.OK() || !current.contains(previous)) {
    return false;
  }
  const Product_Type saved_previous(previous);
  const Product_Type saved_current(current);
  current.widening_assign(previous);
  // Check the lazy state before any query can reduce the result.
  if (!current.OK()) {
    return false;
  }
  NNC_Polyhedron expected_poly(1);
  expected_poly.add_constraint(A >= 0);
  expected_poly.add_constraint(A <= 1);
  Rational_Box expected_box(1);
  expected_box.add_constraint(A >= 0);
  expected_box.add_constraint(A <= 1);
  const NNC_Polyhedron& poly
    = component<NNC_Polyhedron, Reverse>(current);
  const Rational_Box& box
    = component<Rational_Box, !Reverse>(current);
  nout << "product widening reduction: " << label << std::endl;
  print_constraints(poly, "*** reduced polyhedron ***");
  print_constraints(box, "*** reduced box ***");
  return poly == expected_poly && box == expected_box && current.OK()
    && current.contains(saved_current) && current.contains(saved_previous)
    && previous == saved_previous;
}

/*!
  @verifies PPL-SPEC-001463
*/
bool
box_threshold_reduction_state() {
  typedef Domain_Product<NNC_Polyhedron, Rational_Box>::Constraints_Product
    Forward;
  typedef Domain_Product<Rational_Box, NNC_Polyhedron>::Constraints_Product
    Reverse;
  const bool forward
    = box_threshold_reduction<Forward, false>("polyhedron/box");
  const bool reverse
    = box_threshold_reduction<Reverse, true>("box/polyhedron");
  return forward && reverse;
}

/*!
  @verifies PPL-SPEC-001463
*/
Rational_Box
bounded_box(int a_cap, int b_cap) {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box box(3);
  box.add_constraint(A >= 0);
  box.add_constraint(B >= 0);
  box.add_constraint(C >= -1);
  box.add_constraint(C <= 1);
  box.add_constraint(A <= a_cap);
  box.add_constraint(B <= b_cap);
  return box;
}

/*!
  @verifies PPL-SPEC-001463
*/
template <typename Product_Type>
Product_Type
bounded_product(int a_cap, int b_cap) {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Product_Type p(3);
  p.refine_with_constraint(B - A - C == 0);
  p.refine_with_constraints(bounded_box(a_cap, b_cap).constraints());
  return p;
}

// Each bounded step discards one growing box endpoint.  The fixed grid
// equality then transfers the retained endpoint to the other variable.
// This checks lazy reduction and state preservation, not convergence.
/*!
  @verifies PPL-SPEC-001463
*/
template <typename Product_Type, bool Reverse>
bool
grid_box_reduction_steps(const char* label) {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Grid expected_grid(3);
  expected_grid.add_constraint(B - A - C == 0);
  Product_Type previous = bounded_product<Product_Type>(4, 3);
  if (component<Grid, Reverse>(previous) != expected_grid
      || component<Rational_Box, !Reverse>(previous) != bounded_box(4, 3)
      || !previous.OK()) {
    return false;
  }
  for (int cap = 4; cap <= 9; ++cap) {
    Product_Type current = bounded_product<Product_Type>(cap, cap);
    if (component<Grid, Reverse>(current) != expected_grid
        || component<Rational_Box, !Reverse>(current) != bounded_box(cap, cap)
        || !current.OK() || !current.contains(previous)
        || previous.contains(current)) {
      return false;
    }
    const Product_Type saved_previous(previous);
    const Product_Type saved_current(current);
    current.widening_assign(previous);
    if (!current.OK()) {
      return false;
    }
    const bool keep_a = (cap % 2 == 0);
    const Rational_Box expected_box
      = bounded_box(keep_a ? cap : cap + 1, keep_a ? cap + 1 : cap);
    const Grid& grid = component<Grid, Reverse>(current);
    const Rational_Box& box = component<Rational_Box, !Reverse>(current);
    nout << "product widening reduction: " << label
         << ", cap=" << cap << std::endl;
    print_constraints(box, "*** reduced box ***");
    if (grid != expected_grid || box != expected_box || !current.OK()
        || !current.contains(saved_current)
        || !current.contains(saved_previous) || previous.contains(current)
        || previous != saved_previous) {
      return false;
    }
    previous = current;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001463
*/
bool
grid_box_lazy_reduction() {
  typedef Domain_Product<Grid, Rational_Box> Forward;
  typedef Domain_Product<Rational_Box, Grid> Reverse;
  const bool constraints
    = grid_box_reduction_steps<Forward::Constraints_Product, false>
      ("constraints grid/box");
  const bool reverse_constraints
    = grid_box_reduction_steps<Reverse::Constraints_Product, true>
      ("constraints box/grid");
  const bool congruences
    = grid_box_reduction_steps<Forward::Congruences_Product, false>
      ("congruences grid/box");
  const bool reverse_congruences
    = grid_box_reduction_steps<Reverse::Congruences_Product, true>
      ("congruences box/grid");
  const bool shape_preserving
    = grid_box_reduction_steps<Forward::Shape_Preserving_Product, false>
      ("shape preserving grid/box");
  const bool reverse_shape_preserving
    = grid_box_reduction_steps<Reverse::Shape_Preserving_Product, true>
      ("shape preserving box/grid");
  return constraints && reverse_constraints && congruences
    && reverse_congruences && shape_preserving && reverse_shape_preserving;
}

// Retain the widening history without sharing information between its
// components.  Join each finite input with that history before widening.
/*!
  @verifies PPL-SPEC-001463
*/
template <typename Product_Type, bool Reverse>
bool
grid_box_history_steps(const char* label) {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Grid expected_grid(3);
  expected_grid.add_constraint(B - A - C == 0);
  Product_Type history = bounded_product<Product_Type>(4, 3);
  if (component<Grid, Reverse>(history) != expected_grid
      || component<Rational_Box, !Reverse>(history) != bounded_box(4, 3)
      || !history.OK()) {
    return false;
  }
  for (int cap = 4; cap <= 9; ++cap) {
    Product_Type current = bounded_product<Product_Type>(cap, cap);
    if (component<Grid, Reverse>(current) != expected_grid
        || component<Rational_Box, !Reverse>(current) != bounded_box(cap, cap)
        || !current.OK()) {
      return false;
    }
    const Product_Type saved_input(current);
    const Product_Type saved_history(history);
    current.upper_bound_assign(history);
    if (!current.OK() || !current.contains(history)
        || !current.contains(saved_input)) {
      return false;
    }
    current.widening_assign(history);
    if (!current.OK()) {
      return false;
    }
    Rational_Box expected_box(3);
    expected_box.add_constraint(A >= 0);
    expected_box.add_constraint(B >= 0);
    expected_box.add_constraint(C >= -1);
    expected_box.add_constraint(C <= 1);
    if (cap == 4) {
      expected_box.add_constraint(A <= 4);
    }
    const Grid& grid = component<Grid, Reverse>(current);
    const Rational_Box& box = component<Rational_Box, !Reverse>(current);
    nout << "product widening history: " << label
         << ", cap=" << cap << std::endl;
    print_constraints(box, "*** widening history box ***");
    if (grid != expected_grid || box != expected_box || !current.OK()
        || !current.contains(saved_input) || !current.contains(saved_history)
        || history != saved_history || (cap >= 6 && current != history)) {
      return false;
    }
    history = current;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001463
*/
bool
grid_box_widening_history() {
  typedef Domain_Product<Grid, Rational_Box> Forward;
  typedef Domain_Product<Rational_Box, Grid> Reverse;
  const bool direct
    = grid_box_history_steps<Forward::Direct_Product, false>
      ("direct grid/box");
  const bool reverse_direct
    = grid_box_history_steps<Reverse::Direct_Product, true>
      ("direct box/grid");
  const bool smash
    = grid_box_history_steps<Forward::Smash_Product, false>
      ("smash grid/box");
  const bool reverse_smash
    = grid_box_history_steps<Reverse::Smash_Product, true>
      ("smash box/grid");
  return direct && reverse_direct && smash && reverse_smash;
}

// The diagonal strip transfers the retained box endpoint to its other
// variable.  Check the resulting lazy reduction over bounded steps.
/*!
  @verifies PPL-SPEC-001463
*/
C_Polyhedron
strip_polyhedron() {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron poly(2);
  poly.add_constraint(A >= 0);
  poly.add_constraint(B >= 0);
  poly.add_constraint(A - B <= 1);
  poly.add_constraint(B - A <= 1);
  return poly;
}

/*!
  @verifies PPL-SPEC-001463
*/
Rational_Box
strip_box(int a_cap, int b_cap) {
  const Variable A(0);
  const Variable B(1);
  Rational_Box box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(B >= 0);
  box.add_constraint(A <= a_cap);
  box.add_constraint(B <= b_cap);
  return box;
}

/*!
  @verifies PPL-SPEC-001463
*/
template <typename Product_Type, bool Reverse>
bool
strip_box_reduction_steps(const char* label) {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron seed = strip_polyhedron();
  seed.add_constraint(B <= 3);
  Product_Type previous(seed);
  if (component<C_Polyhedron, Reverse>(previous) != seed
      || component<Rational_Box, !Reverse>(previous) != strip_box(4, 3)
      || !previous.OK()) {
    return false;
  }
  for (int cap = 4; cap <= 9; ++cap) {
    C_Polyhedron input = strip_polyhedron();
    input.add_constraint(A <= cap);
    input.add_constraint(B <= cap);
    Product_Type current(input);
    if (component<C_Polyhedron, Reverse>(current) != input
        || component<Rational_Box, !Reverse>(current) != strip_box(cap, cap)
        || !current.OK() || !current.contains(previous)
        || previous.contains(current)) {
      return false;
    }
    const Product_Type saved_previous(previous);
    const Product_Type saved_current(current);
    current.widening_assign(previous);
    // Check the lazy state before observing either component.
    if (!current.OK()) {
      return false;
    }
    const bool keep_a = (cap % 2 == 0);
    C_Polyhedron expected_poly = strip_polyhedron();
    if (keep_a) {
      expected_poly.add_constraint(A <= cap);
    }
    else {
      expected_poly.add_constraint(B <= cap);
    }
    const Rational_Box expected_box
      = strip_box(keep_a ? cap : cap + 1, keep_a ? cap + 1 : cap);
    const C_Polyhedron& poly = component<C_Polyhedron, Reverse>(current);
    const Rational_Box& box = component<Rational_Box, !Reverse>(current);
    nout << "product widening strip: " << label
         << ", cap=" << cap << std::endl;
    print_constraints(poly, "*** reduced strip ***");
    print_constraints(box, "*** reduced strip box ***");
    if (poly != expected_poly || box != expected_box || !current.OK()
        || !current.contains(saved_current)
        || !current.contains(saved_previous) || previous.contains(current)
        || previous != saved_previous) {
      return false;
    }
    previous = current;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001463
*/
bool
strip_box_lazy_reduction() {
  typedef Domain_Product<C_Polyhedron, Rational_Box>::Constraints_Product
    Forward;
  typedef Domain_Product<Rational_Box, C_Polyhedron>::Constraints_Product
    Reverse;
  const bool forward
    = strip_box_reduction_steps<Forward, false>("polyhedron/box");
  const bool reverse
    = strip_box_reduction_steps<Reverse, true>("box/polyhedron");
  return forward && reverse;
}

/*!
  \brief Widens an upper bound whose reduced components are incomparable.

  With the congruences reduction, the reduced grid of \p x is B = 1, while
  the reduced grid of u = x |_| y is A = -1 (the polyhedron equality A = -1
  is shared only by the reduction of u). The represented set of x is
  included in that of u, but the componentwise test fails, and widening u
  by x used to violate the grid widening precondition.
  @verifies PPL-SPEC-001463
*/
bool
congruences_upper_bound_widening_with_incomparable_components() {
  typedef Domain_Product<C_Polyhedron, Grid>::Congruences_Product CProduct;
  Variable A(0);
  Variable B(1);
  CProduct x(2);
  x.refine_with_constraint(-A + B >= 2);
  x.refine_with_constraint(2*B >= 1);
  x.refine_with_constraint(-A >= -1);
  x.refine_with_constraint(2*A - B >= -4);
  x.refine_with_constraint(A >= -1);
  x.refine_with_constraint(-B >= -3);
  x.refine_with_congruence((B %= 1) / 3);
  CProduct y(2);
  y.refine_with_constraint(A - 2*B >= 2);
  y.refine_with_constraint(B >= -5);
  y.refine_with_constraint(-B >= -1);
  y.refine_with_constraint(-A >= -2);
  y.refine_with_constraint(A >= -3);
  y.refine_with_congruence((-A %= -3) / 4);

  CProduct u(x);
  u.upper_bound_assign(y);
  CProduct w(u);
  w.widening_assign(x);

  print_congruences(w, "*** w congruences ***");
  print_constraints(w, "*** w constraints ***");

  // Points of x, of y and of u must belong to the widened product.
  bool ok = w.OK();
  const Generator points[] = { point(-A + B), point(-A - 2*B),
                               point(-A - 5*B), point(-A) };
  for (const Generator& g : points) {
    ok = ok && w.relation_with(g) == Poly_Gen_Relation::subsumes();
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(product_widening_preserves_stable_coordinate_period);
  DO_TEST(box_threshold_reduction_state);
  DO_TEST(grid_box_lazy_reduction);
  DO_TEST(grid_box_widening_history);
  DO_TEST(strip_box_lazy_reduction);
  DO_TEST(congruences_upper_bound_widening_with_incomparable_components);
END_MAIN

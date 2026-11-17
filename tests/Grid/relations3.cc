/* Test Grid::relation_with(const Constraint&).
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
#include "gridrelationoracle.hh"

namespace {

// A point and an inequality.
/*!
  @verifies PPL-SPEC-001257
*/
bool
singleton_is_included_in_satisfied_inequality() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(A - B));
  print_generators(gr, "*** gr ***");

  bool ok = gr.relation_with(A - B >= 1) == Poly_Con_Relation::is_included();

  return ok;
}

// A line.
/*!
  @verifies PPL-SPEC-001257
*/
bool
affine_line_classifies_halfspaces_and_equalities() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_line(A));
  print_generators(gr, "*** gr ***");

  using namespace Parma_Polyhedra_Library::IO_Operators;

  bool ok = (gr.relation_with(A + 0*B == 0)
             == Poly_Con_Relation::strictly_intersects()
             && gr.relation_with(B > -2)
             == Poly_Con_Relation::is_included()
             && gr.relation_with(B > 2)
             == Poly_Con_Relation::is_disjoint()
             && gr.relation_with(B >= 2)
             == Poly_Con_Relation::is_disjoint()
             && gr.relation_with(B < -2)
             == Poly_Con_Relation::is_disjoint()
             && gr.relation_with(B <= -2)
             == Poly_Con_Relation::is_disjoint()
             && gr.relation_with(B == -2)
             == Poly_Con_Relation::is_disjoint());

  return ok;
}

// Inclusion of a point grid.
/*!
  @verifies PPL-SPEC-001257
*/
bool
singleton_saturates_its_coordinate_equality() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(A + B));
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(B == 1)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates()));

  return ok;
}

// Empty grid.

/*!
  @verifies PPL-SPEC-001257
*/
bool
empty_grid_has_vacuous_constraint_relations() {
  Variable B(1);

  Grid gr(2, EMPTY);
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(B == 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates())
             && gr.relation_with(B > 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates()));

  return ok;
}

// Zero dimension universe grid.
/*!
  @verifies PPL-SPEC-001257
*/
bool
zero_dimensional_universe_classifies_constant_constraints() {
  Grid gr;
  print_generators(gr, "*** gr ***");

  bool ok = (// False.
             gr.relation_with(Linear_Expression(1) == 0)
             == Poly_Con_Relation::is_disjoint()
             && gr.relation_with(Linear_Expression(0) > 0)
             == (Poly_Con_Relation::saturates()
                 && Poly_Con_Relation::is_disjoint())
             // True.
             && gr.relation_with(Linear_Expression(1) == 1)
             == (Poly_Con_Relation::saturates()
                 && Poly_Con_Relation::is_included())
             && gr.relation_with(Linear_Expression(0) >= 0)
             == (Poly_Con_Relation::saturates()
                 && Poly_Con_Relation::is_included())
             // False.
             && gr.relation_with(Linear_Expression(1) < 0)
             == Poly_Con_Relation::is_disjoint()
             // True.
             && gr.relation_with(Linear_Expression(1) >= 0)
             == Poly_Con_Relation::is_included());

  return ok;
}

// A disjoint grid.
/*!
  @verifies PPL-SPEC-001257
*/
bool
affine_lattice_is_disjoint_from_parallel_strict_halfspace() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(2*A + 5*B));
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(5*A - 2*B == 1)
             == Poly_Con_Relation::is_disjoint()
             && gr.relation_with(5*A - 2*B > 1)
             == Poly_Con_Relation::is_disjoint()
             && gr.relation_with(5*A - 2*B >= 1)
             == Poly_Con_Relation::is_disjoint());

  return ok;
}

// Point with a divisor that is greater than zero.
/*!
  @verifies PPL-SPEC-001257
*/
bool
rational_singleton_distinguishes_strict_boundary_constraints() {
  Variable A(0);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(A, 2));
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(A == 3)
             == Poly_Con_Relation::is_disjoint()
             && gr.relation_with(2*A == 1)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates())
             && gr.relation_with(2*A < 1)
             // The point lies on 2*A == 1, outside the strict halfspace.
             == (Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates())
             && gr.relation_with(2*A >= 1)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates()));

  return ok;
}

// Grid with a divisor that is greater than zero: separate spaces.
/*!
  @verifies PPL-SPEC-001257
*/
bool
rational_parameter_grid_classifies_impossible_equality_and_false_constant() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(parameter(A, 5));
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(10*A == 1)
             == Poly_Con_Relation::is_disjoint()
             && gr.relation_with(Linear_Expression(10) > 10)
             // Every point lies on 10 == 10; no point satisfies 10 > 10.
             == (Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates()));

  return ok;
}

// Grid with a divisor that is greater than zero: inclusion.
/*!
  @verifies PPL-SPEC-001257
*/
bool
rational_parameter_grid_saturates_true_constant_constraints() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(parameter(A, 5));
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(Linear_Expression(10) == 10)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates())
             && gr.relation_with(Linear_Expression(10) >= 10)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates()));

  return ok;
}

// Grid with a divisor that is greater than zero: strict intersection.
/*!
  @verifies PPL-SPEC-001257
*/
bool
rational_lattice_strictly_intersects_coordinate_sum_constraints() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(parameter(A, 5));
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(A + B == 0)
             == Poly_Con_Relation::strictly_intersects()
             && gr.relation_with(A + B >= 0)
             == Poly_Con_Relation::strictly_intersects());

  return ok;
}

// Space dimension exception.
/*!
  @verifies PPL-SPEC-001257
*/
bool
constraint_relation_rejects_dimension_mismatch() {
  Variable A(0);
  Variable B(1);

  Grid gr(1);
  print_generators(gr, "*** gr ***");

  try {
    gr.relation_with(A + B >= 0);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Empty grid, where updating finds the grid empty.
/*!
  @verifies PPL-SPEC-001257
*/
bool
equality_update_discovers_empty_grid_before_constraint_relation() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_constraint(A == 1);
  gr.add_constraint(A == 2);
  print_congruences(gr, "*** gr ***");

  bool ok = (gr.relation_with(B == 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates())
             && gr.relation_with(B >= 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates()));

  return ok;
}

// Generators that require the relation_with(cg) GCD calculation.
/*!
  @verifies PPL-SPEC-001257
*/
bool
odd_scalar_lattice_classifies_equality_and_halfspaces() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(3*A));
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(A == 0)
             == Poly_Con_Relation::is_disjoint());

  return ok;
}

// Strict intersection, where generators require the relation_with(cg)
// GCD calculation.
/*!
  @verifies PPL-SPEC-001257
*/
bool
point_difference_lattice_classifies_sum_constraints() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(3*A));
  gr.add_grid_generator(grid_point(6*A));
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(A + B == 0)
             == Poly_Con_Relation::strictly_intersects());

  return ok;
}

// Strict intersection, where generators require the relation_with(cg)
// GCD calculation, with a parameter.
/*!
  @verifies PPL-SPEC-001257
*/
bool
parameter_lattice_classifies_sum_constraints() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(3*A));
  gr.add_grid_generator(parameter(3*A));
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(A + B == 0)
             == Poly_Con_Relation::strictly_intersects());

  return ok;
}

// generators are out of date and the grid is empty.
/*!
  @verifies PPL-SPEC-001257
*/
bool
pending_congruences_discover_empty_grid_before_constraint_relation() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence((A %= 0) / 2);
  gr.add_congruence((A %= 1) / 2);
  print_congruences(gr, "*** gr ***");

  bool ok = (gr.relation_with(A + B == 8)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates())
             && gr.relation_with(A + B > 8)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates()));

  return ok;
}

// A simple example.
/*!
  @verifies PPL-SPEC-001257
*/
bool
offset_coordinate_line_classifies_parallel_halfspaces() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(B));
  gr.add_grid_generator(parameter(A));
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(A > 1)
             == Poly_Con_Relation::strictly_intersects()
             && gr.relation_with(A >= 1)
             == Poly_Con_Relation::strictly_intersects()
             && gr.relation_with(A < 1)
             == Poly_Con_Relation::strictly_intersects()
             && gr.relation_with(A <= 1)
             == Poly_Con_Relation::strictly_intersects());

  return ok;
}

// A grid in 3D.
/*!
  @verifies PPL-SPEC-001257
*/
bool
periodic_parallel_lines_classify_slanted_plane_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  // Regularly spaced parallel lines along a slanted plane in 3D.
  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(A + B + C));
  gr.add_grid_generator(grid_line(A - 2*B + 3*C));
  gr.add_grid_generator(parameter(A - B, 3));
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(A + B + C == 0)
             == Poly_Con_Relation::strictly_intersects()
             && gr.relation_with(A + B == 0)
             == Poly_Con_Relation::strictly_intersects()
             && gr.relation_with(A == 0)
             == Poly_Con_Relation::strictly_intersects()
             && gr.relation_with(Linear_Expression(0) == 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates()));

  return ok;
}

// Zero dimension empty grid.
/*!
  @verifies PPL-SPEC-001257
*/
bool
zero_dimensional_empty_grid_has_vacuous_constant_relations() {
  Grid gr(0, EMPTY);
  print_generators(gr, "*** gr ***");

  bool ok = (// False.
             gr.relation_with(Linear_Expression(1) == 0)
             == (Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates())
             // True.
             && gr.relation_with(Linear_Expression(1) == 1)
             == (Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates())
             // False.
             && gr.relation_with(Linear_Expression(1) < 0)
             == (Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates())
             // True.
             && gr.relation_with(Linear_Expression(1) >= 0)
             == (Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates()));

  return ok;
}

// A variant of affine_lattice_is_disjoint_from_parallel_strict_halfspace.
/*!
  @verifies PPL-SPEC-001257
*/
bool
minimized_affine_lattice_preserves_parallel_halfspace_relations() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(2*A + 5*B));
  // Force minimization.
  (void) gr.minimized_grid_generators();
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with(5*A - 2*B == 1)
             == Poly_Con_Relation::is_disjoint()
             && gr.relation_with(5*A - 2*B > 1)
             == Poly_Con_Relation::is_disjoint()
             && gr.relation_with(5*A - 2*B >= 1)
             == Poly_Con_Relation::is_disjoint());

  return ok;
}

} // namespace


namespace {
/*!
  @verifies PPL-SPEC-001257
*/
Grid coupled_rational_query_grid() {
  const Variable A(0),B(1),C(2);Grid result(3,EMPTY);
  result.add_grid_generator(grid_point(6*A+4*B-3*C,12));
  result.add_grid_generator(parameter(4*A+3*B,6));
  result.add_grid_generator(parameter(2*A-4*B+9*C,12));
  return result;
}

/*! @verifies PPL-SPEC-001257 */
bool nonboundary_affine_annihilator_constraints_have_literal_constant_truth_values() {
  const Variable A(0),B(1),C(2);const Grid input(coupled_rational_query_grid()),saved(input);
  for (Representation rep : {DENSE,SPARSE}) {
    Linear_Expression normal(27*A-36*B-22*C);normal.set_representation(rep);
    if (input.relation_with(normal>=6)!=Poly_Con_Relation::is_included()
        || input.relation_with(normal>6)!=Poly_Con_Relation::is_included()
        || input.relation_with(normal<=8)!=Poly_Con_Relation::is_included()
        || input.relation_with(normal<8)!=Poly_Con_Relation::is_included()
        || input.relation_with(normal>=8)!=Poly_Con_Relation::is_disjoint()
        || input.relation_with(normal<6)!=Poly_Con_Relation::is_disjoint()
        || input.relation_with(normal==7)!=(Poly_Con_Relation::saturates()&&Poly_Con_Relation::is_included()))return false;
  }
  return Grid_Relation_Oracle::same_value(input,saved) && input.OK();
}
/*! @verifies PPL-SPEC-001257 */
bool unbounded_lattice_forms_strictly_intersect_halfspaces_and_selected_equality_layers() {
  const Variable A(0),B(1),C(2);const Grid input(coupled_rational_query_grid()),saved(input);
  const Linear_Expression form=2*A+3*B-C;
  for (int cut : {-10,0,10})
    for (Constraint c : {form>=cut,form>cut,form<=cut,form<cut})
      if (input.relation_with(c)!=Poly_Con_Relation::strictly_intersects())return false;
  // form=9/4+(17/12)k: k=0 and1 attain these two layers; no k attains0.
  return input.relation_with(4*form==9)==Poly_Con_Relation::strictly_intersects()
    && input.relation_with(3*form==11)==Poly_Con_Relation::strictly_intersects()
    && input.relation_with(form==0)==Poly_Con_Relation::is_disjoint() && Grid_Relation_Oracle::same_value(input,saved) && input.OK();
}
/*! @verifies PPL-SPEC-001257 */
bool inequality_queries_discover_latent_empty_grids_before_any_emptiness_prequery() {
  const Variable A(0);const Poly_Con_Relation vacuous=Poly_Con_Relation::saturates()&&Poly_Con_Relation::is_included()&&Poly_Con_Relation::is_disjoint();
  for (dimension_type dim : {1U,3U})for (bool strict : {false,true}) {
    Grid latent(dim);latent.add_congruence((A==0)/0);latent.add_congruence((A==1)/0);
    if (latent.relation_with(strict ? A>0 : A>=0)!=vacuous
        || latent!=Grid(dim,EMPTY) || !latent.OK())return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001257 */
bool constraint_dimension_rejections_leave_literal_constant_query_followups_available() {
  const Poly_Con_Relation vacuous=Poly_Con_Relation::saturates()&&Poly_Con_Relation::is_included()&&Poly_Con_Relation::is_disjoint();
  for (dimension_type dim : {0U,1U,3U})for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    const Grid input(dim,kind),saved(input);bool caught=false;
    try { input.relation_with(Variable(dim)>0); }catch (const std::invalid_argument&) { caught=true; }
    if (!caught || input!=saved)return false;
    const Poly_Con_Relation positive=kind==EMPTY ? vacuous : Poly_Con_Relation::is_included();
    const Poly_Con_Relation negative=kind==EMPTY ? vacuous : Poly_Con_Relation::is_disjoint();
    if (input.relation_with(Linear_Expression(1)>0)!=positive
        || input.relation_with(Linear_Expression(-1)>=0)!=negative || !input.OK())return false;
  }
  return true;
}
} // namespace

namespace {

/*! @verifies PPL-SPEC-001256
    @verifies PPL-SPEC-001257 */
bool
wide_point_differences_do_not_limit_relation_classification() {
  const Variable A(0), B(1);
  for (Representation rep : {DENSE, SPARSE}) {
    Grid_Generator_System generators;
    generators.set_representation(rep);
    generators.insert(grid_point(120*A + 11*B, 11));
    generators.insert(grid_point(121*A + 11*B, 11));
    generators.insert(grid_line(A));
    const Grid input(generators);
    const Grid saved(input);
    // B=1 and A is free. Point cross-products used to construct a cached
    // displacement exceed int8, although every input and relation fits.
    if (input.relation_with(13*B >= 14) != Poly_Con_Relation::is_disjoint()
        || input.relation_with(13*B < 14) != Poly_Con_Relation::is_included()
        || input.relation_with(13*B > 13)
             != (Poly_Con_Relation::saturates()
                 && Poly_Con_Relation::is_disjoint())
        || input.relation_with(A >= 0)
             != Poly_Con_Relation::strictly_intersects()
        || input.relation_with((13*B %= 14) / 17)
             != Poly_Con_Relation::is_disjoint()
        || !Grid_Relation_Oracle::same_value(input, saved) || !input.OK())
      {
        return false;
      }
  }
  return true;
}

/*! @verifies PPL-SPEC-001256
    @verifies PPL-SPEC-001257 */
bool
wide_rational_point_comparisons_preserve_all_relation_flags() {
  const dimension_type n
    = std::numeric_limits<int32_t>::max() / (127 * 127 * 127) + 2;
  Linear_Expression coordinates(DENSE), normal(DENSE);
  coordinates.set_space_dimension(n);
  normal.set_space_dimension(n);
  for (dimension_type i = 0; i < n; ++i) {
    const int value = i + 1 == n ? 126 : 127;
    coordinates.set_coefficient(Variable(i), value);
    normal.set_coefficient(Variable(i), value);
  }
  Grid_Generator_System generators;
  generators.set_representation(DENSE);
  generators.insert(grid_point(coordinates, 127));
  coordinates.set_coefficient(Variable(n - 1), 125);
  generators.insert(grid_point(coordinates, 127));
  const Grid input(generators);
  // The scalar image is (s-126*k)/127, with
  // s=(n-1)*127^2+126^2. Comparing the supporting images by
  // cross-products exceeds int32 although both scalar numerators fit.
  const auto intersects = Poly_Con_Relation::strictly_intersects();
  const auto equality = (n - 1) % 126 == 0
    ? intersects : Poly_Con_Relation::is_disjoint();
  return input.relation_with(normal >= 0) == intersects
    && input.relation_with(normal > 0) == intersects
    && input.relation_with(-normal > 0) == intersects
    && input.relation_with((normal == 0) / 0) == equality
    && input.relation_with((normal %= 0) / 125) == intersects
    && input.relation_with((normal %= 1) / 125) == intersects;
}

} // namespace

namespace {

/*! @verifies PPL-SPEC-001257 */
bool
strict_polyhedron_constraints_ignore_unused_grid_coordinates() {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron positive(1), negative(1);
  positive.add_constraint(A > 0);
  negative.add_constraint(A < 0);
  const Constraint greater = *positive.constraints().begin();
  const Constraint less = *negative.constraints().begin();
  Grid_Generator_System generators;
  generators.insert(grid_point(A + 10*B + 20*C));
  generators.insert(grid_line(B));
  const Grid grid(generators);
  return grid.relation_with(greater) == Poly_Con_Relation::is_included()
    && grid.relation_with(less) == Poly_Con_Relation::is_disjoint();
}

} // namespace

BEGIN_MAIN
  DO_TEST(strict_polyhedron_constraints_ignore_unused_grid_coordinates);
  DO_TEST(wide_point_differences_do_not_limit_relation_classification);
  DO_TEST(wide_rational_point_comparisons_preserve_all_relation_flags);
  DO_TEST(singleton_is_included_in_satisfied_inequality);
  DO_TEST(affine_line_classifies_halfspaces_and_equalities);
  DO_TEST(singleton_saturates_its_coordinate_equality);
  DO_TEST(empty_grid_has_vacuous_constraint_relations);
  DO_TEST(zero_dimensional_universe_classifies_constant_constraints);
  DO_TEST(affine_lattice_is_disjoint_from_parallel_strict_halfspace);
  DO_TEST(rational_singleton_distinguishes_strict_boundary_constraints);
  DO_TEST(rational_parameter_grid_classifies_impossible_equality_and_false_constant);
  DO_TEST(rational_parameter_grid_saturates_true_constant_constraints);
  DO_TEST(rational_lattice_strictly_intersects_coordinate_sum_constraints);
  DO_TEST(constraint_relation_rejects_dimension_mismatch);
  DO_TEST(equality_update_discovers_empty_grid_before_constraint_relation);
  DO_TEST(odd_scalar_lattice_classifies_equality_and_halfspaces);
  DO_TEST(point_difference_lattice_classifies_sum_constraints);
  DO_TEST(parameter_lattice_classifies_sum_constraints);
  DO_TEST(pending_congruences_discover_empty_grid_before_constraint_relation);
  DO_TEST(offset_coordinate_line_classifies_parallel_halfspaces);
  DO_TEST(periodic_parallel_lines_classify_slanted_plane_constraints);
  DO_TEST(zero_dimensional_empty_grid_has_vacuous_constant_relations);
  DO_TEST(minimized_affine_lattice_preserves_parallel_halfspace_relations);
  DO_TEST(nonboundary_affine_annihilator_constraints_have_literal_constant_truth_values);
  DO_TEST(unbounded_lattice_forms_strictly_intersect_halfspaces_and_selected_equality_layers);
  DO_TEST(inequality_queries_discover_latent_empty_grids_before_any_emptiness_prequery);
  DO_TEST(constraint_dimension_rejections_leave_literal_constant_query_followups_available);
END_MAIN

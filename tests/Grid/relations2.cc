/* Test Grid::relation_with(cg).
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

// A proper congruence and a disjoint point.
bool
point_is_disjoint_from_wrong_congruence_residue() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(A - B));
  print_generators(gr, "*** gr ***");

  bool ok
    = gr.relation_with((A - B %= 1) / 2) == Poly_Con_Relation::is_disjoint();

  return ok;
}

// A proper congruence and an included grid.
bool
periodic_parameter_grid_is_included_in_coarser_congruence() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(4*A));
  print_generators(gr, "*** gr ***");

  bool ok
    = (gr.relation_with((A %= 0) / 2) == Poly_Con_Relation::is_included());

  return ok;
}

// A proper congruence and an intersected grid.
bool
coprime_lattice_period_strictly_intersects_congruence() {
  Variable A(0);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(2*A));
  print_generators(gr, "*** gr ***");

  bool ok
    =  (gr.relation_with((A + C %= 0) / 3)
        == Poly_Con_Relation::strictly_intersects());

  return ok;
}

// A line and equalities.
bool
affine_line_relations_distinguish_equalities() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_line(A));
  print_generators(gr, "*** gr ***");

  bool ok
    = (gr.relation_with((A + 0*B %= 0) / 0)
         == Poly_Con_Relation::strictly_intersects()
       && gr.relation_with((B + 0*B %= -2) / 0)
         == Poly_Con_Relation::is_disjoint());

  return ok;
}

// Inclusion of a point grid.
bool
integral_point_is_included_in_integrality_congruence() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(A + B));
  print_generators(gr, "*** gr ***");

  bool ok
    = (gr.relation_with(A + 0*B %= 0) == Poly_Con_Relation::is_included());

  return ok;
}

// Empty grid.

bool
empty_grid_has_vacuous_congruence_relations() {
  Variable B(1);

  Grid gr(2, EMPTY);
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with((B %= 0) / 2)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates()));

  return ok;
}

// Zero dimension universe grid.
bool
zero_dimensional_universe_classifies_constant_congruences() {
  Grid gr;
  print_generators(gr, "*** gr ***");

  bool ok
    = (// Trivially false congruence.
       gr.relation_with(Congruence::zero_dim_false())
       == Poly_Con_Relation::is_disjoint()
       // False congruence.
       && gr.relation_with((Linear_Expression(5) %= 1) / 3)
       == Poly_Con_Relation::is_disjoint()
       // False equality.
       && gr.relation_with((Linear_Expression(1) %= 0) / 0)
       == Poly_Con_Relation::is_disjoint()
       // Proper congruence.
       && gr.relation_with(Linear_Expression(1) %= 1)
       == (Poly_Con_Relation::is_included()
           && Poly_Con_Relation::saturates())
       // Proper congruence.
       && gr.relation_with((Linear_Expression(5) %= 1) / 4)
       == (Poly_Con_Relation::is_included()
           && Poly_Con_Relation::saturates())
       // Equality.
       && gr.relation_with(Linear_Expression(1) %= 1)
       == (Poly_Con_Relation::is_included()
           && Poly_Con_Relation::saturates())
       // Integrality congruence.
       && gr.relation_with(Congruence::zero_dim_integrality())
       == (Poly_Con_Relation::is_included()
           && Poly_Con_Relation::saturates()));

  return ok;
}

// A congruence and a disjoint grid.
bool
normal_equality_is_disjoint_from_generator_lattice() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(2*A + 5*B));
  print_generators(gr, "*** gr ***");

  bool ok
    = (gr.relation_with((5*A - 2*B == 1) / 0)
       == Poly_Con_Relation::is_disjoint());

  return ok;
}

// A congruence and a disjoint grid.
bool
universe_strictly_intersects_proper_congruence() {
  Variable A(0);
  Variable D(3);

  Grid gr(4);
  print_generators(gr, "*** gr ***");

  bool ok
    = (gr.relation_with(A - 2*D %= 0)
       == Poly_Con_Relation::strictly_intersects());

  return ok;
}

// Point with a divisor that is greater than zero.
bool
rational_singleton_classifies_exact_congruence_boundaries() {
  Variable A(0);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(A, 2));
  print_generators(gr, "*** gr ***");

  bool ok
    = (gr.relation_with((A %= 3) / 0)
       == Poly_Con_Relation::is_disjoint()
       && gr.relation_with((2*A %= 1) / 0)
       == (Poly_Con_Relation::is_included()
           && Poly_Con_Relation::saturates())
       && gr.relation_with(2*A %= 1)
       == Poly_Con_Relation::is_included());

  return ok;
}

// Grid with a divisor that is greater than zero: separate spaces.
bool
rational_parameter_grid_misses_incompatible_equality() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(parameter(A, 5));
  print_generators(gr, "*** gr ***");

  bool ok = (gr.relation_with((10*A %= 1) / 0)
             == Poly_Con_Relation::is_disjoint());

  return ok;
}

// Grid with a divisor that is greater than zero: inclusion.
bool
rational_parameter_grid_satisfies_coarser_integrality() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(parameter(A, 5));
  print_generators(gr, "*** gr ***");

  bool ok
    = (gr.relation_with((10*A %= 0) / 1)
       == Poly_Con_Relation::is_included());

  return ok;
}

// Grid with a divisor that is greater than zero: strict intersection.
bool
rational_parameter_grid_strictly_intersects_finer_integrality() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(parameter(A, 5));
  print_generators(gr, "*** gr ***");

  bool ok
    = (gr.relation_with(A %= 0)
       == Poly_Con_Relation::strictly_intersects());

  return ok;
}

// Space dimension exception.
bool
congruence_relation_rejects_dimension_mismatch() {
  Variable A(0);
  Variable B(1);

  Grid gr(1);
  print_generators(gr, "*** gr ***");

  try {
    gr.relation_with(A + B %= 0);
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
bool
equality_update_discovers_empty_grid_before_congruence_relation() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_constraint(A == 1);
  gr.add_constraint(A == 2);
  print_generators(gr, "*** gr ***");

  bool ok
    = (gr.relation_with((B %= 0) / 2)
       == (Poly_Con_Relation::is_included()
           && Poly_Con_Relation::is_disjoint()
           && Poly_Con_Relation::saturates()));

  return ok;
}

// Generators that require the relation_with(cg) GCD calculation.
bool
generator_gcd_detects_disjoint_odd_and_modulus_four_lattices() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(3*A));
  print_generators(gr, "*** gr ***");

  bool ok
    = (gr.relation_with((A %= 0) / 4)
       == Poly_Con_Relation::is_disjoint());

  return ok;
}

// Strict intersection, where generators require the relation_with(cg)
// GCD calculation.
bool
point_difference_gcd_detects_strict_modular_intersection() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point(3*A));
  gr.add_grid_generator(grid_point(6*A));
  print_generators(gr, "*** gr ***");

  bool ok
    = (gr.relation_with((A %= 0) / 8)
       == Poly_Con_Relation::strictly_intersects());

  return ok;
}

// Strict intersection, where generators require the relation_with(cg)
// GCD calculation, with a parameter.
bool
parameter_gcd_detects_strict_modular_intersection() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point(3*A));
  gr.add_grid_generator(parameter(3*A));
  print_generators(gr, "*** gr ***");

  bool ok
    = (gr.relation_with((A %= 0) / 8)
       == Poly_Con_Relation::strictly_intersects());

  return ok;
}

// generators are not up-to-date and the grid is empty.
bool
pending_congruences_discover_empty_grid_before_relation() {
  Variable A(0);

  Grid gr(1);
  gr.add_congruence((A %= 0) / 2);
  gr.add_congruence((A %= 1) / 2);
  print_congruences(gr, "*** gr ***");

  bool ok
    = (gr.relation_with((A %= 0) / 8)
       == (Poly_Con_Relation::is_included()
           && Poly_Con_Relation::is_disjoint()
           && Poly_Con_Relation::saturates()));

  return ok;
}

// Grid strictly intersects where the inhomogeneous term is non-zero.
bool
shifted_congruence_strictly_intersects_integer_grid() {
  Variable A(0);

  Grid gr(1);
  gr.add_congruence((A %= 0) / 1);
  print_congruences(gr, "*** gr ***");

  bool ok
    = (gr.relation_with((2*A %= 1) / 3)
       == (Poly_Con_Relation::strictly_intersects()));

  return ok;
}

} // namespace


namespace {
Grid coupled_rational_query_grid() {
  const Variable A(0),B(1),C(2);Grid result(3,EMPTY);
  result.add_grid_generator(grid_point(6*A+4*B-3*C,12));
  result.add_grid_generator(parameter(4*A+3*B,6));
  result.add_grid_generator(parameter(2*A-4*B+9*C,12));
  return result;
}

bool coupled_lattice_residues_distinguish_inclusion_disjointness_and_strict_intersection() {
  const Variable A(0),B(1),C(2);const Grid input(coupled_rational_query_grid()),saved(input);
  for (Representation rep : {DENSE,SPARSE}) {
    Linear_Expression normal(27*A-36*B-22*C),periodic(12*(2*A+3*B-C));
    normal.set_representation(rep);periodic.set_representation(rep);
    if (input.relation_with((normal==7)/0)!=(Poly_Con_Relation::is_included()&&Poly_Con_Relation::saturates())
        || input.relation_with((periodic%=27)/17)!=Poly_Con_Relation::is_included()
        || input.relation_with((periodic%=28)/17)!=Poly_Con_Relation::is_disjoint()
        || input.relation_with((periodic%=27)/34)!=Poly_Con_Relation::strictly_intersects())return false;
  }
  return input==saved && input.OK();
}
bool coprime_parameter_images_meet_every_residue_but_not_every_sublattice() {
  const Variable A(0),B(1),C(2);const Grid input(coupled_rational_query_grid()),saved(input);
  const Linear_Expression integer_image=6*(3*A-2*B+4*C+5);
  // Its origin29 and steps6,25 give the whole Z, since25-4*6=1.
  for (int modulus : {2,3,5})for (int residue : {-2,-1,0,1,2})
    if (input.relation_with((integer_image%=residue)/modulus)
        !=Poly_Con_Relation::strictly_intersects())return false;
  return input.relation_with((integer_image%=0)/1)==Poly_Con_Relation::is_included()
    && input==saved && input.OK();
}
bool a_released_real_direction_changes_periodic_residues_to_strict_intersections() {
  const Variable A(0),B(1),C(2);Grid input(coupled_rational_query_grid());
  input.add_grid_generator(grid_line(4*A+3*B));const Grid saved(input);
  const Linear_Expression transverse=2*A+3*B-C,normal=27*A-36*B-22*C;
  for (int residue : {-3,0,5}) {
    if (input.relation_with((12*transverse%=residue)/17)!=Poly_Con_Relation::strictly_intersects()
        || input.relation_with((transverse==residue)/0)!=Poly_Con_Relation::strictly_intersects())return false;
  }
  return input.relation_with((normal==7)/0)==(Poly_Con_Relation::is_included()&&Poly_Con_Relation::saturates())
    && input.relation_with((normal==8)/0)==Poly_Con_Relation::is_disjoint() && input==saved && input.OK();
}
bool congruence_queries_discover_latent_empty_grids_and_preserve_rejection_inputs() {
  const Variable A(0);Grid latent(3);latent.add_congruence((A==0)/0);latent.add_congruence((A==1)/0);
  const Poly_Con_Relation vacuous=Poly_Con_Relation::saturates()&&Poly_Con_Relation::is_included()&&Poly_Con_Relation::is_disjoint();
  if (latent.relation_with((A%=0)/2)!=vacuous || !latent.is_empty())return false;
  for (dimension_type dim : {0U,1U,3U})for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    const Grid input(dim,kind),saved(input);const Congruence wrong=(Variable(dim)%=0)/2;bool caught=false;
    try { input.relation_with(wrong); }catch (const std::invalid_argument&) { caught=true; }
    if (!caught || input!=saved)return false;
    const Poly_Con_Relation expected=kind==EMPTY ? vacuous : (Poly_Con_Relation::saturates()&&Poly_Con_Relation::is_included());
    if (input.relation_with((Linear_Expression(0)==0)/0)!=expected || !input.OK())return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(point_is_disjoint_from_wrong_congruence_residue);
  DO_TEST(periodic_parameter_grid_is_included_in_coarser_congruence);
  DO_TEST(coprime_lattice_period_strictly_intersects_congruence);
  DO_TEST(affine_line_relations_distinguish_equalities);
  DO_TEST(integral_point_is_included_in_integrality_congruence);
  DO_TEST(empty_grid_has_vacuous_congruence_relations);
  DO_TEST(zero_dimensional_universe_classifies_constant_congruences);
  DO_TEST(normal_equality_is_disjoint_from_generator_lattice);
  DO_TEST(universe_strictly_intersects_proper_congruence);
  DO_TEST(rational_singleton_classifies_exact_congruence_boundaries);
  DO_TEST(rational_parameter_grid_misses_incompatible_equality);
  DO_TEST(rational_parameter_grid_satisfies_coarser_integrality);
  DO_TEST(rational_parameter_grid_strictly_intersects_finer_integrality);
  DO_TEST(congruence_relation_rejects_dimension_mismatch);
  DO_TEST(equality_update_discovers_empty_grid_before_congruence_relation);
  DO_TEST(generator_gcd_detects_disjoint_odd_and_modulus_four_lattices);
  DO_TEST(point_difference_gcd_detects_strict_modular_intersection);
  DO_TEST(parameter_gcd_detects_strict_modular_intersection);
  DO_TEST(pending_congruences_discover_empty_grid_before_relation);
  DO_TEST(shifted_congruence_strictly_intersects_integer_grid);
  DO_TEST(coupled_lattice_residues_distinguish_inclusion_disjointness_and_strict_intersection);
  DO_TEST(coprime_parameter_images_meet_every_residue_but_not_every_sublattice);
  DO_TEST(a_released_real_direction_changes_periodic_residues_to_strict_intersections);
  DO_TEST(congruence_queries_discover_latent_empty_grids_and_preserve_rejection_inputs);
END_MAIN

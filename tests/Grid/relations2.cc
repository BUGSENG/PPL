/* Test Grid::relation_with(cg).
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
#include <algorithm>
#include <stdexcept>
#include <vector>

namespace {

// A proper congruence and a disjoint point.
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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

/*!
  @verifies PPL-SPEC-001256
*/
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
/*! @verifies PPL-SPEC-001256 */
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
/*!
  @verifies PPL-SPEC-001257
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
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
/*!
  @verifies PPL-SPEC-001256
*/
Grid coupled_rational_query_grid() {
  const Variable A(0),B(1),C(2);Grid result(3,EMPTY);
  result.add_grid_generator(grid_point(6*A+4*B-3*C,12));
  result.add_grid_generator(parameter(4*A+3*B,6));
  result.add_grid_generator(parameter(2*A-4*B+9*C,12));
  return result;
}

/*! @verifies PPL-SPEC-001256 */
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
  return Grid_Relation_Oracle::same_value(input,saved) && input.OK();
}
/*! @verifies PPL-SPEC-001256 */
bool coprime_parameter_images_meet_every_residue_but_not_every_sublattice() {
  const Variable A(0),B(1),C(2);const Grid input(coupled_rational_query_grid()),saved(input);
  const Linear_Expression integer_image=6*(3*A-2*B+4*C+5);
  // Its origin29 and steps6,25 give the whole Z, since25-4*6=1.
  for (int modulus : {2,3,5})for (int residue : {-2,-1,0,1,2})
    if (input.relation_with((integer_image%=residue)/modulus)
        !=Poly_Con_Relation::strictly_intersects())return false;
  return input.relation_with((integer_image%=0)/1)==Poly_Con_Relation::is_included()
    && Grid_Relation_Oracle::same_value(input,saved) && input.OK();
}
/*! @verifies PPL-SPEC-001256 */
bool a_released_real_direction_changes_periodic_residues_to_strict_intersections() {
  const Variable A(0),B(1),C(2);Grid input(coupled_rational_query_grid());
  input.add_grid_generator(grid_line(4*A+3*B));const Grid saved(input);
  const Linear_Expression transverse=2*A+3*B-C,normal=27*A-36*B-22*C;
  for (int residue : {-3,0,5}) {
    if (input.relation_with((12*transverse%=residue)/17)!=Poly_Con_Relation::strictly_intersects()
        || input.relation_with((transverse==residue)/0)!=Poly_Con_Relation::strictly_intersects())return false;
  }
  return input.relation_with((normal==7)/0)==(Poly_Con_Relation::is_included()&&Poly_Con_Relation::saturates())
    && input.relation_with((normal==8)/0)==Poly_Con_Relation::is_disjoint() && Grid_Relation_Oracle::same_value(input,saved) && input.OK();
}
/*! @verifies PPL-SPEC-001256 */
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

namespace {

/*!
  @verifies PPL-SPEC-001256
*/
struct Scalar_Image_Row {
  /*!
    @verifies PPL-SPEC-001256
  */
  enum Kind { POINT, PARAMETER, LINE } kind;
  int a;
  int b;
  int divisor;
};

/*!
  @verifies PPL-SPEC-001256
*/
struct Scalar_Image_Query {
  int a;
  int b;
  int constant;
  int modulus;
};

// Compute the complete affine image from literal rational generators.  This
// oracle does not use a Grid conversion, minimized representation or query.
/*!
  @verifies PPL-SPEC-001256
*/
Poly_Con_Relation
literal_scalar_image_relation(const std::vector<Scalar_Image_Row>& rows,
                              const Scalar_Image_Query& query) {
  mpq_class origin;
  bool found_point = false;
  std::vector<mpq_class> directions;
  for (const Scalar_Image_Row& row : rows) {
    mpq_class value(query.a * row.a + query.b * row.b, row.divisor);
    value.canonicalize();
    if (row.kind == Scalar_Image_Row::LINE) {
      if (value != 0) {
        return Poly_Con_Relation::strictly_intersects();
      }
    }
    else if (row.kind == Scalar_Image_Row::PARAMETER) {
      directions.push_back(value);
    }
    else if (found_point) {
      directions.push_back(value + query.constant - origin);
    }
    else {
      origin = value + query.constant;
      found_point = true;
    }
  }
  // Every model below contains at least one supporting point.
  if (!found_point) {
    throw std::logic_error("scalar-image model has no point");
  }
  mpz_class scale = origin.get_den();
  for (const mpq_class& direction : directions) {
    mpz_lcm(scale.get_mpz_t(), scale.get_mpz_t(),
            direction.get_den().get_mpz_t());
  }
  const mpq_class scaled_origin = origin * scale;
  const mpz_class residue = scaled_origin.get_num();
  mpz_class period = 0;
  for (const mpq_class& direction : directions) {
    const mpq_class scaled_direction = direction * scale;
    mpz_gcd(period.get_mpz_t(), period.get_mpz_t(),
            scaled_direction.get_num().get_mpz_t());
  }
  if (query.modulus == 0) {
    if (period == 0) {
      return residue == 0
        ? Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates()
        : Poly_Con_Relation::is_disjoint();
    }
    return residue % period == 0
      ? Poly_Con_Relation::strictly_intersects()
      : Poly_Con_Relation::is_disjoint();
  }
  const mpz_class modulus = query.modulus * scale;
  if (residue % modulus == 0 && period % modulus == 0) {
    return Poly_Con_Relation::is_included();
  }
  mpz_class intersection_period;
  mpz_gcd(intersection_period.get_mpz_t(), period.get_mpz_t(),
          modulus.get_mpz_t());
  return residue % intersection_period == 0
    ? Poly_Con_Relation::strictly_intersects()
    : Poly_Con_Relation::is_disjoint();
}

/*!
  @verifies PPL-SPEC-001256
*/
bool
check_scalar_image_orders_and_histories(
    const std::vector<Scalar_Image_Row>& rows,
    const std::vector<Scalar_Image_Query>& queries) {
  const Variable A(0), B(1);
  std::vector<unsigned> order;
  for (unsigned i = 0; i != rows.size(); ++i) {
    order.push_back(i);
  }
  do {
    for (Representation representation : {DENSE, SPARSE}) {
      for (unsigned history = 0; history != 4; ++history) {
        for (const Scalar_Image_Query& query : queries) {
          Grid_Generator_System generators;
          for (unsigned index : order) {
            const Scalar_Image_Row& row = rows.at(index);
            Linear_Expression expression(row.a * A + row.b * B);
            expression.set_space_dimension(2);
            expression.set_representation(representation);
            if (row.kind == Scalar_Image_Row::POINT) {
              generators.insert(grid_point(expression, row.divisor));
            }
            else if (row.kind == Scalar_Image_Row::PARAMETER) {
              generators.insert(parameter(expression, row.divisor));
            }
            else {
              generators.insert(grid_line(expression));
            }
          }
          Grid input(generators);
          if (history == 1) {
            input.congruences();
          }
          else if (history == 2) {
            input.minimized_congruences();
          }
          else if (history == 3) {
            input.minimized_grid_generators();
          }
          const Grid saved(input);
          Linear_Expression expression(query.a * A + query.b * B
                                       + query.constant);
          expression.set_space_dimension(2);
          expression.set_representation(representation);
          const Congruence congruence = (expression %= 0) / query.modulus;
          const Poly_Con_Relation expected
            = literal_scalar_image_relation(rows, query);
          const Poly_Con_Relation actual = input.relation_with(congruence);
          if (actual != expected) {
            nout << "scalar-image mismatch: order=";
            for (unsigned index : order) {
              nout << index << ' ';
            }
            nout << "representation=" << representation
                 << ", history=" << history << ", query=("
                 << query.a << ',' << query.b << ',' << query.constant
                 << "; modulus=" << query.modulus << ")\n"
                 << "actual=";
            actual.ascii_dump(nout);
            nout << ", expected=";
            expected.ascii_dump(nout);
            nout << '\n';
            return false;
          }
          // Comparison is deliberately last: it may minimize a representation,
          // and each next query starts again from a fresh generator system.
          if (!input.OK() || input != saved) {
            return false;
          }
        }
      }
    }
  } while (std::next_permutation(order.begin(), order.end()));
  return true;
}

/*!
  @verifies PPL-SPEC-001256
*/
std::vector<Scalar_Image_Query>
one_axis_scalar_queries() {
  return {{1, 0, 0, 0}, {1, 0, -1, 0}, {1, 0, 0, 1},
          {1, 0, 0, 2}, {1, 0, -1, 2}, {1, 0, 0, 3},
          {1, 0, -1, 3}, {-2, 0, 1, 3}, {2, 0, -1, 0},
          {2, 0, -1, 3}, {0, 0, 0, 0}, {0, 0, 1, 0}};
}

/*! @verifies PPL-SPEC-001256 */
bool
prefix_parameters_preserve_strict_congruence_intersection() {
  return check_scalar_image_orders_and_histories(
    {{Scalar_Image_Row::PARAMETER, 2, 0, 1},
     {Scalar_Image_Row::POINT, 1, 0, 1}}, {{1, 0, 0, 3}});
}

/*! @verifies PPL-SPEC-001256 */
bool
rational_supporting_points_scale_the_congruence_modulus() {
  return check_scalar_image_orders_and_histories(
    {{Scalar_Image_Row::POINT, 1, 0, 2}}, one_axis_scalar_queries());
}

/*! @verifies PPL-SPEC-001256 */
bool
rational_parameter_cosets_use_common_numerator_units() {
  return check_scalar_image_orders_and_histories(
    {{Scalar_Image_Row::PARAMETER, 2, 0, 3},
     {Scalar_Image_Row::POINT, 1, 0, 2}}, one_axis_scalar_queries());
}

/*! @verifies PPL-SPEC-001256 */
bool
prefix_parameters_can_reach_a_nonzero_supporting_point_equality() {
  return check_scalar_image_orders_and_histories(
    {{Scalar_Image_Row::PARAMETER, 2, 0, 1},
     {Scalar_Image_Row::POINT, 4, 0, 1}}, one_axis_scalar_queries());
}

/*! @verifies PPL-SPEC-001256 */
bool
odd_equality_cosets_remain_disjoint_in_every_generator_order() {
  return check_scalar_image_orders_and_histories(
    {{Scalar_Image_Row::PARAMETER, 2, 0, 1},
     {Scalar_Image_Row::POINT, 1, 0, 1}}, one_axis_scalar_queries());
}

/*! @verifies PPL-SPEC-001256 */
bool
rational_point_differences_contribute_integer_periods() {
  return check_scalar_image_orders_and_histories(
    {{Scalar_Image_Row::PARAMETER, 4, 0, 3},
     {Scalar_Image_Row::POINT, 1, 0, 2},
     {Scalar_Image_Row::POINT, 5, 0, 6}}, one_axis_scalar_queries());
}

/*! @verifies PPL-SPEC-001256 */
bool
coprime_prefix_parameters_meet_all_integer_residue_classes() {
  return check_scalar_image_orders_and_histories(
    {{Scalar_Image_Row::PARAMETER, 2, 0, 1},
     {Scalar_Image_Row::PARAMETER, 3, 0, 1},
     {Scalar_Image_Row::POINT, 1, 0, 1}}, one_axis_scalar_queries());
}

/*! @verifies PPL-SPEC-001256 */
bool
coarse_congruences_include_all_translates_of_the_supporting_point() {
  return check_scalar_image_orders_and_histories(
    {{Scalar_Image_Row::PARAMETER, 6, 0, 1},
     {Scalar_Image_Row::POINT, 3, 0, 1}}, one_axis_scalar_queries());
}

/*! @verifies PPL-SPEC-001256 */
bool
proper_coset_relations_preserve_shifted_disjointness() {
  return check_scalar_image_orders_and_histories(
    {{Scalar_Image_Row::PARAMETER, 6, 0, 1},
     {Scalar_Image_Row::POINT, 1, 0, 1}}, one_axis_scalar_queries());
}

/*! @verifies PPL-SPEC-001256 */
bool
transverse_real_lines_force_strict_modular_and_equality_intersection() {
  return check_scalar_image_orders_and_histories(
    {{Scalar_Image_Row::LINE, 1, 0, 1},
     {Scalar_Image_Row::PARAMETER, 0, 2, 1},
     {Scalar_Image_Row::POINT, 1, 1, 2}},
    {{1, 0, 0, 0}, {1, 0, 0, 3}, {-1, 2, -1, 5},
     {0, 1, 0, 1}, {0, 2, -1, 4}, {0, 2, -1, 0}});
}

/*! @verifies PPL-SPEC-001256 */
bool
orthogonal_real_lines_preserve_discrete_rational_residue_questions() {
  return check_scalar_image_orders_and_histories(
    {{Scalar_Image_Row::LINE, 0, 1, 1},
     {Scalar_Image_Row::PARAMETER, 2, 0, 3},
     {Scalar_Image_Row::POINT, 1, 0, 2}}, one_axis_scalar_queries());
}

/*!
  @verifies PPL-SPEC-001256
*/
bool
coupled_rational_generators_classify_normal_and_transverse_queries() {
  return check_scalar_image_orders_and_histories(
    {{Scalar_Image_Row::PARAMETER, 2, 1, 3},
     {Scalar_Image_Row::POINT, 1, -1, 2},
     {Scalar_Image_Row::POINT, 5, 1, 6},
     {Scalar_Image_Row::LINE, 1, -2, 1}},
    {{2, 1, 0, 0}, {2, 1, 0, 1}, {2, 1, -1, 2},
     {-2, -1, 1, 3}, {1, 0, 0, 0}, {1, 0, -1, 5}});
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
  DO_TEST(prefix_parameters_preserve_strict_congruence_intersection);
  DO_TEST(rational_supporting_points_scale_the_congruence_modulus);
  DO_TEST(rational_parameter_cosets_use_common_numerator_units);
  DO_TEST(prefix_parameters_can_reach_a_nonzero_supporting_point_equality);
  DO_TEST(odd_equality_cosets_remain_disjoint_in_every_generator_order);
  DO_TEST(rational_point_differences_contribute_integer_periods);
  DO_TEST(coprime_prefix_parameters_meet_all_integer_residue_classes);
  DO_TEST(coarse_congruences_include_all_translates_of_the_supporting_point);
  DO_TEST(proper_coset_relations_preserve_shifted_disjointness);
  DO_TEST(transverse_real_lines_force_strict_modular_and_equality_intersection);
  DO_TEST(orthogonal_real_lines_preserve_discrete_rational_residue_questions);
  DO_TEST(coupled_rational_generators_classify_normal_and_transverse_queries);
END_MAIN

/* Test BD_Shape::congruences().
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
#include <vector>

namespace {

/*! @verifies PPL-SPEC-001064 */
bool
contradictory_constant_congruence_roundtrips_emptiness() {
  Variable A(0);

  TBD_Shape bds1(2);
  bds1.add_congruence((0*A %= 1) / 0);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpq_class> known_result(bds1);

  Constraint_System cs = bds1.minimized_constraints();

  print_constraints(cs, "*** cs ***");

  Congruence_System cgs = bds1.congruences();
  TBD_Shape bds2(cgs);

  print_constraints(bds2, "*** bds2 ***");

  bool ok = check_result(bds2, known_result);

  print_congruences(cgs, "*** cgs ***");

  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
empty_shape_congruences_preserve_dimension() {
  TBD_Shape bds1(3, EMPTY);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpq_class> known_result(bds1);

  Congruence_System cgs = bds1.congruences();
  TBD_Shape bds2(cgs);

  bool ok = check_result(bds2, known_result);

  print_congruences(cgs, "*** cgs ***");

  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
fixed_coordinate_roundtrips_through_added_congruences() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds1(3);
  bds1.add_congruence((x %= 1) / 0);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpq_class> known_result(bds1);

  Congruence_System cgs = bds1.congruences();
  TBD_Shape bds2(3);
  bds2.add_congruences(cgs);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds2, "*** bds2 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
empty_zero_dimensional_congruences_report_dimension() {
  TBD_Shape bds1(0, EMPTY);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpq_class> known_result(bds1);

  Congruence_System cgs = bds1.congruences();
  print_constraints(bds1, "*** bds1 ***");
  TBD_Shape bds2(cgs.space_dimension(), EMPTY);


  print_constraints(bds2, "*** bds2 ***");

  bool ok = check_result(bds2, known_result);

  print_congruences(cgs, "*** cgs ***");

  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
zero_dimensional_universe_congruences_roundtrip() {
  TBD_Shape bds1(0);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpq_class> known_result(bds1);

  Congruence_System cgs = bds1.congruences();
  TBD_Shape bds2(cgs);

  bool ok = check_result(bds2, known_result);

  print_congruences(cgs, "*** cgs ***");

  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
inconsistent_equalities_roundtrip_as_empty_congruences() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);
  bds.add_congruence((x %= 1) / 0);
  bds.add_congruence((x %= 2) / 0);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds.space_dimension(), EMPTY);

  Congruence_System cgs = bds.congruences();
  TBD_Shape bds1(3);
  bds1.add_congruences(bds.congruences());

  bool ok = check_result(bds, bds1) && check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
adding_empty_zero_dimensional_congruences_preserves_emptiness() {
  TBD_Shape bds1(0, EMPTY);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpq_class> known_result(bds1);

  Congruence_System cgs = bds1.congruences();
  TBD_Shape bds2(cgs.space_dimension(), EMPTY);
  bds2.add_congruences(cgs);
  bool b = !bds2.is_empty();

  bool ok = !b && check_result(bds2, known_result);

  print_congruences(cgs, "*** cgs ***");

  return ok;
}

/*! @verifies PPL-SPEC-001064 */
bool
proper_congruences_do_not_alter_equality_hull() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds1(3);
  bds1.refine_with_congruence((x %= 1) / 0);
  bds1.refine_with_congruence((y %= 3) / 2);
  bds1.refine_with_congruence((y - z %= 0) / 3);

  print_constraints(bds1, "*** bds1 ***");

  BD_Shape<mpq_class> known_result(bds1);

  Congruence_System cgs = bds1.congruences();
  TBD_Shape bds2(3);
  bds2.add_congruences(cgs);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds2, "*** bds2 ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-001064
*/
Poly_Con_Relation
empty_graph_query_relation() {
  return Poly_Con_Relation::is_disjoint()
    && Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
}

/*! @verifies PPL-SPEC-001064 */
bool
exact_mip_congruence_queries_respect_empty_sets() {
  using Implementation::Shape_Congruence_Queries::mip_relation;
  for (dimension_type dimension : {dimension_type(0), dimension_type(1),
                                    dimension_type(3)}) {
    const BD_Shape<mpq_class> empty(dimension, EMPTY);
    Linear_Expression expression(1);
    expression.set_space_dimension(dimension);
    if (dimension != 0)
      expression += 2*Variable(dimension - 1);
    // Both an odd and an even congruence are vacuously true on the empty set;
    // there are no points in their intersection or their complement.
    if (mip_relation(empty, expression, Coefficient(2))
          != empty_graph_query_relation()
        || mip_relation(empty, expression + 1, Coefficient(2))
          != empty_graph_query_relation()
        || !empty.is_empty() || !empty.OK())
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001064 */
bool
exact_mip_congruence_queries_match_literal_intervals() {
  using Implementation::Shape_Congruence_Queries::mip_relation;
  const Variable x(0);
  struct Cell {
    int lower_twice;
    int upper_twice;
    Poly_Con_Relation relation;
  };
  const Cell cells[] = {
    {1, 3, Poly_Con_Relation::is_disjoint()},
    {4, 4, Poly_Con_Relation::is_included()
             && Poly_Con_Relation::saturates()},
    {2, 6, Poly_Con_Relation::strictly_intersects()},
    {-3, -1, Poly_Con_Relation::is_disjoint()},
    {-4, -4, Poly_Con_Relation::is_included()
               && Poly_Con_Relation::saturates()}
  };
  for (const Cell& cell : cells) {
    BD_Shape<mpq_class> interval(1);
    interval.add_constraint(2*x >= cell.lower_twice);
    interval.add_constraint(2*x <= cell.upper_twice);
    const BD_Shape<mpq_class> original(interval);
    if (mip_relation(interval, Linear_Expression(x), Coefficient(2))
          != cell.relation
        || interval != original || !interval.OK())
      return false;
  }
  for (bool lower_bound : {false, true}) {
    BD_Shape<mpq_class> half_line(1);
    half_line.add_constraint(lower_bound ? x >= 1 : x <= -1);
    if (mip_relation(half_line, Linear_Expression(x), Coefficient(2))
          != Poly_Con_Relation::strictly_intersects()
        || !half_line.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001064
*/
using Exact_Graph_Number
  = Checked_Number<mpq_class, WRD_Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-001064
*/
using Exact_Query_Graph = std::vector<std::vector<Exact_Graph_Number>>;

/*!
  @verifies PPL-SPEC-001064
*/
Exact_Query_Graph
unbounded_query_graph(dimension_type size) {
  return Exact_Query_Graph(size, std::vector<Exact_Graph_Number>(
    size, Exact_Graph_Number(PLUS_INFINITY, ROUND_NOT_NEEDED)));
}

/*!
  @verifies PPL-SPEC-001064
*/
void
set_query_edge(Exact_Query_Graph& graph, dimension_type from,
               dimension_type to, const mpq_class& bound) {
  mpq_class canonical(bound);
  canonical.canonicalize();
  graph[from][to] = Exact_Graph_Number(canonical, ROUND_NOT_NEEDED);
}

/*!
  @verifies PPL-SPEC-001064
*/
Poly_Con_Relation
query_exact_difference_graph(const Exact_Query_Graph& graph) {
  const auto bound = [&](dimension_type from, dimension_type to)
    -> const Exact_Graph_Number& { return graph[from][to]; };
  return Implementation::Shape_Congruence_Queries::graph_relation<false>(
    graph.size(), bound, 1, 0, 1, Coefficient(1), Coefficient(0), Coefficient(2));
}

/*! @verifies PPL-SPEC-001064 */
bool
exact_graph_congruence_queries_detect_all_negative_components() {
  for (bool disconnected : {false, true}) {
    Exact_Query_Graph graph = unbounded_query_graph(4);
    set_query_edge(graph, 0, 1, mpq_class(3));
    set_query_edge(graph, 1, 0, mpq_class(-1));
    const dimension_type from = disconnected ? 2 : 0;
    const dimension_type to = disconnected ? 3 : 1;
    set_query_edge(graph, from, to, mpq_class(1, 2));
    set_query_edge(graph, to, from, mpq_class(-3, 4));
    // The two inequalities sum to 0 <= -1/4. This contradiction makes
    // every query vacuous even when it is outside the queried component.
    const Exact_Query_Graph original(graph);
    if (query_exact_difference_graph(graph) != empty_graph_query_relation()
        || graph != original)
      return false;
    // Replacing -3/4 by -1/2 makes this component a consistent equality.
    set_query_edge(graph, to, from, mpq_class(-1, 2));
    const Poly_Con_Relation expected = disconnected
      ? Poly_Con_Relation::strictly_intersects()
      : Poly_Con_Relation::is_disjoint();
    if (query_exact_difference_graph(graph) != expected)
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001064 */
bool
exact_graph_congruence_queries_match_rational_endpoint_cells() {
  for (int lower : {-4, -3, -2, -1, 0, 1, 2, 3, 4}) {
    for (int upper = lower; upper <= 4; ++upper) {
      Exact_Query_Graph graph = unbounded_query_graph(2);
      set_query_edge(graph, 0, 1, mpq_class(upper, 2));
      set_query_edge(graph, 1, 0, mpq_class(-lower, 2));
      bool has_even_integer = false;
      for (int k = -2; k <= 2; ++k)
        has_even_integer = has_even_integer || (lower <= 4*k && 4*k <= upper);
      const Poly_Con_Relation expected = !has_even_integer
        ? Poly_Con_Relation::is_disjoint()
        : lower == upper
        ? Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates()
        : Poly_Con_Relation::strictly_intersects();
      const Exact_Query_Graph original(graph);
      if (query_exact_difference_graph(graph) != expected || graph != original)
        return false;
    }
  }
  // Omitting either directed edge leaves a half-line containing both even
  // and noncongruent real points.
  for (bool reverse : {false, true}) {
    Exact_Query_Graph graph = unbounded_query_graph(2);
    set_query_edge(graph, reverse ? 1 : 0, reverse ? 0 : 1, mpq_class(1));
    if (query_exact_difference_graph(graph)
          != Poly_Con_Relation::strictly_intersects())
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(contradictory_constant_congruence_roundtrips_emptiness);
  DO_TEST(empty_shape_congruences_preserve_dimension);
  DO_TEST(fixed_coordinate_roundtrips_through_added_congruences);
  DO_TEST(empty_zero_dimensional_congruences_report_dimension);
  DO_TEST(zero_dimensional_universe_congruences_roundtrip);
  DO_TEST(inconsistent_equalities_roundtrip_as_empty_congruences);
  DO_TEST(adding_empty_zero_dimensional_congruences_preserves_emptiness);
  DO_TEST(proper_congruences_do_not_alter_equality_hull);
  DO_TEST(exact_mip_congruence_queries_respect_empty_sets);
  DO_TEST(exact_mip_congruence_queries_match_literal_intervals);
  DO_TEST(exact_graph_congruence_queries_detect_all_negative_components);
  DO_TEST(exact_graph_congruence_queries_match_rational_endpoint_cells);
END_MAIN


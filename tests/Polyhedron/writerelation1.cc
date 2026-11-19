/* Geometric relation queries, enumeration output and semantic hashes.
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

/*!
  \brief Check valid enum presentations.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000543
  @verifies PPL-SPEC-000548
*/
bool valid_enum_presentations() {
  using namespace IO_Operators;
  const Variable A(0);
  const std::array<Constraint, 3> constraints = {{A == 0, A >= 0, A > 0}};
  const std::array<const char*, 3> constraint_names = {{
    "EQUALITY", "NONSTRICT_INEQUALITY", "STRICT_INEQUALITY"
  }};
  for (unsigned i = 0; i != constraints.size(); ++i) {
    std::ostringstream stream;
    stream << constraints[i].type();
    if (!constraints[i].OK() || stream.str() != constraint_names[i])
      return false;
  }
  const std::array<Generator, 4> generators = {{
    line(A), ray(A), point(A), closure_point(A)
  }};
  const std::array<const char*, 4> generator_names = {{
    "LINE", "RAY", "POINT", "CLOSURE_POINT"
  }};
  for (unsigned i = 0; i != generators.size(); ++i) {
    std::ostringstream stream;
    stream << generators[i].type();
    if (!generators[i].OK() || stream.str() != generator_names[i])
      return false;
  }
  return true;
}

/*!
  \brief Check relation flags follow closed interval geometry.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000543
  @verifies PPL-SPEC-000548
*/
bool relation_flags_follow_closed_interval_geometry() {
  const Variable A(0);
  C_Polyhedron interval(1);
  interval.add_constraint(A >= -2);
  interval.add_constraint(A <= 3);
  const std::array<Constraint, 5> constraints = {{
    A >= -2, A >= 4, A >= 0, A == 0, A <= 3
  }};
  const std::array<Poly_Con_Relation, 5> expected = {{
    Poly_Con_Relation::is_included(), Poly_Con_Relation::is_disjoint(),
    Poly_Con_Relation::strictly_intersects(),
    Poly_Con_Relation::strictly_intersects(), Poly_Con_Relation::is_included()
  }};
  for (unsigned i = 0; i != constraints.size(); ++i) {
    const Poly_Con_Relation actual = interval.relation_with(constraints[i]);
    if (actual != expected[i] || !actual.OK()
        || actual.get_flags() != expected[i].get_flags())
      return false;
  }
  C_Polyhedron singleton(1);
  singleton.add_constraint(A == 0);
  const Poly_Con_Relation saturated = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
  const Poly_Con_Relation empty_relation = saturated
    && Poly_Con_Relation::is_disjoint();
  const C_Polyhedron empty(1, EMPTY);
  const C_Polyhedron zero_dimensional;
  return singleton.relation_with(A == 0) == saturated
    && empty.relation_with(A >= 0) == empty_relation
    && zero_dimensional.relation_with(Linear_Expression(0) == 0) == saturated
    && empty_relation.OK() && saturated.OK() && interval.OK();
}

/*!
  \brief Check relation flags follow open endpoint geometry.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000543
  @verifies PPL-SPEC-000548
*/
bool relation_flags_follow_open_endpoint_geometry() {
  const Variable A(0);
  NNC_Polyhedron open_interval(1);
  open_interval.add_constraint(A > 0);
  open_interval.add_constraint(A < 2);
  const Poly_Con_Relation included = Poly_Con_Relation::is_included();
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  const Poly_Gen_Relation subsumes = Poly_Gen_Relation::subsumes();
  const Poly_Gen_Relation nothing = Poly_Gen_Relation::nothing();
  // 0 and 2 belong to the closure, while the only included listed point is 1.
  return open_interval.relation_with(A > 0) == included
    && open_interval.relation_with(A == 0) == disjoint
    && open_interval.relation_with(point(0*A)) == nothing
    && open_interval.relation_with(point(A)) == subsumes
    && open_interval.relation_with(point(2*A)) == nothing
    && open_interval.relation_with(closure_point(0*A)) == subsumes
    && open_interval.relation_with(closure_point(2*A)) == subsumes
    && open_interval.relation_with(point(A)).get_flags() == subsumes.get_flags()
    && open_interval.relation_with(point(0*A)).get_flags() == nothing.get_flags()
    && open_interval.OK();
}

/*!
  \brief Check generator relations follow recession geometry.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000543
  @verifies PPL-SPEC-000548
*/
bool generator_relations_follow_recession_geometry() {
  const Variable A(0);
  C_Polyhedron halfline(1);
  halfline.add_constraint(A >= -2);
  const C_Polyhedron universe(1);
  const C_Polyhedron empty(1, EMPTY);
  const Poly_Gen_Relation subsumes = Poly_Gen_Relation::subsumes();
  const Poly_Gen_Relation nothing = Poly_Gen_Relation::nothing();
  // Recession directions of [-2,+infinity) are nonnegative; R admits both.
  return halfline.relation_with(ray(A)) == subsumes
    && halfline.relation_with(ray(-A)) == nothing
    && halfline.relation_with(line(A)) == nothing
    && universe.relation_with(line(A)) == subsumes
    && halfline.relation_with(point(-2*A)) == subsumes
    && halfline.relation_with(point(-3*A)) == nothing
    && empty.relation_with(point(A)) == nothing
    && halfline.relation_with(ray(A)).OK()
    && halfline.relation_with(ray(-A)).OK() && halfline.OK();
}

/*!
  \brief Check equal polyhedra have semantic hashes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000543
  @verifies PPL-SPEC-000548
*/
bool equal_polyhedra_have_semantic_hashes() {
  const Variable A(0), B(1);
  for (Representation constraint_rep : {DENSE, SPARSE}) {
    for (Representation generator_rep : {DENSE, SPARSE}) {
      Constraint_System constraints(constraint_rep);
      constraints.insert(A >= 0);
      constraints.insert(B >= 0);
      constraints.insert(3*A + 2*B <= 6);
      Generator_System generators(generator_rep);
      generators.insert(point(0*B));
      generators.insert(point(2*A));
      generators.insert(point(3*B));
      C_Polyhedron by_constraints(constraints), by_generators(generators);
      // The independent intercept triangle has vertices (0,0), (2,0), (0,3).
      const auto hash = by_constraints.hash_code();
      if (by_generators.hash_code() != hash || by_constraints != by_generators)
        return false;
      C_Polyhedron copy(by_generators);
      if (copy.hash_code() != hash || copy != by_constraints)
        return false;
      copy.add_constraint(A <= 1);
      // Mutation must preserve the donor; unequal objects may have equal hashes.
      if (copy == by_constraints || by_constraints.hash_code() != hash
          || by_constraints.relation_with(point(2*A))
               != Poly_Gen_Relation::subsumes()
          || !copy.OK() || !by_constraints.OK() || !by_generators.OK())
        return false;
    }
  }
  const C_Polyhedron zero_universe, same_zero_universe(0, UNIVERSE);
  return zero_universe == same_zero_universe
    && zero_universe.hash_code() == same_zero_universe.hash_code();
}

/*!
  \brief Check equal grids have semantic hashes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000543
  @verifies PPL-SPEC-000548
*/
bool equal_grids_have_semantic_hashes() {
  const Variable A(0), B(1);
  for (Representation congruence_rep : {DENSE, SPARSE}) {
    for (Representation generator_rep : {DENSE, SPARSE}) {
      Congruence_System congruences(congruence_rep);
      congruences.insert((A %= 0) / 2);
      congruences.insert((B - A %= 1) / 0);
      Grid_Generator_System generators(generator_rep);
      generators.insert(grid_point(B));
      generators.insert(parameter(2*A + 2*B));
      Grid by_congruences(congruences), by_generators(generators);
      // Both descriptions give exactly (A,B)=(2k,1+2k), k integral.
      const auto hash = by_congruences.hash_code();
      if (by_generators.hash_code() != hash || by_congruences != by_generators)
        return false;
      Grid copy(by_generators);
      if (copy.hash_code() != hash || copy != by_congruences)
        return false;
      copy.add_congruence((A %= 0) / 4);
      // k=1 distinguishes the copied sublattice; no unequal-hash promise exists.
      if (copy == by_congruences || by_congruences.hash_code() != hash
          || by_congruences.relation_with(grid_point(2*A + 3*B))
               != Poly_Gen_Relation::subsumes()
          || !copy.OK() || !by_congruences.OK() || !by_generators.OK())
        return false;
    }
  }
  const Grid empty(0, EMPTY), same_empty(0, EMPTY);
  return empty == same_empty && empty.hash_code() == same_empty.hash_code();
}

} // namespace

BEGIN_MAIN
  DO_TEST(valid_enum_presentations);
  DO_TEST(relation_flags_follow_closed_interval_geometry);
  DO_TEST(relation_flags_follow_open_endpoint_geometry);
  DO_TEST(generator_relations_follow_recession_geometry);
  DO_TEST(equal_polyhedra_have_semantic_hashes);
  DO_TEST(equal_grids_have_semantic_hashes);
END_MAIN

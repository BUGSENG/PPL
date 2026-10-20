/* Test Polyhedron::BHRZ03_widening_assign().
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
#include "BHRZ03_Certificate_defs.hh"
#include <array>
#include <set>
#include <vector>

namespace {

bool
widening_strict_sloping_bounds_keeps_closed_lower_bound() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(B >= 0);
  ph1.add_constraint(A + B > 0);
  ph1.add_constraint(A - B < 1);

  NNC_Polyhedron ph2(2);
  ph2.add_constraint(B >= 0);
  ph2.add_constraint(A > 0);
  ph2.add_constraint(A < 1);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.BHRZ03_widening_assign(ph2);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after BHRZ03_widening_assign ***");

  return ok;
}

bool
widening_nnc_three_dimensional_rays_keeps_open_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Generator_System gs1;
  gs1.insert(point(A));
  gs1.insert(closure_point());
  gs1.insert(ray(A));
  gs1.insert(ray(B));
  gs1.insert(ray(A + B + 2*C));
  NNC_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point(A));
  gs2.insert(closure_point());
  gs2.insert(ray(A));
  gs2.insert(ray(B));
  gs2.insert(ray(A + B + C));
  NNC_Polyhedron ph2(gs2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.BHRZ03_widening_assign(ph2);

  NNC_Polyhedron known_result(3);
  known_result.add_constraint(A > 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after BHRZ03_widening_assign ***");

  return ok;
}

Generator_System
aux1_widening_rotating_planar_chain_stabilizes_at_universe(const Coefficient& half_side) {
  // Square.
  Variable A(0);
  Variable B(1);
  Generator_System gs;
  gs.insert(point(half_side*A + half_side*B));
  gs.insert(point(half_side*A - half_side*B));
  gs.insert(point(-half_side*A - half_side*B));
  gs.insert(point(-half_side*A + half_side*B));
  return gs;
}

Generator_System
aux2_widening_rotating_planar_chain_stabilizes_at_universe(const Coefficient& half_diagonal) {
  // Rhombus.
  Variable A(0);
  Variable B(1);
  Generator_System gs;
  gs.insert(point(half_diagonal*A));
  gs.insert(point(half_diagonal*B));
  gs.insert(point(-half_diagonal*A));
  gs.insert(point(-half_diagonal*B));
  return gs;
}

C_Polyhedron
aux3_widening_rotating_planar_chain_stabilizes_at_universe(unsigned n) {

  Coefficient half_diagonal = 2;
  for (unsigned i = n / 8; i-- > 0; ) {
    half_diagonal *= 2;
  }
  Coefficient half_side = half_diagonal;

  Generator_System gs;
  if (n % 8 < 4) {
    half_side /= 2;
    gs = aux1_widening_rotating_planar_chain_stabilizes_at_universe(half_side);
    Generator_System gs2 = aux2_widening_rotating_planar_chain_stabilizes_at_universe(half_diagonal);
    Generator_System::const_iterator gi = gs2.begin();
    for (int i = n % 8; i-- > 0; )
      gs.insert(*gi++);
  }
  else {
    gs = aux2_widening_rotating_planar_chain_stabilizes_at_universe(half_diagonal);
    Generator_System gs2 = aux1_widening_rotating_planar_chain_stabilizes_at_universe(half_side);
    Generator_System::const_iterator gi = gs2.begin();
    for (int i = n % 8 - 4; i-- > 0; )
      gs.insert(*gi++);
  }
  C_Polyhedron ph = C_Polyhedron(gs);

  return ph;
}

bool
widening_rotating_planar_chain_stabilizes_at_universe() {
  // Chain condition for widenings:
  // for each increasing chain of descriptions p_0, p_1, ..., p_i, ...,
  // the sequence q_0, q_1, ..., q_i, ... defined by q_0 = p_0 and
  // for each i >= 1, q_i = q_{i-1} \nabla p_i is ultimately stationary.

  // Initialization: set q_0.
  C_Polyhedron q_i_minus_1 = aux3_widening_rotating_planar_chain_stabilizes_at_universe(0);

  for (unsigned i = 1; i <= 100; ++i) {
    print_generators(q_i_minus_1.generators(),
                     "*** Result of the previous iteration ***");

    C_Polyhedron p_i = aux3_widening_rotating_planar_chain_stabilizes_at_universe(i);
    print_generators(p_i.generators(), "*** New stuff ***");

    C_Polyhedron q_i = q_i_minus_1;
    q_i.upper_bound_assign(p_i);
    print_generators(q_i.generators(),
                     "*** Poly-hull of previous with new ***");

    q_i.BHRZ03_widening_assign(q_i_minus_1);
    print_generators(q_i.generators(),
                     "*** Result of widening poly-hull with new ***");

    if (q_i == q_i_minus_1) {
      C_Polyhedron known_result(2);

      bool ok = (q_i == known_result);

      print_constraints(q_i, "*** The constraints of the fix point ***");
      print_generators(q_i, "*** The generators of the fix point ***");

      return ok;
    }
    q_i_minus_1 = q_i;
  }
  return false;
}

Generator_System
aux1_widening_alternate_rotating_chain_stabilizes_at_universe() {
  Variable A(0);
  Variable B(1);
  Generator_System new_gs;
  new_gs.insert(point(A));
  new_gs.insert(point(-B));
  new_gs.insert(point(-A));
  new_gs.insert(point(B));
  return new_gs;
}

Generator
aux2_widening_alternate_rotating_chain_stabilizes_at_universe(const Generator& p1, const Generator& p2, unsigned magic_number) {
  // Splitting segment.
  Linear_Expression expr1(p1.expression());
  Linear_Expression expr2(p2.expression());
  const Coefficient& d1 = p1.divisor();
  const Coefficient& d2 = p2.divisor();
  expr1 *= d2;
  expr2 *= d1;
  expr1 += expr2;
  // The divisor for the average is 2 * d1 * d2.
  // by carefully taking a smaller divisor, we obtain a point
  // that won't be redundant in the polyhedron.
  // NOTE: I am not *sure* this dirty kludge of using such
  // a magic number will always succeed.
  return point((magic_number+1)*expr1, magic_number*2*d1*d2);
}

Generator_System
aux3_widening_alternate_rotating_chain_stabilizes_at_universe(const Generator_System& gs, unsigned magic_number) {
  // Double generators.
  Generator_System new_gs;
  Generator_System::const_iterator i = gs.begin();
  Generator_System::const_iterator gs_end = gs.end();
  while (true) {
    const Generator& g = *i;
    new_gs.insert(g);
    ++i;
    if (i != gs_end)
      new_gs.insert(aux2_widening_alternate_rotating_chain_stabilizes_at_universe(g, *i, magic_number));
    else {
      // Split the last segment.
      Generator_System::const_iterator gs_begin = gs.begin();
      new_gs.insert(aux2_widening_alternate_rotating_chain_stabilizes_at_universe(g, *gs_begin, magic_number));
      break;
    }
  }
  return new_gs;
}

C_Polyhedron
aux4_widening_alternate_rotating_chain_stabilizes_at_universe(unsigned n) {

  unsigned needed_vertices = n + 4;

  unsigned magic_number = 1;
  unsigned magic_factor = 4;
  Generator_System gs = aux1_widening_alternate_rotating_chain_stabilizes_at_universe();
  unsigned gs_vertices = 4;

  while (gs_vertices * 2 <= needed_vertices) {
    magic_number *= magic_factor;
    gs = aux3_widening_alternate_rotating_chain_stabilizes_at_universe(gs, magic_number);
    gs_vertices *= 2;
  }

  if (gs_vertices < needed_vertices) {
    magic_number *= magic_factor;
    Generator_System gs2 = aux3_widening_alternate_rotating_chain_stabilizes_at_universe(gs, magic_number);
    Generator_System::const_iterator gs2_i = gs2.begin();
    for ( ; gs_vertices < needed_vertices; ++gs_vertices) {
      // Skip the even indexed vertices of gs2.
      ++gs2_i;
      // Add the odd indexed vertices of gs2.
      gs.insert(*gs2_i++);
    }
  }

  C_Polyhedron ph = C_Polyhedron(gs);
  return ph;
}

bool
widening_alternate_rotating_chain_stabilizes_at_universe() {
  // Chain condition for widenings:
  // for each increasing chain of descriptions p_0, p_1, ..., p_i, ...,
  // the sequence q_0, q_1, ..., q_i, ... defined by q_0 = p_0 and
  // for each i >= 1, q_i = q_{i-1} \nabla p_i is ultimately stationary.

  // Initialization: set q_0.
  C_Polyhedron q_i_minus_1 = aux4_widening_alternate_rotating_chain_stabilizes_at_universe(0);

  for (unsigned i = 1; i <= 100; ++i) {
    print_generators(q_i_minus_1.generators(),
                     "*** Result of the previous iteration ***");

    C_Polyhedron p_i = aux4_widening_alternate_rotating_chain_stabilizes_at_universe(i);
    print_generators(p_i.generators(), "*** New stuff ***");

    C_Polyhedron q_i = q_i_minus_1;
    q_i.upper_bound_assign(p_i);
    print_generators(q_i.generators(),
                     "*** Poly-hull of previous with new ***");

    q_i.BHRZ03_widening_assign(q_i_minus_1);
    print_generators(q_i.generators(),
                     "*** Result of widening poly-hull with new ***");

    if (q_i == q_i_minus_1) {
      C_Polyhedron known_result(2);

      bool ok = (q_i == known_result);

      print_constraints(q_i, "*** The constraints of the fix point ***");
      print_generators(q_i, "*** The generators of the fix point ***");

      return ok;
    }
    q_i_minus_1 = q_i;
  }
  return false;
}

Generator_System
aux1_widening_spatial_chain_retains_coordinate_order() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Generator_System new_gs;
  new_gs.insert(ray(A + C));
  new_gs.insert(ray(-B + C));
  new_gs.insert(ray(-A + C));
  new_gs.insert(ray(B + C));
  return new_gs;
}

Generator
aux2_widening_spatial_chain_retains_coordinate_order(const Generator& r1, const Generator& r2, unsigned magic_number) {
  // Splitting facet.
  //  Variable A(0);
  //  Variable B(1);
  Variable C(2);
  Linear_Expression expr1(r1.expression());
  Linear_Expression expr2(r2.expression());
  expr1 += expr2;
  // NOTE: I am not *sure* this dirty kludge of using such
  // a magic number will always succeed.
  expr1 *= (magic_number + 1);
  expr1 -= C;
  return ray(expr1);
}

Generator_System
aux3_widening_spatial_chain_retains_coordinate_order(const Generator_System& gs, unsigned magic_number) {
  // Double generators.
  Generator_System new_gs;
  Generator_System::const_iterator i = gs.begin();
  Generator_System::const_iterator gs_end = gs.end();
  while (true) {
    const Generator& g = *i;
    new_gs.insert(g);
    ++i;
    if (i != gs_end)
      new_gs.insert(aux2_widening_spatial_chain_retains_coordinate_order(g, *i, magic_number));
    else {
      // Split the last facet.
      Generator_System::const_iterator gs_begin = gs.begin();
      new_gs.insert(aux2_widening_spatial_chain_retains_coordinate_order(g, *gs_begin, magic_number));
      break;
    }
  }
  return new_gs;
}

C_Polyhedron
aux4_widening_spatial_chain_retains_coordinate_order(unsigned n) {
  unsigned needed_facets = n + 4;
  unsigned magic_number = 1;
  unsigned magic_factor = 4;
  Generator_System gs = aux1_widening_spatial_chain_retains_coordinate_order();
  unsigned gs_facets = 4;

  while (gs_facets * 2 <= needed_facets) {
    magic_number *= magic_factor;
    gs = aux3_widening_spatial_chain_retains_coordinate_order(gs, magic_number);
    gs_facets *= 2;
  }

  if (gs_facets < needed_facets) {
    magic_number *= magic_factor;
    Generator_System gs2 = aux3_widening_spatial_chain_retains_coordinate_order(gs, magic_number);
    Generator_System::const_iterator gs2_i = gs2.begin();
    for ( ; gs_facets < needed_facets; ++gs_facets) {
      // Skip the even indexed facets of gs2.
      ++gs2_i;
      // Add the odd indexed facets of gs2.
      gs.insert(*gs2_i++);
    }
  }
  gs.insert(point());
  C_Polyhedron ph = C_Polyhedron(gs);
  return ph;
}

bool
widening_spatial_chain_retains_coordinate_order() {
  // Chain condition for widenings:
  // for each increasing chain of descriptions p_0, p_1, ..., p_i, ...,
  // the sequence q_0, q_1, ..., q_i, ... defined by q_0 = p_0 and
  // for each i >= 1, q_i = q_{i-1} \nabla p_i is ultimately stationary.
  //  Variable A(0);
  Variable B(1);
  Variable C(2);

  // Initialization: set q_0.
  C_Polyhedron q_i_minus_1 = aux4_widening_spatial_chain_retains_coordinate_order(0);

  for (unsigned i = 1; i <= 100; ++i) {
    print_generators(q_i_minus_1, "*** Result of the previous iteration ***");

    C_Polyhedron p_i = aux4_widening_spatial_chain_retains_coordinate_order(i);
    print_generators(p_i, "*** New stuff ***");

    C_Polyhedron q_i = q_i_minus_1;
    q_i.upper_bound_assign(p_i);
    print_generators(q_i, "*** Poly-hull of previous with new ***");

    q_i.BHRZ03_widening_assign(q_i_minus_1);
    print_generators(q_i, "*** Result of widening poly-hull with new ***");

    if (q_i == q_i_minus_1) {
      C_Polyhedron known_result(3, UNIVERSE);
      known_result.add_constraint(-B + C >= 0);

      bool ok = (q_i == known_result);

      print_constraints(q_i, "*** The constraints of the fix point ***");
      print_generators(q_i, "*** The generators of the fix point ***");

      return ok;
    }
    q_i_minus_1 = q_i;
  }
  return false;
}

bool
widening_finite_vertices_with_rotating_ray() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(point(A + 2*B));
  gs1.insert(ray(A));
  gs1.insert(ray(2*A + B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(point(A + 2*B));
  gs2.insert(ray(A));
  gs2.insert(ray(A + B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(2*A- B >= 0);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

bool
widening_opposed_rays_retains_sloping_halfspace() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(point(A + 3*B));
  gs1.insert(ray(A));
  gs1.insert(ray(2*A - B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(point(A + 3*B));
  gs2.insert(ray(A + B));
  gs2.insert(ray(A - B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(3*A - B >= 0);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

bool
widening_rational_evolution_vertex_and_rays() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(point(6*A - B));
  gs1.insert(point(6*B));
  gs1.insert(point(A + 10*B));
  gs1.insert(ray(A + 2*B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(point(6*A - B));
  gs2.insert(point(6*B));
  gs2.insert(point(A + 10*B));
  gs2.insert(ray(A + B));
  gs2.insert(ray(A + 3*B));
  gs2.insert(point(-4*A + 3*B, 13));
  gs2.insert(point(-2*A + B, 8));
  gs2.insert(point(-A + 12*B, 4));

  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_constraints(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  // This is the result of applying H79.
  Generator_System gs_known_result;
  gs_known_result.insert(point(-36*A + 6*B, 25));
  gs_known_result.insert(ray(A + 4*B));
  gs_known_result.insert(ray(6*A - B));

  C_Polyhedron known_result(gs_known_result);

  bool ok = (ph2 == known_result);

  print_generators(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");
  print_constraints(ph2, "*** after ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

bool
widening_closure_vertices_gives_open_horizontal_strip() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(closure_point());
  gs1.insert(closure_point(A + B));
  gs1.insert(point(2*A + B, 2));
  gs1.insert(ray(A));
  NNC_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(closure_point());
  gs2.insert(closure_point(A + B));
  gs2.insert(closure_point(B, 2));
  gs2.insert(point(2*A + B, 2));
  gs2.insert(ray(A));
  NNC_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.BHRZ03_widening_assign(ph1);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(B > 0);
  known_result.add_constraint(B < 1);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** after  ph2.BHRZ03_widening_assign(ph1) ***");

  return ok;
}

bool
widening_lost_boundary_point_adds_downward_ray() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(point(B));
  gs.insert(point(A + 2*B));
  gs.insert(point(A + B));
  NNC_Polyhedron ph(gs);

  gs.clear();
  gs.insert(point());
  gs.insert(point(B));
  gs.insert(point(A + 2*B));
  gs.insert(closure_point(A));
  NNC_Polyhedron ph1(gs);

  print_constraints(ph, "*** ph ***");
  print_constraints(ph1, "*** ph1 ***");

  ph1.BHRZ03_widening_assign(ph);

  gs.clear();
  gs.insert(point());
  gs.insert(point(B));
  gs.insert(point(A + 2*B));
  gs.insert(ray(-B));
  NNC_Polyhedron known_result(gs);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** ph1.BHRZ03_widening_assin(ph) ***");

  return ok;
}


// Literal closed sets supply independently counted certificate components:
// affine dimension, lineality dimension, facets/equalities, point generators,
// rays with respectively zero and one null coordinate. No private fields
// are inspected or changed.
struct Certificate_Literal_Case {
  C_Polyhedron polyhedron;
  std::array<dimension_type, 6> components;
};

std::vector<Certificate_Literal_Case>
certificate_literal_cases() {
  const Variable A(0), B(1);
  std::vector<Certificate_Literal_Case> result;
  C_Polyhedron p(2);
  p.add_constraint(A == 0);
  p.add_constraint(B == 0);
  result.push_back({p, {{0, 0, 2, 1, 0, 0}}});
  p = C_Polyhedron(2);
  p.add_constraint(B == 0);
  p.add_constraint(A >= 0);
  p.add_constraint(A <= 1);
  result.push_back({p, {{1, 0, 3, 2, 0, 0}}});
  p = C_Polyhedron(2);
  p.add_constraint(B == 0);
  result.push_back({p, {{1, 1, 1, 1, 0, 0}}});
  p = C_Polyhedron(2);
  p.add_constraint(A >= 0);
  p.add_constraint(B >= 0);
  result.push_back({p, {{2, 0, 2, 1, 0, 2}}});
  p = C_Polyhedron(2);
  p.add_constraint(A >= 0);
  p.add_constraint(B >= A);
  result.push_back({p, {{2, 0, 2, 1, 1, 1}}});
  p = C_Polyhedron(2);
  p.add_constraint(A >= 0);
  p.add_constraint(B >= 0);
  p.add_constraint(A+B >= 1);
  result.push_back({p, {{2, 0, 3, 2, 0, 2}}});
  p = C_Polyhedron(2);
  p.add_constraint(A >= 0);
  p.add_constraint(B >= 0);
  p.add_constraint(A+B <= 1);
  result.push_back({p, {{2, 0, 3, 3, 0, 0}}});
  p = C_Polyhedron(2);
  p.add_constraint(A >= 0);
  p.add_constraint(A <= 1);
  p.add_constraint(B >= 0);
  p.add_constraint(B <= 1);
  result.push_back({p, {{2, 0, 4, 4, 0, 0}}});
  p = C_Polyhedron(2);
  p.add_constraint(A >= 0);
  p.add_constraint(A <= 1);
  result.push_back({p, {{2, 1, 2, 2, 0, 0}}});
  result.push_back({C_Polyhedron(2), {{2, 2, 0, 1, 0, 0}}});
  return result;
}

bool
certificate_literal_component_order_matrix() {
  const auto cases = certificate_literal_cases();
  for (const auto& left : cases) {
    const BHRZ03_Certificate x(left.polyhedron);
    if (!x.OK())
      return false;
    for (const auto& right : cases) {
      const BHRZ03_Certificate y(right.polyhedron);
      const int expected = left.components < right.components ? -1
        : right.components < left.components ? 1 : 0;
      if (!y.OK() || x.compare(y) != expected)
        return false;
    }
  }
  return true;
}

bool
certificate_comparator_orders_distinct_component_profiles() {
  const auto cases = certificate_literal_cases();
  std::set<BHRZ03_Certificate, BHRZ03_Certificate::Compare> ordered;
  std::set<std::array<dimension_type, 6>,
           std::greater<std::array<dimension_type, 6>>> literal_order;
  for (const auto& entry : cases) {
    ordered.insert(BHRZ03_Certificate(entry.polyhedron));
    literal_order.insert(entry.components);
  }
  if (ordered.size() != cases.size() || literal_order.size() != cases.size())
    return false;
  // Count how many literal profiles precede each profile. The certificate
  // comparator deliberately puts larger components first for multiset use.
  for (const auto& entry : cases) {
    const BHRZ03_Certificate certificate(entry.polyhedron);
    auto position = ordered.begin();
    for (const auto& components : literal_order) {
      if (components == entry.components)
        break;
      if (position == ordered.end())
        return false;
      ++position;
    }
    if (position == ordered.end() || position->compare(certificate) != 0)
      return false;
  }
  return true;
}

bool
certificate_default_and_zero_dimensional_copy() {
  const C_Polyhedron point0(0);
  const BHRZ03_Certificate initial, computed(point0), copied(initial);
  return initial.OK() && copied.OK() && computed.OK()
    && initial.compare(computed) == 0 && copied.compare(initial) == 0
    && initial.compare(point0) == 0 && !initial.is_stabilizing(point0);
}

bool
certificate_copy_retains_components_after_donor_changes() {
  const auto cases = certificate_literal_cases();
  for (const auto& entry : cases) {
    C_Polyhedron donor(entry.polyhedron);
    const BHRZ03_Certificate recorded(donor), copied(recorded);
    donor = C_Polyhedron(2);
    donor.add_constraint(Variable(0) == 37);
    donor.add_constraint(Variable(1) == -19);
    const BHRZ03_Certificate expected(entry.polyhedron);
    if (!recorded.OK() || !copied.OK() || copied.compare(expected) != 0
        || recorded.compare(expected) != 0)
      return false;
  }
  return true;
}

bool
certificate_affine_and_lineality_growth_are_stabilizing() {
  const Variable A(0), B(1);
  C_Polyhedron point2(2);
  point2.add_constraint(A == 0);
  point2.add_constraint(B == 0);
  C_Polyhedron line2(2);
  line2.add_constraint(B == 0);
  const BHRZ03_Certificate point_certificate(point2);
  if (!line2.contains(point2) || point_certificate.compare(line2) != 1
      || !point_certificate.is_stabilizing(line2))
    return false;
  C_Polyhedron triangle(2);
  triangle.add_constraint(A >= 0);
  triangle.add_constraint(B >= 0);
  triangle.add_constraint(A+B <= 1);
  C_Polyhedron strip(2);
  strip.add_constraint(A >= 0);
  strip.add_constraint(A <= 1);
  const BHRZ03_Certificate triangle_certificate(triangle);
  return strip.contains(triangle) && triangle_certificate.compare(strip) == 1
    && triangle_certificate.is_stabilizing(strip);
}

bool
certificate_facet_counts_distinguish_growth_histories() {
  const Variable A(0), B(1);
  C_Polyhedron triangle(2);
  triangle.add_constraint(A >= 0);
  triangle.add_constraint(B >= 0);
  triangle.add_constraint(A+B <= 1);
  const BHRZ03_Certificate certificate(triangle);
  C_Polyhedron quadrant(2);
  quadrant.add_constraint(A >= 0);
  quadrant.add_constraint(B >= 0);
  C_Polyhedron square(quadrant);
  square.add_constraint(A <= 1);
  square.add_constraint(B <= 1);
  return quadrant.contains(triangle) && square.contains(triangle)
    && certificate.compare(quadrant) == 1
    && certificate.is_stabilizing(quadrant)
    && certificate.compare(square) == -1
    && !certificate.is_stabilizing(square);
}

bool
certificate_vertex_count_decrease_is_stabilizing() {
  const Variable A(0), B(1);
  // P has vertices (1,0),(0,1),(1,1); Q has (1,0),(0,1) and the
  // positive coordinate rays. Both have affine dimension2, no lines,
  // and exactly3 facets. Q contains P, so the vertex count decides.
  C_Polyhedron triangle(2);
  triangle.add_constraint(A <= 1);
  triangle.add_constraint(B <= 1);
  triangle.add_constraint(A+B >= 1);
  C_Polyhedron cut_quadrant(2);
  cut_quadrant.add_constraint(A >= 0);
  cut_quadrant.add_constraint(B >= 0);
  cut_quadrant.add_constraint(A+B >= 1);
  const BHRZ03_Certificate certificate(triangle);
  return cut_quadrant.contains(triangle)
    && certificate.compare(cut_quadrant) == 1
    && certificate.is_stabilizing(cut_quadrant);
}

bool
certificate_ray_histograms_distinguish_growth_histories() {
  const Variable A(0), B(1);
  C_Polyhedron inner(2);
  inner.add_constraint(A >= 0);
  inner.add_constraint(B >= A);
  C_Polyhedron quadrant(2);
  quadrant.add_constraint(A >= 0);
  quadrant.add_constraint(B >= 0);
  C_Polyhedron outer(2);
  outer.add_constraint(A >= 0);
  outer.add_constraint(A+B >= 0);
  const BHRZ03_Certificate inner_certificate(inner),
    quadrant_certificate(quadrant);
  return quadrant.contains(inner) && outer.contains(quadrant)
    && inner_certificate.compare(quadrant) == 1
    && inner_certificate.is_stabilizing(quadrant)
    && quadrant_certificate.compare(outer) == -1
    && !quadrant_certificate.is_stabilizing(outer);
}

bool
certificate_equal_profiles_do_not_certify_growth() {
  const Variable A(0), B(1);
  C_Polyhedron quadrant(2);
  quadrant.add_constraint(A >= 0);
  quadrant.add_constraint(B >= 0);
  C_Polyhedron larger(2);
  larger.add_constraint(A >= -1);
  larger.add_constraint(B >= -1);
  const BHRZ03_Certificate certificate(quadrant), other(larger);
  return larger.strictly_contains(quadrant)
    && certificate.compare(other) == 0 && certificate.compare(larger) == 0
    && !certificate.is_stabilizing(larger);
}

} // namespace

BEGIN_MAIN
  DO_TEST(widening_strict_sloping_bounds_keeps_closed_lower_bound);
  DO_TEST(widening_nnc_three_dimensional_rays_keeps_open_coordinate);
  DO_TEST(widening_rotating_planar_chain_stabilizes_at_universe);
  DO_TEST_F8(widening_alternate_rotating_chain_stabilizes_at_universe);
  DO_TEST_F8(widening_spatial_chain_retains_coordinate_order);
  DO_TEST(widening_finite_vertices_with_rotating_ray);
  DO_TEST(widening_opposed_rays_retains_sloping_halfspace);
  DO_TEST_F8(widening_rational_evolution_vertex_and_rays);
  DO_TEST(widening_closure_vertices_gives_open_horizontal_strip);
  DO_TEST(widening_lost_boundary_point_adds_downward_ray);
  DO_TEST(certificate_literal_component_order_matrix);
  DO_TEST(certificate_comparator_orders_distinct_component_profiles);
  DO_TEST(certificate_default_and_zero_dimensional_copy);
  DO_TEST(certificate_copy_retains_components_after_donor_changes);
  DO_TEST(certificate_affine_and_lineality_growth_are_stabilizing);
  DO_TEST(certificate_facet_counts_distinguish_growth_histories);
  DO_TEST(certificate_vertex_count_decrease_is_stabilizing);
  DO_TEST(certificate_ray_histograms_distinguish_growth_histories);
  DO_TEST(certificate_equal_profiles_do_not_certify_growth);
END_MAIN

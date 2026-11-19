/* Test Pointset_Powerset<PH>::BGP99_extrapolation_assign().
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

/*!
  @verifies PPL-SPEC-001427
*/
const C_Polyhedron&
aux1_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(unsigned n) {
  Variable x(0);
  Variable y(1);

  static std::vector<C_Polyhedron> p;
  if (p.size() < 5) {
    p.resize(5, C_Polyhedron(2));
    p[2].add_constraint(0 <= x);
    p[2].add_constraint(x <= 4);
    p[2].add_constraint(0 <= y);
    p[2].add_constraint(y <= 4);
    p[1] = p[2];
    p[1].add_constraint(x-y <= 3);
    p[0] = p[1];
    p[0].add_constraint(x+y >= 1);

    p[3].add_constraint(0 <= x);
    p[3].add_constraint(x <= 8);
    p[3].add_constraint(0 <= y);
    p[3].add_constraint(y <= 8);
    p[3].add_constraint(x+y <= 14);
    p[3].add_constraint(x-y >= -6);
    p[4] = p[3];
    p[3].add_constraint(5*x-y >= -2);
    p[3].add_constraint(x+3*y >= 3);
    p[4].add_constraint(4*x-y >= -3);
    p[4].add_constraint(x+2*y >= 2);
  }

  if (n >= p.size()) {
    std::vector<C_Polyhedron>::size_type new_size = p.size();
    while (n >= new_size)
      new_size *= 2;
    p.resize(new_size);
  }

  if (p[n].is_universe()) {
    p[n] = aux1_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(n-4);
    p[n].affine_image(x, 2*x);
    p[n].affine_image(y, 8 - 2*y);
  }

  return p[n];
}

/*!
  @verifies PPL-SPEC-001427
*/
Pointset_Powerset<C_Polyhedron>
aux2_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(unsigned n) {
  Pointset_Powerset<C_Polyhedron> s(2, EMPTY);
  if (n == 0) {

    nout << "S0 = { P0 }" << endl;

    s.add_disjunct(aux1_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(0));
    return s;
  }

  const int p_base = (n-1)/3*4;

  switch (n % 3) {
  case 1:

    nout << "S" << n << " = { "
         << "P" << p_base + 1 << ", "
         << "P" << p_base + 3 << " }" << endl;

    s.add_disjunct(aux1_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(p_base + 1));
    s.add_disjunct(aux1_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(p_base + 3));
    break;
  case 2:

    nout << "S" << n << " = { "
         << "P" << p_base + 2 << ", "
         << "P" << p_base + 3 << " }" << endl;

    s.add_disjunct(aux1_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(p_base + 2));
    s.add_disjunct(aux1_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(p_base + 3));
    break;
  case 0:

    nout << "S" << n << " = { "
         << "P" << p_base + 2 << ", "
         << "P" << p_base + 4 << " }" << endl;

    s.add_disjunct(aux1_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(p_base + 2));
    s.add_disjunct(aux1_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(p_base + 4));
    break;
  }
  return s;
}

/*!
  @verifies PPL-SPEC-001427
*/
void
aux3_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(std::ostream& s, const Variable v) {
  s << char('x' + v.id());
}

/*!
 * @verifies PPL-SPEC-001427
 */
bool
bgp_extrapolation_fails_to_stabilize_increasing_disjunction() {
  // Install the alternate output function.
  Variable::set_output_function(aux3_bgp_extrapolation_fails_to_stabilize_increasing_disjunction);

  Pointset_Powerset<C_Polyhedron> T = aux2_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(0);

  using namespace Parma_Polyhedra_Library::IO_Operators;

  nout << "T0 = " << T << endl;

  bool converged = false;
  for (unsigned n = 1; !converged && n <= 20; ++n) {
    Pointset_Powerset<C_Polyhedron> Sn = aux2_bgp_extrapolation_fails_to_stabilize_increasing_disjunction(n);

    nout << "S" << n << " = " << Sn << endl;

    Sn.BGP99_extrapolation_assign
      (T, widen_fun_ref(&Polyhedron::H79_widening_assign), 2);

    nout << "T" << n << " = " << Sn << endl;

    if (Sn.definitely_entails(T))
      converged = true;
    else
      swap(Sn, T);
  }

  return !converged;
}


/* @verifies PPL-SPEC-001427 */
typedef Pointset_Powerset<C_Polyhedron> Poly_Extrapolation_Set;

/* @verifies PPL-SPEC-001427 */
bool
check_poly_extrapolation_step(Poly_Extrapolation_Set& current,
                              const Poly_Extrapolation_Set& previous,
                              unsigned budget,
                              const Poly_Extrapolation_Set& expected) {
  if (!current.OK() || !previous.OK()
      || !previous.definitely_entails(current))
    return false;
  const Poly_Extrapolation_Set input(current);
  const Poly_Extrapolation_Set old(previous);
  current.BGP99_extrapolation_assign
    (previous, widen_fun_ref(&Polyhedron::H79_widening_assign), budget);
  using namespace IO_Operators;
  nout << "polyhedral extrapolation budget " << budget << ": "
       << current << endl << "literal expected set: " << expected << endl;
  return current.OK() && previous.OK()
    && previous.geometrically_equals(old)
    && current.geometrically_covers(input)
    && current.geometrically_covers(previous)
    && current.geometrically_equals(expected);
}

// The common oblique equality survives extrapolation. The derived NNC
// target also preserves the strict initial endpoint after the moving
// upper endpoint is discarded. This particular ray history stabilizes.
/*!
  \brief Check oblique closed or open ray history.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001427
*/
bool
oblique_closed_or_open_ray_history() {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron donor(2);
  donor.add_constraint(B == 2*A + 1);
#ifdef DERIVED_TEST
  donor.add_constraint(A > 0);
  donor.add_constraint(A < 1);
#else
  donor.add_constraint(A >= 0);
  donor.add_constraint(A <= 1);
#endif // defined(DERIVED_TEST)
  const Poly_Extrapolation_Set previous(donor);
  C_Polyhedron segment(2);
  segment.add_constraint(B == 2*A + 1);
#ifdef DERIVED_TEST
  segment.add_constraint(A > 0);
  segment.add_constraint(A < 2);
#else
  segment.add_constraint(A >= 0);
  segment.add_constraint(A <= 2);
#endif // defined(DERIVED_TEST)
  Poly_Extrapolation_Set current(segment);
  C_Polyhedron ray(2);
  ray.add_constraint(B == 2*A + 1);
#ifdef DERIVED_TEST
  ray.add_constraint(A > 0);
#else
  ray.add_constraint(A >= 0);
#endif // defined(DERIVED_TEST)
  const Poly_Extrapolation_Set expected(ray);
  if (!check_poly_extrapolation_step(current, previous, 0, expected))
    return false;
  const Poly_Extrapolation_Set ray_previous(current);
  if (!check_poly_extrapolation_step(current, ray_previous, 0, expected))
    return false;
  const bool includes_endpoint
    = current.relation_with(point(B)).implies(Poly_Gen_Relation::subsumes());
#ifdef DERIVED_TEST
  return !includes_endpoint;
#else
  return includes_endpoint;
#endif // defined(DERIVED_TEST)
}

// Collapse may lose disconnected components but must retain their
// common equality B=2A+1. With one allowed component, the interior
// donor loses both endpoints, yielding precisely that affine line.
/*!
  \brief Check budget collapse retains oblique line.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001427
*/
bool
budget_collapse_retains_oblique_line() {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron first(2);
  first.add_constraint(B == 2*A + 1);
  first.add_constraint(A >= -4);
  first.add_constraint(A <= -3);
  C_Polyhedron second(2);
  second.add_constraint(B == 2*A + 1);
  second.add_constraint(A >= 2);
  second.add_constraint(A <= 3);
  Poly_Extrapolation_Set previous(first);
  previous.add_disjunct(second);
  C_Polyhedron extra(2);
  extra.add_constraint(B == 2*A + 1);
  extra.add_constraint(A >= 7);
  extra.add_constraint(A <= 8);
  Poly_Extrapolation_Set current(previous);
  current.add_disjunct(extra);
  const Poly_Extrapolation_Set unchanged(current);
  if (!check_poly_extrapolation_step(current, previous, 0, unchanged))
    return false;
  current = unchanged;
  C_Polyhedron line(2);
  line.add_constraint(B == 2*A + 1);
  const Poly_Extrapolation_Set expected(line);
  return check_poly_extrapolation_step(current, previous, 1, expected);
}

// Each donor keeps a different set of facets of one containing triangle.
// The two widened results form a nonconvex union: the positive quadrant
// together with the halfplane A+B<=4, not the whole plane.
/*!
  \brief Check one triangle two donor facets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001427
*/
bool
one_triangle_two_donor_facets() {
  const Variable A(0);
  const Variable B(1);
  C_Polyhedron first(2);
  first.add_constraint(A >= 0);
  first.add_constraint(B >= 0);
  first.add_constraint(A + B <= 1);
  C_Polyhedron second(2);
  second.add_constraint(A >= 1);
  second.add_constraint(B >= 1);
  second.add_constraint(A + B <= 4);
  Poly_Extrapolation_Set previous(first);
  previous.add_disjunct(second);
  C_Polyhedron triangle(2);
  triangle.add_constraint(A >= 0);
  triangle.add_constraint(B >= 0);
  triangle.add_constraint(A + B <= 4);
  Poly_Extrapolation_Set current(triangle);
  C_Polyhedron quadrant(2);
  quadrant.add_constraint(A >= 0);
  quadrant.add_constraint(B >= 0);
  C_Polyhedron halfplane(2);
  halfplane.add_constraint(A + B <= 4);
  Poly_Extrapolation_Set expected(quadrant);
  expected.add_disjunct(halfplane);
  if (!check_poly_extrapolation_step(current, previous, 0, expected))
    return false;
  return current.relation_with(point(10*B))
           .implies(Poly_Gen_Relation::subsumes())
    && !current.relation_with(point(6*A - B))
         .implies(Poly_Gen_Relation::subsumes());
}

} // namespace

BEGIN_MAIN
  DO_TEST_F16(bgp_extrapolation_fails_to_stabilize_increasing_disjunction);
  DO_TEST(oblique_closed_or_open_ray_history);
  DO_TEST(budget_collapse_retains_oblique_line);
  DO_TEST(one_triangle_two_donor_facets);
END_MAIN

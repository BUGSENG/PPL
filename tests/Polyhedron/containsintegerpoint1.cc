/* Test C_Polyhedron::contains_integer_point().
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
#include <initializer_list>

namespace {

/*!
 * @verifies PPL-SPEC-001330
 */
bool
fractional_coordinate_strip_has_no_integer_point() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y <= 2);
  cs.insert(3*y >= 1);

  C_Polyhedron ph(2);
  ph.add_constraints(cs);

  print_constraints(ph, "*** ph ***");

  bool contains = ph.contains_integer_point();

  nout << "ph.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
rational_difference_strip_contains_integer_point() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(3*y - 3*z <= 2);
  cs.insert(8*z - 8*y >= 7);

  C_Polyhedron ph(3);
  ph.add_constraints(cs);

  print_constraints(ph, "*** ph ***");

  bool contains = ph.contains_integer_point();

  nout << "ph.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
fractional_difference_strip_has_no_integer_point() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(3*x - 3*y >= 1);
  cs.insert(3*x - 3*y <= 2);

  C_Polyhedron ph(2);
  ph.add_constraints(cs);

  print_constraints(ph, "*** ph ***");

  bool contains = ph.contains_integer_point();

  nout << "ph.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
strict_sum_strip_excludes_integer_lattice() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(3*x + 3*y >= 13);
  cs.insert(3*x + 3*y < 15);

  NNC_Polyhedron ph(2);
  ph.add_constraints(cs);

  print_constraints(ph, "*** ph ***");

  bool contains = ph.contains_integer_point();

  nout << "ph.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
scalar_contradiction_has_no_integer_point() {
  C_Polyhedron ph(2);
  ph.add_constraint(Linear_Expression(0) >= 1);

  print_constraints(ph, "*** ph ***");

  bool contains = ph.contains_integer_point();

  nout << "ph.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
strict_scalar_contradiction_has_no_integer_point() {
  NNC_Polyhedron ph(2);
  ph.add_constraint(Linear_Expression(1) > 1);

  print_constraints(ph, "*** ph ***");

  bool contains = ph.contains_integer_point();

  nout << "ph.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return !contains;
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
scalar_tautology_contains_integer_point() {
  NNC_Polyhedron ph(2);
  ph.add_constraint(Linear_Expression(1) >= 0);

  print_constraints(ph, "*** ph ***");

  bool contains = ph.contains_integer_point();

  nout << "ph.contains_integer_point() == "
       << (contains ? "true" : "false") << endl;

  return contains;
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
coprime_fractional_bounds_tighten_to_integer_candidates() {
  const Variable x(0);
  const int lower[] = {-3, 3, -5};
  const int upper[] = {-1, 5, -3};
  const bool expected[] = {false, true, true};
  for (unsigned i = 0; i != 3; ++i) {
    C_Polyhedron ph(1);
    ph.add_constraint(4*x >= lower[i]);
    ph.add_constraint(4*x <= upper[i]);
    // Each constant is coprime to four.  These fractional bounds exercise
    // canonical rational tightening, including negative constants.
    if (ph.contains_integer_point() != expected[i]) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
odd_equality_with_even_coefficients_has_no_integer_point() {
  const Variable x(0), y(1);
  C_Polyhedron ph(2);
  ph.add_constraint(6*x + 10*y == 7);
  // Every integer value of the left side is even, although the polyhedron
  // is nonempty over the rationals.
  return !ph.is_empty() && !ph.contains_integer_point();
}


// The finite cube makes complete enumeration an independent integer oracle.
// Selected fixtures use radius one so conversion and invariant checks fit
// checked-int8; the interval-history fixture retains its radius-two cube.
// Strict comparisons are evaluated directly in GMP, without row tightening.
/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
enum Integer_Facet_Relation { INTEGER_GT, INTEGER_GE, INTEGER_EQ };

/*!
  @verifies PPL-SPEC-001330
*/
struct Integer_Facet {
  std::array<int, 3> coefficients;
  int rhs;
  Integer_Facet_Relation relation;
};

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
satisfies_integer_facets(std::initializer_list<Integer_Facet> facets,
                        const std::array<int, 3>& numerators,
                        int denominator) {
  for (const Integer_Facet& facet : facets) {
    mpz_class lhs(0);
    auto coordinate = numerators.begin();
    for (int coefficient : facet.coefficients) {
      lhs += mpz_class(coefficient) * *coordinate;
      ++coordinate;
    }
    const mpz_class rhs = mpz_class(facet.rhs) * denominator;
    if ((facet.relation == INTEGER_GT && lhs <= rhs)
        || (facet.relation == INTEGER_GE && lhs < rhs)
        || (facet.relation == INTEGER_EQ && lhs != rhs))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
NNC_Polyhedron
bounded_integer_model(dimension_type dimension,
                      std::initializer_list<Integer_Facet> facets,
                      int radius = 2) {
  NNC_Polyhedron ph(dimension, UNIVERSE);
  for (dimension_type i = 0; i < dimension; ++i) {
    ph.add_constraint(Variable(i) >= -radius);
    ph.add_constraint(Variable(i) <= radius);
  }
  for (const Integer_Facet& facet : facets) {
    Linear_Expression lhs;
    dimension_type i = 0;
    for (int coefficient : facet.coefficients) {
      if (i < dimension)
        lhs += coefficient * Variable(i);
      ++i;
    }
    if (facet.relation == INTEGER_GT)
      ph.add_constraint(lhs > facet.rhs);
    else if (facet.relation == INTEGER_GE)
      ph.add_constraint(lhs >= facet.rhs);
    else
      ph.add_constraint(lhs == facet.rhs);
  }
  return ph;
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
check_bounded_integer_model(const NNC_Polyhedron& ph,
                            dimension_type dimension,
                            std::initializer_list<Integer_Facet> facets,
                            unsigned expected_count,
                            const std::array<int, 3>& rational_numerators,
                            int rational_denominator, int radius = 2) {
  if (dimension == 0 || dimension > 3 || ph.space_dimension() != dimension
      || rational_denominator <= 0 || radius <= 0
      || !satisfies_integer_facets(facets, rational_numerators,
                                  rational_denominator))
    return false;
  unsigned count = 0;
  const int b_radius = dimension >= 2 ? radius : 0;
  const int c_radius = dimension == 3 ? radius : 0;
  for (int a = -radius; a <= radius; ++a)
    for (int b = -b_radius; b <= b_radius; ++b)
      for (int c = -c_radius; c <= c_radius; ++c)
        if (satisfies_integer_facets(facets, {{a, b, c}}, 1))
          ++count;
  if (count != expected_count)
    return false;
  // Query before is_empty(), generator extraction or membership observers.
  const bool actual = ph.contains_integer_point();
  Linear_Expression rational_point;
  dimension_type i = 0;
  for (int numerator : rational_numerators) {
    if (i < dimension) {
      if (numerator < -radius*rational_denominator
          || numerator > radius*rational_denominator)
        return false;
      rational_point += numerator * Variable(i);
    }
    else if (numerator != 0)
      return false;
    ++i;
  }
  const bool includes_rational_witness
    = ph.relation_with(point(rational_point, rational_denominator))
        .implies(Poly_Gen_Relation::subsumes());
  nout << "enumerated integer points=" << count
       << ", contains_integer_point=" << actual
       << ", rational witness=" << includes_rational_witness << endl;
  return actual == (expected_count != 0) && includes_rational_witness
    && !ph.is_empty() && ph.OK();
}



/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
strict_positive_nonunit_sum_gap() {
  // F=A+2B is integral on Z^2; 1/2<F<1 has no integral level.
  const std::initializer_list<Integer_Facet> facets = {
    {{{2, 4, 0}}, 1, INTEGER_GT}, {{{-1, -2, 0}}, -1, INTEGER_GT}
  };
  const NNC_Polyhedron ph = bounded_integer_model(2, facets);
  return check_bounded_integer_model(ph, 2, facets, 0, {{3, 0, 0}}, 4);
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
strict_negative_nonunit_sum_gap() {
  // Sign reflection gives -1<F<-1/2, with witness (-3/4,0).
  const std::initializer_list<Integer_Facet> facets = {
    {{{-2, -4, 0}}, 1, INTEGER_GT}, {{{1, 2, 0}}, -1, INTEGER_GT}
  };
  const NNC_Polyhedron ph = bounded_integer_model(2, facets, 1);
  return check_bounded_integer_model(ph, 2, facets, 0, {{-3, 0, 0}}, 4, 1);
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
strict_negative_cutoff_integer_boundary() {
  // -1/2<F<=0 admits exactly (-2,1),(0,0),(2,-1) in the cube.
  const std::initializer_list<Integer_Facet> facets = {
    {{{2, 4, 0}}, -1, INTEGER_GT}, {{{-1, -2, 0}}, 0, INTEGER_GE}
  };
  const NNC_Polyhedron ph = bounded_integer_model(2, facets);
  return check_bounded_integer_model(ph, 2, facets, 3, {{-1, 0, 0}}, 4);
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
strict_divisible_cutoff_excludes_boundary() {
  // F=A-B: the open strip 0<F<1 loses both integer boundary levels.
  const std::initializer_list<Integer_Facet> strict_facets = {
    {{{3, -3, 0}}, 0, INTEGER_GT}, {{{-3, 3, 0}}, -3, INTEGER_GT}
  };
  const std::initializer_list<Integer_Facet> closed_facets = {
    {{{3, -3, 0}}, 0, INTEGER_GE}, {{{-3, 3, 0}}, -3, INTEGER_GE}
  };
  const NNC_Polyhedron open = bounded_integer_model(2, strict_facets);
  const NNC_Polyhedron closed = bounded_integer_model(2, closed_facets);
  return check_bounded_integer_model(open, 2, strict_facets, 0,
                                     {{1, 0, 0}}, 2)
    && check_bounded_integer_model(closed, 2, closed_facets, 9,
                                  {{1, 0, 0}}, 2);
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
strict_coprime_oblique_equality_feasible() {
  // F=A+2B must be 1; A-B=1 then gives the unique integer (1,0).
  const std::initializer_list<Integer_Facet> facets = {
    {{{3, 6, 0}}, 1, INTEGER_GT}, {{{-1, -2, 0}}, -1, INTEGER_GE},
    {{{1, -1, 0}}, 1, INTEGER_EQ}
  };
  const NNC_Polyhedron ph = bounded_integer_model(2, facets, 1);
  return check_bounded_integer_model(ph, 2, facets, 1, {{5, -1, 0}}, 6, 1);
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
strict_coprime_oblique_equality_infeasible() {
  // F=1 and 2A-B=1 imply 5B=1, excluding all integer pairs.
  const std::initializer_list<Integer_Facet> facets = {
    {{{3, 6, 0}}, 1, INTEGER_GT}, {{{-1, -2, 0}}, -1, INTEGER_GE},
    {{{2, -1, 0}}, 1, INTEGER_EQ}
  };
  const NNC_Polyhedron ph = bounded_integer_model(2, facets, 1);
  return check_bounded_integer_model(ph, 2, facets, 0, {{8, 1, 0}}, 15, 1);
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
strict_three_coordinate_lattice_slice() {
  // F=A-B+C=0 gives 2A+B=1; only (A,B,C)=(0,1,1) fits the cube.
  const std::initializer_list<Integer_Facet> facets = {
    {{{2, -2, 2}}, -1, INTEGER_GT}, {{{-1, 1, -1}}, 0, INTEGER_GE},
    {{{1, 2, -1}}, 1, INTEGER_EQ}
  };
  const NNC_Polyhedron ph = bounded_integer_model(3, facets, 1);
  return check_bounded_integer_model(ph, 3, facets, 1, {{1, 1, -1}}, 4, 1);
}


/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
strict_rational_generator_and_cut_history() {
  const Variable A(0);
  Generator_System gs;
  gs.insert(closure_point(A, 2));
  gs.insert(closure_point(3*A, 2));
  gs.insert(point(3*A, 4));
  NNC_Polyhedron generated(gs); // Exactly 1/2<A<3/2, stored point is fractional.
  const NNC_Polyhedron saved = generated;
  const std::initializer_list<Integer_Facet> before = {
    {{{2, 0, 0}}, 1, INTEGER_GT}, {{{-2, 0, 0}}, -3, INTEGER_GT}
  };
  const NNC_Polyhedron constraint_first = bounded_integer_model(1, before);
  if (!check_bounded_integer_model(generated, 1, before, 1, {{3, 0, 0}}, 4)
      || !check_bounded_integer_model(constraint_first, 1, before, 1,
                                      {{3, 0, 0}}, 4))
    return false;
  generated.add_constraint(2*A < 2);
  const std::initializer_list<Integer_Facet> after = {
    {{{2, 0, 0}}, 1, INTEGER_GT}, {{{-2, 0, 0}}, -3, INTEGER_GT},
    {{{-2, 0, 0}}, -2, INTEGER_GT}
  };
  return check_bounded_integer_model(generated, 1, after, 0, {{3, 0, 0}}, 4)
    && check_bounded_integer_model(saved, 1, before, 1, {{3, 0, 0}}, 4);
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
check_closed_integer_oracle(const C_Polyhedron& ph,
                            const Constraint_System& cs, bool expected) {
  MIP_Problem mip(2, cs, Linear_Expression(0), MINIMIZATION);
  mip.add_to_integer_space_dimensions(Variables_Set(Variable(0), Variable(1)));
  const bool actual = ph.contains_integer_point();
  const bool mip_actual = mip.is_satisfiable();
  if (actual != expected || mip_actual != expected) {
    print_constraints(ph, "*** signed GCD oracle mismatch ***");
    nout << "enumeration=" << expected << ", polyhedron=" << actual
         << ", all-integer MIP=" << mip_actual << endl;
    return false;
  }
  return ph.OK() && mip.OK();
}

// Small unit-square fixtures retain every signed GCD/remainder case while
// keeping conversion, invariant and MIP-oracle intermediates within int8.
/*!
  @verifies PPL-SPEC-001330
*/
bool
nonstrict_signed_gcd_strips() {
  const Variable A(0), B(1);
  for (int gcd : {2, 3, 5}) {
    for (int sign : {-1, 1}) {
      for (int rhs = -gcd-1; rhs <= gcd+1; ++rhs) {
        Constraint_System cs;
        cs.insert(A >= 0); cs.insert(A <= 1);
        cs.insert(B >= 0); cs.insert(B <= 1);
        C_Polyhedron ph(cs);
        // Populate integer generators before adding pending constraints.
        // Those cached points cannot justify skipping the new rows.
        ph.generators();
        const Linear_Expression lhs = sign*gcd*A + gcd*B;
        cs.insert(lhs >= rhs);
        ph.add_constraint(lhs >= rhs);
        bool halfspace_expected = false, strip_expected = false;
        for (int a = 0; a <= 1; ++a) {
          for (int b = 0; b <= 1; ++b) {
            const int value = sign*gcd*a + gcd*b;
            halfspace_expected |= value >= rhs;
            strip_expected |= value >= rhs && value <= rhs+1;
          }
        }
        if (!check_closed_integer_oracle(ph, cs, halfspace_expected))
          return false;
        cs.insert(lhs <= rhs+1);
        ph.add_constraint(lhs <= rhs+1);
        if (!check_closed_integer_oracle(ph, cs, strip_expected))
          return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001330
*/
bool
signed_gcd_equalities_and_pending_cuts() {
  const Variable A(0), B(1);
  for (int gcd : {2, 3, 5}) {
    for (int sign : {-1, 1}) {
      for (int rhs = -gcd-1; rhs <= gcd+1; ++rhs) {
        Constraint_System cs;
        cs.insert(A >= 0); cs.insert(A <= 1);
        cs.insert(B >= 0); cs.insert(B <= 1);
        const Linear_Expression lhs = sign*gcd*A + gcd*B;
        cs.insert(lhs == rhs);
        C_Polyhedron ph(cs);
        bool equality_expected = false, cut_expected = false;
        for (int a = 0; a <= 1; ++a) {
          for (int b = 0; b <= 1; ++b) {
            const bool equal = sign*gcd*a + gcd*b == rhs;
            equality_expected |= equal;
            cut_expected |= equal && a-b >= 1;
          }
        }
        if (!check_closed_integer_oracle(ph, cs, equality_expected))
          return false;
        cs.insert(A - B >= 1);
        ph.add_constraint(A - B >= 1);
        if (!check_closed_integer_oracle(ph, cs, cut_expected))
          return false;
      }
    }
  }
  return true;
}


// A ray or line is not, by itself, an integer-feasibility certificate.
// The literal equations and witnesses below decide the integer question
// independently of Polyhedron's MIP fallback and generator normalization.
/*!
 * @verifies PPL-SPEC-001330
 */
template <typename PH>
bool
check_unbounded_integer_geometry(const PH& generated,
                                  const PH& constrained,
                                  bool expected,
                                  const Generator& witness) {
  for (unsigned history = 0; history != 3; ++history) {
    PH actual(history == 1 ? constrained : generated);
    if (history == 2)
      actual.constraints();
    // Query first: equality and boundedness observers may change caches.
    const bool observed = actual.contains_integer_point();
    if (observed != expected || actual != constrained || !actual.OK()
        || actual.is_empty() || actual.is_bounded()
        || (expected && !actual.relation_with(witness)
                           .implies(Poly_Gen_Relation::subsumes()))) {
      nout << "unbounded integer feasibility: history=" << history
           << ", expected=" << expected << ", observed=" << observed << endl;
      print_constraints(actual, "*** unbounded integer result ***");
      print_generators(generated, "*** original fractional generators ***");
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
fractional_anchor_signed_rays() {
  const Variable A(0), B(1);
  for (int sign : {-1, 1}) {
    Generator_System gs;
    gs.set_space_dimension(2);
    gs.insert(point(sign*A, 2));
    gs.insert(ray(sign*A));
    C_Polyhedron constrained(2);
    constrained.add_constraint(2*sign*A >= 1);
    constrained.add_constraint(B == 0);
    // sign*A=1 is reached after a half-unit step along the ray.
    if (!check_unbounded_integer_geometry(C_Polyhedron(gs), constrained,
                                           true, point(sign*A)))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
fractional_transverse_ray_obstruction() {
  const Variable A(0), B(1);
  for (int sign : {-1, 1}) {
    Generator_System gs;
    gs.set_space_dimension(2);
    gs.insert(point(sign*B, 2));
    gs.insert(ray(A));
    C_Polyhedron constrained(2);
    constrained.add_constraint(A >= 0);
    constrained.add_constraint(2*B == sign);
    // Every point has B=sign/2, excluding integer pairs regardless of A.
    if (!check_unbounded_integer_geometry(C_Polyhedron(gs), constrained,
                                           false, point(sign*B, 2)))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
coprime_skew_line_integer_witness() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.set_space_dimension(2);
  gs.insert(point(A, 3));
  gs.insert(line(2*A + 3*B));
  C_Polyhedron constrained(2);
  constrained.add_constraint(3*A - 2*B == 1);
  // At line parameter 1/3 the fractional anchor reaches (1,1).
  if (!check_unbounded_integer_geometry(C_Polyhedron(gs), constrained,
                                         true, point(A + B)))
    return false;

  // The Bezout certificate can initially find a point behind a ray's
  // anchor. An integral shift along its primitive direction reaches (1,2).
  Generator_System ray_gs;
  ray_gs.insert(point(-A, 3));
  ray_gs.insert(ray(2*A + 3*B));
  C_Polyhedron ray_constrained(2);
  ray_constrained.add_constraint(3*A - 2*B == -1);
  ray_constrained.add_constraint(3*A >= -1);
  return check_unbounded_integer_geometry(C_Polyhedron(ray_gs),
                                         ray_constrained, true,
                                         point(A + 2*B))
    && check_unbounded_integer_geometry(NNC_Polyhedron(ray_gs),
                                       NNC_Polyhedron(ray_constrained),
                                       true, point(A + 2*B));
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
skew_line_integer_offset_obstruction() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.set_space_dimension(2);
  gs.insert(point(A, 2));
  gs.insert(line(A + B));
  C_Polyhedron constrained(2);
  constrained.add_constraint(2*A - 2*B == 1);
  // The left side is even on every integer pair, whereas the offset is odd.
  return check_unbounded_integer_geometry(C_Polyhedron(gs), constrained,
                                           false, point(A, 2));
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
fractional_anchor_two_axis_rays() {
  const Variable A(0), B(1);
  for (int a_direction : {-1, 0, 1}) {
    for (int b_direction : {-1, 0, 1}) {
      Generator_System gs;
      gs.insert(point(3*A + 2*B, 6));
      gs.insert(a_direction == 0 ? line(A) : ray(a_direction*A));
      gs.insert(b_direction == 0 ? line(B) : ray(b_direction*B));
      C_Polyhedron constrained(2);
      if (a_direction > 0)
        constrained.add_constraint(2*A >= 1);
      else if (a_direction < 0)
        constrained.add_constraint(2*A <= 1);
      if (b_direction > 0)
        constrained.add_constraint(3*B >= 1);
      else if (b_direction < 0)
        constrained.add_constraint(3*B <= 1);
      // Each independent direction can round its anchor coordinate in
      // the allowed sign; a line permits either sign.
      const Generator witness
        = point((a_direction > 0 ? 1 : 0)*A
                + (b_direction > 0 ? 1 : 0)*B);
      if (!check_unbounded_integer_geometry(C_Polyhedron(gs), constrained,
                                           true, witness)
          || !check_unbounded_integer_geometry(NNC_Polyhedron(gs),
                                              NNC_Polyhedron(constrained),
                                              true, witness))
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
fractional_anchor_coupled_rays() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.set_space_dimension(2);
  gs.insert(point(A, 2));
  gs.insert(ray(A + 2*B));
  gs.insert(ray(A - 2*B));
  C_Polyhedron constrained(2);
  constrained.add_constraint(2*A - B >= 1);
  constrained.add_constraint(2*A + B >= 1);
  // Quarter steps along both rays cancel B and produce (1,0).
  return check_unbounded_integer_geometry(C_Polyhedron(gs), constrained,
                                           true, point(A));
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
free_coordinate_preserves_diophantine_feasibility() {
  const Variable A(0), B(1), C(2);
  for (bool feasible : {false, true}) {
    Generator_System gs;
    gs.set_space_dimension(2);
    gs.insert(point(A, feasible ? 3 : 2));
    gs.insert(line(feasible ? Linear_Expression(2*A + 3*B)
                            : Linear_Expression(A + B)));
    gs.insert(line(C));
    gs.set_space_dimension(3);
    C_Polyhedron constrained(3);
    if (feasible)
      constrained.add_constraint(3*A - 2*B == 1);
    else
      constrained.add_constraint(2*A - 2*B == 1);
    // A free C changes neither the witness (1,1,0) nor the parity obstruction.
    if (!check_unbounded_integer_geometry(C_Polyhedron(gs), constrained,
                                           feasible, point(A + B)))
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
open_ray_integer_witness_and_pending_cut() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.set_space_dimension(2);
  gs.insert(closure_point(Linear_Expression(0)));
  gs.insert(point(A, 2));
  gs.insert(ray(A));
  NNC_Polyhedron generated(gs);
  NNC_Polyhedron constrained(2);
  constrained.add_constraint(A > 0);
  constrained.add_constraint(B == 0);
  if (!check_unbounded_integer_geometry(generated, constrained,
                                         true, point(A)))
    return false;
  // Populate the unbounded representation before a strict pending cut.
  generated.generators();
  generated.add_constraint(A < 1);
  constrained.add_constraint(A < 1);
  const bool contains = generated.contains_integer_point();
  // The original ray has become the open segment 0<A<1: it is nonempty,
  // but neither integer endpoint is included and no interior integer exists.
  return !contains && generated == constrained && !generated.is_empty()
    && generated.is_bounded() && generated.OK()
    && generated.relation_with(point(A, 2))
         .implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
open_transverse_strip_with_line() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.set_space_dimension(2);
  gs.insert(closure_point(B, 3));
  gs.insert(closure_point(2*B, 3));
  gs.insert(point(B, 2));
  gs.insert(line(A));
  NNC_Polyhedron constrained(2);
  constrained.add_constraint(3*B > 1);
  constrained.add_constraint(3*B < 2);
  // The unbounded A coordinate cannot repair the open fractional B strip.
  if (!check_unbounded_integer_geometry(NNC_Polyhedron(gs), constrained,
                                         false, point(B, 2)))
    return false;

  // A different closure anchor allows interpolation to B=1. Looking only
  // at the included point's fractional B=3/2 would wrongly reject (1,1).
  Generator_System closure_gs;
  closure_gs.insert(closure_point(Linear_Expression(0)));
  closure_gs.insert(point(A + 3*B, 2));
  closure_gs.insert(ray(A));
  NNC_Polyhedron closure_constrained(2);
  closure_constrained.add_constraint(B > 0);
  closure_constrained.add_constraint(2*B <= 3);
  closure_constrained.add_constraint(3*A - B >= 0);
  return check_unbounded_integer_geometry(NNC_Polyhedron(closure_gs),
                                         closure_constrained, true,
                                         point(A + B));
}

// The only point of R^0 is integral; the empty set has no point at all.
/*!
 * @verifies PPL-SPEC-001330
 */
template <typename PH>
bool
check_zero_dimensional_integer_membership() {
  PH universe(0, UNIVERSE), empty(0, EMPTY);
  if (!universe.contains_integer_point() || empty.contains_integer_point()
      || !universe.OK() || !empty.OK())
    return false;
  universe.add_constraint(Linear_Expression(0) >= 1);
  if (universe.contains_integer_point() || !universe.is_empty()) return false;
  // Adding the unique point to an empty zero-dimensional set restores R^0.
  universe.add_generator(point());
  return universe.contains_integer_point() && !universe.is_empty()
    && universe.space_dimension() == 0 && universe.OK();
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
zero_dimensional_integer_membership() {
  return check_zero_dimensional_integer_membership<C_Polyhedron>()
    && check_zero_dimensional_integer_membership<NNC_Polyhedron>();
}

/*!
 * @verifies PPL-SPEC-001330
 */
template <typename PH>
bool
check_marked_empty_integer_membership() {
  for (dimension_type dimension : {1U, 2U, 5U}) {
    const PH empty(dimension, EMPTY);
    PH copied(empty);
    if (empty.contains_integer_point() || copied.contains_integer_point()
        || empty.contains_integer_point() || !empty.OK() || !copied.OK()
        || empty.space_dimension() != dimension || copied != empty)
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001330
*/
bool
marked_empty_integer_membership() {
  return check_marked_empty_integer_membership<C_Polyhedron>()
    && check_marked_empty_integer_membership<NNC_Polyhedron>();
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
closed_cached_generator_pending_contradiction() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(point()); gs.insert(point(2*A)); gs.insert(line(B));
  C_Polyhedron ph(gs); // 0 <= A <= 2, with B free.
  const C_Polyhedron saved(ph);
  if (!ph.contains_integer_point()) return false;
  ph.add_constraint(A >= 1);
  ph.add_constraint(A <= 0);
  // Query before any closure observer: the two new constraints contradict.
  const bool actual = ph.contains_integer_point();
  return !actual && ph.is_empty() && !ph.contains_integer_point() && ph.OK()
    && saved.contains_integer_point() && !saved.is_empty() && saved.OK();
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
nnc_cached_generator_pending_contradiction() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(closure_point()); gs.insert(closure_point(2*A));
  gs.insert(point(A)); gs.insert(line(B));
  NNC_Polyhedron ph(gs); // 0 < A < 2, with the integral point A=1 stored.
  const NNC_Polyhedron saved(ph);
  if (!ph.contains_integer_point()) return false;
  ph.add_constraint(A >= 1);
  ph.add_constraint(A < 1);
  const bool actual = ph.contains_integer_point();
  return !actual && ph.is_empty() && !ph.contains_integer_point() && ph.OK()
    && saved.contains_integer_point() && !saved.is_empty() && saved.OK();
}

// Holding the cached line A=0 fixed, change only its new upper bound.
// A<=0 keeps the integer origin; A<=-1 contradicts A=0.
/*!
 * @verifies PPL-SPEC-001330
 */
template <typename PH>
bool
check_cached_integer_boundary_cut_pair() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(point()); gs.insert(line(B));
  for (int cutoff : {0, -1}) {
    PH ph(gs);
    if (!ph.contains_integer_point()) return false;
    ph.add_constraint(A <= cutoff);
    const bool actual = ph.contains_integer_point();
    if (actual != (cutoff == 0) || ph.is_empty() != (cutoff == -1) || !ph.OK())
      return false;
    if (cutoff == 0
        && !ph.relation_with(point()).implies(Poly_Gen_Relation::subsumes()))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
cached_integer_boundary_cut_pair() {
  return check_cached_integer_boundary_cut_pair<C_Polyhedron>()
    && check_cached_integer_boundary_cut_pair<NNC_Polyhedron>();
}

/*!
 * @verifies PPL-SPEC-001330
 */
template <typename PH>
bool
check_integer_query_recovery_by_generators() {
  const Variable A(0), B(1);
  PH ph(2, EMPTY);
  if (ph.contains_integer_point()) return false;
  ph.add_generator(point(A, 2)); // The singleton (1/2,0) misses Z^2.
  if (ph.contains_integer_point() || ph.is_empty()) return false;
  ph.add_generator(ray(B)); // A remains 1/2, whatever B becomes.
  if (ph.contains_integer_point() || ph.is_empty()) return false;
  ph.add_generator(ray(A)); // Now (1,0) is a lattice witness.
  const bool actual = ph.contains_integer_point();
  PH expected(2);
  expected.add_constraint(2*A >= 1); expected.add_constraint(B >= 0);
  return actual && ph == expected && ph.OK()
    && ph.relation_with(point(A)).implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
integer_query_recovery_by_generators() {
  return check_integer_query_recovery_by_generators<C_Polyhedron>()
    && check_integer_query_recovery_by_generators<NNC_Polyhedron>();
}

/*!
 * @verifies PPL-SPEC-001330
 */
bool
nnc_excluded_endpoints_with_pending_equalities() {
  const Variable A(0);
  Generator_System gs;
  gs.insert(closure_point()); gs.insert(closure_point(A));
  gs.insert(point(A, 2)); // 0<A<1, a nonempty integer-infeasible segment.
  for (int twice_coordinate : {0, 1, 2}) {
    NNC_Polyhedron ph(gs);
    if (ph.contains_integer_point()) return false;
    ph.add_constraint(2*A == twice_coordinate);
    const bool actual = ph.contains_integer_point();
    // The two excluded endpoints make the set empty; 1/2 remains feasible.
    if (actual || ph.is_empty() != (twice_coordinate != 1) || !ph.OK())
      return false;
    if (twice_coordinate == 1
        && !ph.relation_with(point(A, 2)).implies(Poly_Gen_Relation::subsumes()))
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001330
 */
template <typename PH>
bool
check_fractional_singleton_integer_query() {
  const Variable A(0), B(1), C(2);
  Generator_System gs;
  gs.insert(point(A + 2*B + 3*C, 2)); // (1/2,1,3/2) is not integral.
  PH ph(gs);
  const PH saved(ph);
  if (ph.contains_integer_point() || ph.is_empty() || ph != saved) return false;
  ph.add_generator(point());
  // The origin is an included endpoint of the new segment.
  return ph.contains_integer_point() && ph.OK()
    && ph.relation_with(point()).implies(Poly_Gen_Relation::subsumes())
    && !saved.contains_integer_point() && saved.OK();
}

/*!
  @verifies PPL-SPEC-001329
  @verifies PPL-SPEC-001330
*/
bool
fractional_singleton_integer_query() {
  return check_fractional_singleton_integer_query<C_Polyhedron>()
    && check_fractional_singleton_integer_query<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(fractional_coordinate_strip_has_no_integer_point);
  DO_TEST(rational_difference_strip_contains_integer_point);
  DO_TEST(fractional_difference_strip_has_no_integer_point);
  DO_TEST(strict_sum_strip_excludes_integer_lattice);
  DO_TEST(scalar_contradiction_has_no_integer_point);
  DO_TEST(strict_scalar_contradiction_has_no_integer_point);
  DO_TEST(scalar_tautology_contains_integer_point);
  DO_TEST(coprime_fractional_bounds_tighten_to_integer_candidates);
  DO_TEST(odd_equality_with_even_coefficients_has_no_integer_point);
  DO_TEST(strict_positive_nonunit_sum_gap);
  DO_TEST(strict_negative_nonunit_sum_gap);
  DO_TEST(strict_negative_cutoff_integer_boundary);
  DO_TEST(strict_divisible_cutoff_excludes_boundary);
  DO_TEST(strict_coprime_oblique_equality_feasible);
  DO_TEST(strict_coprime_oblique_equality_infeasible);
  DO_TEST(strict_three_coordinate_lattice_slice);
  DO_TEST(strict_rational_generator_and_cut_history);
  DO_TEST(nonstrict_signed_gcd_strips);
  DO_TEST(signed_gcd_equalities_and_pending_cuts);
  DO_TEST(fractional_anchor_signed_rays);
  DO_TEST(fractional_transverse_ray_obstruction);
  DO_TEST(coprime_skew_line_integer_witness);
  DO_TEST(skew_line_integer_offset_obstruction);
  DO_TEST(fractional_anchor_two_axis_rays);
  DO_TEST(fractional_anchor_coupled_rays);
  DO_TEST(free_coordinate_preserves_diophantine_feasibility);
  DO_TEST(open_ray_integer_witness_and_pending_cut);
  DO_TEST(open_transverse_strip_with_line);
  DO_TEST(zero_dimensional_integer_membership);
  DO_TEST(marked_empty_integer_membership);
  DO_TEST(closed_cached_generator_pending_contradiction);
  DO_TEST(nnc_cached_generator_pending_contradiction);
  DO_TEST(cached_integer_boundary_cut_pair);
  DO_TEST(integer_query_recovery_by_generators);
  DO_TEST(nnc_excluded_endpoints_with_pending_equalities);
  DO_TEST(fractional_singleton_integer_query);
END_MAIN

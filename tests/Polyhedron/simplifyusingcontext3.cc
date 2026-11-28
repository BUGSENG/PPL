/* Test Polyhedron::simplify_using_context_assign(): meet preservation
   when inequalities of the receiver are tight on the whole intersection.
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

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

// Checks the contract of a meet-preserving simplification: the result
// contains the receiver and has the same intersection with the context.
template <typename PH>
bool
meet_is_preserved(const PH& x, const PH& y, const char* name) {
  PH meet(x);
  meet.intersection_assign(y);
  PH r(x);
  const bool result = r.simplify_using_context_assign(y);
  PH r_meet(r);
  r_meet.intersection_assign(y);
  const bool ok = r.OK() && r.contains(x) && r_meet == meet
    && (result || meet.is_empty());
  nout << name << ": x = " << x << ", y = " << y << ", result = " << r
       << (ok ? "" : "  <-- meet not preserved") << endl;
  return ok;
}

// Both inequalities pinning A in the meet come from the receiver:
// x /\ y is the point (-3, 3); keeping only A >= -3 loses A <= -3.
/*! @verifies PPL-SPEC-001344 */
bool
two_tight_receiver_inequalities_2d() {
  Variable A(0), B(1);
  C_Polyhedron x(2);
  x.add_constraint(-A - B >= 0);
  x.add_constraint(2*A + 2*B >= -1);
  x.add_constraint(A >= -3);
  x.add_constraint(B >= -3);
  C_Polyhedron y(2);
  y.add_constraint(B == 3);
  return meet_is_preserved(x, y, "2-D tight pair");
}

/*! @verifies PPL-SPEC-001344 */
bool
tight_pair_with_context_inequality_2d() {
  Variable A(0), B(1);
  C_Polyhedron x(2);
  x.add_constraint(A + 2*B >= 0);
  x.add_constraint(-A - 3*B >= 0);
  x.add_constraint(-A - B >= -1);
  C_Polyhedron y(2);
  y.add_constraint(B == 0);
  y.add_constraint(5*A >= -4);
  return meet_is_preserved(x, y, "2-D tight pair, context inequality");
}

/*! @verifies PPL-SPEC-001344 */
bool
tight_pair_under_oblique_context_2d() {
  Variable A(0), B(1);
  C_Polyhedron x(2);
  x.add_constraint(-2*A + B >= 5);
  x.add_constraint(B >= -1);
  x.add_constraint(-B >= -1);
  C_Polyhedron y(2);
  y.add_constraint(2*A + B == -3);
  y.add_constraint(B >= -1);
  bool ok = meet_is_preserved(x, y, "2-D oblique context");
  C_Polyhedron x_gen(x.generators());
  ok = meet_is_preserved(x_gen, y, "2-D oblique context, generators") && ok;
  return ok;
}

/*! @verifies PPL-SPEC-001344 */
bool
three_dimensional_point_meets() {
  Variable A(0), B(1), C(2);
  C_Polyhedron x(3);
  x.add_constraint(4*A - B + 3*C >= 0);
  x.add_constraint(4*A - 10*B + 3*C >= -9);
  x.add_constraint(-2*A + 5*B - 3*C >= 0);
  x.add_constraint(-2*A - 4*B + 3*C >= -9);
  C_Polyhedron y(3);
  y.add_constraint(A + B == -1);
  bool ok = meet_is_preserved(x, y, "3-D point meet");

  C_Polyhedron x2(3);
  x2.add_constraint(C >= -3);
  x2.add_constraint(-2*A + 2*B + 3*C >= -9);
  x2.add_constraint(-18*A - 2*B + 7*C >= -1);
  x2.add_constraint(-2*A + 2*B - 7*C >= 1);
  x2.add_constraint(-8*B + C >= 5);
  x2.add_constraint(-3*C >= 1);
  C_Polyhedron y2(3);
  y2.add_constraint(A - B + C == 2);
  y2.add_constraint(-A - B >= 2);
  y2.add_constraint(-A >= 1);
  y2.add_constraint(A - 2*B >= -1);
  ok = meet_is_preserved(x2, y2, "3-D four-row context") && ok;
  return ok;
}

/*! @verifies PPL-SPEC-001344 */
bool
four_dimensional_point_meet() {
  Variable A(0), B(1), C(2), D(3);
  C_Polyhedron x(4);
  x.add_constraint(B - D == 1);
  x.add_constraint(A == 1);
  x.add_constraint(-B + 2*C >= -1);
  x.add_constraint(-B >= -1);
  x.add_constraint(B - 2*C >= 0);
  x.add_constraint(B >= 0);
  C_Polyhedron y(4);
  y.add_constraint(C - 2*D == 2);
  return meet_is_preserved(x, y, "4-D point meet");
}

/*! @verifies PPL-SPEC-001344 */
bool
nnc_tight_pair_2d() {
  Variable A(0), B(1);
  NNC_Polyhedron x(2);
  x.add_constraint(-A - B >= 0);
  x.add_constraint(2*A + 2*B > -1);
  x.add_constraint(A >= -3);
  x.add_constraint(B > -4);
  NNC_Polyhedron y(2);
  y.add_constraint(B == 3);
  return meet_is_preserved(x, y, "NNC 2-D tight pair");
}

#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 32
// An NNC receiver described only by generators: its weakly minimized
// constraints contain strict rows combined with the epsilon dimension.
// The result must still be a simplification, i.e., have no more
// minimized constraints than the receiver.  Printing or querying the
// receiver may strongly minimize its cached constraints, so every check
// starts from a fresh generator-only receiver.
NNC_Polyhedron
generator_only_receiver() {
  Variable A(0), B(1), C(2);
  Generator_System gs;
  gs.insert(closure_point(-12*A - 6*B - 3*C, 4));
  gs.insert(point(-9*A + 2*B + C, 3));
  gs.insert(closure_point(-9*A + 4*B + 2*C, 3));
  gs.insert(closure_point(-6*A - 3*B + 6*C, 2));
  gs.insert(closure_point(-6*A + 5*B + 6*C, 2));
  gs.insert(point(-3*A + 2*B + 3*C));
  gs.insert(point(3*A - B + 3*C));
  gs.insert(closure_point(6*A - 3*B + 6*C, 2));
  gs.insert(point(6*A - 2*B - C, 2));
  gs.insert(closure_point(6*A + 5*B + 6*C, 2));
  gs.insert(closure_point(9*A + 4*B + 2*C, 3));
  gs.insert(closure_point(12*A - 6*B - 3*C, 4));
  return NNC_Polyhedron(gs);
}

/*! @verifies PPL-SPEC-001344 */
bool
nnc_generator_receiver_is_simplified() {
  Variable A(0), B(1), C(2);
  NNC_Polyhedron y(3);
  y.add_constraint(A >= -3);
  y.add_constraint(A <= 3);
  y.add_constraint(B >= -3);
  y.add_constraint(B <= 3);
  y.add_constraint(C >= -3);
  y.add_constraint(C <= 3);
  NNC_Polyhedron r = generator_only_receiver();
  (void) r.simplify_using_context_assign(y);
  const Constraint_System& r_cs = r.minimized_constraints();
  const auto r_rows = std::distance(r_cs.begin(), r_cs.end());
  NNC_Polyhedron x = generator_only_receiver();
  const Constraint_System& x_cs = x.minimized_constraints();
  const auto x_rows = std::distance(x_cs.begin(), x_cs.end());
  nout << "minimized rows: receiver " << x_rows << ", result " << r_rows
       << endl;
  NNC_Polyhedron self = generator_only_receiver();
  return self.simplify_using_context_assign(self) && self.is_universe()
    && r_rows <= x_rows
    && meet_is_preserved(generator_only_receiver(), y,
                         "NNC receiver from generators");
}

#endif // PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 32

// Pointset_Powerset<C_Polyhedron> simplifies each disjunct with the
// polyhedron operation and inherits its meet preservation.
/*! @verifies PPL-SPEC-001344 */
bool
powerset_singleton_context() {
  Variable A(0), B(1);
  C_Polyhedron d(2);
  d.add_constraint(-A - B >= 0);
  d.add_constraint(2*A + 2*B >= -1);
  d.add_constraint(A >= -3);
  d.add_constraint(B >= -3);
  C_Polyhedron c(2);
  c.add_constraint(B == 3);
  Pointset_Powerset<C_Polyhedron> x(d);
  const Pointset_Powerset<C_Polyhedron> y(c);
  Pointset_Powerset<C_Polyhedron> meet(x);
  meet.intersection_assign(y);
  (void) x.simplify_using_context_assign(y);
  Pointset_Powerset<C_Polyhedron> r_meet(x);
  r_meet.intersection_assign(y);
  return x.OK() && r_meet.geometrically_equals(meet);
}

} // namespace

BEGIN_MAIN
  DO_TEST(two_tight_receiver_inequalities_2d);
  DO_TEST(tight_pair_with_context_inequality_2d);
  DO_TEST(tight_pair_under_oblique_context_2d);
  DO_TEST(three_dimensional_point_meets);
  DO_TEST(four_dimensional_point_meet);
  DO_TEST(nnc_tight_pair_2d);
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 32
  DO_TEST(nnc_generator_receiver_is_simplified);
#endif
  DO_TEST(powerset_singleton_context);
END_MAIN

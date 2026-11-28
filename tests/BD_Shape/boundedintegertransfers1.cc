/* Test affine transfers of BD_Shape with bounded integer bounds.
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

// Both operand coefficients and the result are representable in int8. The
// guard's comparison-only product can exceed the global Coefficient range.
/*! @verifies PPL-SPEC-001111 */
bool small_transfer_with_wide_guard_arithmetic() {
  Variable A(0);
  BD_Shape<int8_t> actual(1);
  actual.add_constraint(A == 0);
  actual.affine_image(A, 4*A + 1);
  BD_Shape<int8_t> expected(1);
  expected.add_constraint(A == 1);
  return actual.OK() && actual == expected;
}

#if PPL_COEFFICIENT_BITS == 0
// These boundary fixtures compare with an exact public Polyhedron. Its
// inputs and intermediates use the configured Coefficient rather than T.

template <typename T>
bool
sound_generalized(const BD_Shape<T>& before, int op, Variable v,
                  Relation_Symbol r, const Linear_Expression& e1,
                  const Linear_Expression& e2,
                  Coefficient_traits::const_reference d) {
  BD_Shape<T> result(before);
  C_Polyhedron exact(before.constraints());
  switch (op) {
  case 0: result.generalized_affine_image(v, r, e1, d);
    exact.generalized_affine_image(v, r, e1, d); break;
  case 1: result.generalized_affine_preimage(v, r, e1, d);
    exact.generalized_affine_preimage(v, r, e1, d); break;
  case 2: result.generalized_affine_image(e1, r, e2);
    exact.generalized_affine_image(e1, r, e2); break;
  default: result.generalized_affine_preimage(e1, r, e2);
    exact.generalized_affine_preimage(e1, r, e2); break;
  }
  const bool ok = result.OK()
    && C_Polyhedron(result.constraints()).contains(exact);
  nout << "op " << op << ": " << result << (ok ? "" : "  <-- unsound or invalid")
       << endl;
  return ok;
}

// A reflected bound can need a wider intermediate even when its
// source constraints fit the bound type.
/*! @verifies PPL-SPEC-001114 */
bool
int8_preimage_of_reflected_bound() {
  Variable A(0);
  BD_Shape<int8_t> x(1);
  x.refine_with_constraint(-2*A >= 1);
  x.refine_with_constraint(A >= -66);
  x.refine_with_constraint(-A >= -2);
  x.refine_with_constraint(-A >= -3);
  return sound_generalized(x, 1, A, LESS_OR_EQUAL, -A - 2,
                           Linear_Expression(0), -2);
}

// The sum includes the updated coordinate and may exceed the bound type
// while deriving differences to unchanged coordinates.
/*! @verifies PPL-SPEC-001113 */
bool
int8_image_of_sum_upper_bound() {
  Variable A(0), B(1), C(2);
  BD_Shape<int8_t> x(3);
  x.refine_with_constraint(C >= 1);
  x.refine_with_constraint(-A >= -63);
  x.refine_with_constraint(A - B >= 0);
  x.refine_with_constraint(-B + C >= -1);
  (void) x.is_empty();
  x.refine_with_constraint(B + C >= -61);
  x.refine_with_constraint(-B + C >= -5);
  x.refine_with_constraint(A >= 1);
  (void) x.is_bounded();
  x.refine_with_constraint(3*A - 3*C >= -2);
  return sound_generalized(x, 0, C, LESS_OR_EQUAL, A + B + 3,
                           Linear_Expression(0), 1);
}

template <typename T>
bool
generalized_transfers_near_the_limits(const Coefficient& big) {
  Variable A(0), B(1);
  BD_Shape<T> x(2);
  x.refine_with_constraint(A <= -big);
  x.refine_with_constraint(B >= big / 2);
  x.refine_with_constraint(B - A <= 3 * (big / 2));
  bool ok = true;
  const Relation_Symbol rels[] = { LESS_OR_EQUAL, GREATER_OR_EQUAL, EQUAL };
  for (int op = 0; op < 4; ++op) {
    for (const Relation_Symbol r : rels) {
      ok = sound_generalized(x, op, A, r, -3*A + 2*B - 4, -A + B, 2) && ok;
      ok = sound_generalized(x, op, B, r, A + B + 3, 3*B - A, -1) && ok;
    }
  }
  return ok;
}

/*! @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114 */
bool
int8_generalized_transfers() {
  return generalized_transfers_near_the_limits<int8_t>(60);
}

/*! @verifies PPL-SPEC-001113
    @verifies PPL-SPEC-001114 */
bool
int64_generalized_transfers() {
  return generalized_transfers_near_the_limits<int64_t>(
    Coefficient("4611686018427387000"));
}

// Shapes that are not closed may carry negative edges and negative cycles.
// Near the guard limit their transfers must agree with the exact shape, and
// a negative cycle must still give the empty image.
/*! @verifies PPL-SPEC-001111 */
bool
unclosed_negative_edges_near_the_limit() {
  Variable A(0), B(1), C(2);
  const Coefficient big("4000000000000000");
  bool ok = true;
  {
    BD_Shape<int64_t> x(3);
    BD_Shape<mpq_class> q(3);
    Constraint_System cs;
    cs.insert(A - B <= -big);
    cs.insert(B <= big);
    cs.insert(A >= -big);
    cs.insert(C - A <= -1);
    cs.insert(C >= -big);
    x.add_constraints(cs);
    q.add_constraints(cs);
    x.affine_image(A, A + 1);
    q.affine_image(A, A + 1);
    x.affine_image(C, B + 3);
    q.affine_image(C, B + 3);
    x.affine_image(B, B - 2);
    q.affine_image(B, B - 2);
    nout << "feasible: " << x << endl;
    ok = x.OK() && !x.is_empty() && x == BD_Shape<int64_t>(q) && ok;
  }
  {
    BD_Shape<int64_t> x(3);
    x.add_constraint(A - B <= -big);
    x.add_constraint(B - C <= big / 2);
    x.add_constraint(C - A <= big / 2 - 1);
    x.affine_image(A, A + 1);
    nout << "cycle: " << x << endl;
    ok = x.OK() && x.is_empty() && ok;
  }
  {
    // Every ordered pair carries a negative edge: the closure values of
    // this inconsistent matrix grow quickly in magnitude.
    const dimension_type n = 8;
    const Coefficient edge("4000000000000000");
    BD_Shape<int64_t> x(n);
    for (dimension_type i = 0; i < n; ++i) {
      for (dimension_type j = 0; j < n; ++j) {
        if (i != j) {
          x.add_constraint(Variable(i) - Variable(j) <= -edge);
        }
      }
    }
    x.affine_image(Variable(0), Variable(0) + 1);
    nout << "complete: " << x << endl;
    ok = x.OK() && x.is_empty() && ok;
  }
  return ok;
}

#endif // PPL_COEFFICIENT_BITS == 0

// Small magnitudes keep the native transfer and its closure cache.
/*! @verifies PPL-SPEC-001111 */
bool
small_translation_keeps_closure_cache() {
  Variable A(0), B(1), C(2);
  BD_Shape<int64_t> x(3);
  x.refine_with_constraint(A >= 0);
  x.refine_with_constraint(A <= 12);
  x.refine_with_constraint(B - A <= 3);
  x.refine_with_constraint(C - B <= 4);
  (void) x.is_empty();
  x.affine_image(A, A + 1);
  BD_Shape<int64_t> expected(3);
  expected.refine_with_constraint(A >= 1);
  expected.refine_with_constraint(A <= 13);
  expected.refine_with_constraint(B - A <= 2);
  expected.refine_with_constraint(C - B <= 4);
  std::ostringstream dump;
  x.ascii_dump(dump);
  const bool closed = dump.str().find("+SPC") != std::string::npos;
  nout << dump.str() << endl;
  return x.OK() && closed && x == expected;
}

// Exercise a guarded translation and a copy that changes the updated variable.
/*! @verifies PPL-SPEC-001111 */
template <typename T>
bool repeated_narrow_transfers_match_exact() {
  const Variable A(0), B(1), C(2);
  BD_Shape<T> narrow(3);
  narrow.add_constraint(A >= 0);
  narrow.add_constraint(B - A <= 3);
  narrow.add_constraint(C - B <= 4);
  BD_Shape<mpq_class> exact(narrow);
  narrow.refine_with_constraint(A >= 2);
  exact.refine_with_constraint(A >= 2);
  narrow.affine_image(A, A - 1);
  exact.affine_image(A, A - 1);
  narrow.affine_image(B, C + 1);
  exact.affine_image(B, C + 1);
  return narrow.OK() && !narrow.is_empty()
    && narrow == BD_Shape<T>(exact);
}

/*! @verifies PPL-SPEC-001111 */
template <typename T>
bool unclosed_copy_projects_old_target() {
  const Variable A(0), B(1), C(2), D(3);
  BD_Shape<T> actual(4), expected(4);
  actual.refine_with_constraint(B - A <= 2);
  actual.refine_with_constraint(C - B <= 3);
  actual.affine_image(B, D - 1);
  expected.refine_with_constraint(C - A <= 5);
  expected.refine_with_constraint(B == D - 1);
  if (!actual.OK() || actual != expected) {
    return false;
  }

  // The overwritten coordinate participates in a negative cycle.
  BD_Shape<T> inconsistent(4);
  inconsistent.refine_with_constraint(B - A <= 2);
  inconsistent.refine_with_constraint(C - B <= 3);
  inconsistent.refine_with_constraint(A - C <= -6);
  inconsistent.affine_image(B, D + 1);
  return inconsistent.OK() && inconsistent.is_empty();
}

} // namespace

BEGIN_MAIN
  DO_TEST(small_transfer_with_wide_guard_arithmetic);
  DO_TEST(repeated_narrow_transfers_match_exact<int8_t>);
  DO_TEST(repeated_narrow_transfers_match_exact<int16_t>);
#if PPL_COEFFICIENT_BITS == 0
  DO_TEST(int8_preimage_of_reflected_bound);
  DO_TEST(int8_image_of_sum_upper_bound);
  DO_TEST(int8_generalized_transfers);
  DO_TEST(int64_generalized_transfers);
  DO_TEST(unclosed_negative_edges_near_the_limit);
#endif // PPL_COEFFICIENT_BITS == 0
  DO_TEST(small_translation_keeps_closure_cache);
  DO_TEST(unclosed_copy_projects_old_target<int8_t>);
  DO_TEST(unclosed_copy_projects_old_target<int16_t>);
END_MAIN

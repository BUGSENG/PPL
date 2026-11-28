/* Test the affine transfers of Octagonal_Shape with bounded integer bounds.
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
#include "octagonalshapevalueoracle.hh"

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

// Both operand coefficients and the result are representable in int8. The
// guard's comparison-only product can exceed the global Coefficient range.
/*! @verifies PPL-SPEC-001206 */
bool small_transfer_with_wide_guard_arithmetic() {
  Variable A(0);
  Octagonal_Shape<int8_t> actual(1);
  actual.add_constraint(A == 0);
  actual.affine_image(A, 4*A + 1);
  Octagonal_Shape<int8_t> expected(1);
  expected.add_constraint(A == 1);
  return actual.OK() && actual == expected;
}

// The image has a lower bound beyond signed-byte storage. The
// approximation must still contain the exact image and be a valid shape.
/*! @verifies PPL-SPEC-001206 */
bool
int8_image_beyond_the_bound_range() {
  Variable A(0);
  Octagonal_Shape<int8_t> actual(1);
  actual.refine_with_constraint(A <= -60);
  const Octagonal_Shape<int8_t> snapshot(actual);
  Octagonal_Shape<mpq_class> exact(snapshot);
  exact.affine_image(A, -3*A - 4);
  actual.affine_image(A, -3*A - 4);
  return actual.OK() && Octagonal_Shape<mpq_class>(actual).contains(exact);
}

// The final bound fits although the doubled intermediate bounds do not.
/*! @verifies PPL-SPEC-001206 */
bool
int8_image_with_representable_result() {
  Variable A(0);
  Octagonal_Shape<int8_t> o(1);
  o.refine_with_constraint(A == 40);
  o.affine_image(A, 3*A - 100, 2);
  Octagonal_Shape<int8_t> expected(1);
  expected.refine_with_constraint(A == 10);
  return o.OK() && o == expected;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001208
    @verifies PPL-SPEC-001212 */
bool
constant_transfers_use_the_bound_type_range() {
  namespace V = Octagonal_Shape_Value_Oracle;
  using Octagon = Octagonal_Shape<int64_t>;
  const auto axis = [](const Octagon& value) {
    return V::range(1, V::observe(value).rows, {{1}, 0, 1}).axis;
  };
  const Variable A(0);
  Octagon image(1), upper(1), lower(1), bounded(1);
  image.affine_image(A, Linear_Expression(70));
  upper.generalized_affine_image(A, LESS_OR_EQUAL, Linear_Expression(70));
  lower.generalized_affine_image(A, GREATER_OR_EQUAL, Linear_Expression(70));
  bounded.bounded_affine_image(A, Linear_Expression(70), Linear_Expression(72));

  const auto image_axis = axis(image);
  const auto upper_axis = axis(upper);
  const auto lower_axis = axis(lower);
  const auto bounded_axis = axis(bounded);

  // Negating the denominator in an int8 Coefficient is also unnecessary.
  image.affine_image(A, Linear_Expression(64), -128);
  const auto fraction_axis = axis(image);
  return image.OK() && upper.OK() && lower.OK() && bounded.OK()
    && !image_axis.lower_infinite && !image_axis.upper_infinite
    && image_axis.lower == 70 && image_axis.upper == 70
    && upper_axis.lower_infinite && !upper_axis.upper_infinite
    && upper_axis.upper == 70
    && !lower_axis.lower_infinite && lower_axis.upper_infinite
    && lower_axis.lower == 70
    && !bounded_axis.lower_infinite && !bounded_axis.upper_infinite
    && bounded_axis.lower == 70 && bounded_axis.upper == 72
    && !fraction_axis.lower_infinite && !fraction_axis.upper_infinite
    && fraction_axis.lower == mpq_class(-1, 2)
    && fraction_axis.upper == mpq_class(-1, 2);
}

// A constant preimage refines the shape with `var relsym b/d' before
// forgetting var. Doubling b must not need a Coefficient wider than b.
/*! @verifies PPL-SPEC-001209
    @verifies PPL-SPEC-001213 */
bool
constant_preimages_use_the_bound_type_range() {
  using Octagon = Octagonal_Shape<int64_t>;
  const Variable A(0);
  const Variable B(1);
  Octagon below(2), above(2), bounded(2), feasible(2), expected(2);
  below.add_constraint(A >= 71);
  below.add_constraint(B >= 0);
  below.generalized_affine_preimage(A, LESS_OR_EQUAL, Linear_Expression(70));
  above.add_constraint(A <= 69);
  above.add_constraint(B >= 0);
  above.generalized_affine_preimage(A, GREATER_OR_EQUAL,
                                    Linear_Expression(70));
  bounded.add_constraint(A >= 73);
  bounded.add_constraint(B >= 0);
  bounded.bounded_affine_preimage(A, Linear_Expression(70),
                                  Linear_Expression(72));
  feasible.add_constraint(A <= 72);
  feasible.add_constraint(B >= 0);
  feasible.generalized_affine_preimage(A, LESS_OR_EQUAL,
                                       Linear_Expression(70));
  expected.add_constraint(B >= 0);
  nout << "below: " << below << endl << "above: " << above << endl
       << "bounded: " << bounded << endl << "feasible: " << feasible << endl;
  return below.OK() && above.OK() && bounded.OK() && feasible.OK()
    && below.is_empty() && above.is_empty() && bounded.is_empty()
    && feasible == expected;
}

#if PPL_COEFFICIENT_BITS == 0
// These boundary fixtures compare with an exact public Polyhedron. Its
// inputs and intermediates use the configured Coefficient rather than T.

// The exact transfer of the represented set must be contained in the
// result, which must be a valid shape (never a NaN bound).
template <typename T>
bool
sound_transfer(const Octagonal_Shape<T>& before, int op, Variable v,
               const Linear_Expression& e1, const Linear_Expression& e2,
               Coefficient_traits::const_reference d, Relation_Symbol r) {
  Octagonal_Shape<T> result(before);
  C_Polyhedron exact(before.constraints());
  switch (op) {
  case 0: result.affine_image(v, e1, d); exact.affine_image(v, e1, d); break;
  case 1: result.affine_preimage(v, e1, d); exact.affine_preimage(v, e1, d); break;
  case 2: result.bounded_affine_image(v, e1, e2, d);
    exact.bounded_affine_image(v, e1, e2, d); break;
  case 3: result.bounded_affine_preimage(v, e1, e2, d);
    exact.bounded_affine_preimage(v, e1, e2, d); break;
  case 4: result.generalized_affine_image(v, r, e1, d);
    exact.generalized_affine_image(v, r, e1, d); break;
  case 5: result.generalized_affine_preimage(v, r, e1, d);
    exact.generalized_affine_preimage(v, r, e1, d); break;
  case 6: result.generalized_affine_image(e1, r, e2);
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

template <typename T>
bool
all_transfers_near_the_limits(const Coefficient& big) {
  Variable A(0), B(1);
  Octagonal_Shape<T> o(2);
  o.refine_with_constraint(A <= -big);
  o.refine_with_constraint(B >= big / 2);
  o.refine_with_constraint(A + B <= 3);
  bool ok = true;
  const Relation_Symbol rels[] = { LESS_OR_EQUAL, GREATER_OR_EQUAL, EQUAL };
  for (int op = 0; op < 8; ++op) {
    for (const Relation_Symbol r : rels) {
      ok = sound_transfer(o, op, A, -3*A + 2*B - 4, -3*A + 2*B, 2, r) && ok;
      ok = sound_transfer(o, op, B, 2*A - B + 7, 3*B - A, -3, r) && ok;
      if (op < 4) {
        break;
      }
    }
  }
  return ok;
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001208 */
bool
int8_all_transfers() {
  return all_transfers_near_the_limits<int8_t>(60);
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001208 */
bool
int16_all_transfers() {
  return all_transfers_near_the_limits<int16_t>(16000);
}

/*! @verifies PPL-SPEC-001206
    @verifies PPL-SPEC-001208 */
bool
int64_all_transfers() {
  return all_transfers_near_the_limits<int64_t>(Coefficient("4611686018427387000"));
}

#endif // PPL_COEFFICIENT_BITS == 0

// A unary cell stores twice the bound: with an 8-bit Coefficient the cell
// value 200 does not fit, although the optimum 100 does.
/*! @verifies PPL-SPEC-001160 */
bool
unary_optimum_with_doubled_cell_beyond_coefficient_range() {
  using Octagon = Octagonal_Shape<int64_t>;
  const Variable A(0);
  const Variable B(1);
  Octagon o(2);
  o.add_constraint(B >= 100);
  o.add_constraint(B <= 110);
  o.add_constraint(A - B <= 7);
  Coefficient n;
  Coefficient d;
  bool included = false;
  bool ok = o.minimize(Linear_Expression(B), n, d, included)
    && n == 100 && d == 1 && included;
  nout << "min B = " << n << "/" << d << endl;
  included = false;
  ok = o.maximize(Linear_Expression(B), n, d, included)
    && n == 110 && d == 1 && included && ok;
  nout << "max B = " << n << "/" << d << endl;
  included = false;
  ok = o.maximize(-B + 3, n, d, included)
    && n == -97 && d == 1 && included && ok;
  nout << "max -B + 3 = " << n << "/" << d << endl;
  included = false;
  ok = o.maximize(A - B, n, d, included)
    && n == 7 && d == 1 && included && ok;
  nout << "max A - B = " << n << "/" << d << endl;
  return ok;
}

// Exercise a guarded translation and a copy that changes the updated variable.
/*! @verifies PPL-SPEC-001206 */
template <typename T>
bool repeated_narrow_transfers_match_exact() {
  const Variable A(0), B(1), C(2);
  Octagonal_Shape<T> narrow(3);
  narrow.add_constraint(A >= 0);
  narrow.add_constraint(B - A <= 3);
  narrow.add_constraint(C - B <= 4);
  Octagonal_Shape<mpq_class> exact(narrow);
  narrow.refine_with_constraint(A >= 2);
  exact.refine_with_constraint(A >= 2);
  narrow.affine_image(A, A - 1);
  exact.affine_image(A, A - 1);
  narrow.affine_image(B, C + 1);
  exact.affine_image(B, C + 1);
  (void) narrow.is_empty();
  (void) exact.is_empty();
  narrow.affine_image(C, -A + 2);
  exact.affine_image(C, -A + 2);
  return narrow.OK() && !narrow.is_empty()
    && narrow == Octagonal_Shape<T>(exact);
}

// A checked-byte Coefficient can be negated while the wider-bound fallback
// processes an equality between expressions.  The intermediate negation
// must not trigger an assertion in a checked-coefficient build.
/*! @verifies PPL-SPEC-001208 */
bool checked_coefficient_image_equality() {
  const Variable B(1), C(2);
  Octagonal_Shape<int16_t> narrow(3);
  Octagonal_Shape<mpq_class> exact(3);
  narrow.generalized_affine_image(3*C + 93, EQUAL, -B - 35);
  exact.generalized_affine_image(3*C + 93, EQUAL, -B - 35);
  return narrow.OK() && exact.OK()
    && Octagonal_Shape<mpq_class>(narrow).contains(exact);
}

} // namespace

BEGIN_MAIN
  DO_TEST(small_transfer_with_wide_guard_arithmetic);
  DO_TEST(repeated_narrow_transfers_match_exact<int8_t>);
  DO_TEST(repeated_narrow_transfers_match_exact<int16_t>);
  DO_TEST(checked_coefficient_image_equality);
  DO_TEST(int8_image_beyond_the_bound_range);
  DO_TEST(int8_image_with_representable_result);
  DO_TEST(constant_transfers_use_the_bound_type_range);
  DO_TEST(constant_preimages_use_the_bound_type_range);
#if PPL_COEFFICIENT_BITS == 0
  DO_TEST(int8_all_transfers);
  DO_TEST(int16_all_transfers);
  DO_TEST(int64_all_transfers);
#endif // PPL_COEFFICIENT_BITS == 0
  DO_TEST(unary_optimum_with_doubled_cell_beyond_coefficient_range);
END_MAIN

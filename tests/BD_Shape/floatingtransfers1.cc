/* Test affine transfers of BD_Shape with floating-point bounds and
   coefficients that the bound type does not represent exactly.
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

template <typename T>
bool
sound_image(const BD_Shape<T>& before, Variable v, const Linear_Expression& e,
            Coefficient_traits::const_reference d, bool preimage = false,
            bool warm = false) {
  BD_Shape<T> result(before);
  if (warm) {
    (void) result.constraints();
  }
  C_Polyhedron exact(before.constraints());
  if (preimage) {
    result.affine_preimage(v, e, d);
    exact.affine_preimage(v, e, d);
  }
  else {
    result.affine_image(v, e, d);
    exact.affine_image(v, e, d);
  }
  const bool ok = result.OK()
    && C_Polyhedron(result.constraints()).contains(exact);
  nout << result << (ok ? "" : "  <-- unsound or invalid") << endl;
  return ok;
}

#if PPL_SUPPORTED_FLOAT && PPL_COEFFICIENT_BITS == 0
// A coefficient beyond the float range can produce an invalid bound
// if it is first converted to infinity.
/*! @verifies PPL-SPEC-001111 */
bool
float_coefficient_beyond_the_range() {
  Variable A(0);
  BD_Shape<float> s(1);
  Coefficient m;
  m = mpz_class("1361129467683753853853498429727072845648");
  s.refine_with_constraint(-A >= m);
  Coefficient k;
  k = mpz_class("11692013098647223345629478661730264157247460343463");
  return sound_image(s, A, k*A - 3, 2);
}

#endif

#if PPL_SUPPORTED_FLOAT && PPL_COEFFICIENT_BITS == 0
// Every operand is exact, but the upper bound 4*2^126 + 2 of the image
// overflows the float range: the image has no upper bound, and nothing
// can be deduced from the infinite bound.
/*! @verifies PPL-SPEC-001111 */
bool
float_upper_bound_overflows_the_range() {
  Variable A(0);
  BD_Shape<float> s(1);
  Coefficient m;
  mul_2exp_assign(m, Coefficient_one(), 126);
  s.refine_with_constraint(A <= m);
  return sound_image(s, A, 4*A + 2, 1);
}
#endif

#if PPL_SUPPORTED_FLOAT && (PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 32)
// 2^25 + 1 is rounded up to 2^25 + 4: multiplied by the negative bound of
// A this gave an upper bound below the exact image.
/*! @verifies PPL-SPEC-001111 */
bool
float_inexact_coefficient_times_negative_bound() {
  Variable A(0), B(1);
  BD_Shape<float> s(2);
  s.refine_with_constraint(A == -1);
  Coefficient k;
  mul_2exp_assign(k, Coefficient_one(), 25);
  k += 1;
  BD_Shape<float> warm(2);
  warm.add_constraint(A <= -1);
  warm.add_constraint(A >= -1);
  bool ok = sound_image(warm, B, k*A, 1, false, true);
  ok = sound_image(s, B, k*A, 1) && ok;
  ok = sound_image(s, B, k*A + 1, -1) && ok;
  ok = sound_image(s, A, k*B - 3, 3, true) && ok;
  return ok;
}
#endif // PPL_SUPPORTED_FLOAT

#if PPL_SUPPORTED_DOUBLE && (PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64)
/*! @verifies PPL-SPEC-001111 */
bool
double_inexact_coefficient_times_negative_bound() {
  Variable A(0), B(1);
  BD_Shape<double> s(2);
  s.refine_with_constraint(A == -1);
  Coefficient k;
  mul_2exp_assign(k, Coefficient_one(), 54);
  k += 1;
  BD_Shape<double> warm(2);
  warm.add_constraint(A <= -1);
  warm.add_constraint(A >= -1);
  bool ok = sound_image(warm, B, k*A, 1, false, true);
  ok = sound_image(s, B, k*A, 1) && ok;
  ok = sound_image(s, B, k*A + 1, -1) && ok;
  ok = sound_image(s, A, k*B - 3, 3, true) && ok;
  return ok;
}
#endif // PPL_SUPPORTED_DOUBLE

// All coefficient widths can exercise an exactly representable operand.
/*! @verifies PPL-SPEC-001111 */
template <typename T>
bool
exact_operand_keeps_native_result() {
  const Variable A(0), B(1);
  BD_Shape<T> actual(2);
  actual.add_constraint(A == -1);
  (void) actual.constraints();
  actual.affine_image(B, 3*A + 1);
  BD_Shape<T> expected(2);
  expected.add_constraint(A == -1);
  expected.add_constraint(B == -2);
  return actual.OK() && actual == expected;
}

} // namespace

BEGIN_MAIN
#if PPL_SUPPORTED_FLOAT
  DO_TEST(exact_operand_keeps_native_result<float>);
#endif
#if PPL_SUPPORTED_DOUBLE
  DO_TEST(exact_operand_keeps_native_result<double>);
#endif
#if PPL_SUPPORTED_FLOAT && PPL_COEFFICIENT_BITS == 0
  DO_TEST(float_coefficient_beyond_the_range);
  DO_TEST(float_upper_bound_overflows_the_range);
#endif
#if PPL_SUPPORTED_FLOAT && (PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 32)
  DO_TEST(float_inexact_coefficient_times_negative_bound);
#endif
#if PPL_SUPPORTED_DOUBLE && (PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS >= 64)
  DO_TEST(double_inexact_coefficient_times_negative_bound);
#endif
END_MAIN

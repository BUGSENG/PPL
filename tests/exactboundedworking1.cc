/* Exact working arithmetic for bounded Grid and polyhedron queries.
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
#include <limits>

namespace {

/*!
  @verifies PPL-SPEC-001270
  @verifies PPL-SPEC-001336
*/
Coefficient
large_admitted_coefficient() {
  unsigned bits = 32;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  bits = PPL_COEFFICIENT_BITS;
#endif
  Coefficient value(1);
  for (unsigned i = 0; i != bits - 2; ++i) value *= 2;
  return value - 1;
}

/*! @verifies PPL-SPEC-000152 */
bool
admitted_affine_substitution_preserves_its_literal_storage_scale() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    for (int shift : {-1, 1}) {
      Congruence value((2*A + 4*B %= 2) / 6);
      value.set_representation(representation);
      Linear_Expression replacement(A + shift);
      replacement.set_representation(representation);
      value.affine_preimage(A, replacement, Coefficient(2));
      // Substitute (A+shift)/2 into 2*A+4*B-2 modulo 6 and clear 2.
      if (value.coefficient(A) != 2 || value.coefficient(B) != 8
          || value.inhomogeneous_term() != 2*shift-4 || value.modulus() != 12
          || value.representation() != representation
          || replacement.inhomogeneous_term() != shift || !value.OK())
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001270 */
bool
large_parameter_images_reduce_to_a_literal_unit_frequency() {
  const Variable A(0), B(1);
  const Coefficient large = large_admitted_coefficient();
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_Expression origin((large / 2)*A), a(large*A), b(B);
    origin.set_space_dimension(2);
    origin.set_representation(representation);
    a.set_space_dimension(2);
    a.set_representation(representation);
    b.set_representation(representation);
    Grid value(2, EMPTY);
    value.add_grid_generator(grid_point(origin));
    value.add_grid_generator(parameter(a));
    value.add_grid_generator(parameter(b));
    Coefficient fn = 97, fd = 101, vn = 103, vd = 107;
    // gcd(large^2,large-1)=1; the integer origin contributes no residue.
    if (!value.frequency(large*A + (large-1)*B, fn, fd, vn, vd)
        || fn != 1 || fd != 1 || vn != 0 || vd != 1 || !value.OK())
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001270 */
bool
constant_line_annihilator_reduces_before_output_admission() {
  const Variable A(0), B(1);
  const Coefficient large = large_admitted_coefficient();
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_Expression origin(large*A + (large-1)*B), direction(A-B);
    origin.set_representation(representation);
    direction.set_representation(representation);
    Grid value(2, EMPTY);
    value.add_grid_generator(grid_point(origin, large));
    value.add_grid_generator(grid_line(direction));
    Coefficient fn = 97, fd = 101, vn = 103, vd = 107;
    // large * (large+large-1)/large = 2*large-1.
    if (!value.frequency(large*A + large*B, fn, fd, vn, vd)
        || fn != 0 || fd != 1 || vn != 2*large-1 || vd != 1)
      return false;
    fn = 97; fd = 101; vn = 103; vd = 107;
    if (value.frequency(large*A + (large-1)*B, fn, fd, vn, vd)
        || fn != 97 || fd != 101 || vn != 103 || vd != 107 || !value.OK())
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001250
    @verifies PPL-SPEC-001270 */
bool
largest_positive_grid_period_keeps_its_literal_origin() {
  const Variable A(0);
  Coefficient period = 127;
  if constexpr (std::numeric_limits<Coefficient>::is_bounded)
    period = std::numeric_limits<Coefficient>::max();
  for (Representation representation : {DENSE, SPARSE}) {
    Congruence_System rows(representation);
    rows.insert((A %= 1) / period);
    Grid value(rows);
    Coefficient fn = 97, fd = 101, vn = 103, vd = 107;
    if (!value.frequency(A, fn, fd, vn, vd)
        || fn != period || fd != 1 || vn != 1 || vd != 1 || !value.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001336
*/
template <typename Polyhedron>
bool
literal_singleton_extrema() {
  const Variable A(0), B(1);
  const Coefficient large = large_admitted_coefficient();
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_Expression origin(large*A + (large-1)*B);
    origin.set_representation(representation);
    Polyhedron value(2, EMPTY);
    value.add_generator(point(origin, large));
    const Linear_Expression expression(large*A + large*B);
    for (bool maximize : {false, true}) {
      Coefficient numerator = 103, denominator = 107;
      bool included = false;
      Generator witness;
      const bool defined = maximize
        ? value.maximize(expression, numerator, denominator, included, witness)
        : value.minimize(expression, numerator, denominator, included, witness);
      if (!defined || numerator != 2*large-1 || denominator != 1 || !included
          || !witness.is_point() || witness != point(origin, large)
          || !value.OK()) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001336 */
bool
polyhedral_extrema_admit_only_reduced_final_values() {
  return literal_singleton_extrema<C_Polyhedron>()
    && literal_singleton_extrema<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
DO_TEST(admitted_affine_substitution_preserves_its_literal_storage_scale);
DO_TEST(large_parameter_images_reduce_to_a_literal_unit_frequency);
DO_TEST(constant_line_annihilator_reduces_before_output_admission);
DO_TEST(polyhedral_extrema_admit_only_reduced_final_values);
DO_TEST(largest_positive_grid_period_keeps_its_literal_origin);
END_MAIN

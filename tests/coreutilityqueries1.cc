/* Test native and core ownership queries with literal stream layouts.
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
#include "DB_Matrix_defs.hh"
#include "DB_Matrix_inlines.hh"
#include "DB_Matrix_templates.hh"
#include "OR_Matrix_defs.hh"
#include "OR_Matrix_inlines.hh"
#include "OR_Matrix_templates.hh"
#include <array>
#include <sstream>
#include <string>

namespace {

/* @verifies PPL-SPEC-000658
   @verifies PPL-SPEC-000764
   @verifies PPL-SPEC-000794 */
using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
/* @verifies PPL-SPEC-001465 */
using Product = Domain_Product<C_Polyhedron, Grid>::Direct_Product;

/* @verifies PPL-SPEC-001632 */
template <typename T>
bool
native_size() {
  const T value = static_cast<T>(7);
  // Total includes the native object; only external storage is zero.
  return total_memory_in_bytes(value) == sizeof(T) &&
         external_memory_in_bytes(value) == 0 && value == static_cast<T>(7);
}

/*!
  \brief Check native objects report inline size and no owned storage.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001632
*/
bool
native_objects_report_inline_size_and_no_owned_storage() {
  bool ok = native_size<char>() && native_size<signed char>() &&
            native_size<unsigned char>() && native_size<short>() &&
            native_size<unsigned short>() && native_size<int>() &&
            native_size<unsigned int>() && native_size<long>() &&
            native_size<unsigned long>() && native_size<long long>() &&
            native_size<unsigned long long>();
#if PPL_SUPPORTED_FLOAT
  ok = native_size<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_size<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = native_size<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check row lower bound queries preserve constructed values and
  copies.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000658
*/
bool
row_lower_bound_queries_preserve_constructed_values_and_copies() {
  DB_Row<Number> row;
  row.construct(3, 7);
  for (dimension_type i = 0; i < 3; ++i) {
    assign_r(row[i], static_cast<int>(i) - 1, ROUND_NOT_NEEDED);
  }
  const DB_Row<Number> copy(row);
  const memory_size_type external = row.external_memory_in_bytes();
  const memory_size_type total = row.total_memory_in_bytes();
  // These overloads deliberately report lower bounds without actual capacity.
  if (total < sizeof(row) || total < external ||
      external < 3 * sizeof(Number) || row.size() != 3) {
    return false;
  }
  assign_r(row[1], 17, ROUND_NOT_NEEDED);
  DB_Row<Number> assigned;
  assigned = row;
  return row[0] == -1 && row[1] == 17 && row[2] == 1 && copy.size() == 3 &&
         copy[0] == -1 && copy[1] == 0 && copy[2] == 1 &&
         assigned.size() == 3 && assigned[1] == 17 &&
         assigned.total_memory_in_bytes() >= sizeof(assigned) &&
         assigned.total_memory_in_bytes() >=
           assigned.external_memory_in_bytes() &&
         copy.total_memory_in_bytes() >= sizeof(copy);
}

/* @verifies PPL-SPEC-000764
   @verifies PPL-SPEC-000794
   @verifies PPL-SPEC-001465 */
template <typename Matrix>
bool
has_memory_partition(const Matrix& matrix) {
  const memory_size_type external = matrix.external_memory_in_bytes();
  const memory_size_type total = matrix.total_memory_in_bytes();
  return total >= sizeof(matrix) && total - sizeof(matrix) == external;
}

/* @verifies PPL-SPEC-000763
   @verifies PPL-SPEC-000793
   @verifies PPL-SPEC-001465 */
template <typename Value>
std::string
render(const Value& value) {
  using IO_Operators::operator<<;
  std::ostringstream text;
  std::ostream& returned = text << value;
  if (&returned != &text) {
    return "wrong stream reference";
  }
  return text.str();
}

/*!
  \brief Check db matrix stream and memory queries preserve signed square
  layout.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000763
  @verifies PPL-SPEC-000764
*/
bool
db_matrix_stream_and_memory_queries_preserve_signed_square_layout() {
  const std::array<std::array<int, 3>, 3> values = {
    {{{7, -5, 11}}, {{0, -13, 3}}, {{19, 2, -1}}}};
  DB_Matrix<Number> matrix(3);
  for (dimension_type i = 0; i < 3; ++i) {
    for (dimension_type j = 0; j < 3; ++j) {
      assign_r(matrix[i][j], values[i][j], ROUND_NOT_NEEDED);
    }
  }
  const std::string literal = "7 -5 11 \n0 -13 3 \n19 2 -1 \n";
  if (!matrix.OK() || !has_memory_partition(matrix) ||
      matrix.external_memory_in_bytes() < 9 * sizeof(Number) ||
      render(matrix) != literal) {
    return false;
  }
  const DB_Matrix<Number> copy(matrix);
  assign_r(matrix[1][2], -17, ROUND_NOT_NEEDED);
  const std::string changed = "7 -5 11 \n0 -13 -17 \n19 2 -1 \n";
  const DB_Matrix<Number> empty(0);
  return render(copy) == literal && render(matrix) == changed &&
         render(empty).empty() && has_memory_partition(copy) &&
         has_memory_partition(matrix) && has_memory_partition(empty) &&
         matrix.OK() && copy.OK() && empty.OK();
}

/*!
  \brief Check octagonal matrix stream exposes only its pseudotriangular
  cells.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000793
  @verifies PPL-SPEC-000794
*/
bool
octagonal_matrix_stream_exposes_only_its_pseudotriangular_cells() {
  const std::array<std::array<int, 4>, 4> values = {{{{7, -5, 0, 0}},
                                                     {{11, 0, 0, 0}},
                                                     {{-13, 3, 19, 2}},
                                                     {{-1, 23, -29, 31}}}};
  const std::array<dimension_type, 4> widths = {{2, 2, 4, 4}};
  OR_Matrix<Number> matrix(2);
  for (dimension_type i = 0; i < 4; ++i) {
    for (dimension_type j = 0; j < widths[i]; ++j) {
      assign_r(matrix[i][j], values[i][j], ROUND_NOT_NEEDED);
    }
  }
  const std::string literal = "7 -5 \n11 0 \n-13 3 19 2 \n-1 23 -29 31 \n";
  if (!matrix.OK() || !has_memory_partition(matrix) ||
      matrix.external_memory_in_bytes() < 12 * sizeof(Number) ||
      render(matrix) != literal) {
    return false;
  }
  const OR_Matrix<Number> copy(matrix);
  assign_r(matrix[2][3], -17, ROUND_NOT_NEEDED);
  const std::string changed = "7 -5 \n11 0 \n-13 3 19 -17 \n-1 23 -29 31 \n";
  const OR_Matrix<Number> empty(0);
  return render(copy) == literal && render(matrix) == changed &&
         render(empty).empty() && has_memory_partition(copy) &&
         has_memory_partition(matrix) && has_memory_partition(empty) &&
         matrix.OK() && copy.OK() && empty.OK();
}

/*!
  \brief Check product queries partition owned components and respect equal
  hashes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001465
*/
bool
product_queries_partition_owned_components_and_respect_equal_hashes() {
  const Variable A(0), B(1);
  Constraint_System constraints;
  constraints.insert(3 * A == 1);
  constraints.insert(5 * B == -2);
  Product actual(constraints);
  const C_Polyhedron point_literal(
    Generator_System(point(5 * A - 6 * B, 15)));
  const Product independent(point_literal);
  const auto check = [](const Product& value, const Product& expected) {
    if (value != expected || value.hash_code() != expected.hash_code()) {
      return false;
    }
    const C_Polyhedron& first = value.domain1();
    const Grid& second = value.domain2();
    const memory_size_type components =
      first.external_memory_in_bytes() + second.external_memory_in_bytes();
    return value.external_memory_in_bytes() == components &&
           has_memory_partition(value) && value.OK() && expected.OK();
  };
  if (!check(actual, independent)) {
    return false;
  }
  actual.affine_image(A, 3 * A + 1);
  actual.unconstrain(B);
  C_Polyhedron line(2);
  line.add_constraint(A == 2);
  if (!check(actual, Product(line))) {
    return false;
  }
  actual.add_space_dimensions_and_embed(2);
  C_Polyhedron cylinder(4);
  cylinder.add_constraint(A == 2);
  return check(actual, Product(cylinder)) &&
         check(independent, Product(point_literal));
}

/*!
  \brief Check product output names both components without mutating
  semantics.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001465
*/
bool
product_output_names_both_components_without_mutating_semantics() {
  const Product scalar(0, UNIVERSE), universe(3, UNIVERSE), empty(2, EMPTY);
  const std::string both_top = "Domain 1:\ntrueDomain 2:\ntrue";
  const std::string both_bottom = "Domain 1:\nfalseDomain 2:\nfalse";
  return render(scalar) == both_top && render(universe) == both_top &&
         render(empty) == both_bottom && scalar.is_universe() &&
         scalar.space_dimension() == 0 && universe.is_universe() &&
         universe.space_dimension() == 3 && empty.is_empty() &&
         empty.space_dimension() == 2 && scalar.OK() && universe.OK() &&
         empty.OK();
}

} // namespace

BEGIN_MAIN
DO_TEST(native_objects_report_inline_size_and_no_owned_storage);
DO_TEST(row_lower_bound_queries_preserve_constructed_values_and_copies);
DO_TEST(db_matrix_stream_and_memory_queries_preserve_signed_square_layout);
DO_TEST(octagonal_matrix_stream_exposes_only_its_pseudotriangular_cells);
DO_TEST(product_queries_partition_owned_components_and_respect_equal_hashes);
DO_TEST(product_output_names_both_components_without_mutating_semantics);
END_MAIN

/* Test direct dense/sparse expression copies, ownership and formatting.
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
#include "Linear_Expression_Impl_defs.hh"
#include <initializer_list>
#include <limits>
#include <sstream>

namespace {

/*!
  \brief Check affine backend copies and readable output against literal
    coefficients.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param values Independent ordered collection of reference values.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001623
*/
template <typename Row>
Linear_Expression_Impl<Row>
literal(std::initializer_list<int> values) {
  Linear_Expression_Impl<Row> result;
  result.set_space_dimension(values.size() - 1);
  dimension_type slot = 0;
  for (int value : values) {
    result.set(slot++, Coefficient(value));
  }
  return result;
}

/*!
  \brief Check affine backend copies and readable output against literal
    coefficients.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param expression Affine expression supplied to the operation or model.
  \param values Independent ordered collection of reference values.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001623
*/
template <typename Row>
bool
matches(const Linear_Expression_Impl<Row>& expression,
        std::initializer_list<int> values) {
  if (!expression.OK() || expression.space_dimension() + 1 != values.size()) {
    return false;
  }
  dimension_type slot = 0;
  for (int value : values) {
    if (expression.get(slot++) != value) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check affine backend copies and readable output against literal
    coefficients.
  \tparam Source_Row Coefficient-row type used by the exact vector control.
  \tparam Destination_Row Coefficient-row type used by the exact vector
    control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001623
*/
template <typename Source_Row, typename Destination_Row>
bool
mixed_copy_history() {
  auto source = literal<Source_Row>({13, -2, 0, 5, 0, 0, -7, 0});
  Linear_Expression_Impl<Destination_Row> copy(source);
  if (!matches(source, {13, -2, 0, 5, 0, 0, -7, 0}) ||
      !matches(copy, {13, -2, 0, 5, 0, 0, -7, 0})) {
    return false;
  }
  source.set_coefficient(Variable(1), Coefficient(17));
  source.set_inhomogeneous_term(Coefficient(-19));
  copy.set_coefficient(Variable(4), Coefficient(23));
  if (!matches(source, {-19, -2, 17, 5, 0, 0, -7, 0}) ||
      !matches(copy, {13, -2, 0, 5, 0, 23, -7, 0})) {
    return false;
  }
  const Linear_Expression_Impl<Source_Row> roundtrip(copy);
  copy.set_space_dimension(2);
  return matches(roundtrip, {13, -2, 0, 5, 0, 23, -7, 0}) &&
         matches(copy, {13, -2, 0}) &&
         matches(source, {-19, -2, 17, 5, 0, 0, -7, 0});
}

/*!
  \brief Check affine backend copies and readable output against literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001623
*/
bool
dense_to_sparse_copies_preserve_holes_and_independent_updates() {
  return mixed_copy_history<Dense_Row, Sparse_Row>();
}

/*!
  \brief Check affine backend copies and readable output against literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001623
*/
bool
sparse_to_dense_copies_preserve_holes_and_independent_updates() {
  return mixed_copy_history<Sparse_Row, Dense_Row>();
}

/*!
  \brief Check affine backend copies and readable output against literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001623
*/
bool
zero_and_constant_copies_keep_the_requested_ambient_dimension() {
  for (dimension_type dimension : {dimension_type(0), dimension_type(6)}) {
    Linear_Expression_Impl<Dense_Row> dense;
    dense.set_space_dimension(dimension);
    const Linear_Expression_Impl<Sparse_Row> sparse(dense);
    const Linear_Expression_Impl<Dense_Row> back(sparse);
    if (sparse.space_dimension() != dimension ||
        back.space_dimension() != dimension ||
        sparse.inhomogeneous_term() != 0 || back.inhomogeneous_term() != 0 ||
        !dense.OK() || !sparse.OK() || !back.OK()) {
      return false;
    }
    for (dimension_type i = 0; i != dimension; ++i) {
      if (sparse.coefficient(Variable(i)) != 0 ||
          back.coefficient(Variable(i)) != 0) {
        return false;
      }
    }
    dense.set_inhomogeneous_term(Coefficient(29));
    const Linear_Expression_Impl<Sparse_Row> constant(dense);
    if (constant.space_dimension() != dimension ||
        constant.inhomogeneous_term() != 29 || !constant.OK() ||
        sparse.inhomogeneous_term() != 0 || back.inhomogeneous_term() != 0) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check affine backend copies and readable output against literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001623
*/
bool
large_coefficients_are_owned_after_both_representation_changes() {
  const Variable A(0), D(3);
  Coefficient large(1);
  // Use multiple GMP limbs in the default configuration; retain a safe
  // nontrivial value if coefficients use a checked bounded integer type.
  const unsigned exponent =
    std::numeric_limits<Coefficient>::is_bounded
      ? static_cast<unsigned>(std::numeric_limits<Coefficient>::digits / 2)
      : 257U;
  mul_2exp_assign(large, large, exponent);
  large += 37;
  Linear_Expression_Impl<Dense_Row> source;
  source.set_space_dimension(5);
  source.set_inhomogeneous_term(-large);
  source.set_coefficient(A, large);
  source.set_coefficient(D, -large);
  const Linear_Expression_Impl<Sparse_Row> sparse(source);
  const Linear_Expression_Impl<Dense_Row> dense(sparse);
  source.set_space_dimension(0);
  source.set_inhomogeneous_term(Coefficient(0));
  return source.OK() && sparse.OK() && dense.OK() &&
         sparse.space_dimension() == 5 && dense.space_dimension() == 5 &&
         sparse.inhomogeneous_term() == -large &&
         dense.inhomogeneous_term() == -large &&
         sparse.coefficient(A) == large && dense.coefficient(A) == large &&
         sparse.coefficient(D) == -large && dense.coefficient(D) == -large &&
         sparse.coefficient(Variable(4)) == 0 &&
         dense.coefficient(Variable(4)) == 0;
}

/*!
  \brief Check affine backend copies and readable output against literal
    coefficients.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param values Independent ordered collection of reference values.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001628
*/
template <typename Row>
bool
formatted(std::initializer_list<int> values, const char* expected) {
  const auto expression = literal<Row>(values);
  using namespace Parma_Polyhedra_Library::IO_Operators;
  std::ostringstream output;
  output << expression;
  return output.str() == expected && matches(expression, values);
}

/*!
  \brief Check affine backend copies and readable output against literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001628
*/
bool
dense_implementation_streaming_has_literal_signs_and_zero_rules() {
  return formatted<Dense_Row>({11, -7, 0, 1, 0}, "-7*A + C + 11") &&
         formatted<Dense_Row>({-9, 1, -1}, "A - B - 9") &&
         formatted<Dense_Row>({0, 0, 0, 0}, "0") &&
         formatted<Dense_Row>({-31}, "-31");
}

/*!
  \brief Check affine backend copies and readable output against literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001628
*/
bool
sparse_implementation_streaming_has_literal_signs_and_zero_rules() {
  return formatted<Sparse_Row>({11, -7, 0, 1, 0}, "-7*A + C + 11") &&
         formatted<Sparse_Row>({-9, 1, -1}, "A - B - 9") &&
         formatted<Sparse_Row>({0, 0, 0, 0}, "0") &&
         formatted<Sparse_Row>({-31}, "-31");
}

} // namespace

BEGIN_MAIN
DO_TEST(dense_to_sparse_copies_preserve_holes_and_independent_updates);
DO_TEST(sparse_to_dense_copies_preserve_holes_and_independent_updates);
DO_TEST(zero_and_constant_copies_keep_the_requested_ambient_dimension);
DO_TEST(large_coefficients_are_owned_after_both_representation_changes);
DO_TEST(dense_implementation_streaming_has_literal_signs_and_zero_rules);
DO_TEST(sparse_implementation_streaming_has_literal_signs_and_zero_rules);
END_MAIN

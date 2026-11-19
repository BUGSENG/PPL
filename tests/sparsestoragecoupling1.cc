/* Test sparse self-products and coupled matrix storage histories.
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
#include "Linear_System_defs.hh"
#include "Bit_Matrix_defs.hh"
#include "OR_Matrix_defs.hh"
#include <array>
#include <sstream>
#include <vector>

namespace {

/*!
  \brief Check sparse self-combination observes every source coefficient
    before erasure.
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000298
*/
struct Zero_Product {
  /*!
    \brief Check sparse self-combination observes every source coefficient
      before erasure.
    \param x First source entry value in the independent comparison.
    @verifies PPL-SPEC-000297
    @verifies PPL-SPEC-000298
  */
  void
  operator()(Coefficient& x) const {
    x = 0;
  }
};

/*!
  \brief Check sparse self-combination observes every source coefficient
    before erasure.
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000298
*/
struct Product {
  /*!
    \brief Check sparse self-combination observes every source coefficient
      before erasure.
    \param x First source entry value in the independent comparison.
    \param y Second source entry value in the independent comparison.
    @verifies PPL-SPEC-000297
    @verifies PPL-SPEC-000298
  */
  void
  operator()(Coefficient& x, Coefficient_traits::const_reference y) const {
    x *= y;
  }
};

/*!
  \brief Check sparse self-combination observes every source coefficient
    before erasure.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param row Row compared with independently specified coefficient values.
  \param values Independent ordered collection of reference values.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000298
*/
template <typename Row>
bool
row_matches(const Row& row, const std::array<int, 7>& values) {
  if (!row.OK() || row.size() != values.size()) {
    return false;
  }
  for (dimension_type i = 0; i < values.size(); ++i) {
    if (row[i] != values[i]) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check sparse self-combination observes every source coefficient
    before erasure.
  \tparam Row Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000298
*/
template <typename Row>
bool
self_product() {
  const std::array<int, 7> input = {{0, -3, 0, 4, 0, -2, 0}};
  Row x(input.size());
  for (dimension_type i = 0; i < input.size(); ++i) {
    if (input[i] != 0) {
      x[i] = input[i];
    }
  }
  const Row saved(x);
  // g(x,y)=x*y leaves zero x unchanged. f(x)=0 is g(x,0).
  // The alias case squares each original coefficient; all values fit even
  // the smallest supported bounded coefficient configuration.
  x.combine_needs_first(x, Zero_Product(), Product());
  if (!row_matches(x, {{0, 9, 0, 16, 0, 4, 0}}) ||
      !row_matches(saved, input)) {
    return false;
  }
  Row y(input.size());
  y[0] = 8;
  y[3] = -2;
  y[4] = 7;
  y[6] = 3;
  x.combine_needs_first(y, Zero_Product(), Product());
  return row_matches(x, {{0, 0, 0, -32, 0, 0, 0}}) &&
         row_matches(y, {{8, 0, 0, -2, 7, 0, 3}}) &&
         row_matches(saved, input);
}

/*!
  \brief Check sparse self-combination observes every source coefficient
    before erasure.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000298
*/
bool
sparse_self_products_preserve_literal_squares_before_disjoint_cancellation() {
  return self_product<Dense_Row>() && self_product<Sparse_Row>();
}

/*!
  \brief Check truncated bound-matrix records and exact fresh replacement.
  @verifies PPL-SPEC-000762
*/
using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  \brief Check truncated bound-matrix records and exact fresh replacement.
  @verifies PPL-SPEC-000762
*/
using DB = DB_Matrix<Number>;
/*!
  \brief Check truncated bound-matrix records and exact fresh replacement.
  @verifies PPL-SPEC-000762
*/
using OR = OR_Matrix<Number>;

/*!
  \brief Check truncated bound-matrix records and exact fresh replacement.
  \param x First source entry value in the independent comparison.
  \param values Independent ordered collection of reference values.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000762
*/
bool
db_matches(const DB& x, const std::vector<std::vector<int>>& values) {
  if (!x.OK() || x.num_rows() != values.size()) {
    return false;
  }
  for (dimension_type i = 0; i < values.size(); ++i) {
    if (x[i].size() != values.size()) {
      return false;
    }
    for (dimension_type j = 0; j < values.size(); ++j) {
      if (x[i][j] != values[i][j]) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check truncated bound-matrix records and exact fresh replacement.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000762
*/
bool
truncated_db_data_is_rejected_before_fresh_owned_replacement() {
  const std::vector<std::vector<int>> values = {{2, -3}, {5, -7}};
  DB source(2);
  for (dimension_type i = 0; i < 2; ++i) {
    for (dimension_type j = 0; j < 2; ++j) {
      assign_r(source[i][j], values[i][j], ROUND_NOT_NEEDED);
    }
  }
  std::ostringstream dump;
  source.ascii_dump(dump);
  // The declared 2x2 body has only three coefficients. The rejected receiver
  // is only destroyed; no payload, invariant or recovery promise is assumed.
  {
    DB rejected(3);
    std::istringstream incomplete("2\n2 -3\n5\n");
    if (rejected.ascii_load(incomplete)) {
      return false;
    }
  }
  DB fresh(1);
  std::istringstream valid(dump.str());
  if (!fresh.ascii_load(valid) || !db_matches(fresh, values) ||
      fresh != source) {
    return false;
  }
  const DB different_dimension(1);
  if (fresh == different_dimension || different_dimension == fresh) {
    return false;
  }
  assign_r(fresh[1][1], 11, ROUND_NOT_NEEDED);
  return db_matches(fresh, {{2, -3}, {5, 11}}) &&
         db_matches(source, values) && fresh != source;
}

/*!
  \brief Check octagonal discarding resize does not retain stale cell values.
  @verifies PPL-SPEC-000789
*/
using OR_Table = std::vector<std::vector<int>>;

/*!
  \brief Check octagonal discarding resize does not retain stale cell values.
  \param x First source entry value in the independent comparison.
  \param values Independent ordered collection of reference values.
  @verifies PPL-SPEC-000789
*/
void
fill_or(OR& x, const OR_Table& values) {
  for (dimension_type i = 0; i < values.size(); ++i) {
    const auto row = x[i];
    for (dimension_type j = 0; j < values[i].size(); ++j) {
      assign_r(row[j], values[i][j], ROUND_NOT_NEEDED);
    }
  }
}

/*!
  \brief Check octagonal discarding resize does not retain stale cell values.
  \param x First source entry value in the independent comparison.
  \param dimension Ambient dimension of the independent geometric model.
  \param values Independent ordered collection of reference values.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000789
*/
bool
or_matches(const OR& x, dimension_type dimension, const OR_Table& values) {
  if (!x.OK() || x.space_dimension() != dimension ||
      x.num_rows() != values.size()) {
    return false;
  }
  for (dimension_type i = 0; i < values.size(); ++i) {
    const auto row = x[i];
    if (values[i].size() != 2 * (i / 2 + 1)) {
      return false;
    }
    for (dimension_type j = 0; j < values[i].size(); ++j) {
      if (row[j] != values[i][j]) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check octagonal discarding resize does not retain stale cell values.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000789
*/
bool
discarded_octagonal_cells_are_refilled_after_shrink_and_regrowth() {
  const OR_Table three = {{2, -3},
                          {5, -7},
                          {11, -13, 17, -19},
                          {23, -29, 31, -37},
                          {41, -43, 47, -53, 59, -61},
                          {67, -71, 73, -79, 83, -89}};
  const OR_Table one = {{-2, 3}, {-5, 7}};
  const OR_Table two = {
    {-11, 13}, {-17, 19}, {-23, 29, -31, 37}, {-41, 43, -47, 53}};
  OR x(3);
  fill_or(x, three);
  const OR saved(x);
  x.resize_no_copy(1);
  if (x.space_dimension() != 1 || x.num_rows() != 2 || !x.OK()) {
    return false;
  }
  // No discarded coefficient is observed. Every live cell is assigned anew.
  fill_or(x, one);
  if (!or_matches(x, 1, one) || !or_matches(saved, 3, three)) {
    return false;
  }
  x.resize_no_copy(2);
  fill_or(x, two);
  if (!or_matches(x, 2, two) || !or_matches(saved, 3, three)) {
    return false;
  }
  x.resize_no_copy(0);
  if (!x.OK() || x.space_dimension() != 0 || x.num_rows() != 0) {
    return false;
  }
  x.resize_no_copy(1);
  fill_or(x, one);
  return or_matches(x, 1, one) && or_matches(saved, 3, three);
}

/*!
  \brief Check constraint rows remain paired with their literal saturation
    columns.
  @verifies PPL-SPEC-000428
*/
const Variable A(0);
/*!
  \brief Check constraint rows remain paired with their literal saturation
    columns.
  @verifies PPL-SPEC-000428
*/
const Variable B(1);
/*!
  \brief Check constraint rows remain paired with their literal saturation
    columns.
  @verifies PPL-SPEC-000428
*/
const Variable C(2);

/*!
  \brief Check constraint rows remain paired with their literal saturation
    columns.
  \param row Row compared with independently specified coefficient values.
  \param rep Storage representation selected by the control.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000428
*/
Constraint
con(const Constraint& row, Representation rep) {
  Constraint result(row, rep);
  result.set_space_dimension(3);
  return result;
}

/*!
  \brief Check constraint rows remain paired with their literal saturation
    columns.
  \param a First exact input of the independent arithmetic model.
  \param b Second exact input of the independent arithmetic model.
  \param denominator Source divisor in the independent quotient comparison.
  \param rep Storage representation selected by the control.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000428
*/
Generator
pt(int a, int b, int denominator, Representation rep) {
  Linear_Expression e(Coefficient_zero(), rep);
  e.set_space_dimension(3);
  e.set_coefficient(A, a);
  e.set_coefficient(B, b);
  return point(e, denominator, rep);
}

/*!
  \brief Check constraint rows remain paired with their literal saturation
    columns.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param rows Literal rows defining the independent matrix or system.
  \param processed Number or classification of processed rows.
  \param pending Number or classification of pending rows.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000428
*/
template <typename Row>
bool
partition_matches(const Linear_System<Row>& rows, std::vector<Row> processed,
                  std::vector<Row> pending) {
  if (!rows.OK() || rows.first_pending_row() != processed.size() ||
      rows.num_rows() != processed.size() + pending.size()) {
    return false;
  }
  for (dimension_type i = 0; i < rows.num_rows(); ++i) {
    auto& expected = i < rows.first_pending_row() ? processed : pending;
    bool found = false;
    for (auto j = expected.begin(); j != expected.end(); ++j) {
      if (rows[i].type() == j->type() && rows[i].is_equal_to(*j)) {
        expected.erase(j);
        found = true;
        break;
      }
    }
    if (!found) {
      return false;
    }
  }
  return processed.empty() && pending.empty();
}

/*!
  \brief Check constraint rows remain paired with their literal saturation
    columns.
  \param row Row compared with independently specified coefficient values.
  \param wanted Independently expected result or classification.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000428
*/
bool
bits_equal(const Bit_Row& row, std::initializer_list<bool> wanted) {
  dimension_type i = 0;
  for (bool bit : wanted) {
    if (row[i++] != bit) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check constraint rows remain paired with their literal saturation
    columns.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000428
*/
bool
constraints_keep_literal_saturation_columns_and_pending_cuts() {
  for (Representation rep : {DENSE, SPARSE}) {
    const Constraint a = con(A >= 0, rep), b = con(B >= 0, rep);
    const Constraint sum = con(A + B >= 0, rep);
    const Constraint c = con(C >= 0, rep), cap = con(A <= 2, rep);
    for (bool more_duplicates : {false, true}) {
      Linear_System<Constraint> rows(NECESSARILY_CLOSED, 3, rep);
      const std::vector<Constraint> input =
        more_duplicates ? std::vector<Constraint>{b, b, a, a, sum}
                        : std::vector<Constraint>{b, a, b, sum};
      Bit_Matrix sat(input.size(), 3);
      for (dimension_type i = 0; i < input.size(); ++i) {
        rows.insert(input[i]);
        // Columns are the literal points (0,0,0), (1,0,0), (0,1,0).
        // A set bit denotes a nonzero scalar product, not saturation.
        if (input[i].is_equal_to(a) || input[i].is_equal_to(sum)) {
          sat[i].set(1);
        }
        if (input[i].is_equal_to(b) || input[i].is_equal_to(sum)) {
          sat[i].set(2);
        }
      }
      rows.insert_pending(c);
      if (!more_duplicates) {
        rows.insert_pending(cap);
      }
      rows.sort_and_remove_with_sat(sat);
      if (!partition_matches(rows, {a, b, sum},
                             more_duplicates
                               ? std::vector<Constraint>{c}
                               : std::vector<Constraint>{c, cap}) ||
          !rows.is_sorted() || sat.num_rows() != 3 ||
          sat.num_columns() != 3 || !sat.OK()) {
        return false;
      }
      for (dimension_type i = 0; i < rows.first_pending_row(); ++i) {
        const bool aa = rows[i].is_equal_to(a);
        const bool bb = rows[i].is_equal_to(b);
        if (!bits_equal(sat[i], {false, aa || !bb, bb || !aa})) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check rational generator rows retain their literal facet-bit
    associations.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000428
*/
bool
rational_points_keep_literal_facet_bits_and_pending_directions() {
  for (Representation rep : {DENSE, SPARSE}) {
    const Generator origin = pt(0, 0, 1, rep);
    const Generator half_a = pt(1, 0, 2, rep);
    const Generator two_b = pt(0, 2, 1, rep);
    const std::vector<Generator> input = {origin, half_a, origin, two_b,
                                          origin};
    const Generator pending_point = pt(3, 1, 1, rep);
    Linear_Expression direction(A, rep);
    direction.set_space_dimension(3);
    const Generator pending_ray = ray(direction, rep);
    Linear_System<Generator> rows(NECESSARILY_CLOSED, 3, rep);
    Bit_Matrix sat(input.size(), 3);
    for (dimension_type i = 0; i < input.size(); ++i) {
      rows.insert(input[i]);
      // Columns are A>=0, B>=0, and 4-A-B>=0. All listed points
      // satisfy these cuts; the third scalar product is always positive.
      sat[i].set(2);
      if (input[i].is_equal_to(half_a)) {
        sat[i].set(0);
      }
      if (input[i].is_equal_to(two_b)) {
        sat[i].set(1);
      }
    }
    rows.insert_pending(pending_point);
    rows.insert_pending(pending_ray);
    rows.sort_and_remove_with_sat(sat);
    if (!partition_matches(rows, {origin, half_a, two_b},
                           {pending_point, pending_ray}) ||
        !rows.is_sorted() || !sat.OK() || sat.num_rows() != 3 ||
        sat.num_columns() != 3) {
      return false;
    }
    for (dimension_type i = 0; i < rows.first_pending_row(); ++i) {
      if (!bits_equal(sat[i], {rows[i].is_equal_to(half_a),
                               rows[i].is_equal_to(two_b), true})) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(
  sparse_self_products_preserve_literal_squares_before_disjoint_cancellation);
DO_TEST(truncated_db_data_is_rejected_before_fresh_owned_replacement);
DO_TEST(discarded_octagonal_cells_are_refilled_after_shrink_and_regrowth);
DO_TEST(constraints_keep_literal_saturation_columns_and_pending_cuts);
DO_TEST(rational_points_keep_literal_facet_bits_and_pending_directions);
END_MAIN

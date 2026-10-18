/* Test public raw-matrix distances with exact owned coefficient models.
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
site: http://bugseng.com/products/ppl/ . */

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

using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
using DB = DB_Matrix<Number>;
using OR = OR_Matrix<Number>;

Number& cell(DB& matrix, dimension_type index) { return matrix[index/2][index%2]; }
Number& cell(OR& matrix, dimension_type index) { return *(matrix.element_begin() + index); }

template <typename Matrix>
bool
invoke(unsigned metric, Number& result, const Matrix& x, const Matrix& y,
       Rounding_Dir direction) {
  Number temporary0, temporary1, temporary2;
  if (metric == 0)
    return rectilinear_distance_assign(result, x, y, direction,
                                      temporary0, temporary1, temporary2);
  if (metric == 1)
    return euclidean_distance_assign(result, x, y, direction,
                                    temporary0, temporary1, temporary2);
  return l_infinity_distance_assign(result, x, y, direction,
                                   temporary0, temporary1, temporary2);
}

template <typename Matrix>
bool
exact_metrics(const Matrix& x, const Matrix& y,
              const std::array<int, 3>& expected) {
  const Matrix saved_x(x), saved_y(y);
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    for (unsigned metric = 0; metric != expected.size(); ++metric) {
      Number forward, backward;
      if (!invoke(metric, forward, x, y, direction)
          || !invoke(metric, backward, y, x, direction)
          || forward != expected[metric] || backward != expected[metric])
        return false;
    }
  }
  return x.OK() && y.OK() && x == saved_x && y == saved_y;
}

template <typename Matrix>
bool
infinite_metrics(const Matrix& x, const Matrix& y) {
  const Matrix saved_x(x), saved_y(y);
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    for (unsigned metric = 0; metric != 3; ++metric) {
      Number forward, backward;
      if (!invoke(metric, forward, x, y, direction)
          || !invoke(metric, backward, y, x, direction)
          || !is_plus_infinity(forward) || !is_plus_infinity(backward))
        return false;
    }
  }
  return x.OK() && y.OK() && x == saved_x && y == saved_y;
}

bool
db_finite_norms_preserve_independent_copy_histories() {
  DB x(2), y(2);
  const std::array<int, 4> left = {{-2, 5, 1, -7}};
  const std::array<int, 4> right = {{1, 1, 1, -7}};
  for (dimension_type i = 0; i != left.size(); ++i) {
    assign_r(cell(x, i), left[i], ROUND_NOT_NEEDED);
    assign_r(cell(y, i), right[i], ROUND_NOT_NEEDED);
  }
  const DB old_y(y);
  if (!exact_metrics(x, y, {{7, 5, 4}}))
    return false;
  assign_r(cell(y, 3), 5, ROUND_NOT_NEEDED);
  // Absolute differences3,4,0,12: sum19, sum of squares169, max12.
  return exact_metrics(x, y, {{19, 13, 12}})
    && exact_metrics(x, old_y, {{7, 5, 4}});
}

bool
or_finite_norms_preserve_independent_copy_histories() {
  OR x(2), y(2);
  const std::array<int, 12> left = {{-2, 5, 1, -7, 2, -3, 4, -5, 6, -7, 8, -9}};
  const std::array<int, 12> right = {{1, 1, 1, -7, 2, -3, 4, -5, 6, -7, 8, -9}};
  for (dimension_type i = 0; i != left.size(); ++i) {
    assign_r(cell(x, i), left[i], ROUND_NOT_NEEDED);
    assign_r(cell(y, i), right[i], ROUND_NOT_NEEDED);
  }
  const OR old_y(y);
  if (!exact_metrics(x, y, {{7, 5, 4}}))
    return false;
  assign_r(cell(y, 11), 3, ROUND_NOT_NEEDED);
  return exact_metrics(x, y, {{19, 13, 12}})
    && exact_metrics(x, old_y, {{7, 5, 4}});
}

template <typename Matrix>
bool
shared_infinities() {
  Matrix x(2), y(2);
  if (!exact_metrics(x, y, {{0, 0, 0}}))
    return false;
  assign_r(cell(x, 0), 0, ROUND_NOT_NEEDED);
  assign_r(cell(y, 0), 3, ROUND_NOT_NEEDED);
  assign_r(cell(x, 1), 0, ROUND_NOT_NEEDED);
  assign_r(cell(y, 1), 4, ROUND_NOT_NEEDED);
  // Equal +infinity entries contribute zero under the matrix metric convention.
  return exact_metrics(x, y, {{7, 5, 4}});
}

bool db_shared_infinities_do_not_hide_finite_differences() { return shared_infinities<DB>(); }
bool or_shared_infinities_do_not_hide_finite_differences() { return shared_infinities<OR>(); }

template <typename Matrix>
bool
infinite_disagreement() {
  Matrix x(2), y(2);
  assign_r(cell(y, 0), -7, ROUND_NOT_NEEDED);
  return infinite_metrics(x, y);
}

bool db_one_sided_infinity_has_infinite_distance() { return infinite_disagreement<DB>(); }
bool or_one_sided_infinity_has_infinite_distance() { return infinite_disagreement<OR>(); }

template <typename Matrix>
bool
empty_and_undefined() {
  const Matrix empty(0);
  Matrix one(1), two(2);
  if (!exact_metrics(empty, empty, {{0, 0, 0}}))
    return false;
  const Matrix saved_one(one), saved_two(two);
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    for (unsigned metric = 0; metric != 3; ++metric) {
      Number result;
      if (invoke(metric, result, one, two, direction))
        return false;
      // False promises no useful payload. Recover through a successful call.
      if (!invoke(metric, result, empty, empty, direction) || result != 0)
        return false;
    }
  }
  return one.OK() && two.OK() && one == saved_one && two == saved_two;
}

bool db_empty_and_dimension_rejection_allow_fresh_recovery() { return empty_and_undefined<DB>(); }
bool or_empty_and_dimension_rejection_allow_fresh_recovery() { return empty_and_undefined<OR>(); }

// A failed load is only destroyed; no general strong failure guarantee is
// assumed. A separate fresh load establishes recovery and exact token framing.
bool or_matrix_rejects_missing_or_nonnumeric_dimension_tokens() {
  for (const char* text : {"", " \t\n", "dimension", " \nnot-a-dimension"}) {
    OR target(2);
    std::istringstream input(text);
    if (target.ascii_load(input))
      return false;
  }
  return true;
}

const std::array<int, 12> literal_or_cells = {{
  -2, 5, 1, -7, 2, -3, 4, -5, 6, -7, 8, -9
}};

std::string literal_or_dump(std::size_t cells) {
  std::ostringstream text;
  text << "2\n";
  for (std::size_t i = 0; i != cells; ++i)
    text << literal_or_cells.at(i) << ' ';
  return text.str();
}

bool or_matrix_rejects_all_truncated_literal_payload_prefixes() {
  for (std::size_t count = 0; count != literal_or_cells.size(); ++count) {
    OR target(1);
    std::istringstream input(literal_or_dump(count));
    if (target.ascii_load(input))
      return false;
  }
  OR fresh(0);
  std::istringstream complete(literal_or_dump(literal_or_cells.size()));
  if (!fresh.ascii_load(complete) || !fresh.OK() || fresh.space_dimension() != 2)
    return false;
  for (dimension_type i = 0; i != literal_or_cells.size(); ++i)
    if (cell(fresh, i) != literal_or_cells.at(i))
      return false;
  return true;
}

bool or_matrix_concatenated_dumps_preserve_the_following_frame_token() {
  OR empty(3), populated(0);
  std::istringstream input("0\n" + literal_or_dump(literal_or_cells.size())
                          + " FRAME");
  if (!empty.ascii_load(input) || !empty.OK() || empty.space_dimension() != 0
      || !populated.ascii_load(input) || !populated.OK()
      || populated.space_dimension() != 2)
    return false;
  for (dimension_type i = 0; i != literal_or_cells.size(); ++i)
    if (cell(populated, i) != literal_or_cells.at(i))
      return false;
  std::string frame;
  return bool(input >> frame) && frame == "FRAME";
}

} // namespace

BEGIN_MAIN
  DO_TEST(db_finite_norms_preserve_independent_copy_histories);
  DO_TEST(or_finite_norms_preserve_independent_copy_histories);
  DO_TEST(db_shared_infinities_do_not_hide_finite_differences);
  DO_TEST(or_shared_infinities_do_not_hide_finite_differences);
  DO_TEST(db_one_sided_infinity_has_infinite_distance);
  DO_TEST(or_one_sided_infinity_has_infinite_distance);
  DO_TEST(db_empty_and_dimension_rejection_allow_fresh_recovery);
  DO_TEST(or_empty_and_dimension_rejection_allow_fresh_recovery);
  DO_TEST(or_matrix_rejects_missing_or_nonnumeric_dimension_tokens);
  DO_TEST(or_matrix_rejects_all_truncated_literal_payload_prefixes);
  DO_TEST(or_matrix_concatenated_dumps_preserve_the_following_frame_token);
END_MAIN

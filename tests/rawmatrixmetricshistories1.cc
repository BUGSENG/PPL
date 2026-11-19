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
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include "DB_Matrix_defs.hh"
#include "DB_Matrix_inlines.hh"
#include "DB_Matrix_templates.hh"
#include "OR_Matrix_defs.hh"
#include "OR_Matrix_inlines.hh"
#include "OR_Matrix_templates.hh"
#include <array>
#include <cfenv>
#include <sstream>
#include <limits>
#include <string>

namespace {

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000777
  @verifies PPL-SPEC-000791
  @verifies PPL-SPEC-000792
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
*/
using DB = DB_Matrix<Number>;
/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000777
  @verifies PPL-SPEC-000791
  @verifies PPL-SPEC-000792
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
*/
using OR = OR_Matrix<Number>;

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
*/
Number&
cell(DB& matrix, dimension_type index) {
  return matrix[index / 2][index % 2];
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000791
  @verifies PPL-SPEC-000792
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
*/
Number&
cell(OR& matrix, dimension_type index) {
  return *(matrix.element_begin() + index);
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
template <typename Matrix>
bool
invoke(unsigned metric, Number& result, const Matrix& x, const Matrix& y,
       Rounding_Dir direction) {
  Number temporary0, temporary1, temporary2;
  if (metric == 0) {
    return rectilinear_distance_assign(result, x, y, direction, temporary0,
                                       temporary1, temporary2);
  }
  if (metric == 1) {
    return euclidean_distance_assign(result, x, y, direction, temporary0,
                                     temporary1, temporary2);
  }
  return l_infinity_distance_assign(result, x, y, direction, temporary0,
                                    temporary1, temporary2);
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
template <typename Matrix>
bool
exact_metrics(const Matrix& x, const Matrix& y,
              const std::array<int, 3>& expected) {
  const Matrix saved_x(x), saved_y(y);
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    for (unsigned metric = 0; metric != expected.size(); ++metric) {
      Number forward, backward;
      if (!invoke(metric, forward, x, y, direction) ||
          !invoke(metric, backward, y, x, direction) ||
          forward != expected[metric] || backward != expected[metric]) {
        return false;
      }
    }
  }
  return x.OK() && y.OK() && x == saved_x && y == saved_y;
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
*/
template <typename Matrix>
bool
infinite_metrics(const Matrix& x, const Matrix& y) {
  const Matrix saved_x(x), saved_y(y);
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    for (unsigned metric = 0; metric != 3; ++metric) {
      Number forward, backward;
      if (!invoke(metric, forward, x, y, direction) ||
          !invoke(metric, backward, y, x, direction) ||
          !is_plus_infinity(forward) || !is_plus_infinity(backward)) {
        return false;
      }
    }
  }
  return x.OK() && y.OK() && x == saved_x && y == saved_y;
}

/*! @verifies PPL-SPEC-000767 Checks independent literal array metrics or the
   selected matrix validity condition.
    @verifies PPL-SPEC-000768
    @verifies PPL-SPEC-000769
*/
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
  if (!exact_metrics(x, y, {{7, 5, 4}})) {
    return false;
  }
  assign_r(cell(y, 3), 5, ROUND_NOT_NEEDED);
  // Absolute differences3,4,0,12: sum19, sum of squares169, max12.
  return exact_metrics(x, y, {{19, 13, 12}}) &&
         exact_metrics(x, old_y, {{7, 5, 4}});
}

/*! @verifies PPL-SPEC-000796 Checks independent physical-entry values,
   complete mathematical frames or the selected metric domain.
    @verifies PPL-SPEC-000797
    @verifies PPL-SPEC-000798
*/
bool
or_finite_norms_preserve_independent_copy_histories() {
  OR x(2), y(2);
  const std::array<int, 12> left = {
    {-2, 5, 1, -7, 2, -3, 4, -5, 6, -7, 8, -9}};
  const std::array<int, 12> right = {
    {1, 1, 1, -7, 2, -3, 4, -5, 6, -7, 8, -9}};
  for (dimension_type i = 0; i != left.size(); ++i) {
    assign_r(cell(x, i), left[i], ROUND_NOT_NEEDED);
    assign_r(cell(y, i), right[i], ROUND_NOT_NEEDED);
  }
  const OR old_y(y);
  if (!exact_metrics(x, y, {{7, 5, 4}})) {
    return false;
  }
  assign_r(cell(y, 11), 3, ROUND_NOT_NEEDED);
  return exact_metrics(x, y, {{19, 13, 12}}) &&
         exact_metrics(x, old_y, {{7, 5, 4}});
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
*/
template <typename Matrix>
bool
shared_infinities() {
  Matrix x(2), y(2);
  if (!exact_metrics(x, y, {{0, 0, 0}})) {
    return false;
  }
  assign_r(cell(x, 0), 0, ROUND_NOT_NEEDED);
  assign_r(cell(y, 0), 3, ROUND_NOT_NEEDED);
  assign_r(cell(x, 1), 0, ROUND_NOT_NEEDED);
  assign_r(cell(y, 1), 4, ROUND_NOT_NEEDED);
  // Equal +infinity entries contribute zero under the matrix metric
  // convention.
  return exact_metrics(x, y, {{7, 5, 4}});
}

/*! @verifies PPL-SPEC-000767 Checks independent literal array metrics or the
   selected matrix validity condition.
    @verifies PPL-SPEC-000768
    @verifies PPL-SPEC-000769
*/
bool
db_shared_infinities_do_not_hide_finite_differences() {
  return shared_infinities<DB>();
}

/*! @verifies PPL-SPEC-000796 Checks independent physical-entry values,
   complete mathematical frames or the selected metric domain.
    @verifies PPL-SPEC-000797
    @verifies PPL-SPEC-000798
*/
bool
or_shared_infinities_do_not_hide_finite_differences() {
  return shared_infinities<OR>();
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
*/
template <typename Matrix>
bool
infinite_disagreement() {
  Matrix x(2), y(2);
  assign_r(cell(y, 0), -7, ROUND_NOT_NEEDED);
  return infinite_metrics(x, y);
}

/*! @verifies PPL-SPEC-000767 Checks independent literal array metrics or the
   selected matrix validity condition.
    @verifies PPL-SPEC-000768
    @verifies PPL-SPEC-000769
*/
bool
db_one_sided_infinity_has_infinite_distance() {
  return infinite_disagreement<DB>();
}

/*! @verifies PPL-SPEC-000796 Checks independent physical-entry values,
   complete mathematical frames or the selected metric domain.
    @verifies PPL-SPEC-000797
    @verifies PPL-SPEC-000798
*/
bool
or_one_sided_infinity_has_infinite_distance() {
  return infinite_disagreement<OR>();
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
template <typename Matrix>
bool
empty_and_undefined() {
  const Matrix empty(0);
  Matrix one(1), two(2);
  if (!exact_metrics(empty, empty, {{0, 0, 0}})) {
    return false;
  }
  const Matrix saved_one(one), saved_two(two);
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    for (unsigned metric = 0; metric != 3; ++metric) {
      Number result;
      if (invoke(metric, result, one, two, direction)) {
        return false;
      }
      // False promises no useful payload. Recover through a successful call.
      if (!invoke(metric, result, empty, empty, direction) || result != 0) {
        return false;
      }
    }
  }
  return one.OK() && two.OK() && one == saved_one && two == saved_two;
}

/*! @verifies PPL-SPEC-000767 Checks independent literal array metrics or the
   selected matrix validity condition.
    @verifies PPL-SPEC-000768
    @verifies PPL-SPEC-000769
    @verifies PPL-SPEC-000770
*/
bool
db_empty_and_dimension_rejection_allow_fresh_recovery() {
  return empty_and_undefined<DB>();
}

/*! @verifies PPL-SPEC-000796 Checks independent physical-entry values,
   complete mathematical frames or the selected metric domain.
    @verifies PPL-SPEC-000797
    @verifies PPL-SPEC-000798
    @verifies PPL-SPEC-000799
*/
bool
or_empty_and_dimension_rejection_allow_fresh_recovery() {
  return empty_and_undefined<OR>();
}

// A failed load is only destroyed; no general strong failure guarantee is
// assumed. A separate fresh load establishes recovery and exact token
// framing.
/*! @verifies PPL-SPEC-000792 Checks independent physical-entry values,
 * complete mathematical frames or the selected metric domain.
 */
bool
or_matrix_rejects_missing_or_nonnumeric_dimension_tokens() {
  for (const char* text : {"", " \t\n", "dimension", " \nnot-a-dimension"}) {
    OR target(2);
    std::istringstream input(text);
    if (target.ascii_load(input)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000791
  @verifies PPL-SPEC-000792
*/
const std::array<int, 12> literal_or_cells = {
  {-2, 5, 1, -7, 2, -3, 4, -5, 6, -7, 8, -9}};

/*!
  @verifies PPL-SPEC-000791
  @verifies PPL-SPEC-000792
*/
std::string
literal_or_dump(std::size_t cells) {
  std::ostringstream text;
  text << "2\n";
  for (std::size_t i = 0; i != cells; ++i) {
    text << literal_or_cells.at(i) << ' ';
  }
  return text.str();
}

/*! @verifies PPL-SPEC-000792 Checks independent physical-entry values,
 * complete mathematical frames or the selected metric domain.
 */
bool
or_matrix_rejects_all_truncated_literal_payload_prefixes() {
  for (std::size_t count = 0; count != literal_or_cells.size(); ++count) {
    OR target(1);
    std::istringstream input(literal_or_dump(count));
    if (target.ascii_load(input)) {
      return false;
    }
  }
  OR fresh(0);
  std::istringstream complete(literal_or_dump(literal_or_cells.size()));
  if (!fresh.ascii_load(complete) || !fresh.OK() ||
      fresh.space_dimension() != 2) {
    return false;
  }
  for (dimension_type i = 0; i != literal_or_cells.size(); ++i) {
    if (cell(fresh, i) != literal_or_cells.at(i)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000791 Checks independent physical-entry values,
   complete mathematical frames or the selected metric domain.
    @verifies PPL-SPEC-000792
*/
bool
or_matrix_concatenated_dumps_preserve_the_following_frame_token() {
  OR empty(3), populated(0);
  std::istringstream input("0\n" + literal_or_dump(literal_or_cells.size()) +
                           " FRAME");
  if (!empty.ascii_load(input) || !empty.OK() ||
      empty.space_dimension() != 0 || !populated.ascii_load(input) ||
      !populated.OK() || populated.space_dimension() != 2) {
    return false;
  }
  for (dimension_type i = 0; i != literal_or_cells.size(); ++i) {
    if (cell(populated, i) != literal_or_cells.at(i)) {
      return false;
    }
  }
  std::string frame;
  return bool(input >> frame) && frame == "FRAME";
}

// A NaN is a valid object of each Extended_Number_Policy coefficient type,
// but the DB/OR container invariant excludes it. Exercise only the checker
// while that invariant is false, then restore a finite literal before any
// comparison, copy, metric or other matrix operation. Use only backends
// whose public NaN assignment reports a representable result. The mpq backend
// additionally sets V_UNREPRESENTABLE; do not inspect a failed payload here.
/*!
  @verifies PPL-SPEC-000765
  @verifies PPL-SPEC-000795
*/
template <typename Predicate>
bool
container_nan_is_rejected_with_expected_diagnostic(Predicate predicate) {
  std::ostringstream diagnostic;
  bool accepted;
  {
    struct Restore_Stream {
      std::streambuf* previous;

      ~Restore_Stream() {
        std::cerr.rdbuf(previous);
      }
    } restore = {std::cerr.rdbuf(diagnostic.rdbuf())};

    accepted = predicate();
  }
#ifndef PPL_NDEBUG
  const bool diagnostic_matches =
    diagnostic.str() == "Not-a-number found in DB_Row.\n";
#else  // defined(PPL_NDEBUG)
  const bool diagnostic_matches = diagnostic.str().empty();
#endif // defined(PPL_NDEBUG)
  if (accepted || !diagnostic_matches) {
    nout << "NaN container checker: accepted=" << accepted
         << "; diagnostic=" << diagnostic.str() << '\n';
  }
  return !accepted && diagnostic_matches;
}

/*!
  \brief All finite fixtures below fit exactly in every tested scalar type.
    Use same-type copies so their exact status does not depend on debug-only
    ROUND_NOT_NEEDED conversion checks.
  \tparam T Scalar or control type selected for this verification family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000659
*/
template <typename T>
bool
db_row_nan_rejection_and_restoration() {
  using Value = Checked_Number<T, Extended_Number_Policy>;
  DB_Row<Value> row(4, 7);
  for (dimension_type i = 0; i != 4; ++i) {
    if (assign_r(row[i], T(2 + static_cast<int>(i)), ROUND_NOT_NEEDED) !=
        V_EQ) {
      return false;
    }
  }
  if (!row.OK(4, 7)) {
    return false;
  }
  for (dimension_type i = 0; i != 4; ++i) {
    if (assign_r(row[i], NOT_A_NUMBER, ROUND_IGNORE) != V_NAN ||
        !row[i].OK() || !is_not_a_number(row[i])) {
      return false;
    }
    const bool rejected =
      container_nan_is_rejected_with_expected_diagnostic([&row]() {
        return row.OK(4, 7);
      });
    // Successful overwrite precedes every subsequent row operation.
    if (assign_r(row[i], T(2 + static_cast<int>(i)), ROUND_NOT_NEEDED) !=
          V_EQ ||
        !rejected || !row.OK(4, 7)) {
      return false;
    }
    for (dimension_type j = 0; j != 4; ++j) {
      if (row[j] != 2 + static_cast<int>(j)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check bound-row validity rejects NaN payloads and admits finite
    restoration.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000659
*/
bool
db_row_checker_rejects_policy_valid_nan_in_each_coefficient() {
  bool ok = db_row_nan_rejection_and_restoration<int>() &&
            db_row_nan_rejection_and_restoration<mpz_class>();
#if PPL_SUPPORTED_FLOAT
  ok = db_row_nan_rejection_and_restoration<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = db_row_nan_rejection_and_restoration<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

/*!
  @verifies PPL-SPEC-000765
*/
template <typename T>
bool
db_matrix_nan_rejection_and_restoration() {
  using Value = Checked_Number<T, Extended_Number_Policy>;
  DB_Matrix<Value> matrix(3);
  for (dimension_type i = 0; i != 3; ++i) {
    for (dimension_type j = 0; j != 3; ++j) {
      if (assign_r(matrix[i][j], T(static_cast<int>(3 * i + j) - 4),
                   ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
    }
  }
  const DB_Matrix<Value> original(matrix);
  for (dimension_type i = 0; i != 3; ++i) {
    for (dimension_type j = 0; j != 3; ++j) {
      if (assign_r(matrix[i][j], NOT_A_NUMBER, ROUND_IGNORE) != V_NAN ||
          !matrix[i][j].OK() || !is_not_a_number(matrix[i][j])) {
        return false;
      }
      const bool rejected =
        container_nan_is_rejected_with_expected_diagnostic([&matrix]() {
          return matrix.OK();
        });
      if (assign_r(matrix[i][j], T(static_cast<int>(3 * i + j) - 4),
                   ROUND_NOT_NEEDED) != V_EQ ||
          !rejected || !matrix.OK() || matrix != original) {
        return false;
      }
      for (dimension_type row = 0; row != 3; ++row) {
        for (dimension_type column = 0; column != 3; ++column) {
          if (matrix[row][column] != static_cast<int>(3 * row + column) - 4) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000765 Checks independent literal array metrics or the
 * selected matrix validity condition.
 */
bool
db_matrix_checker_propagates_nan_rejection_from_every_row() {
  bool ok = db_matrix_nan_rejection_and_restoration<int>() &&
            db_matrix_nan_rejection_and_restoration<mpz_class>();
#if PPL_SUPPORTED_FLOAT
  ok = db_matrix_nan_rejection_and_restoration<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = db_matrix_nan_rejection_and_restoration<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

/*!
  @verifies PPL-SPEC-000795
*/
template <typename T>
bool
or_matrix_nan_rejection_and_restoration() {
  using Value = Checked_Number<T, Extended_Number_Policy>;
  OR_Matrix<Value> matrix(2);
  // The 2D pseudo-triangular representation owns 2*2*(2+1) cells.
  for (dimension_type i = 0; i != 12; ++i) {
    if (assign_r(*(matrix.element_begin() + i), T(static_cast<int>(i) - 6),
                 ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
  }
  const OR_Matrix<Value> original(matrix);
  for (dimension_type i = 0; i != 12; ++i) {
    Value& coefficient = *(matrix.element_begin() + i);
    if (assign_r(coefficient, NOT_A_NUMBER, ROUND_IGNORE) != V_NAN ||
        !coefficient.OK() || !is_not_a_number(coefficient)) {
      return false;
    }
    const bool rejected =
      container_nan_is_rejected_with_expected_diagnostic([&matrix]() {
        return matrix.OK();
      });
    if (assign_r(coefficient, T(static_cast<int>(i) - 6), ROUND_NOT_NEEDED) !=
          V_EQ ||
        !rejected || !matrix.OK() || matrix != original) {
      return false;
    }
    for (dimension_type j = 0; j != 12; ++j) {
      if (*(matrix.element_begin() + j) != static_cast<int>(j) - 6) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000795 Checks independent physical-entry values,
 * complete mathematical frames or the selected metric domain.
 */
bool
or_matrix_checker_propagates_nan_rejection_from_every_cell() {
  bool ok = or_matrix_nan_rejection_and_restoration<int>() &&
            or_matrix_nan_rejection_and_restoration<mpz_class>();
#if PPL_SUPPORTED_FLOAT
  ok = or_matrix_nan_rejection_and_restoration<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = or_matrix_nan_rejection_and_restoration<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

// These are complete bounded machine frames. Each failed load is destroyed;
// neither payload validity nor any reset guarantee is assumed after failure.
/*!
  @verifies PPL-SPEC-000791
  @verifies PPL-SPEC-000792
*/
template <typename Raw>
bool
or_payload_frame(std::size_t position, const char* token, bool accepted,
                 const mpq_class& finite, bool positive_infinity = false) {
  using Value = Checked_Number<Raw, Extended_Number_Policy>;
  using Matrix = OR_Matrix<Value>;
  std::ostringstream text;
  text << "2\n";
  for (std::size_t i = 0; i != literal_or_cells.size(); ++i) {
    if (i == position) {
      text << token << ' ';
    } else {
      text << literal_or_cells.at(i) << ' ';
    }
  }
  text << " FRAME";
  Matrix target(0);
  std::istringstream input(text.str());
  const bool loaded = target.ascii_load(input);
  if (loaded != accepted) {
    nout << "OR payload token=" << token << " position=" << position
         << " loaded=" << loaded << " expected=" << accepted << '\n';
    return false;
  }
  if (!accepted) {
    return true;
  }
  if (!target.OK() || target.space_dimension() != 2) {
    return false;
  }
  for (std::size_t i = 0; i != literal_or_cells.size(); ++i) {
    const Value& value = *(target.element_begin() + i);
    if (i == position && positive_infinity) {
      if (!is_plus_infinity(value)) {
        return false;
      }
    } else {
      const mpq_class expected =
        i == position ? finite : mpq_class(literal_or_cells.at(i));
      if (!equal(value, expected)) {
        return false;
      }
    }
  }
  std::string frame;
  return bool(input >> frame) && frame == "FRAME";
}

/*!
  @verifies PPL-SPEC-000792
*/
template <typename Raw>
bool
or_reject_special_payload_family() {
  for (std::size_t i = 0; i != literal_or_cells.size(); ++i) {
    for (const char* token : {"-inf", "nan", "not-a-coefficient"}) {
      if (!or_payload_frame<Raw>(i, token, false, 0)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000792 Checks independent physical-entry values,
 * complete mathematical frames or the selected metric domain.
 */
bool
or_matrix_rejects_negative_infinity_and_nan_at_every_rational_cell() {
  return or_reject_special_payload_family<mpq_class>();
}

/*! @verifies PPL-SPEC-000792 Checks independent physical-entry values,
 * complete mathematical frames or the selected metric domain.
 */
bool
or_matrix_rejects_negative_infinity_and_nan_at_every_integer_cell() {
  return or_reject_special_payload_family<signed char>() &&
         or_reject_special_payload_family<mpz_class>();
}

/*! @verifies PPL-SPEC-000792 Checks independent physical-entry values,
 * complete mathematical frames or the selected metric domain.
 */
bool
or_matrix_rejects_negative_infinity_and_nan_at_every_native_cell() {
  bool good = true;
#if PPL_SUPPORTED_FLOAT
  good = or_reject_special_payload_family<float>() && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = or_reject_special_payload_family<double>() && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good = or_reject_special_payload_family<long double>() && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  @verifies PPL-SPEC-000792
*/
template <typename Raw>
bool
or_reject_fractional_integer_payload_family() {
  for (std::size_t i = 0; i != literal_or_cells.size(); ++i) {
    for (const char* token : {"3/2", "-3/2", "1/3"}) {
      if (!or_payload_frame<Raw>(i, token, false, 0)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000792 Checks independent physical-entry values,
 * complete mathematical frames or the selected metric domain.
 */
bool
or_matrix_rejects_inexact_integral_cell_payloads() {
  return or_reject_fractional_integer_payload_family<signed char>() &&
         or_reject_fractional_integer_payload_family<mpz_class>();
}

/*!
  @verifies PPL-SPEC-000792
*/
template <typename Raw>
bool
or_reject_nondyadic_native_payload_family() {
  if constexpr (std::numeric_limits<Raw>::radix != 2) {
    return true;
  } else {
    for (std::size_t i = 0; i != literal_or_cells.size(); ++i) {
      for (const char* token : {"1/3", "1/10", "-1/10"}) {
        if (!or_payload_frame<Raw>(i, token, false, 0)) {
          return false;
        }
      }
    }
    return true;
  }
}

/*! @verifies PPL-SPEC-000792 Checks independent physical-entry values,
 * complete mathematical frames or the selected metric domain.
 */
bool
or_matrix_rejects_inexact_native_cell_payloads() {
  bool good = true;
#if PPL_SUPPORTED_FLOAT
  good = or_reject_nondyadic_native_payload_family<float>() && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = or_reject_nondyadic_native_payload_family<double>() && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good = or_reject_nondyadic_native_payload_family<long double>() && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*! @verifies PPL-SPEC-000792 Checks independent physical-entry values,
 * complete mathematical frames or the selected metric domain.
 */
bool
or_matrix_accepts_positive_infinity_at_every_rational_cell() {
  for (std::size_t i = 0; i != literal_or_cells.size(); ++i) {
    if (!or_payload_frame<mpq_class>(i, "+inf", true, 0, true)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000791 Checks independent physical-entry values,
   complete mathematical frames or the selected metric domain.
    @verifies PPL-SPEC-000792
*/
bool
or_matrix_accepts_exact_fractional_payloads_and_preserves_framing() {
  for (std::size_t i = 0; i != literal_or_cells.size(); ++i) {
    if (!or_payload_frame<mpq_class>(i, "3/2", true, mpq_class(3, 2))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000777 Checks independent physical-entry values,
 * complete mathematical frames or the selected metric domain.
 */
bool
or_matrix_equality_distinguishes_dimensions_and_changed_cells() {
  for (dimension_type size :
       {dimension_type(0), dimension_type(1), dimension_type(2)}) {
    OR original(size);
    for (auto i = original.element_begin(), end = original.element_end();
         i != end; ++i) {
      (void)assign_r(*i, mpq_class(0), ROUND_NOT_NEEDED);
    }
    const OR same(original);
    OR changed(original);
    if (!(original == same) || original != same) {
      return false;
    }
    if (size != 0) {
      (void)assign_r(*changed.element_begin(), mpq_class(1),
                     ROUND_NOT_NEEDED);
      if (original == changed || !(original != changed)) {
        return false;
      }
    }
    OR different(size + 1);
    for (auto i = different.element_begin(), end = different.element_end();
         i != end; ++i) {
      (void)assign_r(*i, mpq_class(0), ROUND_NOT_NEEDED);
    }
    if (original == different || different == original ||
        !(original != different) || !(different != original)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Each comparison uses exact rational norms of the entry-value tuples.
    Squared inequalities avoid an approximate square-root oracle.
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000799
*/
class Matrix_Metric_Rounding {
public:
  /*!
    \brief Preserve caller floating state around raw matrix metric controls.
    @verifies PPL-SPEC-000770
    @verifies PPL-SPEC-000799
  */
  Matrix_Metric_Rounding() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    saved = std::fegetround();
    ready = saved != -1 && std::fesetround(FE_UPWARD) == 0;
#endif
  }

  /*!
    \brief Preserve caller floating state around raw matrix metric controls.
    @verifies PPL-SPEC-000770
    @verifies PPL-SPEC-000799
  */
  ~Matrix_Metric_Rounding() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    if (saved != -1) {
      std::fesetround(saved);
    }
#endif
  }

  /*!
    \brief Preserve caller floating state around raw matrix metric controls.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-000770
    @verifies PPL-SPEC-000799
  */
  bool
  valid() const {
    return ready;
  }

  /*!
    \brief Preserve caller floating state around raw matrix metric controls.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-000770
    @verifies PPL-SPEC-000799
  */
  bool
  unchanged() const {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    return std::fegetround() == FE_UPWARD;
#else
    return true;
#endif
  }

private:
  bool ready = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  int saved = -1;
#endif
};

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
template <typename T>
T&
metric_cell(DB_Matrix<T>& matrix, dimension_type index) {
  return matrix[index / 2][index % 2];
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
template <typename T>
T&
metric_cell(OR_Matrix<T>& matrix, dimension_type index) {
  return *(matrix.element_begin() + index);
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
template <typename Work, typename Matrix>
bool
rounded_matrix_metric(unsigned metric, Number& result, const Matrix& x,
                      const Matrix& y, Rounding_Dir direction, Work& running,
                      Work& first, Work& second) {
  if (metric == 0) {
    return rectilinear_distance_assign(result, x, y, direction, running,
                                       first, second);
  }
  if (metric == 1) {
    return euclidean_distance_assign(result, x, y, direction, running, first,
                                     second);
  }
  return l_infinity_distance_assign(result, x, y, direction, running, first,
                                    second);
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
bool
matrix_metric_bound(unsigned metric, const Number& result,
                    const std::array<mpq_class, 2>& x,
                    const std::array<mpq_class, 2>& y,
                    Rounding_Dir direction) {
  if (is_not_a_number(result)) {
    return false;
  }
  if (is_plus_infinity(result)) {
    return round_up(direction);
  }
  if (is_minus_infinity(result)) {
    return false;
  }
  mpq_class sum = 0, squares = 0, maximum = 0;
  for (unsigned i = 0; i != 2; ++i) {
    mpq_class difference = x[i] - y[i];
    if (difference < 0) {
      difference = -difference;
    }
    sum += difference;
    squares += difference * difference;
    if (difference > maximum) {
      maximum = difference;
    }
  }
  const mpq_class value = result.raw_value();
  if (metric == 1) {
    if (round_down(direction)) {
      return value >= 0 && value * value <= squares;
    }
    return value >= 0 && value * value >= squares;
  }
  const mpq_class exact = metric == 0 ? sum : maximum;
  return value >= 0 &&
         (round_down(direction) ? value <= exact : value >= exact);
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
template <typename Matrix, typename Work>
bool
rounded_matrix_pair(const std::array<mpq_class, 2>& left,
                    const std::array<mpq_class, 2>& right) {
  Matrix x(2), y(2);
  for (dimension_type i = 0; i != 2; ++i) {
    if (!result_representable(
          assign_r(metric_cell(x, i), left[i], ROUND_NOT_NEEDED)) ||
        !result_representable(
          assign_r(metric_cell(y, i), right[i], ROUND_NOT_NEEDED)) ||
        !equal(metric_cell(x, i), left[i]) ||
        !equal(metric_cell(y, i), right[i])) {
      return false;
    }
  }
  const Matrix saved_x(x), saved_y(y);
  for (Rounding_Dir direction :
       {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION}) {
    for (unsigned metric = 0; metric != 3; ++metric) {
      Work running, first, second;
      Number forward, backward, self;
      if (!rounded_matrix_metric(metric, forward, x, y, direction, running,
                                 first, second) ||
          !matrix_metric_bound(metric, forward, left, right, direction) ||
          !rounded_matrix_metric(metric, backward, y, x, direction, running,
                                 first, second) ||
          !matrix_metric_bound(metric, backward, right, left, direction) ||
          !rounded_matrix_metric(metric, self, x, x, direction, running,
                                 first, second) ||
          !matrix_metric_bound(metric, self, left, left, direction) ||
          !x.OK() || !y.OK() || x != saved_x || y != saved_y) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
template <typename Matrix, typename Work>
bool
rounded_matrix_catalog() {
  return rounded_matrix_pair<Matrix, Work>(
           {{mpq_class(1, 3), mpq_class(-2, 3)}},
           {{mpq_class(1, 3), mpq_class(-2, 3)}}) &&
         rounded_matrix_pair<Matrix, Work>(
           {{mpq_class(-1, 3), mpq_class(-5, 3)}},
           {{mpq_class(-1, 3), mpq_class(-5, 3)}}) &&
         rounded_matrix_pair<Matrix, Work>(
           {{mpq_class(1, 3), mpq_class(-2, 3)}},
           {{mpq_class(-1, 3), mpq_class(1, 3)}}) &&
         rounded_matrix_pair<Matrix, Work>({{0, 0}}, {{3, 4}}) &&
         rounded_matrix_pair<Matrix, Work>({{-4, -3}}, {{0, 0}});
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
template <typename Matrix, typename Work>
bool
rounded_matrix_boundaries() {
  Matrix x(1), y(2), empty(0);
  const Matrix saved_x(x), saved_y(y);
  for (Rounding_Dir direction :
       {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION}) {
    for (unsigned metric = 0; metric != 3; ++metric) {
      Work running, first, second;
      assign_r(running, 17, ROUND_NOT_NEEDED);
      assign_r(first, -19, ROUND_NOT_NEEDED);
      assign_r(second, 23, ROUND_NOT_NEEDED);
      Number result(31, ROUND_NOT_NEEDED);
      if (rounded_matrix_metric(metric, result, x, y, direction, running,
                                first, second) ||
          result != 31 || !equal(running, 17) || !equal(first, -19) ||
          !equal(second, 23) ||
          !rounded_matrix_metric(metric, result, empty, empty, direction,
                                 running, first, second) ||
          result != 0 || x != saved_x || y != saved_y) {
        return false;
      }
    }
  }
  Matrix shared(2), finite(2);
  assign_r(metric_cell(finite, 0), 1, ROUND_NOT_NEEDED);
  const Matrix saved_shared(shared), saved_finite(finite);
  for (unsigned metric = 0; metric != 3; ++metric) {
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
      Work running, first, second;
      Number result;
      if (!rounded_matrix_metric(metric, result, shared, shared, direction,
                                 running, first, second) ||
          result != 0 ||
          !rounded_matrix_metric(metric, result, shared, finite, direction,
                                 running, first, second) ||
          !is_plus_infinity(result)) {
        return false;
      }
    }
  }
  return x.OK() && y.OK() && empty.OK() && shared.OK() && finite.OK() &&
         shared == saved_shared && finite == saved_finite;
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
template <template <typename> class Matrix, typename Float>
bool
native_matrix_differences() {
  bool good =
    rounded_matrix_catalog<Matrix<Number>, Float>() &&
    rounded_matrix_catalog<Matrix<Number>,
                           Checked_Number<Float, Extended_Number_Policy>>() &&
    rounded_matrix_pair<Matrix<Checked_Number<Float, Extended_Number_Policy>>,
                        Checked_Number<Float, Extended_Number_Policy>>(
      {{-4, 0}}, {{0, 3}});
  if constexpr (std::numeric_limits<Float>::radix == 2) {
    mpz_class denominator = 1;
    mpz_mul_2exp(denominator.get_mpz_t(), denominator.get_mpz_t(),
                 std::numeric_limits<Float>::digits + 2);
    mpq_class farther(denominator + 2, denominator);
    mpq_class nearer(denominator + 1, denominator);
    farther.canonicalize();
    nearer.canonicalize();
    good = rounded_matrix_pair<Matrix<Number>, Float>({{farther, -farther}},
                                                      {{nearer, -nearer}}) &&
           good;
  }
  return good;
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
template <template <typename> class Matrix>
bool
directed_matrix_profiles() {
  using Integer = Checked_Number<mpz_class, Extended_Number_Policy>;
  using Bounded = Checked_Number<int, Extended_Number_Policy>;
  static_assert(!Distance_Difference_Needs_Clamp<Number, Number>::value);
  static_assert(!Distance_Difference_Needs_Clamp<Integer, mpz_class>::value);
  static_assert(!Distance_Difference_Needs_Clamp<Bounded, Bounded>::value);
  static_assert(Distance_Difference_Needs_Clamp<Number, mpz_class>::value);
  static_assert(Distance_Difference_Needs_Clamp<Number, int>::value);
  static_assert(Distance_Difference_Needs_Clamp<Bounded, int>::value);
  bool good =
    rounded_matrix_catalog<Matrix<Number>, mpq_class>() &&
    rounded_matrix_catalog<Matrix<Number>, Number>() &&
    rounded_matrix_catalog<Matrix<Number>, mpz_class>() &&
    rounded_matrix_catalog<Matrix<Number>, Integer>() &&
    rounded_matrix_catalog<Matrix<Number>, int>() &&
    rounded_matrix_catalog<Matrix<Number>, Bounded>() &&
    rounded_matrix_pair<Matrix<Integer>, mpz_class>({{0, -4}}, {{3, 0}}) &&
    rounded_matrix_pair<Matrix<Integer>, Integer>({{0, -4}}, {{3, 0}}) &&
    rounded_matrix_pair<Matrix<Bounded>, Bounded>({{0, -4}}, {{3, 0}}) &&
    rounded_matrix_boundaries<Matrix<Number>, mpz_class>();
#if PPL_SUPPORTED_FLOAT
  good = native_matrix_differences<Matrix, float>() && good;
#endif
#if PPL_SUPPORTED_DOUBLE
  good = native_matrix_differences<Matrix, double>() && good;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  good = native_matrix_differences<Matrix, long double>() && good;
#endif
  return good;
}

/*! @verifies PPL-SPEC-000767 Checks exact tuple sums under inexact
   workspaces.
    @verifies PPL-SPEC-000768 Checks squared directed Euclidean inequalities.
    @verifies PPL-SPEC-000769 Checks exact tuple maximum bounds.
    @verifies PPL-SPEC-000770 Checks source frames, dimensions and scratch
   kinds.
*/
bool
db_directed_metric_components_preserve_bounds() {
  Matrix_Metric_Rounding rounding;
  return rounding.valid() && directed_matrix_profiles<DB_Matrix>() &&
         rounding.unchanged();
}

/*! @verifies PPL-SPEC-000796 Checks exact physical-entry sums with rounding.
    @verifies PPL-SPEC-000797 Checks squared directed Euclidean inequalities.
    @verifies PPL-SPEC-000798 Checks exact physical-entry maximum bounds.
    @verifies PPL-SPEC-000799 Checks source frames, dimensions and scratch
   kinds.
*/
bool
or_directed_metric_components_preserve_bounds() {
  Matrix_Metric_Rounding rounding;
  return rounding.valid() && directed_matrix_profiles<OR_Matrix>() &&
         rounding.unchanged();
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
DO_TEST(db_row_checker_rejects_policy_valid_nan_in_each_coefficient);
DO_TEST(db_matrix_checker_propagates_nan_rejection_from_every_row);
DO_TEST(or_matrix_checker_propagates_nan_rejection_from_every_cell);
DO_TEST(or_matrix_rejects_negative_infinity_and_nan_at_every_rational_cell);
DO_TEST(or_matrix_rejects_negative_infinity_and_nan_at_every_integer_cell);
DO_TEST(or_matrix_rejects_negative_infinity_and_nan_at_every_native_cell);
DO_TEST(or_matrix_rejects_inexact_integral_cell_payloads);
DO_TEST(or_matrix_rejects_inexact_native_cell_payloads);
DO_TEST(or_matrix_accepts_positive_infinity_at_every_rational_cell);
DO_TEST(or_matrix_accepts_exact_fractional_payloads_and_preserves_framing);
DO_TEST(or_matrix_equality_distinguishes_dimensions_and_changed_cells);
DO_TEST(db_directed_metric_components_preserve_bounds);
DO_TEST(or_directed_metric_components_preserve_bounds);
END_MAIN

/* Internal square bound-matrix contracts.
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
#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>
#include <streambuf>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000758
*/
using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000754
  @verifies PPL-SPEC-000758
*/
using Matrix = DB_Matrix<Number>;
/*!
  @verifies PPL-SPEC-000751
  @verifies PPL-SPEC-000752
  @verifies PPL-SPEC-000753
  @verifies PPL-SPEC-000755
  @verifies PPL-SPEC-000756
  @verifies PPL-SPEC-000757
  @verifies PPL-SPEC-000759
  @verifies PPL-SPEC-000760
*/
using Cell = std::pair<bool, int>; // true denotes a finite integer; false
                                   // denotes +infinity.
/*!
  @verifies PPL-SPEC-000751
  @verifies PPL-SPEC-000752
  @verifies PPL-SPEC-000753
  @verifies PPL-SPEC-000755
  @verifies PPL-SPEC-000756
  @verifies PPL-SPEC-000757
  @verifies PPL-SPEC-000759
  @verifies PPL-SPEC-000760
*/
using Array = std::vector<std::vector<Cell>>;

/*!
  \brief Capture bound-matrix diagnostics without retaining the caller stream
    buffer.
  @verifies PPL-SPEC-000763
  @verifies PPL-SPEC-000765
*/
struct Diagnostic_Capture {
  std::ostringstream text;
  std::streambuf* saved;

  /*!
    \brief Capture bound-matrix diagnostics without retaining the caller
      stream buffer.
    @verifies PPL-SPEC-000763
    @verifies PPL-SPEC-000765
  */
  Diagnostic_Capture() : saved(std::cerr.rdbuf(text.rdbuf())) {
  }

  /*!
    \brief Capture bound-matrix diagnostics without retaining the caller
      stream buffer.
    @verifies PPL-SPEC-000763
    @verifies PPL-SPEC-000765
  */
  ~Diagnostic_Capture() {
    std::cerr.rdbuf(saved);
  }
};

/*!
  \brief Inject matrix presentation stream-delivery failure.
  @verifies PPL-SPEC-000763
*/
struct Rejecting_Buffer : std::streambuf {
  /*!
    \brief Inject matrix presentation stream-delivery failure.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000763
  */
  int_type
  overflow(int_type) override {
    return traits_type::eof();
  }
};

/*!
  @verifies PPL-SPEC-000751
  @verifies PPL-SPEC-000752
  @verifies PPL-SPEC-000753
  @verifies PPL-SPEC-000755
  @verifies PPL-SPEC-000756
  @verifies PPL-SPEC-000757
  @verifies PPL-SPEC-000759
  @verifies PPL-SPEC-000760
*/
Array
blank(dimension_type n) {
  return Array(n, std::vector<Cell>(n, {false, 0}));
}

/*!
  @verifies PPL-SPEC-000751
  @verifies PPL-SPEC-000752
  @verifies PPL-SPEC-000753
  @verifies PPL-SPEC-000755
  @verifies PPL-SPEC-000756
  @verifies PPL-SPEC-000757
  @verifies PPL-SPEC-000759
  @verifies PPL-SPEC-000760
*/
bool
matches(const Matrix& matrix, const Array& expected) {
  if (matrix.num_rows() != expected.size() || !matrix.OK()) {
    return false;
  }
  for (dimension_type i = 0; i < expected.size(); ++i) {
    if (matrix[i].size() != expected.size()) {
      return false;
    }
    for (dimension_type j = 0; j < expected.size(); ++j) {
      if (expected[i][j].first ? matrix[i][j] != expected[i][j].second
                               : !is_plus_infinity(matrix[i][j])) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000751
  @verifies PPL-SPEC-000752
  @verifies PPL-SPEC-000753
  @verifies PPL-SPEC-000755
  @verifies PPL-SPEC-000756
  @verifies PPL-SPEC-000757
  @verifies PPL-SPEC-000759
  @verifies PPL-SPEC-000760
*/
void
fill(Matrix& matrix, Array& expected, int shift) {
  for (dimension_type i = 0; i < expected.size(); ++i) {
    for (dimension_type j = 0; j < expected.size(); ++j) {
      const int value = static_cast<int>((3 * i + 5 * j) % 37) - 18 + shift;
      expected[i][j] = {true, value};
      assign_r(matrix[i][j], value, ROUND_NOT_NEEDED);
    }
  }
}

/*! @verifies PPL-SPEC-000751 Checks complete independent coordinate arrays
   and actual row/entry identities.
    @verifies PPL-SPEC-000752 Checks zero/positive construction, every
   infinity including the diagonal and advertised count bounds.
    @verifies PPL-SPEC-000753 Checks independent normal/rvalue copies and
   source preservation.
    @verifies PPL-SPEC-000755 Checks dimension replacement, independent
   assignment and self-assignment.
    @verifies PPL-SPEC-000756 Checks complete-owner swaps retain row and
   coefficient object identities.
    @verifies PPL-SPEC-000757 Checks empty/dimension/content equality and
   independently changed cells.
*/
bool
construction_copy_assignment_and_exchange() {
  Matrix default_empty, explicit_empty(0);
  if (default_empty != explicit_empty || default_empty.num_rows() != 0 ||
      Matrix::max_num_columns() != DB_Row<Number>::max_size() ||
      Matrix::max_num_rows() > std::vector<DB_Row<Number>>().max_size()) {
    return false;
  }
  const Matrix one(1), two(2);
  if (default_empty == one || one == default_empty || one == two ||
      two == one || !(default_empty != one) || !(one != default_empty) ||
      !(one != two) || !(two != one)) {
    return false;
  }
  for (dimension_type n = 0; n != 7; ++n) {
    Matrix original(n);
    Array expected = blank(n);
    if (!matches(original, expected)) {
      return false;
    }
    fill(original, expected, 0);
    Matrix copied(original), from_rvalue(std::move(original));
    if (!matches(copied, expected) || !matches(from_rvalue, expected) ||
        !matches(original, expected)) {
      return false;
    }
    Matrix assigned(n + 1);
    assigned = original;
    const Matrix& self = assigned;
    const auto* row = n ? &assigned[0] : nullptr;
    assigned = self;
    if (!matches(assigned, expected) || (n && &assigned[0] != row)) {
      return false;
    }
    for (dimension_type i = 0; i < n; ++i) {
      for (dimension_type j = 0; j < n; ++j) {
        if (&original[i][j] == &copied[i][j] ||
            &original[i][j] == &assigned[i][j]) {
          return false;
        }
        Matrix changed(original);
        assign_r(changed[i][j], 47, ROUND_NOT_NEEDED);
        if (changed == original || !(changed != original)) {
          return false;
        }
      }
    }
    Matrix other(n + 1);
    Array alternate = blank(n + 1);
    fill(other, alternate, 3);
    const auto* other_row = &other[0];
    const auto* other_cell = &other[0][0];
    original.m_swap(other);
    if (!matches(original, alternate) || !matches(other, expected) ||
        &original[0] != other_row || &original[0][0] != other_cell) {
      return false;
    }
    original.m_swap(original);
    swap(original, original);
    if (!matches(original, alternate) || &original[0] != other_row) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000754 Checks coordinatewise outward conversion with
 * independent GMP rational ceilings.
 */
bool
upward_conversion_uses_each_original_coordinate() {
  using Integer = Checked_Number<signed char, Extended_Number_Policy>;
  for (dimension_type n = 0; n != 6; ++n) {
    Matrix source(n);
    std::vector<std::vector<mpq_class>> values(n, std::vector<mpq_class>(n));
    for (dimension_type i = 0; i < n; ++i) {
      for (dimension_type j = 0; j < n; ++j) {
        mpq_class value(static_cast<int>(7 * i + 3 * j) - 17,
                        static_cast<int>(i + j) + 2);
        value.canonicalize();
        values[i][j] = value;
        assign_r(source[i][j], value, ROUND_NOT_NEEDED);
      }
    }
    DB_Matrix<Integer> converted(source);
    if (converted.num_rows() != n || !converted.OK()) {
      return false;
    }
    for (dimension_type i = 0; i < n; ++i) {
      for (dimension_type j = 0; j < n; ++j) {
        mpz_class ceiling;
        mpz_cdiv_q(ceiling.get_mpz_t(), values[i][j].get_num_mpz_t(),
                   values[i][j].get_den_mpz_t());
        if (converted[i][j] != ceiling || source[i][j] != values[i][j]) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000758 Checks const forward traits, exact borrowed
 * rows, independent copied positions and explicit vector-iterator binding.
 */
bool
row_ranges_are_const_borrowed_forward_positions() {
  using Iterator = Matrix::const_iterator;
  static_assert(std::is_same<Iterator::iterator_category,
                             std::forward_iterator_tag>::value);
  static_assert(
    std::is_same<Iterator::reference, const DB_Row<Number>&>::value);
  static_assert(
    std::is_same<Iterator::pointer, const DB_Row<Number>*>::value);
  for (dimension_type n = 0; n != 7; ++n) {
    Matrix matrix(n);
    const Matrix& read = matrix;
    Iterator current;
    current = read.begin();
    for (dimension_type i = 0; i < n; ++i) {
      const Iterator copy(current);
      Iterator prefix(current), postfix(current);
      if (&*copy != &matrix[i] || copy.operator->() != &matrix[i] ||
          &++prefix != &prefix || postfix++ != copy || postfix != prefix) {
        return false;
      }
      ++current;
      if (current != prefix || &*copy != &matrix[i]) {
        return false;
      }
    }
    if (current != read.end() || !(current == read.end())) {
      return false;
    }
  }
  std::vector<DB_Row<Number>> rows;
  rows.reserve(3);
  for (unsigned i = 0; i != 3; ++i) {
    rows.emplace_back(1);
  }
  Iterator at(rows.cbegin()), end(rows.cend());
  for (unsigned i = 0; i != 3; ++i, ++at) {
    if (at == end || &*at != &rows[i]) {
      return false;
    }
  }
  return at == end;
}

/*! @verifies PPL-SPEC-000759 Checks complete upper-left growth/infinity
   oracles across repeated capacity histories and no-op sizes.
    @verifies PPL-SPEC-000760 Checks discarded-content resize dimensions,
   validity, explicit refill and later growth.
*/
bool
square_dimension_histories_match_independent_arrays() {
  for (dimension_type initial = 0; initial != 6; ++initial) {
    Matrix matrix(initial);
    Array expected = blank(initial);
    fill(matrix, expected, 0);
    for (dimension_type n :
         {initial, initial + 1, initial + 3, initial + 7}) {
      Array next = blank(n);
      for (dimension_type i = 0; i < expected.size(); ++i) {
        for (dimension_type j = 0; j < expected.size(); ++j) {
          next[i][j] = expected[i][j];
        }
      }
      matrix.grow(n);
      expected = next;
      if (!matches(matrix, expected)) {
        return false;
      }
      fill(matrix, expected, 1);
    }
    for (dimension_type n :
         {dimension_type(1), dimension_type(0), dimension_type(4),
          dimension_type(2), dimension_type(8)}) {
      matrix.resize_no_copy(n);
      if (matrix.num_rows() != n || !matrix.OK()) {
        return false;
      }
      expected = blank(n);
      fill(matrix, expected, -1);
      if (!matches(matrix, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000761
  @verifies PPL-SPEC-000762
  @verifies PPL-SPEC-000763
*/
template <typename Raw>
bool
native_value_record() {
  using N = Checked_Number<Raw, Extended_Number_Policy>;
  DB_Matrix<N> source(2), restored(0);
  const std::array<Raw, 4> values{
    {std::nextafter(Raw(1), Raw(2)), std::numeric_limits<Raw>::max(),
     -std::numeric_limits<Raw>::denorm_min(), -Raw(0)}};
  for (unsigned i = 0; i != 4; ++i) {
    assign_r(source[i / 2][i % 2], values[i], ROUND_NOT_NEEDED);
  }
  std::ostringstream text;
  text << std::setprecision(1);
  source.ascii_dump(text);
  text << "NEXT";
  std::istringstream input(text.str());
  if (!restored.ascii_load(input) || restored != source) {
    return false;
  }
  std::string following;
  return bool(input >> following) && following == "NEXT";
}

/*!
  @verifies PPL-SPEC-000761
  @verifies PPL-SPEC-000762
  @verifies PPL-SPEC-000763
*/
template <typename Raw>
bool
inexact_input_rejected() {
  using N = Checked_Number<Raw, Extended_Number_Policy>;
  for (const char* token : {"1/3", "-1/3"}) {
    DB_Matrix<N> target(0);
    std::istringstream inexact(std::string("1 ") + token);
    if (target.ascii_load(inexact)) {
      return false;
    }
    std::istringstream exact("1 7 NEXT");
    if (!target.ascii_load(exact) || !target.OK() || target[0][0] != 7) {
      return false;
    }
    std::string next;
    if (!(exact >> next) || next != "NEXT") {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000761 Checks mathematical native boundary round-trips
   at low caller precision, rational/positive-infinite values and empty
   records.
    @verifies PPL-SPEC-000762 Checks exact record framing and false
   truncated/forbidden payload outcomes without querying failed mathematical
   values.
    @verifies PPL-SPEC-000763 Checks independent presentation text, stream
   identity and omission of the record dimension.
*/
bool
value_records_and_human_presentation() {
  Matrix matrix(2);
  assign_r(matrix[0][0], mpq_class(1, 3), ROUND_NOT_NEEDED);
  assign_r(matrix[0][1], mpq_class(-5, 7), ROUND_NOT_NEEDED);
  assign_r(matrix[1][1], mpq_class(11, 13), ROUND_NOT_NEEDED);
  std::ostringstream output;
  matrix.ascii_dump(output);
  Matrix empty;
  empty.ascii_dump(output);
  output << "NEXT";
  Matrix restored(0), restored_empty(1);
  std::istringstream input(output.str());
  if (!restored.ascii_load(input) || restored != matrix ||
      !restored_empty.ascii_load(input) || restored_empty.num_rows() != 0) {
    return false;
  }
  std::string following;
  if (!(input >> following) || following != "NEXT") {
    return false;
  }
  std::istringstream signed_zero("-0");
  if (restored_empty.ascii_load(signed_zero)) {
    return false;
  }
  std::ostringstream display;
  if (&(IO_Operators::operator<<(display, matrix)) != &display ||
      display.str() != "1/3 -5/7 \n+inf 11/13 \n") {
    return false;
  }
  {
    Diagnostic_Capture capture;
    matrix.print();
    if (capture.text.str() != display.str()) {
      return false;
    }
  }
  {
    Diagnostic_Capture capture;
    matrix.ascii_dump();
    std::ostringstream framed;
    matrix.ascii_dump(framed);
    if (capture.text.str() != framed.str()) {
      return false;
    }
  }
  std::ostringstream no_rows;
  IO_Operators::operator<<(no_rows, empty);
  if (!no_rows.str().empty()) {
    return false;
  }
  for (bool framed : {false, true}) {
    Rejecting_Buffer blocked;
    std::ostream bad(&blocked);
    bad.exceptions(std::ios::badbit);
    bool caught = false;
    try {
      if (framed) {
        matrix.ascii_dump(bad);
      } else {
        IO_Operators::operator<<(bad, matrix);
      }
    } catch (const std::ios_base::failure&) {
      caught = true;
    }
    if (!caught || matrix != restored) {
      return false;
    }
  }
  const std::array<const char*, 4> tokens{{"1/3", "-5/7", "+inf", "11/13"}};
  for (unsigned prefix = 0; prefix != 4; ++prefix) {
    std::ostringstream record;
    record << "2 ";
    for (unsigned i = 0; i != prefix; ++i) {
      record << tokens[i] << ' ';
    }
    std::istringstream partial(record.str());
    Matrix failed;
    if (failed.ascii_load(partial)) {
      return false;
    }
  }
  for (const char* forbidden : {"nan", "-inf", "not-a-value"}) {
    std::istringstream bad(std::string("1 ") + forbidden);
    Matrix failed;
    if (failed.ascii_load(bad)) {
      return false;
    }
  }
  bool native_ok = true;
#if PPL_SUPPORTED_FLOAT
  native_ok = native_value_record<float>() && native_ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  native_ok = native_value_record<double>() && native_ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  native_ok = native_value_record<long double>() && native_ok;
#endif
  native_ok = inexact_input_rejected<signed char>() &&
              inexact_input_rejected<mpz_class>() && native_ok;
#if PPL_SUPPORTED_FLOAT
  native_ok = inexact_input_rejected<float>() && native_ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  native_ok = inexact_input_rejected<double>() && native_ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  native_ok = inexact_input_rejected<long double>() && native_ok;
#endif
  return native_ok;
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
*/
bool
distance(unsigned metric, Number& result, const Matrix& x, const Matrix& y,
         Rounding_Dir direction, Number& a, Number& b, Number& c) {
  if (metric == 0) {
    return rectilinear_distance_assign(result, x, y, direction, a, b, c);
  }
  if (metric == 1) {
    return euclidean_distance_assign(result, x, y, direction, a, b, c);
  }
  return l_infinity_distance_assign(result, x, y, direction, a, b, c);
}

/*! @verifies PPL-SPEC-000767 Checks literal scaled Pythagorean rectilinear
   distances, symmetry, shared/one-sided infinity and empty arrays.
    @verifies PPL-SPEC-000768 Checks independent known-root rational-grid
   bounds and integer floor/ceiling bounds for sqrt(2).
    @verifies PPL-SPEC-000769 Checks literal maximum-coordinate distances and
   all special matrix-domain cases.
    @verifies PPL-SPEC-000770 Checks result overlap with every scratch object
   or a source entry and unchanged outputs/scratch on dimension mismatch.
*/
bool
exact_distance_meanings_and_result_overlaps() {
  struct Precision_Guard {
    unsigned saved;

    Precision_Guard() : saved(irrational_precision()) {
      set_irrational_precision(8);
    }

    ~Precision_Guard() {
      set_irrational_precision(saved);
    }
  } precision;

  struct Triple {
    int a, b, c;
  };

  const std::array<Triple, 4> triples{
    {{3, 4, 5}, {5, 12, 13}, {7, 24, 25}, {8, 15, 17}}};
  for (const auto& triple : triples) {
    for (unsigned coordinate = 0; coordinate != 4; ++coordinate) {
      for (unsigned metric = 0; metric != 3; ++metric) {
        for (unsigned alias = 0; alias != 5; ++alias) {
          for (bool reversed : {false, true}) {
            for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
              for (int translation : {-7, 7}) {
                Matrix x(2), y(2);
                const unsigned other = (coordinate + 1) % 4;
                mpq_class first(triple.a, 5), second(triple.b, 5);
                first.canonicalize();
                second.canonicalize();
                const mpq_class shifted_first = first + translation,
                                shifted_second = second + translation;
                assign_r(x[coordinate / 2][coordinate % 2], shifted_first,
                         ROUND_NOT_NEEDED);
                assign_r(y[coordinate / 2][coordinate % 2], translation,
                         ROUND_NOT_NEEDED);
                assign_r(x[other / 2][other % 2], translation,
                         ROUND_NOT_NEEDED);
                assign_r(y[other / 2][other % 2], shifted_second,
                         ROUND_NOT_NEEDED);
                Number output, a, b, c;
                Number& result = alias == 0   ? output
                                 : alias == 1 ? a
                                 : alias == 2 ? b
                                 : alias == 3
                                   ? c
                                   : x[coordinate / 2][coordinate % 2];
                mpq_class expected(metric == 0 ? triple.a + triple.b
                                   : metric == 1
                                     ? triple.c
                                     : std::max(triple.a, triple.b),
                                   5);
                expected.canonicalize();
                if (metric == 1) {
                  mpz_class scaled, grid(1);
                  grid <<= 8;
                  mpz_mul(scaled.get_mpz_t(), expected.get_num_mpz_t(),
                          grid.get_mpz_t());
                  if (direction == ROUND_UP) {
                    mpz_cdiv_q(scaled.get_mpz_t(), scaled.get_mpz_t(),
                               expected.get_den_mpz_t());
                  } else {
                    mpz_fdiv_q(scaled.get_mpz_t(), scaled.get_mpz_t(),
                               expected.get_den_mpz_t());
                  }
                  expected = mpq_class(scaled, grid);
                  expected.canonicalize();
                }
                if (!distance(metric, result, reversed ? y : x,
                              reversed ? x : y, direction, a, b, c) ||
                    result != expected) {
                  std::cerr
                    << "metric=" << metric << " coordinate=" << coordinate
                    << " alias=" << alias << " reversed=" << reversed
                    << " direction=" << direction << " expected=" << expected
                    << " result=" << result << '\n';
                  return false;
                }
              }
            }
          }
        }
      }
    }
  }
  for (unsigned metric = 0; metric != 3; ++metric) {
    Matrix empty, one(1), other(1);
    Number result, a, b, c;
    if (!distance(metric, result, empty, empty, ROUND_DOWN, a, b, c) ||
        result != 0) {
      std::cerr << "empty metric=" << metric << " result=" << result << '\n';
      return false;
    }
    assign_r(result, 17, ROUND_NOT_NEEDED);
    assign_r(a, 23, ROUND_NOT_NEEDED);
    assign_r(b, 29, ROUND_NOT_NEEDED);
    assign_r(c, 31, ROUND_NOT_NEEDED);
    if (distance(metric, result, empty, one, ROUND_UP, a, b, c) ||
        result != 17 || a != 23 || b != 29 || c != 31) {
      std::cerr << "mismatch metric=" << metric << '\n';
      return false;
    }
    if (!distance(metric, result, one, one, ROUND_UP, a, b, c) ||
        result != 0) {
      std::cerr << "same metric=" << metric << " result=" << result << '\n';
      return false;
    }
    assign_r(other[0][0], 7, ROUND_NOT_NEEDED);
    if (!distance(metric, result, one, other, ROUND_UP, a, b, c) ||
        !is_plus_infinity(result)) {
      return false;
    }
  }
  using Integer = Checked_Number<mpz_class, Extended_Number_Policy>;
  DB_Matrix<Integer> x(2), y(2);
  assign_r(x[0][0], 1, ROUND_NOT_NEEDED);
  assign_r(y[0][0], 0, ROUND_NOT_NEEDED);
  assign_r(x[1][1], 1, ROUND_NOT_NEEDED);
  assign_r(y[1][1], 0, ROUND_NOT_NEEDED);
  Integer result, a, b, c;
  if (!euclidean_distance_assign(result, x, y, ROUND_DOWN, a, b, c) ||
      result != 1) {
    std::cerr << "lower sqrt2 result=" << result << '\n';
    return false;
  }
  if (!euclidean_distance_assign(result, x, y, ROUND_UP, a, b, c) ||
      result != 2) {
    std::cerr << "upper sqrt2 result=" << result << '\n';
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000767
  @verifies PPL-SPEC-000768
  @verifies PPL-SPEC-000769
  @verifies PPL-SPEC-000770
*/
template <typename Raw>
bool
native_workspace_distances() {
  using N = Checked_Number<Raw, Extended_Number_Policy>;
  DB_Matrix<N> x(2), y(2);
  assign_r(x[0][0], 1, ROUND_NOT_NEEDED);
  assign_r(y[0][0], 0, ROUND_NOT_NEEDED);
  assign_r(x[1][1], 1, ROUND_NOT_NEEDED);
  assign_r(y[1][1], 0, ROUND_NOT_NEEDED);
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    N result, a, b, c;
    if (!rectilinear_distance_assign(result, x, y, direction, a, b, c) ||
        result != 2) {
      return false;
    }
    if (!l_infinity_distance_assign(result, x, y, direction, a, b, c) ||
        result != 1) {
      return false;
    }
    if (!euclidean_distance_assign(result, x, y, direction, a, b, c) ||
        is_plus_infinity(result) || is_not_a_number(result) || result <= 0) {
      return false;
    }
    Number exact;
    assign_r(exact, result, ROUND_NOT_NEEDED);
    const mpq_class square = exact.raw_value() * exact.raw_value();
    if (direction == ROUND_DOWN ? square > 2 : square < 2) {
      return false;
    }
  }
  Matrix exact_x(2), exact_y(2);
  assign_r(exact_x[0][0], 3, ROUND_NOT_NEEDED);
  assign_r(exact_y[0][0], 0, ROUND_NOT_NEEDED);
  assign_r(exact_x[1][1], 0, ROUND_NOT_NEEDED);
  assign_r(exact_y[1][1], 4, ROUND_NOT_NEEDED);
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    N result, a, b, c;
    if (!rectilinear_distance_assign(result, exact_x, exact_y, direction, a,
                                     b, c) ||
        result != 7 ||
        !euclidean_distance_assign(result, exact_x, exact_y, direction, a, b,
                                   c) ||
        result != 5 ||
        !l_infinity_distance_assign(result, exact_x, exact_y, direction, a, b,
                                    c) ||
        result != 4) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000767 Checks exact native-workspace rectilinear sums
   in every supported native profile.
    @verifies PPL-SPEC-000768 Checks directed native-workspace sqrt(2) bounds
   using independently squared exact rational outputs.
    @verifies PPL-SPEC-000769 Checks exact native-workspace maximum-coordinate
   values.
    @verifies PPL-SPEC-000770 Checks each supported native
   arithmetic/temporary profile with actual directed operations.
*/
bool
native_workspaces_preserve_directed_metric_meaning() {
  bool good = true;
#if PPL_SUPPORTED_FLOAT
  good = native_workspace_distances<float>() && good;
#endif
#if PPL_SUPPORTED_DOUBLE
  good = native_workspace_distances<double>() && good;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  good = native_workspace_distances<long double>() && good;
#endif
  return good;
}

/*! @verifies PPL-SPEC-000764 Checks row-owner/entry memory lower bounds,
   owned GMP payload growth and wrapper-size accounting.
    @verifies PPL-SPEC-000765 Checks valid square states and NaN diagnostics
   at every actual coordinate.
*/
bool
storage_accounting_and_diagnostic_domains() {
  Matrix empty;
  if (empty.external_memory_in_bytes() != 0 ||
      empty.total_memory_in_bytes() != sizeof(empty)) {
    return false;
  }
  for (dimension_type n = 1; n != 5; ++n) {
    Matrix matrix(n);
    memory_size_type lower = 0;
    for (dimension_type i = 0; i < n; ++i) {
      lower += matrix[i].total_memory_in_bytes();
    }
    if (matrix.external_memory_in_bytes() < lower ||
        matrix.total_memory_in_bytes() !=
          sizeof(matrix) + matrix.external_memory_in_bytes()) {
      return false;
    }
    mpz_class large(1);
    large <<= 1537;
    mpq_class value(large, 17);
    value.canonicalize();
    for (dimension_type i = 0; i < n; ++i) {
      for (dimension_type j = 0; j < n; ++j) {
        assign_r(matrix[i][j], value, ROUND_NOT_NEEDED);
      }
    }
    lower = 0;
    for (dimension_type i = 0; i < n; ++i) {
      lower += matrix[i].total_memory_in_bytes();
    }
    if (matrix.external_memory_in_bytes() < lower || !matrix.OK()) {
      return false;
    }
    for (dimension_type i = 0; i < n; ++i) {
      for (dimension_type j = 0; j < n; ++j) {
        assign_r(matrix[i][j], NOT_A_NUMBER, ROUND_IGNORE);
        {
          Diagnostic_Capture capture;
          if (matrix.OK()) {
            return false;
          }
        }
        assign_r(matrix[i][j], value, ROUND_NOT_NEEDED);
        if (!matrix.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000762
*/
template <typename Raw>
bool
db_matrix_extent_type() {
  using N = Checked_Number<Raw, Extended_Number_Policy>;
  using Tested_Matrix = DB_Matrix<N>;
  const dimension_type maximum = std::min(Tested_Matrix::max_num_rows(),
                                       Tested_Matrix::max_num_columns());
  for (dimension_type unsupported : {maximum + 1, not_a_dimension()}) {
    Tested_Matrix target(1);
    std::istringstream malformed(std::to_string(unsupported) + " END");
    std::string suffix;
    if (target.ascii_load(malformed) || !(malformed >> suffix)
        || suffix != "END") {
      return false;
    }
    for (dimension_type small : {0U, 1U, 3U}) {
      const Tested_Matrix source(small);
      std::ostringstream output;
      source.ascii_dump(output);
      std::istringstream replacement(output.str() + " END");
      if (!target.ascii_load(replacement) || !target.OK() || target != source
          || !(replacement >> suffix) || suffix != "END") {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000762 Reject unsupported decoded extents before payload
 * access and check complete small-matrix replacement and following input.
 */
bool
db_matrix_rejects_unsupported_extents() {
  bool ok = db_matrix_extent_type<mpq_class>()
    && db_matrix_extent_type<long long>();
#if PPL_SUPPORTED_DOUBLE
  ok = db_matrix_extent_type<double>() && ok;
#endif
  return ok;
}

} // namespace

BEGIN_MAIN
DO_TEST(construction_copy_assignment_and_exchange);
DO_TEST(upward_conversion_uses_each_original_coordinate);
DO_TEST(row_ranges_are_const_borrowed_forward_positions);
DO_TEST(square_dimension_histories_match_independent_arrays);
DO_TEST(value_records_and_human_presentation);
DO_TEST(exact_distance_meanings_and_result_overlaps);
DO_TEST(native_workspaces_preserve_directed_metric_meaning);
DO_TEST(storage_accounting_and_diagnostic_domains);
DO_TEST(db_matrix_rejects_unsupported_extents);
END_MAIN

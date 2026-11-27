/* Internal octagonal matrix records, diagnostics and physical-array metrics.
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
#include "boxallocationfixture.hh"
#include "OR_Matrix_defs.hh"
#include <array>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <limits>

namespace {

/*!
  @verifies PPL-SPEC-000791
  @verifies PPL-SPEC-000792
  @verifies PPL-SPEC-000793
  @verifies PPL-SPEC-000794
  @verifies PPL-SPEC-000795
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000791
  @verifies PPL-SPEC-000792
  @verifies PPL-SPEC-000793
  @verifies PPL-SPEC-000794
  @verifies PPL-SPEC-000795
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
using Matrix = OR_Matrix<Number>;

/*!
  \brief Capture octagonal matrix diagnostics with scoped stream restoration.
  @verifies PPL-SPEC-000793
  @verifies PPL-SPEC-000795
*/
struct Diagnostic_Capture {
  std::ostringstream text;
  std::streambuf* previous;

  /*!
    \brief Capture octagonal matrix diagnostics with scoped stream
      restoration.
    @verifies PPL-SPEC-000793
    @verifies PPL-SPEC-000795
  */
  Diagnostic_Capture() : previous(std::cerr.rdbuf(text.rdbuf())) {
  }

  /*!
    \brief Capture octagonal matrix diagnostics with scoped stream
      restoration.
    @verifies PPL-SPEC-000793
    @verifies PPL-SPEC-000795
  */
  ~Diagnostic_Capture() {
    std::cerr.rdbuf(previous);
  }
};

/*!
  \brief Inject octagonal matrix output-delivery failure.
  @verifies PPL-SPEC-000793
*/
struct Rejecting_Buffer : std::streambuf {
  /*!
    \brief Inject octagonal matrix output-delivery failure.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000793
  */
  int_type
  overflow(int_type) override {
    return traits_type::eof();
  }
};

/*!
  @verifies PPL-SPEC-000791
  @verifies PPL-SPEC-000792
  @verifies PPL-SPEC-000793
  @verifies PPL-SPEC-000794
  @verifies PPL-SPEC-000795
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
Number&
cell(Matrix& m, unsigned i) {
  return *(m.element_begin() + i);
}

/*!
  @verifies PPL-SPEC-000791
  @verifies PPL-SPEC-000792
  @verifies PPL-SPEC-000793
*/
template <typename Raw>
bool
native_value_record() {
  using N = Checked_Number<Raw, Extended_Number_Policy>;
  OR_Matrix<N> source(1), restored(0);
  const std::array<Raw, 4> values{
    {std::nextafter(Raw(1), Raw(2)), std::numeric_limits<Raw>::max(),
     -std::numeric_limits<Raw>::denorm_min(), -Raw(0)}};
  for (unsigned i = 0; i != 4; ++i) {
    assign_r(*(source.element_begin() + i), values[i], ROUND_NOT_NEEDED);
  }
  std::ostringstream text;
  text << std::setprecision(1);
  source.ascii_dump(text);
  text << "NEXT";
  std::istringstream input(text.str());
  if (!restored.ascii_load(input) || restored != source) {
    return false;
  }
  std::string next;
  return bool(input >> next) && next == "NEXT";
}

/*!
  @verifies PPL-SPEC-000791
  @verifies PPL-SPEC-000792
  @verifies PPL-SPEC-000793
*/
template <typename Raw>
bool
inexact_input_rejected() {
  using N = Checked_Number<Raw, Extended_Number_Policy>;
  for (const char* token : {"1/3", "-1/3"}) {
    OR_Matrix<N> target(0);
    std::istringstream inexact(std::string("1 ") + token + " 11 13 17");
    if (target.ascii_load(inexact)) {
      return false;
    }
    std::istringstream exact("1 7 11 13 17 NEXT");
    if (!target.ascii_load(exact) || !target.OK() || target[1][1] != 17) {
      return false;
    }
    std::string next;
    if (!(exact >> next) || next != "NEXT") {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000791 Checks exact mathematical frames, zero and
   positive space dimensions and native scalar boundaries at low output
   precision.
    @verifies PPL-SPEC-000792 Checks exact physical payload count, independent
   loaded values and following-frame preservation.
    @verifies PPL-SPEC-000793 Checks independent physical-row text, stream
   identity and captured convenience channels.
*/
bool
value_records_presentation_and_native_boundaries() {
  Matrix source(2), empty(0);
  const std::array<const char*, 12> tokens{{"1/3", "-5/7", "+inf", "11/13",
                                            "-17", "19", "-23", "29", "-31",
                                            "37", "-41", "43"}};
  for (unsigned i = 0; i != 12; ++i) {
    if (i != 2) {
      assign_r(cell(source, i), mpq_class(tokens[i]), ROUND_NOT_NEEDED);
    }
  }
  const std::string rows =
    "1/3 -5/7 \n+inf 11/13 \n-17 19 -23 29 \n-31 37 -41 43 \n";
  std::ostringstream text;
  source.ascii_dump(text);
  empty.ascii_dump(text);
  text << "NEXT";
  if (text.str() != std::string("2 \n") + rows + "0 \nNEXT") {
    return false;
  }
  Matrix restored(0), restored_empty(4);
  std::istringstream input(text.str());
  if (!restored.ascii_load(input) || restored != source ||
      !restored_empty.ascii_load(input) ||
      restored_empty.space_dimension() != 0) {
    return false;
  }
  std::string next;
  if (!(input >> next) || next != "NEXT") {
    return false;
  }
  std::ostringstream human;
  if (&(IO_Operators::operator<<(human, source)) != &human ||
      human.str() != rows) {
    return false;
  }
  {
    Diagnostic_Capture capture;
    source.print();
    if (capture.text.str() != rows) {
      return false;
    }
  }
  {
    Diagnostic_Capture capture;
    source.ascii_dump();
    if (capture.text.str() != std::string("2 \n") + rows) {
      return false;
    }
  }
  std::ostringstream blank;
  IO_Operators::operator<<(blank, empty);
  if (!blank.str().empty()) {
    return false;
  }
  for (bool framed : {false, true}) {
    Rejecting_Buffer buffer;
    std::ostream bad(&buffer);
    bad.exceptions(std::ios::badbit);
    bool caught = false;
    try {
      if (framed) {
        source.ascii_dump(bad);
      } else {
        IO_Operators::operator<<(bad, source);
      }
    } catch (const std::ios_base::failure&) {
      caught = true;
    }
    if (!caught || source != restored) {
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

/*! @verifies PPL-SPEC-000792 Checks every rejected prefix/token position,
 * complete independent recovery and source payload ownership.
 */
bool
complete_payload_rejections_and_owned_reload() {
  const std::array<int, 12> literal{
    {-2, 5, 1, -7, 2, -3, 4, -5, 6, -7, 8, -9}};
  for (const char* header : {"", " \t\n", "not-a-dimension", "-0"}) {
    Matrix target(2);
    std::istringstream bad(header);
    if (target.ascii_load(bad)) {
      return false;
    }
  }
  for (unsigned prefix = 0; prefix != 12; ++prefix) {
    std::ostringstream text;
    text << "2 ";
    for (unsigned i = 0; i < prefix; ++i) {
      text << literal[i] << ' ';
    }
    Matrix target(1);
    std::istringstream input(text.str());
    if (target.ascii_load(input)) {
      return false;
    }
  }
  for (unsigned position = 0; position != 12; ++position) {
    for (const char* invalid : {"nan", "-inf", "not-a-value"}) {
      std::ostringstream text;
      text << "2 ";
      for (unsigned i = 0; i != 12; ++i) {
        if (i == position) {
          text << invalid;
        } else {
          text << literal[i];
        }
        text << ' ';
      }
      Matrix target(1);
      std::istringstream input(text.str());
      if (target.ascii_load(input)) {
        return false;
      }
      std::istringstream valid("1 3 -5 7 11 NEXT");
      if (!target.ascii_load(valid) || !target.OK() ||
          target.space_dimension() != 1 || cell(target, 0) != 3 ||
          cell(target, 1) != -5 || cell(target, 2) != 7 ||
          cell(target, 3) != 11) {
        return false;
      }
    }
  }
  Matrix survivor(0);
  {
    Matrix target(0);
    std::istringstream text("1 1/3 -5/7 +inf 11/13");
    if (!target.ascii_load(text)) {
      return false;
    }
    survivor = target;
    assign_r(cell(target, 0), 17, ROUND_NOT_NEEDED);
  }
  return cell(survivor, 0) == mpq_class(1, 3) &&
         cell(survivor, 1) == mpq_class(-5, 7) &&
         is_plus_infinity(cell(survivor, 2)) &&
         cell(survivor, 3) == mpq_class(11, 13);
}

/*!
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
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

/*! @verifies PPL-SPEC-000796 Checks independent rational sums and every
   stored physical coordinate.
    @verifies PPL-SPEC-000797 Checks independent known-root rational-grid
   bounds and both requested directions.
    @verifies PPL-SPEC-000798 Checks literal maximum differences without
   counting unstored symmetric cells.
    @verifies PPL-SPEC-000799 Checks every admitted result overlap and input
   order, dimension rejection before updates and identical owners.
*/
bool
all_physical_metric_coordinates_aliases_and_boundaries() {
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
    for (unsigned coordinate = 0; coordinate != 12; ++coordinate) {
      for (unsigned metric = 0; metric != 3; ++metric) {
        for (unsigned alias = 0; alias != 5; ++alias) {
          for (bool reversed : {false, true}) {
            for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
              for (int translation : {-7, 7}) {
                Matrix x(2), y(2);
                const unsigned other = (coordinate + 1) % 12;
                mpq_class first(triple.a, 5), second(triple.b, 5);
                first.canonicalize();
                second.canonicalize();
                const mpq_class shifted_first = first + translation,
                                shifted_second = second + translation;
                assign_r(cell(x, coordinate), shifted_first,
                         ROUND_NOT_NEEDED);
                assign_r(cell(y, coordinate), translation, ROUND_NOT_NEEDED);
                assign_r(cell(x, other), translation, ROUND_NOT_NEEDED);
                assign_r(cell(y, other), shifted_second, ROUND_NOT_NEEDED);
                Number output, a, b, c;
                Number& result = alias == 0   ? output
                                 : alias == 1 ? a
                                 : alias == 2 ? b
                                 : alias == 3 ? c
                                              : cell(x, coordinate);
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
                  if (dir == ROUND_UP) {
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
                              reversed ? x : y, dir, a, b, c) ||
                    result != expected) {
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
    Matrix empty(0), one(1), two(2);
    Number result, a, b, c;
    if (!distance(metric, result, empty, empty, ROUND_DOWN, a, b, c) ||
        result != 0) {
      return false;
    }
    assign_r(result, 17, ROUND_NOT_NEEDED);
    assign_r(a, 23, ROUND_NOT_NEEDED);
    assign_r(b, 29, ROUND_NOT_NEEDED);
    assign_r(c, 31, ROUND_NOT_NEEDED);
    if (distance(metric, result, empty, one, ROUND_UP, a, b, c) ||
        result != 17 || a != 23 || b != 29 || c != 31) {
      return false;
    }
    if (!distance(metric, result, one, one, ROUND_UP, a, b, c) ||
        result != 0) {
      return false;
    }
    for (unsigned coordinate = 0; coordinate != 12; ++coordinate) {
      Matrix changed(2);
      assign_r(cell(changed, coordinate), 7, ROUND_NOT_NEEDED);
      if (!distance(metric, result, two, changed, ROUND_UP, a, b, c) ||
          !is_plus_infinity(result) ||
          !distance(metric, result, changed, two, ROUND_DOWN, a, b, c) ||
          !is_plus_infinity(result)) {
        return false;
      }
    }
  }
  using Integer = Checked_Number<mpz_class, Extended_Number_Policy>;
  OR_Matrix<Integer> x(1), y(1);
  assign_r(x[0][0], 1, ROUND_NOT_NEEDED);
  assign_r(y[0][0], 0, ROUND_NOT_NEEDED);
  assign_r(x[1][1], 1, ROUND_NOT_NEEDED);
  assign_r(y[1][1], 0, ROUND_NOT_NEEDED);
  Integer result, a, b, c;
  return euclidean_distance_assign(result, x, y, ROUND_DOWN, a, b, c) &&
         result == 1 &&
         euclidean_distance_assign(result, x, y, ROUND_UP, a, b, c) &&
         result == 2;
}

/*!
  @verifies PPL-SPEC-000796
  @verifies PPL-SPEC-000797
  @verifies PPL-SPEC-000798
  @verifies PPL-SPEC-000799
*/
template <typename Raw>
bool
native_workspace() {
  using N = Checked_Number<Raw, Extended_Number_Policy>;
  OR_Matrix<N> x(1), y(1);
  assign_r(x[0][0], 1, ROUND_NOT_NEEDED);
  assign_r(y[0][0], 0, ROUND_NOT_NEEDED);
  assign_r(x[1][1], 1, ROUND_NOT_NEEDED);
  assign_r(y[1][1], 0, ROUND_NOT_NEEDED);
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
    N result, a, b, c;
    if (!rectilinear_distance_assign(result, x, y, dir, a, b, c) ||
        result != 2 ||
        !l_infinity_distance_assign(result, x, y, dir, a, b, c) ||
        result != 1 ||
        !euclidean_distance_assign(result, x, y, dir, a, b, c) ||
        is_plus_infinity(result) || is_not_a_number(result) || result <= 0) {
      return false;
    }
    Number exact;
    assign_r(exact, result, ROUND_NOT_NEEDED);
    const mpq_class square = exact.raw_value() * exact.raw_value();
    if (dir == ROUND_DOWN ? square > 2 : square < 2) {
      return false;
    }
  }
  Matrix exact_x(1), exact_y(1);
  assign_r(exact_x[0][0], 3, ROUND_NOT_NEEDED);
  assign_r(exact_y[0][0], 0, ROUND_NOT_NEEDED);
  assign_r(exact_x[1][1], 0, ROUND_NOT_NEEDED);
  assign_r(exact_y[1][1], 4, ROUND_NOT_NEEDED);
  for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
    N result, a, b, c;
    if (!rectilinear_distance_assign(result, exact_x, exact_y, dir, a, b,
                                     c) ||
        result != 7 ||
        !euclidean_distance_assign(result, exact_x, exact_y, dir, a, b, c) ||
        result != 5 ||
        !l_infinity_distance_assign(result, exact_x, exact_y, dir, a, b, c) ||
        result != 4) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000796
    @verifies PPL-SPEC-000797
    @verifies PPL-SPEC-000798
    @verifies PPL-SPEC-000799 Checks supported native temporary/result types
   using exact rational enclosure oracles.
*/
bool
native_directed_workspaces() {
  bool good = true;
#if PPL_SUPPORTED_FLOAT
  good = native_workspace<float>() && good;
#endif
#if PPL_SUPPORTED_DOUBLE
  good = native_workspace<double>() && good;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  good = native_workspace<long double>() && good;
#endif
  return good;
}

/*!
  \brief Instrument selected coefficient validity in octagonal matrix checks.
  @verifies PPL-SPEC-000795
*/
class Validated : public Checked_Number<int, Extended_Number_Policy> {
  using Base = Checked_Number<int, Extended_Number_Policy>;

public:
  bool valid = true;
  /*!
    \brief Instrument selected coefficient validity in octagonal matrix
      checks.
    @verifies PPL-SPEC-000795
  */
  Validated() = default;

  /*!
    \brief Instrument selected coefficient validity in octagonal matrix
      checks.
    \param value Input value inspected or supplied by this control.
    \param dir Rounding request passed to the numerical operation.
    @verifies PPL-SPEC-000795
  */
  Validated(const Plus_Infinity& value, Rounding_Dir dir) : Base(value, dir) {
  }

  /*!
    \brief Instrument selected coefficient validity in octagonal matrix
      checks.
    \return Observed or independently modeled condition used by this control.
    @verifies PPL-SPEC-000795
  */
  bool
  OK() const {
    return valid && Base::OK();
  }
};
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
Result
assign_r(Validated& target, const Plus_Infinity& value, Rounding_Dir dir) {
  return assign_r(
    static_cast<Checked_Number<int, Extended_Number_Policy>&>(target), value,
    dir);
}
#endif

/*! @verifies PPL-SPEC-000794 Checks tight backing allocation and live-payload
   accounting plus wrapper size and lower bounds after capacity changes.
    @verifies PPL-SPEC-000795 Checks every stored diagnostic coordinate and
   recovery before ordinary access.
*/
bool
tight_storage_accounting_and_coefficient_checks() {
  for (dimension_type n = 0; n != 5; ++n) {
    Matrix m(n);
    const dimension_type count = 2 * n * (n + 1);
#if PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
    DB_Row<Number> witness(count, count);
#else
    const dimension_type actual_capacity = count == 0 ? 1 : count;
    DB_Row<Number> witness(count, actual_capacity);
#endif
    if (m.external_memory_in_bytes() != witness.external_memory_in_bytes(
#if PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
                                          count
#else
                                          actual_capacity
#endif
                                          ) ||
        m.total_memory_in_bytes() != sizeof(m) + m.external_memory_in_bytes())
      return false;
    if (n) {
      mpz_class big(1);
      big <<= 1537;
      assign_r(cell(m, 0), big, ROUND_NOT_NEEDED);
      assign_r(witness[0], big, ROUND_NOT_NEEDED);
      if (m.external_memory_in_bytes() != witness.external_memory_in_bytes(
#if PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
                                            count
#else
                                            actual_capacity
#endif
                                            ))
        return false;
      const Matrix copy(m);
      memory_size_type visible = 0;
      for (auto i = copy.element_begin(), end = copy.element_end(); i != end;
           ++i) {
        visible += Parma_Polyhedra_Library::external_memory_in_bytes(*i);
      }
      if (copy.external_memory_in_bytes() < visible) {
        return false;
      }
    }
    m.shrink(0);
    if (!m.OK() || m.total_memory_in_bytes() !=
                     sizeof(m) + m.external_memory_in_bytes()) {
      return false;
    }
  }
  using Native = Checked_Number<int, Extended_Number_Policy>;
  OR_Matrix<Native> m(3);
  for (unsigned coordinate = 0; coordinate != 24; ++coordinate) {
    Native& coefficient = *(m.element_begin() + coordinate);
    assign_r(coefficient, NOT_A_NUMBER, ROUND_IGNORE);
    {
      Diagnostic_Capture capture;
      if (m.OK()) {
        return false;
      }
    }
    assign_r(coefficient, MINUS_INFINITY, ROUND_NOT_NEEDED);
    if (!m.OK()) {
      return false;
    }
    assign_r(coefficient, 0, ROUND_NOT_NEEDED);
    if (!m.OK()) {
      return false;
    }
  }
  OR_Matrix<Validated> selected(2);
  for (unsigned coordinate = 0; coordinate != 12; ++coordinate) {
    Validated& coefficient = *(selected.element_begin() + coordinate);
    coefficient.valid = false;
    if (selected.OK()) {
      return false;
    }
    coefficient.valid = true;
    if (!selected.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000794
*/
memory_size_type
actual_matrix_payload(const Matrix& matrix) {
  memory_size_type result = 0;
  for (auto i = matrix.element_begin(), end = matrix.element_end(); i != end;
       ++i) {
    const mpq_class& raw = i->raw_value();
    result += memory_size_type(raw.get_num_mpz_t()[0]._mp_alloc +
                               raw.get_den_mpz_t()[0]._mp_alloc) *
              sizeof(mp_limb_t);
  }
  return result;
}

#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
memory_size_type
scalar_matrix_payload(const Number& value) {
  const mpq_class& raw = value.raw_value();
  return memory_size_type(raw.get_num_mpz_t()[0]._mp_alloc +
                          raw.get_den_mpz_t()[0]._mp_alloc) *
         sizeof(mp_limb_t);
}

#endif

/*! @verifies PPL-SPEC-000794 Checks observed backing bytes through copies,
    retained capacity, shrinkage and zero-dimensional physical-tail storage.
 */
bool
retained_capacity_reports_owned_matrix_storage() {
  if (Box_Allocation::live_bytes() != 0 || Box_Allocation::exhausted) {
    return false;
  }
  mpz_class numerator(1);
  numerator <<= 1025;
  const mpq_class large(numerator, 17);
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
  const Number default_element;
#endif
  {
    Box_Allocation::Observe observe;
    Matrix source(2);
    source.element_begin()->raw_value() = large;
    const memory_size_type source_backing = Box_Allocation::live_bytes();
    if (source.external_memory_in_bytes() !=
        source_backing + actual_matrix_payload(source)) {
      return false;
    }
    Matrix copy(source);
    const memory_size_type copy_backing =
      Box_Allocation::live_bytes() - source_backing;
    if (copy.external_memory_in_bytes() !=
          copy_backing + actual_matrix_payload(copy) ||
        copy.total_memory_in_bytes() !=
          sizeof(copy) + copy.external_memory_in_bytes()) {
      return false;
    }
    copy.shrink(1);
    if (Box_Allocation::live_bytes() != source_backing + copy_backing ||
        copy.external_memory_in_bytes() !=
          copy_backing + actual_matrix_payload(copy)) {
      return false;
    }
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
    const memory_size_type first_payload =
      scalar_matrix_payload(*copy.element_begin());
#endif
    copy.shrink(0);
    const memory_size_type shrunk = copy_backing
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
                                    + first_payload
#endif
      ;
    if (copy.external_memory_in_bytes() != shrunk ||
        Box_Allocation::live_bytes() != source_backing + copy_backing ||
        source.element_begin()->raw_value() != large) {
      return false;
    }
    Matrix empty(0);
    const memory_size_type empty_backing =
      Box_Allocation::live_bytes() - source_backing - copy_backing;
    const memory_size_type empty_expected =
      empty_backing
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
      + scalar_matrix_payload(default_element)
#endif
      ;
    if (empty.external_memory_in_bytes() != empty_expected ||
        empty.total_memory_in_bytes() != sizeof(empty) + empty_expected) {
      return false;
    }
  }
  return Box_Allocation::live_bytes() == 0 && !Box_Allocation::exhausted;
}

/*!
  @verifies PPL-SPEC-000772
  @verifies PPL-SPEC-000800
*/
mpz_class
dimension_integer(dimension_type value) {
  mpz_class result;
  mpz_import(result.get_mpz_t(), 1, 1, sizeof(value), 0, 0, &value);
  return result;
}

/*!
  @verifies PPL-SPEC-000800
*/
dimension_type
dimension_native(const mpz_class& value) {
  dimension_type result = 0;
  std::size_t count = 0;
  mpz_export(&result, &count, 1, sizeof(result), 0, 0, value.get_mpz_t());
  return result;
}

/*!
  @verifies PPL-SPEC-000800
*/
bool
root_matches_exact_integer(const mpz_class& value) {
  const mpz_class maximum =
    dimension_integer(std::numeric_limits<dimension_type>::max());
  if (value < 0 || value > maximum) {
    return true;
  }
  mpz_class expected;
  mpz_sqrt(expected.get_mpz_t(), value.get_mpz_t());
  const dimension_type input = dimension_native(value);
  const mpz_class actual =
    dimension_integer(Parma_Polyhedra_Library::isqrt(input));
  return actual == expected && actual * actual <= value &&
         (actual + 1) * (actual + 1) > value;
}

/*! @verifies PPL-SPEC-000800 Checks full-width square roots against
   independent arbitrary-precision roots and square inequalities without
   allocating rows. */
bool
full_width_integer_roots_match_exact_squares() {
  for (dimension_type value = 0; value != 513; ++value) {
    if (!root_matches_exact_integer(dimension_integer(value))) {
      return false;
    }
  }
  const unsigned digits = std::numeric_limits<dimension_type>::digits;
  for (unsigned bit = 0; bit != digits; ++bit) {
    const mpz_class power = mpz_class(1) << bit;
    for (int neighbor : {-1, 0, 1}) {
      if (!root_matches_exact_integer(power + neighbor) ||
          !root_matches_exact_integer(power * power + neighbor)) {
        return false;
      }
    }
  }
  const mpz_class maximum =
    dimension_integer(std::numeric_limits<dimension_type>::max());
  mpz_class last_root;
  mpz_sqrt(last_root.get_mpz_t(), maximum.get_mpz_t());
  for (int neighbor : {-1, 0, 1}) {
    if (!root_matches_exact_integer(last_root * last_root + neighbor) ||
        !root_matches_exact_integer(maximum + neighbor)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000772
*/
template <typename Scalar>
bool
supported_matrix_bound_fits_storage() {
  const dimension_type rows = OR_Matrix<Scalar>::max_num_rows();
  const mpz_class n = dimension_integer(rows);
  const mpz_class capacity = dimension_integer(DB_Row<Scalar>::max_size());
  const mpz_class maximum =
    dimension_integer(std::numeric_limits<dimension_type>::max());
  return rows >= 2 && rows % 2 == 0 && n * (n + 2) <= 2 * capacity &&
         (n + 1) * (n + 1) <= maximum;
}

/*! @verifies PPL-SPEC-000772 Checks supported row bounds against independent
    storage-count and endpoint-index inequalities, including one-byte storage.
 */
bool
supported_row_bounds_fit_capacity_and_indexing() {
  using Signed_Byte = Checked_Number<signed char, Extended_Number_Policy>;
  using Unsigned_Byte = Checked_Number<unsigned char, Extended_Number_Policy>;
  static_assert(sizeof(Signed_Byte) == 1 && sizeof(Unsigned_Byte) == 1);
#ifndef PPL_NDEBUG
  using Policy = Debug_WRD_Extended_Number_Policy;
#else
  using Policy = WRD_Extended_Number_Policy;
#endif
  bool good =
    supported_matrix_bound_fits_storage<Signed_Byte>() &&
    supported_matrix_bound_fits_storage<Unsigned_Byte>() &&
    supported_matrix_bound_fits_storage<Number>() &&
    supported_matrix_bound_fits_storage<
      Checked_Number<mpz_class, Extended_Number_Policy>>() &&
    supported_matrix_bound_fits_storage<
      Checked_Number<signed char, Policy>>() &&
    supported_matrix_bound_fits_storage<Checked_Number<short, Policy>>() &&
    supported_matrix_bound_fits_storage<Checked_Number<int, Policy>>() &&
    supported_matrix_bound_fits_storage<
      Checked_Number<long long, Policy>>() &&
    supported_matrix_bound_fits_storage<
      Checked_Number<mpz_class, Policy>>() &&
    supported_matrix_bound_fits_storage<Checked_Number<mpq_class, Policy>>();
#if PPL_SUPPORTED_FLOAT
  good =
    supported_matrix_bound_fits_storage<Checked_Number<float, Policy>>() &&
    good;
#endif
#if PPL_SUPPORTED_DOUBLE
  good =
    supported_matrix_bound_fits_storage<Checked_Number<double, Policy>>() &&
    good;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  good = supported_matrix_bound_fits_storage<
           Checked_Number<long double, Policy>>() &&
         good;
#endif
  return good;
}


/*!
  @verifies PPL-SPEC-000792
*/
template <typename Raw>
bool
or_matrix_extent_type() {
  using N = Checked_Number<Raw, Extended_Number_Policy>;
  using Tested_Matrix = OR_Matrix<N>;
  const dimension_type maximum = Tested_Matrix::max_num_rows()/2;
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

/*! @verifies PPL-SPEC-000792 Reject unsupported decoded extents before payload
 * access and check complete small-matrix replacement and following input.
 */
bool
or_matrix_rejects_unsupported_extents() {
  bool ok = or_matrix_extent_type<mpq_class>()
    && or_matrix_extent_type<long long>();
#if PPL_SUPPORTED_DOUBLE
  ok = or_matrix_extent_type<double>() && ok;
#endif
  return ok;
}

} // namespace

BEGIN_MAIN
DO_TEST(value_records_presentation_and_native_boundaries);
DO_TEST(complete_payload_rejections_and_owned_reload);
DO_TEST(all_physical_metric_coordinates_aliases_and_boundaries);
DO_TEST(native_directed_workspaces);
DO_TEST(tight_storage_accounting_and_coefficient_checks);
DO_TEST(retained_capacity_reports_owned_matrix_storage);
DO_TEST(full_width_integer_roots_match_exact_squares);
DO_TEST(supported_row_bounds_fit_capacity_and_indexing);
DO_TEST(or_matrix_rejects_unsupported_extents);
END_MAIN

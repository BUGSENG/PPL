/* Test DB matrix values and recovery after failed growth.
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
#include "throw_on_allocation.hh"
#include <sstream>
#include <array>
#include <string>

namespace {
// A row copy can throw even when the matrix allocation already succeeded.
class Throwing_Number
  : public Checked_Number<int, Extended_Number_Policy> {
  using Base = Checked_Number<int, Extended_Number_Policy>;
  static void check_construction() {
    if (remaining_constructions == 0)
      throw std::runtime_error("coefficient construction failure");
    if (remaining_constructions > 0)
      --remaining_constructions;
  }
  static void check_copy() {
    if (remaining_copies == 0)
      throw std::runtime_error("coefficient copy failure");
    if (remaining_copies > 0)
      --remaining_copies;
  }
public:
  static int remaining_constructions;
  static int remaining_copies;
  static unsigned live;
  [[maybe_unused]] Throwing_Number() : Base() { ++live; }
  Throwing_Number(const Plus_Infinity& value, Rounding_Dir dir)
    : Base(value, dir) {
    check_construction();
    ++live;
  }
  Throwing_Number(const Throwing_Number& other) : Base(other) {
    check_copy();
    ++live;
  }
  [[maybe_unused]] Throwing_Number& operator=(const Throwing_Number& other) {
    check_copy();
    Base::operator=(static_cast<const Base&>(other));
    return *this;
  }
  ~Throwing_Number() { --live; }

  // Without zero-length arrays, a row's first object is preconstructed.
  // Assigning its initial infinity must consume the same failure point
  // as constructing each logical coefficient in the other layout.
  friend Result assign_r(Throwing_Number& to, const Plus_Infinity& value,
                         const Rounding_Dir dir) {
    check_construction();
    return Parma_Polyhedra_Library::assign_r(static_cast<Base&>(to), value, dir);
  }
};
int Throwing_Number::remaining_constructions = -1;
int Throwing_Number::remaining_copies = -1;
unsigned Throwing_Number::live = 0;

template <typename T>
bool repeated_growth() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  DB_Matrix<Number> matrix(0);
  dimension_type old_size = 0;
  for (dimension_type size : {1U, 2U, 3U, 4U, 7U, 8U, 17U, 33U}) {
    matrix.grow(size);
    if (!matrix.OK() || matrix.num_rows() != size)
      return false;
    for (dimension_type i = 0; i < size; ++i)
      for (dimension_type j = 0; j < size; ++j) {
        if (i < old_size && j < old_size) {
          if (matrix[i][j] != static_cast<int>(i*3+j))
            return false;
        }
        else {
          if (!is_plus_infinity(matrix[i][j]))
            return false;
          assign_r(matrix[i][j], static_cast<int>(i*3+j), ROUND_NOT_NEEDED);
        }
      }
    old_size = size;
  }
  matrix.grow(old_size);
  return matrix.OK();
}

bool growth_values() {
  bool result = repeated_growth<mpq_class>() && repeated_growth<mpz_class>()
    && repeated_growth<int>();
#if PPL_SUPPORTED_DOUBLE
  result = result && repeated_growth<double>();
#endif // PPL_SUPPORTED_DOUBLE
  return result;
}

bool allocation_failures(const dimension_type old_size,
                         const dimension_type new_size,
                         const bool reserve_rows,
                         const bool no_copy,
                         const unsigned min_failures,
                         const bool empty_constructor = false) {
  using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
  using Matrix = DB_Matrix<Number>;
  bool reached_success = false;
  unsigned failed = 0;
  for (long step = 0; step < 100; ++step) {
    Matrix matrix(reserve_rows
                  ? (empty_constructor ? Matrix(0) : Matrix())
                  : Matrix(old_size));
    if (reserve_rows)
      matrix.grow(old_size);
    for (dimension_type i = 0; i < old_size; ++i)
      for (dimension_type j = 0; j < old_size; ++j)
        assign_r(matrix[i][j], static_cast<int>(i*3+j), ROUND_NOT_NEEDED);
    const long before = Test_Allocation::outstanding;
    bool caught = false;
    Test_Allocation::countdown = step;
    try {
      if (no_copy)
        matrix.resize_no_copy(new_size);
      else
        matrix.grow(new_size);
    }
    catch (const std::bad_alloc&) { caught = true; }
    Test_Allocation::countdown = -1;
    if (!caught) {
      reached_success = matrix.OK() && matrix.num_rows() == new_size;
      break;
    }
    ++failed;
    if (!matrix.OK() || matrix.num_rows() != old_size
        || Test_Allocation::outstanding != before)
      return false;
    for (dimension_type i = 0; i < old_size; ++i)
      for (dimension_type j = 0; j < old_size; ++j)
        if (matrix[i][j] != static_cast<int>(i*3+j))
          return false;
    if (no_copy)
      matrix.resize_no_copy(new_size);
    else
      matrix.grow(new_size);
    if (!matrix.OK() || matrix.num_rows() != new_size)
      return false;
  }
  return reached_success && failed >= min_failures;
}

bool in_place_allocation_failures() {
  // Growing from an empty matrix leaves room for more row objects.
  // Exercise failure in both the first and a later newly appended row.
  return allocation_failures(1, 2, true, false, 1, true)
    && allocation_failures(1, 3, true, false, 2);
}

bool row_vector_allocation_failures() {
  // Direct construction has spare columns but no spare row objects.
  return allocation_failures(1, 3, false, false, 3);
}

bool allocation_failures() {
  // Exhausting column capacity must allocate and copy the entire matrix.
  return allocation_failures(4, 19, false, false, 19);
}

bool resize_allocation_failures() {
  return allocation_failures(1, 2, true, true, 1, true)
    && allocation_failures(1, 3, true, true, 2)
    && allocation_failures(1, 3, false, true, 3)
    && allocation_failures(4, 19, false, true, 19);
}

bool coefficient_construction_failures(const dimension_type old_size,
                                       const bool reserve_rows,
                                       const bool no_copy) {
  using Matrix = DB_Matrix<Throwing_Number>;
  const dimension_type new_size = old_size + 2;
  const int constructions = static_cast<int>(new_size*new_size
                                             - old_size*old_size);
  // Fail in each new row, then during expansion of the existing rows.
  for (int step = 0; step <= constructions; ++step) {
    {
      Matrix matrix(reserve_rows ? Matrix() : Matrix(old_size));
      if (reserve_rows)
        matrix.grow(old_size);
      for (dimension_type i = 0; i < old_size; ++i)
        for (dimension_type j = 0; j < old_size; ++j)
          matrix[i][j].raw_value() = static_cast<int>(i*3+j);
      const unsigned live_before = Throwing_Number::live;
      const long allocations_before = Test_Allocation::outstanding;
      bool caught = false;
      Throwing_Number::remaining_constructions = step;
      try {
        if (no_copy)
          matrix.resize_no_copy(new_size);
        else
          matrix.grow(new_size);
      }
      catch (const std::runtime_error&) { caught = true; }
      Throwing_Number::remaining_constructions = -1;
      if (caught != (step < constructions))
        return false;
      if (caught) {
        if (!matrix.OK() || matrix.num_rows() != old_size
            || Throwing_Number::live != live_before
            || Test_Allocation::outstanding != allocations_before)
          return false;
        for (dimension_type i = 0; i < old_size; ++i)
          for (dimension_type j = 0; j < old_size; ++j)
            if (matrix[i][j].raw_value() != static_cast<int>(i*3+j))
              return false;
        if (no_copy)
          matrix.resize_no_copy(new_size);
        else
          matrix.grow(new_size);
      }
      if (!matrix.OK() || matrix.num_rows() != new_size
          || Throwing_Number::live != new_size*new_size)
        return false;
      for (dimension_type i = 0; i < new_size; ++i)
        for (dimension_type j = 0; j < new_size; ++j) {
          if (i < old_size && j < old_size) {
            if (matrix[i][j].raw_value() != static_cast<int>(i*3+j))
              return false;
          }
          else if (!is_plus_infinity(matrix[i][j]))
              return false;
        }
    }
    if (Throwing_Number::live != 0)
      return false;
  }
  return true;
}

bool coefficient_construction_failures() {
  for (dimension_type size : {1U, 2U})
    if (!coefficient_construction_failures(size, true, false)
        || !coefficient_construction_failures(size, false, false)
        || !coefficient_construction_failures(size, true, true)
        || !coefficient_construction_failures(size, false, true))
      return false;
  return true;
}

bool coefficient_copy_failures() {
  for (int step = 0; step < 16; ++step) {
    {
      DB_Matrix<Throwing_Number> matrix(4);
      for (dimension_type i = 0; i < 4; ++i)
        for (dimension_type j = 0; j < 4; ++j)
          matrix[i][j].raw_value() = static_cast<int>(i*3+j);
      const unsigned live_before = Throwing_Number::live;
      bool caught = false;
      Throwing_Number::remaining_copies = step;
      try { matrix.grow(19); }
      catch (const std::runtime_error&) { caught = true; }
      Throwing_Number::remaining_copies = -1;
      if (!caught || !matrix.OK() || matrix.num_rows() != 4
          || Throwing_Number::live != live_before)
        return false;
      for (dimension_type i = 0; i < 4; ++i)
        for (dimension_type j = 0; j < 4; ++j)
          if (matrix[i][j].raw_value() != static_cast<int>(i*3+j))
            return false;
      matrix.grow(19);
      if (!matrix.OK())
        return false;
    }
    if (Throwing_Number::live != 0)
      return false;
  }
  return true;
}

class Swap_Only_Control {
  const long previous_allocation_countdown;
  const int previous_copy_countdown;
public:
  Swap_Only_Control()
    : previous_allocation_countdown(Test_Allocation::countdown),
      previous_copy_countdown(Throwing_Number::remaining_copies) {
    Test_Allocation::countdown = 0;
    Throwing_Number::remaining_copies = 0;
  }
  ~Swap_Only_Control() {
    Test_Allocation::countdown = previous_allocation_countdown;
    Throwing_Number::remaining_copies = previous_copy_countdown;
  }
};

bool
swap_without_coefficient_copies_or_allocations(DB_Row<Throwing_Number>& x,
                                              DB_Row<Throwing_Number>& y) {
  const unsigned live_before = Throwing_Number::live;
  const long allocations_before = Test_Allocation::outstanding;
  try {
    Swap_Only_Control control;
    x.m_swap(y);
  }
  catch (...) {
    return false;
  }
  return Throwing_Number::live == live_before
    && Test_Allocation::outstanding == allocations_before;
}

bool
row_swap_into_preconstructed_destination() {
  const unsigned live_before = Throwing_Number::live;
  const long allocations_before = Test_Allocation::outstanding;
  {
    DB_Row<Throwing_Number> recipient;
    const Throwing_Number* transferred = nullptr;
    long owned_allocations;
    {
      DB_Row<Throwing_Number> source(2);
      source[0].raw_value() = 2;
      source[1].raw_value() = -3;
      transferred = &source[0];
      owned_allocations = Test_Allocation::outstanding;
      if (!swap_without_coefficient_copies_or_allocations(recipient, source)
          || recipient.size() != 2 || &recipient[0] != transferred
          || recipient[0].raw_value() != 2
          || recipient[1].raw_value() != -3 || !recipient.OK(2, 2))
        return false;
      // The source is preconstructed: do not query its size or coefficients.
    }
    if (recipient.size() != 2 || &recipient[0] != transferred
        || recipient[0].raw_value() != 2 || recipient[1].raw_value() != -3
        || Throwing_Number::live != live_before + 2
        || Test_Allocation::outstanding != owned_allocations)
      return false;
  }
  return Throwing_Number::live == live_before
    && Test_Allocation::outstanding == allocations_before;
}

bool
row_swap_occupied_and_self() {
  const unsigned live_before = Throwing_Number::live;
  const long allocations_before = Test_Allocation::outstanding;
  {
    DB_Row<Throwing_Number> survivor(3);
    survivor[0].raw_value() = 2;
    survivor[1].raw_value() = -3;
    survivor[2].raw_value() = 5;
    const Throwing_Number* retained = nullptr;
    {
      DB_Row<Throwing_Number> other(2);
      other[0].raw_value() = 7;
      other[1].raw_value() = 11;
      const Throwing_Number* original_survivor = &survivor[0];
      retained = &other[0];
      if (!swap_without_coefficient_copies_or_allocations(survivor, other)
          || survivor.size() != 2 || other.size() != 3
          || &survivor[0] != retained || &other[0] != original_survivor
          || survivor[0].raw_value() != 7 || survivor[1].raw_value() != 11
          || other[0].raw_value() != 2 || other[1].raw_value() != -3
          || other[2].raw_value() != 5
          || !survivor.OK(2, 2) || !other.OK(3, 3)
          || !swap_without_coefficient_copies_or_allocations(survivor, survivor)
          || &survivor[0] != retained || survivor.size() != 2
          || survivor[0].raw_value() != 7 || survivor[1].raw_value() != 11)
        return false;
    }
    if (survivor.size() != 2 || &survivor[0] != retained
        || survivor[0].raw_value() != 7 || survivor[1].raw_value() != 11
        || Throwing_Number::live != live_before + 2
        || Test_Allocation::outstanding != allocations_before + 1)
      return false;
  }
  return Throwing_Number::live == live_before
    && Test_Allocation::outstanding == allocations_before;
}

bool
row_swap_reconstructs_donor() {
  const unsigned live_before = Throwing_Number::live;
  const long allocations_before = Test_Allocation::outstanding;
  {
    DB_Row<Throwing_Number> recipient;
    DB_Row<Throwing_Number> donor(2);
    donor[0].raw_value() = 2;
    donor[1].raw_value() = -3;
    const Throwing_Number* transferred = &donor[0];
    if (!swap_without_coefficient_copies_or_allocations(recipient, donor))
      return false;
    // Reconstruct the preconstructed donor before accessing it again.
    donor.construct(3);
    donor[0].raw_value() = 7;
    donor[1].raw_value() = 11;
    donor[2].raw_value() = 13;
    if (recipient.size() != 2 || &recipient[0] != transferred
        || recipient[0].raw_value() != 2 || recipient[1].raw_value() != -3
        || donor.size() != 3 || &donor[0] == transferred
        || donor[0].raw_value() != 7 || donor[1].raw_value() != 11
        || donor[2].raw_value() != 13
        || !recipient.OK(2, 2) || !donor.OK(3, 3)
        || Throwing_Number::live != live_before + 5
        || Test_Allocation::outstanding != allocations_before + 2)
      return false;
  }
  return Throwing_Number::live == live_before
    && Test_Allocation::outstanding == allocations_before;
}

bool
row_equality_compares_length_before_coefficients() {
  using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
  DB_Row<Number> empty(0), one(1), two(2);
  assign_r(one[0], 3, ROUND_NOT_NEEDED);
  assign_r(two[0], 3, ROUND_NOT_NEEDED);
  assign_r(two[1], -5, ROUND_NOT_NEEDED);
  const DB_Row<Number> copy(two);
  // A common prefix does not make vectors of different lengths equal.
  if (empty == one || one == empty || one == two || two == one
      || two != copy || !empty.OK(0, 0) || !one.OK(1, 1)
      || !two.OK(2, 2) || !copy.OK(2, 2))
    return false;
  assign_r(two[1], 7, ROUND_NOT_NEEDED);
  return two != copy && copy[0] == 3 && copy[1] == -5
    && one[0] == 3;
}

bool
matrix_text_rejects_missing_dimension_and_allows_fresh_recovery() {
  using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
  for (const char* text : {"", " \t\n", "not-a-dimension"}) {
    DB_Matrix<Number> matrix(2);
    std::istringstream malformed(text);
    if (matrix.ascii_load(malformed))
      return false;
    // A rejected parse has no value promise. Restore through a separate,
    // complete stream and compare every entry with the literal matrix.
    std::istringstream valid("2\n 3 -5\n 7 11\n");
    if (!matrix.ascii_load(valid) || !matrix.OK() || matrix.num_rows() != 2
        || matrix[0][0] != 3 || matrix[0][1] != -5
        || matrix[1][0] != 7 || matrix[1][1] != 11)
      return false;
  }
  return true;
}

using Text_DB_Number = Checked_Number<mpq_class, Extended_Number_Policy>;
using Text_DB_Matrix = DB_Matrix<Text_DB_Number>;

bool
matches_literal_rational_db(const Text_DB_Matrix& matrix) {
  // These are literal scalar expectations, not a second matrix conversion.
  return matrix.OK() && matrix.num_rows() == 2
    && matrix[0][0] == mpq_class(1, 3)
    && matrix[0][1] == mpq_class(-5, 7)
    && is_plus_infinity(matrix[1][0])
    && matrix[1][1] == mpq_class(11, 13);
}

bool
db_text_rejects_each_incomplete_or_forbidden_payload_position() {
  const std::array<const char*, 4> payload = {{"1/3", "-5/7", "+inf", "11/13"}};
  for (unsigned prefix = 0; prefix != payload.size(); ++prefix) {
    Text_DB_Matrix target(1);
    std::ostringstream text;
    text << "2 ";
    for (unsigned i = 0; i != prefix; ++i)
      text << payload.at(i) << ' ';
    std::istringstream input(text.str());
    if (target.ascii_load(input))
      return false;
    // Failure promises no reusable matrix value. Only destruction follows.
  }
  for (const char* forbidden : {"not-a-coefficient", "-inf"}) {
    for (unsigned bad = 0; bad != payload.size(); ++bad) {
      Text_DB_Matrix target(1);
      std::ostringstream text;
      text << "2 ";
      for (unsigned i = 0; i != payload.size(); ++i)
        text << (i == bad ? forbidden : payload.at(i)) << ' ';
      std::istringstream input(text.str());
      if (target.ascii_load(input))
        return false;
    }
  }
  // A fresh complete load establishes recovery without a failure guarantee.
  Text_DB_Matrix fresh(0);
  std::istringstream complete("2 1/3 -5/7 +inf 11/13");
  return fresh.ascii_load(complete) && matches_literal_rational_db(fresh);
}

bool
db_text_rational_and_infinite_records_preserve_the_next_frame() {
  Text_DB_Matrix empty(3), rational(0), singleton(2);
  std::istringstream input("0\n2\n1/3 -5/7\n+inf 11/13\n1 -17/19 FRAME");
  if (!empty.ascii_load(input) || !empty.OK() || empty.num_rows() != 0
      || !rational.ascii_load(input) || !matches_literal_rational_db(rational)
      || !singleton.ascii_load(input) || !singleton.OK()
      || singleton.num_rows() != 1 || singleton[0][0] != mpq_class(-17, 19))
    return false;
  std::string frame;
  return bool(input >> frame) && frame == "FRAME";
}

bool
db_loaded_rationals_own_coefficients_across_replacement_and_destruction() {
  Text_DB_Matrix survivor(0);
  {
    Text_DB_Matrix source(1);
    std::istringstream first("2 1/3 -5/7 +inf 11/13");
    if (!source.ascii_load(first) || !matches_literal_rational_db(source))
      return false;
    survivor = source;
    const Text_DB_Matrix saved(source);
    std::istringstream replacement("1 -17/19");
    if (!source.ascii_load(replacement) || !source.OK()
        || source.num_rows() != 1 || source[0][0] != mpq_class(-17, 19)
        || !matches_literal_rational_db(saved)
        || !matches_literal_rational_db(survivor))
      return false;
    // The copy must not share its finite GMP numerator/denominator storage.
    assign_r(survivor[0][0], mpq_class(23, 29), ROUND_NOT_NEEDED);
    if (!matches_literal_rational_db(saved))
      return false;
  }
  return survivor.OK() && survivor.num_rows() == 2
    && survivor[0][0] == mpq_class(23, 29)
    && survivor[0][1] == mpq_class(-5, 7)
    && is_plus_infinity(survivor[1][0])
    && survivor[1][1] == mpq_class(11, 13);
}
}
BEGIN_MAIN
  DO_TEST(growth_values);
  DO_TEST(in_place_allocation_failures);
  DO_TEST(row_vector_allocation_failures);
  DO_TEST(allocation_failures);
  DO_TEST(resize_allocation_failures);
  DO_TEST(coefficient_construction_failures);
  DO_TEST(coefficient_copy_failures);
  DO_TEST(row_swap_into_preconstructed_destination);
  DO_TEST(row_swap_occupied_and_self);
  DO_TEST(row_swap_reconstructs_donor);
  DO_TEST(row_equality_compares_length_before_coefficients);
  DO_TEST(matrix_text_rejects_missing_dimension_and_allows_fresh_recovery);
  DO_TEST(db_text_rejects_each_incomplete_or_forbidden_payload_position);
  DO_TEST(db_text_rational_and_infinite_records_preserve_the_next_frame);
  DO_TEST(db_loaded_rationals_own_coefficients_across_replacement_and_destruction);
END_MAIN

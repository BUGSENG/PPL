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
}
BEGIN_MAIN
  DO_TEST(growth_values);
  DO_TEST(in_place_allocation_failures);
  DO_TEST(row_vector_allocation_failures);
  DO_TEST(allocation_failures);
  DO_TEST(resize_allocation_failures);
  DO_TEST(coefficient_construction_failures);
  DO_TEST(coefficient_copy_failures);
END_MAIN

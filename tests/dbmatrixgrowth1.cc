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
  static void check_copy() {
    if (remaining_copies == 0)
      throw std::runtime_error("coefficient copy failure");
    if (remaining_copies > 0)
      --remaining_copies;
  }
public:
  static int remaining_copies;
  static unsigned live;
  [[maybe_unused]] Throwing_Number() : Base() { ++live; }
  Throwing_Number(const Plus_Infinity& value, Rounding_Dir dir)
    : Base(value, dir) { ++live; }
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
  return repeated_growth<mpq_class>() && repeated_growth<mpz_class>()
    && repeated_growth<int>() && repeated_growth<double>();
}

bool allocation_failures() {
  using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
  bool reached_success = false;
  unsigned failed = 0;
  for (long step = 0; step < 100; ++step) {
    DB_Matrix<Number> matrix(4);
    for (dimension_type i = 0; i < 4; ++i)
      for (dimension_type j = 0; j < 4; ++j)
        assign_r(matrix[i][j], static_cast<int>(i*3+j), ROUND_NOT_NEEDED);
    const long before = Test_Allocation::outstanding;
    bool caught = false;
    Test_Allocation::countdown = step;
    try { matrix.grow(19); }
    catch (const std::bad_alloc&) { caught = true; }
    Test_Allocation::countdown = -1;
    if (!caught) {
      reached_success = matrix.OK() && matrix.num_rows() == 19;
      break;
    }
    ++failed;
    if (!matrix.OK() || matrix.num_rows() != 4
        || Test_Allocation::outstanding != before)
      return false;
    for (dimension_type i = 0; i < 4; ++i)
      for (dimension_type j = 0; j < 4; ++j)
        if (matrix[i][j] != static_cast<int>(i*3+j))
          return false;
    matrix.grow(19);
    if (!matrix.OK())
      return false;
  }
  return reached_success && failed >= 19;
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
  DO_TEST(allocation_failures);
  DO_TEST(coefficient_copy_failures);
END_MAIN

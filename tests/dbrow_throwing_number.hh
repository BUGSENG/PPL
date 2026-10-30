/* Throwing coefficient fixture for checked row and matrix tests.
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

#ifndef PPL_TEST_DBROW_THROWING_NUMBER_HH
#define PPL_TEST_DBROW_THROWING_NUMBER_HH

namespace Parma_Polyhedra_Library::Implementation::Test_DB_Row {

// A row copy can throw even when the matrix allocation already succeeded.
class Throwing_Number : public Checked_Number<int, Extended_Number_Policy> {
  using Base = Checked_Number<int, Extended_Number_Policy>;

  static void
  check_construction() {
    if (remaining_constructions == 0) {
      throw std::runtime_error("coefficient construction failure");
    }
    if (remaining_constructions > 0) {
      --remaining_constructions;
    }
  }

  static void
  check_copy() {
    if (remaining_copies == 0) {
      throw std::runtime_error("coefficient copy failure");
    }
    if (remaining_copies > 0) {
      --remaining_copies;
    }
  }

public:
  static int remaining_constructions;
  static int remaining_copies;
  static unsigned live;

  [[maybe_unused]] Throwing_Number() : Base() {
    ++live;
  }

  Throwing_Number(const Plus_Infinity& value, Rounding_Dir dir)
    : Base(value, dir) {
    check_construction();
    ++live;
  }

  Throwing_Number(const Throwing_Number& other) : Base(other) {
    check_copy();
    ++live;
  }

  [[maybe_unused]] Throwing_Number&
  operator=(const Throwing_Number& other) {
    check_copy();
    Base::operator=(static_cast<const Base&>(other));
    return *this;
  }

  ~Throwing_Number() {
    --live;
  }

  // Without zero-length arrays, a row's first object is preconstructed.
  // Assigning its initial infinity must consume the same failure point
  // as constructing each logical coefficient in the other layout.
  friend Result
  assign_r(Throwing_Number& to, const Plus_Infinity& value,
           const Rounding_Dir dir) {
    check_construction();
    return Parma_Polyhedra_Library::assign_r(static_cast<Base&>(to), value,
                                             dir);
  }
};

inline int Throwing_Number::remaining_constructions = -1;
inline int Throwing_Number::remaining_copies = -1;
inline unsigned Throwing_Number::live = 0;
} // namespace Parma_Polyhedra_Library::Implementation::Test_DB_Row

#endif // !defined(PPL_TEST_DBROW_THROWING_NUMBER_HH)

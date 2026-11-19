/* Internal exact nonnegative watchdog interval contracts.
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

#include "ppl-config.h"
#include "Time_defs.hh"
#include "throw_on_allocation.hh"
#include <gmpxx.h>
#include <climits>
#include <array>
#include <vector>
#include <iostream>
#include <exception>
#include <utility>
namespace W = Parma_Polyhedra_Library::Implementation::Watchdog;

namespace {

using W::Time;
/*!
  @verifies PPL-SPEC-000821
  @verifies PPL-SPEC-000822
  @verifies PPL-SPEC-000823
  @verifies PPL-SPEC-000824
  @verifies PPL-SPEC-000825
  @verifies PPL-SPEC-000826
  @verifies PPL-SPEC-000827
  @verifies PPL-SPEC-000828
  @verifies PPL-SPEC-000829
*/
const mpz_class unit(1000000);

/*!
  @verifies PPL-SPEC-000821
  @verifies PPL-SPEC-000822
  @verifies PPL-SPEC-000823
  @verifies PPL-SPEC-000824
  @verifies PPL-SPEC-000825
  @verifies PPL-SPEC-000826
  @verifies PPL-SPEC-000827
  @verifies PPL-SPEC-000828
  @verifies PPL-SPEC-000829
*/
mpz_class
exact(const Time& value) {
  return mpz_class(value.seconds()) * unit + value.microseconds();
}

/*!
  @verifies PPL-SPEC-000821
  @verifies PPL-SPEC-000822
  @verifies PPL-SPEC-000823
  @verifies PPL-SPEC-000824
  @verifies PPL-SPEC-000825
  @verifies PPL-SPEC-000826
  @verifies PPL-SPEC-000827
  @verifies PPL-SPEC-000828
  @verifies PPL-SPEC-000829
*/
mpz_class
maximum() {
  return mpz_class(LONG_MAX) * unit + 999999;
}

/*!
  @verifies PPL-SPEC-000821
  @verifies PPL-SPEC-000822
  @verifies PPL-SPEC-000823
  @verifies PPL-SPEC-000824
  @verifies PPL-SPEC-000825
  @verifies PPL-SPEC-000826
  @verifies PPL-SPEC-000827
  @verifies PPL-SPEC-000828
  @verifies PPL-SPEC-000829
*/
bool
matches(const Time& value, const mpz_class& expected) {
  return value.OK() && value.seconds() >= 0 && value.microseconds() >= 0 &&
         value.microseconds() < 1000000 && exact(value) == expected;
}

/* @verifies PPL-SPEC-000821
   @verifies PPL-SPEC-000822
   @verifies PPL-SPEC-000823
   @verifies PPL-SPEC-000824
   @verifies PPL-SPEC-000825
   @verifies PPL-SPEC-000826
   @verifies PPL-SPEC-000827
   @verifies PPL-SPEC-000828
   @verifies PPL-SPEC-000829 */
struct Block_Allocation {
  long old;

  /* @verifies PPL-SPEC-000821
     @verifies PPL-SPEC-000822
     @verifies PPL-SPEC-000823
     @verifies PPL-SPEC-000824
     @verifies PPL-SPEC-000825
     @verifies PPL-SPEC-000826
     @verifies PPL-SPEC-000827
     @verifies PPL-SPEC-000828
     @verifies PPL-SPEC-000829 */
  Block_Allocation() : old(Test_Allocation::countdown) {
    Test_Allocation::countdown = 0;
  }

  /* @verifies PPL-SPEC-000821
     @verifies PPL-SPEC-000822
     @verifies PPL-SPEC-000823
     @verifies PPL-SPEC-000824
     @verifies PPL-SPEC-000825
     @verifies PPL-SPEC-000826
     @verifies PPL-SPEC-000827
     @verifies PPL-SPEC-000828
     @verifies PPL-SPEC-000829 */
  ~Block_Allocation() {
    Test_Allocation::countdown = old;
  }
};

/*!
  @verifies PPL-SPEC-000824
  @verifies PPL-SPEC-000825
  @verifies PPL-SPEC-000826
  @verifies PPL-SPEC-000827
  @verifies PPL-SPEC-000828
  @verifies PPL-SPEC-000829
*/
std::vector<Time>
samples() {
  std::vector<Time> result;
  for (long seconds :
       {0L, 1L, 2L, 99L, LONG_MAX / 2, LONG_MAX - 1, LONG_MAX}) {
    for (long micros : {0L, 1L, 9999L, 999999L, 1000000L, LONG_MAX}) {
      const mpz_class total = mpz_class(seconds) * unit + micros;
      if (total <= maximum()) {
        result.emplace_back(seconds, micros);
      }
    }
  }
  return result;
}

/*! @verifies PPL-SPEC-000821
    @verifies PPL-SPEC-000822
    @verifies PPL-SPEC-000823
    @verifies PPL-SPEC-000825
    @verifies PPL-SPEC-000829 Checks independent total microseconds and
   normalized components over constructor/range boundaries without PPL
   initialization.
*/
bool
constructors_match_independent_exact_microseconds() {
  Time zero;
  if (!matches(zero, mpz_class(0))) {
    return false;
  }
  for (long centisecs :
       {0L, 1L, 99L, 100L, 101L, 9999L, 10000L, LONG_MAX - 1, LONG_MAX}) {
    Time value;
    {
      Block_Allocation blocked;
      value = Time(centisecs);
    }
    if (!matches(value, mpz_class(centisecs) * 10000)) {
      return false;
    }
  }
  for (long seconds :
       {0L, 1L, 2L, 99L, LONG_MAX / 2, LONG_MAX - 1, LONG_MAX}) {
    for (long micros :
         {0L, 1L, 999999L, 1000000L, 1000001L, LONG_MAX - 1, LONG_MAX}) {
      const mpz_class expected = mpz_class(seconds) * unit + micros;
      if (expected > maximum()) {
        continue;
      }
      Time value;
      {
        Block_Allocation blocked;
        value = Time(seconds, micros);
      }
      if (!matches(value, expected)) {
        return false;
      }
      const mpz_class whole = expected / unit, residual = expected % unit;
      if (mpz_class(value.seconds()) != whole ||
          mpz_class(value.microseconds()) != residual) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000824
    @verifies PPL-SPEC-000825
    @verifies PPL-SPEC-000826
    @verifies PPL-SPEC-000829 Checks value-copy independence, rvalues/self
   assignment and every comparison against arbitrary-precision integer order.
*/
bool
independent_copies_and_all_ordered_pairs() {
  const auto values = samples();
  for (const Time& source : values) {
    const mpz_class expected = exact(source);
    Time first(source), copied(std::move(first)), assigned;
    {
      Block_Allocation blocked;
      assigned = first;
      assigned = std::move(first);
      const Time& self = assigned;
      assigned = self;
    }
    if (!matches(first, expected) || !matches(copied, expected) ||
        !matches(assigned, expected)) {
      return false;
    }
    first = Time();
    if (!matches(copied, expected) || !matches(assigned, expected)) {
      return false;
    }
  }
  for (const Time& left : values) {
    for (const Time& right : values) {
      const mpz_class x = exact(left), y = exact(right);
      bool equal, unequal, less, less_equal, greater, greater_equal;
      {
        Block_Allocation blocked;
        equal = left == right;
        unequal = left != right;
        less = left < right;
        less_equal = left <= right;
        greater = left > right;
        greater_equal = left >= right;
      }
      if (equal != (x == y) || unequal != (x != y) || less != (x < y) ||
          less_equal != (x <= y) || greater != (x > y) ||
          greater_equal != (x >= y)) {
        return false;
      }
    }
  }
  return Time(0, 1000000) == Time(100) && Time(1, 1) == Time(0, 1000001);
}

/*! @verifies PPL-SPEC-000827
    @verifies PPL-SPEC-000829 Checks exact carry/no-carry sums, self-aliases
   and input preservation with allocation disabled.
*/
bool
sums_match_independent_exact_oracle() {
  const auto values = samples();
  for (const Time& left : values) {
    for (const Time& right : values) {
      const mpz_class x = exact(left), y = exact(right), expected = x + y;
      if (expected > maximum()) {
        continue;
      }
      Time sum, compound(left);
      Time* returned;
      {
        Block_Allocation blocked;
        sum = left + right;
        returned = &(compound += right);
      }
      if (returned != &compound || !matches(sum, expected) ||
          !matches(compound, expected) || !matches(left, x) ||
          !matches(right, y)) {
        return false;
      }
    }
  }
  for (const Time& source : values) {
    const mpz_class expected = exact(source) * 2;
    if (expected > maximum()) {
      continue;
    }
    Time self(source);
    Time* returned;
    {
      Block_Allocation blocked;
      returned = &(self += self);
    }
    if (returned != &self || !matches(self, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000828
    @verifies PPL-SPEC-000829 Checks saturation, every selected borrow/order
   pair, self-subtraction and input preservation without allocation.
*/
bool
differences_match_exact_saturated_oracle() {
  const auto values = samples();
  for (const Time& left : values) {
    for (const Time& right : values) {
      const mpz_class x = exact(left), y = exact(right);
      const mpz_class expected = x >= y ? mpz_class(x - y) : mpz_class(0);
      Time difference, compound(left);
      Time* returned;
      {
        Block_Allocation blocked;
        difference = left - right;
        returned = &(compound -= right);
      }
      if (returned != &compound || !matches(difference, expected) ||
          !matches(compound, expected) || !matches(left, x) ||
          !matches(right, y)) {
        return false;
      }
    }
  }
  for (const Time& source : values) {
    Time self(source);
    {
      Block_Allocation blocked;
      self -= self;
    }
    if (!matches(self, mpz_class(0))) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Run the timespec1 contract controls and report their outcome.
  @verifies PPL-SPEC-000821
  @verifies PPL-SPEC-000822
  @verifies PPL-SPEC-000823
  @verifies PPL-SPEC-000824
  @verifies PPL-SPEC-000825
  @verifies PPL-SPEC-000826
  @verifies PPL-SPEC-000827
  @verifies PPL-SPEC-000828
  @verifies PPL-SPEC-000829
*/
struct Test {
  const char* name;
  bool (*run)();
};
} // namespace

/*!
  \brief Run the timespec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000821
  @verifies PPL-SPEC-000822
  @verifies PPL-SPEC-000823
  @verifies PPL-SPEC-000824
  @verifies PPL-SPEC-000825
  @verifies PPL-SPEC-000826
  @verifies PPL-SPEC-000827
  @verifies PPL-SPEC-000828
  @verifies PPL-SPEC-000829
*/
int
main() {
  const Test tests[] = {{"constructors_match_independent_exact_microseconds",
                         constructors_match_independent_exact_microseconds},
                        {"independent_copies_and_all_ordered_pairs",
                         independent_copies_and_all_ordered_pairs},
                        {"sums_match_independent_exact_oracle",
                         sums_match_independent_exact_oracle},
                        {"differences_match_exact_saturated_oracle",
                         differences_match_exact_saturated_oracle}};
  bool success = true;
  for (const Test& test : tests) {
    bool good = false;
    try {
      good = test.run();
    } catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    }
    std::cout << (good ? "PASS: " : "FAIL: ") << test.name << '\n';
    success = good && success;
  }
  return success ? 0 : 1;
}

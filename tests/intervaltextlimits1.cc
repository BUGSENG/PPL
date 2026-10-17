/* Test interval text with reversed infinite limits and nonnumeric NaN.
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
#include <array>
#include <sstream>
#include <stdexcept>
#include <string>
namespace {
struct Native_Real_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};
template <typename T>
using Native_Real =
    Interval<T, Interval_Info_Bitset<unsigned, Native_Real_Policy>>;

template <typename Interval_Type>
bool
reversed_infinite_limits(bool lower) {
  const std::array<const char*, 3> lower_cases = {
      {"[+inf,0]", "(+inf,-3/2]", "[+inf,-inf)"}};
  const std::array<const char*, 3> upper_cases = {
      {"[0,-inf]", "(-3/2,-inf)", "[+inf,-inf]"}};
  for (const char* literal : lower ? lower_cases : upper_cases) {
    Interval_Type value;
    std::istringstream input(std::string(literal) + " frame_end");
    std::string suffix;
    if (!(input >> value) || !(input >> suffix) || suffix != "frame_end" ||
        !value.OK() || !value.is_empty())
      return false;
  }
  return true;
}
template <typename Interval_Type>
bool
nan_is_not_an_interval_number() {
  for (const char* literal : {"nan", "NaN", "NAN"}) {
    bool rejected = false;
    try {
      const Interval_Type invalid(literal);
      (void)invalid;
    } catch (const std::invalid_argument&) {
      rejected = true;
    }
    if (!rejected)
      return false;
  }
  for (const char* literal : {"[nan,0]", "[0,nan]", "(NaN,NaN)"}) {
    Interval_Type rejected;
    std::istringstream input(literal);
    input >> rejected;
    if (!input.fail())
      return false;
    // No assertion about the partial destination after failed extraction.
  }
  return true;
}
template <typename Operation>
bool
supported_text_types(const Operation& operation) {
  if (!operation.template check<Rational_Interval>())
    return false;
#if PPL_SUPPORTED_FLOAT
  if (!operation.template check<Native_Real<float>>())
    return false;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if (!operation.template check<Native_Real<double>>())
    return false;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!operation.template check<Native_Real<long double>>())
    return false;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}
struct Reversed_Lower {
  template <typename T>
  bool
  check() const {
    return reversed_infinite_limits<T>(true);
  }
};
struct Reversed_Upper {
  template <typename T>
  bool
  check() const {
    return reversed_infinite_limits<T>(false);
  }
};
struct Reject_Nan {
  template <typename T>
  bool
  check() const {
    return nan_is_not_an_interval_number<T>();
  }
};
bool
reversed_positive_infinite_lower_limits_are_empty() {
  return supported_text_types(Reversed_Lower());
}
bool
reversed_negative_infinite_upper_limits_are_empty() {
  return supported_text_types(Reversed_Upper());
}
bool
nan_text_is_rejected_instead_of_becoming_an_interval() {
  return supported_text_types(Reject_Nan());
}
} // namespace
BEGIN_MAIN
DO_TEST(reversed_positive_infinite_lower_limits_are_empty);
DO_TEST(reversed_negative_infinite_upper_limits_are_empty);
DO_TEST(nan_text_is_rejected_instead_of_becoming_an_interval);
END_MAIN

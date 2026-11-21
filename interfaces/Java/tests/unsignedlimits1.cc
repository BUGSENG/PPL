/* Boundary tests for native-to-Java dimension limits.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>. */

#include "ppl_java_limits.hh"
#include <array>
#include <cstdint>
#include <iostream>
#include <limits>

using Parma_Polyhedra_Library::Interfaces::Java::java_dimension_limit;
using Parma_Polyhedra_Library::Interfaces::Java::java_unsigned_value;
using Parma_Polyhedra_Library::Interfaces::Java::check_java_dimension_growth;

namespace {

/*! @verifies PPL-SPEC-001729 */
int
check_unsigned_limits() {
  static_assert(std::numeric_limits<jlong>::digits == 63);
  constexpr jlong jmax = (std::numeric_limits<jlong>::max)();
  constexpr std::uint64_t boundary = static_cast<std::uint64_t>(jmax);
  const std::array<std::uint64_t, 8> inputs{
    0, 1, UINT64_C(2147483648), UINT64_C(4294967295),
    boundary - 1, boundary, boundary + 1, UINT64_MAX
  };
  const std::array<jlong, 8> expected{
    0, 1, INT64_C(2147483648), INT64_C(4294967295),
    jmax - 1, jmax, jmax, jmax
  };
  for (std::size_t i = 0; i < inputs.size(); ++i) {
    if (java_dimension_limit(inputs[i]) != expected[i]) {
      std::cerr << "Incorrect Java dimension limit in boundary case "
                << i << '\n';
      return 1;
    }
  }
  // Narrow native limits stay exact even on this 64-bit build host.
  for (std::uint32_t input : {UINT32_C(0), UINT32_C(1), UINT32_MAX}) {
    if (java_dimension_limit(input) != static_cast<jlong>(input)) {
      std::cerr << "A 32-bit native dimension limit changed.\n";
      return 1;
    }
  }
  if (java_dimension_limit(std::uint8_t{255}) != 255) {
    std::cerr << "An 8-bit native dimension limit changed.\n";
    return 1;
  }
  for (std::size_t i = 0; i < inputs.size(); ++i) {
    bool overflow = false;
    jlong actual = -1;
    try {
      actual = java_unsigned_value(inputs[i]);
    } catch (const std::overflow_error&) {
      overflow = true;
    }
    if (overflow != (i >= 6) || (!overflow && actual != expected[i])) {
      std::cerr << "Incorrect exact Java count in boundary case " << i << '\n';
      return 1;
    }
  }
  if (java_unsigned_value(UINT32_MAX) != INT64_C(4294967295)) {
    return 1;
  }
  struct Growth {
    std::uint64_t current;
    std::uint64_t first;
    std::uint64_t second;
    bool accepted;
  };
  const std::array<Growth, 8> growth{{
    {0, 0, 0, true}, {boundary - 1, 1, 0, true},
    {boundary - 1, 0, 1, true}, {boundary, 0, 0, true},
    {boundary, 1, 0, false}, {boundary - 1, 1, 1, false},
    {UINT64_MAX, 0, 0, false}, {0, UINT64_MAX, UINT64_MAX, false}
  }};
  for (const auto& entry : growth) {
    bool accepted = true;
    try {
      check_java_dimension_growth(entry.current, entry.first,
                                  entry.second, std::uint64_t{UINT64_MAX});
    } catch (const std::length_error&) {
      accepted = false;
    }
    if (accepted != entry.accepted) {
      std::cerr << "Incorrect Java dimension-growth admission.\n";
      return 1;
    }
  }
  check_java_dimension_growth(UINT32_C(99), UINT32_C(1),
                              UINT32_C(0), UINT32_C(100));
  try {
    check_java_dimension_growth(UINT32_C(99), UINT32_C(1),
                                UINT32_C(1), UINT32_C(100));
    return 1;
  } catch (const std::length_error&) {
  }
  return 0;
}

} // namespace

int
main() {
  return check_unsigned_limits();
}

/* Allocation-frontier checks for logically const Polyhedron cache updates.
   Copyright (C) 2001-2010 Roberto Bagnara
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

#ifndef PPL_TEST_POLYHEDRON_CACHE_FIXTURE_HH
#define PPL_TEST_POLYHEDRON_CACHE_FIXTURE_HH 1

#include "boxallocationfixture.hh"
#include <limits>
#include <optional>

namespace Polyhedron_Cache_Fixture {

/* @verifies PPL-SPEC-001318 */
struct Result {
  long sites = 0;
  bool completed = false;
  bool injected = false;
  bool valid = false;
};

// Keep preparation and every observer outside the injected operation.
/* @verifies PPL-SPEC-001318 */
template <class Value, class Make, class Operation, class Check>
Result
trial(Make make, Operation operation, Check check, bool observe,
      long position) {
  Result outcome;
  {
    auto source = make();
    const auto saved(source);
    Value value{};
    {
      std::optional<Box_Allocation::Observe> observation;
      if (observe) {
        observation.emplace();
      }
      Box_Allocation::fail_after = observe ? position : -1;
      try {
        operation(source, saved, value);
        outcome.completed = true;
      } catch (const std::bad_alloc&) {
      }
      outcome.injected = observe && Box_Allocation::fail_after < 0;
      if (observe && outcome.completed && !outcome.injected) {
        outcome.sites = position - Box_Allocation::fail_after;
      }
      Box_Allocation::fail_after = -1;
    }
    outcome.valid = source.OK() && saved.OK() && source == saved;
    if (outcome.completed) {
      outcome.valid = outcome.valid && check(value);
    }
    if (outcome.valid) {
      value = Value{};
      operation(source, saved, value);
      outcome.valid =
        source.OK() && saved.OK() && source == saved && check(value);
    }
  }
  outcome.valid = outcome.valid && !Box_Allocation::exhausted &&
                  Box_Allocation::live_bytes() == 0;
  return outcome;
}

// Sweep every measured C++ allocation, including successful internal
// recovery.
/* @verifies PPL-SPEC-001318 */
template <class Value, class Make, class Operation, class Check>
bool
frontier(const char* name, Make make, Operation operation, Check check) {
  const long limit = std::numeric_limits<long>::max();
  const auto warm = trial<Value>(make, operation, check, false, 0);
  if (!warm.completed || !warm.valid) {
    return false;
  }
  const auto measured = trial<Value>(make, operation, check, true, limit);
  if (!measured.completed || !measured.valid || measured.injected ||
      measured.sites >= limit) {
    return false;
  }
  nout << name << ": " << measured.sites << " allocation sites" << std::endl;
  for (long position = 0; position <= measured.sites; ++position) {
    const auto attempt = trial<Value>(make, operation, check, true, position);
    if (!attempt.valid || (position < measured.sites && !attempt.injected) ||
        (position == measured.sites &&
         (!attempt.completed || attempt.injected))) {
      nout << name << ", allocation position " << position << " failed"
           << std::endl;
      return false;
    }
  }
  return true;
}
} // namespace Polyhedron_Cache_Fixture
#endif // !defined(PPL_TEST_POLYHEDRON_CACHE_FIXTURE_HH)

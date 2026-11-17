/* Bounded-difference convergence allocation failures.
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

#include "ppl_test.hh"
#include "bdshapeconvergenceoracle.hh"
#include "boxallocationfixture.hh"
#include <cstdint>

namespace {

namespace W = BD_Shape_Convergence_Oracle;
namespace O = BD_Shape_Operation_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
template <typename T>
void
apply(unsigned operation, BD_Shape<T>& value, const BD_Shape<T>& source,
      const Constraint_System& limits, const std::vector<int>& stops,
      unsigned* tokens) {
  switch (operation) {
  case 0:
    value.CC76_extrapolation_assign(source, stops.begin(), stops.end(),
                                    tokens);
    break;
  case 1:
    value.CC76_extrapolation_assign(source, tokens);
    break;
  case 2:
    value.BHMZ05_widening_assign(source, tokens);
    break;
  case 3:
    value.limited_BHMZ05_extrapolation_assign(source, limits, tokens);
    break;
  case 4:
    value.CC76_narrowing_assign(source);
    break;
  case 5:
    value.limited_CC76_extrapolation_assign(source, limits, tokens);
    break;
  case 6:
    value.H79_widening_assign(source, tokens);
    break;
  case 7:
    value.widening_assign(source, tokens);
    break;
  default:
    value.limited_H79_extrapolation_assign(source, limits, tokens);
    break;
  }
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001121
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
template <typename T>
bool
exercise() {
  const std::vector<C::Linear> smaller{{{1}, 0, 1}, {{-1}, 1, 1}},
    larger{{{1}, 0, 1}, {{-1}, 3, 1}}, raw_limits{{{-1}, 5, 1}, {{-2}, 9, 1}};
  const BD_Shape<T> seed(V::constraints(1, larger)),
    other(V::constraints(1, smaller));
  const Constraint_System limits = V::constraints(1, raw_limits);
  const std::vector<int> stops{-4, -2, 0, 2, 4};
  const std::vector<mpq_class> qstops(stops.begin(), stops.end());
  const auto big = O::conjunction<T>(1, larger),
             small = O::conjunction<T>(1, smaller);
  for (unsigned operation = 0; operation < 9; ++operation) {
    for (unsigned budget : {0U, 2U}) {
      for (bool alias : {false, true}) {
        if (operation == 4 && budget != 0) {
          continue;
        }
        const auto entry = operation == 4 ? small : big,
                   source_value = operation == 4 ? big : small;
        C::Hull base =
          alias            ? entry
          : operation == 0 ? W::cc76<T>(entry, source_value, qstops)
          : operation == 1 || operation == 5
            ? W::cc76<T>(entry, source_value, W::default_stops())
          : operation == 2 || operation == 3 ? W::bhmz(entry, source_value)
          : operation == 4 ? W::narrowing(entry, source_value)
                           : W::standard_equal_dimension(entry, source_value);
        const auto delayed = operation == 4 ? W::Delayed{base, budget}
                                            : W::delay(entry, base, budget);
        C::Hull expected = delayed.value;
        if (operation == 3 || operation == 5) {
          expected = O::intersection(expected,
                                     W::limiting_shape<T>(entry, raw_limits));
        }
        if (operation == 8) {
          expected =
            C::converted<T>(W::polyhedral_limit(entry, expected, raw_limits));
        }
        {
          BD_Shape<T> warm(operation == 4 ? other : seed),
            source(operation == 4 ? seed : other);
          unsigned token = budget;
          apply(operation, warm, alias ? warm : source, limits, stops,
                &token);
          if (!C::matches(warm, expected)) {
            return false;
          }
        }
        const long unlimited = std::numeric_limits<long>::max();
        long total = 0;
        for (long position = -1;; ++position) {
          bool completed = false;
          unsigned token = budget;
          {
            BD_Shape<T> value(operation == 4 ? other : seed),
              source(operation == 4 ? seed : other);
            {
              Box_Allocation::Observe observe;
              Box_Allocation::fail_after =
                position < 0 ? unlimited : position;
              try {
                apply(operation, value, alias ? value : source, limits, stops,
                      &token);
                if (position < 0) {
                  total = unlimited - Box_Allocation::fail_after;
                }
                Box_Allocation::fail_after = -1;
                completed = true;
              } catch (const std::bad_alloc&) {
              }
              Box_Allocation::fail_after = -1;
            }
            if (!value.OK() || !source.OK() ||
                !C::matches(source, source_value)) {
              std::cerr << "invalid owner op " << operation << " budget "
                        << budget << " alias " << alias << " position "
                        << position << "\n";
              return false;
            }
            if (completed &&
                (!C::matches(value, expected) || token != delayed.tokens)) {
              return false;
            }
          }
          if (Box_Allocation::exhausted ||
              Box_Allocation::live_bytes() != 0) {
            std::cerr << "orphan op " << operation << " budget " << budget
                      << " alias " << alias << " position " << position
                      << " bytes " << Box_Allocation::live_bytes() << "\n";
            return false;
          }
          if (position >= 0 && completed) {
            std::cout << "op " << operation << " budget " << budget
                      << " alias " << alias << " sites " << total
                      << std::endl;
            break;
          }
          if (position >= total) {
            std::cerr << "missing terminal success\n";
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001127
*/
template <typename T>
bool
general_limit_failure_profile(bool correlated) {
  using Rows = std::vector<C::Linear>;
  const Rows current_rows = correlated
    ? Rows{{{1, 0}, 0, 1}, {{0, 1}, 0, 1},
            {{0, -1}, 2, 1}, {{-1, 1}, 0, 1}}
    : Rows{{{-1, 0}, 0, 1}, {{0, 1}, -1, 1}, {{0, -1}, 2, 1}};
  const Rows previous_rows = correlated
    ? Rows{{{1, 0}, 0, 1}, {{0, 1}, 0, 1},
            {{0, -1}, 1, 1}, {{-1, 1}, 0, 1}}
    : Rows{{{-1, 0}, -1, 1}, {{0, 1}, -2, 0}};
  const Rows limit_rows = correlated
    ? Rows{{{-1, 2}, 0, 1}, {{-2, -1}, 6, 1}, {{1, 1}, 0, 0}}
    : Rows{{{-3, -1}, 2, 1}, {{0, 2}, -1, 1}};
  const BD_Shape<T> seed(V::constraints(2, current_rows)),
    donor(V::constraints(2, previous_rows));
  const Constraint_System limits = V::constraints(2, limit_rows);
  const auto current = O::conjunction<T>(2, current_rows),
    previous = O::conjunction<T>(2, previous_rows);
  std::ostringstream before;
  limits.ascii_dump(before);
  for (unsigned budget : {0U, 2U}) {
    for (bool alias : {false, true}) {
      const auto delayed = W::delay(current,
        W::standard(current, alias ? current : previous), budget);
      const auto expected = C::converted<T>(
        W::polyhedral_limit(current, delayed.value, limit_rows));
      // Prime shared numerical scratch outside the allocation observation,
      // as in exercise(); only operation-owned allocations are swept.
      {
        BD_Shape<T> value(seed), source(donor);
        unsigned tokens = budget;
        value.limited_H79_extrapolation_assign(alias ? value : source,
                                                limits, &tokens);
        if (!C::matches(value, expected) || tokens != delayed.tokens) {
          return false;
        }
      }
      const long unlimited = std::numeric_limits<long>::max();
      long total = 0;
      for (long position = -1;; ++position) {
        bool completed = false;
        unsigned tokens = budget;
        {
          BD_Shape<T> value(seed), source(donor);
          {
            Box_Allocation::Observe observe;
            Box_Allocation::fail_after = position < 0 ? unlimited : position;
            try {
              value.limited_H79_extrapolation_assign(alias ? value : source,
                                                      limits, &tokens);
              if (position < 0) {
                total = unlimited - Box_Allocation::fail_after;
              }
              Box_Allocation::fail_after = -1;
              completed = true;
            }
            catch (const std::bad_alloc&) {
            }
            Box_Allocation::fail_after = -1;
          }
          std::ostringstream after;
          limits.ascii_dump(after);
          if (!value.OK() || !source.OK() || !C::matches(source, previous)
              || before.str() != after.str()
              || (completed && (!C::matches(value, expected)
                                 || tokens != delayed.tokens))) {
            std::cerr << "invalid general limit owner budget " << budget
                      << " alias " << alias << " position " << position << '\n';
            return false;
          }
        }
        if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
          std::cerr << "orphan general limits budget " << budget << " alias "
                    << alias << " position " << position << " bytes "
                    << Box_Allocation::live_bytes() << '\n';
          return false;
        }
        if (position >= 0 && completed) {
          std::cout << "general limits correlated " << correlated
                    << " budget " << budget << " alias " << alias
                    << " sites " << total << " terminal " << position << '\n';
          break;
        }
        if (position >= total) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001127 Sweeps allocation failures through exact
 * general-limit selection and support projection, including native profiles,
 * aliases, delayed widening and caller-owned constraint/token storage. */
bool
general_limit_failures() {
  return general_limit_failure_profile<mpq_class>(false)
    && general_limit_failure_profile<mpq_class>(true)
    && general_limit_failure_profile<std::int8_t>(false)
    && general_limit_failure_profile<std::int8_t>(true);
}

/*! @verifies PPL-SPEC-001120 Exercises threshold-call ownership under
   allocation failure.
    @verifies PPL-SPEC-001121 Exercises default-threshold ownership under
   allocation failure.
    @verifies PPL-SPEC-001122 Exercises semantic-widening ownership under
   allocation failure.
    @verifies PPL-SPEC-001123 Exercises limited semantic-widening ownership
   under allocation failure.
    @verifies PPL-SPEC-001124 Exercises narrowing ownership under allocation
   failure.
    @verifies PPL-SPEC-001125 Exercises limited threshold-call ownership under
   allocation failure.
    @verifies PPL-SPEC-001126 Exercises H79 and alias ownership under
   allocation failure.
    @verifies PPL-SPEC-001127 Exercises limited H79 ownership under allocation
   failure. */
bool
allocation_failure_histories() {
  return exercise<mpq_class>() && exercise<std::int8_t>();
}
} // namespace

BEGIN_MAIN
DO_TEST(allocation_failure_histories);
DO_TEST(general_limit_failures);
END_MAIN

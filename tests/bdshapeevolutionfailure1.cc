/* Bounded-difference evolution allocation failures.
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
#include "bdshapeevolutionoracle.hh"
#include "boxallocationfixture.hh"
#include <cstdint>

namespace {

namespace E = BD_Shape_Evolution_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace O = BD_Shape_Operation_Oracle;
namespace V = BD_Shape_Value_Oracle;

/* @verifies PPL-SPEC-001128
   @verifies PPL-SPEC-001129
   @verifies PPL-SPEC-001130
   @verifies PPL-SPEC-001131
   @verifies PPL-SPEC-001132 */
struct Case {
  unsigned operation;
  bool alias = false, guard = false, individual = true;
  unsigned threshold = 16;
};

/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
*/
template <typename T>
void
apply(const Case& c, BD_Shape<T>& value, const BD_Shape<T>& source,
      const Variables_Set& vars, const Constraint_System& guard) {
  switch (c.operation) {
  case 0:
    value.time_elapse_assign(c.alias ? value : source);
    break;
  case 1:
    value.drop_some_non_integer_points();
    break;
  case 2:
    value.drop_some_non_integer_points(vars);
    break;
  case 3:
    value.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                      c.guard ? &guard : nullptr, c.threshold, c.individual);
    break;
  default:
    value.topological_closure_assign();
    break;
  }
}

/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001129
  @verifies PPL-SPEC-001130
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001132
*/
template <typename T>
bool
exercise() {
  const std::vector<Case> cases{{0},
                                {0, true},
                                {1},
                                {2},
                                {4},
                                {3, false, false, true, 16},
                                {3, false, true, true, 16},
                                {3, false, false, false, 16},
                                {3, false, true, false, 1}};
  const Variable x(0);
  const Variables_Set vars(x);
  const Variables_Set original_vars(vars);
  Constraint_System guard;
  guard.insert(x <= 2);
  const auto guard_value = C::observe(guard);
  for (const auto& c : cases) {
    if (c.operation == 3 && std::numeric_limits<Coefficient>::is_bounded &&
        std::numeric_limits<Coefficient>::digits <= 10) {
      continue;
    }
    const std::vector<C::Linear> rows =
      c.operation == 3
        ? std::vector<C::Linear>{{{1}, -254, 1}, {{-1}, 257, 1}}
        : std::vector<C::Linear>{{{2}, -1, 1}, {{-2}, 5, 1}};
    const BD_Shape<T> seed(V::constraints(1, rows)),
      donor(V::constraints(1, {{{1}, -1, 0}}));
    const C::Hull entry = O::conjunction<T>(1, rows),
                  donor_value = O::conjunction<T>(1, {{{1}, -1, 0}});
    C::Hull required = entry;
    if (c.operation == 0) {
      required =
        C::converted<T>(E::time(entry, c.alias ? entry : donor_value));
    }
    if (c.operation == 1 || c.operation == 2) {
      const auto range = C::project(1, C::denotation(entry), {1});
      required = {1,
                  false,
                  {{{-1}, -mpq_class(E::ceil(range.axis.lower)), false},
                   {{1}, mpq_class(E::floor(range.axis.upper)), false}}};
    }
    if (c.operation == 3) {
      required = {1,
                  false,
                  {{{-1}, 0, false},
                   {{1}, c.guard ? mpq_class(1) : mpq_class(255), false}}};
    }
    const auto valid_completed = [&](const BD_Shape<T>& value) {
      if (c.operation == 1 || c.operation == 2) {
        return E::W::included(
                 required,
                 C::projected_hull(1, C::observe(value.constraints()))) &&
               C::subset(1, C::observe(value.constraints()),
                         C::denotation(entry));
      }
      if (c.operation == 3) {
        return C::subset(1, C::denotation(required),
                         C::observe(value.constraints()));
      }
      return C::matches(value, required);
    };
    {
      BD_Shape<T> value(seed), source(donor);
      apply(c, value, source, vars, guard);
      if (!valid_completed(value)) {
        return false;
      }
    }
    const long unlimited = std::numeric_limits<long>::max();
    long total = 0;
    for (long position = -1;; ++position) {
      bool completed = false;
      {
        BD_Shape<T> value(seed), source(donor);
        {
          Box_Allocation::Observe observe;
          Box_Allocation::fail_after = position < 0 ? unlimited : position;
          try {
            apply(c, value, source, vars, guard);
            if (position < 0) {
              total = unlimited - Box_Allocation::fail_after;
            }
            Box_Allocation::fail_after = -1;
            completed = true;
          } catch (const std::bad_alloc&) {
          }
          Box_Allocation::fail_after = -1;
        }
        if (!value.OK() || !C::matches(source, donor_value) ||
            vars != original_vars ||
            !C::subset(1, C::observe(guard), guard_value) ||
            !C::subset(1, guard_value, C::observe(guard))) {
          return false;
        }
        if (completed && !valid_completed(value)) {
          return false;
        }
      }
      if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
        std::cerr << "orphan operation " << c.operation << " position "
                  << position << " bytes " << Box_Allocation::live_bytes()
                  << '\n';
        return false;
      }
      if (position >= 0 && completed) {
        std::cout << "operation " << c.operation << " alias " << c.alias
                  << " guard " << c.guard << " individual " << c.individual
                  << " threshold " << c.threshold << " sites " << total
                  << " terminal " << position << std::endl;
        break;
      }
      if (position >= total) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001128 Exercises owned time-evolution temporaries and
   distinct-rate preservation under allocation failure.
    @verifies PPL-SPEC-001129 Exercises global integer restriction ownership
   under allocation failure.
    @verifies PPL-SPEC-001130 Exercises selected integer restriction and
   selection preservation under allocation failure.
    @verifies PPL-SPEC-001131 Exercises direct, guarded, collective and
   fallback wrapping ownership under allocation failure.
    @verifies PPL-SPEC-001132 Exercises closure identity and ownership on
   admitted allocation histories. */
bool
allocation_failure_histories() {
  return exercise<mpq_class>() && exercise<std::int32_t>();
}
} // namespace

BEGIN_MAIN
DO_TEST(allocation_failure_histories);
END_MAIN

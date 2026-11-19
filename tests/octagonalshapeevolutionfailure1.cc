/* Octagonal evolution allocation failures.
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
#include "octagonalshapeevolutionoracle.hh"
#include "boxallocationfixture.hh"
#include <cstdint>

namespace {

namespace E = Octagonal_Shape_Evolution_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace O = Octagonal_Shape_Value_Oracle;
namespace V = BD_Shape_Value_Oracle;

/* @verifies PPL-SPEC-001222
   @verifies PPL-SPEC-001223
   @verifies PPL-SPEC-001224
   @verifies PPL-SPEC-001225 */
struct Case {
  unsigned operation;
  bool alias = false, guard = false, individual = true;
  unsigned threshold = 16;
};

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
*/
template <typename T>
void
apply(const Case& c, Octagonal_Shape<T>& value,
      const Octagonal_Shape<T>& source, const Variables_Set& vars,
      const Constraint_System& guard) {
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
  default:
    value.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                      c.guard ? &guard : nullptr, c.threshold, c.individual);
    break;
  }
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001223
  @verifies PPL-SPEC-001224
  @verifies PPL-SPEC-001225
*/
template <typename T>
bool
exercise() {
  const std::vector<Case> cases{{0},
                                {0, true},
                                {1},
                                {2},
                                {3, false, false, true, 16},
                                {3, false, true, true, 16},
                                {3, false, false, false, 16},
                                {3, false, true, false, 1}};
  const Variable x(0);
  const Variables_Set vars(x), original_vars(vars);
  Constraint_System guard;
  guard.insert(x <= 2);
  const std::string original_guard = V::record(guard);
  for (const auto& c : cases) {
    if (c.operation == 3 && std::numeric_limits<Coefficient>::is_bounded &&
        std::numeric_limits<Coefficient>::digits <= 10) {
      continue;
    }
    const unsigned dimension = c.operation == 3 ? 1 : 2;
    const std::vector<C::Linear> rows =
      c.operation == 3
        ? std::vector<C::Linear>{{{1}, -254, 1}, {{-1}, 257, 1}}
      : c.operation == 0 ? std::vector<C::Linear>{{{1, 1}, -1, 0},
                                                  {{1, 0}, 0, 1},
                                                  {{0, 1}, 0, 1}}
                         : std::vector<C::Linear>{{{2, 0}, -1, 1},
                                                  {{-2, 0}, 5, 1},
                                                  {{0, 2}, 1, 1},
                                                  {{0, -2}, 3, 1},
                                                  {{-1, -1}, 3, 1}};
    const std::vector<C::Linear> rate_rows =
      dimension == 1
        ? std::vector<C::Linear>{{{1}, -1, 0}}
        : std::vector<C::Linear>{{{1, 0}, -1, 0}, {{0, 1}, 1, 0}};
    const C::Hull entry = E::conjunction<T>(dimension, rows),
                  rate = E::conjunction<T>(dimension, rate_rows);
    const C::Hull time_result =
      c.operation == 0
        ? E::converted<T>(E::time(entry, c.alias ? entry : rate))
        : entry;
    std::vector<C::Halfspaces> required;
    if (c.operation == 1 || c.operation == 2) {
      for (const auto& slice : E::integer_slices(
             entry, c.operation == 1 ? std::vector<unsigned>{0, 1}
                                     : std::vector<unsigned>{0})) {
        required.push_back(slice.rows);
      }
    }
    if (c.operation == 3) {
      required =
        E::wrapped_slices(entry, {0}, BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                          c.guard ? C::observe(guard) : C::Halfspaces{});
    }
    const auto valid_completed = [&](const Octagonal_Shape<T>& value) {
      if (!value.OK() || value.space_dimension() != dimension) {
        return false;
      }
      if (c.operation == 0) {
        return E::matches(value, time_result);
      }
      const auto actual = O::observe(value).rows;
      if ((c.operation == 1 || c.operation == 2) &&
          !C::subset(dimension, actual, C::denotation(entry))) {
        return false;
      }
      for (const auto& slice : required) {
        if (!C::subset(dimension, slice, actual)) {
          return false;
        }
      }
      return true;
    };
    for (bool closed : {false, true}) {
      Octagonal_Shape<T> seed(V::constraints(dimension, rows)),
        donor(V::constraints(dimension, rate_rows));
      if (closed) {
        (void)seed.minimized_constraints();
        (void)donor.minimized_constraints();
      }
      // Warm retained scratch before observing operation-owned allocations.
      {
        Octagonal_Shape<T> value(seed), source(donor);
        apply(c, value, source, vars, guard);
        if (!valid_completed(value) || !E::matches(source, rate)) {
          return false;
        }
      }
      const long unlimited = std::numeric_limits<long>::max();
      long total = 0;
      for (long position = -1; position <= total; ++position) {
        bool completed = false;
        {
          Octagonal_Shape<T> value(seed), source(donor);
          {
            Box_Allocation::Observe observe;
            Box_Allocation::fail_after = position < 0 ? unlimited : position;
            try {
              apply(c, value, source, vars, guard);
              if (position < 0) {
                total = unlimited - Box_Allocation::fail_after;
              }
              completed = true;
            } catch (const std::bad_alloc&) {
              if (position < 0) {
                return false;
              }
            }
            Box_Allocation::fail_after = -1;
          }
          if (vars != original_vars || V::record(guard) != original_guard) {
            return false;
          }
          if (completed &&
              (!valid_completed(value) || !E::matches(source, rate))) {
            return false;
          }
          if (position == total && !completed) {
            return false;
          }
          // A resource exception need not preserve the receiver's geometry or
          // normalization flags. Destruction exercises its surviving
          // ownership.
        }
        if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
          std::cerr << "orphan operation " << c.operation << " position "
                    << position << " bytes " << Box_Allocation::live_bytes()
                    << '\n';
          return false;
        }
      }
      // A new receiver must still complete after every injected frontier.
      Octagonal_Shape<T> retry(seed), source(donor);
      apply(c, retry, source, vars, guard);
      if (!valid_completed(retry) || !E::matches(source, rate)) {
        return false;
      }
      std::cout << "operation " << c.operation << " alias " << c.alias
                << " guard " << c.guard << " individual " << c.individual
                << " threshold " << c.threshold << " integral "
                << std::numeric_limits<T>::is_integer << " closed " << closed
                << " sites " << total << std::endl;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001222 Exercises destruction of time-evolution
   temporaries at every observed C++ allocation frontier, with distinct and
   self-aliased rates and signed-sum correlations.
    @verifies PPL-SPEC-001223 Exercises global integer restriction ownership
   and successful preservation of integer points.
    @verifies PPL-SPEC-001224 Exercises selected integer restriction ownership
   and successful preservation of real fibers.
    @verifies PPL-SPEC-001225 Exercises direct, guarded, collective and
   fallback wrapping ownership and const-input preservation. */
bool
allocation_failure_histories() {
  return exercise<mpq_class>() && exercise<std::int32_t>();
}

/*!
  @verifies PPL-SPEC-001226
*/
template <typename T>
bool
topology_profile() {
  const Variable x(0), y(1);
  for (unsigned history = 0; history != 7; ++history) {
    Octagonal_Shape<T> value(history < 2 ? 0 : 2,
                             history % 2 == 0 ? EMPTY : UNIVERSE);
    if (history >= 4) {
      value = Octagonal_Shape<T>(2);
      value.add_constraint(x + y == 1);
      if (history == 5) {
        (void)value.minimized_constraints();
      }
      if (history == 6) {
        value.add_constraint(x <= 0);
        value.add_constraint(x >= 1);
      }
    }
    const std::string before = V::record(value);
    bool completed = false;
    {
      Box_Allocation::Observe observe;
      Box_Allocation::fail_after = 0;
      try {
        value.topological_closure_assign();
        value.topological_closure_assign();
        completed = true;
      } catch (const std::bad_alloc&) {
      }
      const bool allocation_free = Box_Allocation::fail_after == 0;
      Box_Allocation::fail_after = -1;
      if (!completed || !allocation_free) {
        return false;
      }
    }
    if (V::record(value) != before || Box_Allocation::exhausted ||
        Box_Allocation::live_bytes() != 0) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001226 Checks the literal closure identity without
   allocation, including cold and closed signed-sum rows and latent emptiness.
 */
bool
allocation_free_topological_identity() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  for (auto direction : {ROUND_UP, ROUND_DOWN}) {
    struct Restore {
      fpu_rounding_control_word_type saved;

      ~Restore() {
        fpu_restore_rounding_direction(saved);
      }
    } restore{fpu_save_rounding_direction(round_fpu_dir(direction))};

    if (!topology_profile<mpq_class>() || !topology_profile<std::int32_t>() ||
        fpu_get_rounding_direction() != round_fpu_dir(direction)) {
      return false;
    }
  }
  return true;
#else
  return topology_profile<mpq_class>() && topology_profile<std::int32_t>();
#endif
}
} // namespace

BEGIN_MAIN
DO_TEST(allocation_failure_histories);
DO_TEST(allocation_free_topological_identity);
END_MAIN

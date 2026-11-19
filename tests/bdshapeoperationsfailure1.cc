/* Bounded-difference operation allocation failures.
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
#include "bdshapeoperationoracle.hh"
#include "boxallocationfixture.hh"
#include <cstdint>

namespace {

namespace O = BD_Shape_Operation_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
/* @verifies PPL-SPEC-001090
   @verifies PPL-SPEC-001091
   @verifies PPL-SPEC-001092
   @verifies PPL-SPEC-001093
   @verifies PPL-SPEC-001094
   @verifies PPL-SPEC-001095
   @verifies PPL-SPEC-001096
   @verifies PPL-SPEC-001097
   @verifies PPL-SPEC-001098
   @verifies PPL-SPEC-001099
   @verifies PPL-SPEC-001100
   @verifies PPL-SPEC-001101 */
using Linear = C::Linear;

/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001094
  @verifies PPL-SPEC-001095
  @verifies PPL-SPEC-001096
  @verifies PPL-SPEC-001097
  @verifies PPL-SPEC-001098
  @verifies PPL-SPEC-001099
  @verifies PPL-SPEC-001100
  @verifies PPL-SPEC-001101
*/
template <typename T>
void
apply(unsigned operation, BD_Shape<T>& value, const BD_Shape<T>& donor,
      Constraint_System& cs, Congruence_System& cgs) {
  const Variable x(0), y(1);
  switch (operation) {
  case 0:
    value.add_constraint(3 * x >= 1);
    break;
  case 1:
    value.add_constraints(cs);
    break;
  case 2:
    value.add_recycled_constraints(cs);
    break;
  case 3:
    value.add_congruence((2 * x %= 3) / 0);
    break;
  case 4:
    value.add_congruences(cgs);
    break;
  case 5:
    value.add_recycled_congruences(cgs);
    break;
  case 6:
    value.refine_with_constraint(3 * x >= 1);
    break;
  case 7:
    value.refine_with_constraints(cs);
    break;
  case 8:
    value.refine_with_congruence((2 * x %= 3) / 0);
    break;
  case 9:
    value.refine_with_congruences(cgs);
    break;
  case 10:
    value.unconstrain(y);
    break;
  case 11:
    value.unconstrain(Variables_Set(x, y));
    break;
  case 12:
    value.intersection_assign(donor);
    break;
  case 13:
    value.upper_bound_assign(donor);
    break;
  case 14:
    (void)value.upper_bound_assign_if_exact(donor);
    break;
  case 15:
    if constexpr (std::numeric_limits<T>::is_integer) {
      (void)value.integer_upper_bound_assign_if_exact(donor);
    }
    break;
  case 16:
    value.difference_assign(donor);
    break;
  case 17:
    (void)value.simplify_using_context_assign(donor);
    break;
  }
}

/*!
  @verifies PPL-SPEC-001090
  @verifies PPL-SPEC-001091
  @verifies PPL-SPEC-001092
  @verifies PPL-SPEC-001093
  @verifies PPL-SPEC-001094
  @verifies PPL-SPEC-001095
  @verifies PPL-SPEC-001096
  @verifies PPL-SPEC-001097
  @verifies PPL-SPEC-001098
  @verifies PPL-SPEC-001099
  @verifies PPL-SPEC-001100
  @verifies PPL-SPEC-001101
*/
template <typename T>
bool
exercise() {
  const std::vector<Linear> left{
    {{1, 0}, 0, 1}, {{-1, 0}, 3, 1}, {{1, -1}, -1, 0}};
  const std::vector<Linear> right{
    {{1, 0}, 0, 1}, {{-1, 0}, 2, 1}, {{0, 1}, 0, 1}, {{0, -1}, 3, 1}};
  const BD_Shape<T> seed(V::constraints(2, left)),
    other(V::constraints(2, right));
  const Variable x(0), y(1);
  Constraint_System cs;
  cs.insert(x <= 2);
  cs.insert(y >= -1);
  Congruence_System cgs;
  cgs.insert((x - y %= 1) / 0);
  cgs.insert((2 * x %= 3) / 0);
  for (unsigned operation = 0; operation < 18; ++operation) {
    if (operation == 15 && !std::numeric_limits<T>::is_integer) {
      continue;
    }
    for (bool alias : {false, true}) {
      if (alias && operation < 12) {
        continue;
      }
      // Warm shared scratch on disposable owners, preserving the uncached
      // receiver and donor histories used by every subsequent trial.
      {
        BD_Shape<T> warm(seed), source(other);
        Constraint_System input(cs);
        Congruence_System congruences(cgs);
        apply(operation, warm, alias ? warm : source, input, congruences);
        if (!warm.OK() || !source.OK()) {
          return false;
        }
      }
      const long limit = std::numeric_limits<long>::max();
      long allocations = 0;
      for (long position = -1;; ++position) {
        const long injected = position < 0 ? limit : position;
        bool completed = false;
        {
          BD_Shape<T> value(seed), source(other);
          Constraint_System input(cs);
          Congruence_System congruences(cgs);
          {
            Box_Allocation::Observe observe;
            Box_Allocation::fail_after = injected;
            try {
              apply(operation, value, alias ? value : source, input,
                    congruences);
              allocations = position < 0 ? limit - Box_Allocation::fail_after
                                         : allocations;
              Box_Allocation::fail_after = -1;
              completed = true;
            } catch (const std::bad_alloc&) {
            }
            Box_Allocation::fail_after = -1;
          }
          if (!value.OK() || !source.OK()) {
            std::cerr << "invalid state op " << operation << " alias "
                      << alias << " position " << position << "\n";
            return false;
          }
          if (!C::matches(source, O::conjunction<T>(2, right))) {
            return false;
          }
        }
        // All trial owners have died; source-owned cache growth therefore
        // cannot be confused with orphaned operation allocations.
        if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
          std::cerr << "unreleased resources op " << operation << " alias "
                    << alias << " position " << position << " bytes "
                    << Box_Allocation::live_bytes() << "\n";
          return false;
        }
        if (position >= 0 && completed) {
          std::cout << "op " << operation << " alias " << alias
                    << " allocation sites " << allocations << "\n";
          break;
        }
        if (position >= allocations) {
          std::cerr << "no terminal success op " << operation << " position "
                    << position << " allocations " << allocations << "\n";
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001090
    @verifies PPL-SPEC-001091
    @verifies PPL-SPEC-001092
    @verifies PPL-SPEC-001093
    @verifies PPL-SPEC-001094
    @verifies PPL-SPEC-001095
    @verifies PPL-SPEC-001096
    @verifies PPL-SPEC-001097
    @verifies PPL-SPEC-001098
    @verifies PPL-SPEC-001100
    @verifies PPL-SPEC-001101 Checks recoverable allocation failures and
    surviving value ownership with exact rational boundaries. */
bool
rational_allocation_failures() {
  return exercise<mpq_class>();
}

/*! @verifies PPL-SPEC-001090
    @verifies PPL-SPEC-001091
    @verifies PPL-SPEC-001092
    @verifies PPL-SPEC-001093
    @verifies PPL-SPEC-001094
    @verifies PPL-SPEC-001095
    @verifies PPL-SPEC-001096
    @verifies PPL-SPEC-001097
    @verifies PPL-SPEC-001098
    @verifies PPL-SPEC-001099
    @verifies PPL-SPEC-001100
    @verifies PPL-SPEC-001101 Checks allocation failure cleanup and terminal
    successful calls with bounded integral boundaries. */
bool
integral_allocation_failures() {
  return exercise<std::int8_t>();
}
} // namespace

BEGIN_MAIN
DO_TEST(rational_allocation_failures);
DO_TEST(integral_allocation_failures);
END_MAIN

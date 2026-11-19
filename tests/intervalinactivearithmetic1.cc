/* Defined inactive storage after interval arithmetic.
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

#include "ppl_header.hh"
#include <cstdio>

#if defined(__has_include)
#if __has_include(<valgrind/memcheck.h>)
#include <valgrind/memcheck.h>
#define PPL_TEST_DEFINED(object)                                             \
  VALGRIND_CHECK_MEM_IS_DEFINED(&(object), sizeof(object))
#endif // __has_include(<valgrind/memcheck.h>)
#endif // defined(__has_include)
#ifndef PPL_TEST_DEFINED
#define PPL_TEST_DEFINED(object) 0
#endif // !defined(PPL_TEST_DEFINED)

using namespace Parma_Polyhedra_Library;

namespace {
/*!
  \brief Probe inactive endpoint storage during boundary arithmetic.
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
*/
using Info = Interval_Info_Bitset<unsigned int, Integer_Interval_Info_Policy>;
/*!
  \brief Probe inactive endpoint storage during boundary arithmetic.
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
*/
using Probe_Interval = Interval<int, Info>;

/*!
  \brief Probe inactive endpoint storage during boundary arithmetic.
  \param value Input value inspected or supplied by this control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
*/
bool
universe_storage_is_defined(const Probe_Interval& value) {
  // Observe storage definedness, not the numeric value of an inactive bound.
  const bool lower_defined = PPL_TEST_DEFINED(value.lower()) == 0;
  const bool upper_defined = PPL_TEST_DEFINED(value.upper()) == 0;
  return lower_defined && upper_defined && value.is_universe();
}

} // namespace

/*!
  \brief Run the intervalinactivearithmetic1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001079
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
*/
int
main() {
  Probe_Interval universe(UNIVERSE), finite(2), result(17);
  result.neg_assign(universe);
  if (!universe_storage_is_defined(result)) {
    return 1;
  }
  result.assign(17);
  result.sub_assign(universe, finite);
  if (!universe_storage_is_defined(result)) {
    return 2;
  }
  result.assign(17);
  result.div_assign(universe, finite);
  if (!universe_storage_is_defined(result)) {
    return 3;
  }
  for (unsigned operation = 0; operation != 3; ++operation) {
    Probe_Interval alias(17);
    alias.assign(UNIVERSE);
    if (operation == 0) {
      alias.neg_assign(alias);
    } else if (operation == 1) {
      alias.sub_assign(alias, finite);
    } else {
      alias.div_assign(alias, finite);
    }
    if (!universe_storage_is_defined(alias)) {
      return 4;
    }
  }
  std::puts("six exact universe and self-alias results passed");
}

#undef PPL_TEST_DEFINED

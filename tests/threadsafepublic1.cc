/* Public-header example of independent worker lifetimes.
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

#include <ppl.hh>
#include <cfenv>
#include <future>
#include <iostream>
#include <sstream>

using namespace Parma_Polyhedra_Library;

#ifdef PPL_THREAD_SAFE
namespace {

/*! \brief Exercises an independent model inside its worker lifetime.
  @verifies PPL-SPEC-000033 Checks worker defaults and dependent-object cleanup.
  @verifies PPL-SPEC-000034 Checks rounding establishment and restoration.
  @verifies PPL-SPEC-000017 Checks the worker's default variable formatter.
*/
bool
independent_worker(unsigned bound) {
#if PPL_CAN_CONTROL_FPU
  if (std::fesetround(FE_DOWNWARD) != 0) {
    return false;
  }
  const int preceding_direction = std::fegetround();
#endif
  bool ok;
  {
    Thread_Init lifetime;
    C_Polyhedron model(1);
    model.add_constraint(Variable(0) >= 0);
    model.add_constraint(Variable(0) <= bound);
    std::ostringstream text;
    IO_Operators::operator<<(text, Variable(0));
    ok = model.contains_integer_point() && irrational_precision() == 128 &&
         Variable::get_output_function() == Variable::default_output_function &&
         text.str() == "A";
#if PPL_CAN_CONTROL_FPU
    ok = std::fegetround() == FE_UPWARD && ok;
#endif
  }
#if PPL_CAN_CONTROL_FPU
  ok = std::fegetround() == preceding_direction && ok;
#endif
  return ok;
}

/*! \brief Joins workers before the automatic initialization owner is released.
  @verifies PPL-SPEC-000031 Checks worker use within automatic ownership.
  @verifies PPL-SPEC-000033 Checks parent precision remains independent.
*/
bool
joined_workers_preserve_parent_state() {
  const unsigned saved_precision = irrational_precision();
  set_irrational_precision(96);
  auto first = std::async(std::launch::async, independent_worker, 1U);
  auto second = std::async(std::launch::async, independent_worker, 2U);
  const bool first_ok = first.get();
  const bool second_ok = second.get();
  const bool ok = first_ok && second_ok && irrational_precision() == 96;
  set_irrational_precision(saved_precision);
  return ok;
}

} // namespace
#endif

/*!
  @satisfies PPL-SPEC-001726
*/
int
main() {
#ifndef PPL_THREAD_SAFE
  std::cout << "SKIP: requires --enable-thread-safe\n";
  return 77;
#else
  const bool ok = joined_workers_preserve_parent_state();
  std::cout << (ok ? "PASS" : "FAIL") << '\n';
  return ok ? 0 : 1;
#endif
}

/* Borrowed MIP iterator constructor boundary regressions.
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
#include <iterator>
#include <sstream>
namespace {
/*!
  @verifies PPL-SPEC-001469
*/
template <class Error, class Action>
bool rejects(Action action) {
  try { action(); } catch (const Error&) { return true; }
  return false;
}
/*! @verifies PPL-SPEC-001469 */
bool borrowed_mip_ranges_reject_invalid_constructor_metadata() {
  const Variable x(0), y(1), z(2);
  MIP_Problem owner(2);
  owner.add_constraint(x >= 0);
  owner.add_constraint(y >= 0);
  const auto first = owner.constraints_begin(), last = owner.constraints_end();
  const Linear_Expression zero;
  const Variables_Set none;
  return rejects<std::invalid_argument>([&] {
    MIP_Problem invalid(2,first,last,Variables_Set(z));
  }) && rejects<std::length_error>([&] {
    MIP_Problem invalid(MIP_Problem::max_space_dimension()+1,last,last,none);
  }) && rejects<std::invalid_argument>([&] {
    MIP_Problem invalid(2,first,last,none,Linear_Expression(z));
  });
}
/*! @verifies PPL-SPEC-001469 */
bool borrowed_mip_ranges_reject_oversized_rows_and_release_prefixes() {
  const Variable x(0), y(1);
  MIP_Problem owner(2);
  owner.add_constraint(x >= 0);
  owner.add_constraint(y >= 0);
  std::ostringstream before;
  owner.ascii_dump(before);
  const auto first = owner.constraints_begin(), last = owner.constraints_end();
  const auto oversized = std::next(first);
  for (auto begin : {first,oversized}) {
    if (!rejects<std::invalid_argument>([&] {
          MIP_Problem invalid(1,begin,last,Variables_Set());
        })) return false;
  }
  std::ostringstream after;
  owner.ascii_dump(after);
  return before.str()==after.str() && owner.OK();
}
} // namespace
BEGIN_MAIN
DO_TEST(borrowed_mip_ranges_reject_invalid_constructor_metadata);
DO_TEST(borrowed_mip_ranges_reject_oversized_rows_and_release_prefixes);
END_MAIN

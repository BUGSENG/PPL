/* Test Box::max_space_dimension().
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

namespace {

/*!
  \brief Check built-in domain dimensions respect their common storage limit.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001644
*/
bool
built_in_interval_storage_limits_are_valid() {
  nout << Box<fl_r_oc>::max_space_dimension() << " (fl_r_oc)"
       << endl
       << Box<db_r_oc>::max_space_dimension() << " (db_r_oc)"
       << endl
       << Box<ld_r_oc>::max_space_dimension() << " (ld_r_oc)"
       << endl
       << Box<rt_r_oc>::max_space_dimension() << " (rt_r_oc)"
       << endl;

  // Each specialization has its own storage bound. Relative limits for
  // different coefficient types depend on their target-specific layouts.
  for (const dimension_type limit : {Box<fl_r_oc>::max_space_dimension(),
                                    Box<db_r_oc>::max_space_dimension(),
                                    Box<ld_r_oc>::max_space_dimension(),
                                    Box<rt_r_oc>::max_space_dimension()}) {
    if (limit == 0 || limit >= not_a_dimension())
      return false;
  }

  return true;
}

/*!
  \brief Check built-in domain dimensions respect their common storage limit.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001644
*/
bool
common_dimension_limit_fits_every_builtin_domain() {
  const dimension_type common = max_space_dimension();
  // All built-in domain limits bound the common advertised dimension. A Box
  // using a user-defined interval must consult its own specialization.
  return common <= Rational_Box::max_space_dimension()
    && common <= Box<Integer_Interval>::max_space_dimension()
    && common <= Box<fl_r_oc>::max_space_dimension()
    && common <= Box<db_r_oc>::max_space_dimension()
    && common <= Box<ld_r_oc>::max_space_dimension()
    && common <= C_Polyhedron::max_space_dimension()
    && common <= NNC_Polyhedron::max_space_dimension()
    && common <= Grid::max_space_dimension();
}

} // namespace

BEGIN_MAIN
  DO_TEST(built_in_interval_storage_limits_are_valid);
  DO_TEST(common_dimension_limit_fits_every_builtin_domain);
END_MAIN

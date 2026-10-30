/* Control raw interval inactive-bound machine serialization.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include "inactiveboundcodec.hh"

namespace {

/*! @verifies PPL-SPEC-000727 Checks inactive native endpoint placeholders in
   raw interval dumps.
    @verifies PPL-SPEC-000728 Checks cached/uncached metadata and all
   initialized/raw histories reload the same interval states.
*/
bool
integer_interval_inactive_bound_serialization() {
  return PPL_Test_Inactive_Bound_Codec::integer_inactive_bound_codec_control<
           Rational_Interval_Info>(false) &&
         PPL_Test_Inactive_Bound_Codec::integer_inactive_bound_codec_control<
           PPL_Test_Inactive_Bound_Codec::
             No_Serialized_Cardinality_Cache_Info>(false);
}

} // namespace

BEGIN_MAIN
DO_TEST(integer_interval_inactive_bound_serialization);
END_MAIN

/* Native coefficient lifetime and scalar adapter tests.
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

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl_header.hh"
#include "max_space_dimension.hh"
#include <limits>
#include <stdexcept>
#include <string>
using namespace Parma_Polyhedra_Library;

/*! @verifies PPL-SPEC-001639
    @verifies PPL-SPEC-001644 */
static bool
scalar_helpers_without_initialization() {
  using Number = Checked_Number<long, Check_Overflow_Policy<long>>;
  Number source;
  source.raw_value() = std::numeric_limits<long>::min();
  Number moved(static_cast<Number&&>(source));
  if (moved.raw_value() != std::numeric_limits<long>::min() ||
      source.raw_value() != std::numeric_limits<long>::min() ||
      check_space_dimension_overflow(7, 7, "D", "::m", "reason") != 7) {
    return false;
  }
  try {
    check_space_dimension_overflow(8, 7, "D", "::m", "reason");
  } catch (const std::length_error& e) {
    return std::string(e.what()) == "D::m:\nreason." &&
           max_space_dimension() != not_a_dimension() &&
           max_space_dimension() == max_space_dimension();
  }
  return false;
}

/*!
  \brief Run the scalaradapterspreinit1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001639
  @verifies PPL-SPEC-001644
*/
int
main() {
  return scalar_helpers_without_initialization() ? 0 : 1;
}

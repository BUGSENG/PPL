/* C++ arithmetic helper for the gradual-underflow C entry point.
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

#include "ppl-config.h"
#include "fpu_gradual_underflow.hh"

/*! @satisfies PPL-SPEC-001725 */
extern "C" int
ppl_test_gradual_underflow(void);

/*! @satisfies PPL-SPEC-001725 */
extern "C" int
ppl_test_gradual_underflow(void) {
  return check_supported_gradual_underflow() ? 0 : 1;
}

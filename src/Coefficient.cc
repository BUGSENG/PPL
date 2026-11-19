/* Coefficient class implementation (non-inline functions).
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

#include "ppl-config.h"
#include "Coefficient_defs.hh"
#include <memory>

namespace Parma_Polyhedra_Library {

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
void
Coefficient_constants_initialize() {
}

void
Coefficient_constants_finalize() {
}
#endif

#ifdef PPL_GMP_INTEGERS
/*!
  \brief Holds the initialized shared zero and one coefficient owners for the
    specified acquisition/release stage.
  @satisfies PPL-SPEC-000046
  @satisfies PPL-SPEC-000047
*/
PPL_TLS constinit const Coefficient* Coefficient_zero_p = nullptr;
/*!
  \brief Holds the initialized shared zero and one coefficient owners for the
    specified acquisition/release stage.
  @satisfies PPL-SPEC-000046
  @satisfies PPL-SPEC-000047
*/
PPL_TLS constinit const Coefficient* Coefficient_one_p = nullptr;

void
Coefficient_constants_initialize() {
  PPL_ASSERT(Coefficient_zero_p == nullptr);
  PPL_ASSERT(Coefficient_one_p == nullptr);
  std::unique_ptr<const Coefficient> zero(new Coefficient(0));
  std::unique_ptr<const Coefficient> one(new Coefficient(1));
  Coefficient_zero_p = zero.release();
  Coefficient_one_p = one.release();
}

void
Coefficient_constants_finalize() {
  PPL_ASSERT(Coefficient_zero_p != nullptr);
  delete Coefficient_zero_p;
  Coefficient_zero_p = nullptr;

  PPL_ASSERT(Coefficient_one_p != nullptr);
  delete Coefficient_one_p;
  Coefficient_one_p = nullptr;
}
#endif

} // namespace Parma_Polyhedra_Library

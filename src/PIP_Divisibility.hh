/* Private exact divisibility tests for integer PIP arithmetic.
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
along with this program; if not, see <https://www.gnu.org/licenses/>. */

#ifndef PPL_PIP_DIVISIBILITY_HH
#define PPL_PIP_DIVISIBILITY_HH 1

#include "Coefficient_defs.hh"
#include "assertions.hh"

namespace Parma_Polyhedra_Library {
namespace PIP_Implementation {

// PIP pivot coefficients and scaling denominators are positive. In particular,
// a bounded coefficient's minimum value cannot be divided by negative one.
// Keep the bounded operation typed so its configured arithmetic policy applies.
/*! @satisfies PPL-SPEC-001489 */
inline bool
coefficient_is_divisible(Coefficient_traits::const_reference numerator,
                         Coefficient_traits::const_reference divisor) {
  PPL_ASSERT(divisor > 0);
#ifdef PPL_GMP_INTEGERS
  return mpz_divisible_p(raw_value(numerator).get_mpz_t(),
                         raw_value(divisor).get_mpz_t()) != 0;
#else
  return numerator % divisor == 0;
#endif
}

} // namespace PIP_Implementation
} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_PIP_DIVISIBILITY_HH)

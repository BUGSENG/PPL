/* Shared declarations for mixed-integer optimization tests.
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

#ifndef PPL_TEST_MIP_TEST_DECLARATIONS_HH
#define PPL_TEST_MIP_TEST_DECLARATIONS_HH 1

#include "Coefficient_defs.hh"
#include "Generator_types.hh"
#include "Variables_Set_types.hh"
#include "globals_types.hh"

bool test_coordinate_is_integral(
  Parma_Polyhedra_Library::Coefficient_traits::const_reference,
  Parma_Polyhedra_Library::Coefficient_traits::const_reference);
Parma_Polyhedra_Library::dimension_type test_first_fractional_coordinate(
  const Parma_Polyhedra_Library::Generator&,
  const Parma_Polyhedra_Library::Variables_Set&);
bool test_pricing_bounds();
bool reduced_pricing_bounds_preserve_sums_on_overflow();
bool pricing_overflow_preserves_exact_candidates();

#endif // !defined(PPL_TEST_MIP_TEST_DECLARATIONS_HH)

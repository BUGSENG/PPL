/* Public constant identities across translation units.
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
site: https://bugseng.com/ppl . */

#ifndef PPL_TEST_CONSTANT_ADDRESSES_HH
#define PPL_TEST_CONSTANT_ADDRESSES_HH
#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl.hh"
#include <array>
using namespace Parma_Polyhedra_Library;

#define PPL_TEST_CONSTANT_ADDRESSES \
  &Constraint::default_representation, \
  &Congruence::default_representation, \
  &Generator::default_representation, \
  &Grid_Generator::default_representation, \
  &Constraint_System::default_representation, \
  &Congruence_System::default_representation, \
  &Generator_System::default_representation, \
  &Grid_Generator_System::default_representation, \
  &Linear_Expression::default_representation, \
  &float_ieee754_half::SGN_MASK, &float_ieee754_single::EXPONENT_BITS, \
  &float_ieee754_double::MANTISSA_BITS, &float_ieee754_quad::EXPONENT_MIN_DENORM, \
  &float_intel_double_extended::MANTISSA_BITS, \
  &Boundary_NS::Property::default_value, \
  &Interval_NS::Property::unsupported_value, \
  &std::numeric_limits<Coefficient>::has_infinity

/*! Address table shared by the translation-unit constant identity controls.
    @verifies PPL-SPEC-001584
*/
using Constant_Addresses = std::array<const void*, 17>;
/*! Reads the public constant addresses in the companion translation unit.
    \return The address table formed by that translation unit.
    @verifies PPL-SPEC-001584
*/
Constant_Addresses remote_constant_addresses();
#endif

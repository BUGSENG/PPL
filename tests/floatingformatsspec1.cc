/* Finite floating-format value-set contracts.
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

#include "ppl-config.h"
#include "Float_defs.hh"
#include <algorithm>
#include <array>
#include <iostream>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-001014
*/
struct Model {
  Floating_Point_Format id;
  int minimum_binade, maximum_binade;
  unsigned precision;
  bool hexadecimal;
};

/*!
  @verifies PPL-SPEC-001014
*/
const std::array<Model, 7> models = {
  {{IEEE754_HALF, -24, 15, 11, false},
   {IEEE754_SINGLE, -149, 127, 24, false},
   {IEEE754_DOUBLE, -1074, 1023, 53, false},
   {IEEE754_QUAD, -16494, 16383, 113, false},
   {INTEL_DOUBLE_EXTENDED, -16445, 16383, 64, false},
   {IBM_SINGLE, -260, 251, 6, true},
   {IBM_DOUBLE, -260, 251, 14, true}}};

/*!
  @verifies PPL-SPEC-001014
*/
int
floor_four(int value) {
  return value >= 0 ? value / 4 : -((-value + 3) / 4);
}

/*!
  @verifies PPL-SPEC-001014
*/
int
quantum(const Model& m, int binade) {
  if (m.hexadecimal) {
    return 4 * (floor_four(binade) + 1 - static_cast<int>(m.precision));
  }
  return std::max(binade - static_cast<int>(m.precision) + 1,
                  m.minimum_binade);
}

// Positive finite values in each binary binade occupy exactly a dyadic grid.
// Sign symmetry and the shared real zero complete the finite value sets.
/*!
  @verifies PPL-SPEC-001014
*/
bool
source_values_fit(const Model& target, const Model& source) {
  if (source.minimum_binade < target.minimum_binade ||
      source.maximum_binade > target.maximum_binade) {
    return false;
  }
  for (int exponent = source.minimum_binade;
       exponent <= source.maximum_binade; ++exponent) {
    if (quantum(source, exponent) < quantum(target, exponent)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001014 Checks every finite-value inclusion against
 * independently characterized range and per-binade grids, without host
 * floating-point arithmetic. */
bool
all_format_pairs() {
  for (const auto& first : models) {
    for (const auto& second : models) {
      const bool expected = !source_values_fit(first, second);
      if (is_less_precise_than(first.id, second.id) != expected) {
        std::cerr << "format pair " << first.id << "," << second.id
                  << " differs\n";
        return false;
      }
    }
  }
  return is_less_precise_than(IBM_SINGLE, IEEE754_SINGLE) &&
         is_less_precise_than(IEEE754_SINGLE, IBM_SINGLE) &&
         is_less_precise_than(IBM_DOUBLE, IEEE754_DOUBLE) &&
         is_less_precise_than(IEEE754_DOUBLE, IBM_DOUBLE);
}
} // namespace

/*!
  \brief Run the floatingformatsspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001014
*/
int
main() {
  return all_format_pairs() ? 0 : 1;
}

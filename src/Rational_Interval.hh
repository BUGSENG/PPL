/* Rational_Interval class declaration and implementation.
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

#ifndef PPL_RATIONAL_INTERVAL_HH
#define PPL_RATIONAL_INTERVAL_HH 1

#include "Interval_defs.hh"
#include <gmpxx.h>

namespace Parma_Polyhedra_Library {

/*! @satisfies PPL-SPEC-000701 Selects the preset interval endpoint and metadata capabilities. */
struct Rational_Interval_Info_Policy {
  static constexpr bool store_special = true;
  static constexpr bool store_open = true;
  static constexpr bool cache_empty = true;
  static constexpr bool cache_singleton = true;
  static constexpr bool cache_normalized = false;
  static constexpr int next_bit = 0;
  static constexpr bool may_be_empty = true;
  static constexpr bool may_contain_infinity = false;
  static constexpr bool check_inexact = false;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Selects the exact rational interval carrier and policy-specific
    metadata used by its value protocol.
  @satisfies PPL-SPEC-000701
  @satisfies PPL-SPEC-000665
*/
#endif
/* @satisfies PPL-SPEC-000701
   @satisfies PPL-SPEC-000665 */
typedef Interval_Info_Bitset<unsigned int,
                             Rational_Interval_Info_Policy> Rational_Interval_Info;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! An interval with rational, possibly open boundaries.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000701 Exposes the configured owned interval value type. */
typedef Interval<mpq_class, Rational_Interval_Info> Rational_Interval;

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_RATIONAL_INTERVAL_HH)

/* Checked integer conversions for independent test oracles.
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

#ifndef PPL_TEST_CHECKED_CONVERSIONS_HH
#define PPL_TEST_CHECKED_CONVERSIONS_HH 1

#include <gmpxx.h>
#include <stdexcept>
#include <utility>

namespace PPL_Test {

// An oracle must reject an unrepresentable input instead of truncating it.
template <typename To, typename From>
constexpr To checked_integer_cast(From value) {
  if (!std::in_range<To>(value)) {
    throw std::range_error("Test oracle integer conversion is out of range.");
  }
  return static_cast<To>(value);
}

inline int checked_int(const mpz_class& value) {
  if (!value.fits_sint_p()) {
    throw std::range_error("Test oracle GMP value does not fit int.");
  }
  return static_cast<int>(value.get_si());
}

} // namespace PPL_Test

#endif // !defined(PPL_TEST_CHECKED_CONVERSIONS_HH)

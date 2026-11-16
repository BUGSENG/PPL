/* Supported native numeric types.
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

#ifndef PPL_IS_NATIVE_HH
#define PPL_IS_NATIVE_HH 1

#include <gmpxx.h>
#include <type_traits>

namespace Parma_Polyhedra_Library {

// PPL's native numeric types exclude bool, wide character types and
// cv-qualified types, and include GMP numbers and supported floating types.
/*! @satisfies PPL-SPEC-000556 */
template <typename T>
struct Is_Native : public std::false_type {
};

/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<char> : public std::true_type { };
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<signed char> : public std::true_type { };
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<signed short> : public std::true_type { };
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<signed int> : public std::true_type { };
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<signed long> : public std::true_type { };
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<signed long long> : public std::true_type { };
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<unsigned char> : public std::true_type { };
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<unsigned short> : public std::true_type { };
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<unsigned int> : public std::true_type { };
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<unsigned long> : public std::true_type { };
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<unsigned long long> : public std::true_type { };

#if PPL_SUPPORTED_FLOAT
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<float> : public std::true_type { };
#endif
#if PPL_SUPPORTED_DOUBLE
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<double> : public std::true_type { };
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<long double> : public std::true_type { };
#endif

/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<mpz_class> : public std::true_type { };

/*! @satisfies PPL-SPEC-000556 */
template <> struct Is_Native<mpq_class> : public std::true_type { };

/*! @satisfies PPL-SPEC-000556 Classifies the supported raw scalar family. */
template <typename T>
concept Native_Number = bool(Is_Native<T>::value);

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_IS_NATIVE_HH)

/* Representable Java dimension limits and counts.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>. */

#ifndef PPL_ppl_java_limits_hh
#define PPL_ppl_java_limits_hh 1

#include <jni.h>
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace Parma_Polyhedra_Library::Interfaces::Java {

//! Returns the largest Java dimension allowed by an unsigned native limit.
/*! @satisfies PPL-SPEC-001729 */
template <typename Unsigned>
inline jlong
java_dimension_limit(Unsigned native_limit) {
  static_assert(std::is_integral_v<Unsigned>
                && std::is_unsigned_v<Unsigned>);
  constexpr jlong java_limit = (std::numeric_limits<jlong>::max)();
  if constexpr (std::numeric_limits<Unsigned>::digits
                > std::numeric_limits<jlong>::digits) {
    if (native_limit > static_cast<Unsigned>(java_limit)) {
      return java_limit;
    }
  }
  return static_cast<jlong>(native_limit);
}

//! Converts an actual unsigned count without losing its value.
/*! @satisfies PPL-SPEC-001729 */
template <typename Unsigned>
inline jlong
java_unsigned_value(Unsigned native_value) {
  static_assert(std::is_integral_v<Unsigned>
                && std::is_unsigned_v<Unsigned>);
  if constexpr (std::numeric_limits<Unsigned>::digits
                > std::numeric_limits<jlong>::digits) {
    if (native_value > static_cast<Unsigned>(
                         (std::numeric_limits<jlong>::max)())) {
      throw std::overflow_error("Native count exceeds the Java long range.");
    }
  }
  return static_cast<jlong>(native_value);
}

//! Checks both increments before either can change the native problem.
/*! @satisfies PPL-SPEC-001729 */
template <typename Unsigned>
inline void
check_java_dimension_growth(Unsigned current, Unsigned first,
                            Unsigned second, Unsigned native_limit) {
  Unsigned available = static_cast<Unsigned>(java_dimension_limit(native_limit));
  if (current > available || first > available - current
      || second > available - current - first) {
    throw std::length_error("The Java maximum space dimension is exceeded.");
  }
}

} // namespace Parma_Polyhedra_Library::Interfaces::Java

#endif // !defined(PPL_ppl_java_limits_hh)

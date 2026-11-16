/* Inline functions implementing distances.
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

#ifndef PPL_DISTANCES_INLINES_HH
#define PPL_DISTANCES_INLINES_HH 1

#include "Result_defs.hh"
#include "Checked_Number_types.hh"
#include "C_Integer.hh"
#include "Is_Native.hh"
#include <type_traits>

namespace Parma_Polyhedra_Library {

/*!
  \brief Identifies the scalar storage type used by distance arithmetic.

  @satisfies PPL-SPEC-000770
  @satisfies PPL-SPEC-000799
  @satisfies PPL-SPEC-001055
*/
template <typename T>
struct Distance_Scalar_Type {
  typedef T type;
};

/*!
  \brief Identifies the storage type of a checked distance scalar.

  @satisfies PPL-SPEC-000770
  @satisfies PPL-SPEC-000799
  @satisfies PPL-SPEC-001055
*/
template <typename T, typename Policy>
struct Distance_Scalar_Type<Checked_Number<T, Policy> > {
  typedef T type;
};

/*! \brief Identifies finite component differences needing a downward clamp.

  Recognized sources are supported native integers, supported native floating
  types, GMP integers and rationals, and their Checked_Number wrappers.
  A source and scratch of the same actual type require no conversion, and
  subtraction of ordered finite values preserves nonnegativity under the
  selected arithmetic and range prerequisites.  Merely sharing an underlying
  bounded storage type across different policies does not establish this.

  Conversion to GMP rational scratch is exact for each recognized finite
  source.  Conversion to GMP integer scratch is exact for integral sources.
  Subtraction in either GMP scratch type is unbounded and exact.
  Other combinations, including unrecognized source types, retain the clamp.

  This property concerns component differences only; norm accumulation,
  square root and final result conversion retain their existing arithmetic
  and rounding requirements.

  @satisfies PPL-SPEC-000770
  @satisfies PPL-SPEC-000799
  @satisfies PPL-SPEC-001055
*/
template <typename From, typename Temp>
struct Distance_Difference_Needs_Clamp
  : public std::bool_constant<!(
      Is_Native<typename Distance_Scalar_Type<From>::type>::value &&
      (std::is_same_v<From, Temp> ||
       std::is_same_v<typename Distance_Scalar_Type<Temp>::type, mpq_class> ||
       (std::is_same_v<typename Distance_Scalar_Type<Temp>::type,
                       mpz_class> &&
        (C_Integer<typename Distance_Scalar_Type<From>::type>::value ||
         std::is_same_v<typename Distance_Scalar_Type<From>::type,
                        mpz_class>))))> {};

// A struct to work around the lack of partial specialization
// of function templates in C++.
/*! @satisfies PPL-SPEC-001643 */
template <typename To, typename From>
struct maybe_assign_struct {
  /*! \brief Converts from into tmp and points top at that live temporary.

    top is assigned before conversion; a thrown assignment leaves it pointing
    at tmp with the assignment's permitted destination state.

    @satisfies PPL-SPEC-001643
  */
  static inline Result
  function(const To*& top, To& tmp, const From& from, Rounding_Dir dir) {
    // When `To' and `From' are different types, we make the conversion
    // and use `tmp'.
    top = &tmp;
    return assign_r(tmp, from, dir);
  }
};

/*! @satisfies PPL-SPEC-001643 */
template <typename Type>
struct maybe_assign_struct<Type, Type> {
  /*! \brief Borrows from directly, leaving tmp unchanged and returning V_EQ.

    Equal C++ types need no numerical conversion. The returned pointer does
    not extend the source lifetime or survive invalidation of that source.

    @satisfies PPL-SPEC-001643
  */
  static inline Result
  function(const Type*& top, Type&, const Type& from, Rounding_Dir) {
    // When the types are the same, conversion is unnecessary.
    top = &from;
    return V_EQ;
  }
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Assigns to \p top a pointer to a location that holds the
  conversion, according to \p dir, of \p from to type \p To.  When
  necessary, and only when necessary, the variable \p tmp is used to
  hold the result of conversion.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-001643 */
template <typename To, typename From>
inline Result
maybe_assign(const To*& top, To& tmp, const From& from, Rounding_Dir dir) {
  return maybe_assign_struct<To, From>::function(top, tmp, from, dir);
}

template <typename Temp>
inline void
Rectilinear_Distance_Specialization<Temp>::combine(Temp& running,
                                                   const Temp& current,
                                                   Rounding_Dir dir) {
  add_assign_r(running, running, current, dir);
}

template <typename Temp>
inline void
Rectilinear_Distance_Specialization<Temp>::finalize(Temp&, Rounding_Dir) {
}

template <typename Temp>
inline void
Euclidean_Distance_Specialization<Temp>::combine(Temp& running,
                                                 Temp& current,
                                                 Rounding_Dir dir) {
  mul_assign_r(current, current, current, dir);
  add_assign_r(running, running, current, dir);
}

template <typename Temp>
inline void
Euclidean_Distance_Specialization<Temp>::finalize(Temp& running,
                                                  Rounding_Dir dir) {
  sqrt_assign_r(running, running, dir);
}

template <typename Temp>
inline void
L_Infinity_Distance_Specialization<Temp>::combine(Temp& running,
                                                  const Temp& current,
                                                  Rounding_Dir) {
  if (current > running) {
    running = current;
  }
}

template <typename Temp>
inline void
L_Infinity_Distance_Specialization<Temp>::finalize(Temp&, Rounding_Dir) {
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_DISTANCES_INLINES_HH)

/* Declaration of Rounding_Dir and related functions.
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

#ifndef PPL_ROUNDING_DEFS_HH
#define PPL_ROUNDING_DEFS_HH 1

#include "Result_defs.hh"
#include "fpu_defs.hh"

namespace Parma_Polyhedra_Library {

//! Rounding directions for arithmetic computations.
/*! \ingroup PPL_CXX_interface
    @satisfies PPL-SPEC-000124 Defines numerical rounding requests and relation flags. */
enum Rounding_Dir : int {
  /*! \hideinitializer
    Round toward \f$-\infty\f$.
  */
  ROUND_DOWN = 0U,

  /*! \hideinitializer
    Round toward \f$+\infty\f$.
  */
  ROUND_UP = 1U,

  /*! \hideinitializer
    Rounding is delegated to lower level. Result info is evaluated lazily.
  */
  ROUND_IGNORE = 6U,
  //! Alias for delegating rounding to the lower level.
  ROUND_NATIVE = ROUND_IGNORE,

  /*! \hideinitializer
    Rounding is not needed: client code must ensure that the operation
    result is exact and representable in the destination type.
    Result info is evaluated lazily.
  */
  ROUND_NOT_NEEDED = 7U,

  //! Direct rounding, toward positive infinity.
  ROUND_DIRECT = ROUND_UP,
  //! Inverse rounding, toward negative infinity.
  ROUND_INVERSE = ROUND_DOWN,

  //! Mask selecting the rounding direction without relation flags.
  ROUND_DIR_MASK = 7U,

  /*! \hideinitializer
    The client code is willing to pay an extra price to know the exact
    relation between the exact result and the computed one.
   */
  ROUND_STRICT_RELATION = 8U,

  //! Direct rounding with an exact-to-computed relation check.
  ROUND_CHECK
    = static_cast<unsigned int>(ROUND_DIRECT)
      | static_cast<unsigned int>(ROUND_STRICT_RELATION)
};

//! \name Functions Inspecting and/or Combining Rounding_Dir Values
//@{

/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000124 Composes or inspects a numerical rounding request.
*/
constexpr Rounding_Dir operator&(Rounding_Dir x, Rounding_Dir y);

/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000124 Composes or inspects a numerical rounding request.
*/
constexpr Rounding_Dir operator|(Rounding_Dir x, Rounding_Dir y);

/*! \brief Exchanges upward and downward rounding, retaining the strict flag.

  ROUND_IGNORE is its own inverse, with or without ROUND_STRICT_RELATION.
  ROUND_NOT_NEEDED is not admitted. No hardware direction is read or changed.

  \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000125
*/
constexpr Rounding_Dir inverse(Rounding_Dir dir);

/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000124 Composes or inspects a numerical rounding request.
*/
constexpr Rounding_Dir round_dir(Rounding_Dir dir);

/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000124 Composes or inspects a numerical rounding request.
*/
constexpr bool round_down(Rounding_Dir dir);

/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000124 Composes or inspects a numerical rounding request.
*/
constexpr bool round_up(Rounding_Dir dir);

/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000124 Composes or inspects a numerical rounding request.
*/
constexpr bool round_ignore(Rounding_Dir dir);

/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000124 Composes or inspects a numerical rounding request.
*/
constexpr bool round_not_needed(Rounding_Dir dir);

/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000124 Composes or inspects a numerical rounding request.
*/
constexpr bool round_not_requested(Rounding_Dir dir);

/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000124 Composes or inspects a numerical rounding request.
*/
constexpr bool round_direct(Rounding_Dir dir);

/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000124 Composes or inspects a numerical rounding request.
*/
constexpr bool round_inverse(Rounding_Dir dir);

/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000124 Composes or inspects a numerical rounding request.
*/
constexpr bool round_strict_relation(Rounding_Dir dir);

/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000126 Maps an admitted bound to the configured FPU encoding.
*/
constexpr fpu_rounding_direction_type round_fpu_dir(Rounding_Dir dir);

//@} // Functions Inspecting and/or Combining Rounding_Dir Values

} // namespace Parma_Polyhedra_Library

#include "Rounding_Dir_inlines.hh"

#endif // !defined(PPL_ROUNDING_DEFS_HH)


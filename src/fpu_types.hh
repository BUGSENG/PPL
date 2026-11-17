/* Copyright (C) 2001-2010 Roberto Bagnara
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE. */

#ifndef PPL_FPU_TYPES_HH
#define PPL_FPU_TYPES_HH 1

#ifdef PPL_HAVE_IEEEFP_H
#include <ieeefp.h>
#endif

namespace Parma_Polyhedra_Library {

// These types carry platform-defined values, not a fixed set of enumerators.
// A fixed underlying type makes every hardware rounding encoding representable.
/*! @satisfies PPL-SPEC-000126 */
enum fpu_rounding_direction_type : unsigned int {};
/*! @satisfies PPL-SPEC-001638 */
enum fpu_rounding_control_word_type : unsigned int {};

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_FPU_TYPES_HH)

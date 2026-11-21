/* Copyright (C) 2001-2010 Roberto Bagnara
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE. */

#ifndef PPL_ppl_swiprolog_hh
#define PPL_ppl_swiprolog_hh 1

#include "swi_cfli.hh"

/*! @satisfies PPL-SPEC-001695
    @satisfies PPL-SPEC-001696
    @satisfies PPL-SPEC-001700 */
extern "C" install_t install_libppl_swiprolog();

/*! @satisfies PPL-SPEC-001695
    @satisfies PPL-SPEC-001696
    @satisfies PPL-SPEC-001700 */
extern "C" install_t uninstall_libppl_swiprolog();

#endif // !defined(PPL_ppl_swiprolog_hh)

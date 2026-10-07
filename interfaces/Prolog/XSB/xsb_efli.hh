/* XSB extended foreign language interface: declarations.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#ifndef PPL_xsb_efli_hh
#define PPL_xsb_efli_hh 1

#include "ppl.hh"
#include "xsb_cfli.hh"

namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace Prolog {

namespace XSB {

/*!
  True if and only if the Prolog engine supports unbounded integers.
*/
extern bool Prolog_has_unbounded_integers;

/*!
  If \p Prolog_has_unbounded_integers is false, holds the minimum
  integer value representable by a Prolog integer.
  Holds zero otherwise.
*/
extern long Prolog_min_integer;

/*!
  If \p Prolog_has_unbounded_integers is false, holds the maximum
  integer value representable by a Prolog integer.
  Holds zero otherwise.
*/
extern long Prolog_max_integer;

/*!
  Performs system-dependent initialization.
*/
void
ppl_Prolog_sysdep_init();

/*!
  Perform system-dependent de-itialization.
*/
void
ppl_Prolog_sysdep_deinit();

/*!
  Assigns the integer value referenced by \p t to \p n.
  The term referenced by \p t must be a Prolog integer.
  Returns 1 on completion.
*/
int
Prolog_get_Coefficient(Prolog_term_ref t, Coefficient& n);

/*!
  Unifies the term referenced by \p t with the Prolog integer having
  value \p n. Returns nonzero if the integer can be constructed and unified with
  \p t, and zero otherwise.

  \exception PPL_integer_out_of_range
  Thrown if \p n cannot be represented by a C++ long.
*/
int
Prolog_unify_Coefficient(Prolog_term_ref t, const Coefficient& n);

/*!
  Sets the variable referenced by \p t to the Prolog integer with value
  \p n. The term referenced by \p t must be a variable.
  Returns nonzero on success and zero if the integer cannot be represented
  by XSB.

  \exception PPL_integer_out_of_range
  Thrown if \p n cannot be represented by a C++ long.
*/
int
Prolog_put_Coefficient(Prolog_term_ref& t, const Coefficient& n);

} // namespace XSB

} // namespace Prolog

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_xsb_efli_hh)

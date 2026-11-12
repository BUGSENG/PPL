/* XSB extended foreign language interface: definitions.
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

#include "xsb_efli.hh"
#include "ppl_prolog_common_defs.hh"
#include <stdexcept>

namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace Prolog {

namespace XSB {

bool Prolog_has_unbounded_integers;

long Prolog_min_integer;

long Prolog_max_integer;

/*! @satisfies PPL-SPEC-001700 Keeps cached atom names alive during XSB GC. */
void
ppl_Prolog_sysdep_init() {
  // C++ atom handles are not scanned by XSB's string collector. Interning
  // each fixed name as a functor gives it a symbol-table root in the binding's module.
  // Use the literal names and refresh the handles before publishing aliases.
  char module_name[] = "ppl_xsb";
  for (const auto* atom = prolog_interface_atoms;
       atom->p_atom != nullptr; ++atom) {
    const Prolog_term_ref root = Prolog_new_term_ref();
    c2p_functor_in_mod(module_name, const_cast<char*>(atom->name), 1, root);
    *atom->p_atom = p2c_functor(root);
  }
  Prolog_has_unbounded_integers = false;
  Prolog_min_integer = XSB_min_integer;
  Prolog_max_integer = XSB_max_integer;
}

void
ppl_Prolog_sysdep_deinit() {
}

int
Prolog_get_Coefficient(Prolog_term_ref t, Coefficient& n) {
  long value;
  if (!Prolog_get_long(t, &value))
    throw std::overflow_error("XSB integer does not fit a C++ long");
  n = value;
  return 1;
}

int
Prolog_put_Coefficient(Prolog_term_ref& t, const Coefficient& n) {
  long l = 0;
  Result r = assign_r(l, n, ROUND_IGNORE);
  // XSB can exclude a value that still fits long (notably LONG_MIN in
  // builds with a symmetric integer range). Report every range rejection
  // through the coefficient conversion exception protocol.
  if (result_overflow(r) || l < XSB_min_integer || l > XSB_max_integer)
    throw PPL_integer_out_of_range(n);
  return Prolog_put_long(t, l);
}

int
Prolog_unify_Coefficient(Prolog_term_ref t, const Coefficient& n) {
  Prolog_term_ref u = Prolog_new_term_ref();
  return Prolog_put_Coefficient(u, n) && Prolog_unify(t, u);
}

} // namespace XSB

} // namespace Prolog

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library

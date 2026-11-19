/* Threshold_Watcher and associated classes' implementation
   (non-inline functions).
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

#include "ppl-config.h"
#include "Threshold_Watcher_defs.hh"


namespace Parma_Polyhedra_Library {

/*!
  \brief Defines the process computational-weight state to which threshold
    watchers bind.
  \return Borrowed value or view with the owner lifetime specified by the
    contract.
  @satisfies PPL-SPEC-000863
*/
template <>
Threshold_Watcher<Weightwatch_Traits>::Initialize&
Threshold_Watcher<Weightwatch_Traits>::state() {
#ifdef PPL_THREAD_SAFE
  static thread_local Initialize owner;
#else // !defined(PPL_THREAD_SAFE)
  static Initialize owner;
#endif // !defined(PPL_THREAD_SAFE)
  return owner;
}

} // namespace Parma_Polyhedra_Library

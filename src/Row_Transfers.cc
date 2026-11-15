/* Consuming row insertion implementations.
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

#if !defined(__APPLE__)
#include "ppl-config.h"
#include "Constraint_System_defs.hh"
#include "Constraint_System_inlines.hh"
#include "Congruence_System_defs.hh"
#include "Congruence_System_inlines.hh"
#include "Grid_Generator_System_defs.hh"
#include "Grid_Generator_System_inlines.hh"
#include "Linear_System_inlines.hh"
#include "Linear_System_templates.hh"
#include "Swapping_Vector_inlines.hh"
#include <algorithm>

namespace PPL = Parma_Polyhedra_Library;

/*! Inserts a temporary without copying compatible coefficient storage.
    @satisfies PPL-SPEC-000116 */
void
PPL::Constraint_System::insert(Constraint&& c) {
  if (c.representation() == representation()) {
    // Preserve the established valid donor state for a compatible row.
    insert(c, Recycle_Input());
    return;
  }

  // Conversion needs replacement storage. Construct the aligned value once
  // and transfer that disposable owner directly into the receiving system.
  const dimension_type dimension
    = std::max(space_dimension(), c.space_dimension());
  Constraint copy(c, dimension, representation());
  if (space_dimension() < dimension) {
    set_space_dimension(dimension);
  }
  if (sys.topology() != copy.topology()) {
    if (sys.topology() == NECESSARILY_CLOSED) {
      sys.set_topology(NOT_NECESSARILY_CLOSED);
    }
    else {
      copy.set_topology(NOT_NECESSARILY_CLOSED);
    }
  }
  const bool was_sorted = sys.is_sorted();
  sys.set_sorted(false);
  sys.rows.push_back_consume(copy);
  sys.unset_pending_rows();
  if (was_sorted) {
    const dimension_type count = sys.num_rows();
    sys.set_sorted(count <= 1
                   || compare(sys.rows[count - 2], sys.rows[count - 1]) <= 0);
  }
  PPL_ASSERT(OK());
}

/*! Transfers prepared congruences and restores a normal empty donor.
    @satisfies PPL-SPEC-000158 */
void
PPL::Congruence_System::insert(Congruence_System&& source) {
  PPL_ASSERT(this != &source);
  const dimension_type source_rows = source.rows.size();
  if (space_dimension() < source.space_dimension()) {
    set_space_dimension(source.space_dimension());
  }
  rows.reserve_consume(rows.size() + source_rows);
  for (dimension_type i = 0; i != source_rows; ++i) {
    source.rows[i].set_space_dimension(space_dimension());
    source.rows[i].set_representation(representation());
  }
  // Allocation and conversion precede every destructive transfer.
  for (dimension_type i = 0; i != source_rows; ++i) {
    rows.push_back_consume(source.rows[i]);
  }
  source.clear();
  PPL_ASSERT(OK());
  PPL_ASSERT(source.OK());
}

/*! Transfers prepared generators and restores a normal empty donor.
    @satisfies PPL-SPEC-000237 */
void
PPL::Grid_Generator_System::insert_nonempty(Grid_Generator_System& source) {
  PPL_ASSERT(this != &source);
  const dimension_type source_rows = source.sys.num_rows();
  PPL_ASSERT(source_rows != 0);
  if (space_dimension() < source.space_dimension()) {
    sys.set_space_dimension(source.space_dimension());
  }
  else {
    source.sys.set_space_dimension(space_dimension());
  }
  PPL_ASSERT(!sys.is_sorted());
  sys.rows.reserve_consume(sys.num_rows() + source_rows);
  for (dimension_type i = 0; i != source_rows; ++i) {
    source.sys.rows[i].set_representation(representation());
  }
  for (dimension_type i = 0; i != source_rows; ++i) {
    sys.rows.push_back_consume(source.sys.rows[i]);
  }
  source.clear();
  unset_pending_rows();
  PPL_ASSERT(OK());
  PPL_ASSERT(source.OK());
}

/*! Aligns an empty source and restores its empty donor state.
    @satisfies PPL-SPEC-000237 */
void
PPL::Grid_Generator_System::insert_empty(Grid_Generator_System& source) {
  PPL_ASSERT(this != &source);
  if (space_dimension() < source.space_dimension()) {
    sys.set_space_dimension(source.space_dimension());
  }
  // Public dispatch guarantees this, and resizing a distinct receiver
  // cannot introduce source rows. Keep that fact available during clear().
  if (!source.sys.rows.empty()) {
    PPL_UNREACHABLE;
  }
  source.clear();
  unset_pending_rows();
  PPL_ASSERT(OK());
  PPL_ASSERT(source.OK());
}

#endif

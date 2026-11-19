/* BD_Shape<T>::Status class implementation: data objects.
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
#include "Status_tokens.hh"

namespace Parma_Polyhedra_Library {

namespace Implementation {

namespace BD_Shapes {

// These are the keywords that indicate the individual assertions.
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001615
  @satisfies PPL-SPEC-001616
*/
constexpr const char* zero_dim_univ = "ZE";
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001615
  @satisfies PPL-SPEC-001616
*/
constexpr const char* empty = "EM";
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001615
  @satisfies PPL-SPEC-001616
*/
constexpr const char* sp_closed = "SPC";
/*!
  \brief Defines the exact keyword, sign or separator tokens consumed and
    emitted by the status record protocol.
  @satisfies PPL-SPEC-001615
  @satisfies PPL-SPEC-001616
*/
constexpr const char* sp_reduced = "SPR";

} // namespace BD_Shapes

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

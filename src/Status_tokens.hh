/* Shared declarations for ASCII status keywords.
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

#ifndef PPL_STATUS_TOKENS_HH
#define PPL_STATUS_TOKENS_HH 1

namespace Parma_Polyhedra_Library {
namespace Implementation {

namespace BD_Shapes {
extern const char* const zero_dim_univ;
extern const char* const empty;
extern const char* const sp_closed;
extern const char* const sp_reduced;
} // namespace BD_Shapes

namespace Boxes {
extern const char* const empty_up_to_date;
extern const char* const empty;
extern const char* const universe;
} // namespace Boxes

namespace Octagonal_Shapes {
extern const char* const zero_dim_univ;
extern const char* const empty;
extern const char* const strong_closed;
} // namespace Octagonal_Shapes

} // namespace Implementation
} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_STATUS_TOKENS_HH)

/* Class declarations for several distances.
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

#ifndef PPL_DISTANCES_DEFS_HH
#define PPL_DISTANCES_DEFS_HH 1

#include "distances_types.hh"
#include "Rounding_Dir_defs.hh"

/*! @satisfies PPL-SPEC-000796
    @satisfies PPL-SPEC-000767 Supplies the selected entry-array distance accumulation and finalization. */
template <typename Temp>
struct Parma_Polyhedra_Library::Rectilinear_Distance_Specialization {
  /*! @satisfies PPL-SPEC-000796
    @satisfies PPL-SPEC-000767 Adds the current absolute coordinate difference to the running distance. */
  static void combine(Temp& running, const Temp& current, Rounding_Dir dir);

  /*! @satisfies PPL-SPEC-000796
    @satisfies PPL-SPEC-000767 Retains the completed rectilinear accumulation. */
  static void finalize(Temp&, Rounding_Dir);
};

/*! @satisfies PPL-SPEC-000797
    @satisfies PPL-SPEC-000768 Supplies the selected entry-array distance accumulation and finalization. */
template <typename Temp>
struct Parma_Polyhedra_Library::Euclidean_Distance_Specialization {
  /*! @satisfies PPL-SPEC-000797
    @satisfies PPL-SPEC-000768 Adds the squared current coordinate difference to the running squared distance. */
  static void combine(Temp& running, Temp& current, Rounding_Dir dir);

  /*! @satisfies PPL-SPEC-000797
    @satisfies PPL-SPEC-000768 Applies the requested directed square root to the accumulated squared distance. */
  static void finalize(Temp& running, Rounding_Dir dir);
};


/*! @satisfies PPL-SPEC-000798
    @satisfies PPL-SPEC-000769 Supplies the selected entry-array distance accumulation and finalization. */
template <typename Temp>
struct Parma_Polyhedra_Library::L_Infinity_Distance_Specialization {
  /*! @satisfies PPL-SPEC-000798
    @satisfies PPL-SPEC-000769 Retains the larger running or current coordinate difference. */
  static void combine(Temp& running, const Temp& current, Rounding_Dir);

  /*! @satisfies PPL-SPEC-000798
    @satisfies PPL-SPEC-000769 Retains the completed maximum-coordinate accumulation. */
  static void finalize(Temp&, Rounding_Dir);
};

#include "distances_inlines.hh"

#endif // !defined(PPL_DISTANCES_DEFS_HH)

/* Class declarations for several distances.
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

#ifndef PPL_DISTANCES_DEFS_HH
#define PPL_DISTANCES_DEFS_HH 1

#include "distances_types.hh"
#include "Rounding_Dir_defs.hh"

/*! \if Include_Implementation_Details
  \brief Accumulates nonnegative absolute coordinate differences.

  Start running at zero and supply admitted nonnegative differences. Keep
  the current difference and running accumulator distinct. Conversions,
  arithmetic, ranges and rounding retain their selected scalar prerequisites;
  finalization is performed once after all components have been combined.

  @satisfies PPL-SPEC-000796
  @satisfies PPL-SPEC-000767

  \endif
*/
template <typename Temp>
struct Parma_Polyhedra_Library::Rectilinear_Distance_Specialization {
  /*! \brief
    Adds current to running with the requested directed arithmetic.

    @satisfies PPL-SPEC-000796
    @satisfies PPL-SPEC-000767

    \param running
    The accumulated distance, updated with the current contribution.
    \param current
    The current distance contribution.
    \param dir
    The rounding direction and associated checking flags.
  */
  static void combine(Temp& running, const Temp& current, Rounding_Dir dir);

  /*! \brief
    Leaves the completed sum unchanged.

    @satisfies PPL-SPEC-000796
    @satisfies PPL-SPEC-000767
  */
  static void finalize(Temp&, Rounding_Dir);
};

/*! \if Include_Implementation_Details
  \brief Accumulates squared nonnegative coordinate differences.

  Start running at zero and supply admitted nonnegative differences. Keep
  the current difference and running accumulator distinct. Conversions,
  arithmetic, ranges and rounding retain their selected scalar prerequisites;
  finalization is performed once after all components have been combined.

  @satisfies PPL-SPEC-000797
  @satisfies PPL-SPEC-000768

  \endif
*/
template <typename Temp>
struct Parma_Polyhedra_Library::Euclidean_Distance_Specialization {
  /*! \brief
    Squares current in place and adds it to running with directed arithmetic.

    @satisfies PPL-SPEC-000797
    @satisfies PPL-SPEC-000768

    \param running
    The accumulated distance, updated with the current contribution.
    \param current
    The current distance contribution.
    \param dir
    The rounding direction and associated checking flags.
  */
  static void combine(Temp& running, Temp& current, Rounding_Dir dir);

  /*! \brief
    Replaces the squared sum by its requested directed square root.

    @satisfies PPL-SPEC-000797
    @satisfies PPL-SPEC-000768

    \param running
    The accumulated distance, updated with the current contribution.
    \param dir
    The rounding direction and associated checking flags.
  */
  static void finalize(Temp& running, Rounding_Dir dir);
};


/*! \if Include_Implementation_Details
  \brief Accumulates the largest nonnegative coordinate difference.

  Start running at zero and supply admitted nonnegative differences. Keep
  the current difference and running accumulator distinct. Conversions,
  arithmetic, ranges and rounding retain their selected scalar prerequisites;
  finalization is performed once after all components have been combined.

  @satisfies PPL-SPEC-000798
  @satisfies PPL-SPEC-000769

  \endif
*/
template <typename Temp>
struct Parma_Polyhedra_Library::L_Infinity_Distance_Specialization {
  /*! \brief
    Replaces running by current only when current is larger; ignores dir.

    @satisfies PPL-SPEC-000798
    @satisfies PPL-SPEC-000769

    \param running
    The accumulated distance, updated with the current contribution.
    \param current
    The current distance contribution.
  */
  static void combine(Temp& running, const Temp& current, Rounding_Dir);

  /*! \brief
    Leaves the completed maximum unchanged.

    @satisfies PPL-SPEC-000798
    @satisfies PPL-SPEC-000769
  */
  static void finalize(Temp&, Rounding_Dir);
};

#include "distances_inlines.hh"

#endif // !defined(PPL_DISTANCES_DEFS_HH)

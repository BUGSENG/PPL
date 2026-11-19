/* Partial_Function class declaration.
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

#ifndef PPL_PARTIAL_FUNCTION_DEFS_HH
#define PPL_PARTIAL_FUNCTION_DEFS_HH 1

#include "Partial_Function_types.hh"
#include "globals_defs.hh"
#include <vector>
#ifndef NDEBUG
#include <set>
#endif
#include <iosfwd>

namespace Parma_Polyhedra_Library {

/*! \brief
  An incrementally built injective partial function on dimension indices.

  @satisfies PPL-SPEC-000001 Represents the partial coordinate-map value type.
  @satisfies PPL-SPEC-000007 Releases the map's owned storage on destruction.
*/
class Partial_Function {
public:
  /*! \brief
    Default constructor: builds a function with empty codomain
    (i.e., always undefined).

    @satisfies PPL-SPEC-000002 Establishes the empty initial map.
  */
  Partial_Function();

  /*! \brief
    Builds an independent copy of \p source.

    @satisfies PPL-SPEC-000007 Provides independent copy construction.

    \param source
    The source object to copy or transfer.
  */
  Partial_Function(const Partial_Function& source) = default;

  /*! \brief
    Replaces this map with an independent copy of \p source.

    If copying fails, both maps remain unchanged. Self-assignment
    preserves the map. Returns a reference to \p *this.

    @satisfies PPL-SPEC-000007 Provides strong copy assignment.

    \param source
    The source object to copy or transfer.
    \return
    A reference to \p *this after the update.
  */
  Partial_Function& operator=(const Partial_Function& source) &;

  /*! \brief
    Transfers the map from \p source, leaving \p source empty.

    If construction of the empty representation fails, \p source
    remains unchanged.

    @satisfies PPL-SPEC-000009 Provides move construction and source reuse.

    \param source
    The source object to copy or transfer.
  */
  Partial_Function(Partial_Function&& source)
    noexcept(noexcept(std::vector<dimension_type>())
#ifndef NDEBUG
             && noexcept(std::set<dimension_type>())
#endif
             );

  /*! \brief
    Replaces this map with the map from \p source, leaving \p source empty.

    Self-move-assignment preserves the map. Returns a reference to \p *this.

    @satisfies PPL-SPEC-000010 Provides move assignment and source reuse.

    \param source
    The source object to copy or transfer.
    \return
    A reference to \p *this after the update.
  */
  Partial_Function& operator=(Partial_Function&& source) & noexcept;

  /*! \brief
    Returns \c true if and only if the represented partial function
    has an empty codomain (i.e., it is always undefined).

    @satisfies PPL-SPEC-000005 Provides the exact empty-codomain query.

    \return
    \c true if and only if the represented partial function has an empty
    codomain (i.e., it is always undefined).
  */
  bool has_empty_codomain() const;

  /*! \brief
    If the codomain is \e not empty, returns the maximum value in it.

    \exception std::runtime_error
    Thrown if called when \p *this has an empty codomain.

    @satisfies PPL-SPEC-000006 Provides maximum-image and empty-map outcomes.

    \return
    The greatest value in the nonempty codomain.
  */
  dimension_type max_in_codomain() const;

  /*! \brief
    If \p *this maps \p i to a value \c k, assigns \c k to \p j and
    returns \c true; otherwise, \p j is unchanged and \c false is returned.

    @satisfies PPL-SPEC-000004 Provides lookup with unchanged output on absence.

    \param i
    The index of the selected element or space dimension.
    \param j
    The index of the selected element or space dimension.
    \return
    If \p *this maps \p i to a value \c k, assigns \c k to \p j and returns
    \c true; otherwise, \p j is unchanged and \c false is returned.
  */
  bool maps(dimension_type i, dimension_type& j) const;

  /*! \brief
    Writes a diagnostic representation of the map to \p s.

    @satisfies PPL-SPEC-000008 Provides diagnostic printing.

    \param s
    The stream to which the representation is written.
  */
  void print(std::ostream& s) const;

  /*! \brief
    Modifies \p *this so that \p i is mapped to \p j.

    \pre
    Neither \p i nor \p j equals not_a_dimension(); \p i is not
    already in the domain and \p j is not already in the codomain.

    These preconditions are checked by debug assertions.
    Violating a precondition has undefined behavior.

    Storage-capacity or allocation failure leaves the map unchanged.

    @satisfies PPL-SPEC-000003 Provides injective insertion.

    \param i
    The index of the selected element or space dimension.
    \param j
    The index of the selected element or space dimension.
  */
  void insert(dimension_type i, dimension_type j);

private:
  //! Exchanges the complete map representations without throwing.
  /* @satisfies PPL-SPEC-000007 */
  void m_swap(Partial_Function& y) noexcept;

  std::vector<dimension_type> vec;
  dimension_type max;
#ifndef NDEBUG
  std::set<dimension_type> codomain;
#endif
}; // class Partial_Function

} // namespace Parma_Polyhedra_Library

#include "Partial_Function_inlines.hh"

#endif // !defined(PPL_PARTIAL_FUNCTION_DEFS_HH)

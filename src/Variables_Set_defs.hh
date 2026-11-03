/* Variables_Set class declaration.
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

#ifndef PPL_VARIABLES_SET_DEFS_HH
#define PPL_VARIABLES_SET_DEFS_HH 1

#include "Variables_Set_types.hh"
#include "Variable_defs.hh"
#include "globals_types.hh"
#include <iosfwd>
#include <set>

namespace Parma_Polyhedra_Library {

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Variables_Set
  @satisfies PPL-SPEC-000026
*/
std::ostream&
operator<<(std::ostream& s, const Variables_Set& vs);

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library

/*! \brief
  An std::set of variables' indexes.

  @satisfies PPL-SPEC-000021
  @satisfies PPL-SPEC-000023
  @satisfies PPL-SPEC-000025
*/
class Parma_Polyhedra_Library::Variables_Set
  : public std::set<dimension_type> {
private:
  typedef std::set<dimension_type> Base;

public:
  /*! \brief
    Builds the empty set of variable indexes.

    @satisfies PPL-SPEC-000022
  */
  Variables_Set();

  /*! \brief
    Builds the singleton set of indexes containing <CODE>v.id()</CODE>;

    @satisfies PPL-SPEC-000022
  */
  explicit Variables_Set(const Variable v);

  /*! \brief
    Builds the set of variables's indexes in the range from
    <CODE>v.id()</CODE> to <CODE>w.id()</CODE>.

    If <CODE>v.id() <= w.id()</CODE>, this constructor builds the
    set of variables' indexes
    <CODE>v.id()</CODE>, <CODE>v.id()+1</CODE>, ..., <CODE>w.id()</CODE>.
    The empty set is built otherwise.

    @satisfies PPL-SPEC-000022
  */
  Variables_Set(const Variable v, const Variable w);

  /*! \brief
    Returns the maximum space dimension a Variables_Set can handle.

    @satisfies PPL-SPEC-000024
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns the dimension of the smallest vector space enclosing all
    the variables whose indexes are in the set.

    @satisfies PPL-SPEC-000024
  */
  dimension_type space_dimension() const;

  /*! \brief
    Inserts the index of variable \p v into the set.

    @satisfies PPL-SPEC-000023
  */
  void insert(Variable v);

  // The `insert' method above overloads (instead of hiding) the
  // other `insert' method of std::set.
  using Base::insert;

  /*! \brief
    Replaces the set with raw indices from a framed ASCII record.

    Clear the old set before parsing. A missing header returns false with an
    empty set; a failed payload leaves the successfully inserted prefix.
    Duplicates collapse and order need not be sorted. True certifies
    extraction, not coordinate validity; call OK() before using untrusted
    raw indices as coordinates. Compatible decimal formatting and locale are
    required.

    @satisfies PPL-SPEC-000028
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the estimated total size in bytes of the memory occupied by \p
    *this.

    @satisfies PPL-SPEC-000029
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the estimated size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000029
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Tests whether every stored index is a valid Variable identifier.

    Raw inherited set insertion can store invalid coordinate indices. This
    query checks each against Variable::max_space_dimension(); it is not a
    validator for corrupted std::set storage. The empty set is coordinate-
    valid.

    @satisfies PPL-SPEC-000030
  */
  bool OK() const;

  /*! \fn void ascii_dump(std::ostream& s) const
      \brief Writes a counted sequence of raw indices, without Variable formatting.

      Compatible decimal stream formatting and locale make the record
      reloadable. Raw indices need not be coordinate-valid. Output failure
      follows the stream's state and exception mask.
  */
  PPL_OUTPUT_DECLARATIONS
};

#include "Variables_Set_inlines.hh"

#endif // !defined(PPL_VARIABLES_SET_DEFS_HH)

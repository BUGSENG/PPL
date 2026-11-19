/* Poly_Gen_Relation class declaration.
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

#ifndef PPL_POLY_GEN_RELATION_DEFS_HH
#define PPL_POLY_GEN_RELATION_DEFS_HH 1

#include "Poly_Gen_Relation_types.hh"
#include "globals_defs.hh"
#include <iosfwd>

namespace Parma_Polyhedra_Library {

// Put them in the namespace here to declare them friend later.

/*! \brief
  True if and only if \p x and \p y are logically equivalent.

  \relates Poly_Gen_Relation
  @satisfies PPL-SPEC-000548 Implements the finite assertion-set algebra.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare equal; \c false otherwise.
*/
bool operator==(const Poly_Gen_Relation& x, const Poly_Gen_Relation& y);

/*! \brief
  True if and only if \p x and \p y are not logically equivalent.

  \relates Poly_Gen_Relation
  @satisfies PPL-SPEC-000548 Implements the finite assertion-set algebra.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare unequal; \c false otherwise.
*/
bool operator!=(const Poly_Gen_Relation& x, const Poly_Gen_Relation& y);

/*! \brief
  Yields the logical conjunction of \p x and \p y.

  \relates Poly_Gen_Relation
  @satisfies PPL-SPEC-000548 Implements the finite assertion-set algebra.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The conjunction of the two relations.
*/
Poly_Gen_Relation operator&&(const Poly_Gen_Relation& x,
                             const Poly_Gen_Relation& y);

/*! \brief
  Yields the assertion with all the conjuncts of \p x
  that are not in \p y.

  \relates Poly_Gen_Relation

    @satisfies PPL-SPEC-000548 Implements the finite assertion-set algebra.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The difference.
*/
Poly_Gen_Relation operator-(const Poly_Gen_Relation& x,
                            const Poly_Gen_Relation& y);

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Poly_Gen_Relation

  \param s
  The stream to which the representation is written.
  \param r
  The value receiving the computed result.
  \return
  The output stream, after insertion.
*/
/*!
  @satisfies PPL-SPEC-000550 Emits named assertions through the caller stream. */
std::ostream& operator<<(std::ostream& s, const Poly_Gen_Relation& r);

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library


/*! \brief
  The relation between a polyhedron and a generator

  \ingroup PPL_CXX_interface
  This class implements conjunctions of assertions on the relation
  between a polyhedron and a generator.
  @satisfies PPL-SPEC-000546 Represents finite sets of named relation assertions.
  @satisfies PPL-SPEC-000547 Copies and destroys independent relation values.
*/
class Parma_Polyhedra_Library::Poly_Gen_Relation {
private:
  //! Poly_Gen_Relation is implemented by means of a finite bitset.
  typedef unsigned int flags_t;

  //! \name Bit-masks for the individual assertions
  //@{
  static constexpr flags_t NOTHING  = 0U;
  static constexpr flags_t SUBSUMES = 1U << 0;
  //@} // Bit-masks for the individual assertions

  //! All assertions together.
  static constexpr flags_t EVERYTHING
  = SUBSUMES;

  //! This holds the current bitset.
  flags_t flags;

  /*! \brief
    Tests whether every named assertion in y is explicitly present in x.

    Use bit-set containment only. Do not infer additional geometric facts or
    unstored assertions from an inconsistent combination. An empty requested
    assertion set is always contained.
  @satisfies PPL-SPEC-000548
  */
  static bool implies(flags_t x, flags_t y);

  //! Construct from a bit-mask.
  /* @satisfies PPL-SPEC-000549 */
  Poly_Gen_Relation(flags_t mask);

  friend bool
  operator==(const Poly_Gen_Relation& x, const Poly_Gen_Relation& y);
  friend bool
  operator!=(const Poly_Gen_Relation& x, const Poly_Gen_Relation& y);

  friend Poly_Gen_Relation
  operator&&(const Poly_Gen_Relation& x, const Poly_Gen_Relation& y);

  friend Poly_Gen_Relation
  operator-(const Poly_Gen_Relation& x, const Poly_Gen_Relation& y);

  friend std::ostream&
  Parma_Polyhedra_Library::
  IO_Operators::operator<<(std::ostream& s, const Poly_Gen_Relation& r);

public:
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    Access the internal flags: this is needed for some language
    interfaces.
  */
#endif
/*!
  @satisfies PPL-SPEC-000549 Exposes the stable assertion mask. */
  flags_t get_flags() const;

public:
  //! The assertion that says nothing.
/*!
  @satisfies PPL-SPEC-000546 Constructs its named assertion set.

  \return
  The relation containing no established properties.
*/
  static Poly_Gen_Relation nothing();

  //! Adding the generator would not change the polyhedron.
/*!
  @satisfies PPL-SPEC-000546 Constructs its named assertion set.

  \return
  The relation flag asserting that adding the generator preserves the
  represented set.
*/
  static Poly_Gen_Relation subsumes();

  /*! @fn void ascii_dump(std::ostream& s) const
      @satisfies PPL-SPEC-000550 Emits the relation assertion names.
    \brief Writes the stored named assertions in their fixed presentation order.

      Separate multiple assertions with & and write NOTHING for the empty
      assertion set. Add no newline; stream failure can leave partial output.
    */
  /*! @fn void ascii_dump() const
      @satisfies PPL-SPEC-000550 Emits the relation assertion names.
  */
  /*! @fn void print() const
      @satisfies PPL-SPEC-000550 Emits the relation assertion names.
  */
  PPL_OUTPUT_DECLARATIONS

  //! True if and only if \p *this implies \p y.
/*!
  @satisfies PPL-SPEC-000548 Tests containment of the requested assertions.

  \param y
  The other input value.
  \return
  \c true if this relation implies the supplied relation; \c false
  otherwise.
*/
  bool implies(const Poly_Gen_Relation& y) const;

  //! Checks if all the invariants are satisfied.
/*!
  @satisfies PPL-SPEC-000549 Accepts live assertion-algebra values.

  \return
  \c true if the checked representation invariants hold; \c false otherwise.
*/
  bool OK() const;
};

#include "Poly_Gen_Relation_inlines.hh"

#endif // !defined(PPL_POLY_GEN_RELATION_DEFS_HH)

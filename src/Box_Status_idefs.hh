/* Box<ITV>::Status class declaration.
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

#ifndef PPL_Box_Status_idefs_hh
#define PPL_Box_Status_idefs_hh 1

#if !defined(PPL_IN_Box_CLASS) \
  && !defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
#error "Do not include Box_Status_idefs.hh directly; use Box_defs.hh instead"
#endif

//! A conjunctive assertion about a Box<ITV> object.
/*! \ingroup PPL_CXX_interface
  The assertions supported are:
  - <EM>empty up-to-date</EM>: the empty flag is meaningful;
  - <EM>empty</EM>: the box is the empty set.
  - <EM>universe</EM>: the box is universe \f$n\f$-dimensional vector space
     \f$\Rset^n\f$.

  Not all the conjunctions of these elementary assertions constitute
  a legal Status.  In fact:
  - <EM>empty up-to-date</EM> and <EM>empty</EM> excludes <EM>universe</EM>.
*/
#ifndef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
class Status;
#endif

/*! @satisfies PPL-SPEC-000671 Owns cached claims and preserves them through independent value operations. */
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
template <typename ITV>
class Parma_Polyhedra_Library::Box<ITV>::Status {
#else
class Status {
#endif
  friend struct Box_Status_Test_Access;

public:
  /*! @satisfies PPL-SPEC-000671 Initializes all cached claims to false. */
  //! By default Status is the empty set of assertion.
  Status();

  /*! @satisfies PPL-SPEC-000671 Copies the cached claims into an independent owner. */
  //! Ordinary copy constructor.
  Status(const Status& y);

  /*! @satisfies PPL-SPEC-000671 Replaces claims while admitting self-assignment. */
  //! Assignment operator.
  Status& operator=(const Status& y) = default;

  //! \name Test, remove or add an individual assertion from the conjunction.
  //@{
  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  bool test_empty_up_to_date() const;
  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  void reset_empty_up_to_date();
  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  void set_empty_up_to_date();

  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  bool test_empty() const;
  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  void reset_empty();
  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  void set_empty();

  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  bool test_universe() const;
  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  void reset_universe();
  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  void set_universe();
  //@}

  /*! @satisfies PPL-SPEC-000673 Rejects exactly current emptiness together with universality. */
  //! Checks if all the invariants are satisfied.
  bool OK() const;

  /*! @fn void ascii_dump() const
      @satisfies PPL-SPEC-000674 Writes the ASCII status fields to standard error.
  */
  /*! @fn void ascii_dump(std::ostream& s) const
      @satisfies PPL-SPEC-000674 Writes the cached claims in signed field order.
  */
  /*! @fn void print() const
      @satisfies PPL-SPEC-000674 Reports that no user-level output operator is defined.
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly.
    Returns <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.
  */
  /*! @satisfies PPL-SPEC-000675 Loads signed status fields with the declared prefix failure state. */
  bool ascii_load(std::istream& s);

private:
  //! Status is implemented by means of a finite bitset.
  typedef unsigned int flags_t;

  //! \name Bit-masks for the individual assertions.
  //@{
  static const flags_t NONE             = 0U;
  static const flags_t EMPTY_UP_TO_DATE = 1U << 0;
  static const flags_t EMPTY            = 1U << 1;
  static const flags_t UNIVERSE         = 1U << 2;
  //@}

  //! This holds the current bitset.
  flags_t flags;

  //! Check whether <EM>all</EM> bits in \p mask are set.
  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  bool test_all(flags_t mask) const;

  //! Check whether <EM>at least one</EM> bit in \p mask is set.
  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  bool test_any(flags_t mask) const;

  //! Set the bits in \p mask.
  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  void set(flags_t mask);

  //! Reset the bits in \p mask.
  /*! @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  void reset(flags_t mask);
};

#endif // !defined(PPL_Box_Status_idefs_hh)

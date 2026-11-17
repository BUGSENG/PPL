/* Box<ITV>::Status class declaration.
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

#ifndef PPL_BOX_STATUS_IDEFS_HH
#define PPL_BOX_STATUS_IDEFS_HH 1

#if !defined(PPL_IN_BOX_CLASS) \
  && !defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
#error "Do not include Box_Status_idefs.hh directly; use Box_defs.hh instead"
#endif

#ifndef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
class Status;
#endif

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! A conjunctive assertion about a Box<ITV> object.
/*! \ingroup PPL_CXX_interface
  The assertions supported are:
  - <EM>empty up-to-date</EM>: the empty flag is meaningful;
  - <EM>empty</EM>: the box is the empty set.
  - <EM>universe</EM>: the box is universe \f$n\f$-dimensional vector space
     \f$\Rset^n\f$.

  Individual updates record claims without inspecting the owning object.
  Except for the explicitly documented combined updates, they do not
  reconcile dependent flags. The owner must establish the numerical
  facts and restore a consistent conjunction before using it.

  Not all the conjunctions of these elementary assertions constitute
  a legal Status.  In fact:
  - <EM>empty up-to-date</EM> and <EM>empty</EM> excludes <EM>universe</EM>.

  @satisfies PPL-SPEC-000671
*/
template <typename ITV>
class Parma_Polyhedra_Library::Box<ITV>::Status {
#else
/*! @satisfies PPL-SPEC-000671 */
class Status {
#endif
  friend struct Box_Status_Test_Access;

public:
  /*!
    @satisfies PPL-SPEC-000671 Initializes all cached claims to false. */
  //! By default Status is the empty set of assertion.
  Status();

  /*!
    @satisfies PPL-SPEC-000671 Copies the cached claims into an independent owner. */
  //! Ordinary copy constructor.
  Status(const Status& y);

  /*!
    @satisfies PPL-SPEC-000671 Replaces claims while admitting self-assignment. */
  //! Assignment operator.
  Status& operator=(const Status& y) = default;

  //! \name Test, remove or add an individual assertion from the conjunction.
  //@{
  /*! \brief
    Returns the stored claim for validity of the cached emptiness result.

    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims.
  */
  bool test_empty_up_to_date() const;
  /*! \brief
    Clears only the stored claim for validity of the cached emptiness
    result.

    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims.
  */
  void reset_empty_up_to_date();
  /*! \brief
    Sets only the stored claim for validity of the cached emptiness result.

    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims.
  */
  void set_empty_up_to_date();

  /*! \brief
    Returns the empty bit, meaningful only if emptiness is up-to-date.

    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims.
  */
  bool test_empty() const;
  /*! \brief
    Clears only the stored claim for emptiness.

    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims.
  */
  void reset_empty();
  /*! \brief
    Sets only the stored claim for emptiness.

    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims.
  */
  void set_empty();

  /*! \brief
    Returns the stored claim for universality.

    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims.
  */
  bool test_universe() const;
  /*! \brief
    Clears only the stored claim for universality.

    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims.
  */
  void reset_universe();
  /*! \brief
    Sets only the stored claim for universality.

    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims.
  */
  void set_universe();
  //@}

  /*!
    @satisfies PPL-SPEC-000673 Rejects exactly current emptiness together with universality. */
  //! Checks consistency of the flags, without inspecting the owner.
  bool OK() const;

  /*! @fn void ascii_dump() const
      \brief Writes the stored signed status fields to std::cerr.
      @satisfies PPL-SPEC-000674 Writes the ASCII status fields to standard error.
  */
  /*! @fn void ascii_dump(std::ostream& s) const
      \brief Writes the stored signed status fields to the stream.
      @satisfies PPL-SPEC-000674 Writes the cached claims in signed field order.
  */
  /*! @fn void print() const
      \brief Reports to std::cerr that no user-level output operator exists.
      @satisfies PPL-SPEC-000674 Reports that no user-level output operator is defined.
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads the signed status fields produced by ascii_dump(std::ostream&).

    Returns true only for a complete record with consistent flags.
    Accepted fields update the stored flags immediately. Rejection or a
    stream exception can leave partial or inconsistent flags; there
    is no rollback. Restore consistent status before using it as
    domain state.

    @satisfies PPL-SPEC-000675
  */
  bool ascii_load(std::istream& s);

private:
  //! Status is implemented by means of a finite bitset.
  typedef unsigned int flags_t;

  //! \name Bit-masks for the individual assertions.
  //@{
  static constexpr flags_t NONE             = 0U;
  static constexpr flags_t EMPTY_UP_TO_DATE = 1U << 0;
  static constexpr flags_t EMPTY            = 1U << 1;
  static constexpr flags_t UNIVERSE         = 1U << 2;
  //@}

  //! This holds the current bitset.
  flags_t flags;

  //! Returns true if all bits in \p mask are set, including a zero mask.
  /*!
    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  bool test_all(flags_t mask) const;

  //! Returns true if any bit in \p mask is set; false for a zero mask.
  /*!
    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  bool test_any(flags_t mask) const;

  //! Set the bits in \p mask.
  /*!
    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  void set(flags_t mask);

  //! Reset the bits in \p mask.
  /*!
    @satisfies PPL-SPEC-000672 Queries or changes exactly the selected cached claims. */
  void reset(flags_t mask);
};

#endif // !defined(PPL_BOX_STATUS_IDEFS_HH)

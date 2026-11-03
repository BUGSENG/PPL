/* Octagonal_Shape<T>::Status class declaration.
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

#ifndef PPL_OG_STATUS_IDEFS_HH
#define PPL_OG_STATUS_IDEFS_HH 1

#if !defined(PPL_IN_OCTAGONAL_SHAPE_CLASS) \
  && !defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
#error "Do not include Og_Status_idefs.hh directly; use Octagonal_Shape_defs.hh instead"
#endif

//! A conjunctive assertion about an Octagonal_Shape<T> object.
/*!
  The assertions supported are:
  - <EM>zero-dim universe</EM>: the octagonal shape is the zero-dimensional
    vector space \f$\Rset^0 = \{\cdot\}\f$;
  - <EM>empty</EM>: the octagonal shape is the empty set;
  - <EM>strongly closed</EM>: the owning object certifies its selected
    strong-closure invariant. Rounded or bounded coefficients need not yield
    exactly tight bounds.

  Not all the conjunctions of these elementary assertions constitute
  a legal Status.  In fact:
  - <EM>zero-dim universe</EM> excludes any other assertion;
  - <EM>empty</EM>: excludes any other assertion.

  Individual updates record claims without inspecting the owning object.
  Except for the explicitly documented combined updates, they do not
  reconcile dependent flags. The owner must establish the numerical
  facts and restore a consistent conjunction before using it.

  The zero-word test describes the flag encoding. Status does not store the
  ambient dimension; the owning class supplies that context.

  @satisfies PPL-SPEC-001617
*/
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
template <typename T>
class Parma_Polyhedra_Library::Octagonal_Shape<T>::Status {
#else
class Status {
#endif
  friend struct Octagonal_Shape_Status_Test_Access;

public:
  //! By default Status is the <EM>zero-dim universe</EM> assertion.
  Status();

  //! \name Test, remove or add an individual assertion from the conjunction.
  //@{
  //! Returns true exactly when the stored flag word is zero.
  bool test_zero_dim_univ() const;
  //! Replaces a zero word by empty-only flags; preserves a nonzero word.
  void reset_zero_dim_univ();
  //! Clears all flags, selecting the zero-dimensional-universe encoding.
  void set_zero_dim_univ();

  //! Returns the stored claim for emptiness.
  bool test_empty() const;
  //! Clears only the stored claim for emptiness.
  void reset_empty();
  //! Replaces all flags by the empty-only state.
  void set_empty();

  //! Returns the stored claim for strong closure.
  bool test_strongly_closed() const;
  //! Clears only the stored claim for strong closure.
  void reset_strongly_closed();
  //! Sets only the stored claim for strong closure.
  void set_strongly_closed();
  //@}

  /*! Checks status-condition compatibility.
    @satisfies PPL-SPEC-001229
    @satisfies PPL-SPEC-001619
  */
  bool OK() const;

  /*! \brief
    Writes to \p s an ASCII representation of the internal
    representation of \p *this.
  @satisfies PPL-SPEC-001227
    @satisfies PPL-SPEC-001620
  */
  void ascii_dump(std::ostream& s) const;

  /*! \brief
    Loads the signed status fields produced by ascii_dump(std::ostream&).

    Returns true only for a complete record with consistent flags.
    Accepted fields update the stored flags immediately. Rejection or a
    stream exception can leave partial or inconsistent flags; there
    is no rollback. Restore consistent status before using it as
    domain state.

    @satisfies PPL-SPEC-001228
    @satisfies PPL-SPEC-001621
  */
  bool ascii_load(std::istream& s);

private:
  //! Status is implemented by means of a finite bitset.
  typedef unsigned int flags_t;

  //! \name Bitmasks for the individual assertions.
  //@{
  static const flags_t ZERO_DIM_UNIV   = 0U;
  static const flags_t EMPTY           = 1U << 0;
  static const flags_t STRONGLY_CLOSED = 1U << 1;
  //@}

  //! This holds the current bitset.
  flags_t flags;

  //! Returns true if all bits in \p mask are set, including a zero mask.
  bool test_all(flags_t mask) const;

  //! Returns true if any bit in \p mask is set; false for a zero mask.
  bool test_any(flags_t mask) const;

  //! Set the bits in \p mask.
  void set(flags_t mask);

  //! Reset the bits in \p mask.
  void reset(flags_t mask);

};

#endif // !defined(PPL_OG_STATUS_IDEFS_HH)

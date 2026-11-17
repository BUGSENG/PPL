/* Grid::Status class declaration.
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

#ifndef PPL_GRID_STATUS_IDEFS_HH
#define PPL_GRID_STATUS_IDEFS_HH 1

#if !defined(PPL_IN_GRID_CLASS) \
  && !defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
#error "Do not include Grid_Status_idefs.hh directly; use Grid_defs.hh instead"
#endif

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! A conjunctive assertion about a grid.
/*!
  The assertions supported that are in use are:
  - <EM>zero-dim universe</EM>: the grid is the zero-dimension
    vector space \f$\Rset^0 = \{\cdot\}\f$;
  - <EM>empty</EM>: the grid is the empty set;
  - <EM>congruences up-to-date</EM>: the grid is correctly
    characterized by the attached system of congruences, modulo the
    processing of pending generators;
  - <EM>generators up-to-date</EM>: the grid is correctly
    characterized by the attached system of generators, modulo the
    processing of pending congruences;
  - <EM>congruences minimized</EM>: the non-pending part of the system
    of congruences attached to the grid is in minimal form;
  - <EM>generators minimized</EM>: the non-pending part of the system
    of generators attached to the grid is in minimal form.

  Other supported assertions are:
  - <EM>congruences pending</EM>
  - <EM>generators pending</EM>
  - <EM>congruences' saturation matrix up-to-date</EM>
  - <EM>generators' saturation matrix up-to-date</EM>.

  Not all the conjunctions of these elementary assertions constitute
  a legal Status.  In fact:
  - <EM>zero-dim universe</EM> excludes any other assertion;
  - <EM>empty</EM>: excludes any other assertion;
  - <EM>congruences pending</EM> and <EM>generators pending</EM>
    are mutually exclusive;
  - <EM>congruences pending</EM> implies both <EM>congruences minimized</EM>
    and <EM>generators minimized</EM>;
  - <EM>generators pending</EM> implies both <EM>congruences minimized</EM>
    and <EM>generators minimized</EM>;
  - <EM>congruences pending</EM> or <EM>generators pending</EM>
    implies at least one saturation matrix <EM>up-to-date</EM>;
  - <EM>congruences minimized</EM> implies <EM>congruences up-to-date</EM>;
  - <EM>generators minimized</EM> implies <EM>generators up-to-date</EM>;
  - <EM>congruences' saturation matrix up-to-date</EM> implies both
    <EM>congruences up-to-date</EM> and <EM>generators up-to-date</EM>;
  - <EM>generators' saturation matrix up-to-date</EM> implies both
    <EM>congruences up-to-date</EM> and <EM>generators up-to-date</EM>.

  Individual updates record claims without inspecting the owning object.
  Except for the explicitly documented combined updates, they do not
  reconcile dependent flags. The owner must establish the numerical
  facts and restore a consistent conjunction before using it.

  The zero-word test describes the flag encoding. Status does not store the
  ambient dimension; the owning class supplies that context.

  @satisfies PPL-SPEC-001607
*/
class Parma_Polyhedra_Library::Grid::Status {
#else
/*! @satisfies PPL-SPEC-001607 */
class Status {
#endif
  friend struct Grid_Status_Test_Access;

public:
  //! By default Status is the <EM>zero-dim universe</EM> assertion.
  Status();

  //! \name Test, remove or add an individual assertion from the conjunction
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

  /*! \brief
    Returns the stored claim for currentness of the congruences
    representation.
  */
  bool test_c_up_to_date() const;
  /*! \brief
    Clears only the stored claim for currentness of the congruences
    representation.
  */
  void reset_c_up_to_date();
  /*! \brief
    Sets only the stored claim for currentness of the congruences
    representation.
  */
  void set_c_up_to_date();

  /*! \brief
    Returns the stored claim for currentness of the generator
    representation.
  */
  bool test_g_up_to_date() const;
  /*! \brief
    Clears only the stored claim for currentness of the generator
    representation.
  */
  void reset_g_up_to_date();
  /*! \brief
    Sets only the stored claim for currentness of the generator
    representation.
  */
  void set_g_up_to_date();

  /*! \brief
    Returns the stored claim for minimality of the non-pending congruences.
  */
  bool test_c_minimized() const;
  /*! \brief
    Clears only the stored claim for minimality of the non-pending
    congruences.
  */
  void reset_c_minimized();
  /*! \brief
    Sets only the stored claim for minimality of the non-pending
    congruences.
  */
  void set_c_minimized();

  //! Returns the stored claim for minimality of the non-pending generators.
  bool test_g_minimized() const;
  /*! \brief
    Clears only the stored claim for minimality of the non-pending
    generators.
  */
  void reset_g_minimized();
  /*! \brief
    Sets only the stored claim for minimality of the non-pending generators.
  */
  void set_g_minimized();

  /*! \brief
    Returns the stored claim for currentness of the congruences saturation
    matrix.
  */
  bool test_sat_c_up_to_date() const;
  /*! \brief
    Clears only the stored claim for currentness of the congruences
    saturation matrix.
  */
  void reset_sat_c_up_to_date();
  /*! \brief
    Sets only the stored claim for currentness of the congruences saturation
    matrix.
  */
  void set_sat_c_up_to_date();

  /*! \brief
    Returns the stored claim for currentness of the generator saturation
    matrix.
  */
  bool test_sat_g_up_to_date() const;
  /*! \brief
    Clears only the stored claim for currentness of the generator saturation
    matrix.
  */
  void reset_sat_g_up_to_date();
  /*! \brief
    Sets only the stored claim for currentness of the generator saturation
    matrix.
  */
  void set_sat_g_up_to_date();

  //! Returns the stored claim for the presence of pending congruences.
  bool test_c_pending() const;
  //! Clears only the stored claim for the presence of pending congruences.
  void reset_c_pending();
  //! Sets only the stored claim for the presence of pending congruences.
  void set_c_pending();

  //! Returns the stored claim for the presence of pending generators.
  bool test_g_pending() const;
  //! Clears only the stored claim for the presence of pending generators.
  void reset_g_pending();
  //! Sets only the stored claim for the presence of pending generators.
  void set_g_pending();
  //@} // Test, remove or add an individual assertion from the conjunction

  //! Checks consistency of the flags, without inspecting the owner.
  /*!
    @satisfies PPL-SPEC-001609 */
  bool OK() const;

  /*! @fn void ascii_dump(std::ostream&) const
      \brief Writes the stored signed status fields to the stream.
      @satisfies PPL-SPEC-001610
  */
  /*! @fn void ascii_dump() const
      \brief Writes the stored signed status fields to std::cerr.
      @satisfies PPL-SPEC-001610
  */
  /*! @fn void print() const
      \brief Reports to std::cerr that no user-level output operator exists.
      @satisfies PPL-SPEC-001610
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads the signed status fields produced by ascii_dump(std::ostream&).

    Returns true only for a complete record with consistent flags.
    The word is cleared before the first extraction. Accepted fields
    update it immediately, so rejection or a stream exception can
    leave partial or inconsistent flags. Restore consistent status
    before using it as domain state.

    @satisfies PPL-SPEC-001611
  */
  bool ascii_load(std::istream& s);

private:
  //! Status is implemented by means of a finite bitset.
  typedef unsigned int flags_t;

  //! \name Bitmasks for the individual assertions
  //@{
  // -E> deliberate B.NOMAGICC :GRID_FLAGS Each named mask selects a defined status bit.
  static constexpr flags_t ZERO_DIM_UNIV    = 0U;
  static constexpr flags_t EMPTY            = 1U << 0;
  static constexpr flags_t C_UP_TO_DATE     = 1U << 1;
  static constexpr flags_t G_UP_TO_DATE     = 1U << 2;
  static constexpr flags_t C_MINIMIZED      = 1U << 3;
  static constexpr flags_t G_MINIMIZED      = 1U << 4;
  static constexpr flags_t SAT_C_UP_TO_DATE = 1U << 5;
  static constexpr flags_t SAT_G_UP_TO_DATE = 1U << 6;
  static constexpr flags_t CS_PENDING       = 1U << 7;
  static constexpr flags_t GS_PENDING       = 1U << 8; // -E> L:GRID_FLAGS
  //@} // Bitmasks for the individual assertions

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

#endif // !defined(PPL_GRID_STATUS_IDEFS_HH)

/* Polyhedron::Status class declaration.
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

#ifndef PPL_STATUS_IDEFS_HH
#define PPL_STATUS_IDEFS_HH 1

#if !defined(PPL_IN_POLYHEDRON_CLASS) \
  && !defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
#error "Do not include Ph_Status_idefs.hh directly; use Polyhedron_defs.hh instead"
#endif

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! A conjunctive assertion about a polyhedron.
/*! \ingroup PPL_CXX_interface
  The assertions supported are:
  - <EM>zero-dim universe</EM>: the polyhedron is the zero-dimension
    vector space \f$\Rset^0 = \{\cdot\}\f$;
  - <EM>empty</EM>: the polyhedron is the empty set;
  - <EM>constraints pending</EM>: the polyhedron is correctly
    characterized by the attached system of constraints, which is
    split in two non-empty subsets: the already processed constraints,
    which are in minimal form, and the pending constraints, which
    still have to be processed and may thus be inconsistent or
    contain redundancies;
  - <EM>generators pending</EM>: the polyhedron is correctly
    characterized by the attached system of generators, which is
    split in two non-empty subsets: the already processed generators,
    which are in minimal form, and the pending generators, which still
    have to be processed and may thus contain redundancies;
  - <EM>constraints up-to-date</EM>: the polyhedron is correctly
    characterized by the attached system of constraints, modulo the
    processing of pending generators;
  - <EM>generators up-to-date</EM>: the polyhedron is correctly
    characterized by the attached system of generators, modulo the
    processing of pending constraints;
  - <EM>constraints minimized</EM>: the non-pending part of the system
    of constraints attached to the polyhedron is in minimal form;
  - <EM>generators minimized</EM>: the non-pending part of the system
    of generators attached to the polyhedron is in minimal form;
  - <EM>constraints' saturation matrix up-to-date</EM>: the attached
    saturation matrix having rows indexed by non-pending generators and
    columns indexed by non-pending constraints correctly expresses
    the saturation relation between the attached non-pending constraints
    and generators;
  - <EM>generators' saturation matrix up-to-date</EM>: the attached
    saturation matrix having rows indexed by non-pending constraints and
    columns indexed by non-pending generators correctly expresses
    the saturation relation between the attached non-pending constraints
    and generators;

  Not all the conjunctions of these elementary assertions constitute
  a legal Status.  In fact:
  - <EM>zero-dim universe</EM> excludes any other assertion;
  - <EM>empty</EM>: excludes any other assertion;
  - <EM>constraints pending</EM> and <EM>generators pending</EM>
    are mutually exclusive;
  - <EM>constraints pending</EM> implies both <EM>constraints minimized</EM>
    and <EM>generators minimized</EM>;
  - <EM>generators pending</EM> implies both <EM>constraints minimized</EM>
    and <EM>generators minimized</EM>;
  - <EM>constraints pending</EM> or <EM>generators pending</EM>
    implies at least one saturation matrix <EM>up-to-date</EM>;
  - <EM>constraints minimized</EM> implies <EM>constraints up-to-date</EM>;
  - <EM>generators minimized</EM> implies <EM>generators up-to-date</EM>;
  - <EM>constraints' saturation matrix up-to-date</EM> implies both
    <EM>constraints up-to-date</EM> and <EM>generators up-to-date</EM>;
  - <EM>generators' saturation matrix up-to-date</EM> implies both
    <EM>constraints up-to-date</EM> and <EM>generators up-to-date</EM>.

  Individual updates record claims without inspecting the owning object.
  Except for the explicitly documented combined updates, they do not
  reconcile dependent flags. The owner must establish the numerical
  facts and restore a consistent conjunction before using it.

  The zero-word test describes the flag encoding. Status does not store the
  ambient dimension; the owning class supplies that context.

  @satisfies PPL-SPEC-001602
*/
class Parma_Polyhedra_Library::Polyhedron::Status {
#else
/*! @satisfies PPL-SPEC-001602 */
class Status {
#endif
  friend struct Polyhedron_Status_Test_Access;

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
    Returns the stored claim for currentness of the constraints
    representation.
  */
  bool test_c_up_to_date() const;
  /*! \brief
    Clears only the stored claim for currentness of the constraints
    representation.
  */
  void reset_c_up_to_date();
  /*! \brief
    Sets only the stored claim for currentness of the constraints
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
    Returns the stored claim for minimality of the non-pending constraints.
  */
  bool test_c_minimized() const;
  /*! \brief
    Clears only the stored claim for minimality of the non-pending
    constraints.
  */
  void reset_c_minimized();
  /*! \brief
    Sets only the stored claim for minimality of the non-pending
    constraints.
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
    Returns the stored claim for currentness of the constraints saturation
    matrix.
  */
  bool test_sat_c_up_to_date() const;
  /*! \brief
    Clears only the stored claim for currentness of the constraints
    saturation matrix.
  */
  void reset_sat_c_up_to_date();
  /*! \brief
    Sets only the stored claim for currentness of the constraints saturation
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

  //! Returns the stored claim for the presence of pending constraints.
  bool test_c_pending() const;
  //! Clears only the stored claim for the presence of pending constraints.
  void reset_c_pending();
  //! Sets only the stored claim for the presence of pending constraints.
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
    @satisfies PPL-SPEC-001604 */
  bool OK() const;

  /*! @fn void ascii_dump(std::ostream&) const
      \brief Writes the stored signed status fields to the stream.
      @satisfies PPL-SPEC-001605
  */
  /*! @fn void ascii_dump() const
      \brief Writes the stored signed status fields to std::cerr.
      @satisfies PPL-SPEC-001605
  */
  /*! @fn void print() const
      \brief Reports to std::cerr that no user-level output operator exists.
      @satisfies PPL-SPEC-001605
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads the signed status fields produced by ascii_dump(std::ostream&).

    Returns true only for a complete record with consistent flags.
    The word is cleared before the first extraction. Accepted fields
    update it immediately, so rejection or a stream exception can
    leave partial or inconsistent flags. Restore consistent status
    before using it as domain state.

    @satisfies PPL-SPEC-001606
  */
  bool ascii_load(std::istream& s);

private:
  //! Status is implemented by means of a finite bitset.
  typedef unsigned int flags_t;

  //! \name Bit-masks for the individual assertions
  //@{
  // -E> deliberate B.NOMAGICC :POLYHEDRON_FLAGS Each named mask selects a defined status bit.
  static constexpr flags_t ZERO_DIM_UNIV    = 0U;
  static constexpr flags_t EMPTY            = 1U << 0;
  static constexpr flags_t C_UP_TO_DATE     = 1U << 1;
  static constexpr flags_t G_UP_TO_DATE     = 1U << 2;
  static constexpr flags_t C_MINIMIZED      = 1U << 3;
  static constexpr flags_t G_MINIMIZED      = 1U << 4;
  static constexpr flags_t SAT_C_UP_TO_DATE = 1U << 5;
  static constexpr flags_t SAT_G_UP_TO_DATE = 1U << 6;
  static constexpr flags_t CS_PENDING       = 1U << 7;
  static constexpr flags_t GS_PENDING       = 1U << 8; // -E> L:POLYHEDRON_FLAGS
  //@} // Bit-masks for the individual assertions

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

#endif // !defined(PPL_STATUS_IDEFS_HH)

/* BD_Shape<T>::Status class declaration.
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

#ifndef PPL_BDS_STATUS_IDEFS_HH
#define PPL_BDS_STATUS_IDEFS_HH 1

#if !defined(PPL_IN_BD_SHAPE_CLASS) \
  && !defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
#error "Do not include BDS_Status_idefs.hh directly; use BD_Shape_defs.hh instead"
#endif

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! A conjunctive assertion about a BD_Shape<T> object.
/*! \ingroup PPL_CXX_interface
  The assertions supported are:
  - <EM>zero-dim universe</EM>: the BDS is the zero-dimensional
    vector space \f$\Rset^0 = \{\cdot\}\f$;
  - <EM>empty</EM>: the BDS is the empty set;
  - <EM>shortest-path closed</EM>: the BDS is represented by a shortest-path
    closed, feasible system of bounded differences. With rounded or bounded
    coefficients the computed bounds need not be exactly tight;
  - <EM>shortest-path reduced</EM>: the BDS is represented by a shortest-path
    closed system of bounded differences and each constraint in such a system
    is marked as being either redundant or non-redundant.

  Not all the conjunctions of these elementary assertions constitute
  a legal Status.  In fact:
  - <EM>zero-dim universe</EM> excludes any other assertion;
  - <EM>empty</EM>: excludes any other assertion;
  - <EM>shortest-path reduced</EM> implies <EM>shortest-path closed</EM>.

  Individual updates record claims without inspecting the owning object.
  Except for the explicitly documented combined updates, they do not
  reconcile dependent flags. The owner must establish the numerical
  facts and restore a consistent conjunction before using it.

  The zero-word test describes the flag encoding. Status does not store the
  ambient dimension; the owning class supplies that context.

  @satisfies PPL-SPEC-001612
*/
template <typename T>
class Parma_Polyhedra_Library::BD_Shape<T>::Status {
#else
/*! @satisfies PPL-SPEC-001612 */
class Status {
#endif
  friend struct BD_Shape_Status_Test_Access;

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

  //! Returns the stored claim for shortest-path closure.
  bool test_shortest_path_closed() const;
  //! Clears both the shortest-path closure and reduction claims.
  void reset_shortest_path_closed();
  //! Sets only the stored claim for shortest-path closure.
  void set_shortest_path_closed();

  //! Returns the stored claim for shortest-path reduction.
  bool test_shortest_path_reduced() const;
  //! Clears only the stored claim for shortest-path reduction.
  void reset_shortest_path_reduced();
  //! Asserts reduction; requires shortest-path closure already asserted.
  void set_shortest_path_reduced();
  //@}

  //! Checks consistency of the flags, without inspecting the owner.
  /*!
    @satisfies PPL-SPEC-001614 */
  bool OK() const;

  /*! @fn void ascii_dump(std::ostream& s) const
      \brief Writes the stored signed status fields to the stream.
      @satisfies PPL-SPEC-001138
      @satisfies PPL-SPEC-001615
  */
  /*! @fn void ascii_dump() const
      \brief Writes the stored signed status fields to std::cerr.
      @satisfies PPL-SPEC-001615
  */
  /*! @fn void print() const
      \brief Reports to std::cerr that no user-level output operator exists.
      @satisfies PPL-SPEC-001615
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads the signed status fields produced by ascii_dump(std::ostream&).

    Returns true only for a complete record with consistent flags.
    Lexical rejection, stream exceptions and a contradictory zero marker
    preserve the preceding word. A complete word is installed before
    its consistency is checked, so rejection need not preserve valid
    flags. Restore consistent status before using it as domain state.

    @satisfies PPL-SPEC-001139
    @satisfies PPL-SPEC-001616
  */
  bool ascii_load(std::istream& s);

private:
  //! Status is implemented by means of a finite bitset.
  typedef unsigned int flags_t;

  //! \name Bit-masks for the individual assertions.
  //@{
  static constexpr flags_t ZERO_DIM_UNIV         = 0U;
  static constexpr flags_t EMPTY                 = 1U << 0;
  static constexpr flags_t SHORTEST_PATH_CLOSED  = 1U << 1;
  static constexpr flags_t SHORTEST_PATH_REDUCED = 1U << 2;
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

#endif // !defined(PPL_BDS_STATUS_IDEFS_HH)

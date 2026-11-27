/* Determinate class declaration.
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

#ifndef PPL_DETERMINATE_DEFS_HH
#define PPL_DETERMINATE_DEFS_HH

#include "Determinate_types.hh"
#include "Constraint_System_types.hh"
#include "Congruence_System_types.hh"
#include "Variable_defs.hh"
#include "globals_types.hh"
#include <atomic>
#include <iosfwd>

namespace Parma_Polyhedra_Library {

/*! \brief
  Swaps \p x with \p y.

  \relates Determinate
  @satisfies PPL-SPEC-001388

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
template <typename PSET>

void swap(Determinate<PSET>& x, Determinate<PSET>& y);

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are the same
  COW-wrapped pointset.

  \relates Determinate

  @satisfies PPL-SPEC-001389

  \param x
  The disjunct operand.
  \param y
  The disjunct operand.
  \return
  <CODE>true</CODE> if and only if \p x and \p y are the same COW-wrapped
  pointset.
*/
template <typename PSET>

bool operator==(const Determinate<PSET>& x, const Determinate<PSET>& y);

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are different
  COW-wrapped pointsets.

  \relates Determinate

  @satisfies PPL-SPEC-001389

  \param x
  The disjunct operand.
  \param y
  The disjunct operand.
  \return
  <CODE>true</CODE> if and only if \p x and \p y are different COW-wrapped
  pointsets.
*/
template <typename PSET>

bool operator!=(const Determinate<PSET>& x, const Determinate<PSET>& y);

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Determinate

  @satisfies PPL-SPEC-001391

  \return
  The output stream, after insertion.
*/
template <typename PSET>
std::ostream&
operator<<(std::ostream&, const Determinate<PSET>&);

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library

/*! \brief
  A wrapper for PPL pointsets, providing them with a
  <EM>determinate constraint system</EM> interface, as defined
  in \ref Bag98 "[Bag98]".

  The implementation uses a copy-on-write optimization, making the
  class suitable for constructions, like the <EM>finite powerset</EM>
  of \ref Bag98 "[Bag98]", that are likely to perform many copies.

  \ingroup PPL_CXX_interface

  @satisfies PPL-SPEC-001379
  */
template <typename PSET>

class Parma_Polyhedra_Library::Determinate {
public:
  //! \name Constructors and Destructor
  //@{

  /*! \brief
    Constructs a COW-wrapped object corresponding to the pointset \p pset.

  @satisfies PPL-SPEC-001388

    \param pset
    The source pointset used to construct the object.
  */
  Determinate(const PSET& pset);

  /*! \brief
    Constructs a COW-wrapped object corresponding to the pointset
    defined by \p cs.

  @satisfies PPL-SPEC-001388

    \param cs
    The source constraint system used to construct the object.
  */
  Determinate(const Constraint_System& cs);

  /*! \brief
    Constructs a COW-wrapped object corresponding to the pointset
    defined by \p cgs.

  @satisfies PPL-SPEC-001388

    \param cgs
    The source congruence system used to construct the object.
  */
  Determinate(const Congruence_System& cgs);

  /*! \brief
    Copy constructor.

    In a thread-safe build the copy owns a separate copy of the embedded
    value, so that copies used by different threads stay independent even
    when const queries update the internal caches of that value.

    @satisfies PPL-SPEC-001388

    \param y
    The source value used to initialize this object.
  */
  Determinate(const Determinate& y);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-001388
  */
  ~Determinate();

  //@} // Constructors and Destructor

  //! \name Member Functions that Do Not Modify the Domain Element
  //@{

  /*! \brief
    Borrows the embedded pointset without detaching its representation.

    The view does not extend the representation lifetime. Reacquire it after
    replacement or sharing/detachment operations that may invalidate the
    association with this owner.

    @satisfies PPL-SPEC-001388

    \return
    A borrowed reference to the pointset represented by this disjunct.
  */
  const PSET& pointset() const &;

  //! Pointset borrows require a live lvalue wrapper.
  /* @satisfies PPL-SPEC-001388 */
  const PSET& pointset() const && = delete;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this embeds the universe
    element \p PSET.

  @satisfies PPL-SPEC-001389

    \return
    <CODE>true</CODE> if and only if \p *this embeds the universe element \p
    PSET.
  */
  bool is_top() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this embeds the empty
    element of \p PSET.

  @satisfies PPL-SPEC-001389

    \return
    <CODE>true</CODE> if and only if \p *this embeds the empty element of \p
    PSET.
  */
  bool is_bottom() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this entails \p y.

    @satisfies PPL-SPEC-001389

    \param y
    The disjunct operand.
    \return
    <CODE>true</CODE> if and only if \p *this entails \p y.
  */
  bool definitely_entails(const Determinate& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this and \p y
    are definitely equivalent.

  @satisfies PPL-SPEC-001389

    \param y
    The disjunct operand.
    \return
    <CODE>true</CODE> if and only if \p *this and \p y are definitely
    equivalent.
  */
  bool is_definitely_equivalent_to(const Determinate& y) const;

  /*! \brief
    Returns a lower bound to the total size in bytes of the memory
    occupied by \p *this.

  @satisfies PPL-SPEC-001391

    \return
    A lower bound to the total size in bytes of the memory occupied by \p
    *this.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns a lower bound to the size in bytes of the memory
    managed by \p *this.

  @satisfies PPL-SPEC-001391

    \return
    A lower bound to the size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Returns the embedded pointset's invariant-query result.

    This does not validate reference counts or establish unique ownership.

    @satisfies PPL-SPEC-001391

    \return
    The embedded pointset's invariant-query result.
  */
  bool OK() const;

  //@} // Member Functions that Do Not Modify the Domain Element


  //! \name Member Functions that May Modify the Domain Element
  //@{

  /*! \brief
    Assigns to \p *this the upper bound of \p *this and \p y.

    @satisfies PPL-SPEC-001390

    \param y
    The disjunct operand.
  */
  void upper_bound_assign(const Determinate& y);

  /*! \brief
    Assigns to \p *this the meet of \p *this and \p y.

    @satisfies PPL-SPEC-001390

    \param y
    The disjunct operand.
  */
  void meet_assign(const Determinate& y);

  /*! \brief
    Assigns to \p *this the \ref Concatenating_Polyhedra "concatenation"
    of \p *this and \p y, taken in this order.

  @satisfies PPL-SPEC-001390

    \param y
    The disjunct operand.
  */
  void concatenate_assign(const Determinate& y);

  /*! \brief
    Detaches shared storage and borrows the writable embedded pointset.

    Do not retain a mutable borrow across subsequent copying or other
    operations that can share or replace the representation. Mutation
    through such an escaped reference would bypass copy-on-write protection.

    @satisfies PPL-SPEC-001388

    \return
    A borrowed reference to the pointset represented by this disjunct.
  */
  PSET& pointset() &;

  //! Pointset borrows require a live lvalue wrapper.
  /* @satisfies PPL-SPEC-001388 */
  PSET& pointset() && = delete;

/*! \if Include_Implementation_Details
  \brief Gives this adapter a representation unshared with other owners.

    Leave an already exclusive representation in place. Otherwise copy the
    base pointset before releasing this owner's old reference, preserving
    the original binding if preparation throws. No pointset value is changed.

    @satisfies PPL-SPEC-001388


  \endif
*/
  void mutate();

  /*! \brief
    Shares y's embedded value and returns this adapter.

    Register the new reference before releasing the old one, admitting self-
    assignment. Later mutation through either adapter detaches as needed;
    destruction releases a representation only after its last owner is
    removed. In a thread-safe build the value is copied instead of shared
    (see the copy constructor).

    @satisfies PPL-SPEC-001388

    \param y
    The disjunct operand.
    \return
    A reference to \p *this after the update.
  */
  Determinate& operator=(const Determinate& y);

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-001388

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Determinate& y);

  //@} // Member Functions that May Modify the Domain Element

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    A function adapter for the Determinate class.

    \ingroup PPL_CXX_interface
    It lifts a Binary_Operator_Assign function object, taking arguments
    of type PSET, producing the corresponding function object taking
    arguments of type Determinate<PSET>.

    The template parameter Binary_Operator_Assign is supposed to
    implement an <EM>apply and assign</EM> function, i.e., a function
    having signature <CODE>void foo(PSET& x, const PSET& y)</CODE> that
    applies an operator to \c x and \c y and assigns the result to \c x.
    For instance, such a function object is obtained by
    <CODE>std::mem_fn(&C_Polyhedron::intersection_assign)</CODE>.
  */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  /*! @satisfies PPL-SPEC-001390 */
  template <typename Binary_Operator_Assign>
  class Binary_Operator_Assign_Lifter {
  public:
    /*! \brief
      Explicit unary constructor.

      @satisfies PPL-SPEC-001390
    */
    explicit
    Binary_Operator_Assign_Lifter(Binary_Operator_Assign op_assign);

    /*! \brief
      Calls the saved operation on detached writable x and read-only y.

      @satisfies PPL-SPEC-001390
    */
    void operator()(Determinate& x, const Determinate& y) const;

  private:
    //! The function object to be lifted.
    Binary_Operator_Assign op_assign_;
  };

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    Helper function returning a Binary_Operator_Assign_Lifter object,
    also allowing for the deduction of template arguments.
  */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  /*!
    @satisfies PPL-SPEC-001390
  */
  template <typename Binary_Operator_Assign>
  static Binary_Operator_Assign_Lifter<Binary_Operator_Assign>
  lift_op_assign(Binary_Operator_Assign op_assign);

private:
  /*! \brief
    The possibly shared representation of a Determinate object.

    \ingroup PPL_CXX_interface
    By adopting the <EM>copy-on-write</EM> technique, a single
    representation of the base-level object may be shared by more than
    one object of the class Determinate. Thread-safe builds do not share
    representations between copies, because const queries of the
    base-level object may update its caches.
    @satisfies PPL-SPEC-001388
  */
  class Rep {
  private:
    /*! \brief
      Count the number of references:
      -   0: leaked, \p pset is non-const;
      -   1: one reference, \p pset is non-const;
      - > 1: more than one reference, \p pset is const.
    */
    mutable std::atomic<unsigned long> references;

    /*! \brief
      Assignment is not allowed.

      @satisfies PPL-SPEC-001388
    */
    Rep& operator=(const Rep& y) = delete;

    //! Copies are not allowed.
    /* @satisfies PPL-SPEC-001388 */
    Rep(const Rep& y) = delete;

    //! Default construction is not allowed.
    /* @satisfies PPL-SPEC-001388 */
    Rep() = delete;

  public:
    //! The possibly shared, embedded pointset.
    PSET pset;

    //! Builds a new representation by copying the pointset \p p.
    Rep(const PSET& p);

    //! Builds a new representation by copying the constraints in \p cs.
    Rep(const Constraint_System& cs);

    //! Builds a new representation by copying the constraints in \p cgs.
    Rep(const Congruence_System& cgs);

    //! Destructor.
    ~Rep();

    //! Registers a new reference.
    void new_reference() const;

    /*! \brief
      Unregisters one reference; returns <CODE>true</CODE> if and only if
      the representation has become unreferenced.
    */
    bool del_reference() const;

    //! True if and only if this representation is currently shared.
    bool is_shared() const;

    /*! \brief
      Returns a lower bound to the total size in bytes of the memory
      occupied by \p *this.

  @satisfies PPL-SPEC-001391
  */
    memory_size_type total_memory_in_bytes() const;

    /*! \brief
      Returns a lower bound to the size in bytes of the memory
      managed by \p *this.

  @satisfies PPL-SPEC-001391
  */
    memory_size_type external_memory_in_bytes() const;
  };

  /*! \brief
    A pointer to the possibly shared representation of
    the base-level domain element.
  */
  Rep* prep;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Compares determinate values through the underlying semantic
      entailment/equality protocol.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return True exactly when the indicated comparison holds.
    @satisfies PPL-SPEC-001389
  */
  #endif
  /* @satisfies PPL-SPEC-001389 */
  friend bool
  operator==<PSET>(const Determinate<PSET>& x, const Determinate<PSET>& y);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Compares determinate values through the underlying semantic
      entailment/equality protocol.
    \param x Left operand of the comparison or arithmetic operation.
    \param y Right operand of the comparison or arithmetic operation.
    \return True exactly when the indicated comparison holds.
    @satisfies PPL-SPEC-001389
  */
  #endif
  /* @satisfies PPL-SPEC-001389 */
  friend bool
  operator!=<PSET>(const Determinate<PSET>& x, const Determinate<PSET>& y);
};

#include "Determinate_inlines.hh"

#endif // !defined(PPL_DETERMINATE_DEFS_HH)

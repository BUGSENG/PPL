/* Powerset class declaration.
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

#ifndef PPL_POWERSET_DEFS_HH
#define PPL_POWERSET_DEFS_HH

#include "Powerset_types.hh"
#include "globals_types.hh"
#include "iterator_to_const_defs.hh"
#include <iosfwd>
#include <iterator>
#include <list>

namespace Parma_Polyhedra_Library {

/*! \brief
  Swaps \p x with \p y.

  \relates Powerset
  @satisfies PPL-SPEC-001380

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
template <typename D>

void swap(Powerset<D>& x, Powerset<D>& y);

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are equivalent.

  \relates Powerset
  @satisfies PPL-SPEC-001381

  Inequality expressions negate this comparison through C++20 rewriting.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  <CODE>true</CODE> if and only if \p x and \p y are equivalent.
*/
template <typename D>
bool
operator==(const Powerset<D>& x, const Powerset<D>& y);

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Powerset
  @satisfies PPL-SPEC-001387

  \param s
  The stream to which the representation is written.
  \param x
  The first input value.
  \return
  The output stream, after insertion.
*/
template <typename D>
std::ostream&
operator<<(std::ostream& s, const Powerset<D>& x);

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library


/*! \brief
  The powerset construction on a base-level domain.

  \ingroup PPL_CXX_interface
    This class offers a generic implementation of a
    <EM>powerset</EM> domain as defined in Section \ref powerset.

    Besides invoking the available methods on the disjuncts of a Powerset,
    this class also provides bidirectional iterators that allow for a
    direct inspection of these disjuncts. For a consistent handling of
    Omega-reduction, all the iterators are <EM>read-only</EM>, meaning
    that the disjuncts cannot be overwritten. Rather, by using the class
    <CODE>iterator</CODE>, it is possible to drop one or more disjuncts
    (possibly so as to later add back modified versions).  As an example
    of iterator usage, the following template function drops from
    powerset \p ps all the disjuncts that would have become redundant by
    the addition of an external element \p d. Continue after erasure using
    the iterator returned by <CODE>drop_disjunct()</CODE>.

    \code
  template <typename D>
  void
  drop_subsumed(Powerset<D>& ps, const D& d) {
    for (auto i = ps.begin(), ps_end = ps.end(); i != ps_end; ) {
      if (i->definitely_entails(d)) {
        i = ps.drop_disjunct(i);
      }
      else {
        ++i;
      }
    }
  }
    \endcode

    The template class D must provide the following methods.
    \code
      memory_size_type total_memory_in_bytes() const
    \endcode
    Returns a lower bound on the total size in bytes of the memory
    occupied by the instance of D.
    \code
      bool is_top() const
    \endcode
    Returns <CODE>true</CODE> if and only if the instance of D is the top
    element of the domain.
    \code
      bool is_bottom() const
    \endcode
    Returns <CODE>true</CODE> if and only if the instance of D is the
    bottom element of the domain.
    \code
      bool definitely_entails(const D& y) const
    \endcode
    Returns <CODE>true</CODE> if the instance of D definitely entails
    <CODE>y</CODE>.  Returns <CODE>false</CODE> if the instance may not
    entail <CODE>y</CODE> (i.e., if the instance does not entail
    <CODE>y</CODE> or if entailment could not be decided).
    \code
      void upper_bound_assign(const D& y)
    \endcode
    Assigns to the instance of D an upper bound of the instance and
    <CODE>y</CODE>.
    \code
      void meet_assign(const D& y)
    \endcode
    Assigns to the instance of D the meet of the instance and
    <CODE>y</CODE>.
    \code
      bool OK() const
    \endcode
    Returns <CODE>true</CODE> if the instance of D is in a consistent
    state, else returns <CODE>false</CODE>.

    The following operators on the template class D must be defined.
    \code
      operator<<(std::ostream& s, const D& x)
    \endcode
    Writes a textual representation of the instance of D on
    <CODE>s</CODE>.
    \code
      operator==(const D& x, const D& y)
    \endcode
    Returns <CODE>true</CODE> if and only if <CODE>x</CODE> and
    <CODE>y</CODE> are equivalent D's.
    \code
      operator!=(const D& x, const D& y)
    \endcode
    Returns <CODE>true</CODE> if and only if <CODE>x</CODE> and
    <CODE>y</CODE> are different D's.

    @satisfies PPL-SPEC-001379
*/
template <typename D>

class Parma_Polyhedra_Library::Powerset {
public:
  //! \name Constructors and Destructor
  //@{

  /*! \brief
    Default constructor: builds the bottom of the powerset constraint
    system (i.e., the empty powerset).

  @satisfies PPL-SPEC-001380
  */

  Powerset();

  /*! \brief
    Copy constructor.

    @satisfies PPL-SPEC-001380

    \param y
    The source value used to initialize this object.
  */
  Powerset(const Powerset& y);

  /*! \brief
    If \p d is not bottom, builds a powerset containing only \p d.
    Builds the empty powerset otherwise.

  @satisfies PPL-SPEC-001380

    \param d
    The index of the selected element or space dimension.
  */

  explicit Powerset(const D& d);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-001380
  */
  ~Powerset();

  //@} // Constructors and Destructor

  //! \name Member Functions that Do Not Modify the Powerset Object
  //@{

  /*! \brief
    Returns <CODE>true</CODE> if \p *this definitely entails \p y.
    Returns <CODE>false</CODE> if \p *this may not entail \p y
    (i.e., if \p *this does not entail \p y or if entailment could
    not be decided).

  @satisfies PPL-SPEC-001381

    \param y
    The other input value.
    \return
    <CODE>true</CODE> if \p *this definitely entails \p y. Returns
    <CODE>false</CODE> if \p *this may not entail \p y (i.e., if \p *this
    does not entail \p y or if entailment could not be decided).
  */

  bool definitely_entails(const Powerset& y) const;

  /*! \brief
    Tests for a singleton base top after removing entailment redundancies.

    This is the top test of the powerset domain. It does not prove that a
    geometric union of several proper disjuncts fails to cover an entire
    space.

    @satisfies PPL-SPEC-001381

    \return
    \c true if the object is top; \c false otherwise.
  */

  bool is_top() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is the bottom
    element of the powerset constraint system (i.e., it represents
    the empty set).

  @satisfies PPL-SPEC-001381

    \return
    <CODE>true</CODE> if and only if \p *this is the bottom element of the
    powerset constraint system (i.e., it represents the empty set).
  */

  bool is_bottom() const;

  /*! \brief
    Returns a lower bound to the total size in bytes of the memory
    occupied by \p *this.

  @satisfies PPL-SPEC-001387

    \return
    A lower bound to the total size in bytes of the memory occupied by \p
    *this.
  */

  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns a lower bound to the size in bytes of the memory
    managed by \p *this.

  @satisfies PPL-SPEC-001387

    \return
    A lower bound to the size in bytes of the memory managed by \p *this.
  */

  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Checks if all the invariants are satisfied.

    Checks each disjunct's invariants and verifies omega-reduction when
      \p *this claims to be omega-reduced.

      \param disallow_bottom
      If <CODE>true</CODE>, also requires that no disjunct is a bottom element.
      The default, <CODE>false</CODE>, allows bottom disjuncts in a powerset
      that does not claim to be omega-reduced.  An empty powerset is valid
      with either value of this parameter.

    @satisfies PPL-SPEC-001387

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */

  bool OK(bool disallow_bottom = false) const;

  //@} // Member Functions that Do Not Modify the Powerset Object

protected:
  /*! \brief
    A powerset is implemented as a sequence of elements.

    The particular sequence employed must support efficient deletion
    in any position and efficient back insertion.
  */
  typedef std::list<D> Sequence;

  //! Alias for the low-level iterator on the disjuncts.
  typedef typename Sequence::iterator Sequence_iterator;

  //! Alias for the low-level %const_iterator on the disjuncts.
  typedef typename Sequence::const_iterator Sequence_const_iterator;

  //! The sequence container holding powerset's elements.
  Sequence sequence;

  //! If <CODE>true</CODE>, \p *this is Omega-reduced.
  mutable bool reduced;

public:
  // Sequence manipulation types, accessors and modifiers
  typedef typename Sequence::size_type size_type;
  typedef typename Sequence::value_type value_type;

  /*! \brief
    Alias for a <EM>read-only</EM> bidirectional %iterator on the
    disjuncts of a Powerset element.

    By using this iterator type, the disjuncts cannot be overwritten,
    but they can be removed using methods
    <CODE>drop_disjunct(iterator position)</CODE> and
    <CODE>drop_disjuncts(iterator first, iterator last)</CODE>,
    while still ensuring a correct handling of Omega-reduction.
  */
  typedef iterator_to_const<Sequence> iterator;

  //! A bidirectional %const_iterator on the disjuncts of a Powerset element.
  typedef const_iterator_to_const<Sequence> const_iterator;

  //! The reverse iterator type built from Powerset::iterator.
  typedef std::reverse_iterator<iterator> reverse_iterator;

  //! The reverse iterator type built from Powerset::const_iterator.
  typedef std::reverse_iterator<const_iterator> const_reverse_iterator;

  //! \name Member Functions for the Direct Manipulation of Disjuncts
  //@{

  /*! \brief
    Drops from the sequence of disjuncts in \p *this all the
    non-maximal elements so that \p *this is non-redundant.

    This method is declared <CODE>const</CODE> because, even though
    Omega-reduction may change the syntactic representation of \p *this,
    its semantics will be unchanged.

  @satisfies PPL-SPEC-001383
  */

  void omega_reduce() const;

  /*! \brief
    Returns the number of disjuncts.

    @satisfies PPL-SPEC-001382

    \return
    The number of disjuncts.
  */
  size_type size() const;

  /*! \brief
    Tests whether the stored collection has no disjuncts.

    This does not reduce stored bottom elements. Use is_bottom() for the
    semantic bottom test; size() likewise reports raw stored cardinality.

  @satisfies PPL-SPEC-001382

    \return
    \c true if the represented sequence or set is empty; \c false otherwise.
  */

  bool empty() const;

  /*! \brief
    Returns an iterator pointing to the first disjunct, if \p *this
    is not empty; otherwise, returns the past-the-end iterator.

  @satisfies PPL-SPEC-001382

    \return
    An iterator pointing to the first disjunct, if \p *this is not empty;
    otherwise, returns the past-the-end iterator.
  */

  iterator begin();

  /*! \brief
    Returns the past-the-end iterator.

    @satisfies PPL-SPEC-001382

    \return
    The past-the-end iterator.
  */
  iterator end();

  /*! \brief
    Returns a const_iterator pointing to the first disjunct, if \p *this
    is not empty; otherwise, returns the past-the-end const_iterator.

  @satisfies PPL-SPEC-001382

    \return
    A const_iterator pointing to the first disjunct, if \p *this is not
    empty; otherwise, returns the past-the-end const_iterator.
  */

  const_iterator begin() const;

  /*! \brief
    Returns the past-the-end const_iterator.

    @satisfies PPL-SPEC-001382

    \return
    The past-the-end const_iterator.
  */
  const_iterator end() const;

  /*! \brief
    Returns a reverse_iterator pointing to the last disjunct, if \p *this
    is not empty; otherwise, returns the before-the-start reverse_iterator.

  @satisfies PPL-SPEC-001382

    \return
    A reverse_iterator pointing to the last disjunct, if \p *this is not
    empty; otherwise, returns the before-the-start reverse_iterator.
  */

  reverse_iterator rbegin();

  /*! \brief
    Returns the before-the-start reverse_iterator.

    @satisfies PPL-SPEC-001382

    \return
    The before-the-start reverse_iterator.
  */
  reverse_iterator rend();

  /*! \brief
    Returns a const_reverse_iterator pointing to the last disjunct,
    if \p *this is not empty; otherwise, returns the before-the-start
    const_reverse_iterator.

  @satisfies PPL-SPEC-001382

    \return
    A const_reverse_iterator pointing to the last disjunct, if \p *this is
    not empty; otherwise, returns the before-the-start
    const_reverse_iterator.
  */

  const_reverse_iterator rbegin() const;

  /*! \brief
    Returns the before-the-start const_reverse_iterator.

    @satisfies PPL-SPEC-001382

    \return
    The before-the-start const_reverse_iterator.
  */
  const_reverse_iterator rend() const;

  /*! \brief
    Adds to \p *this the disjunct \p d.

    @satisfies PPL-SPEC-001384

    \param d
    The index of the selected element or space dimension.
  */
  void add_disjunct(const D& d);

  /*! \brief
    Drops the disjunct in \p *this pointed to by \p position, returning
    an iterator to the disjunct following \p position.

  @satisfies PPL-SPEC-001382

    \param position
    The position at which the operation is performed.
    \return
    The iterator identifying the resulting position in the sequence.
  */

  iterator drop_disjunct(iterator position);

  /*! \brief
    Drops all the disjuncts from \p first to \p last (excluded).

    @satisfies PPL-SPEC-001382

    \param first
    The iterator at the beginning of the input range.
    \param last
    The past-the-end iterator of the input range.
  */
  void drop_disjuncts(iterator first, iterator last);

  /*! \brief
    Drops all the disjuncts, making \p *this an empty powerset.

    @satisfies PPL-SPEC-001382
  */
  void clear();

  //@} // Member Functions for the Direct Manipulation of Disjuncts

  //! \name Member Functions that May Modify the Powerset Object
  //@{

  /*! \brief
    The assignment operator.

    @satisfies PPL-SPEC-001380

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  Powerset& operator=(const Powerset& y);

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-001380

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Powerset& y);

  /*! \brief
    Assigns to \p *this the least upper bound of \p *this and \p y.

    @satisfies PPL-SPEC-001384

    \param y
    The other input value.
  */
  void least_upper_bound_assign(const Powerset& y);

  /*! \brief
    Assigns to \p *this an upper bound of \p *this and \p y.

    The result will be the least upper bound of \p *this and \p y.

    @satisfies PPL-SPEC-001384

    \param y
    The other input value.
  */

  void upper_bound_assign(const Powerset& y);

  /*! \brief
    Assigns the exact disjunctive union with y and returns true.

    No base convexification is performed. Use the same base-domain admission
    prerequisites as least_upper_bound_assign(); this generic container
    provides no separate ambient-dimension validation.

    @satisfies PPL-SPEC-001384

    \param y
    The other input value.
    \return
    Assigns the exact disjunctive union with y and returns true.
  */

  bool upper_bound_assign_if_exact(const Powerset& y);

  /*! \brief
    Assigns to \p *this the meet of \p *this and \p y.

    @satisfies PPL-SPEC-001385

    \param y
    The other input value.
  */
  void meet_assign(const Powerset& y);

  /*! \brief
    Replaces a nonempty collection by a base-domain upper bound of its
    disjuncts.

    Leave an empty stored collection unchanged. The union may enlarge when
    the base join is inexact; do not confuse collapse with removal of
    entailment redundancies.

    @satisfies PPL-SPEC-001386
  */

  void collapse();

  //@} // Member Functions that May Modify the Powerset element

protected:
  /*! \brief
    Returns or establishes the cached nonredundancy claim.

    An unknown state is checked without removing elements. A cached true
    claim is trusted; derived mutations must invalidate it whenever they can
    introduce a bottom or comparable pair.

    @satisfies PPL-SPEC-001383

    \return
    \c true if the cached or freshly checked disjunct collection is
    omega-reduced; \c false otherwise.
  */

  bool is_omega_reduced() const;

  /*! \brief Upon return, \p *this will contain at most \p
    max_disjuncts elements; the set of disjuncts in positions greater
    than or equal to \p max_disjuncts, will be replaced at that
    position by their upper-bound.

  @satisfies PPL-SPEC-001386

    \param max_disjuncts
    The upper limit on the number of retained disjuncts.
  */

  void collapse(unsigned max_disjuncts);

  /*! \brief
    Adds non-bottom d while reducing only the selected disjunct range.

    Require a valid same-collection range [first,last). Reject d if it
    entails an existing range member; otherwise remove range members
    entailing d and append a value copy. Return the updated range beginning,
    not the inserted position. To preserve a global reduced claim, d must
    also be incomparable with retained elements outside the compared range.

    \param d
    The non-bottom disjunct to add.
    \param first
    The iterator at the beginning of the input range.
    \param last
    The past-the-end iterator of the input range.
    \return
    The updated beginning of the compared range, which need not identify the
    inserted disjunct.
  @satisfies PPL-SPEC-001383
    @satisfies PPL-SPEC-001384
  */
  iterator add_non_bottom_disjunct_preserve_reduction(const D& d,
                                                      iterator first,
                                                      iterator last);

  /*! \brief
    Adds to \p *this the disjunct \p d, assuming \p d is not the
    bottom element and preserving Omega-reduction.

    If \p *this is reduced before an invocation of this method,
    it will be reduced upon successful return from the method.

    \param d
    The non-bottom disjunct to add.
  @satisfies PPL-SPEC-001383
    @satisfies PPL-SPEC-001384
  */
  void add_non_bottom_disjunct_preserve_reduction(const D& d);

  /*! \brief
    Lifts op_assign over every ordered pair of reduced operand disjuncts.

    Copy each receiver disjunct before applying the operation with a const
    donor, then collect non-bottom results and mark reduction unknown. Self-
    operand calls use the original pair collection. The base function
    determines mathematical precision and must admit its argument values and
    aliases.

    @satisfies PPL-SPEC-001385

    \param y
    The other input value.
    \param op_assign
    The callable that updates the destination component.
  */
  template <typename Binary_Operator_Assign>

  void pairwise_apply_assign(const Powerset& y,
                             Binary_Operator_Assign op_assign);

private:
  /*! \brief
    Tests for bottom disjuncts and distinct comparable pairs.

    Examine the stored collection without removing elements or consulting
    its cached reduced flag. Empty is nonredundant. Each base
    entailment/emptiness query must retain its own admitted-value and
    synchronization prerequisites.


  @satisfies PPL-SPEC-001383
  */
  bool check_omega_reduced() const;

  /*! \brief
    Replaces the disjunct \p *sink by an upper bound of itself and
    all the disjuncts following it.

  @satisfies PPL-SPEC-001386
  */

  void collapse(Sequence_iterator sink);
};

#include "Powerset_inlines.hh"
#include "Powerset_templates.hh"

#endif // !defined(PPL_POWERSET_DEFS_HH)

/* Congruence_System class declaration.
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

#ifndef PPL_CONGRUENCE_SYSTEM_DEFS_HH
#define PPL_CONGRUENCE_SYSTEM_DEFS_HH 1

#include "Congruence_System_types.hh"
#include "Linear_Expression_types.hh"
#include "Constraint_types.hh"
#include "Congruence_types.hh"
#include "Grid_Generator_types.hh"
#include "Swapping_Vector_defs.hh"
#include "Congruence_defs.hh"
#include "Constraint_System_types.hh"
#include <iosfwd>
#include <cstddef>

namespace Parma_Polyhedra_Library {

/*! \relates Congruence_System
  @satisfies PPL-SPEC-000157
*/
bool
operator==(const Congruence_System& x, const Congruence_System& y);

}

/*! \brief
  A system of congruences.

  \ingroup PPL_CXX_interface
    An object of the class Congruence_System is a system of congruences,
    i.e., a multiset of objects of the class Congruence.
    When inserting congruences in a system, space dimensions are
    automatically adjusted so that all the congruences in the system
    are defined on the same vector space.

    \par
    In all the examples it is assumed that variables
    <CODE>x</CODE> and <CODE>y</CODE> are defined as follows:
    \code
  Variable x(0);
  Variable y(1);
    \endcode

    \par Example 1
    The following code builds a system of congruences corresponding to
    an integer grid in \f$\Rset^2\f$:
    \code
  Congruence_System cgs;
  cgs.insert(x %= 0);
  cgs.insert(y %= 0);
    \endcode
    Note that:
    the congruence system is created with space dimension zero;
    the first and second congruence insertions increase the space
    dimension to \f$1\f$ and \f$2\f$, respectively.

    \par Example 2
    By adding to the congruence system of the previous example,
    the congruence \f$x + y = 1 \pmod{2}\f$:
    \code
  cgs.insert((x + y %= 1) / 2);
    \endcode
    we obtain the grid containing just those integral
    points where the sum of the \p x and \p y values is odd.

    \par Example 3
    The following code builds a system of congruences corresponding to
    the grid in \f$\Zset^2\f$ containing just the integral points on
    the \p x axis:
    \code
  Congruence_System cgs;
  cgs.insert(x %= 0);
  cgs.insert((y %= 0) / 0);
    \endcode

    \note
    After inserting a multiset of congruences in a congruence system,
    there are no guarantees that an <EM>exact</EM> copy of them
    can be retrieved:
    in general, only an <EM>equivalent</EM> congruence system
    will be available, where original congruences may have been
    reordered, removed (if they are trivial, duplicate or
    implied by other congruences), linearly combined, etc.

  @satisfies PPL-SPEC-000156
*/
class Parma_Polyhedra_Library::Congruence_System {
public:

  typedef Congruence row_type;

  static constexpr Representation default_representation = SPARSE;

  /*! \brief
    Default constructor: builds an empty system of congruences.

    @satisfies PPL-SPEC-000156

    \param r
    The sparse or dense storage representation to use.
  */
  explicit Congruence_System(Representation r = default_representation);

  /*! \brief
    Builds an empty (i.e. zero rows) system of dimension \p d.

    @satisfies PPL-SPEC-000156

    \param d
    The index of the selected element or space dimension.
    \param r
    The sparse or dense storage representation to use.
  */
  explicit Congruence_System(dimension_type d,
                             Representation r = default_representation);

  /*! \brief
    Builds the singleton system containing only congruence \p cg.

    @satisfies PPL-SPEC-000156

    \param cg
    The source congruence used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  explicit Congruence_System(const Congruence& cg,
                             Representation r = default_representation);

  /*! \brief
    If \p c represents the constraint \f$ e_1 = e_2 \f$, builds the
    singleton system containing only constraint \f$ e_1 = e_2
    \pmod{0}\f$.

    \exception std::invalid_argument
    Thrown if \p c is not an equality constraint.

    @satisfies PPL-SPEC-000156

    \param c
    The source constraint used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  explicit Congruence_System(const Constraint& c,
                             Representation r = default_representation);

  /*! \brief
    Builds a system containing copies of any equalities in \p cs.

    @satisfies PPL-SPEC-000156

    \param cs
    The source constraint system used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  explicit Congruence_System(const Constraint_System& cs,
                             Representation r = default_representation);

  /*! \brief
    Ordinary copy constructor.

    \note
    The new Congruence_System will have the same Representation as \c cgs
    so that it's indistinguishable from \c cgs.

    @satisfies PPL-SPEC-000157

    \param cgs
    The source congruence system used to construct the object.
  */
  Congruence_System(const Congruence_System& cgs);

  /*! \brief
    Copy constructor with specified representation.

    @satisfies PPL-SPEC-000157

    \param cgs
    The source congruence system used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  Congruence_System(const Congruence_System& cgs, Representation r);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000157
  */
  ~Congruence_System();

  /*! \brief
    Replaces this system with an independently owned copy of y.

    Preserve the source value and representation, return *this and admit
    self-assignment. Construct the replacement before exchanging ownership,
    so failed copying preserves the target.

    @satisfies PPL-SPEC-000157

    \param y
    The congruence system operand.
    \return
    A reference to \p *this after the update.
  */
  Congruence_System& operator=(const Congruence_System& y) &;

  /*! \brief
    Returns the current representation of *this.

    @satisfies PPL-SPEC-000157

    \return
    The current representation of *this.
  */
  Representation representation() const;

  /*! \brief
    Converts coefficient storage to \p r without changing the space
    dimension or the mathematical meaning of the congruences.

    @satisfies PPL-SPEC-000157

    \param r
    The sparse or dense storage representation to use.
  */
  void set_representation(Representation r);

  /*! \brief
    Returns the maximum space dimension a Congruence_System can handle.

    @satisfies PPL-SPEC-000158

    \return
    The maximum space dimension a Congruence_System can handle.
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns the dimension of the vector space enclosing \p *this.

    @satisfies PPL-SPEC-000158

    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is exactly equal
    to \p y.

    @satisfies PPL-SPEC-000157

    \param y
    The congruence system operand.
    \return
    <CODE>true</CODE> if and only if \p *this is exactly equal to \p y.
  */
  bool is_equal_to(const Congruence_System& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this contains one or
    more linear equalities.

    @satisfies PPL-SPEC-000159

    \return
    <CODE>true</CODE> if and only if \p *this contains one or more linear
    equalities.
  */
  bool has_linear_equalities() const;

  /*! \brief
    Removes all the congruences and sets the space dimension to 0.

    @satisfies PPL-SPEC-000158
  */
  void clear();

  /*! \brief
    Inserts in \p *this a copy of the congruence \p cg, increasing the
    number of space dimensions if needed.

    The copy of \p cg will be strongly normalized after being
    inserted.

    @satisfies PPL-SPEC-000158

    \param cg
    The congruence operand.
  */
  void insert(const Congruence& cg);

  /*! \brief
    Inserts in \p *this the congruence \p cg, stealing its contents and
    increasing the number of space dimensions if needed.

    \p cg will be strongly normalized.

    Pass <CODE>std::move(cg)</CODE> to consume a named source.
    The source remains valid with an unspecified value.

    @satisfies PPL-SPEC-000158

    \param cg
    The congruence operand.
  */
  void insert(Congruence&& cg);

  /*! \brief
    Inserts in \p *this a copy of the equality constraint \p c, seen
    as a modulo 0 congruence, increasing the number of space
    dimensions if needed.

    The modulo 0 congruence will be strongly normalized after being
    inserted.

    \exception std::invalid_argument
    Thrown if \p c is a relational constraint.

    @satisfies PPL-SPEC-000158

    \param c
    The constraint operand.
  */
  void insert(const Constraint& c);

  /*! \brief
    Conjoins copies of the source entry row sequence in aligned dimensions.

    Retain receiver storage and preserve the source, including self-
    insertion. Zero-extend shorter rows and keep their entry normalization;
    this overload does not itself strongly normalize the copied rows.

    @satisfies PPL-SPEC-000158

    \param y
    The congruence system operand.
  */
  void insert(const Congruence_System& y);

  /*! \brief
    Inserts into \p *this the congruences in \p cgs, increasing the
    number of space dimensions if needed.

    Pass <CODE>std::move(cgs)</CODE> to consume a named source.
    Require a source distinct from the receiver; the source is cleared.

    @satisfies PPL-SPEC-000158

    \param cgs
    The congruence system operand.
  */
  void insert(Congruence_System&& cgs);

  //! Initializes the class.
  static void initialize();

  /*! \brief
    Releases the shared dimension-zero system and clears its pointer.

    Require balanced successful initialization and no remaining borrowed
    uses in the owning thread.
  */
  static void finalize();

  /*! \brief
    Returns the system containing only Congruence::zero_dim_false().

    @satisfies PPL-SPEC-000156

    \return
    The system containing only Congruence::zero_dim_false().
  */
  static const Congruence_System& zero_dim_empty();

  /*! \brief
    An iterator over a system of congruences.

    \ingroup PPL_CXX_interface
      A const_iterator is used to provide read-only access
      to each congruence contained in an object of Congruence_System.

      \par Example
      The following code prints the system of congruences
      defining the grid <CODE>gr</CODE>:
      \code
    const Congruence_System& cgs = gr.congruences();
    for (const auto& congruence : cgs) {
      std::cout << congruence << std::endl;
    }
      \endcode

      @satisfies PPL-SPEC-000159
  */
  class const_iterator {
  public:
    typedef std::forward_iterator_tag iterator_category;
    typedef Congruence value_type;
    typedef std::ptrdiff_t difference_type;
    typedef const Congruence* pointer;
    typedef const Congruence& reference;

    /*! \brief
      Default constructor.

      @satisfies PPL-SPEC-000159
    */
    const_iterator();

    /*! \brief
      Ordinary copy constructor.

      @satisfies PPL-SPEC-000159

      \param y
      The source value used to initialize this object.
    */
    const_iterator(const const_iterator& y);

    /*! \brief
      Destructor.

      @satisfies PPL-SPEC-000159
    */
    ~const_iterator();

    /*! \brief
      Assignment operator.

      @satisfies PPL-SPEC-000159

      \param y
      The other input value.
      \return
      A reference to \p *this after the update.
    */
    const_iterator& operator=(const const_iterator& y) &;

    /*! \brief
      Dereference operator.

      @satisfies PPL-SPEC-000159

      \return
      The element designated by the iterator.
    */
    const Congruence& operator*() const;

    /*! \brief
      Indirect member selector.

      @satisfies PPL-SPEC-000159

      \return
      A pointer to the element designated by the iterator.
    */
    const Congruence* operator->() const;

    /*! \brief
      Prefix increment operator.

      @satisfies PPL-SPEC-000159

      \return
      A reference to the updated iterator.
    */
    const_iterator& operator++() &;

    /*! \brief
      Postfix increment operator.

      @satisfies PPL-SPEC-000159

      \return
      The iterator value before the update.
    */
    const_iterator operator++(int);

    /*! \brief
      Returns <CODE>true</CODE> if and only if \p *this and \p y are
      identical.

      @satisfies PPL-SPEC-000159

      \param y
      The other input value.
      \return
      <CODE>true</CODE> if and only if \p *this and \p y are identical.
    */
    bool operator==(const const_iterator& y) const;

    /*! \brief
      Returns <CODE>true</CODE> if and only if \p *this and \p y are
      different.

      @satisfies PPL-SPEC-000159

      \param y
      The other input value.
      \return
      <CODE>true</CODE> if and only if \p *this and \p y are different.
    */
    bool operator!=(const const_iterator& y) const;

  private:
    friend class Congruence_System;

    //! The const iterator over the vector of congruences.
    Swapping_Vector<Congruence>::const_iterator i;

    //! A const pointer to the vector of congruences.
    const Swapping_Vector<Congruence>* csp;

    //! Constructor.
    /* @satisfies PPL-SPEC-000159 */
    const_iterator(const Swapping_Vector<Congruence>::const_iterator& iter,
                   const Congruence_System& cgs);

  /*! \brief
    Advances past stored tautologies to the next exposed row or end.

    Require a valid borrowed position in an unchanged owner. This only
    filters individual tautologies; it does not remove redundant rows or
    prove consistency of their conjunction.
  */
    void skip_forward();
  };

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this has no congruences.

    @satisfies PPL-SPEC-000159

    \return
    <CODE>true</CODE> if and only if \p *this has no congruences.
  */
  bool empty() const;

  /*! \brief
    Returns the const_iterator pointing to the first congruence, if \p
    *this is not empty; otherwise, returns the past-the-end
    const_iterator.

    @satisfies PPL-SPEC-000159

    \return
    The const_iterator pointing to the first congruence, if \p *this is not
    empty; otherwise, returns the past-the-end const_iterator.
  */
  const_iterator begin() const;

  /*! \brief
    Returns the past-the-end const_iterator.

    @satisfies PPL-SPEC-000159

    \return
    The past-the-end const_iterator.
  */
  const_iterator end() const;

  /*! \brief
    Checks every row's dimension, representation and nonnegative modulus.

    Require live inspectable row storage. The declared dimension need not be
    related to the number of rows, and the conjunction need not be
    satisfiable or minimized.
    @satisfies PPL-SPEC-000155

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads a complete compatible stored-system record.

    Replace encoded dimension, row sequence and storage/state metadata. A
    false result can leave partial replacement and consumed input; establish
    a valid complete value before geometric use. Compatible numeric formats
    and representable coefficients are required. This interface does not
    promise rollback or cross-version wire-format stability.

    @satisfies PPL-SPEC-000160

    \param s
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-000155

    \return
    The total size in bytes of the memory occupied by \p *this.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000155

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Returns the number of equalities.

    @satisfies PPL-SPEC-000159

    \return
    The number of equalities.
  */
  dimension_type num_equalities() const;

  /*! \brief
    Returns the number of proper congruences.

    @satisfies PPL-SPEC-000159

    \return
    The number of proper congruences.
  */
  dimension_type num_proper_congruences() const;

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000157

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Congruence_System& y) noexcept;

  /*! \brief
    Adds new coordinate-zero equalities before the existing congruence rows.

    Require a positive admitted dimension increase. Extend existing rows by
    zero coefficients. Prepend one modulus-zero equality for each new
    coordinate, in descending coordinate order, constraining all new
    coordinates to zero. Retain existing row order and receiver
    representation.

    \param dims
    The set of selected space dimensions.
  */
  void add_unit_rows_and_space_dimensions(dimension_type dims);

  /*! \brief
    Permutes the space dimensions of the system.

    \param cycle
    A vector representing a cycle of the permutation according to which the
    columns must be rearranged.

    The \p cycle vector represents a cycle of a permutation of space
    dimensions.
    For example, the permutation
    \f$ \{ x_1 \mapsto x_2, x_2 \mapsto x_3, x_3 \mapsto x_1 \}\f$ can be
    represented by the vector containing \f$ x_1, x_2, x_3 \f$.

    @satisfies PPL-SPEC-000158
  */
  void permute_space_dimensions(const std::vector<Variable>& cycle);

  /*! \brief
    Swaps the columns having indexes \p i and \p j.

    @satisfies PPL-SPEC-000158

    \param v1
    The first selected variable.
    \param v2
    The second selected variable.
  */
  void swap_space_dimensions(Variable v1, Variable v2);

  /*! \brief
    Sets the number of space dimensions to \p new_space_dim.

    If \p new_space_dim is lower than the current space dimension, the
    coefficients referring to the removed space dimensions are lost.

    @satisfies PPL-SPEC-000158

    \param new_space_dim
    The new dimension of the enclosing vector space.
  */
  void set_space_dimension(dimension_type new_space_dim);

  // Note: the following method is protected to allow tests/Grid/congruences2
  // to call it using a derived class.
protected:
  /*! \brief
    Tests a point or admissible displacement against every retained
    congruence.

    Require g's dimension at most the system dimension, with missing
    coordinates zero. A line needs zero full product against every affine
    row. A point or parameter needs zero product for equalities and
    divisibility by modulus times its own divisor for proper congruences.
    The system must already satisfy the caller's nonempty-grid protocol;
    this helper does not detect inconsistent descriptions by itself.
    Satisfaction intermediates are evaluated exactly even when their scalar
    products or modulus-times-divisor products exceed Coefficient's range.

    \param g
    The grid generator operand.
    \return
    \c true if the generator satisfies all retained congruences; \c false
    otherwise.
  */
  bool satisfies_all_congruences(const Grid_Generator& g) const;

private:
  // Retain the established consuming implementations and ABI entry points.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements the geometric row-system inserting a processed row with
      dimension alignment.
    \param cg Source descriptor or row system consumed by the tagged transfer
      or recycling operation.
    @satisfies PPL-SPEC-000409
  */
  #endif
  /* @satisfies PPL-SPEC-000409 */
  void insert(Congruence& cg, Recycle_Input);
  void insert(Congruence_System& cgs, Recycle_Input);

  //! Returns the number of rows in the system.
  /* @satisfies PPL-SPEC-000159 */
  dimension_type num_rows() const;

  //! Returns \c true if num_rows()==0.
  /* @satisfies PPL-SPEC-000159 */
  bool has_no_rows() const;

  //! Returns a constant reference to the \p k- th congruence of the system.
  /* @satisfies PPL-SPEC-000159 */
  const Congruence& operator[](dimension_type k) const;

  /*! \brief
    Scales every proper congruence to the least common multiple of positive
    moduli.

    Leave equalities unchanged. Multiply each proper row's expression and
    modulus by the same positive ratio, preserving its relation. Empty
    systems and equality-only systems are unchanged. All LCM, ratio and
    scaling intermediates must be representable.

    @satisfies PPL-SPEC-001656
  */
  void normalize_moduli();

  /*! \brief
    Substitutes a given column of coefficients by a given affine
    expression.

    \param v
    Index of the column to which the affine transformation is
    substituted;

    \param expr
    The numerator of the affine transformation:
    \f$\sum_{i = 0}^{n - 1} a_i x_i + b\f$;

    \param denominator
    The denominator of the affine transformation.

    We allow affine transformations (see the Section \ref
    rational_grid_operations) to have rational
    coefficients. Since the coefficients of linear expressions are
    integers we also provide an integer \p denominator that will
    be used as denominator of the affine transformation.  The
    denominator is required to be a positive integer and its default value
    is 1.

    The affine transformation substitutes the matrix of congruences
    by a new matrix whose elements \f${a'}_{ij}\f$ are built from
    the old one \f$a_{ij}\f$ as follows:
    \f[
      {a'}_{ij} =
        \begin{cases}
          a_{ij} * \mathrm{denominator} + a_{iv} * \mathrm{expr}[j]
            \quad \text{for } j \neq v; \\
          \mathrm{expr}[v] * a_{iv}
            \quad \text{for } j = v.
        \end{cases}
    \f]

    \p expr is a constant parameter and unaltered by this computation.
  */
  void affine_preimage(Variable v,
                       const Linear_Expression& expr,
                       Coefficient_traits::const_reference denominator);

  /*! \brief
    Concatenates copies of the congruences from \p y onto \p *this.

    \param y
    The congruence system to append to \p this.  The number of rows in
    \p y must be strictly positive.

    The matrix for the new system of congruences is obtained by
    leaving the old system in the upper left-hand side and placing the
    congruences of \p y in the lower right-hand side, and padding
    with zeroes.
  */
  void concatenate(const Congruence_System& y);

  /*! \brief
    Inserts in \p *this the congruence \p cg, stealing its contents and
    increasing the number of space dimensions if needed.

    This method inserts \p cg in the given form, instead of first strong
    normalizing \p cg as \ref insert would do.
  */
  void insert_verbatim(Congruence& cg, Recycle_Input);

  /*! \brief
    Makes the system shrink by removing the rows in [first,last).

    If \p keep_sorted is <CODE>true</CODE>, the ordering of the remaining rows
    will be preserved.
  */
  void remove_rows(dimension_type first, dimension_type last,
                   bool keep_sorted);

  /*! \brief
    Removes exactly the final n stored rows.

    Require n <= num_rows(). Retain dimension and representation; this does
    not filter tautologies or minimize the remaining conjunction.
  @satisfies PPL-SPEC-000586
  */
  void remove_trailing_rows(dimension_type n);

  /*! \brief
    Holds (between class initialization and finalization) a pointer to
    the singleton system containing only Congruence::zero_dim_false().
  */
  static PPL_TLS const Congruence_System* zero_dim_empty_p;

  Swapping_Vector<Congruence> rows;

  dimension_type space_dimension_;

  Representation representation_;

  friend class Grid;

  friend class Constraint_System;

  friend bool
  operator==(const Congruence_System& x, const Congruence_System& y);
};

namespace Parma_Polyhedra_Library {

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Congruence_System
  Writes <CODE>true</CODE> if \p cgs is empty.  Otherwise, writes on
  \p s the congruences of \p cgs, all in one row and separated by ", ".

  @satisfies PPL-SPEC-000154

  \param s
  The stream to which the representation is written.
  \param cgs
  The congruence system operand.
  \return
  The output stream, after insertion.
*/
std::ostream&
operator<<(std::ostream& s, const Congruence_System& cgs);

} // namespace IO_Operators

/*! \relates Congruence_System
  @satisfies PPL-SPEC-000157
*/
void
swap(Congruence_System& x, Congruence_System& y) noexcept;

} // namespace Parma_Polyhedra_Library

// Congruence_System_inlines.hh is not included here on purpose.

#endif // !defined(PPL_CONGRUENCE_SYSTEM_DEFS_HH)

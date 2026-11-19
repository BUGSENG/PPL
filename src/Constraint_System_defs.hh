/* Constraint_System class declaration.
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

#ifndef PPL_CONSTRAINT_SYSTEM_DEFS_HH
#define PPL_CONSTRAINT_SYSTEM_DEFS_HH 1

#include "Constraint_System_types.hh"

#include "Linear_System_defs.hh"
#include "Constraint_defs.hh"

#include "Linear_Expression_types.hh"
#include "Generator_types.hh"
#include "Constraint_types.hh"
#include "Congruence_System_types.hh"
#include "Polyhedron_types.hh"
#include "termination_types.hh"
#include <iterator>
#include <iosfwd>
#include <cstddef>

namespace Parma_Polyhedra_Library {

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Constraint_System
  Writes <CODE>true</CODE> if \p cs is empty.  Otherwise, writes on
  \p s the constraints of \p cs, all in one row and separated by ", ".

  @satisfies PPL-SPEC-000112

  \param s
  The stream to which the representation is written.
  \param cs
  The constraint system operand.
  \return
  The output stream, after insertion.
*/
std::ostream& operator<<(std::ostream& s, const Constraint_System& cs);

} // namespace IO_Operators

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are identical.

  \relates Constraint_System
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
bool operator==(const Constraint_System& x, const Constraint_System& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are different.

  \relates Constraint_System
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
bool operator!=(const Constraint_System& x, const Constraint_System& y);

/*! \relates Constraint_System
  @satisfies PPL-SPEC-000115
*/
void
swap(Constraint_System& x, Constraint_System& y) noexcept;

} // namespace Parma_Polyhedra_Library

/*! \brief
  A system of constraints.

  \ingroup PPL_CXX_interface
    An object of the class Constraint_System is a system of constraints,
    i.e., a multiset of objects of the class Constraint.
    When inserting constraints in a system, space dimensions are
    automatically adjusted so that all the constraints in the system
    are defined on the same vector space.

    \par
    In all the examples it is assumed that variables
    <CODE>x</CODE> and <CODE>y</CODE> are defined as follows:
    \code
  Variable x(0);
  Variable y(1);
    \endcode

    \par Example 1
    The following code builds a system of constraints corresponding to
    a square in \f$\Rset^2\f$:
    \code
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 3);
  cs.insert(y >= 0);
  cs.insert(y <= 3);
    \endcode
    Note that:
    the constraint system is created with space dimension zero;
    the first and third constraint insertions increase the space
    dimension to \f$1\f$ and \f$2\f$, respectively.

    \par Example 2
    By adding four strict inequalities to the constraint system
    of the previous example, we can remove just the four
    vertices from the square defined above.
    \code
  cs.insert(x + y > 0);
  cs.insert(x + y < 6);
  cs.insert(x - y < 3);
  cs.insert(y - x < 3);
    \endcode

    \par Example 3
    The following code builds a system of constraints corresponding to
    a half-strip in \f$\Rset^2\f$:
    \code
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x - y <= 0);
  cs.insert(x - y + 1 >= 0);
    \endcode

    \note
    After inserting a multiset of constraints in a constraint system,
    there are no guarantees that an <EM>exact</EM> copy of them
    can be retrieved:
    in general, only an <EM>equivalent</EM> constraint system
    will be available, where original constraints may have been
    reordered, removed (if they are trivial, duplicate or
    implied by other constraints), linearly combined, etc.

  @satisfies PPL-SPEC-000114
*/
class Parma_Polyhedra_Library::Constraint_System {
public:
  typedef Constraint row_type;

  static constexpr Representation default_representation = SPARSE;

  /*! \brief
    Default constructor: builds an empty system of constraints.

    @satisfies PPL-SPEC-000114

    \param r
    The sparse or dense storage representation to use.
  */
  explicit Constraint_System(Representation r = default_representation);

  /*! \brief
    Builds the singleton system containing only constraint \p c.

    @satisfies PPL-SPEC-000114

    \param c
    The source constraint used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  explicit Constraint_System(const Constraint& c,
                             Representation r = default_representation);

  /*! \brief
    Builds a system containing copies of any equalities in \p cgs.

    @satisfies PPL-SPEC-000120

    \param cgs
    The source congruence system used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  explicit Constraint_System(const Congruence_System& cgs,
                             Representation r = default_representation);

  /*! \brief
    Ordinary copy constructor.

    \note The copy will have the same representation as \c cs, to make it
          indistinguishable from \c cs.

    @satisfies PPL-SPEC-000115

    \param cs
    The source constraint system used to construct the object.
  */
  Constraint_System(const Constraint_System& cs);

  /*! \brief
    Copy constructor with specified representation.

    @satisfies PPL-SPEC-000115

    \param cs
    The source constraint system used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  Constraint_System(const Constraint_System& cs, Representation r);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000115
  */
  ~Constraint_System();

  /*! \brief
    Replaces this system with an independently owned copy of y.

    Preserve the source value and representation, return *this and admit
    self-assignment. Construct the replacement before exchanging ownership,
    so failed copying preserves the target.

    @satisfies PPL-SPEC-000115

    \param y
    The constraint system operand.
    \return
    A reference to \p *this after the update.
  */
  Constraint_System& operator=(const Constraint_System& y) &;

  /*! \brief
    Returns the current representation of *this.

    @satisfies PPL-SPEC-000115

    \return
    The current representation of *this.
  */
  Representation representation() const;

  /*! \brief
    Converts coefficient storage to \p r without changing the space
    dimension or the mathematical meaning of the constraints.

    @satisfies PPL-SPEC-000115

    \param r
    The sparse or dense storage representation to use.
  */
  void set_representation(Representation r);

  /*! \brief
    Returns the maximum space dimension a Constraint_System can handle.

    @satisfies PPL-SPEC-000116

    \return
    The maximum space dimension a Constraint_System can handle.
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns the dimension of the vector space enclosing \p *this.

    @satisfies PPL-SPEC-000116

    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Sets the space dimension of the rows in the system to \p space_dim .

    @satisfies PPL-SPEC-000116

    \param space_dim
    The dimension of the enclosing vector space.
  */
  void set_space_dimension(dimension_type space_dim);

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this
    contains one or more equality constraints.

    @satisfies PPL-SPEC-000117

    \return
    <CODE>true</CODE> if and only if \p *this contains one or more equality
    constraints.
  */
  bool has_equalities() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this
    contains one or more strict inequality constraints.

    @satisfies PPL-SPEC-000117

    \return
    <CODE>true</CODE> if and only if \p *this contains one or more strict
    inequality constraints.
  */
  bool has_strict_inequalities() const;

  /*! \brief
    Inserts in \p *this a copy of the constraint \p c,
    increasing the number of space dimensions if needed.

    @satisfies PPL-SPEC-000116

    \param c
    The constraint operand.
  */
  void insert(const Constraint& c);

  /*! \brief
    Inserts a constraint, permitting reuse of its coefficient storage.

    Pass <CODE>std::move(c)</CODE> to consume a named constraint.
    The result has the same mathematical meaning as preserving insertion.
    The source remains valid with an unspecified value.

    @satisfies PPL-SPEC-000116

    \param c
    The constraint operand.
  */
  void insert(Constraint&& c);

  //! Initializes the class.
  static void initialize();

  /*! \brief
    Releases the shared dimension-zero system and clears its pointer.

    Require balanced successful initialization and no remaining borrowed
    uses in the owning thread.
  */
  static void finalize();

  /*! \brief
    Returns the singleton system containing only Constraint::zero_dim_false().

    @satisfies PPL-SPEC-000114

    \return
    The singleton system containing only Constraint::zero_dim_false().
  */
  static const Constraint_System& zero_dim_empty();

  typedef Constraint_System_const_iterator const_iterator;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this has no constraints.

    @satisfies PPL-SPEC-000117

    \return
    <CODE>true</CODE> if and only if \p *this has no constraints.
  */
  bool empty() const;

  /*! \brief
    Removes all the constraints from the constraint system
    and sets its space dimension to 0.

    @satisfies PPL-SPEC-000116
  */
  void clear();

  /*! \brief
    Returns the const_iterator pointing to the first constraint,
    if \p *this is not empty;
    otherwise, returns the past-the-end const_iterator.

    @satisfies PPL-SPEC-000118

    \return
    The const_iterator pointing to the first constraint, if \p *this is not
    empty; otherwise, returns the past-the-end const_iterator.
  */
  const_iterator begin() const;

  /*! \brief
    Returns the past-the-end const_iterator.

    @satisfies PPL-SPEC-000118

    \return
    The past-the-end const_iterator.
  */
  const_iterator end() const;

  /*! \brief
    Checks common stored-row metadata through Linear_System.

    Check row dimensions, topology, representation, pending boundary and any
    sorted-prefix claim. This does not invoke every row's numerical
    invariant checker, minimize the system or decide its geometric
    nonemptiness.

    @satisfies PPL-SPEC-000113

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

    @satisfies PPL-SPEC-000119
    @satisfies PPL-SPEC-000112

    \param s
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-000113

    \return
    The total size in bytes of the memory occupied by \p *this.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000113

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000115

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Constraint_System& y) noexcept;

private:
  Linear_System<Constraint> sys;

  /*! \brief
    Holds (between class initialization and finalization) a pointer to
    the singleton system containing only Constraint::zero_dim_false().
  */
  static PPL_TLS const Constraint_System* zero_dim_empty_p;

  friend class Constraint_System_const_iterator;

  friend bool operator==(const Constraint_System& x,
                         const Constraint_System& y);

  //! Builds an empty system of constraints having the specified topology.
  /* @satisfies PPL-SPEC-000403 */
  explicit Constraint_System(Topology topol,
                             Representation r = default_representation);

  /*! \brief
    Builds a system of constraints on a \p space_dim dimensional space. If
    \p topol is <CODE>NOT_NECESSARILY_CLOSED</CODE> the \f$\epsilon\f$
    dimension is added.
  @satisfies PPL-SPEC-000403
  */
  Constraint_System(Topology topol, dimension_type space_dim,
                    Representation r = default_representation);

  //! Returns the number of equality constraints.
  dimension_type num_equalities() const;

  //! Returns the number of inequality constraints.
  dimension_type num_inequalities() const;

  /*! \brief
    Applies Gaussian elimination and back-substitution so as
    to provide a partial simplification of the system of constraints.

    It is assumed that the system has no pending constraints.
  @satisfies PPL-SPEC-000427
  */
  void simplify();

  /*! \brief
    Adjusts \p *this so that it matches \p new_topology and
    \p new_space_dim (adding or removing columns if needed).
    Returns <CODE>false</CODE> if and only if \p topol is
    equal to <CODE>NECESSARILY_CLOSED</CODE> and \p *this
    contains strict inequalities.
  */
  bool adjust_topology_and_space_dimension(Topology new_topology,
                                           dimension_type new_space_dim);

  //! Returns a constant reference to the \p k- th constraint of the system.
  /* @satisfies PPL-SPEC-000406 */
  const Constraint& operator[](dimension_type k) const;

  //! Returns <CODE>true</CODE> if \p g satisfies all the constraints.
  bool satisfies_all_constraints(const Generator& g) const;

  /*! \brief
    Substitutes a given column of coefficients by a given affine expression.

    \param v
    The variable to which the affine transformation is substituted.

    \param expr
    The numerator of the affine transformation:
    \f$\sum_{i = 0}^{n - 1} a_i x_i + b\f$;

    \param denominator
    The denominator of the affine transformation.

    We want to allow affine transformations
    (see Section \ref Images_and_Preimages_of_Affine_Transfer_Relations)
    having any rational coefficients. Since the coefficients of the
    constraints are integers we must also provide an integer \p
    denominator that will be used as denominator of the affine
    transformation.
    The denominator is required to be a positive integer.

    The affine transformation substitutes the matrix of constraints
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
    Inserts in \p *this a copy of the constraint \p c,
    increasing the number of space dimensions if needed.
    It is a pending constraint.
  */
  void insert_pending(const Constraint& c);

  /*! \brief
    Adds the internal positivity or epsilon bounds required by row
    conversion.

    For closed topology insert positivity; for NNC topology insert epsilon
    <= 1 and epsilon >= 0. These implementation rows do not assert an
    additional public coordinate relation.
  @satisfies PPL-SPEC-000416
  */
  void add_low_level_constraints();

  //! Returns the system topology.
  /* @satisfies PPL-SPEC-000416 */
  Topology topology() const;

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements the geometric row-system system extent, row access and
      read-only traversal.
    \return Value of the specified query or construction.
    @satisfies PPL-SPEC-000406
  */
  #endif
  /* @satisfies PPL-SPEC-000406 */
  dimension_type num_rows() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if
    the system topology is <CODE>NECESSARILY_CLOSED</CODE>.
  @satisfies PPL-SPEC-000416
  */
  bool is_necessarily_closed() const;

  //! Returns the number of rows that are in the pending part of the system.
  /* @satisfies PPL-SPEC-000407 */
  dimension_type num_pending_rows() const;

  //! Returns the index of the first pending row.
  /* @satisfies PPL-SPEC-000407 */
  dimension_type first_pending_row() const;

  //! Returns the value of the sortedness flag.
  /* @satisfies PPL-SPEC-000408 */
  bool is_sorted() const;

  //! Sets the index to indicate that the system has no pending rows.
  /* @satisfies PPL-SPEC-000407 */
  void unset_pending_rows();

  //! Sets the sortedness flag of the system to \p b.
  /* @satisfies PPL-SPEC-000408 */
  void set_sorted(bool b);

  /*! \brief
    Removes a stored row while retaining survivors' processed/pending
    status.

    Require an in-range index. Preserve a certified processed order when
    keep_sorted requests it, in linear time; otherwise use constant-time
    status-aware swaps and clear the certificate when needed. See
    Linear_System::remove_row().
  @satisfies PPL-SPEC-000412
  */
  void remove_row(dimension_type i, bool keep_sorted = false);

  /*! \brief
    Removes the specified rows.

    The row ordering of remaining rows is preserved.

    \param indexes
    specifies a list of row indexes.
    It must be sorted.
  @satisfies PPL-SPEC-000412
  */
  void remove_rows(const std::vector<dimension_type>& indexes);

  //! Makes the system shrink by removing its \p n trailing rows.
  /* @satisfies PPL-SPEC-000412 */
  void remove_trailing_rows(dimension_type n);

  /*! \brief
    Shift by \p n positions the coefficients of variables, starting from the
    coefficient of \p v.

    This increases the space dimension by \p n.
  @satisfies PPL-SPEC-000415
  */
  void shift_space_dimensions(Variable v, dimension_type n);

  //! Permutes the space dimensions of the matrix.
  /*
    \param cycle
    A vector representing a cycle of the permutation according to which the
    columns must be rearranged.

    The \p cycle vector represents a cycle of a permutation of space
    dimensions.
    For example, the permutation
    \f$ \{ x_1 \mapsto x_2, x_2 \mapsto x_3, x_3 \mapsto x_1 \}\f$ can be
    represented by the vector containing \f$ x_1, x_2, x_3 \f$.
  */
  /* @satisfies PPL-SPEC-000415 */
  void permute_space_dimensions(const std::vector<Variable>& cycle);

  //! Swaps the coefficients of the variables \p v1 and \p v2 .
  /* @satisfies PPL-SPEC-000415 */
  void swap_space_dimensions(Variable v1, Variable v2);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements the geometric row-system system extent, row access and
      read-only traversal.
    \return True exactly when the specified predicate holds.
    @satisfies PPL-SPEC-000406
  */
  #endif
  /* @satisfies PPL-SPEC-000406 */
  bool has_no_rows() const;

  //! Strongly normalizes the system.
  /* @satisfies PPL-SPEC-000418 */
  void strong_normalize();

  /*! \brief
    Sorts the non-pending rows (in growing order) and eliminates
    duplicated ones.
  @satisfies PPL-SPEC-000419
  */
  void sort_rows();

  /*! \brief
    Adds the given row to the pending part of the system, stealing its
    contents and automatically resizing the system or the row, if needed.
  */
  void insert_pending(Constraint& c, Recycle_Input);

  /*! \brief
    Adds the rows of \c y to the pending part of \c *this, stealing them
    from \c y.
  @satisfies PPL-SPEC-000410
  */
  void insert_pending(Constraint_System& r, Recycle_Input);

  /*! \brief
    Adds \p c to the system, stealing its contents and
    automatically resizing the system or the row, if needed.
  */
  void insert(Constraint& c, Recycle_Input);

  /*! \brief
    Adds to \p *this a the rows of \c y, stealing them from \c y.

    It is assumed that \p *this has no pending rows.
  @satisfies PPL-SPEC-000409
  */
  void insert(Constraint_System& r, Recycle_Input);

  //! Adds a copy of the rows of \c y to the pending part of \c *this.
  /* @satisfies PPL-SPEC-000410 */
  void insert_pending(const Constraint_System& r);

  /*! \brief
    Assigns to \p *this the result of merging its rows with
    those of \p y, obtaining a sorted system.

    Duplicated rows will occur only once in the result.
    On entry, both systems are assumed to be sorted and have
    no pending rows.
  @satisfies PPL-SPEC-000421
  */
  void merge_rows_assign(const Constraint_System& y);

  /*! \brief
    Adds to \p *this a copy of  the rows of \p y.

    It is assumed that \p *this has no pending rows.
  @satisfies PPL-SPEC-000409
  */
  void insert(const Constraint_System& y);

  /*! \brief
    Marks the epsilon dimension as a standard dimension.

    The system topology is changed to <CODE>NOT_NECESSARILY_CLOSED</CODE>, and
    the number of space dimensions is increased by 1.
  @satisfies PPL-SPEC-000416
  */
  void mark_as_necessarily_closed();

  /*! \brief
    Marks the last dimension as the epsilon dimension.

    The system topology is changed to <CODE>NECESSARILY_CLOSED</CODE>, and
    the number of space dimensions is decreased by 1.
  @satisfies PPL-SPEC-000416
  */
  void mark_as_not_necessarily_closed();

  /*! \brief
    Minimizes the subsystem of equations contained in \p *this.

    This method works only on the equalities of the system:
    the system is required to be partially sorted, so that
    all the equalities are grouped at its top; it is assumed that
    the number of equalities is exactly \p n_lines_or_equalities.
    The method finds a minimal system for the equalities and
    returns its rank, i.e., the number of linearly independent equalities.
    The result is an upper triangular subsystem of equalities:
    for each equality, the pivot is chosen starting from
    the right-most columns.
  @satisfies PPL-SPEC-000425
  */
  dimension_type gauss(dimension_type n_lines_or_equalities);

  /*! \brief
    Back-substitutes the coefficients to reduce
    the complexity of the system.

    Takes an upper triangular system having \p n_lines_or_equalities rows.
    For each row, starting from the one having the minimum number of
    coefficients different from zero, computes the expression of an element
    as a function of the remaining ones and then substitutes this expression
    in all the other rows.
  @satisfies PPL-SPEC-000426
  */
  void back_substitute(dimension_type n_lines_or_equalities);

  //! Full assignment operator: pending rows are copied as pending.
  /* @satisfies PPL-SPEC-000403 */
  void assign_with_pending(const Constraint_System& y);

  /*! \brief
    Sorts the pending rows and eliminates those that also occur
    in the non-pending part of the system.
  @satisfies PPL-SPEC-000420
  */
  void sort_pending_and_remove_duplicates();

  /*! \brief
    Sorts the system, removing duplicates, keeping the saturation
    matrix consistent.

    \param sat
    Bit matrix with rows corresponding to the rows of \p *this.
  @satisfies PPL-SPEC-000428
  */
  void sort_and_remove_with_sat(Bit_Matrix& sat);

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is sorted,
    without checking for duplicates.
  @satisfies PPL-SPEC-000408
  */
  bool check_sorted() const;

  /*! \brief
    Returns the number of rows in the system
    that represent either lines or equalities.
  @satisfies PPL-SPEC-000425
  */
  dimension_type num_lines_or_equalities() const;

  /*! \brief
    Adds \p n rows and space dimensions to the system.

    \param n
    The number of rows and space dimensions to be added: must be strictly
    positive.

    Turns the system \f$M \in \Rset^r \times \Rset^c\f$ into
    the system \f$N \in \Rset^{r+n} \times \Rset^{c+n}\f$
    such that
    \f$N = \bigl(\genfrac{}{}{0pt}{}{0}{M}\genfrac{}{}{0pt}{}{J}{o}\bigr)\f$,
    where \f$J\f$ is the specular image
    of the \f$n \times n\f$ identity matrix.
  @satisfies PPL-SPEC-000429
  */
  void add_universe_rows_and_space_dimensions(dimension_type n);

  friend class Polyhedron;
  friend class Termination_Helpers;
};

/*! \brief
  An iterator over a system of constraints.

  \ingroup PPL_CXX_interface
    A const_iterator is used to provide read-only access
    to each constraint contained in a Constraint_System object.

    \par Example
    The following code prints the system of constraints
    defining the polyhedron <CODE>ph</CODE>:
    \code
  const Constraint_System& cs = ph.constraints();
  for (const auto& constraint : cs) {
    std::cout << constraint << std::endl;
  }
    \endcode
*/
// NOTE: This is not an inner class of Constraint_System, so Constraint can
// declare that this class is his friend without including this file
// (the .types.hh file suffices).
/*!
  @satisfies PPL-SPEC-000118 */
class Parma_Polyhedra_Library::Constraint_System_const_iterator {
public:
  typedef std::forward_iterator_tag iterator_category;
  typedef Constraint value_type;
  typedef std::ptrdiff_t difference_type;
  typedef const Constraint* pointer;
  typedef const Constraint& reference;
  /*! \brief
    Default constructor.

    @satisfies PPL-SPEC-000118
  */
  Constraint_System_const_iterator();

  /*! \brief
    Ordinary copy constructor.

    @satisfies PPL-SPEC-000118

    \param y
    The source value used to initialize this object.
  */
  Constraint_System_const_iterator(const Constraint_System_const_iterator& y);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000118
  */
  ~Constraint_System_const_iterator();

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-000118

    \param y
    The constraint system operand.
    \return
    A reference to \p *this after the update.
  */
  Constraint_System_const_iterator&
  operator=(const Constraint_System_const_iterator& y) &;

  /*! \brief
    Dereference operator.

    @satisfies PPL-SPEC-000118

    \return
    The element designated by the iterator.
  */
  const Constraint& operator*() const;

  /*! \brief
    Indirect member selector.

    @satisfies PPL-SPEC-000118

    \return
    A pointer to the element designated by the iterator.
  */
  const Constraint* operator->() const;

  /*! \brief
    Prefix increment operator.

    @satisfies PPL-SPEC-000118

    \return
    A reference to the updated iterator.
  */
  Constraint_System_const_iterator& operator++() &;

  /*! \brief
    Postfix increment operator.

    @satisfies PPL-SPEC-000118

    \return
    The iterator value before the update.
  */
  Constraint_System_const_iterator operator++(int);

  /*! \brief
    Returns <CODE>true</CODE> if and only if
    \p *this and \p y are identical.

    @satisfies PPL-SPEC-000118

    \param y
    The constraint system operand.
    \return
    <CODE>true</CODE> if and only if \p *this and \p y are identical.
  */
  bool operator==(const Constraint_System_const_iterator& y) const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if
    \p *this and \p y are different.

    @satisfies PPL-SPEC-000118

    \param y
    The constraint system operand.
    \return
    <CODE>true</CODE> if and only if \p *this and \p y are different.
  */
  bool operator!=(const Constraint_System_const_iterator& y) const;

private:
  friend class Constraint_System;

  //! The const iterator over the matrix of constraints.
  Linear_System<Constraint>::const_iterator i;

  //! A const pointer to the matrix of constraints.
  const Linear_System<Constraint>* csp;

  //! Constructor.
  /* @satisfies PPL-SPEC-000118 */
  Constraint_System_const_iterator(const Linear_System<Constraint>::const_iterator& iter,
                                   const Constraint_System& cs);

  /*! \brief
    Advances past stored tautologies to the next exposed row or end.

    Require a valid borrowed position in an unchanged owner. This only
    filters individual tautologies; it does not remove redundant rows or
    prove consistency of their conjunction.
  */
  void skip_forward();
};

namespace Parma_Polyhedra_Library {

namespace Implementation {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Helper returning number of constraints in system.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/* @satisfies PPL-SPEC-000117 */
dimension_type
num_constraints(const Constraint_System& cs);

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

// Constraint_System_inlines.hh is not included here on purpose.

#endif // !defined(PPL_CONSTRAINT_SYSTEM_DEFS_HH)

/* Linear_System class declaration.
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

#ifndef PPL_LINEAR_SYSTEM_DEFS_HH
#define PPL_LINEAR_SYSTEM_DEFS_HH 1

#include "Linear_System_types.hh"

#include "Swapping_Vector_defs.hh"
#include "globals_defs.hh"
#include "Variable_defs.hh"
#include "Variables_Set_defs.hh"

#include "Polyhedron_types.hh"
#include "Bit_Row_types.hh"
#include "Bit_Matrix_types.hh"
#include "Generator_System_types.hh"
#include "Topology_types.hh"

#include <type_traits>

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Common internal row storage for constraint and generator systems.

  \ingroup PPL_CXX_interface
  An object of this class represents either a constraint system
  or a generator system. Each Linear_System object can be viewed
  as a finite sequence of Row objects,
  where each Row implements a constraint or a generator.
  Linear systems are characterized by the matrix of coefficients,
  also encoding the number, size and capacity of Row objects,
  as well as a few additional information, including:
   - the topological kind of (all) the rows;
   - an indication of whether or not some of the rows in the Linear_System
     are <EM>pending</EM>, meaning that they still have to undergo
     an (unspecified) elaboration; if there are pending rows, then these
     form a proper suffix of the overall sequence of rows;
   - a Boolean flag that, when <CODE>true</CODE>, ensures that the
     non-pending prefix of the sequence of rows is sorted.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000401
    @satisfies PPL-SPEC-000404 */
template <typename Row>
class Parma_Polyhedra_Library::Linear_System {
public:

  // NOTE: iterator is actually a const_iterator.
  typedef typename Swapping_Vector<Row>::const_iterator iterator;
  typedef typename Swapping_Vector<Row>::const_iterator const_iterator;

  /*! \brief
    Builds an empty linear system with specified topology.

    Rows size and capacity are initialized to \f$0\f$.
  */
  /*!
    @satisfies PPL-SPEC-000402 */
  Linear_System(Topology topol, Representation r);

  /*! \brief
    Builds a row-empty system with the supplied dimension and metadata.

    No zero rows are manufactured. There are no pending rows, and the empty
    processed prefix is certified sorted. The dimension need not be zero.
    @satisfies PPL-SPEC-000402
  */
  Linear_System(Topology topol, dimension_type space_dim, Representation r);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    A tag class.

    \ingroup PPL_CXX_interface
    Tag class to differentiate the Linear_System copy constructor that
    copies pending rows as pending from the one that transforms
    pending rows into non-pending ones.
  */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  /*!
    @satisfies PPL-SPEC-000403 */
  struct With_Pending {
  };

  /*! \brief
    Copy constructor: pending rows are transformed into non-pending ones.

    @satisfies PPL-SPEC-000403
  */
  Linear_System(const Linear_System& y);

  /*! \brief
    Copy constructor with specified representation.

    Pending rows are transformed into non-pending ones.

    @satisfies PPL-SPEC-000403
  */
  Linear_System(const Linear_System& y, Representation r);

  /*! \brief
    Full copy constructor: pending rows are copied as pending.

    @satisfies PPL-SPEC-000403
  */
  Linear_System(const Linear_System& y, With_Pending);

  /*! \brief
    Full copy constructor: pending rows are copied as pending.

    @satisfies PPL-SPEC-000403
  */
  Linear_System(const Linear_System& y, Representation r, With_Pending);

  /*! \brief
    Assignment operator: pending rows are transformed into non-pending ones.

    @satisfies PPL-SPEC-000404
  */
  Linear_System& operator=(const Linear_System& y);

  /*! \brief
    Full assignment operator: pending rows are copied as pending.

    @satisfies PPL-SPEC-000404
  */
  void assign_with_pending(const Linear_System& y);

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000404
  */
  void m_swap(Linear_System& y);

  /*! \brief
    Returns the current representation of *this.

    @satisfies PPL-SPEC-000405
  */
  Representation representation() const;

  /*! \brief
    Converts *this to the specified representation.

    @satisfies PPL-SPEC-000405
  */
  void set_representation(Representation r);

  /*! \brief
    Returns the maximum space dimension a Linear_System can handle.

    @satisfies PPL-SPEC-000406
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns the space dimension of the rows in the system.

    The computation of the space dimension correctly ignores
    the column encoding the inhomogeneous terms of constraint
    (resp., the divisors of generators);
    if the system topology is <CODE>NOT_NECESSARILY_CLOSED</CODE>,
    also the column of the \f$\epsilon\f$-dimension coefficients
    will be ignored.
  */
  /*!
    @satisfies PPL-SPEC-000406 */
  dimension_type space_dimension() const;

  /*! \brief
    Sets the space dimension of the rows in the system to \p space_dim .

    @satisfies PPL-SPEC-000414
  */
  void set_space_dimension(dimension_type space_dim);

  /*! \brief
    Makes the system shrink by removing its \p n trailing rows.

    @satisfies PPL-SPEC-000412
  */
  void remove_trailing_rows(dimension_type n);

  /*! \brief
    Removes the selected row while preserving survivors' pending status.

    Require i < num_rows(). With keep_sorted and a certified processed row,
    shift survivors to preserve order in linear time. Otherwise use
    constant-time swaps within the status groups and clear the certificate
    when a processed row is removed. Removing a processed row decreases the
    pending boundary. The _no_ok form omits the final invariant assertion
    for internal use.
    @satisfies PPL-SPEC-000412
  */
  void remove_row(dimension_type i, bool keep_sorted = false);

  /*! \brief
    Makes the system shrink by removing the rows in [first,last).

    All rows in the range must have the same pending or non-pending status.

    When \p keep_sorted is \p true and the system is sorted, sortedness will
    be preserved, but this method costs O(num_rows()).

    Otherwise, this method just swaps the rows with the last ones and then
    removes them, so it costs O(last - first).
  */
  /*!
    @satisfies PPL-SPEC-000412 */
  void remove_rows(dimension_type first, dimension_type last,
                  bool keep_sorted = false);

  /*! \brief
    Removes the specified rows.

    The row ordering of remaining rows is preserved.

    \param indexes
    specifies a list of row indexes.
    It must be sorted.
  */
  /*!
    @satisfies PPL-SPEC-000413 */
  void remove_rows(const std::vector<dimension_type>& indexes);

  /*! \brief
    Removes all the specified dimensions from the system.

    The space dimension of the variable with the highest space
    dimension in \p vars must be at most the space dimension
    of \p this.
  */
  /*!
    @satisfies PPL-SPEC-000414 */
  void remove_space_dimensions(const Variables_Set& vars);

  /*! \brief
    Inserts n zero coordinate columns before v in every row.

    Require v.id() <= space_dimension() and a representable resulting
    dimension. Hidden fields and existing coordinate order are preserved.
    This is a row-layout transformation, not an existential projection.

    @satisfies PPL-SPEC-000415
  */
  void shift_space_dimensions(Variable v, dimension_type n);

  //! Permutes the space dimensions of the matrix.
  /*
    \param cycle
    A vector representing a cycle of the permutation according to which the
    space dimensions must be rearranged.

    The \p cycle vector represents a cycle of a permutation of space
    dimensions.
    For example, the permutation
    \f$ \{ x_1 \mapsto x_2, x_2 \mapsto x_3, x_3 \mapsto x_1 \}\f$ can be
    represented by the vector containing \f$ x_1, x_2, x_3 \f$.
  */
  /*!
    @satisfies PPL-SPEC-000415 */
  void permute_space_dimensions(const std::vector<Variable>& cycle);

  /*! \brief
    Swaps the coefficients of the variables \p v1 and \p v2 .

    @satisfies PPL-SPEC-000415
  */
  void swap_space_dimensions(Variable v1, Variable v2);

  //! \name Subscript operators
  //@{
  /*! \brief
    Returns a const reference to the \p k-th row of the system.

    @satisfies PPL-SPEC-000406
  */
  const Row& operator[](dimension_type k) const &;

  /*! @satisfies PPL-SPEC-000406 Requires a live lvalue owner for the borrowed result. */
  const Row& operator[](dimension_type k) const && = delete;
  //@} // Subscript operators

  /*!
    @satisfies PPL-SPEC-000406 */
  iterator begin() &;

  /*! @satisfies PPL-SPEC-000406 Requires a live lvalue owner for the borrowed result. */
  iterator begin() && = delete;
  /*!
    @satisfies PPL-SPEC-000406 */
  iterator end() &;

  /*! @satisfies PPL-SPEC-000406 Requires a live lvalue owner for the borrowed result. */
  iterator end() && = delete;
  /*!
    @satisfies PPL-SPEC-000406 */
  const_iterator begin() const &;

  /*! @satisfies PPL-SPEC-000406 Requires a live lvalue owner for the borrowed result. */
  const_iterator begin() const && = delete;
  /*!
    @satisfies PPL-SPEC-000406 */
  const_iterator end() const &;

  /*! @satisfies PPL-SPEC-000406 Requires a live lvalue owner for the borrowed result. */
  const_iterator end() const && = delete;

  /*!
    @satisfies PPL-SPEC-000406 */
  bool has_no_rows() const;
  /*!
    @satisfies PPL-SPEC-000406 */
  dimension_type num_rows() const;

  /*! \brief
    Strongly normalizes every row, including pending rows.

    Retain dimension, topology, storage and the pending boundary. Set the
    sorted certificate only for at most one row; otherwise clear it because
    normalization can change row order.

    @satisfies PPL-SPEC-000418
  */
  void strong_normalize();

  /*! \brief
    Applies each row kind's sign convention, including to pending rows.

    Retain dimension, topology, storage and the pending boundary. Set the
    sorted certificate only for at most one row; otherwise clear it.

    @satisfies PPL-SPEC-000418
  */
  void sign_normalize();

  //! \name Accessors
  //@{
  /*! \brief
    Returns the system topology.

    @satisfies PPL-SPEC-000416
  */
  Topology topology() const;

  /*! \brief
    Returns the value of the sortedness flag.

    @satisfies PPL-SPEC-000408
  */
  bool is_sorted() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if
    the system topology is <CODE>NECESSARILY_CLOSED</CODE>.
  */
  /*!
    @satisfies PPL-SPEC-000416 */
  bool is_necessarily_closed() const;

  /*! \brief
    Returns the number of rows in the system
    that represent either lines or equalities.
  */
  /*!
    @satisfies PPL-SPEC-000406 */
  dimension_type num_lines_or_equalities() const;

  /*! \brief
    Returns the index of the first pending row.

    @satisfies PPL-SPEC-000407
  */
  dimension_type first_pending_row() const;

  /*! \brief
    Returns the number of rows that are in the pending part of the system.

    @satisfies PPL-SPEC-000407
  */
  dimension_type num_pending_rows() const;
  //@} // Accessors

  /*! \brief
    Tests nondecreasing order of the processed prefix, allowing duplicates.

    Ignore the pending suffix and the stored certificate. Prefixes of length
    zero or one are sorted.
    @satisfies PPL-SPEC-000408
  */
  bool check_sorted() const;

  /*! \brief
    Converts the common row layout to the selected topology.

    Preserve public dimension and ordinary coefficients. Entering NNC layout
    adds a zero epsilon coefficient; entering closed layout discards
    epsilon. This changes the geometric interpretation of strict constraints
    and closure points; it is not a topological-closure operator. Require
    valid resulting row kinds.

    @satisfies PPL-SPEC-000416
  */
  void set_topology(Topology t);

  /*! \brief
    Sets the system topology to <CODE>NECESSARILY_CLOSED</CODE>.

    @satisfies PPL-SPEC-000416
  */
  void set_necessarily_closed();

  /*! \brief
    Sets the system topology to <CODE>NOT_NECESSARILY_CLOSED</CODE>.

    @satisfies PPL-SPEC-000416
  */
  void set_not_necessarily_closed();

  /*! \brief
    Marks the epsilon dimension as a standard dimension.

    The system shall have NNC topology. Its topology is changed to
    <CODE>NECESSARILY_CLOSED</CODE>, and its public space dimension is
    increased by 1. Stored coefficients are preserved; the epsilon
    coefficient becomes the coefficient of the final ordinary coordinate.
  */
  /*!
    @satisfies PPL-SPEC-000417 */
  void mark_as_necessarily_closed();

  /*! \brief
    Marks the last dimension as the epsilon dimension.

    The system shall have closed topology and positive public space
    dimension, with coefficients suitable for epsilon-bearing rows. Its
    topology is changed to <CODE>NOT_NECESSARILY_CLOSED</CODE>, and its
    public space dimension is decreased by 1. Stored coefficients are
    preserved; the final ordinary coefficient becomes the epsilon coefficient.
  */
  /*!
    @satisfies PPL-SPEC-000417 */
  void mark_as_not_necessarily_closed();

  /*! \brief
    Makes all retained rows processed without moving them.

    If sorted is true, the complete entry sequence must already be sorted;
    otherwise clear that certificate before changing the boundary.

    @satisfies PPL-SPEC-000407
  */
  void unset_pending_rows();

  /*! \brief
    Sets the processed/pending boundary without rearranging rows.

    Require i <= num_rows(). A true ordering certificate must remain valid
    for the resulting processed prefix; clear it beforehand if that cannot
    be established.

    @satisfies PPL-SPEC-000407
  */
  void set_index_first_pending_row(dimension_type i);

  /*! \brief
    Sets the certificate for ordering of the processed prefix.

    Setting true requires an already nondecreasing prefix; this call does
    not sort or remove duplicates. False makes no claim about actual order.
    Pending rows do not participate.

    @satisfies PPL-SPEC-000408
  */
  void set_sorted(bool b);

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
  */
  /*!
    @satisfies PPL-SPEC-000429 */
  void add_universe_rows_and_space_dimensions(dimension_type n);

  /*! \brief
    Adds a copy of \p r to the system,
    automatically resizing the system or the row's copy, if needed.
  */
  /*!
    @satisfies PPL-SPEC-000409 */
  void insert(const Row& r);

  /*! \brief
    Adds a copy of the given row to the pending part of the system,
    automatically resizing the system or the row, if needed.
  */
  /*!
    @satisfies PPL-SPEC-000410 */
  void insert_pending(const Row& r);

  /*! \brief
    Adds \p r to the system, stealing its contents and
    automatically resizing the system or the row, if needed.
  */
  /*!
    @satisfies PPL-SPEC-000409 */
  void insert(Row& r, Recycle_Input);

  /*! \brief
    Adds the given row to the pending part of the system, stealing its
    contents and automatically resizing the system or the row, if needed.
  */
  /*!
    @satisfies PPL-SPEC-000410 */
  void insert_pending(Row& r, Recycle_Input);

  /*! \brief
    Adds to \p *this a copy of  the rows of \p y.

    It is assumed that \p *this has no pending rows.
  */
  /*!
    @satisfies PPL-SPEC-000411 */
  void insert(const Linear_System& y);

  /*! \brief
    Adds a copy of the rows of \p r to the pending part of \c *this.

    @satisfies PPL-SPEC-000411
  */
  void insert_pending(const Linear_System& r);

  /*! \brief
    Adds the rows of \p r to \c *this, stealing them from \p r.

    It is assumed that \p *this has no pending rows.
  */
  /*!
    @satisfies PPL-SPEC-000411 */
  void insert(Linear_System& r, Recycle_Input);

  /*! \brief
    Transfers every source row into the pending suffix, then clears the
    source.

    Require equal dimensions, matching row topology and a distinct source.
    Preserve entry row order and receiver prefix/certificate, converting
    transferred storage to the receiver representation. Clear r to dimension
    zero while retaining its topology and representation.

    @satisfies PPL-SPEC-000411
  */
  void insert_pending(Linear_System& r, Recycle_Input);

  /*! \brief
    Transfers a nonempty compatible source, preparing storage before consuming
    any row. Participating row types provide a nonthrowing ownership transfer.

    \param r
    The nonempty compatible source whose owned rows are transferred.

    Require distinct owners, matching dimensions and topology. Preserve entry
    row order, receiver pending boundary and sorted certificate; clear the source
    to dimension zero while retaining topology and representation.

    @satisfies PPL-SPEC-000411
  */
#if defined(__GNUC__) || defined(__clang__)
  __attribute__((visibility("hidden")))
#endif
  void insert_pending_consume(Linear_System& r)
    requires std::is_nothrow_constructible_v<
               Row, Row&, const Container_Transfer_Tag&>;

  /*! \brief
    Integrates a nonempty compatible source using prepared ownership transfers.

    \param r
    The nonempty compatible source whose owned rows are transferred.

    Require no receiver pending rows and the same source conditions as the
    pending transfer overload. Preserve the ordinary insertion certificate rule.

    @satisfies PPL-SPEC-000411
  */
#if defined(__GNUC__) || defined(__clang__)
  __attribute__((visibility("hidden")))
#endif
  void insert_consume(Linear_System& r)
    requires std::is_nothrow_constructible_v<
               Row, Row&, const Container_Transfer_Tag&>;


  /*! \brief
    Sorts the non-pending rows (in growing order) and eliminates
    duplicated ones.
  */
  /*!
    @satisfies PPL-SPEC-000419 */
  void sort_rows();

  /*! \brief
    Sorts and deduplicates the half-open row window [first_row,last_row).

    Require a valid window wholly within one pending-status class. Retain
    outside rows and adjust the pending boundary for removed duplicates.
    This window operation does not establish that an unrelated processed
    prefix is sorted. Equality for deduplication is Row::is_equal_to, not
    geometric redundancy.
    @satisfies PPL-SPEC-000419
  */
  void sort_rows(dimension_type first_row, dimension_type last_row);

  /*! \brief
    Merges two sorted row sequences, coalescing matching entries across
    them.

    Require matching topology, no pending rows, sorted input sequences and a
    receiver dimension at least that of y. Zero-extend source copies and
    retain receiver storage. Inputs must already be duplicate-free if the
    result must be duplicate-free: merging does not deduplicate repeats
    within one input. Distinct sources are preserved; self-merge preserves
    the row sequence.
    @satisfies PPL-SPEC-000421
  */
  void merge_rows_assign(const Linear_System& y);

  /*! \brief
    Sorts the pending rows and eliminates those that also occur
    in the non-pending part of the system.
  */
  /*!
    @satisfies PPL-SPEC-000420 */
  void sort_pending_and_remove_duplicates();

  /*! \brief
    Sorts the system, removing duplicates, keeping the saturation
    matrix consistent.

    \param sat
    Bit matrix with rows corresponding to the rows of \p *this.
  */
  /*!
    @satisfies PPL-SPEC-000428 */
  void sort_and_remove_with_sat(Bit_Matrix& sat);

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
    the right-most space dimensions.
  */
  /*!
    @satisfies PPL-SPEC-000425 */
  dimension_type gauss(dimension_type n_lines_or_equalities);

  /*! \brief
    Back-substitutes the coefficients to reduce
    the complexity of the system.

    Takes an upper triangular system having \p n_lines_or_equalities rows.
    For each row, starting from the one having the minimum number of
    coefficients different from zero, computes the expression of an element
    as a function of the remaining ones and then substitutes this expression
    in all the other rows.
  */
  /*!
    @satisfies PPL-SPEC-000426
    @satisfies PPL-SPEC-000427
  */
  void back_substitute(dimension_type n_lines_or_equalities);

  /*! \brief
    Applies Gaussian elimination and back-substitution so as to
    simplify the linear system.
  */
  /*!
    @satisfies PPL-SPEC-000427 */
  void simplify();

  /*! \brief
    Drops all rows and resets dimension and the pending boundary to zero.

    Retain topology and storage representation; certify the empty processed
    prefix as sorted.

    @satisfies PPL-SPEC-000424
  */
  void clear();

  PPL_OUTPUT_DECLARATIONS

  /*! @fn void ascii_dump(std::ostream& s) const
      @satisfies PPL-SPEC-000423 Writes common metadata and ordered row encodings.
  */

  /*! @fn void ascii_dump() const
      @satisfies PPL-SPEC-000423 Writes the reloadable system to standard error.
  */

  /*! @fn void print() const
      @satisfies PPL-SPEC-000423 Writes the ASCII system representation.
  */

  /*! \brief
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly.
    Returns <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.

    Reads into a Linear_System object the information produced by the
    output of ascii_dump(std::ostream&) const.  The specialized methods
    provided by Constraint_System and Generator_System take care of
    properly reading the contents of the system.
  */
  /*!
    @satisfies PPL-SPEC-000423 */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-000424
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000424
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    The vector that contains the rows.

    \note This is public for convenience. Clients that modify if must preserve
    the class invariant.
  */
  /*!
    @satisfies PPL-SPEC-000401 */
  Swapping_Vector<Row> rows;

  /*! \brief
    Checks common row metadata, pending bounds and the ordering certificate.

    Inspect each row's representation, public dimension and topology; ensure
    the pending boundary is in range and a claimed sorted prefix is actually
    ordered. This does not invoke every row's numerical validity check or
    prove geometric consistency/redundancy.

    @satisfies PPL-SPEC-000424
  */
  bool OK() const;

private:
  /*! \brief Eliminates a nonempty sparse equality/line prefix.

    Requires the same valid row grouping and no-pending state as gauss(),
    with sparse representation and a positive prefix size.
    Rightmost stored coefficients select the same pivot columns and row order as
    the column scan. Sortedness and augmented rank follow gauss().

    @satisfies PPL-SPEC-001649
  */
  dimension_type gauss_sparse(dimension_type n_lines_or_equalities);

  /*! \brief
    Removes the selected row while preserving survivors' pending status.

    Require i < num_rows(). With keep_sorted and a certified processed row,
    shift survivors to preserve order in linear time. Otherwise use
    constant-time swaps within the status groups and clear the certificate
    when a processed row is removed. Removing a processed row decreases the
    pending boundary. The _no_ok form omits the final invariant assertion
    for internal use.
  @satisfies PPL-SPEC-000412
  */
  void remove_row_no_ok(dimension_type i, bool keep_sorted = false);

  /*! \brief
    Adds \p r to the pending part of the system, stealing its contents and
    automatically resizing the system or the row, if needed.

    This method is for internal use, it does *not* assert OK() at the end,
    so it can be used for invalid systems.
  @satisfies PPL-SPEC-000410
  */
  void insert_pending_no_ok(Row& r, Recycle_Input);

  /*! \brief
    Adds \p r to the system, stealing its contents and
    automatically resizing the system or the row, if needed.

    This method is for internal use, it does *not* assert OK() at the end,
    so it can be used for invalid systems.
  @satisfies PPL-SPEC-000409
  */
  void insert_no_ok(Row& r, Recycle_Input);

  /*! \brief
    Sets the space dimension of the rows in the system to \p space_dim .

    This method is for internal use, it does *not* assert OK() at the end,
    so it can be used for invalid systems.
  @satisfies PPL-SPEC-000414
  */
  void set_space_dimension_no_ok(dimension_type space_dim);

  /*! \brief
    Swaps the [first,last) row interval with the [first + offset, last +
    offset) interval.

    These intervals may not be disjunct.

    Sorting of these intervals is *not* preserved.

    Either both intervals contain only not-pending rows, or they both
    contain pending rows.
  @satisfies PPL-SPEC-000419
  */
  void swap_row_intervals(dimension_type first, dimension_type last,
                          dimension_type offset);

  /*! \brief
    The space dimension of each row.

    All rows must have this number of space dimensions.
  */
  dimension_type space_dimension_;

  /*! \brief
    The topological kind of the rows in the system.

    All rows must have this topology.
  */
  Topology row_topology;

  //! The index of the first pending row.
  dimension_type index_first_pending;

  /*! \brief
    <CODE>true</CODE> if rows are sorted in the ascending order as defined by
    <CODE>bool compare(const Row&, const Row&)</CODE>.
    If <CODE>false</CODE> may not be sorted.
  */
  bool sorted;

  Representation representation_;

  /*!
    \brief Ordering predicate (used when implementing the sort algorithm).

    @satisfies PPL-SPEC-000419
    @satisfies PPL-SPEC-000420
  */
  struct Row_Less_Than {
    //! Tests strict row order through compare(x, y), independently of geometry.
    bool operator()(const Row& x, const Row& y) const;
  };

  /*!
    \brief Comparison predicate (used when implementing the unique algorithm).

    @satisfies PPL-SPEC-000419
    @satisfies PPL-SPEC-000420
  */
  struct Unique_Compare {
    Unique_Compare(const Swapping_Vector<Row>& cont,
                   dimension_type base = dimension_type{0});

    /*! \brief Tests row equality at two positions relative to base_index.

      The borrowed container must outlive this predicate, and both translated
      indices must be in range. Delegate to Row::is_equal_to; do not infer
      equality merely from equality under the sorting comparison.
    */
    bool operator()(dimension_type i, dimension_type j) const;

    const Swapping_Vector<Row>& container;
    const dimension_type base_index;
  };

  friend class Polyhedron;
  friend class Generator_System;
};

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps \p x with \p y.

  \relates Linear_System
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename Row>
void swap(Parma_Polyhedra_Library::Linear_System<Row>& x,
          Parma_Polyhedra_Library::Linear_System<Row>& y);

} // namespace std

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are identical.

  \relates Linear_System
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000422
  Inequality expressions negate this comparison through C++20 rewriting.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare equal; \c false otherwise.
*/
template <typename Row>
bool operator==(const Linear_System<Row>& x, const Linear_System<Row>& y);

} // namespace Parma_Polyhedra_Library

#include "Linear_System_inlines.hh"
#include "Linear_System_templates.hh"

#endif // !defined(PPL_LINEAR_SYSTEM_DEFS_HH)

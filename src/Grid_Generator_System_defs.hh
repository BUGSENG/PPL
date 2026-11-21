/* Grid_Generator_System class declaration.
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

#ifndef PPL_GRID_GENERATOR_SYSTEM_DEFS_HH
#define PPL_GRID_GENERATOR_SYSTEM_DEFS_HH 1

#include "Grid_Generator_System_types.hh"

#include "Linear_System_defs.hh"
#include "Grid_Generator_defs.hh"
#include "Variables_Set_types.hh"
#include "Polyhedron_types.hh"
#include <iosfwd>
#include <cstddef>

namespace Parma_Polyhedra_Library {

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::Grid_Generator_System
  Writes <CODE>false</CODE> if \p gs is empty.  Otherwise, writes on
  \p s the generators of \p gs, all in one row and separated by ", ".

  @satisfies PPL-SPEC-000234

  \param s
  The stream to which the representation is written.
  \param gs
  The grid-generator system operand.
  \return
  The output stream, after insertion.
*/
std::ostream& operator<<(std::ostream& s, const Grid_Generator_System& gs);

} // namespace IO_Operators

/*! \brief
  Swaps \p x with \p y.

  \relates Grid_Generator_System
  @satisfies PPL-SPEC-000236

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
void swap(Grid_Generator_System& x, Grid_Generator_System& y) noexcept;

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are identical.

  \relates Grid_Generator_System
  @satisfies PPL-SPEC-000236

  \param x
  The grid-generator system operand.
  \param y
  The grid-generator system operand.
  \return
  <CODE>true</CODE> if and only if \p x and \p y are identical.
*/
bool operator==(const Grid_Generator_System& x,
                const Grid_Generator_System& y);

} // namespace Parma_Polyhedra_Library

/*! \brief
  A system of grid generators.

  \ingroup PPL_CXX_interface
    An object of the class Grid_Generator_System is a system of
    grid generators, i.e., a multiset of objects of the class
    Grid_Generator (lines, parameters and points).
    When inserting generators in a system, space dimensions are
    automatically adjusted so that all the generators in the system
    are defined on the same vector space.
    A system of grid generators which is meant to define a non-empty
    grid must include at least one point: the reason is that
    lines and parameters need a supporting point
    (lines only specify directions while parameters only
    specify direction and distance.

    \par
     In all the examples it is assumed that variables
    <CODE>x</CODE> and <CODE>y</CODE> are defined as follows:
    \code
  Variable x(0);
  Variable y(1);
    \endcode

    \par Example 1
    The following code defines the line having the same direction
    as the \f$x\f$ axis (i.e., the first Cartesian axis)
    in \f$\Rset^2\f$:
    \code
  Grid_Generator_System gs;
  gs.insert(grid_line(x + 0*y));
    \endcode
    As said above, this system of generators corresponds to
    an empty grid, because the line has no supporting point.
    To define a system of generators that does correspond to
    the \f$x\f$ axis, we can add the following code which
    inserts the origin of the space as a point:
    \code
  gs.insert(grid_point(0*x + 0*y));
    \endcode
    Since space dimensions are automatically adjusted, the following
    code obtains the same effect:
    \code
  gs.insert(grid_point(0*x));
    \endcode
    In contrast, if we had added the following code, we would have
    defined a line parallel to the \f$x\f$ axis through
    the point \f$(0, 1)^\transpose \in \Rset^2\f$.
    \code
  gs.insert(grid_point(0*x + 1*y));
    \endcode

    \par Example 2
    The following code builds a system of generators corresponding
    to the grid consisting of all the integral points on the \f$x\f$ axes;
    that is, all points satisfying the congruence relation
    \f[
      \bigl\{\,
        (x, 0)^\transpose \in \Rset^2
      \bigm|
        x \pmod{1}\ 0
      \,\bigr\},
    \f]
    \code
  Grid_Generator_System gs;
  gs.insert(parameter(x + 0*y));
  gs.insert(grid_point(0*x + 0*y));
    \endcode

    \par Example 3
    The following code builds a system of generators having three points
    corresponding to a non-relational grid consisting of all points
    whose coordinates are integer multiple of 3.
    \code
  Grid_Generator_System gs;
  gs.insert(grid_point(0*x + 0*y));
  gs.insert(grid_point(0*x + 3*y));
  gs.insert(grid_point(3*x + 0*y));
    \endcode

    \par Example 4
    By using parameters instead of two of the points we
    can define the same grid as that defined in the previous example.
    Note that there has to be at least one point and, for this purpose,
    any point in the grid could be considered.
    Thus the following code builds two identical grids from the
    grid generator systems \p gs and \p gs1.
    \code
  Grid_Generator_System gs;
  gs.insert(grid_point(0*x + 0*y));
  gs.insert(parameter(0*x + 3*y));
  gs.insert(parameter(3*x + 0*y));
  Grid_Generator_System gs1;
  gs1.insert(grid_point(3*x + 3*y));
  gs1.insert(parameter(0*x + 3*y));
  gs1.insert(parameter(3*x + 0*y));
    \endcode

    \par Example 5
    The following code builds a system of generators having one point and
    a parameter corresponding to all the integral points that
    lie on \f$x + y = 2\f$ in \f$\Rset^2\f$
    \code
  Grid_Generator_System gs;
  gs.insert(grid_point(1*x + 1*y));
  gs.insert(parameter(1*x - 1*y));
    \endcode

    \note
    After inserting a multiset of generators in a grid generator system,
    there are no guarantees that an <EM>exact</EM> copy of them
    can be retrieved:
    in general, only an <EM>equivalent</EM> grid generator system
    will be available, where original generators may have been
    reordered, removed (if they are duplicate or redundant), etc.

  @satisfies PPL-SPEC-000235
*/
class Parma_Polyhedra_Library::Grid_Generator_System {
public:
  typedef Grid_Generator row_type;

  static constexpr Representation default_representation = SPARSE;

  /*! \brief
    Default constructor: builds an empty system of generators.

    @satisfies PPL-SPEC-000235

    \param r
    The sparse or dense storage representation to use.
  */
  explicit Grid_Generator_System(Representation r = default_representation);

  /*! \brief
    Builds the singleton system containing only generator \p g.

    @satisfies PPL-SPEC-000235

    \param g
    The source grid generator used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  explicit Grid_Generator_System(const Grid_Generator& g,
                                 Representation r = default_representation);

  /*! \brief
    Builds an empty system of generators of dimension \p dim.

    @satisfies PPL-SPEC-000235

    \param dim
    The dimension of the enclosing vector space.
    \param r
    The sparse or dense storage representation to use.
  */
  explicit Grid_Generator_System(dimension_type dim,
                                 Representation r = default_representation);

  /*! \brief
    Ordinary copy constructor.

    The new Grid_Generator_System will have the same representation as \c
    gs.

    @satisfies PPL-SPEC-000236

    \param gs
    The source grid-generator system used to construct the object.
  */
  Grid_Generator_System(const Grid_Generator_System& gs);

  /*! \brief
    Copy constructor with specified representation.

    @satisfies PPL-SPEC-000236

    \param gs
    The source grid-generator system used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  Grid_Generator_System(const Grid_Generator_System& gs, Representation r);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000236
  */
  ~Grid_Generator_System();

  /*! \brief
    Replaces this system with an independently owned copy of y.

    Preserve the source value and representation, return *this and admit
    self-assignment. Construct the replacement before exchanging ownership,
    so failed copying preserves the target.

    @satisfies PPL-SPEC-000236

    \param y
    The grid-generator system operand.
    \return
    A reference to \p *this after the update.
  */
  Grid_Generator_System& operator=(const Grid_Generator_System& y) &;

  /*! \brief
    Returns the current representation of *this.

    @satisfies PPL-SPEC-000236

    \return
    The current representation of *this.
  */
  Representation representation() const;

  /*! \brief
    Converts coefficient storage to \p r without changing the space
    dimension or the mathematical meaning of the generators.

    @satisfies PPL-SPEC-000236

    \param r
    The sparse or dense storage representation to use.
  */
  void set_representation(Representation r);

  /*! \brief
    Returns the maximum space dimension a Grid_Generator_System can handle.

    @satisfies PPL-SPEC-000238

    \return
    The maximum space dimension a Grid_Generator_System can handle.
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns the dimension of the vector space enclosing \p *this.

    @satisfies PPL-SPEC-000238

    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Removes all the generators from the generator system and sets its
    space dimension to 0.

    @satisfies PPL-SPEC-000238
  */
  void clear();

  /*! \brief
    Inserts into \p *this a copy of the generator \p g, increasing the
    number of space dimensions if needed.

    If \p g is an all-zero parameter then the only action is to ensure
    that the space dimension of \p *this is at least the space
    dimension of \p g.

    @satisfies PPL-SPEC-000237

    \param g
    The grid generator operand.
  */
  void insert(const Grid_Generator& g);

  /*! \brief
    Inserts into \p *this the generator \p g, increasing the number of
    space dimensions if needed.

    Pass <CODE>std::move(g)</CODE> to consume a named source.
    The source remains valid with an unspecified value.

    @satisfies PPL-SPEC-000237

    \param g
    The grid generator operand.
  */
  void insert(Grid_Generator&& g);

  /*! \brief
    Inserts into \p *this the generators in \p gs, increasing the
    number of space dimensions if needed.

    Pass <CODE>std::move(gs)</CODE> to consume a named source.
    Require a source distinct from the receiver; the source is cleared.

    @satisfies PPL-SPEC-000237

    \param gs
    The grid-generator system operand.
  */
  void insert(Grid_Generator_System&& gs);

  //! Initializes the class.
  static void initialize();

  /*! \brief
    Releases the shared dimension-zero system and clears its pointer.

    Require balanced successful initialization and no remaining borrowed
    uses in the owning thread.
  */
  static void finalize();

  /*! \brief
    Returns the singleton system containing only
    Grid_Generator::zero_dim_point().

    @satisfies PPL-SPEC-000235

    \return
    The singleton system containing only Grid_Generator::zero_dim_point().
  */
  static const Grid_Generator_System& zero_dim_univ();

  /*! \brief
    An iterator over a system of grid generators

    \ingroup PPL_CXX_interface
      A const_iterator is used to provide read-only access
      to each generator contained in an object of Grid_Generator_System.

      \par Example
      The following code prints the system of generators
      of the grid <CODE>gr</CODE>:
      \code
    const Grid_Generator_System& ggs = gr.grid_generators();
    for (const auto& grid_generator : ggs) {
      std::cout << grid_generator << std::endl;
    }
      \endcode
      These rows can also be written with
      <CODE>std::ranges::for_each()</CODE> from <CODE>&lt;algorithm&gt;</CODE>:
      \code
    const Grid_Generator_System& ggs = gr.grid_generators();
    std::ranges::for_each(ggs, [](const auto& grid_generator) {
      std::cout << grid_generator << '\n';
    });
      \endcode

      @satisfies PPL-SPEC-000238
  */
  class const_iterator {
  public:
    typedef std::forward_iterator_tag iterator_category;
    typedef Grid_Generator value_type;
    typedef std::ptrdiff_t difference_type;
    typedef const Grid_Generator* pointer;
    typedef const Grid_Generator& reference;
    /*! \brief
      Default constructor.

      @satisfies PPL-SPEC-000238
    */
    const_iterator();

    /*! \brief
      Ordinary copy constructor.

      @satisfies PPL-SPEC-000238

      \param y
      The source value used to initialize this object.
    */
    const_iterator(const const_iterator& y);

    /*! \brief
      Destructor.

      @satisfies PPL-SPEC-000238
    */
    ~const_iterator();

    /*! \brief
      Assignment operator.

      @satisfies PPL-SPEC-000238

      \param y
      The other input value.
      \return
      A reference to \p *this after the update.
    */
    const_iterator& operator=(const const_iterator& y) &;

    /*! \brief
      Dereference operator.

      @satisfies PPL-SPEC-000238

      \return
      The element designated by the iterator.
    */
    const Grid_Generator& operator*() const;

    /*! \brief
      Indirect member selector.

      @satisfies PPL-SPEC-000238

      \return
      A pointer to the element designated by the iterator.
    */
    const Grid_Generator* operator->() const;

    /*! \brief
      Prefix increment operator.

      @satisfies PPL-SPEC-000238

      \return
      A reference to the updated iterator.
    */
    const_iterator& operator++() &;

    /*! \brief
      Postfix increment operator.

      @satisfies PPL-SPEC-000238

      \return
      The iterator value before the update.
    */
    const_iterator operator++(int);

    /*! \brief
      Returns <CODE>true</CODE> if and only if \p *this and \p y are
      identical.

      @satisfies PPL-SPEC-000238

      \param y
      The other input value.
      \return
      <CODE>true</CODE> if and only if \p *this and \p y are identical.
    */
    bool operator==(const const_iterator& y) const;

    /*! \brief
      Returns <CODE>true</CODE> if and only if \p *this and \p y are
      different.

      @satisfies PPL-SPEC-000238

      \param y
      The other input value.
      \return
      <CODE>true</CODE> if and only if \p *this and \p y are different.
    */
    bool operator!=(const const_iterator& y) const;

  private:
    friend class Grid_Generator_System;

    Linear_System<Grid_Generator>::const_iterator i;

    //! Copy constructor from Linear_System< Grid_Generator>::const_iterator.
    /* @satisfies PPL-SPEC-000238 */
    const_iterator(const Linear_System<Grid_Generator>::const_iterator& y);
  };

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this has no generators.

    @satisfies PPL-SPEC-000238

    \return
    <CODE>true</CODE> if and only if \p *this has no generators.
  */
  bool empty() const;

  /*! \brief
    Returns the const_iterator pointing to the first generator, if \p
    *this is not empty; otherwise, returns the past-the-end
    const_iterator.

    @satisfies PPL-SPEC-000238

    \return
    The const_iterator pointing to the first generator, if \p *this is not
    empty; otherwise, returns the past-the-end const_iterator.
  */
  const_iterator begin() const;

  /*! \brief
    Returns the past-the-end const_iterator.

    @satisfies PPL-SPEC-000238

    \return
    The past-the-end const_iterator.
  */
  const_iterator end() const;

  /*! \brief
    Returns the number of rows (generators) in the system.

    @satisfies PPL-SPEC-000238

    \return
    The number of rows (generators) in the system.
  */
  dimension_type num_rows() const;

  /*! \brief
    Returns the number of parameters in the system.

    @satisfies PPL-SPEC-000238

    \return
    The number of parameters in the system.
  */
  dimension_type num_parameters() const;

  /*! \brief
    Returns the number of lines in the system.

    @satisfies PPL-SPEC-000238

    \return
    The number of lines in the system.
  */
  dimension_type num_lines() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this contains one or
    more points.

    @satisfies PPL-SPEC-000238

    \return
    <CODE>true</CODE> if and only if \p *this contains one or more points.
  */
  bool has_points() const;

  /*! \brief
    Returns <CODE>true</CODE> if \p *this is identical to \p y.

    @satisfies PPL-SPEC-000236

    \param y
    The grid-generator system operand.
    \return
    <CODE>true</CODE> if \p *this is identical to \p y.
  */
  bool is_equal_to(const Grid_Generator_System& y) const;

  /*! \brief
    Checks closed topology, the unset sorted certificate and common row
    metadata.

    Delegate dimensions, representation and pending boundary checks to
    Linear_System. This does not call every Grid_Generator::OK() or
    establish supporting-point presence or geometric nonemptiness.

    @satisfies PPL-SPEC-000239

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

    @satisfies PPL-SPEC-000240

    \param s
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-000239

    \return
    The total size in bytes of the memory occupied by \p *this.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000239

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000236

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Grid_Generator_System& y) noexcept;

private:
  // Consume a distinct empty source without preparing row storage.
  /*! @satisfies PPL-SPEC-000237 */
  void insert_empty(Grid_Generator_System& source);

  // Transfer a nonempty, distinct source after public dispatch.
  /*! @satisfies PPL-SPEC-000237 */
  void insert_nonempty(Grid_Generator_System& source);

  // Retain the established consuming implementations and ABI entry points.
  void insert(Grid_Generator& g, Recycle_Input);
  void insert(Grid_Generator_System& gs, Recycle_Input);

  //! Returns a constant reference to the \p k- th generator of the system.
  /* @satisfies PPL-SPEC-000406 */
  const Grid_Generator& operator[](dimension_type k) const;

  /*! \brief
    Assigns to a given variable an affine expression.

    \param v
    The variable to which the affine transformation is assigned;

    \param expr
    The numerator of the affine transformation:
    \f$\sum_{i = 0}^{n - 1} a_i x_i + b\f$;

    \param denominator
    The denominator of the affine transformation;

    We allow affine transformations (see the Section \ref
    rational_grid_operations)to have rational
    coefficients. Since the coefficients of linear expressions are
    integers we also provide an integer \p denominator that will
    be used as denominator of the affine transformation.  The
    denominator is required to be a positive integer and its
    default value is 1.

    The affine transformation assigns to every variable \p v, in every
    column, the follow expression:
    \f[
      \frac{\sum_{i = 0}^{n - 1} a_i x_i + b}
           {\mathrm{denominator}}.
    \f]

    \p expr is a constant parameter and unaltered by this computation.
  */
  void affine_image(Variable v,
                    const Linear_Expression& expr,
                    Coefficient_traits::const_reference denominator);

  //! Sets the sortedness flag of the system to \p b.
  /* @satisfies PPL-SPEC-000408 */
  void set_sorted(bool b);

  /*! \brief
    Extends the system and appends one line for each new coordinate.

    Require a positive admitted dimension increase. Zero-extend old
    generators and use coordinate unit directions for the added rows. These
    directions make the new coordinates free only when a supporting point
    already exists; they do not make a direction-only system nonempty.
  */
  void add_universe_rows_and_columns(dimension_type dims);

  //! Resizes the system to the specified space dimension.
  void set_space_dimension(dimension_type space_dim);

  /*! \brief
    Removes all the specified dimensions from the generator system.

    The space dimension of the variable with the highest space
    dimension in \p vars must be at most the space dimension
    of \p this.
  */
  void remove_space_dimensions(const Variables_Set& vars);

  //! Sets the index to indicate that the system has no pending rows.
  /* @satisfies PPL-SPEC-000407 */
  void unset_pending_rows();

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

  //! Makes the system shrink by removing its \p n trailing rows.
  /* @satisfies PPL-SPEC-000412 */
  void remove_trailing_rows(dimension_type n);

  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Implements the named descriptor/container contribution to
      grid-generator insertion, zero steps and ownership transfer.
    \param g Source descriptor or row system.
    @satisfies PPL-SPEC-000237
  */
  #endif
  /* @satisfies PPL-SPEC-000237 */
  void insert_verbatim(const Grid_Generator& g);

  //! Returns the system topology.
  /* @satisfies PPL-SPEC-000416 */
  Topology topology() const;

  //! Returns the index of the first pending row.
  /* @satisfies PPL-SPEC-000407 */
  dimension_type first_pending_row() const;

  Linear_System<Grid_Generator> sys;

  /*! \brief
    Holds (between class initialization and finalization) a pointer to
    the singleton system containing only Grid_Generator::zero_dim_point().
  */
  static PPL_TLS const Grid_Generator_System* zero_dim_univ_p;

  friend bool
  operator==(const Grid_Generator_System& x, const Grid_Generator_System& y);

  /*! \brief
    Removes all the invalid lines and parameters.

    The invalid lines and parameters are those with all
    the homogeneous terms set to zero.
  */
  void remove_invalid_lines_and_parameters();

  friend class Polyhedron;
  friend class Grid;
};

// Grid_Generator_System_inlines.hh is not included here on purpose.

#endif // !defined(PPL_GRID_GENERATOR_SYSTEM_DEFS_HH)

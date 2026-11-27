/* MIP_Problem class declaration.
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

#ifndef PPL_MIP_PROBLEM_DEFS_HH
#define PPL_MIP_PROBLEM_DEFS_HH 1

#include "MIP_Problem_types.hh"
#include "globals_types.hh"
#include "Matrix_defs.hh"
#include "Linear_Expression_defs.hh"
#include "Constraint_types.hh"
#include "Constraint_System_types.hh"
#include "Generator_defs.hh"
#include "Variables_Set_defs.hh"
#include "Dense_Row_defs.hh"
#include "Sparse_Row_defs.hh"
#include <vector>
#include <cstdint>
#include <deque>
#include <iterator>
#include <iosfwd>

namespace Parma_Polyhedra_Library {

namespace IO_Operators {

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::MIP_Problem

  \param s
  The stream to which the representation is written.
  \param mip
  The mixed-integer programming problem to solve.
  \return
  The output stream, after insertion.
*/
/*!
  @satisfies PPL-SPEC-001482
*/
std::ostream&
operator<<(std::ostream& s, const MIP_Problem& mip);

} // namespace IO_Operators

/*! \brief
  Swaps \p x with \p y.

  \relates MIP_Problem

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
/*!
  @satisfies PPL-SPEC-001470
*/
void swap(MIP_Problem& x, MIP_Problem& y) noexcept;

} // namespace Parma_Polyhedra_Library

/*! \brief
  A Mixed Integer (linear) Programming problem.

  \ingroup PPL_CXX_interface
  An object of this class encodes a mixed integer (linear) programming
  problem.
  The MIP problem is specified by providing:
   - the dimension of the vector space;
   - the feasible region, by means of a finite set of linear equality
     and non-strict inequality constraints; admitted strict rows over declared
     integer support are stored in equivalent closed form;
   - the subset of the unknown variables that range over the integers
     (the other variables implicitly ranging over the reals);
   - the objective function, described by a Linear_Expression;
   - the optimization mode (either maximization or minimization).

  The class provides support for the (incremental) solution of the
  MIP problem based on variations of the revised simplex method and
  on branch-and-bound techniques. The result of the resolution
  process is expressed in terms of an enumeration, encoding the
  feasibility and the unboundedness of the optimization problem.
  The class supports simple feasibility tests (i.e., no optimization),
  as well as the extraction of an optimal (resp., feasible) point,
  provided the MIP_Problem is optimizable (resp., feasible).

  By exploiting the incremental nature of the solver, it is possible
  to reuse part of the computational work already done when solving
  variants of a given MIP_Problem: currently, incremental resolution
  supports the addition of space dimensions, the addition of constraints,
  the change of objective function and the change of optimization mode.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001467
*/
class Parma_Polyhedra_Library::MIP_Problem {
public:
  /*! \brief
    Builds a trivial MIP problem.

    A trivial MIP problem requires to maximize the objective function
    \f$0\f$ on a vector space under no constraints at all:
    the origin of the vector space is an optimal solution.

    \param dim
    The dimension of the vector space enclosing \p *this
    (optional argument with default value \f$0\f$).

    \exception std::length_error
    Thrown if \p dim exceeds <CODE>max_space_dimension()</CODE>.
  */
  /*!
    @satisfies PPL-SPEC-001468
  */
  explicit MIP_Problem(dimension_type dim = dimension_type{0});

  /*! \brief
    Builds an MIP problem having space dimension \p dim
    from the sequence of constraints in the range
    \f$[\mathrm{first}, \mathrm{last})\f$,
    the objective function \p obj and optimization mode \p mode;
    those dimensions whose indices occur in \p int_vars are
    constrained to take an integer value.

    \param dim
    The dimension of the vector space enclosing \p *this.

    \param first
    An input iterator to the start of the sequence of constraints.
    The iterator shall satisfy <CODE>Constraint_Input_Iterator</CODE>.
    <CODE>std::common_iterator</CODE> can adapt readable C++20 input
    iterators and distinct sentinel types to this interface.

    \param last
    A past-the-end input iterator to the sequence of constraints.

    \param int_vars
    The set of variables' indexes that are constrained to take integer values.

    \param obj
    The objective function (optional argument with default value \f$0\f$).

    \param mode
    The optimization mode (optional argument with default value
    <CODE>MAXIMIZATION</CODE>).

    \exception std::length_error
    Thrown if \p dim exceeds <CODE>max_space_dimension()</CODE>.

    \exception std::invalid_argument
    Thrown if a constraint in the sequence is a strict inequality depending on a continuous coordinate,
    if the space dimension of a constraint (resp., of the
    objective function or of the integer variables) or the space dimension
    of the integer variable set is strictly greater than \p dim.
  */
  /*!
    @satisfies PPL-SPEC-001469
    @satisfies PPL-SPEC-001668 Admits strict constraints with integral support.
  */
  template <typename In>
    requires Constraint_Input_Iterator<In>
  MIP_Problem(dimension_type dim,
              In first, In last,
              const Variables_Set& int_vars,
              const Linear_Expression& obj = Linear_Expression::zero(),
              Optimization_Mode mode = MAXIMIZATION);

  /*! \brief
    Builds an MIP problem having space dimension \p dim
    from the sequence of constraints in the range
    \f$[\mathrm{first}, \mathrm{last})\f$,
    the objective function \p obj and optimization mode \p mode.

    \param dim
    The dimension of the vector space enclosing \p *this.

    \param first
    An input iterator to the start of the sequence of constraints.
    The iterator shall satisfy <CODE>Constraint_Input_Iterator</CODE>.
    <CODE>std::common_iterator</CODE> can adapt readable C++20 input
    iterators and distinct sentinel types to this interface.

    \param last
    A past-the-end input iterator to the sequence of constraints.

    \param obj
    The objective function (optional argument with default value \f$0\f$).

    \param mode
    The optimization mode (optional argument with default value
    <CODE>MAXIMIZATION</CODE>).

    \exception std::length_error
    Thrown if \p dim exceeds <CODE>max_space_dimension()</CODE>.

    \exception std::invalid_argument
    Thrown if a constraint in the sequence is a strict inequality depending on a continuous coordinate
    or if the space dimension of a constraint (resp., of the
    objective function or of the integer variables) is strictly
    greater than \p dim.
  */
  /*!
    @satisfies PPL-SPEC-001469
    @satisfies PPL-SPEC-001668 Admits strict constraints with integral support.
  */
  template <typename In>
    requires Constraint_Input_Iterator<In>
  MIP_Problem(dimension_type dim,
              In first, In last,
              const Linear_Expression& obj = Linear_Expression::zero(),
              Optimization_Mode mode = MAXIMIZATION);

  /*! \brief
    Builds an MIP problem having space dimension \p dim from the constraint
    system \p cs, the objective function \p obj and optimization mode \p mode.

    \param dim
    The dimension of the vector space enclosing \p *this.

    \param cs
    The constraint system defining the feasible region.

    \param obj
    The objective function (optional argument with default value \f$0\f$).

    \param mode
    The optimization mode (optional argument with default value
    <CODE>MAXIMIZATION</CODE>).

    \exception std::length_error
    Thrown if \p dim exceeds <CODE>max_space_dimension()</CODE>.

    \exception std::invalid_argument
    Thrown if the constraint system contains a strict inequality depending on continuous coordinates
    or if the space dimension of the constraint system (resp., the
    objective function) is strictly greater than \p dim.
  */
  /*!
    @satisfies PPL-SPEC-001469
    @satisfies PPL-SPEC-001668 Admits strict constraints with integral support.
  */
  MIP_Problem(dimension_type dim,
              const Constraint_System& cs,
              const Linear_Expression& obj = Linear_Expression::zero(),
              Optimization_Mode mode = MAXIMIZATION);

  /*! \brief
    Ordinary copy constructor.

    @satisfies PPL-SPEC-001470

    \param y
    The source value used to initialize this object.
  */
  MIP_Problem(const MIP_Problem& y);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-001470
  */
  ~MIP_Problem();

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-001470

    \param y
    The mixed-integer programming problem operand.
    \return
    A reference to \p *this after the update.
  */
  MIP_Problem& operator=(const MIP_Problem& y) &;

  /*! \brief
    Returns the maximum space dimension an MIP_Problem can handle.

    @satisfies PPL-SPEC-001468

    \return
    The maximum space dimension an MIP_Problem can handle.
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns the space dimension of the MIP problem.

    @satisfies PPL-SPEC-001468

    \return
    The space dimension of the MIP problem.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Returns a set containing all the variables' indexes constrained
    to be integral.

    \return
    A set containing all the variables' indexes constrained to be integral.
  */
  /*!
    @satisfies PPL-SPEC-001471
  */
  const Variables_Set& integer_space_dimensions() const &;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-001473 */
  const Variables_Set& integer_space_dimensions() const && = delete;

private:
  //! A type alias for a sequence of constraints.
  typedef std::vector<Constraint*> Constraint_Sequence;

public:
  /*! \brief
    A read-only iterator on the constraints defining the feasible region.

    @satisfies PPL-SPEC-001471
  */
class const_iterator {
  private:
    typedef Constraint_Sequence::const_iterator Base;
    typedef std::iterator_traits<Base> Base_Traits;

  public:
    typedef Base_Traits::iterator_category iterator_category;
    typedef Base_Traits::difference_type difference_type;
    typedef const Constraint value_type;
    typedef const Constraint* pointer;
    typedef const Constraint& reference;

    /*! \brief
      Builds a singular iterator that can be assigned a valid position.

      @satisfies PPL-SPEC-001471
    */
    const_iterator();

    /*! \brief
      Iterator difference: computes distances.

      @satisfies PPL-SPEC-001471

      \param y
      The other input value.
      \return
      The signed number of positions between this iterator and \p y.
    */
    difference_type operator-(const const_iterator& y) const;

    /*! \brief
      Prefix increment.

      @satisfies PPL-SPEC-001471

      \return
      A reference to the updated iterator.
    */
    const_iterator& operator++() &;

    /*! \brief
      Prefix decrement.

      @satisfies PPL-SPEC-001471

      \return
      A reference to the updated iterator.
    */
    const_iterator& operator--() &;

    /*! \brief
      Postfix increment.

      @satisfies PPL-SPEC-001471

      \return
      The iterator value before the update.
    */
    const_iterator operator++(int);

    /*! \brief
      Postfix decrement.

      @satisfies PPL-SPEC-001471

      \return
      The iterator value before the update.
    */
    const_iterator operator--(int);

    /*! \brief
      Moves iterator forward of \p n positions.

      @satisfies PPL-SPEC-001471

      \param n
      The number of positions by which the iterator is displaced.
      \return
      A reference to \p *this after the update.
    */
    const_iterator& operator+=(difference_type n) &;

    /*! \brief
      Moves iterator backward of \p n positions.

      @satisfies PPL-SPEC-001471

      \param n
      The number of positions by which the iterator is displaced.
      \return
      A reference to \p *this after the update.
    */
    const_iterator& operator-=(difference_type n) &;

    /*! \brief
      Returns an iterator \p n positions forward.

      @satisfies PPL-SPEC-001471

      \param n
      The number of positions by which the iterator is displaced.
      \return
      An iterator \p n positions forward.
    */
    const_iterator operator+(difference_type n) const;

    /*! \brief
      Returns an iterator \p n positions backward.

      @satisfies PPL-SPEC-001471

      \param n
      The number of positions by which the iterator is displaced.
      \return
      An iterator \p n positions backward.
    */
    const_iterator operator-(difference_type n) const;

    /*! \brief
      Returns a reference to the "pointed" object.

      @satisfies PPL-SPEC-001471

      \return
      A reference to the "pointed" object.
    */
    reference operator*() const;

    /*! \brief
      Returns the address of the "pointed" object.

      @satisfies PPL-SPEC-001471

      \return
      The address of the "pointed" object.
    */
    pointer operator->() const;

    /*! \brief
      Compares \p *this with y.

      \param y
      The %iterator that will be compared with *this.
    */
    /*!
      @satisfies PPL-SPEC-001471

      \return
      \c true if the operands compare equal; \c false otherwise.
    */
    bool operator==(const const_iterator& y) const;

    /*! \brief
      Compares \p *this with y.

      \param y
      The %iterator that will be compared with *this.
    */
    /*!
      @satisfies PPL-SPEC-001471

      \return
      \c true if the operands compare unequal; \c false otherwise.
    */
    bool operator!=(const const_iterator& y) const;

  private:
    //! Constructor from a Base iterator.
    /* @satisfies PPL-SPEC-001471 */
    explicit const_iterator(Base b);

    //! The Base iterator on the Constraint_Sequence.
    Base itr;

    friend class MIP_Problem;
  };

  /*! \brief
    Returns a read-only iterator to the first constraint defining
    the feasible region.

    \return
    A read-only iterator to the first constraint defining the feasible
    region.
  */
  /*!
    @satisfies PPL-SPEC-001471
  */
  const_iterator constraints_begin() const;

  /*! \brief
    Returns a past-the-end read-only iterator to the sequence of
    constraints defining the feasible region.

    \return
    A past-the-end read-only iterator to the sequence of constraints
    defining the feasible region.
  */
  /*!
    @satisfies PPL-SPEC-001471
  */
  const_iterator constraints_end() const;

  /*! \brief
    Returns the objective function.

    @satisfies PPL-SPEC-001471

    \return
    The objective function.
  */
  const Linear_Expression& objective_function() const &;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-001474 */
  const Linear_Expression& objective_function() const && = delete;

  /*! \brief
    Returns the optimization mode.

    @satisfies PPL-SPEC-001471

    \return
    The optimization mode.
  */
  Optimization_Mode optimization_mode() const;

  /*! \brief
    Resets \p *this to be equal to the trivial MIP problem.

    The space dimension is reset to \f$0\f$.
  */
  /*!
    @satisfies PPL-SPEC-001470
  */
  void clear();

  /*! \brief
    Adds \p m new space dimensions and embeds the old MIP problem
    in the new vector space.

    \param m
    The number of dimensions to add.

    \exception std::length_error
    Thrown if adding \p m new space dimensions would cause the
    vector space to exceed dimension <CODE>max_space_dimension()</CODE>.

    The new space dimensions will be those having the highest indexes
    in the new MIP problem; they are initially unconstrained.
  */
  /*!
    @satisfies PPL-SPEC-001472
  */
  void add_space_dimensions_and_embed(dimension_type m);

  /*! \brief
    Sets the variables whose indexes are in set \p i_vars to be
    integer space dimensions.

    \exception std::invalid_argument
    Thrown if some index in \p i_vars does not correspond to
    a space dimension in \p *this.
  */
  /*!
    @satisfies PPL-SPEC-001473

    \param i_vars
    The dimensions constrained to have integer values.
  */
  void add_to_integer_space_dimensions(const Variables_Set& i_vars);

  /*! \brief
    Adds a copy of constraint \p c to the MIP problem.

    \exception std::invalid_argument
    Thrown if the constraint \p c is a strict inequality depending on a continuous coordinate or if its space
    dimension is strictly greater than the space dimension of \p *this.
  */
  /*!
    @satisfies PPL-SPEC-001472
    @satisfies PPL-SPEC-001668 Admits strict constraints with integral support.

    \param c
    The constraint operand.
  */
  void add_constraint(const Constraint& c);

  /*! \brief
    Adds a copy of the constraints in \p cs to the MIP problem.

    \exception std::invalid_argument
    Thrown if the constraint system \p cs contains a strict inequality depending on continuous coordinates
    or if its space dimension is strictly greater than the space dimension
    of \p *this.
  */
  /*!
    @satisfies PPL-SPEC-001472
    @satisfies PPL-SPEC-001668 Admits strict constraints with integral support.

    \param cs
    The constraint system operand.
  */
  void add_constraints(const Constraint_System& cs);

  /*! \brief
    Copies the new affine objective and invalidates objective-dependent
    conclusions.

    Reject a dimension exceeding the problem before mutation. Preserve
    constraints and integral-coordinate restrictions; retain a known
    feasible state but recompute optimum or unboundedness for the new
    objective.

    @satisfies PPL-SPEC-001474

    \param obj
    The linear objective function to optimize.
  */
  void set_objective_function(const Linear_Expression& obj);

  /*! \brief
    Selects minimization or maximization while preserving the feasible
    region.

    Require a named mode. A changed direction discards cached
    unboundedness/optimality while retaining a known feasible state.
    Subsequent solving uses the current direction.

    @satisfies PPL-SPEC-001474

    \param mode
    The operation or rounding mode to select.
  */
  void set_optimization_mode(Optimization_Mode mode);

  /*! \brief
    Checks satisfiability of \p *this.

    May update the solver cache. Leaves the stored constraints, integer
    restrictions and objective unchanged. If the query is interrupted or
    throws, the solver cache is discarded and a later query solves the
    problem afresh.
    The search may not terminate when the real relaxation is unbounded;
    see \ref Mixed_Integer_Search.

    \return
    <CODE>true</CODE> if and only if the MIP problem is satisfiable.
  */
  /*!
    @satisfies PPL-SPEC-001475
  */
  bool is_satisfiable() const;

  /*! \brief
    Optimizes the MIP problem.

    May update the solver cache. Leaves the stored constraints, integer
    restrictions and objective unchanged. If the query is interrupted or
    throws, the solver cache is discarded and a later query solves the
    problem afresh.
    The search may not terminate when the real relaxation is unbounded;
    see \ref Mixed_Integer_Search.

    \return
    An MIP_Problem_Status flag indicating the outcome of the optimization
    attempt (unfeasible, unbounded or optimized problem).
  */
  /*!
    @satisfies PPL-SPEC-001476
  */
  MIP_Problem_Status solve() const;

  /*! \brief
    Evaluates the objective at a point as the exact fraction numer/denom.

    Sets \p numer and \p denom to the numerator and denominator of the
    objective value at \p evaluating_point.

    \param evaluating_point
    The point on which the objective function will be evaluated.

    \param numer
    On exit will contain the numerator of the evaluated value.

    \param denom
    On exit will contain the denominator of the evaluated value.

    \exception std::invalid_argument
    Thrown if \p *this and \p evaluating_point are dimension-incompatible
    or if the generator \p evaluating_point is not a point.
  */
  /*!
    @satisfies PPL-SPEC-001477
  */
  void evaluate_objective_function(const Generator& evaluating_point,
                                   Coefficient& numer,
                                   Coefficient& denom) const;

  /*! \brief
    Returns a feasible point for \p *this, if it exists.

    \exception std::domain_error
    Thrown if the MIP problem is not satisfiable.
  */
  /*!
    @satisfies PPL-SPEC-001478
    \note The result borrows this problem's cached point. Do not retain it
    across mutation, destruction or another query that can replace the cache.

    \return
    A feasible point for *this, if it exists.
  */
  const Generator& feasible_point() const &;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-001478 */
  const Generator& feasible_point() const && = delete;

  /*! \brief
    Returns an optimal point for \p *this, if it exists.

    \exception std::domain_error
    Thrown if \p *this does not have an optimizing point, i.e.,
    if the MIP problem is unbounded or not satisfiable.
  */
  /*!
    @satisfies PPL-SPEC-001479
    \note The result borrows this problem's cached point. Do not retain it
    across mutation, destruction or another query that can replace the cache.

    \return
    An optimal point for *this, if it exists.
  */
  const Generator& optimizing_point() const &;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-001479 */
  const Generator& optimizing_point() const && = delete;

  /*! \brief
    Sets \p numer and \p denom so that
    \f$\frac{\mathtt{numer}}{\mathtt{denom}}\f$ is the solution of the
    optimization problem.

    \exception std::domain_error
    Thrown if \p *this does not have an optimizing point, i.e.,
    if the MIP problem is unbounded or not satisfiable.
  */
  /*!
    @satisfies PPL-SPEC-001479

    \param numer
    The numerator of the rational value.
    \param denom
    The denominator of the rational value.
  */
  void optimal_value(Coefficient& numer, Coefficient& denom) const;

  /*! \brief
    Checks if all the invariants are satisfied.

    @satisfies PPL-SPEC-001482

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

  /*! @fn void ascii_dump() const
      @satisfies PPL-SPEC-001481
  */
  /*! @fn void ascii_dump(std::ostream&) const
      @satisfies PPL-SPEC-001481
  */
  /*! @fn void print() const
      @satisfies PPL-SPEC-001482
  */
  /*! \fn void ascii_dump(std::ostream& s) const
      \brief Exports the modeled problem and its incremental simplex state.

      Include constraints, objective, direction, integral coordinates, tableau,
      basis, mappings and cached witness. Compatible reloading is distinct from
      the human-readable problem display. Stream failure can leave a prefix.
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Replaces the problem and incremental solver state from a compatible
    record.

    Release old owned constraints and reset inherited ownership before
    parsing; loaded constraints become independently owned even when the
    record reports inheritance. Validate dimensions, counts, indices and
    final structural invariants. These records are trusted solver
    snapshots from a compatible coefficient and format configuration.
    Valid snapshots may require storage proportional to their data.
    False can leave partial state and does not authorize further solving;
    surviving resources remain destructible.

    @satisfies PPL-SPEC-001481

    \param s
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-001482

    \return
    The total size in bytes of the memory occupied by \p *this.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-001482

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-001470

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(MIP_Problem& y) noexcept;

  /*! \brief
    Names of MIP problems' control parameters.

    @satisfies PPL-SPEC-001480
  */
  enum Control_Parameter_Name {
    //! The pricing rule.
    PRICING
  };

  /*! \brief
    Possible values for MIP problem's control parameters.

    @satisfies PPL-SPEC-001480
  */
  enum Control_Parameter_Value {
    //! Steepest edge pricing method, using floating points (default).
    PRICING_STEEPEST_EDGE_FLOAT,
    //! Steepest edge pricing method, using Coefficient.
    PRICING_STEEPEST_EDGE_EXACT,
    //! Textbook pricing method.
    PRICING_TEXTBOOK
  };

  /*! \brief Returns the value of the control parameter \p name.

    @satisfies PPL-SPEC-001480

    \param name
    The name used in the diagnostic or textual representation.
    \return
    The value of the control parameter \p name.
  */
  Control_Parameter_Value
  get_control_parameter(Control_Parameter_Name name) const;

  /*! \brief
    Sets control parameter \p value.

    @satisfies PPL-SPEC-001480

    \param value
    The value to assign or inspect.
  */
  void set_control_parameter(Control_Parameter_Value value);

private:
  //! The dimension of the vector space.
  dimension_type external_space_dim;

  /*! \brief
    The space dimension of the current (partial) solution of the
    MIP problem; it may be smaller than \p external_space_dim.
  */
  dimension_type internal_space_dim;

#if PPL_USE_SPARSE_MATRIX
  typedef Sparse_Row Row;
#else
  typedef Dense_Row Row;
#endif

  //! The matrix encoding the current feasible region in tableau form.
  Matrix<Row> tableau;

  typedef Row working_cost_type;

  //! The working cost function.
  working_cost_type working_cost;

  /*! \brief
    A map between the variables of \c input_cs and \c tableau.

    Contains all the pairs (i, j) such that mapping[i].first encodes the index
    of the column in the tableau where input_cs[i] is stored; if
    mapping[i].second is not a zero, it encodes the split part of the tableau
    of input_cs[i].
    The "positive" one is represented by mapping[i].first and the "negative"
    one is represented by mapping[i].second.
  */
  std::vector<std::pair<dimension_type, dimension_type> > mapping;

  //! The current basic solution.
  std::vector<dimension_type> base;

  /*!
    \brief An enumerated type describing the internal status of the MIP problem.

    @satisfies PPL-SPEC-001475
    @satisfies PPL-SPEC-001476
  */
  enum class Status : unsigned int {
    //! The MIP problem is unsatisfiable.
    UNSATISFIABLE,
    //! The MIP problem is satisfiable; a feasible solution has been computed.
    SATISFIABLE,
    //! The MIP problem is unbounded; a feasible solution has been computed.
    UNBOUNDED,
    //! The MIP problem is optimized; an optimal solution has been computed.
    OPTIMIZED,
    /*! \brief
      The feasible region of the MIP problem has been changed by adding
      new space dimensions or new constraints; a feasible solution for
      the old feasible region is still available.
    */
    PARTIALLY_SATISFIABLE
  };
  using enum Status;

  //! The internal state of the MIP problem.
  Status status;

  //! The pricing method in use.
  Control_Parameter_Value pricing;

  //! The optimization mode requested.
  Optimization_Mode opt_mode;

  /*! \brief
    A Boolean encoding whether or not internal data structures have
    already been properly sized and populated: useful to allow for
    deeper checks in method OK().
  */
  bool initialized;

  //! The sequence of constraints describing the feasible region.
  std::vector<Constraint*> input_cs;

  /*! \brief
    The number of constraints that are inherited from our parent
    in the recursion tree built when solving via branch-and-bound.

    The first \c inherited_constraints elements in \c input_cs point to
    the inherited constraints, whose resources are owned by our ancestors.
    The resources of the other elements in \c input_cs are owned by \c *this
    and should be appropriately released on destruction.
  */
  dimension_type inherited_constraints;

  //! The first index of \c input_cs containing a pending constraint.
  dimension_type first_pending_constraint;

  //! The objective function to be optimized.
  Linear_Expression input_obj_function;

  //! The last successfully computed feasible or optimizing point.
  Generator last_generator;

  /*! \brief
    A set containing all the indexes of variables that are constrained
    to have an integer value.
  */
  Variables_Set i_variables;

  /*!
    \brief A helper class to temporarily relax a MIP problem using RAII.

    @satisfies PPL-SPEC-001475
    @satisfies PPL-SPEC-001476
  */
  struct RAII_Temporary_Real_Relaxation {
    MIP_Problem& lp;
    Variables_Set i_vars;

    /*!
      @satisfies PPL-SPEC-001475
        @satisfies PPL-SPEC-001476 */
    RAII_Temporary_Real_Relaxation(MIP_Problem& mip)
      : lp(mip), i_vars() {
      // Turn mip into an LP problem (saving i_variables in i_vars).
      using std::swap;
      swap(i_vars, lp.i_variables);
    }

    /*!
      @satisfies PPL-SPEC-001475
        @satisfies PPL-SPEC-001476 */
    ~RAII_Temporary_Real_Relaxation() {
      // Restore the original set of integer variables.
      using std::swap;
      swap(i_vars, lp.i_variables);
    }
  };
  friend struct RAII_Temporary_Real_Relaxation;

  /*!
    \brief A tag type to distinguish normal vs. inheriting copy constructor.

    @satisfies PPL-SPEC-001469
  */
  struct Inherit_Constraints {};

  /*! \brief
    Copy constructor inheriting constraints.

    @satisfies PPL-SPEC-001469
  */
  MIP_Problem(const MIP_Problem& y, Inherit_Constraints);

  /*! Validates, closes and appends one strict row over integral support.
      @satisfies PPL-SPEC-001671
  */
  void add_integral_strict_constraint(const Constraint& c);

  /*! Preconverts strict rows before appending a dimension-compatible system.
      @satisfies PPL-SPEC-001671
  */
  void add_integral_strict_constraints(const Constraint_System& cs);

  //! Helper method: implements exception safe addition.
  /* @satisfies PPL-SPEC-001472 */
  void add_constraint_helper(const Constraint& c);

  //! Processes the pending constraints of \p *this.
  void process_pending_constraints(bool use_cached_point);

  /*! \brief
    Discards the tableau and mappings and invalidates the cached point.
    Every stored constraint becomes pending again.
    @satisfies PPL-SPEC-001475
    @satisfies PPL-SPEC-001476
  */
  void reset_solver_cache() noexcept;

  /*! \brief
    Optimizes an already feasible real relaxation with the primal simplex
    algorithm.

    Require a valid SATISFIABLE, UNBOUNDED or OPTIMIZED state; already
    concluded states return immediately. Build the signed objective in
    split-variable coordinates, eliminate basic columns, run the selected
    pricing path and compute a rational witness. Set the state to OPTIMIZED
    or UNBOUNDED only after the corresponding completed simplex conclusion.
  */
  void second_phase();

  /*! \brief
    Assigns to \p this->tableau a simplex tableau representing the
    MIP problem, inserting into \p this->mapping the information
    that is required to recover the original MIP problem.

    \return
    <CODE>UNFEASIBLE_MIP_PROBLEM</CODE> if the constraint system contains
    any trivially unfeasible constraint (tableau was not computed);
    <CODE>UNBOUNDED_MIP_PROBLEM</CODE> if the problem is trivially unbounded
    (the computed tableau contains no constraints);
    <CODE>OPTIMIZED_MIP_PROBLEM></CODE> if the problem is neither trivially
    unfeasible nor trivially unbounded (the tableau was computed
    successfully).
  @satisfies PPL-SPEC-001475
    @satisfies PPL-SPEC-001476
  */
  MIP_Problem_Status
  compute_tableau(std::vector<dimension_type>& worked_out_row);

  /*! \brief
    Parses the pending constraints to gather information on
    how to resize the tableau.

    \note
    All parameters except \p use_cached_point are output parameters; their value
    is only meaningful when the function exit returning value \c true.

    \return
    \c false if a trivially false constraint is detected, \c true otherwise.

    \param additional_tableau_rows
    On exit, this will store the number of rows that have to be added
    to the original tableau.

    \param additional_slack_variables
    This will store the number of slack variables that have to be added
    to the original tableau.

    \param is_tableau_constraint
    This container of Boolean flags is initially empty. On exit, it size
    will be equal to the number of pending constraints in \c input_cs.
    For each pending constraint index \c i, the corresponding element
    of this container (having index <CODE>i - first_pending_constraint</CODE>)
    will be set to \c true if and only if the constraint has to be included
    in the tableau.

    \param is_satisfied_inequality
    This container of Boolean flags is initially empty. On exit, its size
    will be equal to the number of pending constraints in \c input_cs.
    For each pending constraint index \c i, the corresponding element
    of this container (having index <CODE>i - first_pending_constraint</CODE>)
    will be set to \c true only for a multivariable inequality satisfied
    by \c last_generator while \p use_cached_point is enabled. Such a hint
    avoids an artificial variable unless a later merge invalidates it.

    \param is_nonnegative_variable
    This container of Boolean flags is initially empty.
    On exit, it size is equal to \c external_space_dim.
    For each variable (index), the corresponding element of this container
    is \c true if the variable is known to be nonnegative (and hence should
    not be split into a positive and a negative part).

    \param is_remergeable_variable
    This container of Boolean flags is initially empty.
    On exit, it size is equal to \c internal_space_dim.
    For each variable (index), the corresponding element of this container
    is \c true if the variable was previously split into positive and
    negative parts that can now be merged back, since it is known
    that the variable is nonnegative.

    \param use_cached_point
    Whether \c last_generator may certify pending slack feasibility.
    The caller must ensure it represents the retained LP basis point
    or the origin of a newly initialized tableau.
  */
  bool parse_constraints(dimension_type& additional_tableau_rows,
                         dimension_type& additional_slack_variables,
                         std::deque<bool>& is_tableau_constraint,
                         std::deque<bool>& is_satisfied_inequality,
                         std::deque<bool>& is_nonnegative_variable,
                         std::deque<bool>& is_remergeable_variable,
                         bool use_cached_point) const;

  /*! \brief
    Selects a leaving row by the exact ratio test and basic-index tie break.

    Among rows whose entering coefficient has the basic coefficient's sign,
    minimize the absolute constant/entering-coefficient ratio by exact
    scaled comparisons. Break ties by the smaller basic variable index.
    Return tableau.num_rows() if no row can leave, indicating an unbounded
    improving direction. Require a valid feasible simplex tableau and an
    admitted entering column.
  */
  dimension_type
  get_exiting_base_index(dimension_type entering_var_index) const;

  /*! \brief
    Eliminates x[k] by a fraction-free combination with y, then normalizes
    x.

    Require equal row sizes, an in-range k and nonzero pivot coefficients in
    both rows. For their positive gcd g form (-y[k]/g)*x + (x[k]/g)*y. This
    is a simplex equation-row operation; its sign need not preserve an
    independently interpreted inequality. Reduced pivot weights must be
    representable. In a bounded profile, complete row combinations and their
    positive common-factor cancellation precede coefficient admission when
    direct arithmetic has not been proved representable.
  */
  // donor_bound is zero or a conservative magnitude bound for all y entries.
  // One pivot can reuse this bound while its donor row remains unchanged.
  // target_bound is null, or holds zero/an upper bound for x; on success
  // it receives a conservative bound for the normalized result.
  static void linear_combine(Row& x, const Row& y, dimension_type k,
                              uint64_t donor_bound = 0,
                              uint64_t* target_bound = nullptr);

  /*! \brief
    Tests objective unboundedness when only variable nonnegativity
    constraints remain.

    Require a valid external-to-split-coordinate mapping and named mode. A
    nonzero objective coefficient on a split unrestricted variable is
    unbounded in either direction; on an unsplit nonnegative variable its
    sign must improve the selected objective. This shortcut is not a general
    constrained-problem unboundedness test.
  */
  static bool is_unbounded_obj_function(
    const Linear_Expression& obj_function,
    const std::vector<std::pair<dimension_type, dimension_type> >& coordinate_mapping,
    Optimization_Mode optimization_mode);

  /*! \brief
    Performs the pivoting operation on the tableau.

    \param entering_var_index
    The index of the variable entering the base.

    \param exiting_base_index
    The index of the row exiting the base.

    \param magnitudes
    Optional cache of conservative coefficient-magnitude bounds for bounded
    coefficient profiles. A null pointer disables cache reuse. An empty
    vector is initialized with <CODE>tableau.num_rows() + 1</CODE> zero
    entries; a nonempty vector must already have that size. Entry i bounds
    the magnitudes of all coefficients in tableau row i, and the last entry
    bounds the working cost row. Zero denotes an unknown bound.

    Successful pivots update the bounds of modified rows. Reuse the cache
    only while its bounds remain valid for the current tableau and working
    cost row; clear it after other row changes. A failed pivot does not
    guarantee an unchanged cache. The GMP coefficient profile ignores this
    parameter.
  */
  void pivot(dimension_type entering_var_index,
             dimension_type exiting_base_index,
             std::vector<uint64_t>* magnitudes = nullptr);

  /*! \brief
    Computes the column index of the variable entering the base,
    using the textbook algorithm with anti-cycling rule.

    \return
    The column index of the variable that enters the base.
    If no such variable exists, optimality was achieved
    and <CODE>0</CODE> is returned.
  */
  dimension_type textbook_entering_index() const;

  /*! \brief
    Computes the column index of the variable entering the base,
    using an exact steepest-edge algorithm with anti-cycling rule.

    \return
    The column index of the variable that enters the base.
    If no such variable exists, optimality was achieved
    and <CODE>0</CODE> is returned.

    To compute the entering_index, the steepest edge algorithm chooses
    the index \f$j\f$ such that \f$\frac{d_{j}}{\|\Delta x^{j} \|}\f$ is the
    largest in absolute value, where
    \f[
      \|\Delta x^{j} \|
        = \left(
            1+\sum_{i=1}^{m} \alpha_{ij}^2
          \right)^{\frac{1}{2}}.
    \f]
    Recall that, due to the exact integer implementation of the algorithm,
    our tableau does not contain the "real" \f$\alpha\f$ values, but these
    can be computed dividing the value of the coefficient by the value of
    the variable in base. Obviously the result may not be an integer, so
    we will proceed in another way: we compute the lcm of all the variables
    in base to get the good "weight" of each Coefficient of the tableau.
  */
  dimension_type steepest_edge_exact_entering_index() const;

  /*! \brief
    Selects an entering column using scaled floating steepest-edge scores.

    Approximate the same reduced-cost-to-edge quotient as the exact pricing
    method. Separate mantissas and exponents keep large integer coefficients
    and normalized edge lengths comparable without infinite or NaN scores.
    Scan eligible columns in descending index order, retaining the highest
    index on a computed tie. Floating scores can vary across architectures;
    exact tableau pivots and conclusion tests retain the completed result's
    mathematical meaning. Zero reports no eligible entering column.
  */
  dimension_type steepest_edge_float_entering_index() const;

  /*! \brief
    Returns <CODE>true</CODE> if and if only the algorithm successfully
    computed a feasible solution.

    \note
    Uses an exact pricing method (either textbook or exact steepest edge),
    so that the result is deterministic across different architectures.
  */
  bool compute_simplex_using_exact_pricing();

  /*! \brief
    Returns <CODE>true</CODE> if and if only the algorithm successfully
    computed a feasible solution.

    \note
    Uses a floating point implementation of the steepest edge pricing
    method, so that the result is correct, but not deterministic across
    different architectures.
  */
  bool compute_simplex_using_steepest_edge_float();

  /*! \brief
    Drop unnecessary artificial variables from the tableau and get ready
    for the second phase of the simplex algorithm.

    \note
    The two parameters denote a STL-like half-open range.
    It is assumed that \p begin_artificials is strictly greater than 0
    and smaller than \p end_artificials.

    \param begin_artificials
    The start of the tableau column index range for artificial variables.

    \param end_artificials
    The end of the tableau column index range for artificial variables.
    Note that column index end_artificial is \e excluded from the range.
  */
  void erase_artificials(dimension_type begin_artificials,
                         dimension_type end_artificials);

  /*! \brief
    Searches the current basis for a tableau variable.

    On true, row_index identifies the last matching basis row. On false,
    row_index has no usable row meaning. Require live valid basis storage;
    this helper does not modify solver state.
  */
  bool is_in_base(dimension_type var_index,
                  dimension_type& row_index) const;

  /*! \brief
    Computes a valid generator that satisfies all the constraints of the
    Linear Programming problem associated to \p *this.
  */
  void compute_generator() const;

  /*! \brief
    Merges back the positive and negative part of a (previously split)
    variable after detecting a corresponding nonnegativity constraint.

    \return
    If the negative part of \p var_index was in base, the index of
    the corresponding tableau row (which has become non-feasible);
    otherwise \c not_a_dimension().

    \param var_index
    The index of the variable that has to be merged.
  */
  dimension_type merge_split_variable(dimension_type var_index);
  /*! Merges the flagged split variables, stably compacting their negative
      columns. Requires one flag per internal variable and an empty output.
      Reports rows losing a basic negative part in descending variable order.
  */
  void merge_split_variables(const std::deque<bool>& merging,
                             std::vector<dimension_type>& unfeasible_rows);

  /*! \brief
    Tests a point against an equality or nonstrict inequality.

    Require valid closed/nonstrict input row and point layouts with
    representable scalar products. Compare the appropriately ordered
    augmented product with zero. Strict constraints are outside this
    helper's admitted input; they are not checked by a greater-than test
    here.
  */
  static bool is_satisfied(const Constraint& c, const Generator& g);

  //! Returns <CODE>true</CODE> if and only if \p c is saturated by \p g.
  static bool is_saturated(const Constraint& c, const Generator& g);

  /*! \brief
    Returns a status that encodes the solution of the MIP problem.

    \param have_incumbent_solution
    It is used to store if the solving process has found a provisional
    optimum point.

    \param incumbent_solution_value
    Encodes the evaluated value of the provisional optimum point found.

    \param incumbent_solution_point
    If the method returns \c OPTIMIZED, this will contain the optimality point.

    \param mip
    The problem that has to be solved.

    \param i_vars
    The variables that are constrained to take an integer value.
  */
  static MIP_Problem_Status solve_mip(bool& have_incumbent_solution,
                                      mpq_class& incumbent_solution_value,
                                      Generator& incumbent_solution_point,
                                      MIP_Problem& mip,
                                      const Variables_Set& i_vars);

  /*! \brief
    Returns \c true if and if only the LP problem is satisfiable.
  */
  bool is_lp_satisfiable(bool use_cached_point = true) const;

  /*! \brief
    Returns \c true if and if only the MIP problem \p mip is satisfiable
    when variables in \p i_vars can only take integral values.

    \param mip
    The MIP problem. This is assumed to have no integral space dimension
    (so that it is a pure LP problem).

    \param i_vars
    The variables that are constrained to take integral values.

    \param p
    If \c true is returned, it will encode a feasible point.
  */
  static bool is_mip_satisfiable(MIP_Problem& mip,
                                 const Variables_Set& i_vars,
                                 Generator& p);

  /*! \brief
    Tests cached-point integrality and selects a fractional branching
    coordinate.

    Require a valid feasible cached point and in-dimension i_vars. True
    preserves branching_index. With one fractional candidate select it
    immediately; otherwise maximize appearances in active input rows,
    counting repeated rows separately and choosing the greatest variable
    index on a tie. This is a branching heuristic, not a proof of integer
    infeasibility.

    @satisfies PPL-SPEC-001652
    @satisfies PPL-SPEC-001475
  */
  static bool choose_branching_variable(const MIP_Problem& mip,
                                        const Variables_Set& i_vars,
                                        dimension_type& branching_index);
};


namespace Parma_Polyhedra_Library {

/*! Tests exact feasibility with selected integer coordinates and strict rows.
    Strict rows over integral support are closed exactly. Other strict rows
    share a continuous slack variable whose positive optimum decides feasibility.
    The input system and integer-index set are preserved.
    The search may not terminate when the real relaxation is unbounded;
    see \ref Mixed_Integer_Search.

    \param cs The constraints describing the original feasible set.
    \param integer_dimensions Coordinates constrained to integer values.
    \return True exactly when the strict mixed-integer set is nonempty.

    \exception std::invalid_argument
    An integer index is outside the constraint system's ambient dimension.
    \exception std::length_error
    The MIP dimension limit is exceeded, including a needed slack coordinate.
    @satisfies PPL-SPEC-001669
*/
bool is_mixed_integer_satisfiable(const Constraint_System& cs,
                                 const Variables_Set& integer_dimensions);

/*! Tests exact feasibility, assigning a feasible POINT on true.
    False preserves witness. Inputs and arithmetic preconditions are those of
    the Boolean overload, including capacity for a needed slack coordinate.
    The search may not terminate when the real relaxation is unbounded;
    see \ref Mixed_Integer_Search.
    \param cs The constraints describing the original feasible set.
    \param integer_dimensions Coordinates constrained to integer values.
    \param witness Receives a feasible point on true; unchanged on false.
    \return True exactly when a feasible mixed-integer point exists.
    @satisfies PPL-SPEC-001680
*/
bool is_mixed_integer_satisfiable(const Constraint_System& cs,
                                 const Variables_Set& integer_dimensions,
                                Generator& witness);

/*! Classifies infeasibility, unboundedness and attained/unattained finite bounds.
    @satisfies PPL-SPEC-001682
*/
enum class Mixed_Integer_Optimization_Status {
  //! The original mixed-integer feasible set is empty.
  INFEASIBLE,
  //! The objective is unbounded in the requested optimization direction.
  UNBOUNDED,
  //! The finite optimum is achieved by a feasible point.
  ATTAINED,
  //! The finite bound is approached but is not achieved by a feasible point.
  UNATTAINED
};

/*! Optimizes the original strict mixed-integer feasible set.
    Require valid mode and distinct scalar output objects. A finite bound
    assigns its exact numerator and positive denominator, plus a POINT when
    attained or a CLOSURE_POINT when unattained. The limit belongs to the
    closure of a nonempty original fiber at its returned integer coordinates.
    Infeasible and unbounded results preserve all output arguments.
    Invalid dimensions throw invalid_argument. Insufficient capacity for
    any required auxiliary coordinates throws length_error.
    A margin denominator beyond the configured signed coefficient range
    throws overflow_error. Solving and output construction retain the
    library's configured-arithmetic and resource preconditions.
    The search may not terminate when the real relaxation is unbounded;
    see \ref Mixed_Integer_Search.
    \param cs The original strict constraints.
    \param integer_dimensions Coordinates constrained to integer values.
    \param objective The linear objective to optimize.
    \param mode Selects minimization or maximization.
    \param numerator Receives the numerator of a finite optimum bound.
    \param denominator Receives its positive denominator; distinct from numerator.
    \param extremum Receives an attaining point or an unattained closure point.
    \return The feasibility, boundedness and attainment classification.
    @satisfies PPL-SPEC-001682
*/
Mixed_Integer_Optimization_Status
optimize_mixed_integer(const Constraint_System& cs,
                       const Variables_Set& integer_dimensions,
                       const Linear_Expression& objective,
                       Optimization_Mode mode,
                       Coefficient& numerator, Coefficient& denominator,
                       Generator& extremum);

} // namespace Parma_Polyhedra_Library

#include "MIP_Problem_inlines.hh"
#include "MIP_Problem_templates.hh"

#endif // !defined(PPL_MIP_PROBLEM_DEFS_HH)

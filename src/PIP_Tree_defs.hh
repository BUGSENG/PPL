/* PIP_Tree_Node class declaration.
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

#ifndef PPL_PIP_TREE_DEFS_HH
#define PPL_PIP_TREE_DEFS_HH 1

#include "PIP_Tree_types.hh"
#include "Variable_defs.hh"
#include "Linear_Expression_types.hh"
#include "Constraint_System_defs.hh"
#include "Constraint_System_inlines.hh"
#include "Constraint_defs.hh"
#include "Variables_Set_defs.hh"
#include "globals_defs.hh"
#include "PIP_Problem_defs.hh"

#include "Matrix_defs.hh"
#include "Dense_Row_defs.hh"
#include "Sparse_Row_defs.hh"

namespace Parma_Polyhedra_Library {

/*! \brief
  A node of the PIP solution tree.

  This is the base class for the nodes of the binary trees representing
  the solutions of PIP problems. From this one, two classes are derived:
    - PIP_Decision_Node, for the internal nodes of the tree;
    - PIP_Solution_Node, for the leaves of the tree.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001496
*/
class PIP_Tree_Node {
protected:
  /*! \brief
    Constructor: builds a node owned by \p *owner.

    @satisfies PPL-SPEC-001499

    \param owner
    The object whose storage or state is borrowed.
  */
  explicit PIP_Tree_Node(const PIP_Problem* owner);

  /*! \brief
    Copy constructor.

    @satisfies PPL-SPEC-001499

    \param y
    The source value used to initialize this object.
  */
  PIP_Tree_Node(const PIP_Tree_Node& y);

  /*! \brief
    Returns a pointer to the PIP_Problem owning object.

    @satisfies PPL-SPEC-001498

    \return
    A pointer to the PIP_Problem owning object.
  */
  const PIP_Problem* get_owner() const;

  /*! \brief
    Rebinds the nonowning problem association throughout this subtree.

    Retain node ownership and structure; do not solve or copy the tree. A
    live compatible owner must supply the original coordinate and parameter
    meanings before interpretation.

    @satisfies PPL-SPEC-001498

    \param owner
    The object whose storage or state is borrowed.
  */
  virtual void set_owner(const PIP_Problem* owner) = 0;

  /*! \brief
    Tests whether this node and every descendant refer to the supplied
    problem.

    Compare associations without taking ownership or establishing
    mathematical feasibility. Require inspectable valid tree ownership.

    @satisfies PPL-SPEC-001498

    \param owner
    The object whose storage or state is borrowed.
    \return
    \c true if this node and every descendant refer to the supplied problem;
    \c false otherwise.
  */
  virtual bool check_ownership(const PIP_Problem* owner) const = 0;

public:
#if PPL_USE_SPARSE_MATRIX
  typedef Sparse_Row Row;
#else
  typedef Dense_Row Row;
#endif

  /*! \brief
    Returns a pointer to a dynamically-allocated copy of \p *this.

    The caller owns the returned subtree and must delete it.  The copy owns
    its child nodes and is detached from any parent node.  It retains the
    original PIP_Problem as its context without taking ownership of that
    problem.  Printing the copy or querying its parametric values requires
    that problem to remain alive with the same space dimension and parameter
    dimensions as when the copy was made.
  */
  /*!
    @satisfies PPL-SPEC-001499

    \return
    A pointer to a dynamically-allocated copy of *this.
  */
  [[nodiscard("the caller owns the cloned subtree")]]
  virtual PIP_Tree_Node* clone() const = 0;

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-001499
  */
  virtual ~PIP_Tree_Node();

  /*! \brief
    Returns \c true if and only if \p *this is well formed.

    @satisfies PPL-SPEC-001505

    \return
    \c true if and only if \p *this is well formed.
  */
  virtual bool OK() const = 0;

  /*! \brief
    Returns \p this if \p *this is a solution node, 0 otherwise.

    @satisfies PPL-SPEC-001503
    @satisfies PPL-SPEC-001504

    \return
    \p this if \p *this is a solution node, 0 otherwise.
  */
  virtual const PIP_Solution_Node* as_solution() const & = 0;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-001503
     @satisfies PPL-SPEC-001504 */
  const PIP_Solution_Node* as_solution() const && = delete;

  /*! \brief
    Returns \p this if \p *this is a decision node, 0 otherwise.

    @satisfies PPL-SPEC-001503
    @satisfies PPL-SPEC-001504

    \return
    \p this if \p *this is a decision node, 0 otherwise.
  */
  virtual const PIP_Decision_Node* as_decision() const & = 0;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-001503
     @satisfies PPL-SPEC-001504 */
  const PIP_Decision_Node* as_decision() const && = delete;

  /*! \brief
    Returns the system of parameter constraints controlling \p *this.

    The indices in the constraints are the same as the original variables and
    parameters. Coefficients in indices corresponding to variables always are
    zero.
  */
  /*!
    @satisfies PPL-SPEC-001497

    \return
    The system of parameter constraints controlling *this.
  */
  const Constraint_System& constraints() const &;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-001497 */
  const Constraint_System& constraints() const && = delete;

  class Artificial_Parameter;

  //! A type alias for a sequence of Artificial_Parameter's.
  typedef std::vector<Artificial_Parameter> Artificial_Parameter_Sequence;

  /*! \brief
    Returns a const_iterator to the beginning of local artificial
    parameters.

    @satisfies PPL-SPEC-001497

    \return
    A const_iterator to the beginning of local artificial parameters.
  */
  Artificial_Parameter_Sequence::const_iterator art_parameter_begin() const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-001497 */
  Artificial_Parameter_Sequence::const_iterator art_parameter_begin() const && = delete;

  /*! \brief
    Returns a const_iterator to the end of local artificial parameters.

    @satisfies PPL-SPEC-001497

    \return
    A const_iterator to the end of local artificial parameters.
  */
  Artificial_Parameter_Sequence::const_iterator art_parameter_end() const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-001497 */
  Artificial_Parameter_Sequence::const_iterator art_parameter_end() const && = delete;

  /*! \brief
    Returns the number of local artificial parameters.

    @satisfies PPL-SPEC-001497

    \return
    The number of local artificial parameters.
  */
  dimension_type art_parameter_count() const;

  /*! \brief
    Prints on \p s the tree rooted in \p *this.

    \param s
    The output stream.

    \param indent
    The amount of indentation.
  */
  /*!
    @satisfies PPL-SPEC-001505
  */
  void print(std::ostream& s, int indent = 0) const;

  /*! \brief
    Dumps to \p s an ASCII representation of \p *this.

    @satisfies PPL-SPEC-001502

    \param s
    The stream to which the representation is written.
  */
  void ascii_dump(std::ostream& s) const;

  /*! \brief
    Replaces local guards and artificial parameters from their compatible
    encodings.

    Retain the existing owner and parent associations. Replace the
    artificial sequence instead of appending it, and check nonstrict local
    guards and positive artificial denominators. Failure may leave partial
    local state; complete compatible replacement is required before
    interpretation.

    @satisfies PPL-SPEC-001502

    \param s
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-001505

    \return
    The total size in bytes of the memory occupied by \p *this.
  */
  virtual memory_size_type total_memory_in_bytes() const = 0;
  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-001505

    \return
    The size in bytes of the memory managed by \p *this.
  */
  virtual memory_size_type external_memory_in_bytes() const = 0;

protected:
  //! A type alias for a sequence of constraints.
  typedef std::vector<Constraint> Constraint_Sequence;

  // Only PIP_Problem and PIP_Decision_Node are allowed to use the
  // constructor and methods.
  friend class PIP_Problem;
  friend class PIP_Decision_Node;
  friend class PIP_Solution_Node;

  //! A pointer to the PIP_Problem object owning this node.
  const PIP_Problem* owner_;

  //! A pointer to the parent of \p *this, null if \p *this is the root.
  const PIP_Decision_Node* parent_;

  //! The local system of parameter constraints.
  Constraint_System constraints_;

  //! The local sequence of expressions for local artificial parameters.
  Artificial_Parameter_Sequence artificial_parameters;

  //! Returns a pointer to this node's parent.
  /*!
    \return
    A pointer to this node's parent.
  */
  /* @satisfies PPL-SPEC-001496 */
  const PIP_Decision_Node* parent() const;

  //! Set this node's parent to \p *p.
  /*!
    \param p
    The parent decision node, or a null pointer for a root.
  */
  /* @satisfies PPL-SPEC-001499
     @satisfies PPL-SPEC-001504 */
  void set_parent(const PIP_Decision_Node* p);

  /*! \brief
    Populates the parametric simplex tableau using external data.

    \param pip
    The PIP_Problem object containing this node.

    \param external_space_dim
    The number of all problem variables and problem parameters
    (excluding artificial parameters).

    \param first_pending_constraint
    The first element in \p input_cs to be added to the tableau,
    which already contains the previous elements.

    \param input_cs
    All the constraints of the PIP problem.

    \param parameters
    The set of indices of the problem parameters.
  @satisfies PPL-SPEC-001489
  */
  virtual void update_tableau(const PIP_Problem& pip,
                              dimension_type external_space_dim,
                              dimension_type first_pending_constraint,
                              const Constraint_Sequence& input_cs,
                              const Variables_Set& parameters) = 0;

  /*! \brief
    Executes a parametric simplex on the tableau, under specified context.

    \return
    The root of the PIP tree solution, or 0 if unfeasible.

    \param pip
    The PIP_Problem object containing this node.

    \param check_feasible_context
    Whether the resolution process should (re-)check feasibility of
    context (since the initial context may have been modified).

    \param context
    The context, being a set of constraints on the parameters.

    \param params
    The local parameter set, including parent's artificial parameters.

    \param space_dim
    The space dimension of parent, including artificial parameters.

    \param indent_level
    The indentation level (for debugging output only).
  @satisfies PPL-SPEC-001489
  */
  virtual PIP_Tree_Node* solve(const PIP_Problem& pip,
                               bool check_feasible_context,
                               const Matrix<Row>& context,
                               const Variables_Set& params,
                               dimension_type space_dim,
                               int indent_level) & = 0;

  /*! \brief
    Converts a compressed parameter row into a nonstrict local guard.

    Column zero is the constant and column j>0 names the j-th increasing
    parameter index. Every stored nonconstant position must be within that
    parameter sequence. Preserve zero gaps and insert the resulting affine
    expression >= 0; require exact admitted coefficient arithmetic.

    \param row
    The row to inspect or insert.
    \param parameters
    The set of dimensions interpreted as integer parameters.
  */
  void add_constraint(const Row& row, const Variables_Set& parameters);

  //! Merges parent's artificial parameters into \p *this.
  void parent_merge();

  /*! \brief
    Prints on \p s the tree rooted in \p *this.

    \param s
    The output stream.

    \param indent
    The amount of indentation.

    \param pip_dim_is_param
    A vector of Boolean flags telling which PIP problem dimensions are
    problem parameters. The size of the vector is equal to the PIP
    problem internal space dimension (i.e., no artificial parameters).

    \param first_art_dim
    The first space dimension corresponding to an artificial parameter
    that was created in this node (if any).
  */
  virtual void print_tree(std::ostream& s,
                          int indent,
                          const std::vector<bool>& pip_dim_is_param,
                          dimension_type first_art_dim) const = 0;

  //! A helper function used when printing PIP trees.
  /*!
    \param s
    The stream to which the representation is written.
    \param indent
    The indentation width in characters.
    \param str
    The textual representation to parse.
  */
  static void
  indent_and_print(std::ostream& s, int indent, const char* str);

  /*! \brief
    Decides integer feasibility of the nonnegative parameter context in
    place.

    Column zero is the constant and remaining columns are nonnegative
    integer parameters. Use revised-simplex pivots with row scaling, then
    generate modular cuts for fractional original variables until integer
    feasibility or incompatibility is established. GMP working matrices may
    be consumed/extended. Bounded profiles preserve the admitted source for
    replay in owned unbounded rational working storage when a reduced pivot
    exceeds coefficient storage. Client exceptions propagate unchanged;
    failures do not establish a mathematical result or promise rollback.

    @satisfies PPL-SPEC-001741

    \param s
    The parameter-context matrix tested and reduced in place for integer
    feasibility.
    \return
    \c true if the parameter context is integer-feasible; \c false
    otherwise.
  */
  static bool compatibility_check(Matrix<Row>& s);

  /*! \brief
    Tests whether the context conjoined with row admits nonnegative integer
    parameters.

    Copy the context and append the compatible logical parameter row before
    in-place feasibility testing. Row capacity need not match matrix
    capacity. Preserve both sources; require admitted coefficient
    arithmetic, dimensions and lifetimes.

    @satisfies PPL-SPEC-001741

    \param context
    The context in which the operation is evaluated.
    \param row
    The row to inspect or insert.
    \return
    \c true if the parameter context is integer-feasible; \c false
    otherwise.
  */
  static bool compatibility_check(const Matrix<Row>& context, const Row& row);

}; // class PIP_Tree_Node


/*! \brief
  Artificial parameters in PIP solution trees.

  These parameters are built from a linear expression combining other
  parameters (constant term included) divided by a positive integer
  denominator. Coefficients at variables indices corresponding to
  PIP problem variables are always zero.
*/
/*!
  @satisfies PPL-SPEC-001500
*/
class PIP_Tree_Node::Artificial_Parameter
  : public Linear_Expression {
public:
  /*! \brief
    Default constructor: builds a zero artificial parameter.

    @satisfies PPL-SPEC-001500
  */
  Artificial_Parameter();

  /*! \brief
    Constructor.

    Builds artificial parameter \f$\frac{\mathtt{expr}}{\mathtt{d}}\f$.

    \param expr
    The expression that, after normalization, will form the numerator of
    the artificial parameter.

    \param d
    The integer constant that, after normalization, will form the
    denominator of the artificial parameter.

    \exception std::invalid_argument
    Thrown if \p d is zero.

    Normalization will ensure that the denominator is positive.
  */
  /*!
    @satisfies PPL-SPEC-001500
  */
  Artificial_Parameter(const Linear_Expression& expr,
                       Coefficient_traits::const_reference d);

  /*! \brief
    Copy constructor.

    @satisfies PPL-SPEC-001500

    \param y
    The source value used to initialize this object.
  */
  Artificial_Parameter(const Artificial_Parameter& y);

  //! Copy assignment operator.
  /*!
    \return
    A reference to \p *this after the update.
  */
  /* @satisfies PPL-SPEC-001500 */
  Artificial_Parameter& operator=(const Artificial_Parameter&) = default;

  /*! \brief
    Returns the normalized (i.e., positive) denominator.

    @satisfies PPL-SPEC-001500

    \return
    The normalized (i.e., positive) denominator.
  */
  Coefficient_traits::const_reference denominator() const &;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-001500 */
  Coefficient_traits::const_reference denominator() const && = delete;

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-001500

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Artificial_Parameter& y) noexcept;

  /*! \brief
    Returns \c true if and only if \p *this and \p y are equal.

    Note that two artificial parameters having different space dimensions
    are considered to be different.
  */
  /*!
    @satisfies PPL-SPEC-001500

    \param y
    The other input value.
    \return
    True if and only if *this and y are equal.
  */
  bool operator==(const Artificial_Parameter& y) const;
  /*! \brief
    Returns \c true if and only if \p *this and \p y are different.

    @satisfies PPL-SPEC-001500

    \param y
    The other input value.
    \return
    \c true if and only if \p *this and \p y are different.
  */
  bool operator!=(const Artificial_Parameter& y) const;

  /*! @fn void ascii_dump() const
      @satisfies PPL-SPEC-001501
  */
  /*! @fn void ascii_dump(std::ostream&) const
      @satisfies PPL-SPEC-001501
  */
  /*! @fn void print() const
      @satisfies PPL-SPEC-001501
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads an artificial numerator expression and positive denominator.

    Preserve the serialized dimension and coefficients, including an
    admitted common factor. Constructor normalization is not performed.
    Reject a missing marker/extraction or nonpositive denominator; failure
    can leave partial replacement. The node interpretation takes the
    mathematical floor of the rational expression.

    @satisfies PPL-SPEC-001501

    \param s
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-001501

    \return
    The total size in bytes of the memory occupied by \p *this.
  */
  memory_size_type total_memory_in_bytes() const;
  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-001501

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Checks that the artificial parameter denominator is positive.

    This does not prove that the expression references only parameters
    currently in scope. Require live inspectable expression/coefficient
    storage.

    @satisfies PPL-SPEC-001501

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

private:
  /*! \brief
    Normalizes the numerator and denominator together without changing their
    ratio.

    Reject zero denominator, make the denominator positive and divide every
    expression coefficient/constant and denominator by their common factor.
    The artificial parameter denotes the floor of this rational expression;
    constructor normalization does not identify all context-equivalent floor
    formulas.
  */
  void normalize_parameter();

  //! The normalized (i.e., positive) denominator.
  Coefficient denom;
}; // class PIP_Tree_Node::Artificial_Parameter


/*! \brief
  Swaps \p x with \p y.

  \relates PIP_Tree_Node::Artificial_Parameter

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
/*!
  @satisfies PPL-SPEC-001500
*/
void
swap(PIP_Tree_Node::Artificial_Parameter& x,
     PIP_Tree_Node::Artificial_Parameter& y) noexcept;


/*! \brief
  A tree node representing part of the space of solutions.

  @satisfies PPL-SPEC-001466
*/
class PIP_Solution_Node : public PIP_Tree_Node {
public:

  /*! \brief
    Constructor: builds a solution node owned by \p *owner.

    @satisfies PPL-SPEC-001499

    \param owner
    The object whose storage or state is borrowed.
  */
  explicit PIP_Solution_Node(const PIP_Problem* owner);

  /*! \brief
    Returns a pointer to a dynamically-allocated copy of \p *this.

    @satisfies PPL-SPEC-001499

    \return
    A pointer to a dynamically-allocated copy of \p *this.
  */
  [[nodiscard("the caller owns the cloned subtree")]]
  PIP_Tree_Node* clone() const override;

  //! Destructor.
  ~PIP_Solution_Node() override;

  /*! \brief
    Returns \c true if and only if \p *this is well formed.

    @satisfies PPL-SPEC-001505

    \return
    \c true if and only if \p *this is well formed.
  */
  bool OK() const override;

  /*! \brief
    Returns \p this.

    @satisfies PPL-SPEC-001503
    @satisfies PPL-SPEC-001504

    \return
    \p this.
  */
  const PIP_Solution_Node* as_solution() const & override;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-001503 */
  const PIP_Solution_Node* as_solution() const && = delete;

  /*! \brief
    Returns 0, since \p this is not a decision node.

    @satisfies PPL-SPEC-001503
    @satisfies PPL-SPEC-001504

    \return
    0, since \p this is not a decision node.
  */
  const PIP_Decision_Node* as_decision() const & override;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-001503 */
  const PIP_Decision_Node* as_decision() const && = delete;

  /*! \brief
    Returns a parametric expression for the values of problem variable \p var.

    The returned linear expression may involve problem parameters
    as well as artificial parameters.

    \param var
    The problem variable which is queried about.

    \exception std::invalid_argument
    Thrown if \p var is dimension-incompatible with the PIP_Problem
    owning this solution node, or if \p var is a problem parameter.
  */
  /*!
    @satisfies PPL-SPEC-001503

    \return
    A parametric expression for the values of problem variable var.
  */
  const Linear_Expression& parametric_values(Variable var) const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-001503 */
  const Linear_Expression& parametric_values(Variable var) const && = delete;

  /*! \brief
    Dumps to \p os an ASCII representation of \p *this.

    @satisfies PPL-SPEC-001502

    \param os
    The stream to which the representation is written.
  */
  void ascii_dump(std::ostream& os) const;

  /*! \brief
    Loads the local guards, artificial parameters and complete revised-
    tableau state.

    Retain the live owner association. Replace vectors and cached formulas,
    then check row/column counts, index ranges, reverse mappings and
    sign/cache sizes before successful use. Failure may retain partial
    replacement, with ownership safe for destruction; it is not an
    unchanged-state guarantee.

    @satisfies PPL-SPEC-001502

    \param is
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& is);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-001505

    \return
    The total size in bytes of the memory occupied by \p *this.
  */
  memory_size_type total_memory_in_bytes() const override;
  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-001505

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const override;

private:
  /*! \brief
    Checks revised-tableau dimensions and bidirectional variable mappings
    before indexing.

    Require live inspectable vectors/matrices. Check basis/mapping lengths,
    row/column counts and each mapped index before consulting its reverse
    map. This establishes local storage correspondence, not feasibility or
    lexicographic optimality.

    @satisfies PPL-SPEC-001502
    @satisfies PPL-SPEC-001505
  */
  bool check_mapping_invariants() const;

  /*!
    \brief The type for parametric simplex tableau.

    @satisfies PPL-SPEC-001503
    @satisfies PPL-SPEC-001499
  */
  struct Tableau {
    //! The matrix of simplex coefficients.
    Matrix<Row> s;
    //! The matrix of parameter coefficients.
    Matrix<Row> t;
    //! A common denominator for all matrix elements
    Coefficient denom;

    //! Default constructor.
    Tableau();
    //! Copy constructor.
    Tableau(const Tableau& y);
    //! Destructor.
    ~Tableau();

    /*! \brief
      Scales both numerator matrices and their denominator by the same
      positive ratio.

      Require an independent positive multiplier and representable products.
      Preserve the rational tableau; the ratio must not borrow an entry
      changed during traversal.
    */
    void scale(Coefficient_traits::const_reference ratio);

    /*! \brief
      Removes a common factor from both tableau matrices and their
      denominator.

      Require matching row counts and a positive denominator. Compute the
      gcd of the denominator and every stored entry of both matrices; stop
      without changes when it is one. Divide all entries and the denominator
      exactly, preserving represented rational rows. Matrix coefficients
      alone need not become mutually prime.
    */
    void normalize();

    /*! \brief
      Compares two pivot row and column pairs before pivoting.

      For each parameter column \f$k\f$, consider the columns
      \f$c=s_{*j}\frac{t_{ik}}{s_{ij}}\f$ and
      \f$c'=s_{*j'}\frac{t_{i'k}}{s_{i'j'}}\f$, where \f$s_{*j}\f$ and
      \f$s_{*j'}\f$ denote columns of the stored \f$s\f$ matrix.
      To choose \f$k\f$, scan stored tableau rows in order and, within each
      row, scan parameter columns from left to right. Stop at the first
      entry where \f$c\f$ and \f$c'\f$ differ. An earlier tableau row
      therefore takes priority over an earlier parameter column.

      \f$c\f$ is the computed column that would be subtracted to column
      \f$k\f$ in parameter matrix if pivoting is done using the \f$(i,j)\f$
      row and column pair.
      \f$c'\f$ is the computed column that would be subtracted to column
      \f$k\f$ in parameter matrix if pivoting is done using the
      \f$(i',j')\f$ row and column pair.

      Within each stored tableau row, the parameter columns are considered
      in this order:
       - the constant term
       - the coefficients for the original parameters
       - the coefficients for the artificial parameters in introduction order.

      For the selected \f$k\f$, compare the full columns in the variable
      order represented by \p var_mapping, restoring the implicit identity rows
      using \p var_mapping and \p var_basis. The test is true if \f$c\f$ is
      lexicographically bigger than \f$c'\f$ (equivalently, \f$-c\f$ is
      smaller than \f$-c'\f$).
      If no stored entry differs, the test is false.

      \return
      \c true if pivot row and column pair \f$(i,j)\f$ is more
      suitable for pivoting than the \f$(i',j')\f$ pair

      \param var_mapping
      The PIP_Solution_Node::mapping vector for the tableau.

      \param var_basis
      The PIP_Solution_Node::basis vector for the tableau.

      \param row_0
      The row number for the first pivot row and column pair to be compared.

      \param col_0
      The column number for the first pivot row and column pair to be
      compared.

      \param row_1
      The row number for the second pivot row and column pair to be compared.

      \param col_1
      The column number for the second pivot row and column pair to be
      compared.
    */
    bool is_better_pivot(const std::vector<dimension_type>& var_mapping,
                         const std::vector<bool>& var_basis,
                         const dimension_type row_0,
                         const dimension_type col_0,
                         const dimension_type row_1,
                         const dimension_type col_1) const;

    //! Returns the value of the denominator.
    Coefficient_traits::const_reference denominator() const &;

    //! Prevent borrowing from a temporary object.
    /* @satisfies PPL-SPEC-001503 */
    Coefficient_traits::const_reference denominator() const && = delete;

    /*! \brief
      Dumps to \p os an ASCII representation of \p *this.

      @satisfies PPL-SPEC-001502
    */
    void ascii_dump(std::ostream& os) const;

    /*! \brief
      Loads the shared denominator and the variable/parameter numerator
      matrices.

      Require matching compatible coefficient/matrix formats. Return false
      for rejected tokens, failed extraction, a nonpositive denominator or
      differing matrix row counts. Partial replacement can remain; this
      component loader does not validate the enclosing node's variable
      mappings.

      @satisfies PPL-SPEC-001502
    */
    bool ascii_load(std::istream& is);

    /*! \brief
      Returns the size in bytes of the memory managed by \p *this.

      \note
      No need for a \c total_memory_in_bytes() method, since
      class Tableau is a private inner class of PIP_Solution_Node.
    */
    /*!
      @satisfies PPL-SPEC-001505
    */
    memory_size_type external_memory_in_bytes() const;

    /*! \brief
      Returns \c true if and only if \p *this is well formed.

      @satisfies PPL-SPEC-001505
    */
    bool OK() const;
  }; // struct Tableau

  //! The parametric simplex tableau.
  Tableau tableau;

  /*! \brief
    A boolean vector for identifying the basic variables.

    Variable identifiers are numbered from 0 to <CODE>n+m-1</CODE>, where \p n
    is the number of columns in the simplex tableau corresponding to variables,
    and \p m is the number of rows.

    Indices from 0 to <CODE>n-1</CODE> correspond to the original variables.

    Indices from \p n to <CODE>n+m-1</CODE> correspond to the slack variables
    associated to the internal constraints, which do not strictly correspond
    to original constraints, since these may have been transformed to fit the
    standard form of the dual simplex.

    The value for <CODE>basis[i]</CODE> is:
     - \b true if variable \p i is basic,
     - \b false if variable \p i is nonbasic.
  */
  std::vector<bool> basis;

  /*! \brief
    A mapping between the tableau rows/columns and the original variables.

    The value of <CODE>mapping[i]</CODE> depends of the value of
    <CODE>basis[i]</CODE>.

     - If <CODE>basis[i]</CODE> is \b true, <CODE>mapping[i]</CODE>
       encodes the column index of variable \p i in the \p s matrix of
       the tableau.
     - If <CODE>basis[i]</CODE> is \b false, <CODE>mapping[i]</CODE>
       encodes the row index of variable \p i in the tableau.
  */
  std::vector<dimension_type> mapping;

  /*! \brief
    The variable identifiers associated to the rows of the simplex tableau.
  */
  std::vector<dimension_type> var_row;

  /*! \brief
    The variable identifiers associated to the columns of the simplex tableau.
  */
  std::vector<dimension_type> var_column;

  /*! \brief
    The variable number of the special inequality used for modeling
    equality constraints.

    The subset of equality constraints in a specific problem can be expressed
    as: \f$f_i(x,p) = 0 ; 1 \leq i \leq n\f$. As the dual simplex standard form
    requires constraints to be inequalities, the following constraints can be
    modeled as follows:

     - \f$f_i(x,p) \geq 0 ; 1 \leq i \leq n\f$

     - \f$\sum\limits_{i=1}^n f_i(x,p) \leq 0\f$

    The \p special_equality_row value stores the variable number of the
    specific constraint which is used to model the latter sum of
    constraints. If no such constraint exists, the value is set to \p 0.
  */
  dimension_type special_equality_row;

  /*! \brief
    The column index in the parametric part of the simplex tableau
    corresponding to the big parameter; \c not_a_dimension() if not set.
  */
  dimension_type big_dimension;

  /*!
    \brief The possible values for the sign of a parametric linear expression.

    @satisfies PPL-SPEC-001489
    @satisfies PPL-SPEC-001504
  */
  enum class Row_Sign : unsigned int {
    //! Not computed yet (default).
    UNKNOWN,
    //! All row coefficients are zero.
    ZERO,
    //! All nonzero row coefficients are positive.
    POSITIVE,
    //! All nonzero row coefficients are negative.
    NEGATIVE,
    //! The row contains both positive and negative coefficients.
    MIXED
  };
  using enum Row_Sign;

  //! A cache for computed sign values of constraint parametric RHS.
  std::vector<Row_Sign> sign;

  //! Parametric values for the solution.
  mutable std::vector<Linear_Expression> solution;

  //! An indicator for solution validity.
  mutable bool solution_valid;

  /*! \brief
    Classifies coefficient signs over nonnegative parameters, with an
    optional dominant one.

    A nonzero big-parameter coefficient determines the asymptotic sign
    first. Otherwise inspect constant and parameter coefficients: all zero
    gives ZERO, one nonzero sign gives POSITIVE or NEGATIVE, and both gives
    MIXED. Nonnegative inputs can make a one-sign row zero; the
    classification is not a proof of strict sign at every parameter point.
  */
  static Row_Sign row_sign(const Row& x,
                           dimension_type big_parameter_dimension);

protected:
  /*! \brief
    Copy constructor.

    @satisfies PPL-SPEC-001499

    \param y
    The source value used to initialize this object.
  */
  PIP_Solution_Node(const PIP_Solution_Node& y);

  /*!
    \brief A tag type to select the alternative copy constructor.

    @satisfies PPL-SPEC-001499
  */
  struct No_Constraints {};

  /*! \brief
    Alternative copy constructor.

    This constructor differs from the default copy constructor in that
    it will not copy the constraint system, nor the artificial parameters.
  */
  /*!
    @satisfies PPL-SPEC-001499

    \param y
    The source value used to initialize this object.
  */
  PIP_Solution_Node(const PIP_Solution_Node& y, No_Constraints);

  // PIP_Problem::ascii load() method needs access set_owner().
  friend bool PIP_Problem::ascii_load(std::istream& s);

  /*! \brief
    Sets the pointer to the PIP_Problem owning object.

    @satisfies PPL-SPEC-001498

    \param owner
    The object whose storage or state is borrowed.
  */
  void set_owner(const PIP_Problem* owner) override;

  /*! \brief
    Returns \c true if and only if all the nodes in the subtree
    rooted in \p *this is owned by \p *pip.

    \param owner
    The object whose storage or state is borrowed.
    \return
    \c true if and only if all the nodes in the subtree rooted in \p *this
    is owned by \p *pip.
  */
  /*!
    @satisfies PPL-SPEC-001498
  */
  bool check_ownership(const PIP_Problem* owner) const override;

  /*! \brief
    Incorporates new original coordinates and pending constraints into this
    leaf tableau.

    Require consistent old mappings and the owning problem's old/new
    extents. Insert original variables before slack identifiers and new
    original parameters before artificial columns. Translate strict integer
    inequalities by subtracting one; substitute existing variable rows, omit
    parameter-only rows already in the initial context and maintain the
    aggregate equality row. Recompute references after matrix growth;
    preserve bidirectional mappings and common scaling.

    \param pip
    The parametric integer programming problem owning the state.
    \param external_space_dim
    The number of problem-variable and parameter dimensions, excluding
    artificial parameters.
    \param first_pending_constraint
    The index of the first constraint not yet incorporated into the tableau.
    \param input_cs
    The complete input constraint sequence.
    \param parameters
    The set of dimensions interpreted as integer parameters.
  */
  void update_tableau(const PIP_Problem& pip,
                      dimension_type external_space_dim,
                      dimension_type first_pending_constraint,
                      const Constraint_Sequence& input_cs,
                      const Variables_Set& parameters) override;

  /*! \brief
    Materializes the solved leaf's decision formulas in original coordinate
    order.

    Require a complete integer solution tableau, correct parameter flags for
    every original coordinate and valid in-scope artificial columns. Every
    selected numerator must be exactly divisible by the positive
    denominator. Map original and artificial parameter ranks back to
    external indices, cache the resulting affine expressions and mark the
    cache valid only after completion. No formula is a feasible tuple
    outside the leaf's path guards.

    \param pip_dim_is_param
    Identifies which problem dimensions are parameters.
  */
  void update_solution(const std::vector<bool>& pip_dim_is_param) const;

  /*! \brief
    Materializes cached decision formulas using the live owner's parameter
    classification.

    Return immediately when the cache is valid. Otherwise require a
    compatible live owner and complete solved leaf; construct its original-
    coordinate parameter flags and delegate to the explicit-flag overload.
  */
  void update_solution() const;

  /*! \brief
    Solves this parametric tableau, returning its surviving or replacement
    subtree.

    Extend the inherited context with local artificial parameters and
    guards. Refine row signs, perform exact-scaled pivots, add integral cuts
    or split the parameter context as required by the selected heuristics.
    Preserve feasible zero faces and guards on surviving branches. This call
    may delete the receiver; the caller must replace its owning pointer with
    the returned node, or null for infeasibility. Returned branches retain
    context-relative lexicographic meaning; numerical/resource failures are
    not mathematical conclusions.

    @satisfies PPL-SPEC-001489
    @satisfies PPL-SPEC-001490
    @satisfies PPL-SPEC-001492
    @satisfies PPL-SPEC-001496

    \param pip
    The parametric integer programming problem owning the state.
    \param check_feasible_context
    Whether feasibility of the parameter context must be checked.
    \param context
    The context in which the operation is evaluated.
    \param params
    The dimensions interpreted as parameters.
    \param space_dim
    The dimension of the enclosing vector space.
    \param indent_level
    The indentation level of the emitted representation.
    \return
    The surviving or replacement solution subtree, or a null pointer for an
    infeasible branch.
  */
  PIP_Tree_Node* solve(const PIP_Problem& pip,
                       bool check_feasible_context,
                       const Matrix<Row>& context,
                       const Variables_Set& params,
                       dimension_type space_dim,
                       int indent_level) & override;

  /*! \brief
    Adds an integral tableau cut, introducing a floor parameter only when
    needed.

    Require a valid fractional row, positive shared denominator and matching
    parameter/context columns. Form modular remainders of that row. When its
    parametric part is fractional, reuse an identical in-scope artificial
    parameter or append a new floor parameter with the two defining integer
    inequalities. Extend tableau/context metadata consistently, then append
    the cut row and its mappings. Growth invalidates row borrows, which must
    be reacquired.

    \param index
    The index of the selected element or space dimension.
    \param parameters
    The set of dimensions interpreted as integer parameters.
    \param context
    The context in which the operation is evaluated.
    \param space_dimension
    The dimension of the enclosing vector space.
    \param indent_level
    The indentation level of the emitted representation.
  */
  void generate_cut(dimension_type index, Variables_Set& parameters,
                    Matrix<Row>& context, dimension_type& space_dimension,
                    int indent_level);

  //! Prints on \p s the tree rooted in \p *this.
  /*!
    \param s
    The stream to which the representation is written.
    \param indent
    The indentation width in characters.
    \param pip_dim_is_param
    Identifies which problem dimensions are parameters.
    \param first_art_dim
    The first artificial-parameter dimension.
  */
  void print_tree(std::ostream& s, int indent,
                  const std::vector<bool>& pip_dim_is_param,
                  dimension_type first_art_dim) const override;

}; // class PIP_Solution_Node


/*! \brief
  A tree node representing a decision in the space of solutions.

  @satisfies PPL-SPEC-001466
*/
class PIP_Decision_Node : public PIP_Tree_Node {
public:
  /*! \brief
    Returns a pointer to a dynamically-allocated copy of \p *this.

    @satisfies PPL-SPEC-001499

    \return
    A pointer to a dynamically-allocated copy of \p *this.
  */
  [[nodiscard("the caller owns the cloned subtree")]]
  PIP_Tree_Node* clone() const override;

  //! Destructor.
  ~PIP_Decision_Node() override;

  /*! \brief
    Returns \c true if and only if \p *this is well formed.

    @satisfies PPL-SPEC-001505

    \return
    \c true if and only if \p *this is well formed.
  */
  bool OK() const override;

  /*! \brief
    Returns \p this.

    @satisfies PPL-SPEC-001503
    @satisfies PPL-SPEC-001504

    \return
    \p this.
  */
  const PIP_Decision_Node* as_decision() const & override;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-001504 */
  const PIP_Decision_Node* as_decision() const && = delete;

  /*! \brief
    Returns 0, since \p this is not a solution node.

    @satisfies PPL-SPEC-001503
    @satisfies PPL-SPEC-001504

    \return
    0, since \p this is not a solution node.
  */
  const PIP_Solution_Node* as_solution() const & override;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-001504 */
  const PIP_Solution_Node* as_solution() const && = delete;

  /*! \brief
    Returns a const pointer to the \p b (true or false) branch of \p *this.

    A null pointer denotes an absent branch.  A nonnull pointer is borrowed:
    this node owns the child, which must not be deleted separately.
  */
  /*!
    @satisfies PPL-SPEC-001504

    \param b
    True to select the true branch; false to select the false branch.
    \return
    A const pointer to the b (true or false) branch of *this.
  */
  const PIP_Tree_Node* child_node(bool b) const &;

  /*! \brief
    Returns a pointer to the \p b (true or false) branch of \p *this.

    The same borrowing and ownership rules as for the const overload apply.
    This overload does not transfer ownership of the child.
  */
  /*!
    @satisfies PPL-SPEC-001504

    \param b
    True to select the true branch; false to select the false branch.
    \return
    A pointer to the b (true or false) branch of *this.
  */
  PIP_Tree_Node* child_node(bool b) &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-001504 */
  const PIP_Tree_Node* child_node(bool b) const && = delete;

  /*! \brief
    Dumps to \p s an ASCII representation of \p *this.

    @satisfies PPL-SPEC-001502

    \param s
    The stream to which the representation is written.
  */
  void ascii_dump(std::ostream& s) const;

  /*! \brief
    Replaces local data and recursively loads both owned branches.

    Retain the live owner association while constructing children. On
    complete input restore their parent links and check that a true child
    exists and a two-branch decision has exactly one guard. Failure can
    leave partially replaced owned children, safe for destruction but not
    interpretation.

    @satisfies PPL-SPEC-001502

    \param s
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-001505

    \return
    The total size in bytes of the memory occupied by \p *this.
  */
  memory_size_type total_memory_in_bytes() const override;
  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-001505

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const override;

private:
  /*! Checks this node's branching shape without traversing its children.
      @satisfies PPL-SPEC-001502
      @satisfies PPL-SPEC-001505
  */
  bool check_decision_invariants() const;

  // PIP_Solution_Node is allowed to use the constructor and methods.
  friend class PIP_Solution_Node;

  // PIP_Problem ascii load method needs access to private constructors.
  friend bool PIP_Problem::ascii_load(std::istream& s);

  //! Pointer to the "false" child of \p *this.
  PIP_Tree_Node* false_child;

  //! Pointer to the "true" child of \p *this.
  PIP_Tree_Node* true_child;

  /*! \brief
    Builds a decision node having \p fcp and \p tcp as child.

    The decision node will encode the structure
    "if \c cs then \p tcp else \p fcp",
    where the system of constraints \c cs is initially empty.

    \param owner
    Pointer to the owning PIP_Problem object; it may be null if and
    only if both children are null.

    \param fcp
    Pointer to "false" child; it may be null.

    \param tcp
    Pointer to "true" child; it may be null.

    \note
    If any of \p fcp or \p tcp is not null, then \p owner is required
    to be not null and equal to the owner of its non-null children;
    otherwise the behavior is undefined.
  */
  explicit PIP_Decision_Node(const PIP_Problem* owner,
                             PIP_Tree_Node* fcp,
                             PIP_Tree_Node* tcp);

  /*! \brief
    Sets the pointer to the PIP_Problem owning object.

    @satisfies PPL-SPEC-001498
  */
  void set_owner(const PIP_Problem* owner) override;

  /*! \brief
    Returns \c true if and only if all the nodes in the subtree
    rooted in \p *this is owned by \p *pip.
  */
  /*!
    @satisfies PPL-SPEC-001498
  */
  bool check_ownership(const PIP_Problem* owner) const override;

protected:
  //! Copy constructor.
  /*!
    \param y
    The source value used to initialize this object.
  */
  PIP_Decision_Node(const PIP_Decision_Node& y);

  /*! \brief
    Propagates pending original-coordinate and constraint updates to both
    existing branches.

    Require a valid true child and compatible live owner/context metadata.
    Update the true branch and then any false branch; failure may leave
    partial subtree updates.

    \param pip
    The parametric integer programming problem owning the state.
    \param external_space_dim
    The number of problem-variable and parameter dimensions, excluding
    artificial parameters.
    \param first_pending_constraint
    The index of the first constraint not yet incorporated into the tableau.
    \param input_cs
    The complete input constraint sequence.
    \param parameters
    The set of dimensions interpreted as integer parameters.
  */
  void update_tableau(const PIP_Problem& pip,
                      dimension_type external_space_dim,
                      dimension_type first_pending_constraint,
                      const Constraint_Sequence& input_cs,
                      const Variables_Set& parameters) override;

  /*! \brief
    Solves guarded children and preserves the context on every surviving
    branch.

    Lift local artificial parameters and conjoin the true guard; use its
    integer complement for the false child. Keep a surviving branch under
    its required guard, and remove guards only when implied by the inherited
    context. The call can delete this node and return null or a transferred
    replacement; the caller must update its owning pointer. Parent links and
    artificial-parameter scope must follow the returned subtree.

    \param pip
    The parametric integer programming problem owning the state.
    \param check_feasible_context
    Whether feasibility of the parameter context must be checked.
    \param context
    The context in which the operation is evaluated.
    \param params
    The dimensions interpreted as parameters.
    \param space_dim
    The dimension of the enclosing vector space.
    \param indent_level
    The indentation level of the emitted representation.
    \return
    Lift local artificial parameters and conjoin the true guard; use its
    integer complement for the false child. Keep a surviving branch under
    its required guard, and remove guards only when implied by the inherited
    context. The call can delete this node and return null or a transferred
    replacement; the caller must update its owning pointer. Parent links and
    artificial-parameter scope must follow the returned subtree.
  */
  PIP_Tree_Node* solve(const PIP_Problem& pip,
                       bool check_feasible_context,
                       const Matrix<Row>& context,
                       const Variables_Set& params,
                       dimension_type space_dim,
                       int indent_level) & override;

  //! Prints on \p s the tree rooted in \p *this.
  /*!
    \param s
    The stream to which the representation is written.
    \param indent
    The indentation width in characters.
    \param pip_dim_is_param
    Identifies which problem dimensions are parameters.
    \param first_art_dim
    The first artificial-parameter dimension.
  */
  void print_tree(std::ostream& s, int indent,
                  const std::vector<bool>& pip_dim_is_param,
                  dimension_type first_art_dim) const override;

}; // class PIP_Decision_Node

namespace IO_Operators {

/*! \brief
  Output operator: prints the solution tree rooted in \p x.

  \relates Parma_Polyhedra_Library::PIP_Tree_Node

  \param os
  The stream to which the representation is written.
  \param x
  The solution-tree node operand.
  \return
  The output stream, after insertion.
*/
/*!
  @satisfies PPL-SPEC-001505 */
std::ostream& operator<<(std::ostream& os, const PIP_Tree_Node& x);

/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::PIP_Tree_Node::Artificial_Parameter

  \param os
  The stream to which the representation is written.
  \param x
  The solution-tree node operand.
  \return
  The output stream, after insertion.
*/
/*!
  @satisfies PPL-SPEC-001501 */
std::ostream& operator<<(std::ostream& os,
                         const PIP_Tree_Node::Artificial_Parameter& x);

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library

#include "PIP_Tree_inlines.hh"

#endif // !defined(PPL_PIP_TREE_DEFS_HH)

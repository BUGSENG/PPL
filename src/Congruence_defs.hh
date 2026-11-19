/* Congruence class declaration.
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

#ifndef PPL_CONGRUENCE_DEFS_HH
#define PPL_CONGRUENCE_DEFS_HH 1

#include "Congruence_types.hh"

#include "Coefficient_defs.hh"
#include "Variable_defs.hh"

#include "Constraint_types.hh"
#include "Grid_types.hh"
#include "Scalar_Products_types.hh"
#include "Linear_Expression_defs.hh"
#include "Expression_Adapter_defs.hh"

#include <iosfwd>
#include <vector>

// These are declared here because they are friend of Congruence.
namespace Parma_Polyhedra_Library {

/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are equivalent.

  \relates Congruence
  @satisfies PPL-SPEC-000151

  \param x
  The congruence operand.
  \param y
  The congruence operand.
  \return
  <CODE>true</CODE> if and only if \p x and \p y are equivalent.
*/
bool
operator==(const Congruence& x, const Congruence& y);

/*! \brief
  Returns <CODE>false</CODE> if and only if \p x and \p y are equivalent.

  \relates Congruence
  @satisfies PPL-SPEC-000151

  \param x
  The congruence operand.
  \param y
  The congruence operand.
  \return
  <CODE>false</CODE> if and only if \p x and \p y are equivalent.
*/
bool
operator!=(const Congruence& x, const Congruence& y);

} // namespace Parma_Polyhedra_Library


/*! \brief
  A linear congruence.

  \ingroup PPL_CXX_interface
  An object of the class Congruence is a congruence:
  - \f$\cg = \sum_{i=0}^{n-1} a_i x_i + b = 0 \pmod m\f$

  where \f$n\f$ is the dimension of the space,
  \f$a_i\f$ is the integer coefficient of variable \f$x_i\f$,
  \f$b\f$ is the integer inhomogeneous term and \f$m\f$ is the integer modulus;
  if \f$m = 0\f$, then \f$\cg\f$ represents the equality congruence
  \f$\sum_{i=0}^{n-1} a_i x_i + b = 0\f$
  and, if \f$m \neq 0\f$, then the congruence \f$\cg\f$ is
  said to be a proper congruence.

  \par How to build a congruence
  Congruences \f$\pmod{1}\f$ are typically built by
  applying the congruence symbol `<CODE>\%=</CODE>'
  to a pair of linear expressions.
  Congruences with modulus \p m
  are typically constructed by building a congruence \f$\pmod{1}\f$
  using the given pair of linear expressions
  and then adding the modulus \p m
  using the modulus symbol is `<CODE>/</CODE>'.

  The space dimension of a congruence is defined as the maximum
  space dimension of the arguments of its constructor.

  \par
  In the following examples it is assumed that variables
  <CODE>x</CODE>, <CODE>y</CODE> and <CODE>z</CODE>
  are defined as follows:
  \code
  Variable x(0);
  Variable y(1);
  Variable z(2);
  \endcode

  \par Example 1
  The following code builds the equality congruence
  \f$3x + 5y - z = 0\f$, having space dimension \f$3\f$:
  \code
  Congruence eq_cg((3*x + 5*y - z %= 0) / 0);
  \endcode
  The following code builds the congruence
  \f$4x = 2y - 13 \pmod{1}\f$, having space dimension \f$2\f$:
  \code
  Congruence mod1_cg(4*x %= 2*y - 13);
  \endcode
  The following code builds the congruence
  \f$4x = 2y - 13 \pmod{2}\f$, having space dimension \f$2\f$:
  \code
  Congruence mod2_cg((4*x %= 2*y - 13) / 2);
  \endcode
  An unsatisfiable congruence on the zero-dimension space \f$\Rset^0\f$
  can be specified as follows:
  \code
  Congruence false_cg = Congruence::zero_dim_false();
  \endcode
  Equivalent, but more involved ways are the following:
  \code
  Congruence false_cg1((Linear_Expression::zero() %= 1) / 0);
  Congruence false_cg2((Linear_Expression::zero() %= 1) / 2);
  \endcode
  In contrast, the following code defines an unsatisfiable congruence
  having space dimension \f$3\f$:
  \code
  Congruence false_cg3((0*z %= 1) / 0);
  \endcode

  \par How to inspect a congruence
  Several methods are provided to examine a congruence and extract
  all the encoded information: its space dimension, its modulus
  and the value of its integer coefficients.

  \par Example 2
  The following code shows how it is possible to access the modulus
  as well as each of the coefficients.
  Given a congruence with linear expression \p e and modulus \p m
  (in this case \f$x - 5y + 3z = 4 \pmod{5}\f$), we construct a new
  congruence with the same modulus \p m but where the linear
  expression is \f$2 e\f$ (\f$2x - 10y + 6z = 8 \pmod{5}\f$).
  \code
  Congruence cg1((x - 5*y + 3*z %= 4) / 5);
  cout << "Congruence cg1: " << cg1 << endl;
  const Coefficient& m = cg1.modulus();
  if (m == 0)
    cout << "Congruence cg1 is an equality." << endl;
  else {
    Linear_Expression e;
    for (dimension_type i = cg1.space_dimension(); i-- > 0; )
      e += 2 * cg1.coefficient(Variable(i)) * Variable(i);
      e += 2 * cg1.inhomogeneous_term();
    Congruence cg2((e %= 0) / m);
    cout << "Congruence cg2: " << cg2 << endl;
  }
  \endcode
  The actual output could be the following:
  \code
  Congruence cg1: A - 5*B + 3*C %= 4 / 5
  Congruence cg2: 2*A - 10*B + 6*C %= 8 / 5
  \endcode
  Note that, in general, the particular output obtained can be
  syntactically different from the (semantically equivalent)
  congruence considered.

  @satisfies PPL-SPEC-000141
*/
class Parma_Polyhedra_Library::Congruence {
public:

  /*! \brief
    The representation used for new Congruences.

    \note The copy constructor and the copy constructor with specified size
    use the representation of the original object, so that it is
    indistinguishable from the original object.
  */
  static constexpr Representation default_representation = SPARSE;

  /*! \brief
    Constructs the 0 = 0 congruence with space dimension \p 0 .

    @satisfies PPL-SPEC-000142

    \param r
    The sparse or dense storage representation to use.
  */
  explicit Congruence(Representation r = default_representation);

  // Internal transfer into a container. The donor is destroyed or
  // restored before any descriptor operation can observe it.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Constructs the internal descriptor row with the kind, topology and
      affine payload required by its value contract.
    \param source Source row or descriptor retained under the selected
      transfer/copy contract.
    \param tag Selects the internal container-transfer construction.
    @satisfies PPL-SPEC-000141
  */
  #endif
  /* @satisfies PPL-SPEC-000141 */
  Congruence(Congruence& source, const Container_Transfer_Tag&) noexcept;

  /*! \brief
    Ordinary copy constructor.

    \note The new Congruence will have the same representation as \c cg,
          not default_representation, so that they are indistinguishable.

    @satisfies PPL-SPEC-000145

    \param cg
    The source congruence used to construct the object.
  */
  Congruence(const Congruence& cg);

  /*! \brief
    Copy constructor with specified representation.

    @satisfies PPL-SPEC-000145

    \param cg
    The source congruence used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  Congruence(const Congruence& cg, Representation r);

  /*! \brief
    Copy-constructs (modulo 0) from equality constraint \p c.

    \exception std::invalid_argument
    Thrown if \p c is an inequality.

    @satisfies PPL-SPEC-000144

    \param c
    The source constraint used to construct the object.
    \param r
    The sparse or dense storage representation to use.
  */
  explicit Congruence(const Constraint& c,
                      Representation r = default_representation);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000145
  */
  ~Congruence();

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-000145

    \param y
    The congruence operand.
    \return
    A reference to \p *this after the update.
  */
  Congruence& operator=(const Congruence& y) &;

  /*! \brief
    Returns the current representation of *this.

    @satisfies PPL-SPEC-000145

    \return
    The current representation of *this.
  */
  Representation representation() const;

  /*! \brief
    Converts *this to the specified representation.

    @satisfies PPL-SPEC-000145

    \param r
    The sparse or dense storage representation to use.
  */
  void set_representation(Representation r);

  /*! \brief
    Returns the maximum space dimension a Congruence can handle.

    @satisfies PPL-SPEC-000146

    \return
    The maximum space dimension a Congruence can handle.
  */
  static dimension_type max_space_dimension();

  /*! \brief
    Returns the dimension of the vector space enclosing \p *this.

    @satisfies PPL-SPEC-000146

    \return
    The dimension of the vector space enclosing \p *this.
  */
  dimension_type space_dimension() const;

  /*!
    @satisfies PPL-SPEC-000146 */
  void permute_space_dimensions(const std::vector<Variable>& cycles);

  //! The type of the (adapted) internal expression.
  typedef Expression_Adapter_Transparent<Linear_Expression> expr_type;
  /*! \brief
    Partial read access to the (adapted) internal expression.

    @satisfies PPL-SPEC-000147

    \return
    The expression of the selected object.
  */
  expr_type expression() const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-000147 */
  expr_type expression() const && = delete;

  /*! \brief
    Returns the coefficient of \p v in \p *this.

    \exception std::invalid_argument thrown if the index of \p v
    is greater than or equal to the space dimension of \p *this.

    @satisfies PPL-SPEC-000147

    \param v
    The value to inspect or modify.
    \return
    The coefficient of \p v in \p *this.
  */
  Coefficient_traits::const_reference coefficient(Variable v) const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-000147 */
  Coefficient_traits::const_reference coefficient(Variable v) const && = delete;

  /*! \brief
    Returns the inhomogeneous term of \p *this.

    @satisfies PPL-SPEC-000147

    \return
    The inhomogeneous term of \p *this.
  */
  Coefficient_traits::const_reference inhomogeneous_term() const &;

  //! Prevent borrowing from a temporary owner.
  /* @satisfies PPL-SPEC-000147 */
  Coefficient_traits::const_reference inhomogeneous_term() const && = delete;

  /*! \brief
    Returns a const reference to the modulus of \p *this.

    @satisfies PPL-SPEC-000147

    \return
    A const reference to the modulus of \p *this.
  */
  Coefficient_traits::const_reference modulus() const &;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-000147 */
  Coefficient_traits::const_reference modulus() const && = delete;

  /*! \brief
    Replaces the modulus with the nonnegative input entry value.

    Preserve the affine expression, dimension and storage. Zero selects
    equality. The input may borrow from this object; this operation does not
    multiply or normalize the expression.

    @satisfies PPL-SPEC-000148

    \param m
    The modulus defining the congruence.
  */
  void set_modulus(Coefficient_traits::const_reference m);

  /*! \brief
    Multiplies all the coefficients, including the modulus, by \p factor .

    @satisfies PPL-SPEC-000149

    \param factor
    The factor by which the selected quantity is scaled.
  */
  void scale(Coefficient_traits::const_reference factor);

  /*! \brief
    Substitutes the rational affine expression \p replacement_expr/\p
    denominator for \p v.

    For an entry congruence \f$E(x) \equiv 0 \pmod m\f$, with coefficient
    \f$a_v\f$ of \p v, the result has affine expression
    \f$q(E(x)-a_v x_v)+a_v\,\mathrm{replacement\_expr}(x)\f$ and modulus \f$q m\f$,
    where \f$q=\mathrm{denominator}>0\f$. If \f$a_v=0\f$, it is unchanged.
    A bounded profile retains this storage formula when its completed values
    fit. Otherwise it may admit an equivalent primitive row, reducing a
    proper constant modulo its modulus, if the reduced values fit.
    The public dimension and representation are preserved.

    The variable shall be in dimension and the independent source expression
    shall have dimension at most that of \p *this. The denominator shall not
    borrow from the target affine expression; it may borrow the entry modulus.
    Coefficient arithmetic shall satisfy the congruence arithmetic prerequisites.

    @satisfies PPL-SPEC-000152

    \param v
    The value to inspect or modify.
    \param replacement_expr
    The expression substituted for the selected variable.
    \param denominator
    The denominator used to interpret the supplied coefficients.
  */
  void affine_preimage(Variable v,
                       const Linear_Expression& replacement_expr,
                       Coefficient_traits::const_reference denominator);

  /*! \brief
    Multiplies the modulus by the absolute value of k, preserving affine
    coefficients.

    Use the factor's entry value, including a borrow from this object. Zero
    produces modulus zero and therefore equality; existing zero stays zero.
    No affine coefficient division takes place. Absolute-value and product
    intermediates must be representable.

    @satisfies PPL-SPEC-000148

    \param k
    The index of the selected element or space dimension.
    \return
    A reference to \p *this after the update.
  */
  Congruence&
  operator/=(Coefficient_traits::const_reference k) &;

  /*! \brief
    Returns <CODE>true</CODE> if and only if \p *this is a tautology
    (i.e., an always true congruence).

    A tautological congruence has one the following two forms:
    - an equality: \f$\sum_{i=0}^{n-1} 0 x_i + 0 == 0\f$; or
    - a proper congruence: \f$\sum_{i=0}^{n-1} 0 x_i + b \%= 0 / m\f$,
      where \f$b = 0 \pmod{m}\f$.

    @satisfies PPL-SPEC-000141

    \return
    <CODE>true</CODE> if and only if \p *this is a tautology (i.e., an
    always true congruence).
  */
  bool is_tautological() const;

  /*! \brief
    Returns <CODE>true</CODE> if and only if
    \p *this is inconsistent (i.e., an always false congruence).

    An inconsistent congruence has one of the following two forms:
    - an equality: \f$\sum_{i=0}^{n-1} 0 x_i + b == 0\f$
      where \f$b \neq 0\f$; or
    - a proper congruence: \f$\sum_{i=0}^{n-1} 0 x_i + b \%= 0 / m\f$,
      where \f$b \neq 0 \pmod{m}\f$.

    @satisfies PPL-SPEC-000141

    \return
    <CODE>true</CODE> if and only if \p *this is inconsistent (i.e., an
    always false congruence).
  */
  bool is_inconsistent() const;

  /*! \brief
    Returns <CODE>true</CODE> if the modulus is greater than zero.

    A congruence with a modulus of 0 is a linear equality.

    @satisfies PPL-SPEC-000141

    \return
    <CODE>true</CODE> if the modulus is greater than zero.
  */
  bool is_proper_congruence() const;

  /*! \brief
    Returns <CODE>true</CODE> if \p *this is an equality.

    A modulus of zero denotes a linear equality.

    @satisfies PPL-SPEC-000141

    \return
    <CODE>true</CODE> if \p *this is an equality.
  */
  bool is_equality() const;

  /*! \brief
    Constructs the shared dimension-zero false and integrality congruences.

    Publish both owned pointers only after both constructions succeed.
    Library setup owns balanced calling-thread initialization/finalization;
    incomplete construction releases temporary ownership.
  */
  static void initialize();

  /*! \brief
    Releases both shared congruence constants and clears their pointers.

    Require balanced successful initialization and no remaining borrowed
    constant uses in the owning thread.
  */
  static void finalize();

  /*! \brief
    Returns a reference to the true (zero-dimension space) congruence
    \f$0 = 1 \pmod{1}\f$, also known as the <EM>integrality
    congruence</EM>.

    @satisfies PPL-SPEC-000142

    \return
    A reference to the true (zero-dimension space) congruence \f$0 = 1
    \pmod{1}\f$, also known as the <EM>integrality congruence</EM>.
  */
  static const Congruence& zero_dim_integrality();

  /*! \brief
    Returns a reference to the false (zero-dimension space) congruence
    \f$0 = 1 \pmod{0}\f$.

    @satisfies PPL-SPEC-000142

    \return
    The shared unsatisfiable zero-dimensional constraint.
  */
  static const Congruence& zero_dim_false();

  /*! \brief
    Returns the congruence \f$e1 = e2 \pmod{1}\f$.

    @satisfies PPL-SPEC-000143

    \param e1
    The linear expression operand.
    \param e2
    The linear expression operand.
    \param r
    The sparse or dense storage representation to use.
    \return
    The congruence \f$e1 = e2 \pmod{1}\f$.
  */
  static Congruence
  create(const Linear_Expression& e1, const Linear_Expression& e2,
         Representation r = default_representation);

  /*! \brief
    Returns the congruence \f$e = n \pmod{1}\f$.

    @satisfies PPL-SPEC-000143

    \param e
    The linear expression operand.
    \param n
    The scalar coefficient used by the operation.
    \param r
    The sparse or dense storage representation to use.
    \return
    The congruence \f$e = n \pmod{1}\f$.
  */
  static Congruence
  create(const Linear_Expression& e, Coefficient_traits::const_reference n,
         Representation r = default_representation);

  /*! \brief
    Returns the congruence \f$n = e \pmod{1}\f$.

    @satisfies PPL-SPEC-000143

    \param n
    The scalar coefficient used by the operation.
    \param e
    The linear expression operand.
    \param r
    The sparse or dense storage representation to use.
    \return
    The congruence \f$n = e \pmod{1}\f$.
  */
  static Congruence
  create(Coefficient_traits::const_reference n, const Linear_Expression& e,
         Representation r = default_representation);

  /*! \brief
    Returns a lower bound to the total size in bytes of the memory
    occupied by \p *this.

    @satisfies PPL-SPEC-000155

    \return
    A lower bound to the total size in bytes of the memory occupied by \p
    *this.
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
    Checks that the stored modulus is nonnegative.

    Require a live inspectable coefficient. This check does not establish
    normalization, validate expression storage or prove that a conjunction
    is satisfiable.

    @satisfies PPL-SPEC-000155

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

  /*! \fn void ascii_dump(std::ostream& s) const
      \brief Exports the full affine row, marker m and the nonnegative modulus.

      Use compatible numeric formats for reloading. Preserve source fields;
      stream failure follows its state and exception mask.
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads an affine expression and its modulus from a compatible ASCII
    record.

    A compatible complete record replaces expression, dimension and modulus
    while retaining destination storage. Failed extraction or a wrong marker
    can leave partial replacement. Reestablish a complete valid value before
    further operations that require a valid congruence.

    @satisfies PPL-SPEC-000153
    @satisfies PPL-SPEC-000154

    \param s
    The stream from which the representation is read.
    \return
    \c true if a complete valid representation was read; \c false otherwise.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000145

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Congruence& y) noexcept;

  /*! \brief
    Copy-constructs with the specified space dimension.

    \note The new Congruence will have the same representation as \c cg,
          not default_representation, for consistency with the copy
          constructor.

    @satisfies PPL-SPEC-000146

    \param cg
    The source congruence used to construct the object.
    \param new_space_dimension
    The new dimension of the enclosing vector space.
  */
  Congruence(const Congruence& cg, dimension_type new_space_dimension);

  /*! \brief
    Copy-constructs with the specified space dimension and representation.

    @satisfies PPL-SPEC-000146

    \param cg
    The source congruence used to construct the object.
    \param new_space_dimension
    The new dimension of the enclosing vector space.
    \param r
    The sparse or dense storage representation to use.
  */
  Congruence(const Congruence& cg, dimension_type new_space_dimension,
             Representation r);

  /*! \brief
    Copy-constructs (modulo 0) from equality constraint \p c, with the
    specified space dimension and (optional) representation.

    \exception std::invalid_argument
    Thrown if \p c is an inequality.

    @satisfies PPL-SPEC-000144

    \param c
    The source constraint used to construct the object.
    \param new_space_dimension
    The new dimension of the enclosing vector space.
    \param r
    The sparse or dense storage representation to use.
  */
  Congruence(const Constraint& c, dimension_type new_space_dimension,
             Representation r = default_representation);

  /*! \brief
    Constructs from Linear_Expression \p le, using modulus \p m.

    Builds a congruence with modulus \p m, stealing the coefficients
    from \p le.

    \note The new Congruence will have the same representation as \c le.

    \param le
    The Linear_Expression holding the coefficients.

    \param m
    The modulus for the congruence, which must be zero or greater.

    @satisfies PPL-SPEC-000143
  */
  Congruence(Linear_Expression& le,
             Coefficient_traits::const_reference m, Recycle_Input);

  /*! \brief
    Swaps the coefficients of the variables \p v1 and \p v2 .

    @satisfies PPL-SPEC-000146

    \param v1
    The first selected variable.
    \param v2
    The second selected variable.
  */
  void swap_space_dimensions(Variable v1, Variable v2);

  /*! \brief
    Sets the space dimension by \p n , adding or removing coefficients as
    needed.

    @satisfies PPL-SPEC-000146

    \param n
    The requested number of space dimensions.
  */
  void set_space_dimension(dimension_type n);

  /*! \brief
    Shift by \p n positions the coefficients of variables, starting from the
    coefficient of \p v.

    This increases the space dimension by \p n.

    @satisfies PPL-SPEC-000146

    \param v
    The value to inspect or modify.
    \param n
    The requested number of space dimensions.
  */
  void shift_space_dimensions(Variable v, dimension_type n);

  /*! \brief
    Normalizes the signs.

    The signs of the coefficients and the inhomogeneous term are
    normalized, leaving the first non-zero homogeneous coefficient
    positive.

    @satisfies PPL-SPEC-000150
  */
  void sign_normalize();

  /*! \brief
    Normalizes the expression sign and its constant residue.

    Make the first nonzero homogeneous coefficient positive. For positive
    modulus m, replace the constant with its residue in [0,m), including
    zero. A modulus-zero equality has no constant-residue reduction.

    @satisfies PPL-SPEC-000150
  */
  void normalize();

  /*! \brief
    Normalizes sign/residue and removes common factors with the modulus.

    Divide the complete expression and modulus by their common greatest
    divisor when greater than one. Preserve the satisfying set and
    dimension. This does not give a unique syntax for every tautology or
    inconsistency; semantic equality handles constant truth separately.

    @satisfies PPL-SPEC-000150
  */
  void strong_normalize();

private:
  /*! \brief
    Holds (between class initialization and finalization) a pointer to
    the false (zero-dimension space) congruence \f$0 = 1 \pmod{0}\f$.
  */
  static PPL_TLS const Congruence* zero_dim_false_p;

  /*! \brief
    Holds (between class initialization and finalization) a pointer to
    the true (zero-dimension space) congruence \f$0 = 1 \pmod{1}\f$,
    also known as the <EM>integrality congruence</EM>.
  */
  static PPL_TLS const Congruence* zero_dim_integrality_p;

  Linear_Expression expr;

  Coefficient modulus_;

  /*! \brief
    Compares cross-products of one coefficient and the opposite modulus.

    Require v in both dimensions; compare the products exactly without
    requiring them to fit Coefficient. The predicate
    alone is not complete congruence equivalence; in particular both zero
    moduli make the cross-products zero independently of the coefficients.
  @satisfies PPL-SPEC-001307
  */
  bool is_equal_at_dimension(Variable v,
                             const Congruence& cg) const;

  /*! \brief
    Throws a <CODE>std::invalid_argument</CODE> exception containing
    error message \p message.
  */
  void
  throw_invalid_argument(const char* method, const char* message) const;

  /*! \brief
    Throws a <CODE>std::invalid_argument</CODE> exception containing
    the appropriate error message.
  */
  void
  throw_dimension_incompatible(const char* method,
                               const char* v_name,
                               Variable v) const;

  friend bool
  operator==(const Congruence& x, const Congruence& y);

  friend bool
  operator!=(const Congruence& x, const Congruence& y);

  friend class Scalar_Products;
  friend class Grid;
};

namespace Parma_Polyhedra_Library {

namespace IO_Operators {

//! Output operators.

/*! \relates Parma_Polyhedra_Library::Congruence
  @satisfies PPL-SPEC-000154

  \param s
  The stream to which the representation is written.
  \param c
  The congruence operand.
  \return
  The output stream, after insertion.
*/
std::ostream&
operator<<(std::ostream& s, const Congruence& c);

} // namespace IO_Operators

/*! \brief
  Returns the congruence \f$e1 = e2 \pmod{1}\f$.

  \relates Congruence
  @satisfies PPL-SPEC-000143

  \param e1
  The linear expression operand.
  \param e2
  The linear expression operand.
  \return
  The congruence \f$e1 = e2 \pmod{1}\f$.
*/
Congruence
operator%=(const Linear_Expression& e1, const Linear_Expression& e2);

/*! \brief
  Returns the congruence \f$e = n \pmod{1}\f$.

  \relates Congruence
  @satisfies PPL-SPEC-000143

  \param e
  The linear expression operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  The congruence \f$e = n \pmod{1}\f$.
*/
Congruence
operator%=(const Linear_Expression& e, Coefficient_traits::const_reference n);

/*! \brief
  Returns a copy of \p cg, multiplying \p k into the copy's modulus.

  If \p cg represents the congruence \f$ e_1 = e_2
    \pmod{m}\f$, then the result represents the
    congruence \f$ e_1 = e_2 \pmod{mk}\f$.
  \relates Congruence

  @satisfies PPL-SPEC-000148

  \param cg
  The congruence operand.
  \param k
  The index of the selected element or space dimension.
  \return
  A copy of \p cg, multiplying \p k into the copy's modulus.
*/
Congruence
operator/(const Congruence& cg, Coefficient_traits::const_reference k);

/*! \brief
  Creates a congruence from \p c, with \p m as the modulus.

  \relates Congruence
  @satisfies PPL-SPEC-000144

  \param c
  The constraint operand.
  \param m
  The modulus defining the congruence.
  \return
  The quotient.
*/
Congruence
operator/(const Constraint& c, Coefficient_traits::const_reference m);

/*! \relates Congruence
  @satisfies PPL-SPEC-000145
*/
void
swap(Congruence& x, Congruence& y) noexcept;

} // namespace Parma_Polyhedra_Library

#include "Congruence_inlines.hh"

#endif // !defined(PPL_CONGRUENCE_DEFS_HH)

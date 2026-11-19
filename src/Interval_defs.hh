/* Declarations for the Interval class and its constituents.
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

#ifndef PPL_INTERVAL_DEFS_HH
#define PPL_INTERVAL_DEFS_HH 1

#include "Interval_types.hh"
#include "globals_defs.hh"
#include "assign_or_swap.hh"
#include "intervals_defs.hh"
#include "Interval_Info_defs.hh"
#include <iosfwd>
#include <memory>
#include <type_traits>

namespace Parma_Polyhedra_Library {

/*!
  @satisfies PPL-SPEC-001018
  @satisfies PPL-SPEC-001020
*/
enum Ternary { T_YES, T_NO, T_MAYBE };

/*! \brief Returns conservative logical flags for two endpoint outcomes.

  Numerical endpoint outcomes alone do not establish an interval shape,
  equality to the receiver's preceding set, or exactness of a set operation.
  The arguments retain their numerical-result meaning and are not interpreted
  as logical interval flags.

  \return I_ANY, without an exactness, change or singularity claim.
  @satisfies PPL-SPEC-000681
*/
inline I_Result
combine(Result, Result) {
  return I_ANY;
}

/*! @satisfies PPL-SPEC-000701 */
struct Interval_Base {
};

using namespace Boundary_NS;
using namespace Interval_NS;

/*! @satisfies PPL-SPEC-000701 */
template <typename T, typename Enable = void>
struct Is_Singleton : public Is_Native_Or_Checked<T> {};

// Retain implicit const-reference conversions, including user-defined ones.
/*! @satisfies PPL-SPEC-000701 */
template <typename T>
struct Is_Interval
  : public std::is_convertible<const T&, const Interval_Base&> {};

/*! @satisfies PPL-SPEC-000701 Classifies scalar singleton sources. */
template <typename T>
concept Interval_Singleton = bool(Is_Singleton<T>::value);

/*! @satisfies PPL-SPEC-000701 Classifies interval-tag conversions. */
template <typename T>
concept Interval_Like = bool(Is_Interval<T>::value);

/*! @satisfies PPL-SPEC-000701 Classifies interval or scalar operands. */
template <typename T>
concept Interval_Source =
  bool(Is_Singleton<T>::value || Is_Interval<T>::value);

/*! @satisfies PPL-SPEC-000718 Classifies constraint-tag conversions. */
template <typename T>
concept Interval_Constraint_Source =
  std::is_convertible_v<const T&, const I_Constraint_Base&>;

namespace Implementation {

// Match the operation performed by the forwarding constructor. Defer lookup
// until the target interval and its assignment overloads are complete.
template <typename To, typename From>
concept Interval_Assignable_Source = requires(To& to, const From& from) {
  to.assign(from);
};

} // namespace Implementation

/*! \brief
  A generic, not necessarily closed, possibly restricted interval.

  \ingroup PPL_CXX_interface
  The class template type parameter \p Boundary represents the type
  of the interval boundaries, and can be chosen, among other possibilities,
  within one of the following number families:

  - a bounded precision native integer type (that is,
    from <CODE>signed char</CODE> to <CODE>long long</CODE>
    and from <CODE>int8_t</CODE> to <CODE>int64_t</CODE>);
  - a bounded precision floating point type (<CODE>float</CODE>,
    <CODE>double</CODE> or <CODE>long double</CODE>);
  - an unbounded integer or rational type, as provided by the C++ interface
    of GMP (<CODE>mpz_class</CODE> or <CODE>mpq_class</CODE>).

  The class template type parameter \p Info allows to control a number
  of features of the class, among which:

  - the ability to support open as well as closed boundaries;
  - the ability to represent empty intervals in addition to nonempty ones;
  - the ability to represent intervals of extended number families
    that contain positive and negative infinities;

  Integer endpoint storage does not discard noninteger interior points.
  The represented interval is determined by endpoint predicates and metadata.
  Returned I_Result flags assert only established logical shape/status claims;
  they are distinct from scalar Result relations and may remain conservative.

  @satisfies PPL-SPEC-000701 Owns boundary/metadata values and supplies implicit independent copying.
*/
template <typename Boundary, typename Info>

class Interval : public Interval_Base, private Info {
private:
  static_assert(!Info::store_special
                || !std::numeric_limits<Boundary>::has_infinity,
                "store_special is meaningless"
                " when boundary type may contains infinity");
public:
  typedef Boundary boundary_type;
  typedef Info info_type;

  typedef Interval_NS::Property Property;

  /*! \brief
    Assigns the source set through the receiving endpoint policy.

    @satisfies PPL-SPEC-000711

    \param x
    The first input value.
    \return
    A reference to \p *this after the update.
  */
  template <Interval_Source T>
  Interval&
  operator=(const T& x) {
    assign(x);
    return *this;
  }

  /*! \brief Delegates to add_assign(*this,x) and returns this interval.

    The arithmetic member supplies endpoint, policy and rounding conditions.
    This operator discards its logical I_Result flags.

    \param x
    The first input value.
    \return
    A reference to \p *this after the update.
  @satisfies PPL-SPEC-000733
  */
  template <Interval_Source T>
  Interval&
  operator+=(const T& x) {
    add_assign(*this, x);
    return *this;
  }

  /*! \brief Delegates to sub_assign(*this,x) and returns this interval.

    The arithmetic member supplies endpoint, policy and rounding conditions.
    This operator discards its logical I_Result flags.

    \param x
    The first input value.
    \return
    A reference to \p *this after the update.
  @satisfies PPL-SPEC-000733
  */
  template <Interval_Source T>
  Interval&
  operator-=(const T& x) {
    sub_assign(*this, x);
    return *this;
  }

  /*! \brief Delegates to mul_assign(*this,x) and returns this interval.

    The arithmetic member supplies endpoint, policy and rounding conditions.
    This operator discards its logical I_Result flags.

    \param x
    The first input value.
    \return
    A reference to \p *this after the update.
  @satisfies PPL-SPEC-000733
  */
  template <Interval_Source T>
  Interval&
  operator*=(const T& x) {
    mul_assign(*this, x);
    return *this;
  }

  /*! \brief Delegates to div_assign(*this,x) and returns this interval.

    The arithmetic member supplies endpoint, policy and rounding conditions.
    This operator discards its logical I_Result flags.

    \param x
    The first input value.
    \return
    A reference to \p *this after the update.
  @satisfies PPL-SPEC-000733
  */
  template <Interval_Source T>
  Interval&
  operator/=(const T& x) {
    div_assign(*this, x);
    return *this;
  }

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000706 Exchanges both owned endpoints and metadata.

    \param y
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Interval& y);

  /*! \brief
    Returns a reference to the corresponding owned storage object.

    @satisfies PPL-SPEC-000702

    \return
    A reference to the corresponding owned storage object.
  */
  Info& info() & {
    return *this;
  }

  /*! \brief
    Returns a reference to the corresponding owned storage object.

    @satisfies PPL-SPEC-000702

    \return
    A reference to the corresponding owned storage object.
  */
  const Info& info() const & {
    return *this;
  }

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-000702 */
  const Info& info() const && = delete;

  /*! \brief
    Returns a reference to the corresponding owned storage object.

    @satisfies PPL-SPEC-000702

    \return
    A reference to the corresponding owned storage object.
  */
  Boundary& lower() & {
    return lower_;
  }

  /*! \brief
    Returns a reference to the corresponding owned storage object.

    @satisfies PPL-SPEC-000702

    \return
    A reference to the corresponding owned storage object.
  */
  const Boundary& lower() const & {
    return lower_;
  }

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-000702 */
  const Boundary& lower() const && = delete;

  /*! \brief
    Returns a reference to the corresponding owned storage object.

    @satisfies PPL-SPEC-000702

    \return
    A reference to the corresponding owned storage object.
  */
  Boundary& upper() & {
    return upper_;
  }

  /*! \brief
    Returns a reference to the corresponding owned storage object.

    @satisfies PPL-SPEC-000702

    \return
    A reference to the corresponding owned storage object.
  */
  const Boundary& upper() const & {
    return upper_;
  }

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-000702 */
  const Boundary& upper() const && = delete;

  /*! \brief
    Returns a lower-bound constraint with a snapshot of endpoint inclusion.

    Require a nonempty initialized interval. Metadata infinity returns an
    unconstrained relation whose cutoff must not be read. Otherwise the
    default cutoff criterion copies fast values and borrows slow ones; a
    borrow reflects later boundary changes and must not outlive this
    interval. The returned relation itself does not follow later metadata
    changes.

    @satisfies PPL-SPEC-000707

    \return
    A lower-bound constraint with a snapshot of endpoint inclusion.
  */
  I_Constraint<boundary_type> lower_constraint() const {
    PPL_ASSERT(!is_empty());
    if (info().get_boundary_property(LOWER, SPECIAL)) {
      return I_Constraint<boundary_type>();
    }
    return i_constraint(lower_is_open() ? GREATER_THAN : GREATER_OR_EQUAL,
                        lower(), true);
  }
  /*! \brief
    Returns an upper-bound constraint with a snapshot of endpoint inclusion.

    Require a nonempty initialized interval. Metadata infinity returns an
    unconstrained relation without a meaningful cutoff. The default storage
    criterion may borrow the owned upper boundary rather than copy it; such
    a constraint must not outlive its referent. Its relation remains a
    snapshot.

    @satisfies PPL-SPEC-000707

    \return
    An upper-bound constraint with a snapshot of endpoint inclusion.
  */
  I_Constraint<boundary_type> upper_constraint() const {
    PPL_ASSERT(!is_empty());
    if (info().get_boundary_property(UPPER, SPECIAL)) {
      return I_Constraint<boundary_type>();
    }
    return i_constraint(upper_is_open() ? LESS_THAN : LESS_OR_EQUAL,
                        upper(), true);
  }

  /*! \brief
    Classifies the initialized interval and its endpoint domain.

    @satisfies PPL-SPEC-000703

    \return
    \c true if the object is empty; \c false otherwise.
  */
  bool is_empty() const {
    return lt(UPPER, upper(), info(), LOWER, lower(), info());
  }

  /*! \brief
    Trusts definite logical shape claims and otherwise inspects the
    endpoints.

    @satisfies PPL-SPEC-000708

    \param r
    The arithmetic result or relation flags to inspect.
    \return
    \c true if the initialized interval is empty; \c false otherwise.
  */
  bool check_empty(I_Result r) const {
    return ((r & I_ANY) == I_EMPTY)
      || (((r & I_ANY) != I_NOT_EMPTY) && is_empty());
  }

  /*! \brief
    Classifies the initialized interval and its endpoint domain.

    @satisfies PPL-SPEC-000703

    \return
    \c true if the object is singleton; \c false otherwise.
  */
  bool is_singleton() const {
    return eq(LOWER, lower(), info(), UPPER, upper(), info());
  }

  /*! \brief
    Classifies the initialized interval and its endpoint domain.

    @satisfies PPL-SPEC-000703

    \return
    \c true if the lower endpoint is excluded; \c false otherwise.
  */
  bool lower_is_open() const {
    PPL_ASSERT(OK());
    return is_open(LOWER, lower(), info());
  }

  /*! \brief
    Classifies the initialized interval and its endpoint domain.

    @satisfies PPL-SPEC-000703

    \return
    \c true if the upper endpoint is excluded; \c false otherwise.
  */
  bool upper_is_open() const {
    PPL_ASSERT(OK());
    return is_open(UPPER, upper(), info());
  }

  /*! \brief
    Classifies the initialized interval and its endpoint domain.

    @satisfies PPL-SPEC-000703

    \return
    \c true if the lower endpoint is its natural negative infinity; \c false
    otherwise.
  */
  bool lower_is_boundary_infinity() const {
    PPL_ASSERT(OK());
    return Boundary_NS::is_boundary_infinity(LOWER, lower(), info());
  }

  /*! \brief
    Classifies the initialized interval and its endpoint domain.

    @satisfies PPL-SPEC-000703

    \return
    \c true if the upper endpoint is its natural positive infinity; \c false
    otherwise.
  */
  bool upper_is_boundary_infinity() const {
    PPL_ASSERT(OK());
    return Boundary_NS::is_boundary_infinity(UPPER, upper(), info());
  }

  /*! \brief
    Classifies the initialized interval and its endpoint domain.

    @satisfies PPL-SPEC-000703

    \return
    \c true if the lower endpoint is the endpoint domain's infimum; \c false
    otherwise.
  */
  bool lower_is_domain_inf() const {
    PPL_ASSERT(OK());
    return Boundary_NS::is_domain_inf(LOWER, lower(), info());
  }

  /*! \brief
    Classifies the initialized interval and its endpoint domain.

    @satisfies PPL-SPEC-000703

    \return
    \c true if the upper endpoint is the endpoint domain's supremum; \c
    false otherwise.
  */
  bool upper_is_domain_sup() const {
    PPL_ASSERT(OK());
    return Boundary_NS::is_domain_sup(UPPER, upper(), info());
  }

  /*! \brief
    Classifies the initialized interval and its endpoint domain.

    @satisfies PPL-SPEC-000703

    \return
    \c true if the object is bounded; \c false otherwise.
  */
  bool is_bounded() const {
    PPL_ASSERT(OK());
    return !lower_is_boundary_infinity() && !upper_is_boundary_infinity();
  }

  /*! \brief Checks carrier extent and membership of admitted endpoint values.
      @satisfies PPL-SPEC-000703

    \return
    \c true if the object is universe; \c false otherwise.
  */
  bool is_universe() const {
    PPL_ASSERT(OK());
    if constexpr (!Info::store_open
                  || (!Info::may_contain_infinity
                      && (Info::store_special
                          || std::numeric_limits<Boundary>::has_infinity))) {
      return lower_is_domain_inf() && upper_is_domain_sup();
    }
    return lower_is_domain_inf() && upper_is_domain_sup()
      && !lower_is_open() && !upper_is_open();
  }

  /*! \brief
    Enlarges the lower endpoint to the carrier extent.

    @satisfies PPL-SPEC-000720

    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  I_Result lower_extend() {
    info().clear_boundary_properties(LOWER);
    (void) set_unbounded(LOWER, lower(), info());
    return I_ANY;
  }

  /*! \brief
    Enlarges the lower endpoint using an admitted lower constraint.

    Accept equality or a lower inequality, with strictness selecting
    endpoint openness. An unconstrained relation extends to the lower
    carrier extent; a false relation leaves the interval unchanged.
    Otherwise retain the less restrictive of the old and supplied lower
    cuts. The cutoff must remain stable during mutation.

    @satisfies PPL-SPEC-000720

    \param c
    The coefficient or constraint operand.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Constraint_Source C>
  I_Result
  lower_extend(const C& c);

  /*! \brief
    Enlarges the upper endpoint to the carrier extent.

    @satisfies PPL-SPEC-000720

    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  I_Result upper_extend() {
    info().clear_boundary_properties(UPPER);
    (void) set_unbounded(UPPER, upper(), info());
    return I_ANY;
  }

  /*! \brief
    Enlarges the upper endpoint using an admitted upper constraint.

    Accept equality or an upper inequality, with strictness selecting
    endpoint openness. An unconstrained relation extends to the upper
    carrier extent; a false relation leaves the interval unchanged.
    Otherwise retain the less restrictive of the old and supplied upper
    cuts. The cutoff must remain stable during mutation.

    @satisfies PPL-SPEC-000720

    \param c
    The coefficient or constraint operand.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Constraint_Source C>
  I_Result
  upper_extend(const C& c);

  /*! \brief
    Constructs the ordinary constraint universe.

    @satisfies PPL-SPEC-000718

    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  I_Result build() {
    return assign(UNIVERSE);
  }

  /*! \brief
    Builds an outward ordinary-real enclosure of one constraint.

    Equality and ordered comparisons use the selected endpoint conversion
    and openness capabilities. A disequality may need its interval hull,
    retaining the puncture. Unconstrained and false/special relations follow
    the declared ordinary-real protocol without reading unused cutoffs. The
    constraint and any borrowed cutoff must remain stable throughout
    replacement.

    @satisfies PPL-SPEC-000718

    \param c
    The coefficient or constraint operand.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Constraint_Source C>
  I_Result
  build(const C& c) {
    Relation_Symbol rs{};
    switch (c.rel()) {
    case V_LGE:
    case V_GT_MINUS_INFINITY:
    case V_LT_PLUS_INFINITY:
      return assign(UNIVERSE);
    case V_LT:
    case V_LE:
    case V_GT:
    case V_GE:
    case V_EQ:
    case V_NE:
      (void) assign(UNIVERSE);
      rs = static_cast<Relation_Symbol>(c.rel());
      return refine_existential(rs, c.value());
    default:
      return assign(EMPTY);
    }
  }

  /*! \brief
    Intersects the two single-constraint interval enclosures.

    An unconstrained relation is neutral; a NaN relation gives empty without
    cutoff access. Otherwise build the first enclosure and refine with the
    second. Exact conjunction requires exact conversions, supported openness
    and interval-valued individual predicates; an earlier disequality hull
    may retain its removed point. Both cutoff sources must remain stable.

    @satisfies PPL-SPEC-000718

    \param c1
    The coefficient multiplying the first operand.
    \param c2
    The coefficient multiplying the second operand.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Constraint_Source C1, Interval_Constraint_Source C2>
  I_Result
  build(const C1& c1, const C2& c2) {
    switch (c1.rel()) {
    case V_LGE:
      return build(c2);
    case V_NAN:
      return assign(EMPTY);
    default:
      break;
    }
    switch (c2.rel()) {
    case V_LGE:
      return build(c1);
    case V_NAN:
      return assign(EMPTY);
    default:
      break;
    }
    (void) build(c1);
    const I_Result r = add_constraint(c2);
    return r - (I_CHANGED | I_UNCHANGED);
  }

  /*! \brief
    Refines this interval with the outward abstraction of c.

    Build a temporary interval for the ordinary-real constraint, then
    intersect it with the receiver. Preserve all receiver values satisfying
    the constraint. Exactness depends on endpoint conversion, openness and
    the abstraction; an interior disequality cannot generally remove its
    point from an interval hull.

    @satisfies PPL-SPEC-000719

    \param c
    The coefficient or constraint operand.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Constraint_Source C>
  I_Result
  add_constraint(const C& c) {
    Interval x;
    (void) x.build(c);
    return intersect_assign(x);
  }

  /*! \brief
    Establishes the selected empty set or entire numerical carrier.

    Clear metadata before constructing EMPTY as reversed finite bounds or
    UNIVERSE from the carrier extents. The receiving policy must admit the
    selected value; a universe with a bounded carrier can have finite
    limiting endpoints. Return established logical result flags.

    @satisfies PPL-SPEC-000711

    \param e
    The expression operand.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  I_Result assign(Degenerate_Element e) {
    I_Result r{};
    info().clear();
    switch (e) {
    case EMPTY:
      lower_ = 1;
      upper_ = 0;
      r = I_EMPTY | I_EXACT;
      break;
    case UNIVERSE:
      (void) set_unbounded(LOWER, lower(), info());
      (void) set_unbounded(UPPER, upper(), info());
      r = I_UNIVERSE | I_EXACT;
      break;
    default:
      PPL_UNREACHABLE;
      r = I_EMPTY;
      break;
    }
    PPL_ASSERT(OK());
    return r;
  }

  /*! \brief
    Assigns an admitted included-infinity singleton.

    The typed marker must select negative or positive infinity and the
    receiving policy must admit that value as an element. Set both endpoints
    using the corresponding directed boundary operations; a metadata
    infinity used only for unbounded finite intervals is a different
    meaning.

    @satisfies PPL-SPEC-000711

    \param x
    The first input value.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Special_Marker From>
  I_Result
  assign(const From&) {
    info().clear();
    Result rl;
    Result ru;
    switch (From::vclass) {
    case VC_MINUS_INFINITY:
      rl = Boundary_NS::set_minus_infinity(LOWER, lower(), info());
      ru = Boundary_NS::set_minus_infinity(UPPER, upper(), info());
      break;
    case VC_PLUS_INFINITY:
      rl = Boundary_NS::set_plus_infinity(LOWER, lower(), info());
      ru = Boundary_NS::set_plus_infinity(UPPER, upper(), info());
      break;
    default:
      PPL_UNREACHABLE;
      rl = V_NAN;
      ru = V_NAN;
      break;
    }
    PPL_ASSERT(OK());
    return combine(rl, ru);
  }

  /*! \brief
    Establishes the interval between admitted included infinities.

    @satisfies PPL-SPEC-000711

    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  I_Result set_infinities() {
    info().clear();
    Result rl = Boundary_NS::set_minus_infinity(LOWER, lower(), info());
    Result ru = Boundary_NS::set_plus_infinity(UPPER, upper(), info());
    PPL_ASSERT(OK());
    return combine(rl, ru);
  }

  /*! \brief
    Preserves the policy-specific closure and endpoint-exclusion meaning.

    @satisfies PPL-SPEC-000705

    \return
    \c true if the object is always topologically closed; \c false
    otherwise.
  */
  static bool is_always_topologically_closed() {
    return !Info::store_open;
  }

  /*! \brief
    Preserves the policy-specific closure and endpoint-exclusion meaning.

    @satisfies PPL-SPEC-000705

    \return
    \c true if the object is topologically closed; \c false otherwise.
  */
  bool is_topologically_closed() const {
    PPL_ASSERT(OK());
    return is_always_topologically_closed()
      || is_empty()
      || ((lower_is_boundary_infinity() || !lower_is_open())
          && (upper_is_boundary_infinity() || !upper_is_open()));
  }

  /*! \brief
    Assigns to \p *this its topological closure.

    @satisfies PPL-SPEC-000705 Preserves the policy-specific closure and endpoint-exclusion meaning.
  */
  void topological_closure_assign() {
    if (!Info::store_open || is_empty()) {
      return;
    }
    if (lower_is_open() && !lower_is_boundary_infinity()) {
      info().set_boundary_property(LOWER, OPEN, false);
    }
    if (upper_is_open() && !upper_is_boundary_infinity()) {
      info().set_boundary_property(UPPER, OPEN, false);
    }
  }

  /*! \brief Excludes the lower endpoint without moving its numerical value.

    Require a nonempty interval and a policy admitting any resulting empty
    value. When openness is supported, mark this endpoint open; opening a
    singleton can make it empty. A policy without openness support leaves
    the interval unchanged.

    @satisfies PPL-SPEC-000705
  */
  void remove_inf() {
    PPL_ASSERT(!is_empty());
    if constexpr (!Info::store_open) {
      return;
    }
    info().set_boundary_property(LOWER, OPEN, true);
  }

  /*! \brief Excludes the upper endpoint without moving its numerical value.

    Require a nonempty interval and a policy admitting any resulting empty
    value. When openness is supported, mark this endpoint open; opening a
    singleton can make it empty. A policy without openness support leaves
    the interval unchanged.

    @satisfies PPL-SPEC-000705
  */
  void remove_sup() {
    PPL_ASSERT(!is_empty());
    if constexpr (!Info::store_open) {
      return;
    }
    info().set_boundary_property(UPPER, OPEN, true);
  }

  /*! \brief
    Reports a reverse-infinity endpoint sign, checking the lower side first.

    Return +1 for a positive-infinite lower endpoint, -1 for a negative-
    infinite upper endpoint and zero otherwise. Ordinary finite intervals
    and the real-unbounded universe return zero. This classifies endpoint
    representation and does not itself establish nonemptiness.

    @satisfies PPL-SPEC-000703

    \return
    +1 for a positive-infinite lower endpoint, -1 for a negative- infinite
    upper endpoint and zero otherwise. Ordinary finite intervals and the
    real-unbounded universe return zero. This classifies endpoint
    representation and does not itself establish nonemptiness.
  */
  int infinity_sign() const {
    PPL_ASSERT(OK());
    if (is_reverse_infinity(LOWER, lower(), info())) {
      return 1;
    }
    else if (is_reverse_infinity(UPPER, upper(), info())) {
      return -1;
    }
    else {
      return 0;
    }
  }

  /*! \brief Tests for a finite integer point, excluding infinity singletons.

    Compare the least admitted integer at the lower cut with the greatest
    admitted integer at the upper cut. Open finite endpoints require the
    corresponding unit adjustment. Require exact representability of those
    rounded bounds and adjustments. Ordinary nonempty unbounded intervals
    contain integers; an included infinity alone is not an integer.

    @satisfies PPL-SPEC-000709

    \return
    \c true if a finite integer belongs to the represented set; \c false
    otherwise.
  */
  bool contains_integer_point() const {
    PPL_ASSERT(OK());
    if (is_empty()) {
      return false;
    }
    if (!is_bounded()) {
      if constexpr (Info::may_contain_infinity) {
        return !is_singleton();
      }
      return true;
    }
    Boundary l;
    if (lower_is_open()) {
      add_assign_r(l, lower(), Boundary(1), ROUND_DOWN);
      floor_assign_r(l, l, ROUND_DOWN);
    }
    else {
      ceil_assign_r(l, lower(), ROUND_DOWN);
    }
    Boundary u;
    if (upper_is_open()) {
      sub_assign_r(u, upper(), Boundary(1), ROUND_UP);
      ceil_assign_r(u, u, ROUND_UP);
    }
    else {
      floor_assign_r(u, upper(), ROUND_UP);
    }
    return u >= l;
  }

  /*! \brief
    Closes effective finite bounds at their admitted integer hull limits.

    Leave empty and unbounded endpoints unchanged. A finite lower bound
    becomes ceil(lower), or floor(lower)+1 when open; an upper becomes
    floor(upper), or ceil(upper)-1 when open. Require exact representability
    of these integers and unit adjustments for the stated hull guarantee.
    Interior noninteger points may remain; included extended infinities are
    not discarded.

    @satisfies PPL-SPEC-000710
  */
  void drop_some_non_integer_points() {
    if (is_empty()) {
      return;
    }
    if (!lower_is_boundary_infinity()) {
      if (lower_is_open()) {
        add_assign_r(lower(), lower(), Boundary(1), ROUND_DOWN);
        floor_assign_r(lower(), lower(), ROUND_DOWN);
        info().set_boundary_property(LOWER, OPEN, false);
      }
      else {
        ceil_assign_r(lower(), lower(), ROUND_DOWN);
      }
    }
    if (!upper_is_boundary_infinity()) {
      if (upper_is_open()) {
        sub_assign_r(upper(), upper(), Boundary(1), ROUND_UP);
        ceil_assign_r(upper(), upper(), ROUND_UP);
        info().set_boundary_property(UPPER, OPEN, false);
      }
      else {
        floor_assign_r(upper(), upper(), ROUND_UP);
      }
    }
  }

  /*! \brief
    Encloses wrapped integer images within the supplied refinement.

    Use admitted signed/unsigned residues modulo the selected power of two.
    Capture entry refinements that borrow a boundary or the receiver before
    mutation. Unbounded or sufficiently wide inputs may conservatively
    become the refinement itself. Exact arithmetic with closed integral
    bounds and a range-contained closed integral refinement gives its least
    retained wrapped-image hull; otherwise no general least-hull or complete
    integer-filtering guarantee is made.

    @satisfies PPL-SPEC-001042

    \param w
    The bit width of the bounded-integer representation.
    \param r
    The sparse or dense storage representation to use.
    \param refinement
    The refinement policy to apply.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Source From>
  I_Result
  wrap_assign(Bounded_Integer_Type_Width w,
              Bounded_Integer_Type_Representation r, const From& refinement) {
    if (is_empty()) {
      return I_EMPTY;
    }
    if constexpr (Is_Singleton<From>::value) {
      PPL_DIRTY_TEMP(From, refinement_copy);
      refinement_copy = refinement;
      return wrap_assign_stable(w, r, refinement_copy);
    } else if constexpr (std::is_convertible_v<const From&,
                                               const Interval&>) {
      if (this == std::addressof(static_cast<const Interval&>(refinement))) {
        PPL_DIRTY_TEMP(Interval, refinement_copy);
        refinement_copy.assign(static_cast<const Interval&>(refinement));
        return wrap_assign_stable(w, r, refinement_copy);
      }
    } else {
      // This refinement type cannot alias the interval; use it directly below.
    }
    return wrap_assign_stable(w, r, refinement);
  }

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-000706 Includes the interval object and owned boundary external allocations.

    \return
    The total size in bytes of the memory occupied by \p *this.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000706 Sums the two owned scalar allocation metrics.

    \return
    The size in bytes of the memory managed by \p *this.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Writes the interval metadata and boundary payloads to \p s.

    A boundary represented by a SPECIAL metadata flag has a canonical
    zero numeric payload. Its previous inactive payload is not preserved;
    the represented interval and all active boundaries are unchanged.

  @satisfies PPL-SPEC-000727 Exports metadata and framed endpoint payloads with canonical inactive zeros.

    \param s
    The stream to which the representation is written.
  */
  void ascii_dump(std::ostream& s) const;

  /*! \brief
    Loads an interval representation produced by ascii_dump().

    Require a complete record with compatible scalar and metadata formats
    and an admitted metadata/payload combination. Return false for a missing
    label or failed extraction; consumed input and partially replaced
    components remain. Establish a complete valid value before subsequent
    mathematical use after failure. This is not an arbitrary-input metadata
    validator.

    @satisfies PPL-SPEC-000728 Loads a complete compatible framed record with permitted partial failure state.

    \param s
    The stream from which the representation is read.
    \return
    Require a complete record with compatible scalar and metadata formats
    and an admitted metadata/payload combination. Return false for a missing
    label or failed extraction; consumed input and partially replaced
    components remain. Establish a complete valid value before subsequent
    mathematical use after failure. This is not an arbitrary-input metadata
    validator.
  */
  bool ascii_load(std::istream& s);

  /*! \brief Tests admitted emptiness, closed infinity membership and active NaN.

    Require live inspectable scalar storage and metadata. Reject empty when
    prohibited by Info, closed included infinities when prohibited, and NaN
    in active numerical payloads. A SPECIAL endpoint's inactive scalar is
    not inspected. Some reverse-open infinity cases produce debug text
    without an additional rejection. This is not a validator for corrupted
    storage or a complete cross-check of all cached cardinality claims.

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  @satisfies PPL-SPEC-000703
  */
  bool OK() const {
    if (!Info::may_be_empty && is_empty()) {
#ifndef NDEBUG
      std::cerr << "The interval is unexpectedly empty.\n";
#endif
      return false;
    }

    if (is_open(LOWER, lower(), info())) {
      if (is_plus_infinity(LOWER, lower(), info())) {
#ifndef NDEBUG
        std::cerr << "The lower boundary is +inf open.\n";
#endif
      }
    }
    else if (!Info::may_contain_infinity
             && (is_minus_infinity(LOWER, lower(), info())
                 || is_plus_infinity(LOWER, lower(), info()))) {
#ifndef NDEBUG
      std::cerr << "The lower boundary is unexpectedly infinity.\n";
#endif
      return false;
    }
    else {
      // The closed lower boundary is permitted by the infinity policy.
    }
    if (!info().get_boundary_property(LOWER, SPECIAL)) {
      if (is_not_a_number(lower())) {
#ifndef NDEBUG
        std::cerr << "The lower boundary is not a number.\n";
#endif
        return false;
      }
    }

    if (is_open(UPPER, upper(), info())) {
      if (is_minus_infinity(UPPER, upper(), info())) {
#ifndef NDEBUG
        std::cerr << "The upper boundary is -inf open.\n";
#endif
      }
    }
    else if (!Info::may_contain_infinity
             && (is_minus_infinity(UPPER, upper(), info())
                 || is_plus_infinity(UPPER, upper(), info()))) {
#ifndef NDEBUG
      std::cerr << "The upper boundary is unexpectedly infinity."
                << std::endl;
#endif
      return false;
    }
    else {
      // The closed upper boundary is permitted by the infinity policy.
    }
    if (!info().get_boundary_property(UPPER, SPECIAL)) {
      if (is_not_a_number(upper())) {
#ifndef NDEBUG
        std::cerr << "The upper boundary is not a number.\n";
#endif
        return false;
      }
    }

    // Everything OK.
    return true;
  }

  /*! \brief
    Default-constructs storage without a common initialized interval value.

    @satisfies PPL-SPEC-000701
  */
  Interval() {
  }

  /*! \brief
    Constructs an initialized interval using the admitted assignment
    semantics.

    @satisfies PPL-SPEC-000701

    \param x
    The source value used to initialize this object.
  */
  template <typename T>
    requires Implementation::Interval_Assignable_Source<Interval, T>
  explicit Interval(const T& x) {
    assign(x);
  }

  /*! \brief
    Builds the smallest interval containing the number whose textual
    representation is contained in \p s.

  @satisfies PPL-SPEC-000724 Constructs an outward interval enclosure of a scalar numeric literal.

    \param s
    The textual interval representation to parse.
  */
  explicit Interval(const char* s);

  /*! \brief
    Reports exact represented-set inclusion.

    @satisfies PPL-SPEC-000704

    \param y
    The other input value.
    \return
    \c true if this represented set includes the other operand; \c false
    otherwise.
  */
  template <Interval_Source T>
  bool
  contains(const T& y) const;

  /*! \brief
    Reports proper represented-set inclusion.

    @satisfies PPL-SPEC-000704

    \param y
    The other input value.
    \return
    \c true if this represented set properly includes the other operand; \c
    false otherwise.
  */
  template <Interval_Source T>
  bool
  strictly_contains(const T& y) const;

  /*! \brief
    Reports empty represented-set intersection.

    @satisfies PPL-SPEC-000704

    \param y
    The other input value.
    \return
    \c true if the value is disjoint from; \c false otherwise.
  */
  template <Interval_Source T>
  bool
  is_disjoint_from(const T& y) const;

  /*! \brief
    Converts interval or singleton endpoints outward.

    @satisfies PPL-SPEC-000711

    \param x
    The first input value.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Source From>
  I_Result
  assign(const From& x);

  /*! \brief
    Tests whether the union of the two represented intervals has no gap.

    \pre
    Both operands are nonempty and neither is a singleton at infinity.
    This geometric test does not certify exact endpoint conversion between
    different boundary or information policies.

  @satisfies PPL-SPEC-000713 Decides geometric union gaps independently of endpoint conversion.

    \param x
    The first input value.
    \return
    \c true if the union of the two represented intervals has no gap; \c
    false otherwise.
  */
  template <Interval_Source Type>
  bool
  can_be_exactly_joined_to(const Type& x) const;

  /*! \brief
    Assigns an enclosure of the interval hull of \p *this and \p x.
    Endpoint conversion and openness follow this interval's \c Boundary
    and \c Info policies.

  @satisfies PPL-SPEC-000712 Computes an outward interval hull from operand entry values.

    \param x
    The first input value.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Source From>
  I_Result
  join_assign(const From& x);

  /*! \brief
    Assigns to \p *this an enclosure of the interval hull of \p x and \p y.
    Endpoint conversion and openness follow this interval's \c Boundary
    and \c Info policies.

  @satisfies PPL-SPEC-000712 Computes an outward interval hull from operand entry values.

    \param x
    The first input value.
    \param y
    The other input value.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Source From1, Interval_Source From2>
  I_Result
  join_assign(const From1& x, const From2& y);

  /*! \brief
    Intersects with \p x, returning I_EMPTY or I_NOT_EMPTY for the result.

    @satisfies PPL-SPEC-000714 Intersects operand sets with endpoint membership and reports emptiness.

    \param x
    The first input value.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Source From>
  I_Result
  intersect_assign(const From& x);

  /*! \brief
    Intersects \p x with \p y, returning I_EMPTY or I_NOT_EMPTY for the
    result.

    @satisfies PPL-SPEC-000714 Intersects operand sets with endpoint membership and reports emptiness.

    \param x
    The first input value.
    \param y
    The other input value.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Source From1, Interval_Source From2>
  I_Result
  intersect_assign(const From1& x, const From2& y);

  /*! \brief
    Encloses the interval hull of the set difference of *this and x.

    Removing an interior interval can leave the original hull unchanged.
    Exact endpoint conversion and supported complementary openness give
    the least hull; otherwise the destination policy may enlarge it.

  @satisfies PPL-SPEC-000715 Encloses literal set difference with an interval hull.

    \param x
    The first input value.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Source From>
  I_Result
  difference_assign(const From& x);

  /*! \brief
    Encloses the interval hull of the set difference of x and y.

    Removing an interior interval can leave the original hull unchanged.
    Exact endpoint conversion and supported complementary openness give
    the least hull; otherwise the destination policy may enlarge it.

  @satisfies PPL-SPEC-000715 Encloses literal set difference with an interval hull.

    \param x
    The first input value.
    \param y
    The other input value.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Source From1, Interval_Source From2>
  I_Result
  difference_assign(const From1& x, const From2& y);

  /*! \brief
    Assigns to \p *this a \ref Meet_Preserving_Simplification
    "meet-preserving simplification" of \p *this with respect to \p y.

    \return
    \c false if and only if the meet of \p *this and \p y is empty.

  @satisfies PPL-SPEC-000722 Enlarges while preserving intersection with the entry context.

    \param y
    The other input value.
  */
  template <Interval_Like From>
  bool
  simplify_using_context_assign(const From& y);

  /*! \brief
    Assigns to \p *this an interval having empty intersection with \p y.
    An empty context yields universe. Otherwise the left complement
    component is preferred, then the right, with inward-rounded endpoints
    and policy-supported openness. Maximality is relative to intervals
    representable by the policy: exact cutoffs use complementary openness,
    and closed-only integer/floating point cutoffs use the adjacent
    representable boundary when an exact endpoint must be excluded.

    Dense closed-only rational policies need a strict interior cutoff at a
    closed context endpoint: no inclusion-maximal representable cutoff
    exists. In that case the cutoff is moved inward by one. If neither
    component can be represented as nonempty, the result is empty; the
    interval policy must permit that result. The argument may alias \p *this.

  @satisfies PPL-SPEC-000723 Constructs a representable component disjoint from the entry context.

    \param y
    The other input value.
  */
  template <Interval_Like From>
  void
  empty_intersection_assign(const From& y);

  /*! \brief
    Filters this interval by an existential relation with x.

    The entry interval is restricted to an outward enclosure of the set
    \f[
      \{\,
        a \in \mathtt{*this}
      \mid
        \exists b \in \mathtt{x} \st a \mathrel{\mathtt{rel}} b
      \,\}.
    \f]
    An empty witness gives empty. Equality is intersection; disequality with
    a nonsingleton witness leaves the receiver unchanged. Exact conversion
    and supported membership give the least filtered hull; rounding or
    unsupported openness may enlarge it. The witness interval may alias the
    receiver.

    \return
    Logical interval shape and status claims under the I_Result protocol.

  @satisfies PPL-SPEC-000716 Filters receiving values by an existential relation with the witness entry set.

    \param rel
    The relation flags to inspect.
    \param x
    The first input value.
  */
  template <Interval_Source From>
  I_Result
  refine_existential(Relation_Symbol rel, const From& x);

  /*! \brief
    Filters this interval by a universal relation with x.

    The entry interval is restricted to an outward enclosure of the set
    \f[
      \{\,
        a \in \mathtt{*this}
      \mid
        \forall b \in \mathtt{x} \itc a \mathrel{\mathtt{rel}} b
      \,\}.
    \f]
    An empty witness preserves the receiver by vacuity. Equality with a
    nonsingleton witness gives empty; disequality encloses the hull of the
    set difference. Exact conversion and supported membership give the least
    filtered hull; rounding or unsupported openness may enlarge it. The
    witness interval may alias the receiver.

    \return
    Logical interval shape and status claims under the I_Result protocol.

  @satisfies PPL-SPEC-000717 Filters receiving values by a universal relation with the witness entry set.

    \param rel
    The relation flags to inspect.
    \param x
    The first input value.
  */
  template <Interval_Source From>
  I_Result
  refine_universal(Relation_Symbol rel, const From& x);

  /*! \brief
    Encloses the ordinary-real additive inverse of the source entry set.

    Exchange source endpoint roles while negating. Empty gives empty;
    endpoint conversion rounds outward and unsupported openness may be
    relaxed. Interval operands may alias the receiver; scalar references
    must not borrow overwritten storage. Use admitted numerical operations,
    representable intermediates and the required caller-owned FPU state.

    @satisfies PPL-SPEC-000729

    \param x
    The first input value.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Source From>
  I_Result
  neg_assign(const From& x);

  /*! \brief
    Encloses the ordinary-real sum image.

    Empty operands give empty. Add corresponding endpoints and round
    outward; an extremum is attained only when both contributing extrema are
    attained. Exact admitted arithmetic and supported openness give the
    exact image. Interval operands may alias the receiver; scalar references
    must not borrow overwritten storage. Numerical policies, intermediate
    ranges and caller-owned FPU state must admit the calculation.

    @satisfies PPL-SPEC-000730
  @satisfies PPL-SPEC-001716

    \param x
    The first input value.
    \param y
    The other input value.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Source From1, Interval_Source From2>
  I_Result
  add_assign(const From1& x, const From2& y);

  /*! \brief
    Encloses the ordinary-real difference image.

    Empty operands give empty. Subtract the second upper endpoint from the
    first lower, and the second lower from the first upper. Round outward,
    retaining supported endpoint attainment. Exact admitted arithmetic gives
    the exact image. Interval operands may alias the receiver; scalar
    references must not borrow overwritten storage. Numerical policies,
    intermediate ranges and caller-owned FPU state must admit the
    calculation.

    @satisfies PPL-SPEC-000730
  @satisfies PPL-SPEC-001716

    \param x
    The first input value.
    \param y
    The other input value.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Source From1, Interval_Source From2>
  I_Result
  sub_assign(const From1& x, const From2& y);

  /*! \brief
    Encloses ordinary-real products with sign and zero attainment.

    Empty operands give empty. Select extremizing endpoint products by
    operand signs, accounting for tied extrema and an attained zero. Round
    outward; exact admitted operations and supported openness give the exact
    image. Interval operands may alias the receiver; scalar references must
    not borrow overwritten storage. Numerical policies, intermediate ranges
    and caller-owned FPU state must admit the calculation.

    @satisfies PPL-SPEC-000731
  @satisfies PPL-SPEC-001717
  @satisfies PPL-SPEC-001718
  */
  template <Interval_Source From1, Interval_Source From2>
  I_Result
  mul_assign(const From1& x, const From2& y);

  /*! \brief
    Encloses defined ordinary-real quotients with the declared zero-divisor
    abstraction.

    Empty operands and a zero-only divisor give empty. A divisor containing
    both negative and positive values conservatively gives universe and
    returns I_UNIVERSE | I_SINGULARITIES, even if a tighter result exists.
    Otherwise enclose all quotients with a nonzero denominator; a one-sided
    divisor approaching zero may give an unbounded endpoint. Interval
    operands may alias the receiver; scalar references must not borrow
    overwritten storage. Require admitted numerical operations, intermediate
    ranges and caller-owned FPU state.

    @satisfies PPL-SPEC-000732
  @satisfies PPL-SPEC-001717
  @satisfies PPL-SPEC-001718

    \param x
    The first input value.
    \param y
    The other input value.
    \return
    The interval-operation flags describing the resulting endpoints and
    exceptional outcomes.
  */
  template <Interval_Source From1, Interval_Source From2>
  I_Result
  div_assign(const From1& x, const From2& y);

  /*! \brief
    Widens ordered intervals using a fixed finite threshold range.

    Require nonempty same-profile intervals with y contained in *this. The
    stable, finite bidirectional range must be sorted and contain exactly
    representable finite thresholds. Move each numerically expanding bound
    to the nearest outward threshold, or to the carrier extent if none
    exists; retain finite openness. Unchanged bounds stay unchanged. A fixed
    threshold range yields stabilization along the prescribed ascending
    widening recurrence.

    @satisfies PPL-SPEC-000721

    \param y
    The other input value.
    \param first
    The iterator at the beginning of the input range.
    \param last
    The past-the-end iterator of the input range.
  */
  template <Interval_Like From, typename Iterator>
  void
  CC76_widening_assign(const From& y, Iterator first, Iterator last);

private:
  /*! \brief Wraps with a refinement whose entry value is stable during mutation.

    The caller excludes an empty receiver and captures any supported alias.
    An unbounded span or one covering a full period may return the refinement.
    Otherwise reduce endpoints modulo the period; when they cross the wrap
    cut, refine the two resulting arcs separately and join their interval
    hull. The public wrap contract supplies numerical and precision limits.
  */
  template <Interval_Source From>
  I_Result
  wrap_assign_stable(Bounded_Integer_Type_Width w,
                     Bounded_Integer_Type_Representation r,
                     const From& refinement);

  //! Owned lower scalar storage, value-initialized even when inactive.
  Boundary lower_{};
  //! Owned upper scalar storage, value-initialized even when inactive.
  Boundary upper_{};
};

/*! \brief
  Swaps \p x with \p y.

  \relates Parma_Polyhedra_Library::Interval
  @satisfies PPL-SPEC-000706 Exchanges owned interval values through member swap.

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
template <typename Boundary, typename Info>
void swap(Interval<Boundary, Info>& x, Interval<Boundary, Info>& y);

} // namespace Parma_Polyhedra_Library

#include "Interval_inlines.hh"
#include "Interval_templates.hh"

#endif // !defined(PPL_INTERVAL_DEFS_HH)

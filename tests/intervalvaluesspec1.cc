/* Interval value ownership, endpoint inspection and exact set queries.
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

#include "ppl-config.h"
#include "Rational_Interval.hh"
#include "Integer_Interval.hh"
#include <array>
#include <cfenv>
#include <concepts>
#include <iostream>
#include <limits>
#include <sstream>
#include <type_traits>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {
/*!
  \brief Compile-time interval-source classification control.
  @verifies PPL-SPEC-000701
*/
struct Interval_Test_Singleton {};
/*!
  \brief Compile-time interval-source classification control.
  @verifies PPL-SPEC-000701
*/
struct Interval_Test_Custom {};
}
namespace Parma_Polyhedra_Library {
/*!
  \brief Compile-time controls for interval and singleton source admission.
  @verifies PPL-SPEC-000701
*/
template <> struct Is_Singleton<Interval_Test_Singleton> {
  /*!
    \brief Compile-time controls for interval and singleton source admission.
    @verifies PPL-SPEC-000701
  */
  enum { value = 1 };
};
/*!
  \brief Compile-time controls for interval and singleton source admission.
  @verifies PPL-SPEC-000701
*/
template <> struct Is_Interval<Interval_Test_Custom> {
  /*!
    \brief Compile-time controls for interval and singleton source admission.
    @verifies PPL-SPEC-000701
  */
  enum { value = 1 };
};
}

namespace {

/*!
  \brief Compile-time interval-source classification control.
  @verifies PPL-SPEC-000701
*/
struct Plain_Interval_Source {};
/*!
  \brief Compile-time interval-source classification control.
  @verifies PPL-SPEC-000701
*/
enum class Unrelated_Interval_Enum { value };
/*!
  \brief Compile-time interval-source classification control.
  @verifies PPL-SPEC-000701
*/
struct Public_Interval_Source : Interval_Base {};
/*!
  \brief Compile-time interval-source classification control.
  @verifies PPL-SPEC-000701
*/
struct Private_Interval_Source : private Interval_Base {};
/*!
  \brief Compile-time controls for interval and singleton source admission.
  @verifies PPL-SPEC-000701
*/
struct Other_Interval_Source : Interval_Base {};
/*!
  \brief Compile-time interval-source classification control.
  @verifies PPL-SPEC-000701
*/
struct Ambiguous_Interval_Source
  : Public_Interval_Source, Other_Interval_Source {};
/*!
  \brief Compile-time interval-source classification control.
  @verifies PPL-SPEC-000701
*/
struct Implicit_Interval_Source {
  /*!
    \brief Compile-time interval-source classification control.
    \return Reference type used only by the compile-time conversion/admission
      check.
    @verifies PPL-SPEC-000701
  */
  operator const Interval_Base&() const;
};
/*!
  \brief Compile-time interval-source classification control.
  @verifies PPL-SPEC-000701
*/
struct Explicit_Interval_Source {
  /*!
    \brief Compile-time interval-source classification control.
    \return Reference type used only by the compile-time conversion/admission
      check.
    @verifies PPL-SPEC-000701
  */
  explicit operator const Interval_Base&() const;
};
/*!
  \brief Compile-time interval-constraint source conversion control.
  @verifies PPL-SPEC-000718
*/
struct Public_Constraint_Source : I_Constraint_Base {};
/*!
  \brief Compile-time interval-constraint source conversion control.
  @verifies PPL-SPEC-000718
*/
struct Private_Constraint_Source : private I_Constraint_Base {};
/*!
  \brief Compile-time controls for interval and singleton source admission.
  @verifies PPL-SPEC-000701
*/
struct Other_Constraint_Source : I_Constraint_Base {};
/*!
  \brief Compile-time interval-constraint source conversion control.
  @verifies PPL-SPEC-000718
*/
struct Ambiguous_Constraint_Source
  : Public_Constraint_Source, Other_Constraint_Source {};
/*!
  \brief Compile-time interval-constraint source conversion control.
  @verifies PPL-SPEC-000718
*/
struct Implicit_Constraint_Source {
  /*!
    \brief Compile-time interval-constraint source conversion control.
    \return Reference type used only by the compile-time conversion/admission
      check.
    @verifies PPL-SPEC-000718
  */
  operator const I_Constraint_Base&() const;
};
/*!
  \brief Compile-time interval-constraint source conversion control.
  @verifies PPL-SPEC-000718
*/
struct Explicit_Constraint_Source {
  /*!
    \brief Compile-time interval-constraint source conversion control.
    \return Reference type used only by the compile-time conversion/admission
      check.
    @verifies PPL-SPEC-000718
  */
  explicit operator const I_Constraint_Base&() const;
};
/*!
  \brief Compile-time interval-source classification control.
  @verifies PPL-SPEC-000701
*/
struct Empty_Interval_Source {
  /*!
    \brief Compile-time interval-source classification control.
    \return Reference type used only by the compile-time conversion/admission
      check.
    @verifies PPL-SPEC-000701
  */
  operator Degenerate_Element() const { return EMPTY; }
};

template <typename T>
concept Has_Interval_Assignment = requires(Rational_Interval& to, const T& x) {
  { to.assign(x) } -> std::same_as<I_Result>;
};
template <typename T>
concept Has_Interval_Build = requires(Rational_Interval& to, const T& x) {
  { to.build(x) } -> std::same_as<I_Result>;
};
template <typename L, typename R>
concept Has_Interval_Equality =
  // An overloaded operator requires a class or enum operand. Older Clang
  // diagnoses a builtin/builtin candidate before testing its constraints.
  (std::is_class_v<std::remove_cvref_t<L>>
   || std::is_enum_v<std::remove_cvref_t<L>>
   || std::is_class_v<std::remove_cvref_t<R>>
   || std::is_enum_v<std::remove_cvref_t<R>>)
  && requires(const L& x, const R& y) {
  { Parma_Polyhedra_Library::operator==(x, y) } -> std::same_as<bool>;
};

/*! @verifies PPL-SPEC-000701 Checks interval source admission and forwarding
    constructor participation without changing the singleton/interval traits.
    @verifies PPL-SPEC-000718 Checks interval constraint conversions. */
bool
source_constraints() {
  using I = Rational_Interval;
  using C = Checked_Number<int, Checked_Number_Transparent_Policy<int>>;
  static_assert(Interval_Singleton<int> && Interval_Singleton<mpq_class>);
  static_assert(Interval_Singleton<C>);
  static_assert(!Interval_Singleton<bool> && !Interval_Singleton<const int>);
  static_assert(Interval_Singleton<Interval_Test_Singleton>);
  static_assert(Interval_Like<Interval_Test_Custom>);
  static_assert(Interval_Like<I> && Interval_Like<const I>);
  static_assert(Interval_Source<int> && Interval_Source<I>);
  static_assert(!Interval_Source<Plain_Interval_Source>);
  static_assert(Interval_Like<Public_Interval_Source>);
  static_assert(Interval_Like<Implicit_Interval_Source>);
  static_assert(!Interval_Like<Private_Interval_Source>);
  static_assert(!Interval_Like<Ambiguous_Interval_Source>);
  static_assert(!Interval_Like<Explicit_Interval_Source>);
  static_assert(Interval_Constraint_Source<Public_Constraint_Source>);
  static_assert(Interval_Constraint_Source<Implicit_Constraint_Source>);
  static_assert(!Interval_Constraint_Source<Private_Constraint_Source>);
  static_assert(!Interval_Constraint_Source<Ambiguous_Constraint_Source>);
  static_assert(!Interval_Constraint_Source<Explicit_Constraint_Source>);
  static_assert(Has_Interval_Assignment<int> && Has_Interval_Assignment<I>);
  static_assert(Has_Interval_Assignment<Plus_Infinity>);
  static_assert(!Has_Interval_Assignment<bool>);
  static_assert(!Has_Interval_Assignment<Plain_Interval_Source>);
  static_assert(Has_Interval_Build<Public_Constraint_Source>);
  static_assert(!Has_Interval_Build<Private_Constraint_Source>);
  static_assert(!Has_Interval_Build<int>);
  static_assert(Has_Interval_Equality<I, I>);
  static_assert(Has_Interval_Equality<I, int>);
  static_assert(Has_Interval_Equality<int, I>);
  static_assert(!Has_Interval_Equality<int, int>);
  static_assert(!Has_Interval_Equality<Unrelated_Interval_Enum, int>);
  static_assert(!Has_Interval_Equality<Plain_Interval_Source,
                                       Plain_Interval_Source>);
  static_assert(!Has_Interval_Equality<I, Plain_Interval_Source>);
  static_assert(std::is_constructible_v<I, int>);
  static_assert(std::is_constructible_v<I, const I&>);
  static_assert(std::is_constructible_v<I, Degenerate_Element>);
  static_assert(std::is_constructible_v<I, Empty_Interval_Source>);
  static_assert(std::is_constructible_v<I, Plus_Infinity>);
  static_assert(std::is_constructible_v<I, const char*>);
  static_assert(!std::is_constructible_v<I, bool>);
  static_assert(!std::is_constructible_v<I, Plain_Interval_Source>);
  const mpq_class n(3, 2);
  I scalar(n), copied(scalar), empty(Empty_Interval_Source{}), text("3/2");
  return scalar.is_singleton() && scalar.lower() == n && copied == scalar
    && empty.is_empty() && text == scalar;
}

/*!
  \brief Closed interval policy used by owned value controls.
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000711
*/
struct Closed_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_open = false;
};

/*!
  @verifies PPL-SPEC-000703
  @verifies PPL-SPEC-000704
  @verifies PPL-SPEC-000705
*/
using Closed =
  Interval<mpq_class, Interval_Info_Bitset<unsigned, Closed_Policy>>;

/*!
  \brief Closed native interval metadata for value and default-state checks.
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000702
*/
struct Native_Closed_Policy : Closed_Policy {
  static constexpr bool store_special = false;
};

/*!
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000702
  @verifies PPL-SPEC-000703
  @verifies PPL-SPEC-000704
  @verifies PPL-SPEC-000705
  @verifies PPL-SPEC-000706
  @verifies PPL-SPEC-000707
  @verifies PPL-SPEC-000708
*/
template <typename I>
I
bounded(int lower, int upper, bool lower_open = false,
        bool upper_open = false) {
  I value;
  value.build(
    i_constraint(lower_open ? GREATER_THAN : GREATER_OR_EQUAL, lower),
    i_constraint(upper_open ? LESS_THAN : LESS_OR_EQUAL, upper));
  return value;
}

/*! @verifies PPL-SPEC-000701 Checks configured aliases, defined construction
 * and independent owned copies. */
bool
construction_copy_and_assignment() {
  static_assert(
    std::is_same<Rational_Interval::boundary_type, mpq_class>::value);
  static_assert(
    std::is_same<Integer_Interval::boundary_type, mpz_class>::value);
  static_assert(Rational_Interval::info_type::store_open);
  static_assert(!Integer_Interval::info_type::store_open);
  Rational_Interval unassigned;
  unassigned.assign(EMPTY);
  if (!unassigned.OK() || !unassigned.is_empty()) {
    return false;
  }
  Rational_Interval original = bounded<Rational_Interval>(-3, 5, true, false);
  Rational_Interval copy(original), assigned(EMPTY);
  if (&(assigned = original) != &assigned || copy != original ||
      assigned != original) {
    return false;
  }
  Rational_Interval& same = assigned;
  if (&(assigned = same) != &assigned || assigned != original) {
    return false;
  }
  original.assign(7);
  if (copy.lower() != -3 || !copy.lower_is_open() || copy.upper() != 5 ||
      assigned != copy || original.lower() != 7 || !original.is_singleton()) {
    return false;
  }
  {
    Rational_Interval temporary =
      bounded<Rational_Interval>(1, 4, false, true);
    assigned = temporary;
  }
  return assigned.lower() == 1 && assigned.upper() == 4 &&
         assigned.upper_is_open() && copy.lower() == -3 && copy.upper() == 5;
}

/*! @verifies PPL-SPEC-000702 Checks endpoint/metadata reference identity and
   valid caller mutation.
    @verifies PPL-SPEC-000707 Checks borrowed cutoff identity and relation
   snapshots.
*/
bool
endpoint_references_and_constraints() {
  Rational_Interval value = bounded<Rational_Interval>(1, 4, true, false);
  auto& lower = value.lower();
  auto& upper = value.upper();
  auto& info = value.info();
  const Rational_Interval& source = value;
  if (&source.lower() != &lower || &source.upper() != &upper ||
      &source.info() != &info) {
    return false;
  }
  auto lower_constraint = source.lower_constraint();
  auto upper_constraint = source.upper_constraint();
  if (lower_constraint.rel() != V_GT || upper_constraint.rel() != V_LE ||
      &lower_constraint.value() != &lower ||
      &upper_constraint.value() != &upper) {
    return false;
  }
  lower = mpq_class(3, 2);
  upper = 5;
  info.set_boundary_property(LOWER, OPEN, false);
  if (!value.OK() || lower_constraint.value() != mpq_class(3, 2) ||
      lower_constraint.rel() != V_GT || upper_constraint.value() != 5 ||
      value.lower_is_open()) {
    return false;
  }
  value.assign(2);
  return &value.lower() == &lower && &value.upper() == &upper &&
         &value.info() == &info && lower == 2 && upper == 2 &&
         value.is_singleton();
}

/*!
  @verifies PPL-SPEC-000703
  @verifies PPL-SPEC-000704
  @verifies PPL-SPEC-000705
*/
struct Exact_Set {
  int lo, hi;
  bool open_lo, open_hi, empty;
};

/*!
  @verifies PPL-SPEC-000704
*/
bool
included(const Exact_Set& set, const mpq_class& x) {
  return !set.empty && (x > set.lo || (x == set.lo && !set.open_lo)) &&
         (x < set.hi || (x == set.hi && !set.open_hi));
}

/*!
  @verifies PPL-SPEC-000703
  @verifies PPL-SPEC-000704
  @verifies PPL-SPEC-000705
*/
std::vector<Exact_Set>
finite_sets() {
  std::vector<Exact_Set> result{{0, 0, false, false, true}};
  for (int lo = -2; lo <= 2; ++lo) {
    for (int hi = lo; hi <= 2; ++hi) {
      for (bool ol : {false, true}) {
        for (bool ou : {false, true}) {
          result.push_back({lo, hi, ol, ou, lo == hi && (ol || ou)});
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000703
  @verifies PPL-SPEC-000704
  @verifies PPL-SPEC-000705
*/
Rational_Interval
interval(const Exact_Set& set) {
  return set.empty ? Rational_Interval(EMPTY)
                   : bounded<Rational_Interval>(set.lo, set.hi, set.open_lo,
                                                set.open_hi);
}

/*! @verifies PPL-SPEC-000703 Checks empty/singleton/bounded/universe
 * classification and endpoint openness. */
bool
classifications() {
  for (bool lower_open : {false, true}) {
    for (bool upper_open : {false, true}) {
      Rational_Interval equal(0);
      equal.info().set_boundary_property(LOWER, OPEN, lower_open);
      equal.info().set_boundary_property(UPPER, OPEN, upper_open);
      if (!equal.OK() || equal.is_empty() != (lower_open || upper_open) ||
          equal.is_singleton() == (lower_open || upper_open)) {
        return false;
      }
    }
  }
  for (const Exact_Set& set : finite_sets()) {
    const Rational_Interval value = interval(set);
    if (!value.OK() || value.is_empty() != set.empty ||
        value.is_singleton() != (!set.empty && set.lo == set.hi) ||
        value.is_universe() || !value.is_bounded()) {
      return false;
    }
    if (!set.empty &&
        (value.lower_is_open() != set.open_lo ||
         value.upper_is_open() != set.open_hi ||
         value.lower_is_boundary_infinity() ||
         value.upper_is_boundary_infinity() || value.lower_is_domain_inf() ||
         value.upper_is_domain_sup() || value.infinity_sign() != 0)) {
      return false;
    }
  }
  Rational_Interval universe(UNIVERSE), upper(UNIVERSE), lower(UNIVERSE);
  upper.add_constraint(i_constraint(LESS_THAN, 3));
  lower.add_constraint(i_constraint(GREATER_OR_EQUAL, -2));
  if (!universe.is_universe() || universe.is_bounded() ||
      universe.is_empty() || universe.is_singleton() ||
      !universe.lower_is_boundary_infinity() ||
      !universe.upper_is_boundary_infinity() ||
      !universe.lower_is_domain_inf() || !universe.upper_is_domain_sup() ||
      upper.is_bounded() || upper.is_universe() || lower.is_bounded() ||
      lower.is_universe()) {
    return false;
  }
  return upper.lower_is_boundary_infinity() &&
         !upper.upper_is_boundary_infinity() &&
         !lower.lower_is_boundary_infinity() &&
         lower.upper_is_boundary_infinity();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-000703
*/
struct Extended_Policy : Native_Closed_Policy {
  static constexpr bool store_open = true;
  static constexpr bool may_contain_infinity = true;
};

/*!
  @verifies PPL-SPEC-000703
  @verifies PPL-SPEC-000704
*/
template <typename F>
bool
extended_infinity_shapes() {
  using I = Interval<F, Interval_Info_Bitset<unsigned, Extended_Policy>>;
  I plus(EMPTY), minus(EMPTY);
  plus.lower() = plus.upper() = std::numeric_limits<F>::infinity();
  minus.lower() = minus.upper() = -std::numeric_limits<F>::infinity();
  if (!plus.OK() || !minus.OK() || plus.is_empty() || minus.is_empty() ||
      !plus.is_singleton() || !minus.is_singleton() ||
      plus.infinity_sign() != 1 || minus.infinity_sign() != -1 ||
      plus.is_universe() || minus.is_universe() ||
      !plus.is_disjoint_from(minus) || plus == minus) {
    return false;
  }
  return !plus.lower_is_domain_inf() && plus.upper_is_domain_sup() &&
         minus.lower_is_domain_inf() && !minus.upper_is_domain_sup();
}

/*! @verifies PPL-SPEC-000703 Checks admitted extended infinity singleton
   classification and signs.
    @verifies PPL-SPEC-000704 Checks disjointness of opposite extended
   infinity singletons.
*/
bool
extended_infinity_values() {
#if PPL_SUPPORTED_FLOAT
  if (!extended_infinity_shapes<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!extended_infinity_shapes<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!extended_infinity_shapes<long double>()) {
    return false;
  }
#endif
  return true;
}
#endif

/*! @verifies PPL-SPEC-000704 Checks set inclusion, proper inclusion, equality
 * and disjointness against independent exact predicates. */
bool
finite_set_relations() {
  const auto sets = finite_sets();
  for (const Exact_Set& a : sets) {
    for (const Exact_Set& b : sets) {
      const Rational_Interval x = interval(a), y = interval(b);
      bool contains = true, reverse = true, disjoint = true;
      for (int n = -12; n <= 12; ++n) {
        mpq_class candidate(n, 4);
        candidate.canonicalize();
        const bool in_a = included(a, candidate),
                   in_b = included(b, candidate);
        contains = contains && (!in_b || in_a);
        reverse = reverse && (!in_a || in_b);
        disjoint = disjoint && !(in_a && in_b);
      }
      if (x.contains(y) != contains ||
          x.strictly_contains(y) != (contains && !reverse) ||
          x.is_disjoint_from(y) != disjoint ||
          (x == y) != (contains && reverse) ||
          (x != y) == (contains && reverse)) {
        return false;
      }
      for (int n = -12; n <= 12; ++n) {
        mpq_class candidate(n, 4);
        candidate.canonicalize();
        if (x.contains(candidate) != included(a, candidate) ||
            x.is_disjoint_from(candidate) == included(a, candidate)) {
          return false;
        }
      }
    }
  }
  const Rational_Interval open =
    bounded<Rational_Interval>(0, 2, true, false);
  const Integer_Interval integer = bounded<Integer_Interval>(1, 2);
  const Closed closed = bounded<Closed>(0, 2);
  return open.contains(integer) && closed.strictly_contains(open) &&
         !open.contains(closed) && integer.contains(mpq_class(3, 2)) &&
         open.contains(1) && !open.contains(0) && open.is_disjoint_from(0);
}

/*! @verifies PPL-SPEC-000705 Checks finite-boundary closure,
 * empty/ray/universe cases and closure idempotence. */
bool
closure_and_endpoint_removal() {
  if (Rational_Interval::is_always_topologically_closed() ||
      !Closed::is_always_topologically_closed()) {
    return false;
  }
  for (const Exact_Set& set : finite_sets()) {
    Rational_Interval value = interval(set);
    if (value.is_topologically_closed() !=
        (set.empty || (!set.open_lo && !set.open_hi))) {
      return false;
    }
    value.topological_closure_assign();
    if (!value.is_topologically_closed() || value.is_empty() != set.empty) {
      return false;
    }
    if (!set.empty && (value.lower() != set.lo || value.upper() != set.hi ||
                       value.lower_is_open() || value.upper_is_open())) {
      return false;
    }
    const Rational_Interval closed(value);
    value.topological_closure_assign();
    if (value != closed) {
      return false;
    }
  }
  Rational_Interval universe(UNIVERSE);
  universe.topological_closure_assign();
  if (!universe.is_universe() || !universe.is_topologically_closed()) {
    return false;
  }
  Rational_Interval lower = bounded<Rational_Interval>(0, 2), upper(lower);
  lower.remove_inf();
  upper.remove_sup();
  if (lower.contains(0) || !lower.contains(2) || !lower.lower_is_open() ||
      upper.contains(2) || !upper.contains(0) || !upper.upper_is_open()) {
    return false;
  }
  Closed closed = bounded<Closed>(0, 2);
  const Closed before(closed);
  closed.remove_inf();
  closed.remove_sup();
  return closed == before && closed.is_topologically_closed();
}

/*! @verifies PPL-SPEC-000706 Checks value/metadata exchange, retained
 * references and owned endpoint storage-size queries. */
bool
swap_and_memory() {
  Rational_Interval left = bounded<Rational_Interval>(-2, 3, true, false);
  Rational_Interval right(UNIVERSE);
  auto& l = left.lower();
  auto& u = left.upper();
  auto& info = left.info();
  const Rational_Interval old_left(left);
  left.m_swap(right);
  if (!left.is_universe() || right != old_left || &left.lower() != &l ||
      &left.upper() != &u || &left.info() != &info) {
    return false;
  }
  swap(left, right);
  Rational_Interval& alias = left;
  left.m_swap(alias);
  if (left != old_left || !right.is_universe()) {
    return false;
  }
  mpz_class large(1);
  large <<= 2049;
  left.lower() = mpq_class(-large);
  left.upper() = mpq_class(large, 3);
  const auto expected = external_memory_in_bytes(left.lower()) +
                        external_memory_in_bytes(left.upper());
  if (!left.OK() || left.external_memory_in_bytes() != expected ||
      left.total_memory_in_bytes() != sizeof(left) + expected) {
    return false;
  }
  return expected > 0 && left.lower() == mpq_class(-large) &&
         left.upper() == mpq_class(large, 3);
}

/*!
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000702
  @verifies PPL-SPEC-000703
  @verifies PPL-SPEC-000704
  @verifies PPL-SPEC-000705
  @verifies PPL-SPEC-000706
  @verifies PPL-SPEC-000707
*/
template <typename B>
bool
native_values() {
  using I = Interval<B, Interval_Info_Bitset<unsigned, Native_Closed_Policy>>;
  I value = bounded<I>(1, 4), copy(value), universe(UNIVERSE);
  const auto constraint = value.lower_constraint();
  value.lower() = B(2);
  if (!value.OK() || constraint.value() != B(1) || copy.lower() != B(1) ||
      !copy.contains(value) || !copy.strictly_contains(value) ||
      value.contains(copy) || copy.is_disjoint_from(value) ||
      !universe.is_universe() ||
      universe.is_bounded() == std::numeric_limits<B>::has_infinity) {
    return false;
  }
  if (value.external_memory_in_bytes() != 0 ||
      value.total_memory_in_bytes() != sizeof(I)) {
    return false;
  }
  value.m_swap(copy);
  if (value.lower() != B(1) || copy.lower() != B(2) ||
      !value.is_topologically_closed()) {
    return false;
  }
  value.remove_inf();
  value.remove_sup();
  value.topological_closure_assign();
  return value.lower() == B(1) && value.upper() == B(4) &&
         !value.is_empty() && !value.is_singleton() && value.is_bounded() &&
         !value.is_universe();
}

/*! @verifies PPL-SPEC-000701 Checks initialized native storage and
   independent copies.
    @verifies PPL-SPEC-000702 Checks native endpoint mutation without
   rebinding.
    @verifies PPL-SPEC-000703 Checks bounded native universes versus infinite
   endpoints.
    @verifies PPL-SPEC-000704 Checks native exact inclusion and disjointness.
    @verifies PPL-SPEC-000705 Checks closed-only native topology.
    @verifies PPL-SPEC-000706 Checks native swaps and exact memory metrics.
    @verifies PPL-SPEC-000707 Checks independent copied native cutoffs.
*/
bool
native_value_types() {
  const int previous = std::fegetround();

  struct Restore {
    int mode;

    ~Restore() {
      std::fesetround(mode);
    }
  } restore{previous};

  if (previous == -1 || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
#define CHECK_NATIVE(T)                                                      \
  if (!native_values<T>())                                                   \
  return false
  CHECK_NATIVE(char);
  CHECK_NATIVE(signed char);
  CHECK_NATIVE(unsigned char);
  CHECK_NATIVE(short);
  CHECK_NATIVE(unsigned short);
  CHECK_NATIVE(int);
  CHECK_NATIVE(unsigned int);
  CHECK_NATIVE(long);
  CHECK_NATIVE(unsigned long);
  CHECK_NATIVE(long long);
  CHECK_NATIVE(unsigned long long);
#if PPL_SUPPORTED_FLOAT
  CHECK_NATIVE(float);
#endif
#if PPL_SUPPORTED_DOUBLE
  CHECK_NATIVE(double);
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  CHECK_NATIVE(long double);
#endif
#undef CHECK_NATIVE
  return std::fegetround() == FE_UPWARD;
}

/*! @verifies PPL-SPEC-000707 Checks unconstrained special-endpoint views
 * without reading inactive numeric payloads. */
bool
unbounded_constraint_views() {
  const Rational_Interval universe(UNIVERSE);
  const auto lower = universe.lower_constraint(),
             upper = universe.upper_constraint();
  int first = 17, second = 19;
  if (lower.rel() != V_LGE || upper.rel() != V_LGE ||
      lower.convert_real(first) != V_LGE || first != 17 ||
      upper.convert_real(second) != V_LGE || second != 19) {
    return false;
  }
  Rational_Interval ray(UNIVERSE);
  ray.add_constraint(i_constraint(GREATER_THAN, 1));
  return ray.lower_constraint().rel() == V_GT &&
         ray.lower_constraint().value() == 1 &&
         ray.upper_constraint().rel() == V_LGE;
}

/*! @verifies PPL-SPEC-000708 Checks explicit logical shape claims and
 * deferred endpoint emptiness with unrelated status flags. */
bool
logical_emptiness_queries() {
  const std::array<Rational_Interval, 3> values{
    {Rational_Interval(EMPTY), bounded<Rational_Interval>(1, 4),
     Rational_Interval(UNIVERSE)}};
  for (unsigned i = 0; i != values.size(); ++i) {
    const bool empty = i == 0;
    for (I_Result status : {I_EXACT, I_INEXACT, I_CHANGED, I_UNCHANGED,
                            I_SINGULARITIES, I_EXACT | I_UNCHANGED}) {
      if (values[i].check_empty(status) != empty ||
          values[i].check_empty(I_ANY | status) != empty ||
          values[i].check_empty((I_EMPTY | I_SINGLETON) | status) != empty) {
        return false;
      }
      if (empty) {
        if (!values[i].check_empty(I_EMPTY | status)) {
          return false;
        }
      } else if (values[i].check_empty(I_NOT_EMPTY | status)) {
        return false;
      }
    }
  }
  return values[0].is_empty() && !values[1].is_empty() &&
         values[2].is_universe();
}

/*!
  \brief Nonempty-only interval policy for valid shape controls.
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000703
*/
struct Nonempty_Policy : Closed_Policy {
  static constexpr bool may_be_empty = false;
};

/*!
  @verifies PPL-SPEC-000702
  @verifies PPL-SPEC-000703
  @verifies PPL-SPEC-000704
  @verifies PPL-SPEC-000707
*/
using Nonempty =
  Interval<mpq_class, Interval_Info_Bitset<unsigned, Nonempty_Policy>>;

/*! @verifies PPL-SPEC-000702 Checks valid upper storage and metadata
   mutation.
    @verifies PPL-SPEC-000704 Checks admitted nonempty-only interval
   comparisons.
    @verifies PPL-SPEC-000707 Checks open-upper borrowed identity and relation
   snapshots.
*/
bool
open_upper_view_and_nonempty_policy() {
  Rational_Interval donor = bounded<Rational_Interval>(1, 4, false, true);
  const auto view = donor.upper_constraint();
  if (view.rel() != V_LT || &view.value() != &donor.upper() ||
      view.value() != 4) {
    return false;
  }
  donor.upper() = 5;
  donor.info().set_boundary_property(UPPER, OPEN, false);
  if (!donor.OK() || view.rel() != V_LT || view.value() != 5 ||
      donor.upper_constraint().rel() != V_LE ||
      donor.lower_constraint().rel() != V_GE) {
    return false;
  }
  const Nonempty outer = bounded<Nonempty>(-2, 2),
                 inner = bounded<Nonempty>(-1, 1);
  return outer.OK() && inner.OK() && outer.contains(inner) &&
         outer.strictly_contains(inner) && !inner.contains(outer) &&
         !outer.is_disjoint_from(inner) && inner.contains(0) &&
         inner.is_disjoint_from(3) && outer != inner && outer == outer;
}

/*!
  @verifies PPL-SPEC-000703
*/
struct Carrier_Open_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

/*!
  @verifies PPL-SPEC-000703
*/
struct Carrier_Nonempty_Policy : Carrier_Open_Policy {
  static constexpr bool may_be_empty = false;
};

/*!
  @verifies PPL-SPEC-000703
*/
template <typename I>
bool
universe_query_keeps_record(const I& value, bool expected) {
  std::ostringstream before, after;
  value.ascii_dump(before);
  const bool result = value.is_universe();
  value.ascii_dump(after);
  return result == expected && before.str() == after.str();
}

/*!
  @verifies PPL-SPEC-000703
*/
template <typename B, typename Policy>
bool
finite_carrier_extent_membership() {
  using I = Interval<B, Interval_Info_Bitset<unsigned, Policy>>;
  for (bool lower_open : {false, true}) {
    for (bool upper_open : {false, true}) {
      I value(UNIVERSE);
      if (lower_open) {
        value.remove_inf();
      }
      if (upper_open) {
        value.remove_sup();
      }
      if (!value.OK() ||
          !universe_query_keeps_record(value, !lower_open && !upper_open) ||
          value.contains(std::numeric_limits<B>::min()) == lower_open ||
          value.contains(std::numeric_limits<B>::max()) == upper_open ||
          value.lower() != std::numeric_limits<B>::min() ||
          value.upper() != std::numeric_limits<B>::max()) {
        return false;
      }
    }
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-000703
*/
template <typename F>
bool
floating_carrier_extent_membership() {
  using Ordinary =
    Interval<F, Interval_Info_Bitset<unsigned, Carrier_Open_Policy>>;
  using Extended =
    Interval<F, Interval_Info_Bitset<unsigned, Extended_Policy>>;
  for (bool lower_open : {false, true}) {
    for (bool upper_open : {false, true}) {
      Ordinary ordinary(UNIVERSE);
      Extended extended(UNIVERSE);
      if (lower_open) {
        ordinary.remove_inf();
        extended.remove_inf();
      }
      if (upper_open) {
        ordinary.remove_sup();
        extended.remove_sup();
      }
      if (!universe_query_keeps_record(ordinary, true) ||
          !universe_query_keeps_record(extended,
                                       !lower_open && !upper_open) ||
          extended.contains(-std::numeric_limits<F>::infinity()) ==
            lower_open ||
          extended.contains(std::numeric_limits<F>::infinity()) ==
            upper_open) {
        return false;
      }
    }
  }
  return true;
}
#endif

/*! @verifies PPL-SPEC-000703 Checks carrier extrema membership for finite
   open domains, admitted infinities, ordinary unbounded and closed-only
   policies. */
bool
universe_requires_every_carrier_extent_member() {
  if (!finite_carrier_extent_membership<int, Carrier_Open_Policy>() ||
      !finite_carrier_extent_membership<unsigned int,
                                        Carrier_Open_Policy>() ||
      !finite_carrier_extent_membership<signed char, Carrier_Open_Policy>() ||
      !finite_carrier_extent_membership<int, Carrier_Nonempty_Policy>()) {
    return false;
  }
  const Rational_Interval rational(UNIVERSE);
  const Integer_Interval integer(UNIVERSE);
  const Closed closed(UNIVERSE);
  const Nonempty nonempty(UNIVERSE);
  if (!universe_query_keeps_record(rational, true) ||
      !universe_query_keeps_record(integer, true) ||
      !universe_query_keeps_record(closed, true) ||
      !universe_query_keeps_record(nonempty, true)) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const int incoming = std::fegetround();

  struct Restore {
    int mode;

    ~Restore() {
      std::fesetround(mode);
    }
  } restore{incoming};

  if (incoming == -1 || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!floating_carrier_extent_membership<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!floating_carrier_extent_membership<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!floating_carrier_extent_membership<long double>()) {
    return false;
  }
#endif
  return std::fegetround() == FE_UPWARD;
#else
  return true;
#endif
}

} // namespace

/*!
  \brief Run the intervalvaluesspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000701
  @verifies PPL-SPEC-000703
  @verifies PPL-SPEC-000711
*/
int
main() {
#define RUN_CASE(name)                                                       \
  do {                                                                       \
    if (!name()) {                                                           \
      std::cerr << #name << " failed\n";                                     \
      return 1;                                                              \
    }                                                                        \
  } while (false)
  RUN_CASE(source_constraints);
  RUN_CASE(construction_copy_and_assignment);
  RUN_CASE(endpoint_references_and_constraints);
  RUN_CASE(classifications);
  RUN_CASE(finite_set_relations);
  RUN_CASE(closure_and_endpoint_removal);
  RUN_CASE(swap_and_memory);
  RUN_CASE(native_value_types);
  RUN_CASE(unbounded_constraint_views);
  RUN_CASE(logical_emptiness_queries);
  RUN_CASE(open_upper_view_and_nonempty_policy);
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  RUN_CASE(extended_infinity_values);
#endif
  RUN_CASE(universe_requires_every_carrier_extent_member);
#undef RUN_CASE
  return 0;
}

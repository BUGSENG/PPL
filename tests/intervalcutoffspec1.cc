/* Interval result flags, cutoff ownership and constraint factories.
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
#include "intervals_defs.hh"
#include <array>
#include <iostream>
#include <type_traits>
using namespace Parma_Polyhedra_Library;

namespace {

/*! @verifies PPL-SPEC-000681 Checks literal flag encodings and every valid
 * bit-pattern pair against independent Boolean vectors. */
bool
result_flag_sets() {
  if (I_EMPTY != 1U || I_SINGLETON != 2U || I_SOME != 4U ||
      I_UNIVERSE != 8U || I_NOT_EMPTY != 14U || I_ANY != 15U ||
      I_NOT_UNIVERSE != 7U || I_NOT_DEGENERATE != 6U || I_EXACT != 16U ||
      I_INEXACT != 32U || I_CHANGED != 64U || I_UNCHANGED != 128U ||
      I_SINGULARITIES != 256U) {
    return false;
  }
  for (unsigned left = 0; left != 512; ++left) {
    for (unsigned right = 0; right != 512; ++right) {
      const I_Result x = static_cast<I_Result>(left),
                     y = static_cast<I_Result>(right);
      const unsigned sum = static_cast<unsigned>(x | y);
      const unsigned common = static_cast<unsigned>(x & y);
      const unsigned difference = static_cast<unsigned>(x - y);
      unsigned place = 1, a = left, b = right;
      for (unsigned bit = 0; bit != 9; ++bit) {
        const bool av = a % 2 != 0, bv = b % 2 != 0;
        if ((sum / place) % 2 != unsigned(av || bv) ||
            (common / place) % 2 != unsigned(av && bv) ||
            (difference / place) % 2 != unsigned(av && !bv)) {
          return false;
        }
        a /= 2;
        b /= 2;
        place *= 2;
      }
      if (sum >= 512 || common >= 512 || difference >= 512) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000682 Checks criteria/argument/return traits and
 * owned/default/borrowed/rebound value holders. */
bool
cutoff_holders() {
  static_assert(!Use_By_Ref<Use_Slow_Copy, int>::value);
  static_assert(Use_By_Ref<Use_Slow_Copy, mpq_class>::value);
  static_assert(Use_By_Ref<Use_Slow_Copy, mpz_class>::value);
  static_assert(!Use_By_Ref<By_Value, mpq_class>::value);
  static_assert(Use_By_Ref<By_Ref, int>::value);
  using Owned = Val_Or_Ref<int, By_Value>;
  using Borrowed = Val_Or_Ref<int, By_Ref>;
  static_assert(std::is_same<Owned::Arg_Type, int>::value);
  static_assert(std::is_same<Owned::Return_Type, int>::value);
  static_assert(std::is_same<Borrowed::Arg_Type, int&>::value);
  static_assert(std::is_same<Borrowed::Return_Type, const int&>::value);
  Owned owned;
  if (owned.get() != 0 || int(owned) != 0) {
    return false;
  }
  int donor = 3, other = -8;
  owned.set(donor);
  Owned copied(owned);
  donor = 9;
  if (owned.get() != 3 || copied.get() != 3) {
    return false;
  }
  Owned assigned;
  if (&(assigned = other) != &assigned || assigned.get() != -8) {
    return false;
  }
  owned.set(donor, true);
  donor = -2;
  if (owned.get() != 9) {
    return false;
  }
  Borrowed borrowed;
  borrowed.set(donor);
  const Borrowed bound_copy(borrowed);
  if (&borrowed.get() != &donor || &bound_copy.get() != &donor) {
    return false;
  }
  donor = 6;
  if (bound_copy.get() != 6) {
    return false;
  }
  if (&(borrowed = other) != &borrowed || &borrowed.get() != &other) {
    return false;
  }
  const int immutable = 11;
  for (bool force : {false, true}) {
    Borrowed const_view(immutable, force);
    if (&const_view.get() != &immutable) {
      return false;
    }
    borrowed.set(immutable, force);
    if (&borrowed.get() != &immutable ||
        static_cast<const int&>(borrowed) != 11) {
      return false;
    }
  }
  Owned survivor;
  {
    const int value = 17;
    Owned local(value);
    survivor = local;
  }
  return survivor.get() == 17;
}

/*! @verifies PPL-SPEC-000683 Checks every relation-symbol mapping and
 * projection-valid numerical relation/class code. */
bool
cutoff_relations() {
  const std::array<Relation_Symbol, 6> symbols{{EQUAL, LESS_THAN,
                                                LESS_OR_EQUAL, GREATER_THAN,
                                                GREATER_OR_EQUAL, NOT_EQUAL}};
  const std::array<Result, 6> results{{V_EQ, V_LT, V_LE, V_GT, V_GE, V_NE}};
  for (unsigned k = 0; k != symbols.size(); ++k) {
    const I_Constraint_Rel rel(symbols[k]);
    if (Result(rel) != results[k] || rel.rel != results[k]) {
      return false;
    }
  }
  for (Result result : {V_EMPTY, V_LGE, V_EQ, V_LT, V_LE, V_GT, V_GE, V_NE,
                        V_EQ_MINUS_INFINITY, V_EQ_PLUS_INFINITY,
                        V_LT_PLUS_INFINITY, V_GT_MINUS_INFINITY}) {
    I_Constraint_Rel rel(result);
    const I_Constraint_Rel copy(rel);
    if (Result(copy) != result || copy.rel != result) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000684
*/
struct Copy_Error {};

/*!
  @verifies PPL-SPEC-000684
*/
struct Copy_Value {
  int value = 0;
  static bool throw_assignment;
  /*!
    @verifies PPL-SPEC-000684
  */
  Copy_Value() = default;

  /*!
    @verifies PPL-SPEC-000684
  */
  explicit Copy_Value(int v) : value(v) {
  }

  /*!
    @verifies PPL-SPEC-000684
  */
  Copy_Value(const Copy_Value&) = default;

  /*!
    @verifies PPL-SPEC-000684
  */
  Copy_Value&
  operator=(const Copy_Value& other) {
    if (throw_assignment) {
      throw Copy_Error();
    }
    value = other.value;
    return *this;
  }
};

bool Copy_Value::throw_assignment = false;

/*! @verifies PPL-SPEC-000684 Checks default/owned/borrowed constraints,
 * copy/rebinding, conversion, source lifetime and a throwing value
 * assignment. */
bool
constraint_values() {
  I_Constraint<int, By_Value> empty;
  I_Constraint<int, By_Ref> unbound;
  if (empty.rel() != V_LGE || empty.value() != 0 || unbound.rel() != V_LGE) {
    return false;
  }
  int first = 4, second = -7;
  I_Constraint<int, By_Value> owned(V_LT, first), copy(owned), assigned;
  I_Constraint<int, By_Ref> borrowed(V_GE, first), view_copy(borrowed);
  first = 8;
  if (owned.value() != 4 || copy.value() != 4 ||
      &borrowed.value() != &first || view_copy.value() != 8) {
    return false;
  }
  borrowed.set(V_LE, second);
  if (&borrowed.value() != &second || &view_copy.value() != &first ||
      borrowed.rel() != V_LE || view_copy.rel() != V_GE) {
    return false;
  }
  const int constant = 12;
  for (bool force : {false, true}) {
    borrowed.set(V_GT, constant, force);
    if (&borrowed.value() != &constant || borrowed.rel() != V_GT) {
      return false;
    }
    owned.set(V_EQ, constant, force);
    if (owned.value() != 12 || owned.rel() != V_EQ) {
      return false;
    }
  }
  I_Constraint<int, By_Value>& self = assigned;
  if (&(assigned = copy) != &assigned || &(assigned = self) != &assigned ||
      assigned.value() != 4 || assigned.rel() != V_LT) {
    return false;
  }
  assigned.set(V_NE, short(5));
  I_Constraint<int, By_Value> converted(V_GE, short(-2));
  if (assigned.value() != 5 || assigned.rel() != V_NE ||
      converted.value() != -2 || converted.rel() != V_GE) {
    return false;
  }
  {
    const I_Constraint<int, By_Value> scoped(V_LE, 17);
    assigned = scoped;
  }
  if (assigned.value() != 17 || assigned.rel() != V_LE) {
    return false;
  }
  static_assert(std::is_base_of<I_Constraint_Base, decltype(owned)>::value);
  static_assert(std::is_same<decltype(owned)::value_type, int>::value);
  I_Constraint<int, By_Value, true> extended(V_EQ, first);
  if (extended.rel() != V_EQ || extended.value() != first) {
    return false;
  }
  for (bool force : {false, true}) {
    const I_Constraint<int, By_Ref> constructor(V_GE, constant, force);
    if (&constructor.value() != &constant || constructor.rel() != V_GE) {
      return false;
    }
  }
  const Copy_Value original(2), replacement(9);
  I_Constraint<Copy_Value, By_Value> throwing(V_LT, original);
  Copy_Value::throw_assignment = true;
  bool caught = false;
  try {
    throwing.set(V_GE, replacement);
  } catch (const Copy_Error&) {
    caught = true;
  }
  Copy_Value::throw_assignment = false;
  return caught && throwing.rel() == V_GE && throwing.value().value == 2;
}

/*! @verifies PPL-SPEC-000685 Checks all default and Boolean factory overloads
 * on cheap/expensive mutable and const cutoffs. */
bool
default_and_acknowledged_factories() {
  int cheap = 3;
  const int& cheap_view = cheap;
  const auto mutable_owned = i_constraint(LESS_THAN, cheap);
  const auto const_owned = i_constraint(LESS_OR_EQUAL, cheap_view);
  static_assert(
    std::is_same<decltype(mutable_owned), const I_Constraint<int>>::value);
  static_assert(
    std::is_same<decltype(const_owned), const I_Constraint<int>>::value);
  mpq_class costly(5, 3);
  const mpq_class& costly_view = costly;
  const auto default_borrowed = i_constraint(GREATER_THAN, costly);
  if (&default_borrowed.value() != &costly) {
    return false;
  }
  for (bool acknowledge : {false, true}) {
    const auto cheap_acknowledged =
      i_constraint(EQUAL, cheap_view, acknowledge);
    const auto expensive_acknowledged =
      i_constraint(NOT_EQUAL, costly_view, acknowledge);
    const auto explicit_owned =
      i_constraint(LESS_THAN, costly_view, acknowledge, By_Value());
    const auto explicit_borrowed =
      i_constraint(GREATER_THAN, cheap_view, acknowledge, By_Ref());
    if (cheap_acknowledged.value() != cheap ||
        cheap_acknowledged.rel() != V_EQ ||
        &expensive_acknowledged.value() != &costly ||
        expensive_acknowledged.rel() != V_NE ||
        explicit_owned.value() != costly || explicit_owned.rel() != V_LT ||
        &explicit_borrowed.value() != &cheap ||
        explicit_borrowed.rel() != V_GT) {
      return false;
    }
    costly += 1;
    cheap += 1;
    if (explicit_owned.value() != costly - 1 ||
        explicit_borrowed.value() != cheap) {
      return false;
    }
  }
  return mutable_owned.value() == 3 && const_owned.value() == 3 &&
         default_borrowed.value() == mpq_class(11, 3);
}

/*! @verifies PPL-SPEC-000685 Checks an explicit factory criterion and the
 * cutoff value/reference identity. */
bool
explicit_owned_rational_factory_copies_its_named_cutoff() {
  mpq_class donor(7, 3);
  donor.canonicalize();
  const mpq_class& view = donor;
  const auto constraint = i_constraint(LESS_THAN, view, By_Value());
  static_assert(std::is_same<decltype(constraint),
                             const I_Constraint<mpq_class, By_Value>>::value,
                "The explicit value criterion must propagate to the result.");
  static_assert(!std::is_reference<decltype(constraint.value())>::value,
                "The owned cutoff is returned by value.");
  donor = -4;
  return constraint.rel() == V_LT && constraint.value() == mpq_class(7, 3);
}

/*! @verifies PPL-SPEC-000685 Checks an explicit factory criterion and the
 * cutoff value/reference identity. */
bool
explicit_borrowed_rational_factory_tracks_its_named_cutoff() {
  mpq_class donor(7, 3);
  donor.canonicalize();
  const auto constraint = i_constraint(GREATER_THAN, donor, By_Ref());
  static_assert(
    std::is_same<decltype(constraint),
                 const I_Constraint<mpq_class, By_Ref>>::value,
    "The explicit reference criterion must propagate to the result.");
  static_assert(
    std::is_same<decltype(constraint.value()), const mpq_class&>::value,
    "The borrowed cutoff must remain a const reference.");
  if (&constraint.value() != &donor || constraint.value() != donor) {
    return false;
  }
  donor = -4;
  return constraint.rel() == V_GT && &constraint.value() == &donor &&
         constraint.value() == -4;
}

/*! @verifies PPL-SPEC-000685 Checks an explicit factory criterion and the
 * cutoff value/reference identity. */
bool
explicit_const_forced_rational_factory_keeps_reference_identity() {
  const mpq_class donor(5, 2);
  const auto constraint = i_constraint(LESS_OR_EQUAL, donor, true, By_Ref());
  static_assert(
    std::is_same<decltype(constraint.value()), const mpq_class&>::value,
    "The force overload must preserve the explicit reference policy.");
  return constraint.rel() == V_LE && &constraint.value() == &donor &&
         constraint.value() == mpq_class(5, 2);
}

/*! @verifies PPL-SPEC-000685 Checks an explicit factory criterion and the
 * cutoff value/reference identity. */
bool
explicit_owned_native_factory_copies_its_named_cutoff() {
  int donor = 7;
  const int& view = donor;
  const auto constraint = i_constraint(LESS_THAN, view, By_Value());
  static_assert(
    std::is_same<decltype(constraint),
                 const I_Constraint<int, By_Value>>::value,
    "An explicit value criterion must remain explicit for cheap types.");
  donor = -4;
  return constraint.rel() == V_LT && constraint.value() == 7;
}

/*! @verifies PPL-SPEC-000685 Checks an explicit factory criterion and the
 * cutoff value/reference identity. */
bool
explicit_borrowed_native_factory_tracks_its_named_cutoff() {
  int donor = 7;
  const auto constraint = i_constraint(GREATER_THAN, donor, By_Ref());
  static_assert(
    std::is_same<decltype(constraint.value()), const int&>::value,
    "An explicit reference criterion overrides cheap-copy selection.");
  if (&constraint.value() != &donor) {
    return false;
  }
  donor = -4;
  return constraint.rel() == V_GT && &constraint.value() == &donor &&
         constraint.value() == -4;
}

/*! @verifies PPL-SPEC-000685 Checks an explicit factory criterion and the
 * cutoff value/reference identity. */
bool
explicit_const_forced_native_factory_keeps_reference_identity() {
  const int donor = 5;
  const auto constraint =
    i_constraint(GREATER_OR_EQUAL, donor, true, By_Ref());
  return constraint.rel() == V_GE && &constraint.value() == &donor &&
         constraint.value() == 5;
}

/*! @verifies PPL-SPEC-000685 Checks an explicit factory criterion and the
 * cutoff value/reference identity. */
bool
explicit_slow_copy_factory_uses_existing_ownership_trait() {
  int cheap = 3;
  const auto owned = i_constraint(LESS_THAN, cheap, Use_Slow_Copy());
  mpq_class costly(5, 3);
  const auto borrowed =
    i_constraint(GREATER_OR_EQUAL, costly, Use_Slow_Copy());
  if (&borrowed.value() != &costly) {
    return false;
  }
  cheap = 11;
  costly = -7;
  return owned.rel() == V_LT && owned.value() == 3 &&
         borrowed.rel() == V_GE && borrowed.value() == -7;
}

} // namespace

/*!
  \brief Run the intervalcutoffspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000681
  @verifies PPL-SPEC-000682
  @verifies PPL-SPEC-000683
  @verifies PPL-SPEC-000684
  @verifies PPL-SPEC-000685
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
  RUN_CASE(result_flag_sets);
  RUN_CASE(cutoff_holders);
  RUN_CASE(cutoff_relations);
  RUN_CASE(constraint_values);
  RUN_CASE(default_and_acknowledged_factories);
  RUN_CASE(explicit_owned_rational_factory_copies_its_named_cutoff);
  RUN_CASE(explicit_borrowed_rational_factory_tracks_its_named_cutoff);
  RUN_CASE(explicit_const_forced_rational_factory_keeps_reference_identity);
  RUN_CASE(explicit_owned_native_factory_copies_its_named_cutoff);
  RUN_CASE(explicit_borrowed_native_factory_tracks_its_named_cutoff);
  RUN_CASE(explicit_const_forced_native_factory_keeps_reference_identity);
  RUN_CASE(explicit_slow_copy_factory_uses_existing_ownership_trait);
#undef RUN_CASE
  return 0;
}

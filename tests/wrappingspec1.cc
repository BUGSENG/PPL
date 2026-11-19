/* Bounded-integer interval and Box wrapping contracts.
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

#include "ppl_test.hh"
#include "wrappingoracle.hh"
#include <cfenv>
#include <memory>

namespace {

using namespace Wrapping_Oracle;

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
all_width_residues() {
  for (auto w : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    for (auto r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const mpz_class p = period(w), half = p / 2;
      const Axis target = machine_range(w, r);
      const Integer_Interval refinement = interval<Integer_Interval>(target);
      const std::vector<mpz_class> values = {-p - 1,   -p,    -1,       0,
                                             half - 1, half,  half + 1, p - 1,
                                             p,        p + 1, 2 * p + 3};
      for (const mpz_class& z : values) {
        Integer_Interval value(z);
        value.wrap_assign(w, r, refinement);
        const mpz_class expected = residue(z, w, r);
        if (!value.OK() || !value.is_singleton() ||
            value.lower() != expected ||
            !same(Product{{axis(refinement)}, false},
                  Product{{target}, false})) {
          return false;
        }
      }
      Integer_Interval all(0);
      all.assign(UNIVERSE);
      all.wrap_assign(w, r, refinement);
      if (!all.OK() ||
          !same(Product{{axis(all)}, false}, Product{{target}, false})) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001041
  @verifies PPL-SPEC-001042
*/
template <typename I>
bool
bounded_interval_family(bool fractional) {
  for (auto r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    const Axis machine = machine_range(BITS_8, r);
    std::vector<Axis> refinements = {
      machine,           bounded(3, 19),      bounded(-23, -3),
      bounded(257, 260), bounded(-130, -126), bounded(1, 0)};
    for (int first : {-257, -1, 0, 126, 254, 257}) {
      for (int length : {0, 3, 255, 256}) {
        for (unsigned flags = 0; flags < 4; ++flags) {
          if (!I::info_type::store_open && flags) {
            continue;
          }
          Axis entry = bounded(first, first + length, flags & 1U, flags & 2U);
          if (fractional && length) {
            entry.lower += q(1, 3);
            entry.upper -= q(1, 3);
          }
          for (const Axis& j : refinements) {
            I value = interval<I>(entry);
            const I refinement = interval<I>(j);
            const Axis actual_entry = axis(value),
                       actual_j = axis(refinement),
                       expected = integer_image(actual_entry, actual_j, r);
            const std::string saved = record(refinement);
            value.wrap_assign(BITS_8, r, refinement);
            const Axis actual = axis(value);
            if (!value.OK() || !subset(expected, actual) ||
                !subset(actual, actual_j) || record(refinement) != saved) {
              return false;
            }
            if (!flags && !fractional && subset(actual_j, machine) &&
                !same(Product{{expected}, false}, Product{{actual}, false})) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
bounded_integer_images() {
  return bounded_interval_family<Integer_Interval>(false) &&
         bounded_interval_family<Interval<int, Integer_Interval_Info>>(
           false) &&
         bounded_interval_family<Interval<int, Rational_Interval_Info>>(
           false) &&
         bounded_interval_family<Rational_Interval>(false) &&
         bounded_interval_family<Rational_Interval>(true);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
floating_interval_profiles() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::fegetenv(&saved) != 0 || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  ok = bounded_interval_family<
         Interval<float, Floating_Real_Open_Interval_Info>>(false) &&
       ok;
  ok = bounded_interval_family<
         Interval<float, Floating_Real_Open_Interval_Info>>(true) &&
       ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = bounded_interval_family<
         Interval<double, Floating_Real_Open_Interval_Info>>(false) &&
       ok;
  ok = bounded_interval_family<
         Interval<double, Floating_Real_Open_Interval_Info>>(true) &&
       ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = bounded_interval_family<
         Interval<long double, Floating_Real_Open_Interval_Info>>(false) &&
       ok;
  ok = bounded_interval_family<
         Interval<long double, Floating_Real_Open_Interval_Info>>(true) &&
       ok;
#endif
  if (std::fegetround() != FE_UPWARD) {
    ok = false;
  }
  if (std::fesetenv(&saved) != 0) {
    ok = false;
  }
#endif
  return ok;
}

/*! @verifies PPL-SPEC-001042 */
bool
admitted_aliases_and_shapes() {
  for (auto r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    for (int k : {0, 1, 3}) {
      Rational_Interval self(k);
      const I_Result result = self.wrap_assign(BITS_8, r, self);
      if (!self.OK() || !self.is_singleton() || self.lower() != k ||
          !(result & I_SINGLETON)) {
        return false;
      }
      for (bool upper : {false, true}) {
        Rational_Interval value(0);
        value.join_assign(3);
        const mpq_class entry = upper ? value.upper() : value.lower();
        value.wrap_assign(BITS_8, r, upper ? value.upper() : value.lower());
        if (!value.OK() || !value.is_singleton() || value.lower() != entry) {
          return false;
        }
      }
    }
  }
  Rational_Interval empty(EMPTY);
  const Rational_Interval outside(257);
  if (!(empty.wrap_assign(BITS_8, UNSIGNED, outside) & I_EMPTY) ||
      !empty.is_empty()) {
    return false;
  }
  Rational_Interval source(257);
  const I_Result result = source.wrap_assign(BITS_8, UNSIGNED, outside);
  if (!(result & I_EMPTY) || !source.is_empty() || outside.lower() != 257) {
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001043 */
bool
box_overflow_and_guards() {
  const Variable a(0), b(1);
  const Variables_Set selected(a);
  const std::vector<std::vector<Linear>> guards = {
    {{{0, 0}, 0, 1}},   {{{0, 0}, -1, 1}}, {{{1, 0}, -2, 1}},
    {{{-1, 0}, 19, 1}}, {{{-1, 1}, 0, 1}}, {{{0, -1}, 1, 1}},
    {{{0, 1}, -1, 1}}};
  std::vector<Axis> sources = {bounded(-1, 1),
                               bounded(254, 257),
                               bounded(-129, -126),
                               bounded(0, 0),
                               bounded(0, 256),
                               bounded(0, 256, true, true),
                               bounded(q(1, 3), q(2, 3)),
                               Axis{},
                               ray(0, true, true),
                               bounded(1, 0)};
  for (auto r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    for (auto overflow :
         {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED, OVERFLOW_IMPOSSIBLE}) {
      for (const Axis& entry : sources) {
        for (unsigned g = 0; g <= guards.size(); ++g) {
          const std::vector<Linear> rows =
            g ? guards[g - 1] : std::vector<Linear>{};
          Constraint_System cs;
          for (const Linear& row : rows) {
            cs.insert(constraint(row));
          }
          const std::string saved = record(cs), vars = record(selected);
          Rational_Box value(2);
          value.set_interval(a, interval<Rational_Interval>(entry));
          value.set_interval(b, Rational_Interval(q(1, 2)));
          const Axis expected = concrete_box_image(entry, r, overflow, rows);
          value.wrap_assign(selected, BITS_8, r, overflow, g ? &cs : nullptr);
          const Product actual = observe(value),
                        required{{expected, bounded(q(1, 2), q(1, 2))},
                                 empty(expected)};
          if (!value.OK() || value.space_dimension() != 2 ||
              !subset(required, actual) || record(cs) != saved ||
              record(selected) != vars) {
            return false;
          }
          if (!actual.forced_empty &&
              !same(Product{{actual.axes[1]}, false},
                    Product{{bounded(q(1, 2), q(1, 2))}, false})) {
            return false;
          }
          if (g && guards[g - 1][0].a == std::vector<int>({0, 0}) &&
              guards[g - 1][0].b < 0 && !value.is_empty()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001043 */
bool
wide_limits_flags_and_validation() {
  const Variable a(0), b(1);
  const Variables_Set selected(a);
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    for (auto r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      for (auto overflow :
           {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED, OVERFLOW_IMPOSSIBLE}) {
        const Axis target = machine_range(width, r);
        Rational_Box value(1);
        value.wrap_assign(selected, width, r, overflow);
        if (!value.OK() || !same(observe(value), Product{{target}, false})) {
          return false;
        }
        const mpq_class past = target.upper + 1;
        Rational_Box point(1);
        point.set_interval(a, Rational_Interval(past));
        point.wrap_assign(selected, width, r, overflow);
        if (overflow == OVERFLOW_WRAPS) {
          if (!same(observe(point),
                    Product{{bounded(target.lower, target.lower)}, false})) {
            return false;
          }
        } else if (overflow == OVERFLOW_IMPOSSIBLE) {
          if (!point.is_empty()) {
            return false;
          }
        } else if (!same(observe(point), Product{{target}, false})) {
          return false;
        }
      }
    }
  }
  Rational_Box input(2);
  input.set_interval(a, interval<Rational_Interval>(bounded(-1, 257)));
  input.set_interval(b, Rational_Interval(q(1, 2)));
  Constraint_System cs;
  cs.insert(a >= 2);
  const Product entry = observe(input);
  Rational_Box expected(input);
  expected.wrap_assign(selected, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);
  for (unsigned threshold : {0U, 1U, 16U, ~0U}) {
    for (bool individual : {false, true}) {
      Rational_Box value(input);
      value.wrap_assign(selected, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs,
                        threshold, individual);
      if (!same(observe(value), observe(expected))) {
        return false;
      }
    }
  }
  const Variables_Set none;
  using Native = Box<Interval<int, Integer_Interval_Info>>;
  Native native(1);
  native.set_interval(a, Interval<int, Integer_Interval_Info>(3));
  native.wrap_assign(none, BITS_128, UNSIGNED, OVERFLOW_WRAPS);
  if (!native.OK() || native.get_interval(a).lower() != 3) {
    return false;
  }
  Constraint_System refine;
  refine.insert(a <= 0);
  Rational_Box empty_selection(input);
  empty_selection.wrap_assign(none, BITS_128, UNSIGNED, OVERFLOW_WRAPS,
                              &refine);
  Product expected_refined = entry;
  expected_refined.axes[0] = intersect(entry.axes[0], bounded(-1, 0));
  if (!same(observe(empty_selection), expected_refined)) {
    return false;
  }
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    for (bool empty_vars : {false, true}) {
      Rational_Box value(1, kind);
      const Product saved = observe(value);
      Constraint_System bad;
      bad.set_space_dimension(2);
      bool caught = false;
      try {
        value.wrap_assign(empty_vars ? none : selected, BITS_8, UNSIGNED,
                          OVERFLOW_WRAPS, &bad);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !same(observe(value), saved) ||
          value.space_dimension() != 1) {
        return false;
      }
      caught = false;
      try {
        value.wrap_assign(Variables_Set(b), BITS_8, UNSIGNED, OVERFLOW_WRAPS);
      } catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || !same(observe(value), saved) ||
          value.space_dimension() != 1) {
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001042 */
struct Exact_Checked_Interval_Policy : Rational_Interval_Info_Policy {
  static const bool check_inexact = true;
};

/*!
  @verifies PPL-SPEC-001042
*/
using Exact_Checked_Interval_Info =
  Interval_Info_Bitset<unsigned, Exact_Checked_Interval_Policy>;

/*!
  @verifies PPL-SPEC-001042
*/
template <typename I>
bool
conservative_range_fallback(
  Bounded_Integer_Type_Width width,
  Bounded_Integer_Type_Representation representation) {
  I value(0);
  value.join_assign(3);
  I refinement(0);
  refinement.join_assign(7);
  const std::string saved = record(refinement);
  (void)value.wrap_assign(width, representation, refinement);
  return value.OK() && subset(bounded(0, 3), axis(value)) &&
         subset(axis(value), bounded(0, 7)) && record(refinement) == saved;
}

/*! @verifies PPL-SPEC-001042 */
bool
finite_range_and_checked_information() {
  Bounded_Integer_Type_Width native_width = BITS_8;
  bool admitted = true;
  switch (std::numeric_limits<unsigned int>::digits) {
  case 8:
    native_width = BITS_8;
    break;
  case 16:
    native_width = BITS_16;
    break;
  case 32:
    native_width = BITS_32;
    break;
  case 64:
    native_width = BITS_64;
    break;
  case 128:
    native_width = BITS_128;
    break;
  default:
    admitted = false;
    break;
  }
  for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    if (admitted &&
        !conservative_range_fallback<Interval<int, Integer_Interval_Info>>(
          native_width, representation)) {
      return false;
    }
    if (!conservative_range_fallback<
          Interval<mpq_class, Exact_Checked_Interval_Info>>(BITS_8,
                                                            representation)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001042
*/
bool
entry_refinement_result(const Axis& actual, const Axis& entry,
                        const Axis& refinement,
                        Bounded_Integer_Type_Representation representation) {
  const Axis expected = integer_image(entry, refinement, representation);
  return subset(expected, actual) && subset(actual, refinement);
}

/*!
  @verifies PPL-SPEC-001042
*/
template <typename I>
bool
wrapping_alias_profile() {
  std::vector<Axis> entries = {
    bounded(257, 257),     bounded(-257, -257),       bounded(0, 256),
    bounded(0, 3),         bounded(0, 3, true, true), Axis{},
    ray(257, true, false), ray(-257, false, false)};
  if constexpr (I::info_type::may_be_empty) {
    entries.push_back(bounded(254, 257));
    entries.push_back(bounded(126, 130));
  }
  for (auto r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    for (const Axis& entry : entries) {
      if (I::info_type::store_open ||
          (!entry.lower_open && !entry.upper_open) || entry.lower_infinite ||
          entry.upper_infinite) {
        I self = interval<I>(entry);
        const Axis before = axis(self);
        const Axis expected = integer_image(before, before, r);
        if (I::info_type::may_be_empty || !empty(expected)) {
          I control = interval<I>(entry);
          const I copied_refinement = interval<I>(entry);
          self.wrap_assign(BITS_8, r, self);
          control.wrap_assign(BITS_8, r, copied_refinement);
          if (!self.OK() || !control.OK() ||
              !entry_refinement_result(axis(self), before, before, r) ||
              !same(Product{{axis(self)}, false},
                    Product{{axis(control)}, false}) ||
              !same(Product{{axis(copied_refinement)}, false},
                    Product{{before}, false})) {
            return false;
          }
        }
      }
      for (bool upper : {false, true}) {
        I value = interval<I>(entry);
        const Axis before = axis(value);
        if (upper ? before.upper_infinite : before.lower_infinite) {
          continue;
        }
        const auto& borrowed = upper ? value.upper() : value.lower();
        const typename I::boundary_type copied(borrowed);
        const mpq_class boundary = upper ? before.upper : before.lower;
        const Axis refinement = bounded(boundary, boundary);
        if (!I::info_type::may_be_empty &&
            empty(integer_image(before, refinement, r))) {
          continue;
        }
        I control = interval<I>(entry);
        value.wrap_assign(BITS_8, r, borrowed);
        control.wrap_assign(BITS_8, r, copied);
        mpq_class saved;
        assign_r(saved, copied, ROUND_NOT_NEEDED);
        if (!value.OK() || !control.OK() || saved != boundary ||
            !entry_refinement_result(axis(value), before, refinement, r) ||
            !same(Product{{axis(value)}, false},
                  Product{{axis(control)}, false})) {
          return false;
        }
      }
    }
  }
  for (auto r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    I value(0);
    value.join_assign(3);
    value.wrap_assign(BITS_8, r, 1);
    if (!value.OK() || !value.is_singleton() || !value.contains(1)) {
      return false;
    }
  }
  if constexpr (I::info_type::may_be_empty) {
    for (auto r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      I self(0);
      self.assign(EMPTY);
      if (!(self.wrap_assign(BITS_8, r, self) & I_EMPTY) ||
          !self.is_empty()) {
        return false;
      }
      const I refinement(1);
      I empty_value(0);
      empty_value.assign(EMPTY);
      if (!(empty_value.wrap_assign(BITS_8, r, refinement) & I_EMPTY) ||
          !empty_value.is_empty() || !refinement.contains(1)) {
        return false;
      }
      if (!(empty_value.wrap_assign(BITS_8, r, 1) & I_EMPTY) ||
          !empty_value.is_empty()) {
        return false;
      }
      if (!(empty_value.wrap_assign(BITS_8, r, refinement.lower()) &
            I_EMPTY) ||
          !empty_value.is_empty()) {
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001042 */
struct Nonempty_Wrap_Policy : Rational_Interval_Info_Policy {
  static constexpr bool may_be_empty = false;
};

/*!
  @verifies PPL-SPEC-001042
*/
using Nonempty_Wrap_Info =
  Interval_Info_Bitset<unsigned, Nonempty_Wrap_Policy>;
/*!
  @verifies PPL-SPEC-001042
*/
using Checked_Wrap_Number =
  Checked_Number<int, Checked_Number_Transparent_Policy<int>>;
/*!
  @verifies PPL-SPEC-001042
*/
using Checked_Wrap_Interval =
  Interval<Checked_Wrap_Number, Rational_Interval_Info>;

/*! @verifies PPL-SPEC-001042 */
bool
entry_refinement_aliases() {
  bool okay =
    wrapping_alias_profile<Rational_Interval>() &&
    wrapping_alias_profile<Integer_Interval>() &&
    wrapping_alias_profile<Interval<int, Integer_Interval_Info>>() &&
    wrapping_alias_profile<
      Interval<mpq_class, Exact_Checked_Interval_Info>>() &&
    wrapping_alias_profile<Interval<int, Rational_Interval_Info>>() &&
    wrapping_alias_profile<Checked_Wrap_Interval>() &&
    wrapping_alias_profile<Interval<mpq_class, Nonempty_Wrap_Info>>();
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::fegetenv(&saved) != 0 || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  try {
#if PPL_SUPPORTED_FLOAT
    okay = wrapping_alias_profile<
             Interval<float, Floating_Real_Open_Interval_Info>>() &&
           okay;
#endif
#if PPL_SUPPORTED_DOUBLE
    okay = wrapping_alias_profile<
             Interval<double, Floating_Real_Open_Interval_Info>>() &&
           okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    okay = wrapping_alias_profile<
             Interval<long double, Floating_Real_Open_Interval_Info>>() &&
           okay;
#endif
  } catch (...) {
    std::fesetenv(&saved);
    throw;
  }
  okay = std::fegetround() == FE_UPWARD && okay;
  okay = std::fesetenv(&saved) == 0 && okay;
#endif
  return okay;
}

/* @verifies PPL-SPEC-001042 */
struct Wrapping_Prefix {
  /* @verifies PPL-SPEC-001042 */
  virtual ~Wrapping_Prefix() = default;
  unsigned marker = 71;
};

/*!
  @verifies PPL-SPEC-001042
*/
struct Derived_Wrapping_Interval : Wrapping_Prefix, Rational_Interval {
  /*!
    @verifies PPL-SPEC-001042
  */
  explicit Derived_Wrapping_Interval(int value) : Rational_Interval(value) {
  }

  /*! \brief
    Return a deliberately unusable overloaded address.

    This fixture detects code that uses overloaded operator& instead of
    std::addressof to obtain the actual object address.

    \return
    A null pointer, for both const and non-const access.

    @verifies PPL-SPEC-001042
  */
  Derived_Wrapping_Interval*
  operator&() {
    return nullptr;
  }

  /*! \brief
    Return a deliberately unusable overloaded address.

    This fixture detects code that uses overloaded operator& instead of
    std::addressof to obtain the actual object address.

    \return
    A null pointer, for both const and non-const access.

    @verifies PPL-SPEC-001042
  */
  const Derived_Wrapping_Interval*
  operator&() const {
    return nullptr;
  }

  /*! \brief
    Forward invariant checking through the rational-interval base.

    \return
    The result of Rational_Interval::OK().

    @verifies PPL-SPEC-001042
  */
  bool
  OK() const {
    return Rational_Interval::OK();
  }
};

/*! @verifies PPL-SPEC-001042 */
bool
derived_and_distinct_refinements() {
  for (auto r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Derived_Wrapping_Interval derived(257);
    Rational_Interval& base = derived;
    if (static_cast<const void*>(std::addressof(derived)) ==
        static_cast<const void*>(std::addressof(base))) {
      return false;
    }
    base.wrap_assign(BITS_8, r, derived);
    if (!base.OK() || !base.is_empty() || derived.marker != 71) {
      return false;
    }
    const Derived_Wrapping_Interval refinement(257);
    Rational_Interval value(257);
    value.wrap_assign(BITS_8, r, refinement);
    if (!value.is_empty() || refinement.lower() != 257 ||
        refinement.upper() != 257 || refinement.marker != 71) {
      return false;
    }
    Derived_Wrapping_Interval empty(0);
    empty.assign(EMPTY);
    Rational_Interval& empty_base = empty;
    if (!(empty_base.wrap_assign(BITS_8, r, empty) & I_EMPTY) ||
        !empty_base.is_empty() || empty.marker != 71) {
      return false;
    }
    if (!(empty_base.wrap_assign(BITS_8, r, refinement) & I_EMPTY) ||
        !empty_base.is_empty()) {
      return false;
    }
    const Integer_Interval other_refinement(3);
    for (const Axis& entry : std::vector<Axis>{
           bounded(257, 257), bounded(0, 256), Axis{}, bounded(1, 0)}) {
      Rational_Interval result = interval<Rational_Interval>(entry);
      result.wrap_assign(BITS_8, r, other_refinement);
      if (!result.OK() ||
          !entry_refinement_result(axis(result), entry, bounded(3, 3), r) ||
          other_refinement.lower() != 3 || other_refinement.upper() != 3) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001042 */
bool
borrowed_refinement_subobjects() {
  Axis unbounded;
  unbounded.lower_infinite = false;
  unbounded.lower = q(1, 2);
  unbounded.lower_open = false;
  for (auto r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    Rational_Interval empty_value(0);
    empty_value.assign(EMPTY);
    const mpz_class independent_refinement(2);
    if (!(empty_value.wrap_assign(BITS_8, r, independent_refinement) &
          I_EMPTY) ||
        !empty_value.is_empty()) {
      return false;
    }
    for (bool upper : {false, true}) {
      Rational_Interval value(257);
      const mpz_class& borrowed =
        upper ? value.upper().get_num() : value.lower().get_num();
      const mpz_class copied(borrowed);
      Rational_Interval control(257);
      value.wrap_assign(BITS_8, r, borrowed);
      control.wrap_assign(BITS_8, r, copied);
      if (!value.OK() || !value.is_empty() || !control.is_empty() ||
          copied != 257) {
        return false;
      }
      Checked_Wrap_Interval checked(257), checked_control(257);
      const int& raw =
        upper ? checked.upper().raw_value() : checked.lower().raw_value();
      const int raw_copy = raw;
      checked.wrap_assign(BITS_8, r, raw);
      checked_control.wrap_assign(BITS_8, r, raw_copy);
      if (!checked.OK() || !checked.is_empty() ||
          !checked_control.is_empty() || raw_copy != 257) {
        return false;
      }
    }
    for (const Axis& entry :
         std::vector<Axis>{unbounded, bounded(q(1, 2), q(1025, 2))}) {
      for (bool upper : {false, true}) {
        if (upper && entry.upper_infinite) {
          continue;
        }
        Rational_Interval value = interval<Rational_Interval>(entry),
                          control = interval<Rational_Interval>(entry);
        const mpz_class& borrowed =
          upper ? value.upper().get_den() : value.lower().get_den();
        const mpz_class copied(borrowed);
        value.wrap_assign(BITS_8, r, borrowed);
        control.wrap_assign(BITS_8, r, copied);
        if (!value.OK() || !value.is_singleton() || value.lower() != 2 ||
            !control.is_singleton() || control.lower() != 2 || copied != 2 ||
            !entry_refinement_result(axis(value), entry, bounded(2, 2), r)) {
          return false;
        }
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001042 */
template <typename B>
struct Split_Wrap_Policy : Rational_Interval_Info_Policy {
  static constexpr bool may_be_empty = false;
  static constexpr bool store_special = !std::numeric_limits<B>::has_infinity;
};

/* @verifies PPL-SPEC-001042 */
template <typename B>
using Split_Wrap_Interval =
  Interval<B, Interval_Info_Bitset<unsigned, Split_Wrap_Policy<B>>>;

/*!
  @verifies PPL-SPEC-001042
*/
template <typename I>
bool
split_refinement_case(const Axis& entry, const Axis& target,
                      Bounded_Integer_Type_Representation r, bool self) {
  I value = interval<I>(entry);
  const I refinement = interval<I>(target);
  const Axis actual_entry = axis(value), actual_target = axis(refinement);
  const Axis required = integer_image(actual_entry, actual_target, r);
  if constexpr (!I::info_type::may_be_empty) {
    if (empty(required)) {
      return true;
    }
  }
  if (self) {
    value.wrap_assign(BITS_8, r, value);
  } else {
    value.wrap_assign(BITS_8, r, refinement);
  }
  const Axis actual = axis(value);
  if (!value.OK() || !subset(required, actual) ||
      !subset(actual, actual_target) ||
      !same(Product{{axis(refinement)}, false},
            Product{{actual_target}, false})) {
    return false;
  }
  const Axis machine = machine_range(BITS_8, r);
  const bool least =
    !actual_entry.lower_open && !actual_entry.upper_open &&
    !actual_target.lower_open && !actual_target.upper_open &&
    !actual_target.lower_infinite && !actual_target.upper_infinite &&
    actual_entry.lower.get_den() == 1 && actual_entry.upper.get_den() == 1 &&
    actual_target.lower.get_den() == 1 &&
    actual_target.upper.get_den() == 1 && subset(actual_target, machine);
  return !least || same(Product{{actual}, empty(actual)},
                        Product{{required}, empty(required)});
}

/*!
  @verifies PPL-SPEC-001042
*/
template <typename I>
bool
split_refinement_profile() {
  using B = typename I::boundary_type;
  for (auto r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    const int low = r == UNSIGNED ? 0 : -128;
    const int high = r == UNSIGNED ? 255 : 127;
    for (int p : {r == UNSIGNED ? 256 : 128, r == UNSIGNED ? 0 : -128}) {
      for (bool fraction : {false, true}) {
        if (fraction && std::numeric_limits<B>::is_integer) {
          continue;
        }
        const mpq_class lo = fraction ? q(2 * p - 1, 2) : mpq_class(p - 2);
        const mpq_class hi = fraction ? q(2 * p + 3, 2) : mpq_class(p + 1);
        for (bool open_low : {false, true}) {
          for (bool open_high : {false, true}) {
            const Axis entry = bounded(lo, hi, open_low, open_high);
            const std::vector<Axis> targets{bounded(low, high),
                                            bounded(high - 2, high + 2),
                                            bounded(low - 2, low + 2),
                                            bounded(low + 2, high - 2),
                                            Axis{},
                                            ray(low + 2, false, false),
                                            ray(high - 2, true, false),
                                            bounded(low + 1, high - 1)};
            for (Axis target : targets) {
              for (bool target_open_low : {false, true}) {
                for (bool target_open_high : {false, true}) {
                  if ((target.lower_infinite && target_open_low) ||
                      (target.upper_infinite && target_open_high)) {
                    continue;
                  }
                  target.lower_open = target_open_low;
                  target.upper_open = target_open_high;
                  if (!split_refinement_case<I>(entry, target, r, false)) {
                    return false;
                  }
                }
              }
            }
            if (!split_refinement_case<I>(entry, entry, r, true)) {
              return false;
            }
          }
        }
      }
    }
    for (int cutoff : {low, high}) {
      I value = interval<I>(
        bounded(r == UNSIGNED ? 254 : 126, r == UNSIGNED ? 257 : 129));
      const B scalar(cutoff);
      value.wrap_assign(BITS_8, r, scalar);
      if (!value.OK() || !value.is_singleton() ||
          !contains(axis(value), mpq_class(cutoff))) {
        return false;
      }
      mpq_class saved;
      assign_r(saved, scalar, ROUND_NOT_NEEDED);
      if (saved != cutoff) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001042 Checks split images with one or both surviving
 * arms, open and unbounded refinements, scalar refinements and self aliases.
 * Nonempty-only policies use cases with a nonempty retained integer image. */
bool
nonempty_split_refinements() {
  bool okay =
    split_refinement_profile<Interval<mpq_class, Nonempty_Wrap_Info>>() &&
    split_refinement_profile<Split_Wrap_Interval<int>>() &&
    split_refinement_profile<Rational_Interval>();
  for (auto r : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    for (int cutoff : {r == UNSIGNED ? 0 : -128, r == UNSIGNED ? 255 : 127}) {
      auto value = interval<Interval<mpq_class, Nonempty_Wrap_Info>>(
        bounded(r == UNSIGNED ? 254 : 126, r == UNSIGNED ? 257 : 129));
      value.wrap_assign(BITS_8, r, cutoff);
      okay =
        value.OK() && value.is_singleton() && value.lower() == cutoff && okay;
    }
  }
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::fegetenv(&saved) != 0 || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  try {
#if PPL_SUPPORTED_FLOAT
    okay = split_refinement_profile<Split_Wrap_Interval<float>>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
    okay = split_refinement_profile<Split_Wrap_Interval<double>>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    okay =
      split_refinement_profile<Split_Wrap_Interval<long double>>() && okay;
#endif
    okay = std::fegetround() == FE_UPWARD && okay;
  } catch (...) {
    std::fesetenv(&saved);
    throw;
  }
  okay = std::fesetenv(&saved) == 0 && okay;
#endif
  return okay;
}
} // namespace

BEGIN_MAIN
DO_TEST(all_width_residues);
DO_TEST(bounded_integer_images);
DO_TEST(floating_interval_profiles);
DO_TEST(admitted_aliases_and_shapes);
DO_TEST(box_overflow_and_guards);
DO_TEST(wide_limits_flags_and_validation);
DO_TEST(finite_range_and_checked_information);
DO_TEST(entry_refinement_aliases);
DO_TEST(derived_and_distinct_refinements);
DO_TEST(borrowed_refinement_subobjects);
DO_TEST(nonempty_split_refinements);
END_MAIN

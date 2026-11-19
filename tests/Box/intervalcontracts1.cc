/* Test interval complement/intersection and Box status/construction
contracts. Copyright (C) 2001-2010 Roberto Bagnara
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
#include <string>
#include <array>
#include <cmath>
#include <limits>
#include <initializer_list>
#include <vector>
#include <sstream>
#include <type_traits>

#if !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))
#include <cerrno>
#include <csignal>
#include <sys/wait.h>
#include <unistd.h>
#endif // !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))

namespace {

/*!
  @verifies PPL-SPEC-000723
*/
struct Closed_Rational_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_open = false;
};

/*!
  @verifies PPL-SPEC-000723
*/
struct Native_Closed_Policy : Closed_Rational_Policy {
  static constexpr bool store_special = false;
};

/*!
  @verifies PPL-SPEC-000723
*/
struct Native_Open_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

/*!
  @verifies PPL-SPEC-000723
*/
struct Extended_Open_Policy : Native_Open_Policy {
  static constexpr bool may_contain_infinity = true;
};

/*!
  @verifies PPL-SPEC-000723
*/
struct Extended_Integer_Number_Policy
  : Checked_Number_Transparent_Policy<signed char> {
  static constexpr bool has_infinity = true;
  static constexpr bool has_nan = true;
  static constexpr bool check_overflow = true;
};

/*!
  @verifies PPL-SPEC-000723
*/
struct Extended_Integer_Info_Policy : Native_Closed_Policy {
  static constexpr bool may_contain_infinity = true;
};
#if PPL_SUPPORTED_DOUBLE
/*!
  \brief Instrument coordinate metadata identity and replacement histories.
  @verifies PPL-SPEC-000951
  @verifies PPL-SPEC-000952
*/
unsigned next_info_identity;
/*!
  \brief Instrument coordinate metadata identity and replacement histories.
  @verifies PPL-SPEC-000951
  @verifies PPL-SPEC-000952
*/
unsigned next_info_assignment;

/*!
  \brief Instrument coordinate metadata identity and replacement histories.
  @verifies PPL-SPEC-000951
  @verifies PPL-SPEC-000952
*/
struct Per_Element_Info : Interval_Info_Bitset<unsigned, Native_Open_Policy> {
  unsigned identity;
  unsigned assignment_serial = 0;

  /*!
    \brief Instrument coordinate metadata identity and replacement histories.
    @verifies PPL-SPEC-000951
    @verifies PPL-SPEC-000952
  */
  Per_Element_Info() : identity(++next_info_identity) {
  }

  /*!
    \brief Instrument coordinate metadata identity and replacement histories.
    @verifies PPL-SPEC-000951
    @verifies PPL-SPEC-000952
  */
  void
  clear() {
    Interval_Info_Bitset<unsigned, Native_Open_Policy>::clear();
    assignment_serial = ++next_info_assignment;
  }
};
#endif
/*!
  @verifies PPL-SPEC-000723
*/
using Closed_Rational =
  Interval<mpq_class, Interval_Info_Bitset<unsigned, Closed_Rational_Policy>>;
/*!
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000723
*/
using Native_Integer =
  Interval<int, Interval_Info_Bitset<unsigned, Native_Closed_Policy>>;

/*!
  \brief A custom interval may deliberately defer its emptiness result. Its
    default construction also differs from UNIVERSE, so constructors must
    initialize it.
  @verifies PPL-SPEC-000952
  @verifies PPL-SPEC-000681
*/
struct Lazy_Interval : Rational_Interval {
  /*!
    \brief Interval fixture with deferred emptiness status and explicit
      construction.
    @verifies PPL-SPEC-000952
    @verifies PPL-SPEC-000681
  */
  Lazy_Interval() : Rational_Interval(EMPTY) {
  }

  /*!
    \brief Interval fixture with deferred emptiness status and explicit
      construction.
    \param k Selected exact reference-case index.
    @verifies PPL-SPEC-000952
    @verifies PPL-SPEC-000681
  */
  explicit Lazy_Interval(Degenerate_Element k) : Rational_Interval(k) {
  }

  /*!
    \brief Interval fixture with deferred emptiness status and explicit
      construction.
    \tparam C Constraint or coefficient type selected for this control.
    \param c Literal coefficient, coordinate or descriptor used by this
      control.
    \return Arithmetic or interval result flags produced by the selected
      operation.
    @verifies PPL-SPEC-000952
    @verifies PPL-SPEC-000681
  */
  template <typename C>
  I_Result
  add_constraint(const C& c) {
    Rational_Interval::add_constraint(c);
    return I_ANY;
  }

  /*!
    \brief Interval fixture with deferred emptiness status and explicit
      construction.
    \param y Second source entry value in the independent comparison.
    \return Arithmetic or interval result flags produced by the selected
      operation.
    @verifies PPL-SPEC-000952
    @verifies PPL-SPEC-000681
  */
  I_Result
  intersect_assign(const Lazy_Interval& y) {
    Rational_Interval::intersect_assign(
      static_cast<const Rational_Interval&>(y));
    return I_ANY;
  }
};

/*!
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000723
  @verifies PPL-SPEC-000727
  @verifies PPL-SPEC-000728
*/
template <typename ITV>
ITV
bounded(int lo, int hi, bool open_lo = false, bool open_hi = false) {
  ITV result;
  result.build(i_constraint(open_lo ? GREATER_THAN : GREATER_OR_EQUAL, lo),
               i_constraint(open_hi ? LESS_THAN : LESS_OR_EQUAL, hi));
  return result;
}

/*!
  @verifies PPL-SPEC-000951
  @verifies PPL-SPEC-000958
  @verifies PPL-SPEC-000959
*/
template <typename ITV>
bool
known_empty_status(const Box<ITV>& box, bool known, bool empty = false) {
  std::ostringstream dump;
  box.ascii_dump(dump);
  const std::string prefix = known ? "+EUP" : "-EUP";
  const std::string flag = empty ? " +EM " : " -EM ";
  return dump.str().find(prefix) == 0 &&
         (!known || dump.str().find(flag) != std::string::npos);
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
disjoint_interval_construction_respects_endpoint_policy() {
  for (bool open_lo : {false, true}) {
    for (bool open_hi : {false, true}) {
      const Rational_Interval context =
        bounded<Rational_Interval>(0, 2, open_lo, open_hi);
      Rational_Interval result(EMPTY);
      result.empty_intersection_assign(context);
      if (!result.OK() || result.is_empty() ||
          !result.lower_is_boundary_infinity() || result.upper() != 0 ||
          result.upper_is_open() == open_lo ||
          !result.is_disjoint_from(context)) {
        return false;
      }
      Rational_Interval alias(context);
      alias.empty_intersection_assign(alias);
      if (alias != result) {
        return false;
      }
    }
  }
  Rational_Interval result(EMPTY);
  result.empty_intersection_assign(Rational_Interval(EMPTY));
  if (!result.is_universe()) {
    return false;
  }
  result.empty_intersection_assign(Rational_Interval(UNIVERSE));
  if (!result.is_empty()) {
    return false;
  }
  Rational_Interval left(UNIVERSE);
  left.add_constraint(i_constraint(LESS_OR_EQUAL, 3));
  result.empty_intersection_assign(left);
  if (!result.upper_is_boundary_infinity() || result.lower() != 3 ||
      !result.lower_is_open() || !result.is_disjoint_from(left)) {
    return false;
  }
  // Dense closed-only rationals have no greatest representable strict cutoff.
  // The deterministic interior approximation stays disjoint.
  Closed_Rational closed(EMPTY);
  const auto context = bounded<Closed_Rational>(0, 2);
  closed.empty_intersection_assign(context);
  if (closed.is_empty() || closed.upper() != -1 ||
      !closed.is_disjoint_from(context)) {
    return false;
  }
  Integer_Interval integral(EMPTY);
  integral.empty_intersection_assign(bounded<Integer_Interval>(0, 2));
  return !integral.is_empty() && integral.upper() == -1 &&
         integral.lower_is_boundary_infinity();
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
bounded_integer_complement_tries_opposite_side_at_minimum() {
  // The bounded endpoint domain has no predecessor at its minimum. Try the
  // right component before concluding that no disjoint interval exists.
  const int least = std::numeric_limits<int>::min();
  const int greatest = std::numeric_limits<int>::max();
  Native_Integer context = bounded<Native_Integer>(least, 0);
  Native_Integer result(EMPTY);
  result.empty_intersection_assign(context);
  if (result.is_empty() || result.lower() != 1 ||
      result.upper() != greatest || !result.is_disjoint_from(context)) {
    return false;
  }
  result.empty_intersection_assign(Native_Integer(UNIVERSE));
  return result.is_empty();
}

/*!
  @verifies PPL-SPEC-000723
*/
template <typename F>
bool
floating_complement() {
  using Closed =
    Interval<F, Interval_Info_Bitset<unsigned, Native_Closed_Policy>>;
  using Open =
    Interval<F, Interval_Info_Bitset<unsigned, Native_Open_Policy>>;
  using Extended =
    Interval<F, Interval_Info_Bitset<unsigned, Extended_Open_Policy>>;
  const auto context = bounded<Closed>(0, 2);
  Closed result(EMPTY);
  result.empty_intersection_assign(context);
  const F preceding =
    std::nextafter(F(0), -std::numeric_limits<F>::infinity());
  if (result.is_empty() || result.upper() != preceding ||
      result.upper_is_open() || !result.is_disjoint_from(context)) {
    return false;
  }
  Rational_Interval rational;
  mpq_class one_third(1, 3), one(1);
  rational.build(i_constraint(GREATER_OR_EQUAL, one_third),
                 i_constraint(LESS_OR_EQUAL, one));
  result.empty_intersection_assign(rational);
  mpq_class actual;
  assign_r(actual, result.upper(), ROUND_IGNORE);
  if (result.is_empty() || actual >= mpq_class(1, 3) ||
      !result.is_disjoint_from(rational)) {
    return false;
  }
  Open open(EMPTY);
  open.empty_intersection_assign(rational);
  if (open.is_empty() || !open.is_disjoint_from(rational)) {
    return false;
  }
  // Inward conversion must retain a finite extreme when the rational cutoff
  // exceeds the endpoint format, rather than manufacture an overlapping ray.
  mpz_class magnitude(1);
  mpz_mul_2exp(magnitude.get_mpz_t(), magnitude.get_mpz_t(),
               std::numeric_limits<F>::max_exponent + 32);
  mpq_class huge(magnitude), negative_huge = -huge;
  Rational_Interval above(UNIVERSE), below(UNIVERSE);
  above.add_constraint(i_constraint(GREATER_OR_EQUAL, huge));
  below.add_constraint(i_constraint(LESS_OR_EQUAL, negative_huge));
  result.empty_intersection_assign(above);
  if (result.is_empty() || result.upper() != std::numeric_limits<F>::max() ||
      !result.is_disjoint_from(above)) {
    return false;
  }
  result.empty_intersection_assign(below);
  if (result.is_empty() || result.lower() != -std::numeric_limits<F>::max() ||
      !result.is_disjoint_from(below)) {
    return false;
  }
  // Infinity belongs to the extended policy. An open -infinity boundary
  // excludes just that singleton from an otherwise unbounded context.
  Extended extended_context(UNIVERSE);
  extended_context.remove_inf();
  Extended extended(EMPTY);
  extended.empty_intersection_assign(extended_context);
  if (extended.is_empty() || !extended.is_singleton() ||
      !extended.contains(-std::numeric_limits<F>::infinity()) ||
      !extended.is_disjoint_from(extended_context)) {
    return false;
  }
  Extended plus(std::numeric_limits<F>::infinity());
  open.empty_intersection_assign(plus);
  if (!open.is_universe() || !open.is_disjoint_from(plus)) {
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
floating_complement_uses_adjacent_representable_endpoint() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = floating_complement<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = floating_complement<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = floating_complement<long double>() && ok;
#endif
  return ok;
}

/*!
  \brief Check interval intersection status agrees with the rounded result.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000681
*/
template <typename ITV>
bool
intersection_results() {
  const ITV left = bounded<ITV>(0, 1);
  const ITV right = bounded<ITV>(2, 3);
  ITV result(left);
  if (result.intersect_assign(right) != I_EMPTY || !result.is_empty()) {
    return false;
  }
  if (result.intersect_assign(left, right) != I_EMPTY || !result.is_empty()) {
    return false;
  }
  result.assign(UNIVERSE);
  if (result.intersect_assign(left) != I_NOT_EMPTY || result != left) {
    return false;
  }
  result.assign(UNIVERSE);
  if (result.intersect_assign(result, left) != I_NOT_EMPTY ||
      result != left) {
    return false;
  }
  result.assign(EMPTY);
  if (result.intersect_assign(result, left) != I_EMPTY ||
      !result.is_empty()) {
    return false;
  }
  if (result.intersect_assign(left, left) != I_NOT_EMPTY || result != left) {
    return false;
  }
  ITV touching = bounded<ITV>(1, 2);
  if (result.intersect_assign(left, touching) != I_NOT_EMPTY ||
      !result.is_singleton()) {
    return false;
  }
  return result.intersect_assign(ITV(EMPTY)) == I_EMPTY && result.is_empty();
}

/*!
  \brief Check interval intersection status agrees with the rounded result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000681
*/
bool
intersection_status_matches_actual_rounded_result() {
  if (!intersection_results<Rational_Interval>() ||
      !intersection_results<Closed_Rational>() ||
      !intersection_results<Integer_Interval>() ||
      !intersection_results<Native_Integer>()) {
    return false;
  }
  Rational_Interval left = bounded<Rational_Interval>(0, 1, false, true);
  Rational_Interval right = bounded<Rational_Interval>(1, 2);
  Rational_Interval result(UNIVERSE);
  if (result.intersect_assign(left, right) != I_EMPTY || !result.is_empty()) {
    return false;
  }
#if PPL_SUPPORTED_DOUBLE
  using FP =
    Interval<double, Interval_Info_Bitset<unsigned, Native_Open_Policy>>;
  if (!intersection_results<FP>()) {
    return false;
  }
  // Distinct rational endpoints round to a representable singleton. Report
  // the actual resulting interval, rather than the ideal intersection.
  Rational_Interval a(mpq_class(1, 3));
  mpq_class nearby = mpq_class(1, 3) + mpq_class("1/1000000000000000000");
  Rational_Interval b(nearby);
  FP rounded(EMPTY);
  const I_Result r = rounded.intersect_assign(a, b);
  if (r != (rounded.is_empty() ? I_EMPTY : I_NOT_EMPTY)) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000951
    @verifies PPL-SPEC-000958
    @verifies PPL-SPEC-000959 */
bool
box_mutations_preserve_lazy_emptiness_cache() {
  const Variable A(0), B(1);
  Rational_Box box(2);
  box.set_interval(B, Rational_Interval(EMPTY));
  if (!known_empty_status(box, false)) {
    return false;
  }
  box.add_constraint(A >= 0);
  if (!known_empty_status(box, false) || !box.is_empty()) {
    return false;
  }
  Rational_Box nonempty(2), other(2);
  nonempty.add_constraint(A >= 0);
  other.add_constraint(A <= 2);
  nonempty.intersection_assign(other);
  if (!known_empty_status(nonempty, true) || nonempty.is_empty()) {
    return false;
  }
  other.add_constraint(A < 0);
  nonempty.intersection_assign(other);
  if (!known_empty_status(nonempty, true, true) || !nonempty.is_empty()) {
    return false;
  }
  Box<Lazy_Interval> lazy(2), context(2);
  if (!lazy.is_universe()) {
    return false;
  }
  lazy.intersection_assign(context);
  if (!known_empty_status(lazy, false) || lazy.is_empty()) {
    return false;
  }
  lazy.add_constraint(A >= 0);
  if (!known_empty_status(lazy, false) || lazy.is_empty()) {
    return false;
  }
  lazy.set_interval(B, Lazy_Interval(EMPTY));
  lazy.add_constraint(A <= 2);
  return !known_empty_status(lazy, true) && lazy.is_empty();
}

/*! @verifies PPL-SPEC-000951
    @verifies PPL-SPEC-000952 */
bool
box_construction_respects_custom_per_element_info() {
  const Variable A(0), B(1);
  for (unsigned dimension : {0U, 1U, 3U, 32U}) {
    if (!Rational_Box(dimension).is_universe() ||
        !Rational_Box(dimension, EMPTY).is_empty() ||
        !Box<Integer_Interval>(dimension).is_universe() ||
        !Box<Lazy_Interval>(dimension).is_universe() ||
        !Box<Native_Integer>(dimension).is_universe()) {
      return false;
    }
  }
#if PPL_SUPPORTED_DOUBLE
  // Trivial copying does not prove that an opaque Info constructor may be
  // replaced by copies of one prototype: its per-element state can differ.
  using Per_Element_Interval = Interval<double, Per_Element_Info>;
  Box<Per_Element_Interval> per_element(3);
  if (!per_element.is_universe() ||
      per_element.get_interval(A).info().identity ==
        per_element.get_interval(B).info().identity
      // Existing constructors initialize components in reverse order.
      || per_element.get_interval(A).info().assignment_serial <=
           per_element.get_interval(B).info().assignment_serial) {
    return false;
  }
#endif
  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B <= 2);
  Box<Lazy_Interval> custom(cs);
  if (custom.is_empty() || custom.space_dimension() != 2 ||
      custom.get_interval(A).lower() != 0 ||
      custom.get_interval(B).upper() != 2) {
    return false;
  }
  Congruence_System cgs;
  cgs.insert((A %= 0) / 0);
  Box<Lazy_Interval> equality(cgs);
  if (equality.is_empty() || !equality.get_interval(A).is_singleton() ||
      equality.get_interval(A).lower() != 0) {
    return false;
  }
  cgs.insert((B %= 0) / 2);
  bool invalid = false;
  try {
    Box<Lazy_Interval> unsupported(cgs);
  } catch (const std::invalid_argument&) {
    invalid = true;
  }
  if (!invalid) {
    return false;
  }
  bool overflow = false;
  try {
    Box<Lazy_Interval> huge(Box<Lazy_Interval>::max_space_dimension() + 1);
  } catch (const std::length_error&) {
    overflow = true;
  }
  return overflow;
}

/*!
  \brief Compare box relation answers with independent exact geometric
    oracles.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
*/
bool
multivariate_constraint_relations_match_polyhedral_oracle() {
  const Variable A(0), B(1);
  for (bool open : {false, true}) {
    for (bool unbounded : {false, true}) {
      Rational_Box box(2);
      box.set_interval(A, bounded<Rational_Interval>(-1, 2, open, open));
      if (!unbounded) {
        box.set_interval(B, bounded<Rational_Interval>(0, 3));
      }
      const NNC_Polyhedron oracle(box);
      for (int a : {-2, -1, 1, 2}) {
        for (int b : {-2, -1, 1, 2}) {
          const Linear_Expression expr = a * A + b * B;
          for (int rhs : {-4, 0, 4}) {
            for (const Constraint& c :
                 {expr >= rhs, expr > rhs, expr == rhs}) {
              if (box.relation_with(c) != oracle.relation_with(c)) {
                return false;
              }
            }
            const Congruence cg = (expr %= rhs) / 3;
            if (box.relation_with(cg) != oracle.relation_with(cg)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Compare box relation answers with independent exact geometric
    oracles.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
*/
bool
fractional_congruence_relations_respect_open_lattice_endpoint() {
  const Variable A(0), B(1);
  mpq_class lo(1, 3), hi(4, 3);
  Rational_Interval fractional;
  fractional.build(i_constraint(GREATER_OR_EQUAL, lo),
                   i_constraint(LESS_OR_EQUAL, hi));
  Rational_Box box(2);
  box.set_interval(A, fractional);
  box.set_interval(B, Rational_Interval(mpq_class(0)));
  NNC_Polyhedron oracle(box);
  for (int a : {-1, 1}) {
    for (int b : {-1, 1}) {
      const Congruence cg = (a* A + b* B %= 0) / 1;
      if (box.relation_with(cg) != oracle.relation_with(cg) ||
          box.relation_with(cg) != Poly_Con_Relation::strictly_intersects()) {
        return false;
      }
    }
  }
  // The only lattice point is exactly the upper endpoint; openness decides
  // whether it belongs, without letting the excluded lower endpoint decide.
  for (bool open_hi : {false, true}) {
    box.set_interval(A, bounded<Rational_Interval>(0, 1, true, open_hi));
    oracle = NNC_Polyhedron(box);
    for (int a : {-1, 1}) {
      for (int b : {-1, 1}) {
        const Congruence cg = (a* A + b* B %= a) / 2;
        const auto expected = open_hi
                                ? Poly_Con_Relation::is_disjoint()
                                : Poly_Con_Relation::strictly_intersects();
        if (box.relation_with(cg) != oracle.relation_with(cg) ||
            box.relation_with(cg) != expected) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
extended_integer_complement_keeps_infinity_singleton() {
  using Boundary =
    Checked_Number<signed char, Extended_Integer_Number_Policy>;
  using ITV =
    Interval<Boundary,
             Interval_Info_Bitset<unsigned, Extended_Integer_Info_Policy>>;
  for (bool left : {false, true}) {
    const Boundary cut = left ? std::numeric_limits<Boundary>::min()
                              : std::numeric_limits<Boundary>::max();
    ITV context(UNIVERSE), result(EMPTY);
    context.add_constraint(
      i_constraint(left ? GREATER_OR_EQUAL : LESS_OR_EQUAL, cut));
    result.empty_intersection_assign(context);
    Boundary infinity;
    if (left) {
      assign_r(infinity, MINUS_INFINITY, ROUND_NOT_NEEDED);
    } else {
      assign_r(infinity, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
    if (result.is_empty() || !result.is_singleton() ||
        !result.contains(infinity) || !result.is_disjoint_from(context)) {
      return false;
    }
    ITV alias(context);
    alias.empty_intersection_assign(alias);
    if (alias != result) {
      return false;
    }
  }
  return true;
}

// Endpoint and quantified-relation oracles use literal subsets of the real
// line. They do not assume that an arbitrary interval operation is optimal.
/*!
  @verifies PPL-SPEC-000721
*/
bool
interval_matches(const Rational_Interval& actual,
                 const Rational_Interval& expected) {
  const bool ok = actual.OK() && actual == expected;
  if (!ok) {
    nout << "interval literal mismatch: actual=" << actual
         << " expected=" << expected << '\n';
  }
  return ok;
}

/*!
  \brief Check selected-side outward interval extension.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000720
*/
bool
interval_lower_extensions() {
  auto value = bounded<Rational_Interval>(0, 4);
  value.lower_extend(i_constraint(GREATER_THAN, -2));
  if (!interval_matches(value, bounded<Rational_Interval>(-2, 4, true))) {
    return false;
  }
  // At one cutoff, a closed lower endpoint is weaker than an open one.
  value.lower_extend(i_constraint(GREATER_OR_EQUAL, -2));
  if (!interval_matches(value, bounded<Rational_Interval>(-2, 4))) {
    return false;
  }
  value.lower_extend(i_constraint(GREATER_THAN, -2));
  value.lower_extend(i_constraint(GREATER_OR_EQUAL, 1));
  if (!interval_matches(value, bounded<Rational_Interval>(-2, 4))) {
    return false;
  }
  value.lower_extend(i_constraint(EQUAL, -3));
  if (!interval_matches(value, bounded<Rational_Interval>(-3, 4))) {
    return false;
  }
  value.lower_extend();
  Rational_Interval half_line(UNIVERSE);
  half_line.add_constraint(i_constraint(LESS_OR_EQUAL, 4));
  return interval_matches(value, half_line);
}

/*!
  \brief Check selected-side outward interval extension.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000720
*/
bool
interval_upper_extensions() {
  auto value = bounded<Rational_Interval>(-4, 0);
  value.upper_extend(i_constraint(LESS_THAN, 2));
  if (!interval_matches(value,
                        bounded<Rational_Interval>(-4, 2, false, true))) {
    return false;
  }
  value.upper_extend(i_constraint(LESS_OR_EQUAL, 2));
  if (!interval_matches(value, bounded<Rational_Interval>(-4, 2))) {
    return false;
  }
  value.upper_extend(i_constraint(LESS_THAN, 2));
  value.upper_extend(i_constraint(LESS_OR_EQUAL, -1));
  if (!interval_matches(value, bounded<Rational_Interval>(-4, 2))) {
    return false;
  }
  value.upper_extend(i_constraint(EQUAL, 3));
  if (!interval_matches(value, bounded<Rational_Interval>(-4, 3))) {
    return false;
  }
  value.upper_extend();
  Rational_Interval half_line(UNIVERSE);
  half_line.add_constraint(i_constraint(GREATER_OR_EQUAL, -4));
  return interval_matches(value, half_line);
}

/*! @verifies PPL-SPEC-000721 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_threshold_bracketing() {
  const std::vector<mpq_class> stops{
    mpq_class(-4), mpq_class(-2), mpq_class(0), mpq_class(3), mpq_class(5)};
  const auto previous = bounded<Rational_Interval>(-1, 1);
  auto current = bounded<Rational_Interval>(-3, 4);
  const auto snapshot = current;
  current.CC76_widening_assign(previous, stops.begin(), stops.end());
  if (!interval_matches(current, bounded<Rational_Interval>(-4, 5)) ||
      !current.contains(snapshot) || !current.contains(previous)) {
    return false;
  }
  // A current bound exactly on a stop is retained, rather than skipped.
  current = bounded<Rational_Interval>(-2, 3);
  current.CC76_widening_assign(previous, stops.begin(), stops.end());
  return interval_matches(current, bounded<Rational_Interval>(-2, 3));
}

/*!
  \brief Check interval set relations at strict and touching endpoints.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000704
*/
bool
interval_strict_containment() {
  const auto equal = bounded<Rational_Interval>(0, 2);
  const auto lower_larger = bounded<Rational_Interval>(-1, 2);
  const auto upper_larger = bounded<Rational_Interval>(0, 3);
  const auto both_larger = bounded<Rational_Interval>(-1, 3);
  const auto disjoint = bounded<Rational_Interval>(3, 4);
  if (equal.strictly_contains(equal) ||
      !lower_larger.strictly_contains(equal) ||
      !upper_larger.strictly_contains(equal) ||
      !both_larger.strictly_contains(equal) ||
      equal.strictly_contains(lower_larger) ||
      equal.strictly_contains(upper_larger) ||
      equal.strictly_contains(disjoint)) {
    return false;
  }
  for (bool open_lower : {false, true}) {
    for (bool open_upper : {false, true}) {
      const auto inner =
        bounded<Rational_Interval>(0, 2, open_lower, open_upper);
      if (!equal.contains(inner) ||
          equal.strictly_contains(inner) != (open_lower || open_upper) ||
          inner.strictly_contains(equal)) {
        return false;
      }
    }
  }
  const Rational_Interval empty(EMPTY);
  return equal.strictly_contains(empty) && equal.contains(empty) &&
         !empty.strictly_contains(equal) && !empty.strictly_contains(empty) &&
         !empty.contains(equal) && empty.contains(empty);
}

/*!
  \brief Check interval set relations at strict and touching endpoints.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000704
*/
bool
interval_touching_disjointness() {
  for (bool open_left : {false, true}) {
    for (bool open_right : {false, true}) {
      const auto left = bounded<Rational_Interval>(-1, 0, false, open_left);
      const auto right = bounded<Rational_Interval>(0, 1, open_right, false);
      const bool disjoint = open_left || open_right;
      if (left.is_disjoint_from(right) != disjoint ||
          right.is_disjoint_from(left) != disjoint) {
        return false;
      }
    }
  }
  const auto left = bounded<Rational_Interval>(-2, -1);
  const auto right = bounded<Rational_Interval>(1, 2);
  const Rational_Interval empty(EMPTY);
  return left.is_disjoint_from(right) && right.is_disjoint_from(left) &&
         left.is_disjoint_from(empty) && empty.is_disjoint_from(left) &&
         empty.is_disjoint_from(empty);
}

/*!
  \brief Check quantified interval refinement against literal witness sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
bool
interval_existential_cutoffs() {
  const auto source = bounded<Rational_Interval>(-3, 3);
  for (bool lower_open : {false, true}) {
    for (bool upper_open : {false, true}) {
      const auto witnesses =
        bounded<Rational_Interval>(0, 2, lower_open, upper_open);
      for (Relation_Symbol relation :
           {LESS_THAN, LESS_OR_EQUAL, GREATER_THAN, GREATER_OR_EQUAL}) {
        auto actual = source;
        actual.refine_existential(relation, witnesses);
        const bool less = relation == LESS_THAN || relation == LESS_OR_EQUAL;
        const bool strict = relation == LESS_THAN || relation == GREATER_THAN;
        const auto expected =
          less
            ? bounded<Rational_Interval>(-3, 2, false, strict || upper_open)
            : bounded<Rational_Interval>(0, 3, strict || lower_open, false);
        if (!interval_matches(actual, expected) || witnesses.is_empty()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check quantified interval refinement against literal witness sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
bool
interval_universal_cutoffs() {
  const auto source = bounded<Rational_Interval>(-3, 3);
  for (bool lower_open : {false, true}) {
    for (bool upper_open : {false, true}) {
      const auto witnesses =
        bounded<Rational_Interval>(0, 2, lower_open, upper_open);
      for (Relation_Symbol relation :
           {LESS_THAN, LESS_OR_EQUAL, GREATER_THAN, GREATER_OR_EQUAL}) {
        auto actual = source;
        actual.refine_universal(relation, witnesses);
        const bool less = relation == LESS_THAN || relation == LESS_OR_EQUAL;
        const bool strict = relation == LESS_THAN || relation == GREATER_THAN;
        // Strict universal relations admit an unattained infimum/supremum.
        const auto expected =
          less
            ? bounded<Rational_Interval>(-3, 0, false, strict && !lower_open)
            : bounded<Rational_Interval>(2, 3, strict && !upper_open, false);
        if (!interval_matches(actual, expected) || witnesses.is_empty()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check quantified interval refinement against literal witness sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
bool
interval_quantified_equalities() {
  const auto source = bounded<Rational_Interval>(-3, 3);
  const auto singleton = bounded<Rational_Interval>(1, 1);
  const auto multiple = bounded<Rational_Interval>(0, 2, true, false);
  auto existential = source, universal = source;
  existential.refine_existential(EQUAL, singleton);
  universal.refine_universal(EQUAL, singleton);
  if (!interval_matches(existential, singleton) ||
      !interval_matches(universal, singleton)) {
    return false;
  }
  existential = source;
  universal = source;
  existential.refine_existential(EQUAL, multiple);
  universal.refine_universal(EQUAL, multiple);
  if (!interval_matches(existential, multiple) || !universal.is_empty() ||
      !universal.OK()) {
    return false;
  }
  // Already separated universal/existential bounds leave the input intact.
  auto low = bounded<Rational_Interval>(-3, -1);
  auto high = bounded<Rational_Interval>(3, 5);
  low.refine_universal(LESS_THAN, multiple);
  high.refine_existential(GREATER_THAN, multiple);
  return interval_matches(low, bounded<Rational_Interval>(-3, -1)) &&
         interval_matches(high, bounded<Rational_Interval>(3, 5));
}

/*!
  \brief Check quantified interval refinement against literal witness sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
bool
interval_quantifier_empty_sets() {
  const auto source = bounded<Rational_Interval>(-3, 3);
  const Rational_Interval empty(EMPTY);
  for (Relation_Symbol relation :
       {LESS_THAN, LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL, GREATER_THAN,
        NOT_EQUAL}) {
    auto existential = source, universal = source;
    existential.refine_existential(relation, empty);
    universal.refine_universal(relation, empty);
    if (!existential.is_empty() || !existential.OK() ||
        !interval_matches(universal, source)) {
      return false;
    }
  }
  return empty.is_empty() && empty.OK();
}

/*!
  \brief Check quantified interval refinement against literal witness sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
bool
interval_unbounded_quantifiers() {
  const auto source = bounded<Rational_Interval>(-3, 3);
  Rational_Interval right(UNIVERSE), left(UNIVERSE);
  right.add_constraint(i_constraint(GREATER_OR_EQUAL, 0));
  left.add_constraint(i_constraint(LESS_OR_EQUAL, 0));
  auto exists_right = source, exists_left = source;
  exists_right.refine_existential(LESS_THAN, right);
  exists_left.refine_existential(GREATER_THAN, left);
  if (!interval_matches(exists_right, source) ||
      !interval_matches(exists_left, source)) {
    return false;
  }
  auto all_right = source, all_left = source;
  all_right.refine_universal(GREATER_OR_EQUAL, right);
  all_left.refine_universal(LESS_OR_EQUAL, left);
  if (!all_right.is_empty() || !all_right.OK() || !all_left.is_empty() ||
      !all_left.OK()) {
    return false;
  }
  auto bounded_above = source, bounded_below = source;
  bounded_above.refine_universal(LESS_THAN, right);
  bounded_below.refine_universal(GREATER_THAN, left);
  return interval_matches(bounded_above,
                          bounded<Rational_Interval>(-3, 0, false, true)) &&
         interval_matches(bounded_below,
                          bounded<Rational_Interval>(0, 3, true, false));
}

// Private generic-policy checks. Native infinity payloads are used only with
// store_special=false and a destination policy explicitly admitting infinity.
/*!
  @verifies PPL-SPEC-000723
*/
struct Private_Extended_Closed_Policy : Native_Closed_Policy {
  [[maybe_unused]] static constexpr bool may_contain_infinity = true;
};

/*!
  \brief Check quantified interval refinement against literal witness sets.
  \tparam Info_Policy Endpoint membership and information policy.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
template <typename Info_Policy>
bool
private_infinity_policy() {
  using ITV = Interval<double, Interval_Info_Bitset<unsigned, Info_Policy>>;
  const double infinity = std::numeric_limits<double>::infinity();
  ITV finite(UNIVERSE);
  finite.build(i_constraint(GREATER_OR_EQUAL, -3.0),
               i_constraint(LESS_OR_EQUAL, 3.0));
  for (double cutoff : {-infinity, infinity}) {
    const ITV witnesses(cutoff);
    for (Relation_Symbol relation :
         {LESS_THAN, LESS_OR_EQUAL, GREATER_THAN, GREATER_OR_EQUAL}) {
      auto actual = finite;
      actual.refine_universal(relation, witnesses);
      const bool less = relation == LESS_THAN || relation == LESS_OR_EQUAL;
      const bool unchanged = less ? cutoff > 0 : cutoff < 0;
      if (!actual.OK() ||
          (unchanged ? actual != finite : !actual.is_empty())) {
        nout << "finite/infinity policy mismatch: cutoff=" << cutoff
             << " relation=" << relation << " actual=" << actual << '\n';
        return false;
      }
    }
  }
  for (double cutoff : {-infinity, infinity}) {
    const ITV singleton(cutoff);
    const bool positive = cutoff > 0;
    auto strict = singleton, nonstrict = singleton;
    strict.refine_universal(positive ? LESS_THAN : GREATER_THAN, singleton);
    nonstrict.refine_universal(positive ? LESS_OR_EQUAL : GREATER_OR_EQUAL,
                               singleton);
    if (!strict.OK() || !strict.is_empty() || !nonstrict.OK() ||
        nonstrict != singleton) {
      nout << "infinity singleton strict/nonstrict mismatch: cutoff="
           << cutoff << " strict=" << strict << " nonstrict=" << nonstrict
           << '\n';
      return false;
    }
  }
  // Closed-only policies correctly return the closed hull for nonsingleton
  // half-lines; EMPTY above is still exact and representable for a singleton.
  ITV positive_ray(UNIVERSE), negative_ray(UNIVERSE);
  positive_ray.add_constraint(i_constraint(GREATER_OR_EQUAL, 0.0));
  negative_ray.add_constraint(i_constraint(LESS_OR_EQUAL, 0.0));
  auto less = positive_ray, greater = negative_ray;
  less.refine_universal(LESS_THAN, ITV(infinity));
  greater.refine_universal(GREATER_THAN, ITV(-infinity));
  if constexpr (Info_Policy::store_open) {
    positive_ray.info().set_boundary_property(UPPER, Boundary_NS::OPEN);
    negative_ray.info().set_boundary_property(LOWER, Boundary_NS::OPEN);
  }
  if (!less.OK() || !greater.OK() || less != positive_ray ||
      greater != negative_ray) {
    return false;
  }
  auto empty = ITV(EMPTY);
  empty.refine_universal(LESS_THAN, ITV(infinity));
  return empty.OK() && empty.is_empty();
}

/*!
  \brief Check policy-specific infinity and endpoint membership
    interpretation.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001077
  @verifies PPL-SPEC-001078
*/
bool
private_open_infinity_policy() {
#if PPL_SUPPORTED_DOUBLE
  using ITV =
    Interval<double, Interval_Info_Bitset<unsigned, Extended_Open_Policy>>;
  const double infinity = std::numeric_limits<double>::infinity();
  if (!private_infinity_policy<Extended_Open_Policy>()) {
    return false;
  }
  // An unattained -infinity infimum permits the actual -infinity point for <;
  // the dual unattained +infinity supremum permits +infinity for >.
  for (bool less : {false, true}) {
    ITV witnesses(UNIVERSE);
    if (less) {
      witnesses.build(i_constraint(GREATER_THAN, -infinity),
                      i_constraint(LESS_OR_EQUAL, 0.0));
    } else {
      witnesses.build(i_constraint(GREATER_OR_EQUAL, 0.0),
                      i_constraint(LESS_THAN, infinity));
    }
    const ITV singleton(less ? -infinity : infinity);
    auto actual = singleton;
    actual.refine_universal(less ? LESS_THAN : GREATER_THAN, witnesses);
    if (!actual.OK() || actual != singleton) {
      return false;
    }
  }
  return true;
#else
  return true;
#endif
}

/*!
  \brief Check policy-specific infinity and endpoint membership
    interpretation.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001077
  @verifies PPL-SPEC-001078
*/
bool
private_closed_infinity_policy() {
#if PPL_SUPPORTED_DOUBLE
  return private_infinity_policy<Private_Extended_Closed_Policy>();
#else
  return true;
#endif
}

/*!
  \brief Arithmetic with actual infinity points requires native special
    values and an interval policy explicitly admitting them. Undefined pairs
    contribute no value; mixed signs are enclosed by the convex interval
    hull.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \param expected Independent expected value or diagnostic result.
  \param divide Select quotient rather than product.
  \param exact Exact rational or integer reference value.
  \param singular Whether this case must report a singular divisor.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
template <typename ITV>
bool
extended_interval_operation(const ITV& x, const ITV& y, const ITV& expected,
                            bool divide, bool exact = true,
                            bool singular = false) {
  const ITV original_x(x), original_y(y);
  ITV direct(EMPTY), left_alias(x), right_alias(y);
  const I_Result result =
    divide ? direct.div_assign(x, y) : direct.mul_assign(x, y);
  if (divide) {
    left_alias.div_assign(left_alias, y);
    right_alias.div_assign(x, right_alias);
  } else {
    left_alias.mul_assign(left_alias, y);
    right_alias.mul_assign(x, right_alias);
  }
  const bool shape = direct.OK() && expected.OK() &&
                     (exact ? direct == expected : direct.contains(expected));
  const bool ok = direct.OK() && left_alias.OK() && right_alias.OK() &&
                  shape && direct == left_alias && direct == right_alias &&
                  x == original_x && y == original_y &&
                  (!singular || (result & I_SINGULARITIES) != 0);
  if (!ok) {
    nout << "extended interval " << (divide ? "quotient" : "product")
         << ": x=" << x << ", y=" << y << ", actual=" << direct
         << ", expected=" << expected << ", result=" << result << '\n';
  }
  return ok;
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \tparam T Scalar or control type selected for this verification family.
  \tparam Policy Scalar or control type selected for this verification
    family.
  \param group Selected subgroup of independently modeled cases.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
template <typename T, typename Policy>
bool
extended_interval_arithmetic_case(unsigned group) {
  using ITV = Interval<T, Interval_Info_Bitset<unsigned, Policy>>;
  const T infinity = std::numeric_limits<T>::infinity();
  const ITV zero(T(0)), empty(EMPTY), universe(UNIVERSE);
  const auto positive = bounded<ITV>(1, 2);
  const auto negative = bounded<ITV>(-2, -1);
  const auto mixed = bounded<ITV>(-1, 1);
  if (!zero.OK() || zero.is_empty() || !zero.is_singleton() || !empty.OK() ||
      !empty.is_empty() || !universe.OK() || !universe.is_universe() ||
      positive.is_empty() || negative.is_empty() || mixed.is_empty()) {
    return false;
  }
  const auto operation = [](const ITV& x, const ITV& y, const ITV& expected,
                            bool divide, bool exact = true,
                            bool singular = false) {
    return extended_interval_operation(x, y, expected, divide, exact,
                                       singular);
  };
  for (int sign : {-1, 1}) {
    const ITV point(T(sign) * infinity), opposite(-T(sign) * infinity);
    if (!point.OK() || point.is_empty() || !point.is_singleton() ||
        point.infinity_sign() != sign || !opposite.OK() ||
        opposite.is_empty() || opposite.infinity_sign() != -sign) {
      return false;
    }
    switch (group) {
    case 0:
      if (!operation(point, positive, point, false) ||
          !operation(positive, point, point, false)) {
        return false;
      }
      if constexpr (Policy::store_open) {
        const auto open = bounded<ITV>(1, 2, true, true);
        if (!operation(point, open, point, false) ||
            !operation(open, point, point, false)) {
          return false;
        }
      }
      break;
    case 1:
      if (!operation(point, negative, opposite, false) ||
          !operation(negative, point, opposite, false)) {
        return false;
      }
      break;
    case 2:
      if (!operation(point, mixed, universe, false) ||
          !operation(mixed, point, universe, false)) {
        return false;
      }
      break;
    case 3:
      if (!operation(point, zero, empty, false) ||
          !operation(zero, point, empty, false)) {
        return false;
      }
      break;
    case 4:
      if (!operation(point, bounded<ITV>(0, 2), point, false) ||
          !operation(bounded<ITV>(0, 2), point, point, false) ||
          !operation(point, bounded<ITV>(-2, 0), opposite, false) ||
          !operation(bounded<ITV>(-2, 0), point, opposite, false)) {
        return false;
      }
      break;
    case 5:
      for (int other_sign : {-1, 1}) {
        const ITV other(T(other_sign) * infinity);
        const ITV expected(T(sign * other_sign) * infinity);
        if (!operation(point, other, expected, false)) {
          return false;
        }
      }
      break;
    case 6:
      if (!operation(point, positive, point, true)) {
        return false;
      }
      if constexpr (Policy::store_open) {
        if (!operation(point, bounded<ITV>(0, 2, true, false), point, true)) {
          return false;
        }
      }
      break;
    case 7:
      if (!operation(point, negative, opposite, true)) {
        return false;
      }
      if constexpr (Policy::store_open) {
        if (!operation(point, bounded<ITV>(-2, 0, false, true), opposite,
                       true)) {
          return false;
        }
      }
      break;
    case 8:
      if (!operation(point, mixed, universe, true)) {
        return false;
      }
      break;
    case 9:
      for (int other_sign : {-1, 1}) {
        if (!operation(point, ITV(T(other_sign) * infinity), empty, true)) {
          return false;
        }
      }
      break;
    case 10:
      if (!operation(point, zero, empty, true) ||
          !operation(point, empty, empty, true) ||
          !operation(empty, point, empty, true) ||
          !operation(point, empty, empty, false) ||
          !operation(empty, point, empty, false) ||
          !operation(positive, zero, empty, true)) {
        return false;
      }
      break;
    case 11:
      for (const ITV& numerator : {positive, negative, mixed, zero}) {
        if (!operation(numerator, point, zero, true)) {
          return false;
        }
      }
      break;
    default:
      break;
    }
  }
  if (group == 12) {
    // Finite quotients approach but never attain infinity at an excluded
    // zero divisor. A closed-only policy returns the closed enclosure.
    ITV divisor(UNIVERSE), above(UNIVERSE), below(UNIVERSE);
    divisor.build(
      i_constraint(Policy::store_open ? GREATER_THAN : GREATER_OR_EQUAL,
                   T(0)),
      i_constraint(LESS_OR_EQUAL, T(2)));
    above.build(
      i_constraint(GREATER_OR_EQUAL, T(0.5)),
      i_constraint(Policy::store_open ? LESS_THAN : LESS_OR_EQUAL, infinity));
    below.build(
      i_constraint(Policy::store_open ? GREATER_THAN : GREATER_OR_EQUAL,
                   -infinity),
      i_constraint(LESS_OR_EQUAL, T(-0.5)));
    if (divisor.is_empty() || above.is_empty() || below.is_empty()) {
      return false;
    }
    if (!operation(positive, divisor, above, true) ||
        !operation(negative, divisor, below, true)) {
      return false;
    }
    ITV negative_divisor(UNIVERSE);
    negative_divisor.build(
      i_constraint(GREATER_OR_EQUAL, T(-2)),
      i_constraint(Policy::store_open ? LESS_THAN : LESS_OR_EQUAL, T(0)));
    if (negative_divisor.is_empty()) {
      return false;
    }
    if (!operation(positive, negative_divisor, below, true) ||
        !operation(negative, negative_divisor, above, true)) {
      return false;
    }
  }
  if (group == 13) {
    // The finite quotient set is unbounded in both directions. Only sound
    // enclosure is required here: the singularity fallback may add
    // infinities.
    ITV finite_line(UNIVERSE);
    if constexpr (Policy::store_open) {
      finite_line.remove_inf();
      finite_line.remove_sup();
    }
    if (finite_line.is_empty() || !finite_line.contains(T(0))) {
      return false;
    }
    if (!operation(positive, mixed, finite_line, true, false, true) ||
        !operation(negative, mixed, finite_line, true, false, true)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \param group Selected subgroup of independently modeled cases.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
extended_interval_arithmetic([[maybe_unused]] unsigned group) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok =
    extended_interval_arithmetic_case<float, Extended_Open_Policy>(group) &&
    extended_interval_arithmetic_case<float, Private_Extended_Closed_Policy>(
      group) &&
    ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok =
    extended_interval_arithmetic_case<double, Extended_Open_Policy>(group) &&
    extended_interval_arithmetic_case<double, Private_Extended_Closed_Policy>(
      group) &&
    ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = extended_interval_arithmetic_case<long double, Extended_Open_Policy>(
         group) &&
       extended_interval_arithmetic_case<long double,
                                         Private_Extended_Closed_Policy>(
         group) &&
       ok;
#endif
  return ok;
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
infinite_product_positive_factors() {
  return extended_interval_arithmetic(0);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
infinite_product_negative_factors() {
  return extended_interval_arithmetic(1);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
infinite_product_mixed_factors() {
  return extended_interval_arithmetic(2);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
infinite_product_zero_only() {
  return extended_interval_arithmetic(3);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
infinite_product_zero_endpoint() {
  return extended_interval_arithmetic(4);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
infinite_product_sign_pairs() {
  return extended_interval_arithmetic(5);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
infinite_quotient_positive_divisors() {
  return extended_interval_arithmetic(6);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
infinite_quotient_negative_divisors() {
  return extended_interval_arithmetic(7);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
infinite_quotient_mixed_divisors() {
  return extended_interval_arithmetic(8);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
infinite_quotient_sign_pairs() {
  return extended_interval_arithmetic(9);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
interval_arithmetic_empty_and_zero() {
  return extended_interval_arithmetic(10);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
finite_quotient_infinite_divisor() {
  return extended_interval_arithmetic(11);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
finite_quotient_open_zero_endpoint() {
  return extended_interval_arithmetic(12);
}

/*!
  \brief Compare extended interval products and quotients with literal result
    sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001718
*/
bool
finite_quotient_across_zero() {
  return extended_interval_arithmetic(13);
}

/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
using Metric_Number = Checked_Number<mpq_class, Extended_Number_Policy>;

// Set a known irrational precision, restoring the caller's setting on exit.
/*!
  @verifies PPL-SPEC-001055
*/
struct Metric_Precision_Guard {
  const unsigned saved;

  /*! \brief
    Save the current irrational precision and select precision 16 for the
    metric tests.

    @verifies PPL-SPEC-001055
  */
  Metric_Precision_Guard() : saved(irrational_precision()) {
    set_irrational_precision(16);
  }

  /*!
    \brief Restore the precision setting used by box distance controls.
    @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055
  */
  ~Metric_Precision_Guard() {
    set_irrational_precision(saved);
  }
};

/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
Rational_Box
metric_box(dimension_type dim,
           std::initializer_list<Constraint> constraints) {
  Rational_Box result(dim);
  for (const Constraint& c : constraints) {
    result.add_constraint(c);
  }
  return result;
}

// Exercise the result-type, explicit intermediate-type and supplied-temporary
// overloads. All three consume the same independently specified endpoint
// norm.
/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
bool
invoke_box_metric(unsigned metric, unsigned form, Metric_Number& result,
                  const Rational_Box& x, const Rational_Box& y,
                  Rounding_Dir rounding) {
  if (form == 0) {
    if (metric == 0) {
      return rectilinear_distance_assign(result, x, y, rounding);
    }
    if (metric == 1) {
      return euclidean_distance_assign(result, x, y, rounding);
    }
    return l_infinity_distance_assign(result, x, y, rounding);
  }
#if PPL_SUPPORTED_LONG_DOUBLE
  if (form == 1) {
    if (metric == 0) {
      return rectilinear_distance_assign<long double>(result, x, y, rounding);
    }
    if (metric == 1) {
      return euclidean_distance_assign<long double>(result, x, y, rounding);
    }
    return l_infinity_distance_assign<long double>(result, x, y, rounding);
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  Metric_Number temporary0, temporary1, temporary2;
  if (metric == 0) {
    return rectilinear_distance_assign(result, x, y, rounding, temporary0,
                                       temporary1, temporary2);
  }
  if (metric == 1) {
    return euclidean_distance_assign(result, x, y, rounding, temporary0,
                                     temporary1, temporary2);
  }
  return l_infinity_distance_assign(result, x, y, rounding, temporary0,
                                    temporary1, temporary2);
}

// A Box metric compares corresponding numerical endpoints. Equal infinities
// contribute zero; unequal infinities contribute infinity. The literal finite
// endpoint differences have norms sum(|d|), sqrt(sum(d*d)), and max(|d|).
// For the Euclidean norm, its square is an independent exact rational oracle.
/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
bool
check_box_metric(const Rational_Box& x, const Rational_Box& y, bool defined,
                 bool infinite, const mpq_class& l1,
                 const mpq_class& l2_squared, const mpq_class& linfinity) {
  const Metric_Precision_Guard precision;
  const Rational_Box saved_x(x), saved_y(y);
  bool ok = true;
  for (bool reverse : {false, true}) {
    const Rational_Box& first = reverse ? y : x;
    const Rational_Box& second = reverse ? x : y;
    for (Rounding_Dir rounding : {ROUND_DOWN, ROUND_UP}) {
      for (unsigned metric = 0; metric != 3; ++metric) {
        for (unsigned form = 0; form != 3; ++form) {
#if !PPL_SUPPORTED_LONG_DOUBLE
          if (form == 1) {
            continue;
          }
#endif // !PPL_SUPPORTED_LONG_DOUBLE
          Metric_Number result(7, ROUND_NOT_NEEDED);
          const bool actual_defined =
            invoke_box_metric(metric, form, result, first, second, rounding);
          bool value_ok = actual_defined == defined;
          if (defined && actual_defined) {
            if (infinite) {
              value_ok &= is_plus_infinity(result);
            } else if (is_not_a_number(result) ||
                       infinity_sign(result) != 0) {
              value_ok = false;
            } else {
              const mpq_class& value = result.raw_value();
              value_ok &= value >= 0;
              if (metric == 0) {
                value_ok &= value == l1;
              } else if (metric == 1) {
                value_ok &= value * value == l2_squared;
              } else {
                value_ok &= value == linfinity;
              }
            }
          }
          if (!value_ok) {
            nout << "Box metric mismatch: reverse=" << reverse
                 << " rounding=" << rounding << " metric=" << metric
                 << " overload=" << form << " defined=" << actual_defined
                 << " value=" << result << endl;
          }
          ok &= value_ok;
        }
      }
    }
  }
  return ok && x == saved_x && y == saved_y && x.OK() && y.OK();
}

/*! @verifies PPL-SPEC-001055 */
bool
box_metric_incompatible_dimensions() {
  return check_box_metric(Rational_Box(1), Rational_Box(2), false, false, 0,
                          0, 0);
}

/*! @verifies PPL-SPEC-001055 */
bool
box_metric_zero_dimensional_universes() {
  return check_box_metric(Rational_Box(0), Rational_Box(0), true, false, 0, 0,
                          0);
}

/*! @verifies PPL-SPEC-001055 */
bool
box_metric_zero_dimensional_empty_sets() {
  return check_box_metric(Rational_Box(0, EMPTY), Rational_Box(0, EMPTY),
                          true, false, 0, 0, 0);
}

/*! @verifies PPL-SPEC-001055 */
bool
box_metric_zero_dimensional_empty_and_universe() {
  return check_box_metric(Rational_Box(0, EMPTY), Rational_Box(0), true, true,
                          0, 0, 0);
}

/*! @verifies PPL-SPEC-001055 */
bool
box_metric_positive_dimensional_empty_sets() {
  return check_box_metric(Rational_Box(3, EMPTY), Rational_Box(3, EMPTY),
                          true, false, 0, 0, 0);
}

/*! @verifies PPL-SPEC-001055 */
bool
box_metric_positive_dimensional_empty_and_bounded() {
  const Variable A(0), B(1);
  const Rational_Box bounded_box = metric_box(2, {A >= -1, A <= 2, B == 3});
  return check_box_metric(Rational_Box(2, EMPTY), bounded_box, true, true, 0,
                          0, 0);
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
box_metric_matching_lower_half_lines() {
  const Variable A(0);
  // Only the upper endpoints differ: |4-1|=3.
  return check_box_metric(metric_box(1, {A <= 1}), metric_box(1, {A <= 4}),
                          true, false, 3, 9, 3);
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
box_metric_matching_upper_half_lines() {
  const Variable A(0);
  // Only the lower endpoints differ: |3-(-1)|=4.
  return check_box_metric(metric_box(1, {A >= -1}), metric_box(1, {A >= 3}),
                          true, false, 4, 16, 4);
}

/*! @verifies PPL-SPEC-001055 */
bool
box_metric_mismatched_lower_infinity() {
  const Variable A(0);
  return check_box_metric(metric_box(1, {A >= 0, A <= 1}),
                          metric_box(1, {A <= 1}), true, true, 0, 0, 0);
}

/*! @verifies PPL-SPEC-001055 */
bool
box_metric_mismatched_upper_infinity() {
  const Variable A(0);
  return check_box_metric(metric_box(1, {A >= 0, A <= 1}),
                          metric_box(1, {A >= 0}), true, true, 0, 0, 0);
}

/*! @verifies PPL-SPEC-001055 */
bool
box_metric_opposing_half_lines() {
  const Variable A(0);
  return check_box_metric(metric_box(1, {A <= 0}), metric_box(1, {A >= 0}),
                          true, true, 0, 0, 0);
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
box_metric_pythagorean_endpoint_differences() {
  const Variable A(0);
  // Endpoint vectors (0,2) and (-3,6) differ by (3,4): norms 7,5,4.
  return check_box_metric(metric_box(1, {A >= 0, A <= 2}),
                          metric_box(1, {A >= -3, A <= 6}), true, false, 7,
                          25, 4);
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
box_metric_dyadic_three_coordinate_differences() {
  const Variable A(0), B(1), C(2);
  const Rational_Box first =
    metric_box(3, {A >= 0, A <= 2, B >= 0, B <= 2, C >= 0, C <= 2});
  const Rational_Box second =
    metric_box(3, {2 * A >= -1, A <= 2, B >= 0, B <= 3, C >= -1, C <= 2});
  // The six endpoint differences are (1/2,0,0,1,1,0).
  // Their sum is 5/2, squared Euclidean norm 9/4, and maximum 1.
  return check_box_metric(first, second, true, false, mpq_class(5, 2),
                          mpq_class(9, 4), 1);
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
box_metric_equal_numerical_open_and_closed_bounds() {
  const Variable A(0);
  // Openness changes the represented set, but not its numerical endpoints.
  return check_box_metric(metric_box(1, {A >= -1, A <= 2}),
                          metric_box(1, {A > -1, A < 2}), true, false, 0, 0,
                          0);
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
box_metric_common_free_coordinate() {
  const Variable A(0), C(2);
  // The free B coordinate contributes zero, while A and C give (3,0,0,4).
  const Rational_Box first = metric_box(3, {A >= 0, A <= 2, C >= -1, C <= 3});
  const Rational_Box second =
    metric_box(3, {A >= -3, A <= 2, C >= -1, C <= 7});
  bool ok = check_box_metric(first, second, true, false, 7, 25, 4);
  ok &=
    check_box_metric(Rational_Box(3), Rational_Box(3), true, false, 0, 0, 0);
  return ok;
}

/*! @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001055 */
bool
box_metric_irrational_euclidean_bracketing() {
  const Metric_Precision_Guard precision;
  const Variable A(0);
  const Rational_Box first = metric_box(1, {A >= 0, A <= 1});
  const Rational_Box second = metric_box(1, {A >= -1, A <= 2});
  const Rational_Box saved_first(first), saved_second(second);
  bool ok = true;
  // Endpoint differences (1,1) give sqrt(2). Since (7/5)^2<2<(3/2)^2,
  // exact squaring checks both directed rational approximations
  // independently.
  for (bool reverse : {false, true}) {
    for (unsigned form = 0; form != 3; ++form) {
#if !PPL_SUPPORTED_LONG_DOUBLE
      if (form == 1) {
        continue;
      }
#endif // !PPL_SUPPORTED_LONG_DOUBLE
      Metric_Number lower, upper;
      const Rational_Box& x = reverse ? second : first;
      const Rational_Box& y = reverse ? first : second;
      const bool down = invoke_box_metric(1, form, lower, x, y, ROUND_DOWN);
      const bool up = invoke_box_metric(1, form, upper, x, y, ROUND_UP);
      if (!down || !up || is_not_a_number(lower) || is_not_a_number(upper) ||
          infinity_sign(lower) != 0 || infinity_sign(upper) != 0) {
        ok = false;
        continue;
      }
      const mpq_class& lo = lower.raw_value();
      const mpq_class& hi = upper.raw_value();
      ok &= lo >= mpq_class(7, 5) && lo * lo <= 2 && hi <= mpq_class(3, 2) &&
            hi * hi >= 2 && lo <= hi;
    }
  }
  return ok && first == saved_first && second == saved_second && first.OK() &&
         second.OK();
}

/*!
  \brief Check universal interval cutoffs after exact translation.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000717
*/
bool
translated_universal_already_below_cutoff() {
  for (int shift : {-8, 3, 11}) {
    for (bool lower_open : {false, true}) {
      for (bool upper_open : {false, true}) {
        const auto source = bounded<Rational_Interval>(
          shift - 6, shift - 4, lower_open, upper_open);
        const auto witnesses = bounded<Rational_Interval>(
          shift - 3, shift - 1, upper_open, lower_open);
        const auto saved = witnesses;
        auto actual = source;
        actual.refine_universal(LESS_OR_EQUAL, witnesses);
        // Every source value <= shift-4 < shift-3 <= every witness value.
        if (!interval_matches(actual, source) || witnesses != saved) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check universal interval cutoffs after exact translation.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000717
*/
bool
translated_universal_already_above_cutoff() {
  for (int shift : {-11, -3, 8}) {
    for (bool lower_open : {false, true}) {
      for (bool upper_open : {false, true}) {
        const auto source = bounded<Rational_Interval>(
          shift + 4, shift + 6, lower_open, upper_open);
        const auto witnesses = bounded<Rational_Interval>(
          shift + 1, shift + 3, upper_open, lower_open);
        const auto saved = witnesses;
        auto actual = source;
        actual.refine_universal(GREATER_THAN, witnesses);
        // Every source value >= shift+4 > shift+3 >= every witness value.
        if (!interval_matches(actual, source) || witnesses != saved) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check universal interval cutoffs after exact translation.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000717
*/
bool
translated_universal_nonstrict_touching_cutoff() {
  for (int shift : {-7, 0, 9}) {
    const auto source = bounded<Rational_Interval>(shift, shift + 2);
    for (bool lower_open : {false, true}) {
      for (bool upper_open : {false, true}) {
        const auto witnesses = bounded<Rational_Interval>(
          shift - 2, shift, lower_open, upper_open);
        const auto saved = witnesses;
        auto actual = source;
        actual.refine_universal(GREATER_OR_EQUAL, witnesses);
        // Equality at the shared closed source endpoint is allowed.
        if (!interval_matches(actual, source) || witnesses != saved) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check universal interval cutoffs after exact translation.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000717
*/
bool
translated_universal_strict_touching_cutoff() {
  for (int shift : {-9, 2, 7}) {
    for (bool unattained : {false, true}) {
      const auto left = bounded<Rational_Interval>(shift - 2, shift);
      const auto right =
        bounded<Rational_Interval>(shift, shift + 2, unattained, false);
      auto less = left;
      less.refine_universal(LESS_THAN, right);
      const auto expected_less =
        bounded<Rational_Interval>(shift - 2, shift, false, !unattained);
      const auto lower_witnesses =
        bounded<Rational_Interval>(shift - 2, shift, false, unattained);
      auto greater = bounded<Rational_Interval>(shift, shift + 2);
      greater.refine_universal(GREATER_THAN, lower_witnesses);
      const auto expected_greater =
        bounded<Rational_Interval>(shift, shift + 2, !unattained, false);
      // A strict universal cut retains the shared source endpoint exactly
      // when the corresponding witness endpoint cannot be attained.
      if (!interval_matches(less, expected_less) ||
          !interval_matches(greater, expected_greater)) {
        return false;
      }
    }
  }
  return true;
}

// Complement construction is an inward operation. These literal half-lines
// distinguish policy-supported openness from a strict finite interior cutoff.
/*!
  @verifies PPL-SPEC-000723
*/
template <typename ITV, typename Cut>
ITV
complement_half_line(Relation_Symbol relation, const Cut& cut) {
  ITV result(UNIVERSE);
  result.add_constraint(i_constraint(relation, cut, true));
  return result;
}

/*!
  @verifies PPL-SPEC-000723
*/
template <typename To, typename Context>
bool
check_literal_complement(const Context& context, const To& expected) {
  const Context saved(context);
  for (bool initially_empty : {false, true}) {
    To actual(initially_empty ? EMPTY : UNIVERSE);
    actual.empty_intersection_assign(context);
    if (!actual.OK() || actual != expected ||
        !actual.is_disjoint_from(context) || context != saved) {
      nout << "Complement literal mismatch: context=" << context
           << " actual=" << actual << " expected=" << expected << '\n';
      return false;
    }
  }
  // The public contract explicitly permits the source to alias the result.
  if constexpr (std::is_same<To, Context>::value) {
    To alias(context);
    alias.empty_intersection_assign(alias);
    if (!alias.OK() || alias != expected) {
      return false;
    }
  }
  return context.OK() && expected.OK();
}

/*!
  @verifies PPL-SPEC-000723
*/
Rational_Interval
complement_rational_context(const mpq_class& lo, const mpq_class& hi,
                            bool open_lo, bool open_hi) {
  Rational_Interval result(UNIVERSE);
  result.build(
    i_constraint(open_lo ? GREATER_THAN : GREATER_OR_EQUAL, lo, true),
    i_constraint(open_hi ? LESS_THAN : LESS_OR_EQUAL, hi, true));
  return result;
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_rational_translated_endpoints() {
  for (int shift : {-9, 0, 6}) {
    const mpq_class lo = mpq_class(shift) - mpq_class(7, 3);
    const mpq_class hi = mpq_class(shift) + mpq_class(5, 4);
    for (bool open_lo : {false, true}) {
      for (bool open_hi : {false, true}) {
        const auto context =
          complement_rational_context(lo, hi, open_lo, open_hi);
        const auto expected = complement_half_line<Rational_Interval>(
          open_lo ? LESS_OR_EQUAL : LESS_THAN, lo);
        if (!check_literal_complement(context, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_rational_singletons() {
  for (const mpq_class& cut :
       {mpq_class(-7, 3), mpq_class(0), mpq_class(5, 4)}) {
    const Rational_Interval context(cut);
    const auto expected =
      complement_half_line<Rational_Interval>(LESS_THAN, cut);
    if (!check_literal_complement(context, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_rational_right_half_lines() {
  for (int shift : {-8, 0, 11}) {
    const mpq_class cut = mpq_class(shift) + mpq_class(1, 3);
    for (bool open : {false, true}) {
      const auto context = complement_half_line<Rational_Interval>(
        open ? LESS_THAN : LESS_OR_EQUAL, cut);
      const auto expected = complement_half_line<Rational_Interval>(
        open ? GREATER_OR_EQUAL : GREATER_THAN, cut);
      if (!check_literal_complement(context, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000723
*/
template <typename ITV>
bool
complement_degenerate_history() {
  ITV value(0);
  value.empty_intersection_assign(ITV(EMPTY));
  if (!value.OK() || !value.is_universe()) {
    return false;
  }
  value.empty_intersection_assign(ITV(UNIVERSE));
  if (!value.OK() || !value.is_empty()) {
    return false;
  }
  value.empty_intersection_assign(value);
  if (!value.OK() || !value.is_universe()) {
    return false;
  }
  value.empty_intersection_assign(value);
  return value.OK() && value.is_empty() &&
         check_literal_complement(ITV(EMPTY), ITV(UNIVERSE)) &&
         check_literal_complement(ITV(UNIVERSE), ITV(EMPTY));
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_empty_universe_histories() {
  return complement_degenerate_history<Rational_Interval>() &&
         complement_degenerate_history<Closed_Rational>() &&
         complement_degenerate_history<Integer_Interval>() &&
         complement_degenerate_history<Native_Integer>();
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_closed_rational_left_cutoffs() {
  for (const mpq_class& cut :
       {mpq_class(-7, 3), mpq_class(0), mpq_class(5, 4)}) {
    for (bool open : {false, true}) {
      const auto context =
        complement_rational_context(cut, cut + 2, open, false);
      // At an excluded context endpoint, c itself is allowed. Otherwise a
      // dense closed-only policy deliberately moves one unit inward.
      const mpq_class endpoint = open ? cut : cut - 1;
      const auto expected =
        complement_half_line<Closed_Rational>(LESS_OR_EQUAL, endpoint);
      if (!check_literal_complement(context, expected)) {
        return false;
      }
    }
    const auto same_policy = bounded<Closed_Rational>(-2, 3);
    const auto expected =
      complement_half_line<Closed_Rational>(LESS_OR_EQUAL, -3);
    if (!check_literal_complement(same_policy, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_closed_rational_right_cutoffs() {
  for (const mpq_class& cut :
       {mpq_class(-5, 4), mpq_class(0), mpq_class(7, 3)}) {
    for (bool open : {false, true}) {
      const auto context = complement_half_line<Rational_Interval>(
        open ? LESS_THAN : LESS_OR_EQUAL, cut);
      const mpq_class endpoint = open ? cut : cut + 1;
      const auto expected =
        complement_half_line<Closed_Rational>(GREATER_OR_EQUAL, endpoint);
      if (!check_literal_complement(context, expected)) {
        return false;
      }
    }
  }
  const auto context =
    complement_half_line<Closed_Rational>(LESS_OR_EQUAL, -2);
  const auto expected =
    complement_half_line<Closed_Rational>(GREATER_OR_EQUAL, -1);
  return check_literal_complement(context, expected);
}

/*!
  \brief Independent integral cut used by interval complement controls.
  @verifies PPL-SPEC-000723
  @verifies PPL-SPEC-001084
*/
struct Complement_Integer_Cut {
  long numerator;
  unsigned long denominator;
  int floor;
  int ceiling;
};

/*!
  @verifies PPL-SPEC-000723
*/
const Complement_Integer_Cut complement_integer_cuts[] = {
  {-7, 3, -3, -2}, {-1, 3, -1, 0}, {1, 3, 0, 1},    {7, 3, 2, 3},
  {-3, 4, -1, 0},  {3, 4, 0, 1},   {-2, 1, -2, -2}, {3, 1, 3, 3}};

/*!
  @verifies PPL-SPEC-000723
*/
template <typename ITV>
bool
complement_integer_cutoff_matrix(bool left) {
  for (const auto& row : complement_integer_cuts) {
    const mpq_class cut(row.numerator, row.denominator);
    for (bool open : {false, true}) {
      const auto context =
        left ? complement_rational_context(cut, cut + 2, open, false)
             : complement_half_line<Rational_Interval>(
                 open ? LESS_THAN : LESS_OR_EQUAL, cut);
      // Literal floor/ceiling values are checked in the mathematical packet.
      // Only an exact closed context cutoff requires one further integer
      // step.
      const bool exclude_exact = row.denominator == 1 && !open;
      const int endpoint = left ? row.floor - (exclude_exact ? 1 : 0)
                                : row.ceiling + (exclude_exact ? 1 : 0);
      const auto expected = complement_half_line<ITV>(
        left ? LESS_OR_EQUAL : GREATER_OR_EQUAL, endpoint);
      if (!check_literal_complement(context, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_integer_left_fractional_cuts() {
  return complement_integer_cutoff_matrix<Integer_Interval>(true);
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_integer_right_fractional_cuts() {
  return complement_integer_cutoff_matrix<Integer_Interval>(false);
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_native_integer_range_fallbacks() {
  const int least = std::numeric_limits<int>::min();
  const int greatest = std::numeric_limits<int>::max();
  for (int upper : {-2, 0, greatest - 1}) {
    const auto context = bounded<Native_Integer>(least, upper);
    const auto expected =
      complement_half_line<Native_Integer>(GREATER_OR_EQUAL, upper + 1);
    if (!check_literal_complement(context, expected)) {
      return false;
    }
  }
  const auto context = bounded<Native_Integer>(least + 1, greatest);
  const Native_Integer expected(least);
  return check_literal_complement(context, expected) &&
         check_literal_complement(Native_Integer(UNIVERSE),
                                  Native_Integer(EMPTY));
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_native_integer_fractional_cuts() {
  return complement_integer_cutoff_matrix<Native_Integer>(true) &&
         complement_integer_cutoff_matrix<Native_Integer>(false);
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_native_integer_out_of_range_contexts() {
  const mpq_class least(std::numeric_limits<int>::min());
  const mpq_class greatest(std::numeric_limits<int>::max());
  const auto below =
    complement_rational_context(least - 2, least - 1, false, false);
  const auto above =
    complement_rational_context(greatest + 1, greatest + 2, false, false);
  // The entire finite native domain is disjoint from either rational context.
  // Below it, the preferred left cutoff cannot be represented: the right
  // component must recover the whole domain instead of retaining a bad cut.
  const Native_Integer expected(UNIVERSE);
  return check_literal_complement(below, expected) &&
         check_literal_complement(above, expected);
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_native_integer_domain_covering_context() {
  const mpq_class least(std::numeric_limits<int>::min());
  const mpq_class greatest(std::numeric_limits<int>::max());
  const auto context =
    complement_rational_context(least - 1, greatest + 1, false, false);
  // Both potential finite complement cutoffs lie outside the native domain.
  // The context contains every native value, so its only disjoint interval
  // in this policy is EMPTY, despite the nonempty rational complement.
  return check_literal_complement(context, Native_Integer(EMPTY));
}

// Recover the exact rational represented by a finite native binary payload.
// This oracle uses standard frexp/ldexp and integer bit accumulation, with no
// PPL conversion or result flag involved. Every extracted operation is exact.
/*!
  @verifies PPL-SPEC-000723
*/
template <typename F>
mpq_class
complement_binary_payload(F value) {
  int exponent = 0;
  const bool negative = value < F(0);
  F fraction = std::frexp(negative ? -value : value, &exponent);
  mpz_class numerator(0), denominator(1);
  for (int bit = 0; bit != std::numeric_limits<F>::digits; ++bit) {
    fraction = std::ldexp(fraction, 1);
    numerator *= 2;
    if (fraction >= F(1)) {
      ++numerator;
      fraction -= F(1);
    }
  }
  const int shift = exponent - std::numeric_limits<F>::digits;
  if (shift >= 0) {
    mpz_mul_2exp(numerator.get_mpz_t(), numerator.get_mpz_t(),
                 static_cast<unsigned>(shift));
  } else {
    mpz_mul_2exp(denominator.get_mpz_t(), denominator.get_mpz_t(),
                 static_cast<unsigned>(-shift));
  }
  if (negative) {
    numerator = -numerator;
  }
  mpq_class result(numerator, denominator);
  result.canonicalize();
  return result;
}

/*!
  @verifies PPL-SPEC-000723
*/
template <typename F, typename Policy>
bool
complement_native_dyadic_matrix(bool left) {
  using ITV = Interval<F, Interval_Info_Bitset<unsigned, Policy>>;
  for (int shift : {-8, 0, 8}) {
    const F native_cut = F(shift) + F(0.75);
    const mpq_class cut = mpq_class(shift) + mpq_class(3, 4);
    if (complement_binary_payload(native_cut) != cut) {
      return false;
    }
    for (bool open : {false, true}) {
      const auto context =
        left ? complement_rational_context(cut, cut + 2, open, false)
             : complement_half_line<Rational_Interval>(
                 open ? LESS_THAN : LESS_OR_EQUAL, cut);
      const bool endpoint_open = Policy::store_open && !open;
      const F endpoint =
        !Policy::store_open && !open
          ? std::nextafter(native_cut, left
                                         ? -std::numeric_limits<F>::infinity()
                                         : std::numeric_limits<F>::infinity())
          : native_cut;
      const Relation_Symbol relation =
        left ? (endpoint_open ? LESS_THAN : LESS_OR_EQUAL)
             : (endpoint_open ? GREATER_THAN : GREATER_OR_EQUAL);
      const auto expected = complement_half_line<ITV>(relation, endpoint);
      if (!check_literal_complement(context, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000723
*/
template <typename F, typename Policy>
bool
complement_native_fractional_matrix(bool left) {
  using ITV = Interval<F, Interval_Info_Bitset<unsigned, Policy>>;
  for (int shift : {-8, 0, 8}) {
    for (int sign : {-1, 1}) {
      const mpq_class cut = mpq_class(shift) + mpq_class(sign, 3);
      for (bool open : {false, true}) {
        const auto context =
          left ? complement_rational_context(cut, cut + 2, open, false)
               : complement_half_line<Rational_Interval>(
                   open ? LESS_THAN : LESS_OR_EQUAL, cut);
        const auto saved = context;
        ITV actual(UNIVERSE);
        actual.empty_intersection_assign(context);
        if (!actual.OK() || actual.is_empty() ||
            !actual.is_disjoint_from(context) || context != saved) {
          return false;
        }
        const F endpoint = left ? actual.upper() : actual.lower();
        if (!std::isfinite(endpoint) ||
            (left ? actual.upper_is_open() : actual.lower_is_open())) {
          return false;
        }
        const mpq_class represented = complement_binary_payload(endpoint);
        const F neighbor = std::nextafter(
          endpoint, left ? std::numeric_limits<F>::infinity()
                         : -std::numeric_limits<F>::infinity());
        const mpq_class adjacent = complement_binary_payload(neighbor);
        // A non-dyadic cutoff cannot equal a finite binary endpoint. These
        // exact comparisons prove both disjointness and the inward neighbor.
        if (left ? !(represented < cut && cut < adjacent)
                 : !(adjacent < cut && cut < represented)) {
          return false;
        }
        const auto expected = complement_half_line<ITV>(
          left ? LESS_OR_EQUAL : GREATER_OR_EQUAL, endpoint);
        if (actual != expected) {
          return false;
        }
        ITV after_empty(EMPTY);
        after_empty.empty_intersection_assign(context);
        if (after_empty != actual || !after_empty.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000723
*/
template <typename F>
bool
complement_native_overflow_matrix() {
  using Closed =
    Interval<F, Interval_Info_Bitset<unsigned, Native_Closed_Policy>>;
  using Open =
    Interval<F, Interval_Info_Bitset<unsigned, Native_Open_Policy>>;
  mpz_class magnitude(1);
  mpz_mul_2exp(
    magnitude.get_mpz_t(), magnitude.get_mpz_t(),
    static_cast<unsigned>(std::numeric_limits<F>::max_exponent + 32));
  const mpq_class huge(magnitude);
  const auto above =
    complement_rational_context(huge, huge + 1, false, false);
  const auto below =
    complement_rational_context(-huge - 1, -huge, false, false);
  const F greatest = std::numeric_limits<F>::max();
  // All finite native values lie below +huge and above -huge. The preferred
  // representable components end at +max or start at -max, respectively.
  return check_literal_complement(
           above, complement_half_line<Closed>(LESS_OR_EQUAL, greatest)) &&
         check_literal_complement(
           above, complement_half_line<Open>(LESS_OR_EQUAL, greatest)) &&
         check_literal_complement(below, complement_half_line<Closed>(
                                           GREATER_OR_EQUAL, -greatest)) &&
         check_literal_complement(
           below, complement_half_line<Open>(GREATER_OR_EQUAL, -greatest));
}

/*!
  @verifies PPL-SPEC-000723
*/
template <typename F>
bool
complement_native_infinity_matrix() {
  using Open =
    Interval<F, Interval_Info_Bitset<unsigned, Extended_Open_Policy>>;
  using Closed =
    Interval<F,
             Interval_Info_Bitset<unsigned, Private_Extended_Closed_Policy>>;
  using Real =
    Interval<F, Interval_Info_Bitset<unsigned, Native_Open_Policy>>;
  const F infinity = std::numeric_limits<F>::infinity();
  const F greatest = std::numeric_limits<F>::max();
  const Open minus(-infinity), plus(infinity);
  if (!check_literal_complement(
        minus, complement_half_line<Open>(GREATER_THAN, -infinity)) ||
      !check_literal_complement(
        plus, complement_half_line<Open>(LESS_THAN, infinity)) ||
      !check_literal_complement(minus, Real(UNIVERSE)) ||
      !check_literal_complement(plus, Real(UNIVERSE))) {
    return false;
  }
  Open finite_line(UNIVERSE);
  finite_line.remove_inf();
  finite_line.remove_sup();
  if (!check_literal_complement(finite_line, minus)) {
    return false;
  }
  Open contains_minus(UNIVERSE);
  contains_minus.remove_sup();
  if (!check_literal_complement(contains_minus, plus)) {
    return false;
  }
  if (!check_literal_complement(Open(UNIVERSE), Open(EMPTY))) {
    return false;
  }
  // Closed native policies exclude an infinity point by its finite neighbor.
  const Closed closed_minus(-infinity), closed_plus(infinity);
  const auto above_minus =
    complement_half_line<Closed>(GREATER_OR_EQUAL, -greatest);
  const auto below_plus =
    complement_half_line<Closed>(LESS_OR_EQUAL, greatest);
  const auto finite_context = bounded<Closed>(-2, 3);
  const auto expected_left = complement_half_line<Closed>(
    LESS_OR_EQUAL, std::nextafter(F(-2), -infinity));
  return check_literal_complement(closed_minus, above_minus) &&
         check_literal_complement(closed_plus, below_plus) &&
         check_literal_complement(finite_context, expected_left) &&
         check_literal_complement(Closed(UNIVERSE), Closed(EMPTY));
}

/*!
  @verifies PPL-SPEC-000723
*/
template <typename F>
bool
complement_floating_lane(unsigned group) {
  if (group == 0) {
    return complement_native_dyadic_matrix<F, Native_Closed_Policy>(true);
  }
  if (group == 1) {
    return complement_native_dyadic_matrix<F, Native_Closed_Policy>(false);
  }
  if (group == 2) {
    return complement_native_dyadic_matrix<F, Native_Open_Policy>(true) &&
           complement_native_dyadic_matrix<F, Native_Open_Policy>(false);
  }
  if (group == 3) {
    return complement_native_fractional_matrix<F, Native_Closed_Policy>(
             true) &&
           complement_native_fractional_matrix<F, Native_Open_Policy>(true);
  }
  if (group == 4) {
    return complement_native_fractional_matrix<F, Native_Closed_Policy>(
             false) &&
           complement_native_fractional_matrix<F, Native_Open_Policy>(false);
  }
  if (group == 5) {
    return complement_native_overflow_matrix<F>();
  }
  return complement_native_infinity_matrix<F>();
}

/*!
  @verifies PPL-SPEC-000723
*/
bool
complement_supported_floating_lane([[maybe_unused]] unsigned group) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = complement_floating_lane<float>(group) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = complement_floating_lane<double>(group) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = complement_floating_lane<long double>(group) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_native_closed_dyadic_left() {
  return complement_supported_floating_lane(0);
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_native_closed_dyadic_right() {
  return complement_supported_floating_lane(1);
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_native_open_dyadic_cutoffs() {
  return complement_supported_floating_lane(2);
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_native_fractional_left_neighbors() {
  return complement_supported_floating_lane(3);
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_native_fractional_right_neighbors() {
  return complement_supported_floating_lane(4);
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_native_finite_range_overflows() {
  return complement_supported_floating_lane(5);
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_native_actual_infinity_points() {
  return complement_supported_floating_lane(6);
}

/*!
  \brief Check interval complements of admitted integer infinity singletons.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000723
  @verifies PPL-SPEC-001078
*/
bool
checked_integer_minus_infinity_singleton() {
  using Boundary =
    Checked_Number<signed char, Extended_Integer_Number_Policy>;
  using ITV =
    Interval<Boundary,
             Interval_Info_Bitset<unsigned, Extended_Integer_Info_Policy>>;
  Boundary value;
  const Result status = assign_r(value, MINUS_INFINITY, ROUND_NOT_NEEDED);
  if (result_relation_class(status) != V_EQ_MINUS_INFINITY ||
      !is_minus_infinity(value)) {
    return false;
  }
  const ITV interval(value);
  return interval.OK() && !interval.is_empty() && interval.is_singleton() &&
         is_minus_infinity(interval.lower()) &&
         is_minus_infinity(interval.upper());
}

/*!
  \brief Check interval complements of admitted integer infinity singletons.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000723
  @verifies PPL-SPEC-001078
*/
bool
checked_integer_plus_infinity_singleton() {
  using Boundary =
    Checked_Number<signed char, Extended_Integer_Number_Policy>;
  using ITV =
    Interval<Boundary,
             Interval_Info_Bitset<unsigned, Extended_Integer_Info_Policy>>;
  Boundary value;
  const Result status = assign_r(value, PLUS_INFINITY, ROUND_NOT_NEEDED);
  if (result_relation_class(status) != V_EQ_PLUS_INFINITY ||
      !is_plus_infinity(value)) {
    return false;
  }
  const ITV interval(value);
  return interval.OK() && !interval.is_empty() && interval.is_singleton() &&
         is_plus_infinity(interval.lower()) &&
         is_plus_infinity(interval.upper());
}

/*! @verifies PPL-SPEC-000723 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
complement_checked_integer_finite_extremes() {
  using Boundary =
    Checked_Number<signed char, Extended_Integer_Number_Policy>;
  using ITV =
    Interval<Boundary,
             Interval_Info_Bitset<unsigned, Extended_Integer_Info_Policy>>;
  const Boundary least = std::numeric_limits<Boundary>::min();
  const Boundary greatest = std::numeric_limits<Boundary>::max();
  Boundary minus, plus;
  const Result minus_status =
    assign_r(minus, MINUS_INFINITY, ROUND_NOT_NEEDED);
  const Result plus_status = assign_r(plus, PLUS_INFINITY, ROUND_NOT_NEEDED);
  if (result_relation_class(minus_status) != V_EQ_MINUS_INFINITY ||
      result_relation_class(plus_status) != V_EQ_PLUS_INFINITY) {
    return false;
  }
  const ITV minus_singleton(minus), plus_singleton(plus);
  ITV finite_range(UNIVERSE);
  finite_range.build(i_constraint(GREATER_OR_EQUAL, least),
                     i_constraint(LESS_OR_EQUAL, greatest));
  if (!check_literal_complement(finite_range, minus_singleton)) {
    return false;
  }
  const auto upper_ray = complement_half_line<ITV>(GREATER_OR_EQUAL, least);
  const auto lower_ray = complement_half_line<ITV>(LESS_OR_EQUAL, greatest);
  if (!check_literal_complement(upper_ray, minus_singleton) ||
      !check_literal_complement(lower_ray, plus_singleton)) {
    return false;
  }
  const Boundary after_least(static_cast<int>(least.raw_value()) + 1,
                             ROUND_NOT_NEEDED);
  const Boundary before_greatest(static_cast<int>(greatest.raw_value()) - 1,
                                 ROUND_NOT_NEEDED);
  const auto lower_cut =
    complement_half_line<ITV>(GREATER_OR_EQUAL, after_least);
  const auto upper_cut =
    complement_half_line<ITV>(LESS_OR_EQUAL, before_greatest);
  return check_literal_complement(
           lower_cut, complement_half_line<ITV>(LESS_OR_EQUAL, least)) &&
         check_literal_complement(
           upper_cut, complement_half_line<ITV>(GREATER_OR_EQUAL, greatest));
}

/*!
  \brief These matrices use exact finite endpoints. A zero product is
    attained if either factor contains zero; an extreme nonzero product needs
    both extrema.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \param far Unbounded-side reference endpoint value.
  \param sign Selected mathematical sign of the input or expected result.
  \param zero_open Whether the zero reference endpoint is excluded.
  \param far_open Whether the unbounded reference endpoint is excluded.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001084
*/
template <typename ITV>
ITV
boundary_oriented_interval(int far, int sign, bool zero_open, bool far_open) {
  return sign > 0 ? bounded<ITV>(0, far, zero_open, far_open)
                  : bounded<ITV>(-far, 0, far_open, zero_open);
}

/*!
  \brief Build and compare independently oriented arithmetic boundary cuts.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \param upper Upper endpoint of the reference interval.
  \param cut Independent bound descriptor.
  \param finite_open Whether the finite ray endpoint is excluded.
  \param infinity_open Whether the infinite reference endpoint is excluded.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001084
*/
template <typename ITV>
ITV
boundary_literal_ray(bool upper, int cut, bool finite_open,
                     bool infinity_open) {
  ITV result(UNIVERSE);
  result.add_constraint(
    i_constraint(upper ? (finite_open ? GREATER_THAN : GREATER_OR_EQUAL)
                       : (finite_open ? LESS_THAN : LESS_OR_EQUAL),
                 cut));
  if (infinity_open) {
    if (upper) {
      result.remove_sup();
    } else {
      result.remove_inf();
    }
  }
  return result;
}

/*!
  \brief Build and compare independently oriented arithmetic boundary cuts.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \param x First source entry value in the independent comparison.
  \param y Second source entry value in the independent comparison.
  \param expected Independent expected value or diagnostic result.
  \param subtract Select subtraction rather than addition.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001084
*/
template <typename ITV>
bool
boundary_sum_difference(const ITV& x, const ITV& y, const ITV& expected,
                        bool subtract) {
  const ITV saved_x(x), saved_y(y);
  ITV actual(EMPTY), left_alias(x), right_alias(y);
  if (subtract) {
    actual.sub_assign(x, y);
    left_alias.sub_assign(left_alias, y);
    right_alias.sub_assign(x, right_alias);
  } else {
    actual.add_assign(x, y);
    left_alias.add_assign(left_alias, y);
    right_alias.add_assign(x, right_alias);
  }
  const bool ok = expected.OK() && !expected.is_empty() && actual.OK() &&
                  left_alias.OK() && right_alias.OK() && actual == expected &&
                  left_alias == expected && right_alias == expected &&
                  x == saved_x && y == saved_y;
  if (!ok) {
    nout << "Boundary " << (subtract ? "difference" : "sum") << ": x=" << x
         << ", y=" << y << ", actual=" << actual << ", expected=" << expected
         << '\n';
  }
  return ok;
}

/*!
  \brief Check zero-product boundary openness with independent endpoint
    flags.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001087
*/
template <typename ITV>
bool
boundary_zero_product_matrix() {
  for (int x_sign : {-1, 1}) {
    for (int y_sign : {-1, 1}) {
      for (bool x_zero_open : {false, true}) {
        for (bool y_zero_open : {false, true}) {
          for (bool x_far_open : {false, true}) {
            for (bool y_far_open : {false, true}) {
              const auto x = boundary_oriented_interval<ITV>(
                2, x_sign, x_zero_open, x_far_open);
              const auto y = boundary_oriented_interval<ITV>(
                3, y_sign, y_zero_open, y_far_open);
              const auto expected = boundary_oriented_interval<ITV>(
                6, x_sign * y_sign, x_zero_open && y_zero_open,
                x_far_open || y_far_open);
              if (!extended_interval_operation(x, y, expected, false) ||
                  !extended_interval_operation(y, x, expected, false)) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check zero-quotient boundary openness and infinity membership.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001088
*/
template <typename ITV>
bool
boundary_zero_quotient_matrix() {
  for (int numerator_sign : {-1, 1}) {
    for (int divisor_sign : {-1, 1}) {
      for (bool numerator_zero_open : {false, true}) {
        for (bool numerator_far_open : {false, true}) {
          for (bool divisor_finite_open : {false, true}) {
            for (bool divisor_infinity_open : {false, true}) {
              const auto numerator = boundary_oriented_interval<ITV>(
                2, numerator_sign, numerator_zero_open, numerator_far_open);
              const auto divisor = boundary_literal_ray<ITV>(
                divisor_sign > 0, divisor_sign, divisor_finite_open,
                divisor_infinity_open);
              // A finite numerator divided by an attained infinity is zero.
              // Otherwise zero requires the numerator to attain zero itself.
              const auto expected = boundary_oriented_interval<ITV>(
                2, numerator_sign * divisor_sign,
                numerator_zero_open && divisor_infinity_open,
                numerator_far_open || divisor_finite_open);
              if (!extended_interval_operation(numerator, divisor, expected,
                                               true)) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check outward ray sums and differences with exact membership flags.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \param admits_infinity Whether the selected interval carrier contains
    actual infinity points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001086
*/
template <typename ITV>
bool
boundary_ray_difference_matrix(bool admits_infinity) {
  for (int shift : {-2, 0, 3}) {
    for (bool upper : {false, true}) {
      for (bool finite_open : {false, true}) {
        for (bool donor_lower_open : {false, true}) {
          for (bool donor_upper_open : {false, true}) {
            for (bool infinity_open : {false, true}) {
              if (!admits_infinity && !infinity_open) {
                continue;
              }
              const auto ray = boundary_literal_ray<ITV>(
                upper, shift, finite_open, infinity_open);
              const auto donor =
                bounded<ITV>(1, 3, donor_lower_open, donor_upper_open);
              const bool open =
                finite_open || (upper ? donor_upper_open : donor_lower_open);
              const auto forward = boundary_literal_ray<ITV>(
                upper, shift - (upper ? 3 : 1), open, infinity_open);
              const auto reverse = boundary_literal_ray<ITV>(
                !upper, (upper ? 3 : 1) - shift, open, infinity_open);
              if (!boundary_sum_difference(ray, donor, forward, true) ||
                  !boundary_sum_difference(donor, ray, reverse, true)) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check outward ray sums and differences with exact membership flags.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \param admits_infinity Whether the selected interval carrier contains
    actual infinity points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001086
*/
template <typename ITV>
bool
boundary_ray_sum_matrix(bool admits_infinity) {
  for (int shift : {-2, 0, 3}) {
    for (bool upper : {false, true}) {
      for (bool x_finite_open : {false, true}) {
        for (bool y_finite_open : {false, true}) {
          for (bool x_infinity_open : {false, true}) {
            for (bool y_infinity_open : {false, true}) {
              if (!admits_infinity &&
                  (!x_infinity_open || !y_infinity_open)) {
                continue;
              }
              const auto x = boundary_literal_ray<ITV>(
                upper, shift, x_finite_open, x_infinity_open);
              const auto y = boundary_literal_ray<ITV>(
                upper, 1, y_finite_open, y_infinity_open);
              // Same-sign infinity is attained if either operand attains it.
              const auto expected = boundary_literal_ray<ITV>(
                upper, shift + 1, x_finite_open || y_finite_open,
                x_infinity_open && y_infinity_open);
              if (!boundary_sum_difference(x, y, expected, false) ||
                  !boundary_sum_difference(y, x, expected, false)) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check outward ray sums and differences with exact membership flags.
  \tparam T Scalar or control type selected for this verification family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001086
*/
template <typename T>
bool
boundary_cross_policy_difference_matrix() {
  using ITV =
    Interval<T, Interval_Info_Bitset<unsigned, Extended_Open_Policy>>;
  const T infinity = std::numeric_limits<T>::infinity();
  for (int shift : {-2, 0, 3}) {
    for (bool upper : {false, true}) {
      for (bool finite_open : {false, true}) {
        const auto source =
          boundary_literal_ray<ITV>(upper, shift, finite_open, false);
        const auto context =
          boundary_literal_ray<Rational_Interval>(upper, shift, false, true);
        const ITV expected(upper ? infinity : -infinity);
        const auto saved_source(source);
        const auto saved_context(context);
        auto actual(source);
        actual.difference_assign(context);
        if (!actual.OK() || actual.is_empty() || !actual.is_singleton() ||
            actual != expected || !source.contains(actual) ||
            !actual.is_disjoint_from(context) || source != saved_source ||
            context != saved_context) {
          return false;
        }
        // Removing a finite closed prefix leaves the following strict tail.
        const auto finite_context =
          upper ? bounded<Rational_Interval>(shift, shift + 2)
                : bounded<Rational_Interval>(shift - 2, shift);
        const auto saved_finite(finite_context);
        const auto tail = boundary_literal_ray<ITV>(
          upper, shift + (upper ? 2 : -2), true, false);
        actual = source;
        actual.difference_assign(finite_context);
        if (!actual.OK() || actual != tail || !source.contains(actual) ||
            !actual.is_disjoint_from(finite_context) ||
            source != saved_source || finite_context != saved_finite) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Run exact boundary arithmetic controls for available native formats.
  \tparam T Scalar or control type selected for this verification family.
  \param group Selected subgroup of independently modeled cases.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
*/
template <typename T>
bool
boundary_native_lane(unsigned group) {
  using ITV =
    Interval<T, Interval_Info_Bitset<unsigned, Extended_Open_Policy>>;
  switch (group) {
  case 0:
    return boundary_zero_product_matrix<ITV>();
  case 1:
    return boundary_zero_quotient_matrix<ITV>();
  case 2:
    return boundary_ray_difference_matrix<ITV>(true);
  case 3:
    return boundary_ray_sum_matrix<ITV>(true);
  case 4:
    return boundary_cross_policy_difference_matrix<T>();
  }
  return false;
}

/*!
  \brief Run exact boundary arithmetic controls for available native formats.
  \param group Selected subgroup of independently modeled cases.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001086
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001088
*/
bool
boundary_supported_native_lane([[maybe_unused]] unsigned group) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = boundary_native_lane<float>(group) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = boundary_native_lane<double>(group) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = boundary_native_lane<long double>(group) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check zero-product endpoint attainment.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001087
*/
bool
zero_endpoint_product_openness() {
  return boundary_zero_product_matrix<Rational_Interval>() &&
         boundary_supported_native_lane(0);
}

/*!
  \brief Check zero-quotient endpoint attainment.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001088
*/
bool
zero_numerator_infinite_divisor_openness() {
  return boundary_supported_native_lane(1);
}

/*!
  \brief Check ray negation exchanges and reverses endpoint cuts.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001084
*/
bool
rational_ray_negation_histories() {
  for (int shift : {-3, 0, 2}) {
    for (bool upper : {false, true}) {
      for (bool finite_open : {false, true}) {
        const auto source = boundary_literal_ray<Rational_Interval>(
          upper, shift, finite_open, true);
        const auto saved(source);
        const auto expected = boundary_literal_ray<Rational_Interval>(
          !upper, -shift, finite_open, true);
        Rational_Interval actual(EMPTY), alias(source);
        actual.neg_assign(source);
        alias.neg_assign(alias);
        if (!actual.OK() || !alias.OK() || actual != expected ||
            alias != expected || source != saved) {
          return false;
        }
        alias.neg_assign(alias);
        if (!alias.OK() || alias != source) {
          return false;
        }
      }
    }
  }
  Rational_Interval empty(EMPTY), actual(UNIVERSE);
  actual.neg_assign(empty);
  return actual.OK() && actual.is_empty() && empty.OK() && empty.is_empty();
}

/*!
  \brief Check ray arithmetic retains finite and infinite endpoint
    attainment.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001086
*/
bool
signed_ray_subtraction() {
  return boundary_ray_difference_matrix<Rational_Interval>(false) &&
         boundary_supported_native_lane(2);
}

/*!
  \brief Check ray arithmetic retains finite and infinite endpoint
    attainment.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001086
*/
bool
attained_and_unattained_ray_addition() {
  return boundary_ray_sum_matrix<Rational_Interval>(false) &&
         boundary_supported_native_lane(3);
}

/*!
  \brief Check ray arithmetic retains finite and infinite endpoint
    attainment.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001086
*/
bool
cross_policy_infinite_cut_difference() {
  return boundary_supported_native_lane(4);
}

/*!
  \brief Check interval equality and set order at unbounded boundaries.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000704
*/
bool
finite_and_unbounded_equality_order() {
  for (int shift : {-2, 0, 3}) {
    for (bool open_lower : {false, true}) {
      for (bool open_upper : {false, true}) {
        const auto finite = bounded<Rational_Interval>(
          shift, shift + 2, open_lower, open_upper);
        const std::vector<Rational_Interval> intervals = {
          finite,
          finite,
          boundary_literal_ray<Rational_Interval>(false, shift + 2,
                                                  open_upper, true),
          boundary_literal_ray<Rational_Interval>(true, shift, open_lower,
                                                  true),
          Rational_Interval(UNIVERSE),
          Rational_Interval(EMPTY),
          bounded<Rational_Interval>(shift + 1, shift + 3, open_lower,
                                     open_upper)};
        for (std::size_t i = 0; i != intervals.size(); ++i) {
          for (std::size_t j = 0; j != intervals.size(); ++j) {
            const bool expected = i == j || (i < 2 && j < 2);
            const bool equal = intervals[i] == intervals[j];
            const bool unequal = intervals[i] != intervals[j];
            if (!intervals[i].OK() || !intervals[j].OK() ||
                equal != expected || unequal == expected) {
              nout << "Boundary equality: pair=" << i << ',' << j
                   << ", left=" << intervals[i] << ", right=" << intervals[j]
                   << '\n';
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Held source-only control: the finite checked-integer domain has
    adjacent representable cutoffs excluding each actual infinity singleton.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000723
  @verifies PPL-SPEC-001078
*/
bool
held_closed_checked_integer_infinity_singleton_complements() {
  using Boundary =
    Checked_Number<signed char, Extended_Integer_Number_Policy>;
  using ITV =
    Interval<Boundary,
             Interval_Info_Bitset<unsigned, Extended_Integer_Info_Policy>>;
  Boundary minus, plus;
  const Result minus_status =
    assign_r(minus, MINUS_INFINITY, ROUND_NOT_NEEDED);
  const Result plus_status = assign_r(plus, PLUS_INFINITY, ROUND_NOT_NEEDED);
  if (result_relation_class(minus_status) != V_EQ_MINUS_INFINITY ||
      result_relation_class(plus_status) != V_EQ_PLUS_INFINITY ||
      !is_minus_infinity(minus) || !is_plus_infinity(plus)) {
    return false;
  }
  const Boundary least = std::numeric_limits<Boundary>::min();
  const Boundary greatest = std::numeric_limits<Boundary>::max();
  const ITV minus_singleton(minus), plus_singleton(plus);
  if (!minus_singleton.OK() || !plus_singleton.OK() ||
      minus_singleton.is_empty() || plus_singleton.is_empty() ||
      !minus_singleton.is_singleton() || !plus_singleton.is_singleton() ||
      !is_minus_infinity(minus_singleton.lower()) ||
      !is_minus_infinity(minus_singleton.upper()) ||
      !is_plus_infinity(plus_singleton.lower()) ||
      !is_plus_infinity(plus_singleton.upper())) {
    return false;
  }
  const auto without_minus =
    complement_half_line<ITV>(GREATER_OR_EQUAL, least);
  const auto without_plus =
    complement_half_line<ITV>(LESS_OR_EQUAL, greatest);
  const ITV least_point(least), greatest_point(greatest);
  if (!without_minus.OK() || !without_plus.OK() || without_minus.is_empty() ||
      without_plus.is_empty() || !without_minus.contains(least_point) ||
      !without_minus.contains(greatest_point) ||
      !without_minus.contains(plus_singleton) ||
      !without_minus.is_disjoint_from(minus_singleton) ||
      !without_plus.contains(least_point) ||
      !without_plus.contains(greatest_point) ||
      !without_plus.contains(minus_singleton) ||
      !without_plus.is_disjoint_from(plus_singleton)) {
    return false;
  }
  nout << "Held phase: complement of closed minus-infinity singleton\n";
  bool ok = check_literal_complement(minus_singleton, without_minus);
  nout << "Held phase: complement of closed plus-infinity singleton\n";
  ok = check_literal_complement(plus_singleton, without_plus) && ok;
  return ok;
}

/*!
  \brief Integral boundary storage does not restrict this open interval to
    integer members; the policy stores real-interval endpoint inclusion
    explicitly.
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001082
*/
struct Selected_Product_Integer_Info_Policy : Native_Open_Policy {
  static constexpr bool may_contain_infinity = true;
};

/*!
  \brief Check selected product cuts retain endpoint membership and
    normalization.
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001082
*/
using Selected_Product_Integer = Interval<
  Checked_Number<signed char, Extended_Integer_Number_Policy>,
  Interval_Info_Bitset<unsigned, Selected_Product_Integer_Info_Policy>>;

/*!
  \brief Check selected product cuts retain endpoint membership and
    normalization.
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001082
*/
using Selected_Product_Stored_Integer =
  Interval<int,
           Interval_Info_Bitset<unsigned, Rational_Interval_Info_Policy>>;

/*!
  \brief Check selected product cuts retain endpoint membership and
    normalization.
  \tparam ITV Interval or geometric-domain type selected for the reference
    comparison.
  \param scenario Selected independent boundary or diagnostic case.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001082
*/
template <typename ITV>
bool
check_selected_product_case(unsigned scenario) {
  ITV x(EMPTY), y(EMPTY), expected(EMPTY);
  switch (scenario) {
  case 0:
    // The closed corner (3,-3) attains the selected temporary minimum -9.
    x = bounded<ITV>(-1, 3);
    y = bounded<ITV>(-3, 1, false, true);
    expected = bounded<ITV>(-9, 3);
    break;
  case 1:
    // The closed corner (3,3) attains the selected temporary maximum 9.
    x = bounded<ITV>(-1, 3);
    y = bounded<ITV>(-1, 3, true, false);
    expected = bounded<ITV>(-3, 9);
    break;
  case 2:
    // Only the excluded corner (3,-3) could attain -9.
    x = bounded<ITV>(-1, 3, false, true);
    y = bounded<ITV>(-3, 1);
    expected = bounded<ITV>(-9, 3, true, false);
    break;
  case 3:
    // Only the excluded corner (3,3) could attain 9.
    x = bounded<ITV>(-1, 3, false, true);
    y = bounded<ITV>(-1, 3);
    expected = bounded<ITV>(-3, 9, false, true);
    break;
  case 4:
  case 5:
    x = bounded<ITV>(-1, 1);
    y.assign(UNIVERSE);
    y.remove_inf();
    y.remove_sup();
    if (scenario == 4) {
      y.add_constraint(i_constraint(GREATER_OR_EQUAL, -2));
    } else {
      y.add_constraint(i_constraint(LESS_OR_EQUAL, 2));
    }
    // Choosing sufficiently large positive/negative y and x=+/-1 admits
    // every finite real number. Infinity itself is excluded by the factors.
    expected.assign(UNIVERSE);
    expected.remove_inf();
    expected.remove_sup();
    break;
  default:
    return false;
  }
  const ITV saved_x(x), saved_y(y);
  ITV result(EMPTY), reversed(EMPTY), compound(x);
  result.mul_assign(x, y);
  reversed.mul_assign(y, x);
  // Compound multiplication's public implementation uses the receiver as
  // its first source; exercise that existing supported operation as well.
  compound *= y;
  const bool ok = x.OK() && y.OK() && expected.OK() && result.OK() &&
                  reversed.OK() && compound.OK() && result == expected &&
                  reversed == expected && compound == expected &&
                  x == saved_x && y == saved_y;
  if (!ok) {
    nout << "selected product scenario " << scenario << endl;
    nout << "*** x ***\n";
    x.ascii_dump(nout);
    nout << "*** y ***\n";
    y.ascii_dump(nout);
    nout << "*** result ***\n";
    result.ascii_dump(nout);
    nout << "*** exact endpoint oracle ***\n";
    expected.ascii_dump(nout);
  }
  return ok;
}

/*!
  \brief Check selected product cuts retain endpoint membership and
    normalization.
  \param scenario Selected independent boundary or diagnostic case.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001082
*/
bool
check_selected_product_policies(unsigned scenario) {
  bool ok = check_selected_product_case<Rational_Interval>(scenario);
  ok &=
    check_selected_product_case<Selected_Product_Stored_Integer>(scenario);
  ok &= check_selected_product_case<Selected_Product_Integer>(scenario);
#if PPL_SUPPORTED_FLOAT
  using Float_Product =
    Interval<float, Interval_Info_Bitset<unsigned, Native_Open_Policy>>;
  ok &= check_selected_product_case<Float_Product>(scenario);
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  using Double_Product =
    Interval<double, Interval_Info_Bitset<unsigned, Native_Open_Policy>>;
  ok &= check_selected_product_case<Double_Product>(scenario);
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  using Long_Double_Product =
    Interval<long double, Interval_Info_Bitset<unsigned, Native_Open_Policy>>;
  ok &= check_selected_product_case<Long_Double_Product>(scenario);
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check selected product cuts retain endpoint membership and
    normalization.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001082
*/
bool
selected_product_retains_attained_lower_endpoint() {
  return check_selected_product_policies(0);
}

/*!
  \brief Check selected product cuts retain endpoint membership and
    normalization.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001082
*/
bool
selected_product_retains_attained_upper_endpoint() {
  return check_selected_product_policies(1);
}

/*!
  \brief Check selected product cuts retain endpoint membership and
    normalization.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001082
*/
bool
selected_product_retains_open_lower_endpoint() {
  return check_selected_product_policies(2);
}

/*!
  \brief Check selected product cuts retain endpoint membership and
    normalization.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001082
*/
bool
selected_product_retains_open_upper_endpoint() {
  return check_selected_product_policies(3);
}

/*!
  \brief Check selected product cuts retain endpoint membership and
    normalization.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001082
*/
bool
selected_product_retains_upper_unbounded_endpoint() {
  return check_selected_product_policies(4);
}

/*!
  \brief Check selected product cuts retain endpoint membership and
    normalization.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001087
  @verifies PPL-SPEC-001082
*/
bool
selected_product_retains_lower_unbounded_endpoint() {
  return check_selected_product_policies(5);
}

/*!
  \brief Check interval constraint tokens and factories against literal
    relations.
  @verifies PPL-SPEC-000683
  @verifies PPL-SPEC-000684
  @verifies PPL-SPEC-000685
*/
const std::array<Result, 8> constraint_relations = {
  {V_LT, V_LE, V_EQ, V_GE, V_GT, V_NE, V_EMPTY, V_LGE}};

/*!
  \brief Check interval constraint tokens and factories against literal
    relations.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-000683
  @verifies PPL-SPEC-000684
  @verifies PPL-SPEC-000685
*/
std::vector<mpq_class>
canonical_constraint_cutoffs() {
  return {mpq_class(-2),    mpq_class(-3, 2), mpq_class(-1),
          mpq_class(-1, 2), mpq_class(0),     mpq_class(1, 2),
          mpq_class(1),     mpq_class(3, 2),  mpq_class(2)};
}

/*!
  \brief Check interval constraint tokens and factories against literal
    relations.
  \param relation Independently expected ordering relation.
  \param cutoff Exact cutoff supplied to the interval constraint.
  \param witness Independent point or coordinate witness.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000683
  @verifies PPL-SPEC-000684
  @verifies PPL-SPEC-000685
*/
bool
constraint_literal_holds(Result relation, const mpq_class& cutoff,
                         const mpq_class& witness) {
  switch (relation) {
  case V_LT:
    return witness < cutoff;
  case V_LE:
    return witness <= cutoff;
  case V_EQ:
    return witness == cutoff;
  case V_GE:
    return witness >= cutoff;
  case V_GT:
    return witness > cutoff;
  case V_NE:
    return witness != cutoff;
  case V_EMPTY:
    return false;
  case V_LGE:
    return true;
  default:
    return false;
  }
}

/*!
  \brief Check interval constraint tokens and factories against literal
    relations.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000683
  @verifies PPL-SPEC-000684
  @verifies PPL-SPEC-000685
*/
bool
constraint_relation_tokens_and_factories() {
  const std::array<Relation_Symbol, 6> symbols = {{LESS_THAN, LESS_OR_EQUAL,
                                                   EQUAL, GREATER_OR_EQUAL,
                                                   GREATER_THAN, NOT_EQUAL}};
  const mpq_class named_const(3, 2);
  mpq_class named_mutable(-3, 2);
  for (Result relation : constraint_relations) {
    const I_Constraint_Rel token(relation);
    if (static_cast<Result>(token) != relation) {
      return false;
    }
    const I_Constraint<mpq_class, By_Value> copied(token, named_const);
    const auto borrowed = i_constraint(token, named_mutable);
    const auto const_borrowed = i_constraint(token, named_const, true);
    if (copied.rel() != relation || copied.value() != named_const ||
        borrowed.rel() != relation || &borrowed.value() != &named_mutable ||
        const_borrowed.rel() != relation ||
        &const_borrowed.value() != &named_const) {
      return false;
    }
  }
  for (std::size_t index = 0; index != symbols.size(); ++index) {
    const I_Constraint_Rel token(symbols[index]);
    const auto value = i_constraint(token, named_const, true);
    if (static_cast<Result>(token) != constraint_relations[index] ||
        value.rel() != constraint_relations[index] ||
        value.value() != named_const) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check real constraint conversion against exact rational cutoffs.
  \param family Operation or scalar family selected by the driver.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000686
*/
bool
rational_real_constraint_family(unsigned family) {
  const auto cutoffs = canonical_constraint_cutoffs();
  for (const mpq_class& cutoff : cutoffs) {
    for (Result relation : constraint_relations) {
      const bool selected =
        family == 0   ? relation == V_LT || relation == V_LE
        : family == 1 ? relation == V_GE || relation == V_GT
        : family == 2 ? relation == V_EQ || relation == V_NE
                      : relation == V_EMPTY || relation == V_LGE;
      if (!selected) {
        continue;
      }
      const I_Constraint<mpq_class, By_Ref> source(relation, cutoff, true);
      mpq_class output(17);
      const Result converted = source.convert_real(output);
      if (converted != relation) {
        return false;
      }
      // Empty and unconstrained relations have no active bound payload.
      if (relation != V_EMPTY && relation != V_LGE && output != cutoff) {
        return false;
      }
      for (int twice = -8; twice <= 8; ++twice) {
        mpq_class witness(twice, 2);
        witness.canonicalize();
        if (constraint_literal_holds(relation, cutoff, witness) !=
            constraint_literal_holds(converted, output, witness)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check real constraint conversion against exact rational cutoffs.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000686
*/
bool
rational_real_upper_constraint_conversion() {
  return rational_real_constraint_family(0);
}

/*!
  \brief Check real constraint conversion against exact rational cutoffs.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000686
*/
bool
rational_real_lower_constraint_conversion() {
  return rational_real_constraint_family(1);
}

/*!
  \brief Check real constraint conversion against exact rational cutoffs.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000686
*/
bool
rational_real_equality_constraint_conversion() {
  return rational_real_constraint_family(2);
}

/*!
  \brief Check real constraint conversion against exact rational cutoffs.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000686
*/
bool
rational_real_constant_constraint_conversion() {
  return rational_real_constraint_family(3);
}

/*!
  \brief Check integral constraint cuts against exact rational predicates.
  \param family Operation or scalar family selected by the driver.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000688
*/
bool
rational_integer_constraint_family(unsigned family) {
  const auto cutoffs = canonical_constraint_cutoffs();
  for (const mpq_class& cutoff : cutoffs) {
    const bool integral = cutoff.get_den() == 1;
    for (Result relation : constraint_relations) {
      const bool selected =
        family == 0   ? relation == V_LT || relation == V_LE
        : family == 1 ? relation == V_GE || relation == V_GT
        : family == 2 ? relation == V_EQ || relation == V_NE
                      : relation == V_EMPTY || relation == V_LGE;
      if (!selected) {
        continue;
      }
      const I_Constraint<mpq_class, By_Ref> source(relation, cutoff, true);
      mpq_class output(17);
      const Result converted = source.convert_integer(output);
      Result expected_relation = relation;
      mpq_class expected_bound(cutoff);
      mpz_class rounded;
      if (relation == V_LT || relation == V_LE) {
        expected_relation = V_LE;
        mpz_fdiv_q(rounded.get_mpz_t(), cutoff.get_num_mpz_t(),
                   cutoff.get_den_mpz_t());
        expected_bound = rounded;
        if (relation == V_LT && integral) {
          expected_bound -= 1;
        }
      } else if (relation == V_GT || relation == V_GE) {
        expected_relation = V_GE;
        mpz_cdiv_q(rounded.get_mpz_t(), cutoff.get_num_mpz_t(),
                   cutoff.get_den_mpz_t());
        expected_bound = rounded;
        if (relation == V_GT && integral) {
          expected_bound += 1;
        }
      } else if (relation == V_EQ && !integral) {
        expected_relation = V_EMPTY;
      } else if (relation == V_NE && !integral) {
        expected_relation = V_LGE;
      }
      if (converted != expected_relation ||
          (converted != V_EMPTY && converted != V_LGE &&
           output != expected_bound)) {
        nout << "integer constraint conversion: relation=" << relation
             << ", cutoff=" << cutoff << ", converted=" << converted
             << ", output=" << output << endl;
        return false;
      }
      // Integer witnesses prove strict rounding at the cutoff. In particular,
      // equality with a half-integer is false and its disequality is true.
      for (int literal = -5; literal <= 5; ++literal) {
        const mpq_class witness(literal);
        if (constraint_literal_holds(relation, cutoff, witness) !=
            constraint_literal_holds(converted, output, witness)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check integral constraint cuts against exact rational predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000688
*/
bool
rational_integer_upper_constraint_conversion() {
  return rational_integer_constraint_family(0);
}

/*!
  \brief Check integral constraint cuts against exact rational predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000688
*/
bool
rational_integer_lower_constraint_conversion() {
  return rational_integer_constraint_family(1);
}

/*!
  \brief Check integral constraint cuts against exact rational predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000688
*/
bool
rational_integer_equality_constraint_conversion() {
  return rational_integer_constraint_family(2);
}

/*!
  \brief Check integral constraint cuts against exact rational predicates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000688
*/
bool
rational_integer_constant_constraint_conversion() {
  return rational_integer_constraint_family(3);
}

/*!
  \brief Check constraint cutoff ownership and borrowed-view histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000682
  @verifies PPL-SPEC-000684
  @verifies PPL-SPEC-000685
*/
bool
constraint_value_storage_snapshot_history() {
  mpq_class donor(3, 2), other(7, 2);
  Val_Or_Ref<mpq_class, By_Value> owned(donor);
  Val_Or_Ref<mpq_class, By_Value> copied(owned);
  donor += 1;
  if (owned.get() != mpq_class(3, 2) || copied.get() != mpq_class(3, 2)) {
    return false;
  }
  owned = other;
  other -= 2;
  if (owned.get() != mpq_class(7, 2) || copied.get() != mpq_class(3, 2)) {
    return false;
  }
  owned.set(donor);
  donor -= 4;
  if (owned.get() != mpq_class(5, 2) || copied.get() != mpq_class(3, 2)) {
    return false;
  }
  const mpq_class final(9, 2);
  owned.set(final, true);
  const mpq_class implicit = owned;
  return owned.get() == final && implicit == final &&
         copied.get() == mpq_class(3, 2);
}

/*!
  \brief Check constraint cutoff ownership and borrowed-view histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000682
  @verifies PPL-SPEC-000684
  @verifies PPL-SPEC-000685
*/
bool
constraint_borrowed_storage_rebind_history() {
  mpq_class first(3, 2), second(7, 2);
  Val_Or_Ref<mpq_class, By_Ref> borrowed(first);
  const Val_Or_Ref<mpq_class, By_Ref> copied(borrowed);
  first += 1;
  if (&borrowed.get() != &first || &copied.get() != &first ||
      borrowed.get() != mpq_class(5, 2)) {
    return false;
  }
  borrowed = second;
  second -= 1;
  if (&borrowed.get() != &second || borrowed.get() != mpq_class(5, 2) ||
      &copied.get() != &first) {
    return false;
  }
  borrowed.set(first);
  first -= 2;
  if (&borrowed.get() != &first || borrowed.get() != mpq_class(1, 2)) {
    return false;
  }
  const mpq_class final(9, 2);
  borrowed.set(final, true);
  const mpq_class& implicit = borrowed;
  return &borrowed.get() == &final && &implicit == &final &&
         &copied.get() == &first && copied.get() == mpq_class(1, 2);
}

/*!
  \brief Check constraint cutoff ownership and borrowed-view histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000682
  @verifies PPL-SPEC-000684
  @verifies PPL-SPEC-000685
*/
bool
constraint_borrowed_views_and_interval_snapshots() {
  mpq_class cutoff(3, 2), other(-5, 2);
  I_Constraint<mpq_class, By_Ref> borrowed(V_LT, cutoff);
  const I_Constraint<mpq_class, By_Ref> shared(borrowed);
  const I_Constraint<mpq_class, By_Value> owned(V_LT, cutoff);
  const I_Constraint<mpq_class, By_Value> saved(owned);
  Rational_Interval first(UNIVERSE);
  first.add_constraint(borrowed);
  const Rational_Interval snapshot(first);
  cutoff += 2;
  Rational_Interval second(UNIVERSE);
  second.add_constraint(borrowed);
  if (first.is_empty() || !first.lower_is_boundary_infinity() ||
      first.upper() != mpq_class(3, 2) || !first.upper_is_open() ||
      second.is_empty() || !second.lower_is_boundary_infinity() ||
      second.upper() != mpq_class(7, 2) || !second.upper_is_open() ||
      first != snapshot || shared.value() != cutoff ||
      owned.value() != mpq_class(3, 2) || saved.value() != mpq_class(3, 2)) {
    return false;
  }
  borrowed.set(V_GT, other);
  other -= 1;
  return borrowed.rel() == V_GT && &borrowed.value() == &other &&
         borrowed.value() == mpq_class(-7, 2) && shared.rel() == V_LT &&
         &shared.value() == &cutoff && shared.value() == mpq_class(7, 2) &&
         first == snapshot;
}

/*!
  \brief Check constraint cutoff ownership and borrowed-view histories.
  \tparam Criteria Storage/ownership criteria supplied to the constraint
    factory.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000682
  @verifies PPL-SPEC-000684
  @verifies PPL-SPEC-000685
*/
template <typename Criteria>
bool
unconstrained_constraint_history() {
  I_Constraint<mpq_class, Criteria> value;
  I_Constraint<mpq_class, Criteria> empty_copy(value);
  mpq_class output(17), first(3, 2), second(-5, 2);
  if (value.rel() != V_LGE || empty_copy.rel() != V_LGE ||
      value.convert_real(output) != V_LGE ||
      empty_copy.convert_integer(output) != V_LGE) {
    return false;
  }
  // A default borrowed constraint has no bound; never call value() on it.
  Rational_Interval universe(EMPTY);
  universe.build(value);
  if (!universe.is_universe()) {
    return false;
  }
  value.set(V_GE, first);
  Rational_Interval bounded_below(EMPTY);
  bounded_below.build(value);
  if (bounded_below.is_empty() || bounded_below.lower() != first ||
      bounded_below.lower_is_open() ||
      !bounded_below.upper_is_boundary_infinity()) {
    return false;
  }
  value = I_Constraint<mpq_class, Criteria>();
  if (value.rel() != V_LGE || value.convert_integer(output) != V_LGE) {
    return false;
  }
  universe.build(value);
  if (!universe.is_universe()) {
    return false;
  }
  value.set(V_LE, second);
  universe.build(value);
  return !universe.is_empty() && universe.upper() == second &&
         !universe.upper_is_open() && universe.lower_is_boundary_infinity() &&
         bounded_below.lower() == first;
}

/*!
  \brief Check constraint cutoff ownership and borrowed-view histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000682
  @verifies PPL-SPEC-000684
  @verifies PPL-SPEC-000685
*/
bool
constraint_unconstrained_reset_history() {
  return unconstrained_constraint_history<By_Value>() &&
         unconstrained_constraint_history<By_Ref>();
}

/*!
  \brief Check constraint cutoff ownership and borrowed-view histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000682
  @verifies PPL-SPEC-000684
  @verifies PPL-SPEC-000685
*/
bool
constraint_owned_cross_type_assignment() {
  int original = -3;
  I_Constraint<mpq_class, By_Value> owned(V_GT, original);
  original = 7;
  mpq_class converted;
  if (owned.value() != -3 || owned.convert_integer(converted) != V_GE ||
      converted != -2) {
    return false;
  }
  owned.set(V_LT, original);
  original = -5;
  if (owned.value() != 7 || owned.convert_integer(converted) != V_LE ||
      converted != 6) {
    return false;
  }
  return original == -5 && owned.rel() == V_LT;
}

/*!
  @verifies PPL-SPEC-000724
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000727
  @verifies PPL-SPEC-000728
*/
bool
parsed_interval_matches(const Rational_Interval& value, const mpq_class& lo,
                        const mpq_class& hi, bool open_lo = false,
                        bool open_hi = false) {
  if (!value.OK() || value.is_empty() || !value.is_bounded() ||
      value.lower() != lo || value.upper() != hi ||
      value.lower_is_open() != open_lo || value.upper_is_open() != open_hi) {
    return false;
  }
  // Witness membership is determined directly by the two literal cuts.
  for (int numerator = -12; numerator <= 12; ++numerator) {
    mpq_class witness(numerator, 2);
    witness.canonicalize();
    const bool expected = (open_lo ? witness > lo : witness >= lo) &&
                          (open_hi ? witness < hi : witness <= hi);
    if (value.contains(witness) != expected) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000724 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_text_integral_singletons() {
  for (const auto& item : {std::pair<const char*, long>{"0", 0},
                           {"+7", 7},
                           {"-7", -7},
                           {"0xf", 15},
                           {"16^^f", 15},
                           {"2^^101", 5}}) {
    const Rational_Interval value(item.first);
    if (!value.is_singleton() ||
        !parsed_interval_matches(value, mpq_class(item.second),
                                 mpq_class(item.second))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000724 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_text_fractional_singletons() {
  for (const auto& item : {std::pair<const char*, const char*>{"1/2", "1/2"},
                           {"-7/4", "-7/4"},
                           {"-16^^f/2^^11", "-5"},
                           {"2^^1.1/0x0.8", "3"}}) {
    const mpq_class exact(item.second);
    const Rational_Interval value(item.first);
    if (!value.is_singleton() ||
        !parsed_interval_matches(value, exact, exact)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000724 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_text_decimal_singletons() {
  for (const auto& item : {std::pair<const char*, const char*>{"1.25", "5/4"},
                           {"-2.5", "-5/2"},
                           {"125e-2", "5/4"},
                           {"0x1.8p+1", "3"},
                           {"-0.0", "0"}}) {
    const mpq_class exact(item.second);
    const Rational_Interval value(item.first);
    if (!value.is_singleton() ||
        !parsed_interval_matches(value, exact, exact)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000724 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_text_rejects_malformed_finite() {
  for (const char* text : {"", " ", "word", "1/", "2^^", "0x", "1e+"}) {
    bool rejected = false;
    try {
      const Rational_Interval value(text);
    } catch (const std::invalid_argument&) {
      rejected = true;
    }
    if (!rejected) {
      nout << "malformed singleton accepted: " << text << '\n';
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000726 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_human_finite_endpoint_matrix() {
  for (bool open_lo : {false, true}) {
    for (bool open_hi : {false, true}) {
      for (const auto& ends :
           {std::pair<const char*, const char*>{"-3/2", "7/4"},
            {"-5", "-1/2"},
            {"1/4", "9/2"}}) {
        const std::string text = std::string(open_lo ? "(" : "[") +
                                 ends.first + ", " + ends.second +
                                 (open_hi ? ")" : "]");
        Rational_Interval value;
        std::istringstream input(text);
        if (!(input >> value) ||
            !parsed_interval_matches(value, mpq_class(ends.first),
                                     mpq_class(ends.second), open_lo,
                                     open_hi)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000726 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_human_empty_representations() {
  for (const char* text : {"[]", "[2,1]", "[2,2)", "(2,2]", "(2,2)"}) {
    Rational_Interval value;
    std::istringstream input(text);
    if (!(input >> value) || !value.OK() || !value.is_empty()) {
      return false;
    }
  }
  Rational_Interval point;
  std::istringstream input("[2,2]");
  return bool(input >> point) && parsed_interval_matches(point, 2, 2);
}

/*! @verifies PPL-SPEC-000726 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_human_whitespace_and_suffix() {
  Rational_Interval value;
  std::istringstream input(" \n\t[ \t-3/2 \n, \t7/4 \n) suffix");
  std::string suffix;
  return bool(input >> value) &&
         parsed_interval_matches(value, mpq_class(-3, 2), mpq_class(7, 4),
                                 false, true) &&
         bool(input >> suffix) && suffix == "suffix";
}

/*! @verifies PPL-SPEC-000726 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_human_sequential_histories() {
  std::istringstream input("(-3/2,7/4] [] [2,2] tail");
  Rational_Interval first, empty, point;
  if (!(input >> first) ||
      !parsed_interval_matches(first, mpq_class(-3, 2), mpq_class(7, 4), true,
                               false) ||
      !(input >> empty) || !empty.is_empty() || !(input >> point) ||
      !parsed_interval_matches(point, 2, 2)) {
    return false;
  }
  std::string tail;
  return bool(input >> tail) && tail == "tail";
}

/*!
  @verifies PPL-SPEC-000726
*/
bool
human_interval_rejection_then_stream_recovery(
  const std::vector<const char*>& texts) {
  Rational_Interval value;
  for (const char* text : texts) {
    std::istringstream input(text);
    input >> value;
    if (!input.fail()) {
      nout << "malformed interval accepted: " << text << '\n';
      return false;
    }
    // Recover the stream independently of replacement of an existing value.
    input.clear();
    input.str("[-3/2,7/4)");
    Rational_Interval restored;
    if (!(input >> restored) ||
        !parsed_interval_matches(restored, mpq_class(-3, 2), mpq_class(7, 4),
                                 false, true)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000726 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_human_truncated_recovery() {
  return human_interval_rejection_then_stream_recovery(
    {"", " ", "[", "(", "[0", "[0,", "[0,1"});
}

/*! @verifies PPL-SPEC-000726 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_human_bad_opening_recovery() {
  return human_interval_rejection_then_stream_recovery(
    {"{0,1]", "0,1]", "word"});
}

/*! @verifies PPL-SPEC-000726 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_human_bad_separator_recovery() {
  return human_interval_rejection_then_stream_recovery(
    {"[0;1]", "[0 1]", "[0:1]"});
}

/*! @verifies PPL-SPEC-000726 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
interval_human_bad_closing_recovery() {
  return human_interval_rejection_then_stream_recovery(
    {"[0,1}", "[0,1x", "(0,1{"});
}

/*!
  @verifies PPL-SPEC-000727
  @verifies PPL-SPEC-000728
*/
std::string
finite_interval_machine_dump() {
  const Rational_Interval source =
    bounded<Rational_Interval>(-3, 4, true, false);
  std::ostringstream dump;
  source.ascii_dump(dump);
  return dump.str();
}

/*!
  @verifies PPL-SPEC-000727
  @verifies PPL-SPEC-000728
*/
bool
machine_interval_rejection_then_reuse(const std::vector<std::string>& texts) {
  const std::string valid = finite_interval_machine_dump();
  Rational_Interval receiver(UNIVERSE);
  for (const std::string& text : texts) {
    std::istringstream input(text);
    if (receiver.ascii_load(input)) {
      nout << "malformed machine interval accepted: " << text << '\n';
      return false;
    }
    // A failed decoder may have changed metadata or one endpoint. Never
    // inspect those partial values; replace all fields with a valid dump.
    input.clear();
    input.str(valid);
    if (!receiver.ascii_load(input) ||
        !parsed_interval_matches(receiver, -3, 4, true, false)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000727
    @verifies PPL-SPEC-000728 Exercises the corresponding interval interface
   against literal expected sets or records. */
bool
interval_machine_bad_labels() {
  const std::string dump = finite_interval_machine_dump();
  const auto lower = dump.find("lower ");
  const auto upper = dump.find("upper ");
  if (lower == std::string::npos || upper == std::string::npos) {
    return false;
  }
  return machine_interval_rejection_then_reuse(
    {"", "wrong " + dump, "info ! lower 0 upper 1",
     dump.substr(0, lower) + "wrong 0 upper 1",
     dump.substr(0, upper) + "wrong 1"});
}

/*! @verifies PPL-SPEC-000727
    @verifies PPL-SPEC-000728 Exercises the corresponding interval interface
   against literal expected sets or records. */
bool
interval_machine_bad_lower_payload() {
  const std::string dump = finite_interval_machine_dump();
  const auto lower = dump.find("lower ");
  if (lower == std::string::npos) {
    return false;
  }
  return machine_interval_rejection_then_reuse(
    {dump.substr(0, lower) + "lower ",
     dump.substr(0, lower) + "lower /2 upper 4",
     dump.substr(0, lower) + "lower word upper 4"});
}

/*! @verifies PPL-SPEC-000727
    @verifies PPL-SPEC-000728 Exercises the corresponding interval interface
   against literal expected sets or records. */
bool
interval_machine_bad_upper_payload() {
  const std::string dump = finite_interval_machine_dump();
  const auto upper = dump.find("upper ");
  if (upper == std::string::npos) {
    return false;
  }
  return machine_interval_rejection_then_reuse(
    {dump.substr(0, upper), dump.substr(0, upper) + "upper ",
     dump.substr(0, upper) + "upper /2",
     dump.substr(0, upper) + "upper word"});
}

/*! @verifies PPL-SPEC-000727
    @verifies PPL-SPEC-000728 Exercises the corresponding interval interface
   against literal expected sets or records. */
bool
interval_machine_sequential_reuse() {
  const Rational_Interval first =
    bounded<Rational_Interval>(-3, 4, true, false);
  const Rational_Interval second =
    bounded<Rational_Interval>(2, 5, false, true);
  std::ostringstream dumps;
  first.ascii_dump(dumps);
  second.ascii_dump(dumps);
  dumps << "tail";
  std::istringstream input(dumps.str());
  Rational_Interval receiver(UNIVERSE);
  if (!receiver.ascii_load(input) ||
      !parsed_interval_matches(receiver, -3, 4, true, false) ||
      !receiver.ascii_load(input) ||
      !parsed_interval_matches(receiver, 2, 5, false, true)) {
    return false;
  }
  std::string tail;
  return bool(input >> tail) && tail == "tail";
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Check native constraint cutoff initialization and copied ownership.
  \tparam T Scalar or control type selected for this verification family.
  \param family Operation or scalar family selected by the driver.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000682
  @verifies PPL-SPEC-000684
*/
template <typename T>
bool
native_constraint_storage_for_type(unsigned family) {
  if (family == 0) {
    const Val_Or_Ref<T, Use_Slow_Copy> value;
    const Val_Or_Ref<T, Use_Slow_Copy> copied(value);
    return value.get() == T(0) && copied.get() == T(0) &&
           static_cast<T>(value) == T(0);
  }
  T donor = T(1.25);
  Val_Or_Ref<T, Use_Slow_Copy> value(donor);
  const Val_Or_Ref<T, Use_Slow_Copy> copied(value);
  donor = T(-1.75);
  if (value.get() != T(1.25) || copied.get() != T(1.25)) {
    return false;
  }
  value.set(T(1.5));
  if (copied.get() != T(1.25) || value.get() != T(1.5)) {
    return false;
  }
  value = T(-0.5);
  return value.get() == T(-0.5) && copied.get() == T(1.25) &&
         donor == T(-1.75);
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
/*!
  \brief PPL_SUPPORTED_LONG_DOUBLE
  \param family Operation or scalar family selected by the driver.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000682
  @verifies PPL-SPEC-000684
*/
bool
native_constraint_storage_family(unsigned family) {
  (void)family;
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_constraint_storage_for_type<float>(family) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_constraint_storage_for_type<double>(family) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = native_constraint_storage_for_type<long double>(family) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check native constraint cutoff initialization and copied ownership.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000682
  @verifies PPL-SPEC-000684
*/
bool
native_constraint_default_zero_storage() {
  return native_constraint_storage_family(0);
}

/*!
  \brief Check native constraint cutoff initialization and copied ownership.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000682
  @verifies PPL-SPEC-000684
*/
bool
native_constraint_owned_copy_isolation() {
  return native_constraint_storage_family(1);
}

/*! @verifies PPL-SPEC-000726 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
human_interval_infinite_bounds_keep_literal_real_ray_membership() {
  const mpq_class cut(3, 2);
  for (bool lower_ray : {false, true}) {
    for (bool open : {false, true}) {
      const std::string text =
        lower_ray ? std::string("(-inf,3/2") + (open ? ")" : "]")
                  : std::string(open ? "(3/2,+inf)" : "[3/2,+inf)");
      Rational_Interval value;
      std::istringstream input(text + " tail");
      std::string tail;
      if (!(input >> value) || !(input >> tail) || tail != "tail" ||
          !value.OK() || value.is_empty() ||
          (lower_ray ? !value.lower_is_boundary_infinity()
                     : !value.upper_is_boundary_infinity())) {
        return false;
      }
      for (int numerator = -8; numerator <= 8; ++numerator) {
        const mpq_class witness(numerator, 2);
        const bool expected = lower_ray
                                ? (open ? witness < cut : witness <= cut)
                                : (open ? witness > cut : witness >= cut);
        if (value.contains(witness) != expected) {
          return false;
        }
      }
      if (lower_ray ? value.upper() != cut || value.upper_is_open() != open
                    : value.lower() != cut || value.lower_is_open() != open) {
        return false;
      }
    }
  }
  Rational_Interval all;
  std::istringstream input("(-inf,+inf) tail");
  std::string tail;
  return (input >> all) && (input >> tail) && tail == "tail" && all.OK() &&
         all.is_universe();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
/*!
  \brief Native interval carrier for literal endpoint extension checks.
  \tparam T Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-000720
*/
template <typename T>
using Literal_Native_Open_Interval =
  Interval<T, Interval_Info_Bitset<unsigned, Native_Open_Policy>>;

/*!
  @verifies PPL-SPEC-000726
*/
template <typename T>
bool
native_text_fraction_enclosure() {
  using ITV = Literal_Native_Open_Interval<T>;
  ITV value;
  std::istringstream input("[-1/3,2/3] tail");
  std::string tail;
  if (!(input >> value) || !(input >> tail) || tail != "tail" ||
      !value.OK() || value.is_empty() || !value.is_bounded()) {
    return false;
  }
  // GMP's conversion of a double is its exact binary value; float->double
  // is exact. This oracle does not call PPL's checked conversion machinery.
  const mpq_class lower(static_cast<double>(value.lower()));
  const mpq_class upper(static_cast<double>(value.upper()));
  const mpq_class next_lower(static_cast<double>(
    std::nextafter(value.lower(), std::numeric_limits<T>::infinity())));
  const mpq_class previous_upper(static_cast<double>(
    std::nextafter(value.upper(), -std::numeric_limits<T>::infinity())));
  return lower < mpq_class(-1, 3) && next_lower > mpq_class(-1, 3) &&
         upper > mpq_class(2, 3) && previous_upper < mpq_class(2, 3) &&
         value.lower_is_open() && value.upper_is_open();
}

/*!
  @verifies PPL-SPEC-000726
*/
template <typename T>
bool
native_text_overflow_enclosure() {
  using ITV = Literal_Native_Open_Interval<T>;
  const T maximum = std::numeric_limits<T>::max();
  const ITV positive("1e10000"), negative("-1e10000");
  // These decimal numbers are finite and beyond both supported binary32/64
  // ranges. Their least representable open enclosures have one finite max.
  return positive.OK() && negative.OK() && !positive.is_empty() &&
         !negative.is_empty() && !positive.lower_is_boundary_infinity() &&
         positive.lower() == maximum && positive.lower_is_open() &&
         positive.upper_is_boundary_infinity() &&
         negative.lower_is_boundary_infinity() &&
         !negative.upper_is_boundary_infinity() &&
         negative.upper() == -maximum && negative.upper_is_open();
}

/*!
  @verifies PPL-SPEC-000726
*/
template <typename T>
bool
native_text_underflow_enclosure() {
  using ITV = Literal_Native_Open_Interval<T>;
  const T least = std::numeric_limits<T>::denorm_min();
  if (least == T(0)) {
    return true;
  }
  const ITV positive("1e-10000"), negative("-1e-10000");
  // The finite nonzero decimal magnitude is strictly between0 and the
  // smallest subnormal of either supported binary32/64 format.
  return positive.OK() && negative.OK() && !positive.is_empty() &&
         !negative.is_empty() && positive.is_bounded() &&
         negative.is_bounded() && positive.lower() == T(0) &&
         positive.upper() == least && negative.lower() == -least &&
         negative.upper() == T(0) && positive.lower_is_open() &&
         positive.upper_is_open() && negative.lower_is_open() &&
         negative.upper_is_open();
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
/*! @verifies PPL-SPEC-000726 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
native_fraction_interval_input_has_adjacent_outward_binary_bounds() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_text_fraction_enclosure<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_text_fraction_enclosure<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

/*! @verifies PPL-SPEC-000726 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
native_finite_decimal_overflow_has_literal_open_ray_enclosures() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_text_overflow_enclosure<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_text_overflow_enclosure<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

/*! @verifies PPL-SPEC-000726 Exercises the corresponding interval interface
 * against literal expected sets or records. */
bool
native_finite_decimal_underflow_has_literal_subnormal_enclosures() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_text_underflow_enclosure<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_text_underflow_enclosure<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
  return ok;
}

/*!
  \brief Check unconstrained extension uses the requested interval side.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000720
*/
bool
unconstrained_extension_uses_requested_side() {
  const I_Constraint<mpq_class, By_Value> unconstrained;
  Rational_Interval upper;
  upper.build(i_constraint(GREATER_OR_EQUAL, 0),
              i_constraint(LESS_OR_EQUAL, 4));
  Rational_Interval lower(upper);
  upper.upper_extend(unconstrained);
  lower.lower_extend(unconstrained);
  const bool upper_ok =
    upper.OK() && !upper.is_empty() && !upper.lower_is_boundary_infinity() &&
    upper.lower() == 0 && upper.upper_is_boundary_infinity() &&
    upper.contains(mpq_class(5)) && !upper.contains(mpq_class(-1));
  const bool lower_ok =
    lower.OK() && !lower.is_empty() && lower.lower_is_boundary_infinity() &&
    !lower.upper_is_boundary_infinity() && lower.upper() == 4 &&
    lower.contains(mpq_class(-1)) && !lower.contains(mpq_class(5));
  nout << "upper extension actual=" << upper << ", expected=[0,+inf)"
       << ", matched=" << upper_ok << '\n';
  nout << "lower control actual=" << lower << ", expected=(-inf,4]"
       << ", matched=" << lower_ok << '\n';
  return upper_ok && lower_ok;
}

/*!
  \brief These are direct interval contracts. Box operations can filter
    emptiness before calling them, so testing only Box does not exercise
    these histories.
  \tparam Interval_Type Interval or geometric-domain type selected for the
    reference comparison.
  \param operation Operation index selected by the independent model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
  @verifies PPL-SPEC-000705
*/
template <typename Interval_Type>
bool
direct_empty_interval_history(unsigned operation) {
  Interval_Type value(mpq_class(7, 3));
  value.assign(EMPTY);
  const Interval_Type saved(value);
  if (operation == 0) {
    return !value.contains_integer_point() && value == saved && value.OK();
  }
  for (unsigned pass = 0; pass != 2; ++pass) {
    if (operation == 1) {
      value.drop_some_non_integer_points();
    } else {
      value.topological_closure_assign();
    }
    if (!value.is_empty() || !value.OK() || value != saved) {
      return false;
    }
  }
  return value.is_topologically_closed() && !value.contains_integer_point();
}

/*!
  \brief Check empty interval integer and closure histories remain empty.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
  @verifies PPL-SPEC-000705
*/
bool
direct_empty_interval_integer_membership() {
  return direct_empty_interval_history<Rational_Interval>(0) &&
         direct_empty_interval_history<Closed_Rational>(0);
}

/*!
  \brief Check empty interval integer and closure histories remain empty.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
  @verifies PPL-SPEC-000705
*/
bool
direct_empty_interval_integer_filter() {
  return direct_empty_interval_history<Rational_Interval>(1) &&
         direct_empty_interval_history<Closed_Rational>(1);
}

/*!
  \brief Check empty interval integer and closure histories remain empty.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000709
  @verifies PPL-SPEC-000710
  @verifies PPL-SPEC-000705
*/
bool
direct_empty_interval_topological_closure() {
  return direct_empty_interval_history<Rational_Interval>(2) &&
         direct_empty_interval_history<Closed_Rational>(2);
}

/*!
  \brief Check interval integer-point normalization against literal integral
    hulls.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param lower_open Whether the lower endpoint is excluded.
  \param upper_open Whether the upper endpoint is excluded.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000710
*/
bool
direct_integer_hull_case(const mpq_class& lower, const mpq_class& upper,
                         bool lower_open, bool upper_open,
                         const Rational_Interval& expected) {
  Rational_Interval value(UNIVERSE);
  value.add_constraint(I_Constraint<mpq_class, By_Value>(
    lower_open ? GREATER_THAN : GREATER_OR_EQUAL, lower));
  value.add_constraint(I_Constraint<mpq_class, By_Value>(
    upper_open ? LESS_THAN : LESS_OR_EQUAL, upper));
  const Rational_Interval saved(value);
  const bool membership = value.contains_integer_point();
  value.drop_some_non_integer_points();
  const bool first = value == expected && value.OK() &&
                     membership == !expected.is_empty() &&
                     saved.contains(value);
  value.drop_some_non_integer_points();
  return first && value == expected && value.OK();
}

/*!
  \brief Check interval integer-point normalization against literal integral
    hulls.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000710
*/
bool
direct_integral_endpoint_integer_hulls() {
  for (bool lower_open : {false, true}) {
    for (bool upper_open : {false, true}) {
      // The integral members of (-3,2), with either endpoint optionally
      // closed, run from -3+lower_open through 2-upper_open.
      const Rational_Interval expected = bounded<Rational_Interval>(
        -3 + static_cast<int>(lower_open), 2 - static_cast<int>(upper_open));
      if (!direct_integer_hull_case(mpq_class(-3), mpq_class(2), lower_open,
                                    upper_open, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check interval integer-point normalization against literal integral
    hulls.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000710
*/
bool
direct_fractional_endpoint_integer_hulls() {
  // Every choice of endpoint openness has the same integers -2,-1,0,1,2.
  const Rational_Interval expected = bounded<Rational_Interval>(-2, 2);
  for (bool lower_open : {false, true}) {
    for (bool upper_open : {false, true}) {
      if (!direct_integer_hull_case(mpq_class(-7, 3), mpq_class(11, 4),
                                    lower_open, upper_open, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check interval integer-point normalization against literal integral
    hulls.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000710
*/
bool
direct_empty_integer_fibers() {
  const Rational_Interval empty(EMPTY);
  // None of [1/4,3/4], (0,1), or the singleton {1/3} contains an integer.
  return direct_integer_hull_case(mpq_class(1, 4), mpq_class(3, 4), false,
                                  false, empty) &&
         direct_integer_hull_case(mpq_class(0), mpq_class(1), true, true,
                                  empty) &&
         direct_integer_hull_case(mpq_class(1, 3), mpq_class(1, 3), false,
                                  false, empty);
}

/*!
  \brief Check interval integer-point normalization against literal integral
    hulls.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000710
*/
bool
direct_unbounded_integer_hulls() {
  const std::array<int, 4> cut_numerator = {{3, -3, 2, -2}};
  const std::array<int, 4> cut_denominator = {{2, 2, 1, 1}};
  const std::array<int, 4> integer_endpoint = {{2, -2, 3, -3}};
  for (unsigned i = 0; i != 4; ++i) {
    const bool lower = i % 2 == 0;
    Rational_Interval value(UNIVERSE), expected(UNIVERSE);
    value.add_constraint(I_Constraint<mpq_class, By_Value>(
      lower ? GREATER_THAN : LESS_THAN,
      mpq_class(cut_numerator.at(i), cut_denominator.at(i))));
    expected.add_constraint(I_Constraint<mpq_class, By_Value>(
      lower ? GREATER_OR_EQUAL : LESS_OR_EQUAL,
      mpq_class(integer_endpoint.at(i))));
    const Rational_Interval saved(value);
    if (!value.contains_integer_point()) {
      return false;
    }
    value.drop_some_non_integer_points();
    if (value != expected || !value.OK() || !saved.contains(value)) {
      return false;
    }
    value.drop_some_non_integer_points();
    if (value != expected || !value.contains_integer_point()) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check closure preserves an already closed interval.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000705
*/
bool
direct_closed_interval_closure_preserves_bounds() {
  Closed_Rational value(UNIVERSE);
  value.add_constraint(
    I_Constraint<mpq_class, By_Value>(GREATER_OR_EQUAL, mpq_class(-1, 3)));
  value.add_constraint(
    I_Constraint<mpq_class, By_Value>(LESS_OR_EQUAL, mpq_class(5, 7)));
  const Closed_Rational saved(value);
  value.topological_closure_assign();
  value.topological_closure_assign();
  return value == saved && value.OK() && value.is_topologically_closed();
}

// The same point-admitting rational policy used by the infinity arithmetic
// tests: ordinary exact assignment is supported as well as special values.
/*!
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000713
*/
struct Exact_Extended_Number_Policy
  : Checked_Number_Transparent_Policy<mpq_class> {
  static constexpr bool has_infinity = true;
  static constexpr bool has_nan = true;
};

/*!
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
using Exact_Extended_Number =
  Checked_Number<mpq_class, Exact_Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
using Exact_Extended_Interval =
  Interval<Exact_Extended_Number,
           Interval_Info_Bitset<unsigned, Extended_Open_Policy>>;

// Endpoints come from {-infinity,-2,0,3,+infinity}. Between consecutive
// endpoints there is a nonempty open cell. Thus nine atoms (five endpoints
// and four cells) exactly describe every set below, including both infinity
// points. Boolean set operations are independent of interval implementation.
/*!
  @verifies PPL-SPEC-000711
*/
struct Endpoint_Model {
  unsigned lo;
  unsigned hi;
  bool open_lo;
  bool open_hi;
  bool empty;
};

/*!
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
unsigned
endpoint_mask(const Endpoint_Model& x) {
  unsigned mask = 0;
  if (!x.empty) {
    for (unsigned atom = 0; atom != 9; ++atom) {
      const bool above = atom > 2 * x.lo || (atom == 2 * x.lo && !x.open_lo);
      const bool below = atom < 2 * x.hi || (atom == 2 * x.hi && !x.open_hi);
      if (above && below) {
        mask |= 1U << atom;
      }
    }
  }
  return mask;
}

/*!
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
Endpoint_Model
endpoint_hull(unsigned mask) {
  if (mask == 0) {
    return {0, 0, false, false, true};
  }
  unsigned first = 0;
  unsigned last = 8;
  while ((mask & (1U << first)) == 0) {
    ++first;
  }
  while ((mask & (1U << last)) == 0) {
    --last;
  }
  return {first / 2, (last + 1) / 2, first % 2 != 0, last % 2 != 0, false};
}

/*!
  @verifies PPL-SPEC-000711
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
bool
matches_endpoint_model(const Exact_Extended_Interval& x,
                       const Endpoint_Model& expected) {
  if (!x.OK() || x.is_empty() != expected.empty) {
    return false;
  }
  if (expected.empty) {
    return true;
  }
  if (x.lower_is_open() != expected.open_lo ||
      x.upper_is_open() != expected.open_hi) {
    return false;
  }
  const int finite[] = {0, -2, 0, 3, 0};
  const int lower_sign =
    Boundary_NS::infinity_sign(LOWER, x.lower(), x.info());
  const int upper_sign =
    Boundary_NS::infinity_sign(UPPER, x.upper(), x.info());
  const auto sign = [](unsigned endpoint) {
    return endpoint == 0 ? -1 : endpoint == 4 ? 1 : 0;
  };
  return lower_sign == sign(expected.lo) && upper_sign == sign(expected.hi) &&
         (lower_sign != 0 || x.lower().raw_value() == finite[expected.lo]) &&
         (upper_sign != 0 || x.upper().raw_value() == finite[expected.hi]);
}

/*!
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
Exact_Extended_Interval
endpoint_interval(const Endpoint_Model& x) {
  Exact_Extended_Interval result(x.empty ? EMPTY : UNIVERSE);
  if (x.empty) {
    return result;
  }
  if (x.lo == x.hi && (x.lo == 0 || x.lo == 4)) {
    if (x.lo == 0) {
      result.assign(MINUS_INFINITY);
    } else {
      result.assign(PLUS_INFINITY);
    }
    return result;
  }
  const int finite[] = {0, -2, 0, 3, 0};
  if (x.lo != 0) {
    result.add_constraint(i_constraint(
      x.open_lo ? GREATER_THAN : GREATER_OR_EQUAL, finite[x.lo]));
  } else if (x.open_lo) {
    result.remove_inf();
  }
  if (x.hi != 4) {
    result.add_constraint(
      i_constraint(x.open_hi ? LESS_THAN : LESS_OR_EQUAL, finite[x.hi]));
  } else if (x.open_hi) {
    result.remove_sup();
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000713
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
std::vector<Endpoint_Model>
endpoint_models() {
  std::vector<Endpoint_Model> result{{0, 0, false, false, true}};
  for (unsigned lo = 0; lo != 5; ++lo) {
    for (unsigned hi = lo; hi != 5; ++hi) {
      for (bool open_lo : {false, true}) {
        for (bool open_hi : {false, true}) {
          if (lo != hi || (!open_lo && !open_hi)) {
            result.push_back({lo, hi, open_lo, open_hi, false});
          }
        }
      }
    }
  }
  return result;
}

/*!
  \brief Check extended interval set relations against literal member sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000704
*/
bool
extended_interval_containment_and_disjointness_match_literal_sets() {
  const auto models = endpoint_models();
  for (const auto& xm : models) {
    const Exact_Extended_Interval x = endpoint_interval(xm);
    if (!matches_endpoint_model(x, xm)) {
      return false;
    }
    const unsigned xmask = endpoint_mask(xm);
    for (const auto& ym : models) {
      const Exact_Extended_Interval y = endpoint_interval(ym);
      if (!matches_endpoint_model(y, ym)) {
        return false;
      }
      const unsigned ymask = endpoint_mask(ym);
      if (x.contains(y) != ((ymask & ~xmask) == 0) ||
          x.strictly_contains(y) !=
            (xmask != ymask && (ymask & ~xmask) == 0) ||
          x.is_disjoint_from(y) != ((xmask & ymask) == 0)) {
        return false;
      }
    }
  }
  return true;
}

// Quantification uses the literal infimum/supremum and its attainment.
// This includes empty witness sets and actual infinity singleton values.
/*!
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
Endpoint_Model
quantified_endpoint_model(const Endpoint_Model& x, const Endpoint_Model& y,
                          Relation_Symbol relation, bool universal) {
  const unsigned xmask = endpoint_mask(x);
  const unsigned ymask = endpoint_mask(y);
  if (y.empty) {
    return universal ? x : endpoint_hull(0);
  }
  if (relation == EQUAL) {
    const bool singleton = y.lo == y.hi;
    return endpoint_hull(universal && !singleton ? 0 : xmask & ymask);
  }
  if (relation == NOT_EQUAL) {
    const bool singleton = y.lo == y.hi;
    return !universal && !singleton ? x : endpoint_hull(xmask & ~ymask);
  }
  const bool less = relation == LESS_THAN || relation == LESS_OR_EQUAL;
  const bool strict = relation == LESS_THAN || relation == GREATER_THAN;
  Endpoint_Model restriction{0, 4, false, false, false};
  if (less) {
    restriction.hi = universal ? y.lo : y.hi;
    restriction.open_hi =
      universal ? strict && !y.open_lo : strict || y.open_hi;
  } else {
    restriction.lo = universal ? y.hi : y.lo;
    restriction.open_lo =
      universal ? strict && !y.open_hi : strict || y.open_lo;
  }
  return endpoint_hull(xmask & endpoint_mask(restriction));
}

/*!
  @verifies PPL-SPEC-000716
  @verifies PPL-SPEC-000717
*/
bool
extended_interval_quantifier_matrix(Relation_Symbol relation,
                                    bool universal) {
  const auto models = endpoint_models();
  for (const auto& xm : models) {
    const Exact_Extended_Interval x = endpoint_interval(xm);
    for (const auto& ym : models) {
      const Exact_Extended_Interval y = endpoint_interval(ym);
      Exact_Extended_Interval actual(x);
      if (universal) {
        actual.refine_universal(relation, y);
      } else {
        actual.refine_existential(relation, y);
      }
      const auto expected =
        quantified_endpoint_model(xm, ym, relation, universal);
      if (!matches_endpoint_model(actual, expected) ||
          !matches_endpoint_model(x, xm) || !matches_endpoint_model(y, ym)) {
        nout << "quantifier universal=" << universal
             << " relation=" << relation << " xmask=" << endpoint_mask(xm)
             << " ymask=" << endpoint_mask(ym) << '\n';
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check existential disequality uses the witness cardinality.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000716
*/
bool
existential_disequality_distinguishes_singleton_witnesses() {
  return extended_interval_quantifier_matrix(NOT_EQUAL, false);
}

/*! @verifies PPL-SPEC-000717 */
bool
universal_strict_less_matches_infimum_attainment() {
  return extended_interval_quantifier_matrix(LESS_THAN, true);
}

/*! @verifies PPL-SPEC-000717 */
bool
universal_weak_less_matches_infimum_attainment() {
  return extended_interval_quantifier_matrix(LESS_OR_EQUAL, true);
}

/*! @verifies PPL-SPEC-000717 */
bool
universal_strict_greater_matches_supremum_attainment() {
  return extended_interval_quantifier_matrix(GREATER_THAN, true);
}

/*! @verifies PPL-SPEC-000717 */
bool
universal_weak_greater_matches_supremum_attainment() {
  return extended_interval_quantifier_matrix(GREATER_OR_EQUAL, true);
}

/*! @verifies PPL-SPEC-000717 */
bool
universal_equality_requires_a_singleton_witness_set() {
  return extended_interval_quantifier_matrix(EQUAL, true);
}

/*! @verifies PPL-SPEC-000711 */
bool
assignment_preserves_open_and_closed_infinite_endpoints() {
  for (const bool lower : {false, true}) {
    for (const bool open : {false, true}) {
      for (const unsigned index : {1U, 2U, 3U}) {
        const int cutoff = index == 1 ? -2 : index == 2 ? 0 : 3;
        Exact_Extended_Interval source(UNIVERSE), actual(UNIVERSE);
        if (lower) {
          if (open) {
            source.remove_inf();
          } else {
            actual.remove_inf();
          }
          source.add_constraint(i_constraint(LESS_OR_EQUAL, cutoff));
        } else {
          if (open) {
            source.remove_sup();
          } else {
            actual.remove_sup();
          }
          source.add_constraint(i_constraint(GREATER_OR_EQUAL, cutoff));
        }
        const Endpoint_Model expected =
          lower ? Endpoint_Model{0, index, open, false, false}
                : Endpoint_Model{index, 4, false, open, false};
        if (!matches_endpoint_model(source, expected)) {
          return false;
        }
        actual.assign(source);
        if (!matches_endpoint_model(actual, expected) ||
            !matches_endpoint_model(source, expected)) {
          return false;
        }
        // Self-assignment has the same membership contract.
        actual.assign(actual);
        if (!matches_endpoint_model(actual, expected) ||
            !matches_endpoint_model(source, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000712
  @verifies PPL-SPEC-000714
  @verifies PPL-SPEC-000715
*/
bool
extended_interval_set_matrix(unsigned operation) {
  const auto models = endpoint_models();
  for (const auto& xm : models) {
    const Exact_Extended_Interval x = endpoint_interval(xm);
    if (!matches_endpoint_model(x, xm)) {
      return false;
    }
    const unsigned xmask = endpoint_mask(xm);
    for (const auto& ym : models) {
      const Exact_Extended_Interval y = endpoint_interval(ym);
      if (!matches_endpoint_model(y, ym)) {
        return false;
      }
      const unsigned ymask = endpoint_mask(ym);
      const unsigned mask = operation == 0   ? xmask | ymask
                            : operation == 1 ? xmask & ymask
                                             : xmask & ~ymask;
      const Endpoint_Model expected = endpoint_hull(mask);
      for (unsigned owner = 0; owner != 3; ++owner) {
        Exact_Extended_Interval left(x), right(y), result(EMPTY);
        Exact_Extended_Interval& out = owner == 0   ? result
                                       : owner == 1 ? left
                                                    : right;
        if (operation == 0) {
          out.join_assign(left, right);
        } else if (operation == 1) {
          out.intersect_assign(left, right);
        } else {
          out.difference_assign(left, right);
        }
        if (!matches_endpoint_model(out, expected) ||
            (owner != 1 && !matches_endpoint_model(left, xm)) ||
            (owner != 2 && !matches_endpoint_model(right, ym))) {
          nout << "set operation=" << operation << " owner=" << owner
               << " xmask=" << xmask << " ymask=" << ymask << '\n';
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000712 */
bool
extended_interval_hulls_match_endpoint_and_cell_unions() {
  return extended_interval_set_matrix(0);
}

/*! @verifies PPL-SPEC-000714 */
bool
extended_interval_intersections_match_endpoint_and_cell_meets() {
  return extended_interval_set_matrix(1);
}

/*! @verifies PPL-SPEC-000715 */
bool
extended_interval_differences_match_hulls_of_literal_set_differences() {
  return extended_interval_set_matrix(2);
}

/*! @verifies PPL-SPEC-000716 */
bool
existential_strict_less_matches_supremum_attainment() {
  return extended_interval_quantifier_matrix(LESS_THAN, false);
}

/*! @verifies PPL-SPEC-000716 */
bool
existential_weak_less_matches_supremum_attainment() {
  return extended_interval_quantifier_matrix(LESS_OR_EQUAL, false);
}

/*! @verifies PPL-SPEC-000716 */
bool
existential_strict_greater_matches_infimum_attainment() {
  return extended_interval_quantifier_matrix(GREATER_THAN, false);
}

/*! @verifies PPL-SPEC-000716 */
bool
existential_weak_greater_matches_infimum_attainment() {
  return extended_interval_quantifier_matrix(GREATER_OR_EQUAL, false);
}

/*! @verifies PPL-SPEC-000716 */
bool
existential_equality_matches_set_intersection() {
  return extended_interval_quantifier_matrix(EQUAL, false);
}

/*! @verifies PPL-SPEC-000717 */
bool
universal_disequality_matches_hulls_of_set_differences() {
  return extended_interval_quantifier_matrix(NOT_EQUAL, true);
}

/*!
  @verifies PPL-SPEC-000713
*/
bool
restricted_joinability_endpoint_matrix(bool unbounded) {
  const auto models = endpoint_models();
  for (const auto& xm : models) {
    if (xm.empty || (xm.lo == xm.hi && (xm.lo == 0 || xm.lo == 4))) {
      continue;
    }
    for (const auto& ym : models) {
      if (ym.empty || (ym.lo == ym.hi && (ym.lo == 0 || ym.lo == 4))) {
        continue;
      }
      const bool has_unbounded_endpoint =
        xm.lo == 0 || xm.hi == 4 || ym.lo == 0 || ym.hi == 4;
      if (has_unbounded_endpoint != unbounded) {
        continue;
      }
      const Exact_Extended_Interval x = endpoint_interval(xm);
      const Exact_Extended_Interval y = endpoint_interval(ym);
      const unsigned joined = endpoint_mask(xm) | endpoint_mask(ym);
      const bool expected = endpoint_mask(endpoint_hull(joined)) == joined;
      if (x.can_be_exactly_joined_to(y) != expected ||
          !matches_endpoint_model(x, xm) || !matches_endpoint_model(y, ym)) {
        nout << "restricted joinability xmask=" << endpoint_mask(xm)
             << " ymask=" << endpoint_mask(ym) << '\n';
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000713 */
bool
restricted_finite_joinability_matches_gap_free_endpoint_unions() {
  return restricted_joinability_endpoint_matrix(false);
}

/*! @verifies PPL-SPEC-000713 */
bool
restricted_unbounded_joinability_matches_gap_free_endpoint_unions() {
  return restricted_joinability_endpoint_matrix(true);
}

/*! @verifies PPL-SPEC-000713 */
bool
restricted_geometric_joinability_is_not_an_endpoint_conversion_certificate() {
  Native_Integer left(EMPTY);
  left.build(i_constraint(GREATER_OR_EQUAL, 0),
             i_constraint(LESS_OR_EQUAL, 1));
  const mpq_class upper(3, 2);
  Exact_Extended_Interval right(EMPTY);
  right.build(i_constraint(GREATER_OR_EQUAL, 1),
              i_constraint(LESS_OR_EQUAL, upper, true));
  // [0,1] union [1,3/2] has no gap, but its upper endpoint cannot be
  // stored exactly by the int-boundary receiver. Both operands satisfy
  // the nonempty, non-infinity-singleton preconditions in either order.
  return left.can_be_exactly_joined_to(right) &&
         right.can_be_exactly_joined_to(left) && left.OK() && right.OK() &&
         left.lower() == 0 && left.upper() == 1 &&
         right.lower().raw_value() == 1 && right.upper().raw_value() == upper;
}

#if !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))

void
joinability_assertion_abort(int) {
  // Avoid core files and desktop crash reports from these deliberate
  // failures.
  _exit(78);
}

void
violate_restricted_joinability_contract(unsigned which) {
  Exact_Extended_Interval receiver(UNIVERSE), argument(UNIVERSE);
  receiver.assign(0);
  argument.assign(0);
  switch (which) {
  case 0:
    receiver.assign(EMPTY);
    break;
  case 1:
    argument.assign(EMPTY);
    break;
  case 2:
    receiver.assign(MINUS_INFINITY);
    break;
  case 3:
    receiver.assign(PLUS_INFINITY);
    break;
  case 4:
    argument.assign(MINUS_INFINITY);
    break;
  case 5:
    argument.assign(PLUS_INFINITY);
    break;
  default:
    _exit(90);
  }
  (void)receiver.can_be_exactly_joined_to(argument);
}

/*! @verifies PPL-SPEC-000713 */
bool
restricted_joinability_assertions() {
  for (unsigned which = 0; which != 6; ++which) {
    std::array<int, 2> descriptors;
    if (pipe(descriptors.data()) != 0) {
      return false;
    }
    std::cout.flush();
    std::cerr.flush();
    const pid_t child = fork();
    if (child == -1) {
      close(descriptors[0]);
      close(descriptors[1]);
      return false;
    }
    if (child == 0) {
      close(descriptors[0]);
      if (dup2(descriptors[1], STDERR_FILENO) == -1 ||
          std::signal(SIGABRT, joinability_assertion_abort) == SIG_ERR) {
        _exit(91);
      }
      close(descriptors[1]);
      alarm(5);
      try {
        violate_restricted_joinability_contract(which);
      } catch (...) {
        _exit(92);
      }
      _exit(93);
    }
    close(descriptors[1]);
    std::string diagnostic;
    std::array<char, 512> buffer;
    bool read_ok = true;
    for (;;) {
      const ssize_t count =
        read(descriptors[0], buffer.data(), buffer.size());
      if (count > 0) {
        diagnostic.append(buffer.data(), static_cast<size_t>(count));
      } else if (count == 0) {
        break;
      } else if (errno != EINTR) {
        read_ok = false;
        break;
      }
    }
    close(descriptors[0]);
    int status = 0;
    pid_t waited;
    do {
      waited = waitpid(child, &status, 0);
    } while (waited == -1 && errno == EINTR);
    const char* expected =
      which == 0   ? "!check_empty_arg(*this)"
      : which == 1 ? "!check_empty_arg(x)"
      : which < 4  ? "Parma_Polyhedra_Library::infinity_sign(*this) == 0"
                   : "Parma_Polyhedra_Library::infinity_sign(x) == 0";
    const bool good = read_ok && waited == child && WIFEXITED(status) &&
                      WEXITSTATUS(status) == 78 &&
                      diagnostic.find(expected) != std::string::npos;
    nout << "restricted joinability assertion: case=" << which
         << "; checked=" << good << '\n';
    if (!good) {
      nout << diagnostic;
      return false;
    }
  }
  return true;
}

#endif // !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))

/*!
  \brief Check restricted interval joinability guards reject invalid inputs.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000713
*/
bool
restricted_joinability_debug_guards_reject_each_precondition_violation() {
#if !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))
  return restricted_joinability_assertions();
#else
  nout << "restricted joinability assertion subprocesses require library "
          "assertions and POSIX.\n";
  return true;
#endif // !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))
}

} // namespace

BEGIN_MAIN
DO_TEST(disjoint_interval_construction_respects_endpoint_policy);
DO_TEST(bounded_integer_complement_tries_opposite_side_at_minimum);
DO_TEST(floating_complement_uses_adjacent_representable_endpoint);
DO_TEST(intersection_status_matches_actual_rounded_result);
DO_TEST(box_mutations_preserve_lazy_emptiness_cache);
DO_TEST(box_construction_respects_custom_per_element_info);
DO_TEST(multivariate_constraint_relations_match_polyhedral_oracle);
DO_TEST(fractional_congruence_relations_respect_open_lattice_endpoint);
DO_TEST(extended_integer_complement_keeps_infinity_singleton);
DO_TEST(interval_lower_extensions);
DO_TEST(interval_upper_extensions);
DO_TEST(interval_threshold_bracketing);
DO_TEST(interval_strict_containment);
DO_TEST(interval_touching_disjointness);
DO_TEST(interval_existential_cutoffs);
DO_TEST(interval_universal_cutoffs);
DO_TEST(interval_quantified_equalities);
DO_TEST(interval_quantifier_empty_sets);
DO_TEST(interval_unbounded_quantifiers);
DO_TEST(private_open_infinity_policy);
DO_TEST(private_closed_infinity_policy);
DO_TEST(infinite_product_positive_factors);
DO_TEST(infinite_product_negative_factors);
DO_TEST(infinite_product_mixed_factors);
DO_TEST(infinite_product_zero_only);
DO_TEST(infinite_product_zero_endpoint);
DO_TEST(infinite_product_sign_pairs);
DO_TEST(infinite_quotient_positive_divisors);
DO_TEST(infinite_quotient_negative_divisors);
DO_TEST(infinite_quotient_mixed_divisors);
DO_TEST(infinite_quotient_sign_pairs);
DO_TEST(interval_arithmetic_empty_and_zero);
DO_TEST(finite_quotient_infinite_divisor);
DO_TEST(finite_quotient_open_zero_endpoint);
DO_TEST(finite_quotient_across_zero);
DO_TEST(box_metric_incompatible_dimensions);
DO_TEST(box_metric_zero_dimensional_universes);
DO_TEST(box_metric_zero_dimensional_empty_sets);
DO_TEST(box_metric_zero_dimensional_empty_and_universe);
DO_TEST(box_metric_positive_dimensional_empty_sets);
DO_TEST(box_metric_positive_dimensional_empty_and_bounded);
DO_TEST(box_metric_matching_lower_half_lines);
DO_TEST(box_metric_matching_upper_half_lines);
DO_TEST(box_metric_mismatched_lower_infinity);
DO_TEST(box_metric_mismatched_upper_infinity);
DO_TEST(box_metric_opposing_half_lines);
DO_TEST(box_metric_pythagorean_endpoint_differences);
DO_TEST(box_metric_dyadic_three_coordinate_differences);
DO_TEST(box_metric_equal_numerical_open_and_closed_bounds);
DO_TEST(box_metric_common_free_coordinate);
DO_TEST(box_metric_irrational_euclidean_bracketing);
DO_TEST(translated_universal_already_below_cutoff);
DO_TEST(translated_universal_already_above_cutoff);
DO_TEST(translated_universal_nonstrict_touching_cutoff);
DO_TEST(translated_universal_strict_touching_cutoff);
DO_TEST(complement_rational_translated_endpoints);
DO_TEST(complement_rational_singletons);
DO_TEST(complement_rational_right_half_lines);
DO_TEST(complement_empty_universe_histories);
DO_TEST(complement_closed_rational_left_cutoffs);
DO_TEST(complement_closed_rational_right_cutoffs);
DO_TEST(complement_integer_left_fractional_cuts);
DO_TEST(complement_integer_right_fractional_cuts);
DO_TEST(complement_native_integer_range_fallbacks);
DO_TEST(complement_native_integer_fractional_cuts);
DO_TEST(complement_native_integer_out_of_range_contexts);
DO_TEST(complement_native_integer_domain_covering_context);
DO_TEST(complement_native_closed_dyadic_left);
DO_TEST(complement_native_closed_dyadic_right);
DO_TEST(complement_native_open_dyadic_cutoffs);
DO_TEST(complement_native_fractional_left_neighbors);
DO_TEST(complement_native_fractional_right_neighbors);
DO_TEST(complement_native_finite_range_overflows);
DO_TEST(complement_native_actual_infinity_points);
DO_TEST(checked_integer_minus_infinity_singleton);
DO_TEST(checked_integer_plus_infinity_singleton);
DO_TEST(complement_checked_integer_finite_extremes);
DO_TEST(zero_endpoint_product_openness);
DO_TEST(zero_numerator_infinite_divisor_openness);
DO_TEST(rational_ray_negation_histories);
DO_TEST(signed_ray_subtraction);
DO_TEST(attained_and_unattained_ray_addition);
DO_TEST(cross_policy_infinite_cut_difference);
DO_TEST(finite_and_unbounded_equality_order);
DO_TEST(held_closed_checked_integer_infinity_singleton_complements);
DO_TEST(selected_product_retains_attained_lower_endpoint);
DO_TEST(selected_product_retains_attained_upper_endpoint);
DO_TEST(selected_product_retains_open_lower_endpoint);
DO_TEST(selected_product_retains_open_upper_endpoint);
DO_TEST(selected_product_retains_upper_unbounded_endpoint);
DO_TEST(selected_product_retains_lower_unbounded_endpoint);
DO_TEST(constraint_relation_tokens_and_factories);
DO_TEST(rational_real_upper_constraint_conversion);
DO_TEST(rational_real_lower_constraint_conversion);
DO_TEST(rational_real_equality_constraint_conversion);
DO_TEST(rational_real_constant_constraint_conversion);
DO_TEST(rational_integer_upper_constraint_conversion);
DO_TEST(rational_integer_lower_constraint_conversion);
DO_TEST(rational_integer_equality_constraint_conversion);
DO_TEST(rational_integer_constant_constraint_conversion);
DO_TEST(constraint_value_storage_snapshot_history);
DO_TEST(constraint_borrowed_storage_rebind_history);
DO_TEST(constraint_borrowed_views_and_interval_snapshots);
DO_TEST(constraint_unconstrained_reset_history);
DO_TEST(constraint_owned_cross_type_assignment);
DO_TEST(interval_text_integral_singletons);
DO_TEST(interval_text_fractional_singletons);
DO_TEST(interval_text_decimal_singletons);
DO_TEST(interval_text_rejects_malformed_finite);
DO_TEST(interval_human_finite_endpoint_matrix);
DO_TEST(interval_human_empty_representations);
DO_TEST(interval_human_whitespace_and_suffix);
DO_TEST(interval_human_sequential_histories);
DO_TEST(interval_human_truncated_recovery);
DO_TEST(interval_human_bad_opening_recovery);
DO_TEST(interval_human_bad_separator_recovery);
DO_TEST(interval_human_bad_closing_recovery);
DO_TEST(interval_machine_bad_labels);
DO_TEST(interval_machine_bad_lower_payload);
DO_TEST(interval_machine_bad_upper_payload);
DO_TEST(interval_machine_sequential_reuse);
DO_TEST(native_constraint_default_zero_storage);
DO_TEST(native_constraint_owned_copy_isolation);
DO_TEST(human_interval_infinite_bounds_keep_literal_real_ray_membership);
DO_TEST(native_fraction_interval_input_has_adjacent_outward_binary_bounds);
DO_TEST(native_finite_decimal_overflow_has_literal_open_ray_enclosures);
DO_TEST(native_finite_decimal_underflow_has_literal_subnormal_enclosures);
DO_TEST(unconstrained_extension_uses_requested_side);
DO_TEST(direct_empty_interval_integer_membership);
DO_TEST(direct_empty_interval_integer_filter);
DO_TEST(direct_empty_interval_topological_closure);
DO_TEST(direct_integral_endpoint_integer_hulls);
DO_TEST(direct_fractional_endpoint_integer_hulls);
DO_TEST(direct_empty_integer_fibers);
DO_TEST(direct_unbounded_integer_hulls);
DO_TEST(direct_closed_interval_closure_preserves_bounds);
DO_TEST(extended_interval_containment_and_disjointness_match_literal_sets);
DO_TEST(existential_disequality_distinguishes_singleton_witnesses);
DO_TEST(universal_strict_less_matches_infimum_attainment);
DO_TEST(universal_weak_less_matches_infimum_attainment);
DO_TEST(universal_strict_greater_matches_supremum_attainment);
DO_TEST(universal_weak_greater_matches_supremum_attainment);
DO_TEST(universal_equality_requires_a_singleton_witness_set);
DO_TEST(assignment_preserves_open_and_closed_infinite_endpoints);
DO_TEST(extended_interval_hulls_match_endpoint_and_cell_unions);
DO_TEST(extended_interval_intersections_match_endpoint_and_cell_meets);
DO_TEST(extended_interval_differences_match_hulls_of_literal_set_differences);
DO_TEST(existential_strict_less_matches_supremum_attainment);
DO_TEST(existential_weak_less_matches_supremum_attainment);
DO_TEST(existential_strict_greater_matches_infimum_attainment);
DO_TEST(existential_weak_greater_matches_infimum_attainment);
DO_TEST(existential_equality_matches_set_intersection);
DO_TEST(universal_disequality_matches_hulls_of_set_differences);
DO_TEST(restricted_finite_joinability_matches_gap_free_endpoint_unions);
DO_TEST(restricted_unbounded_joinability_matches_gap_free_endpoint_unions);
DO_TEST(
  restricted_geometric_joinability_is_not_an_endpoint_conversion_certificate);
DO_TEST(
  restricted_joinability_debug_guards_reject_each_precondition_violation);
END_MAIN

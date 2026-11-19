/* Test Octagonal_Shape::export_interval_constraints().
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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

#include "checked_test_conversions.hh"
#include "ppl_test.hh"
#include <cfenv>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace Parma_Polyhedra_Library {

struct Octagonal_Shape_Status_Test_Access {
  /*!
    @verifies PPL-SPEC-001240
  */
  template <typename T>
  static void
  tiny_unaries(Octagonal_Shape<T>& value, const T& tiny) {
    assign_r(value.matrix[0][1], tiny, ROUND_NOT_NEEDED);
    assign_r(value.matrix[1][0], tiny, ROUND_NOT_NEEDED);
  }
};
} // namespace Parma_Polyhedra_Library

namespace {

/*!
  @verifies PPL-SPEC-001240
*/
using Q = mpq_class;

/*!
  @verifies PPL-SPEC-001240
*/
struct Endpoint {
  std::optional<Q> lower, upper;
};

/*!
  @verifies PPL-SPEC-001240
*/
template <typename T>
class Destination {
public:
  /* @verifies PPL-SPEC-001240 */
  struct Call {
    dimension_type coordinate;
    bool lower;
    Q value;
  };

  std::vector<Endpoint> intervals;
  std::vector<Call> calls;
  bool empty = false;
  unsigned empty_notifications = 0;
  unsigned empty_at = 0;
  // The requested failure occurs after the actual conjunction is recorded.
  unsigned throw_at = 0;
  bool allocation_exception = false;

  /*!
    @verifies PPL-SPEC-001240
  */
  explicit Destination(dimension_type n) : intervals(n) {
  }

  /*!
    @verifies PPL-SPEC-001240
  */
  dimension_type
  space_dimension() const {
    return intervals.size();
  }

  /*!
    @verifies PPL-SPEC-001240
  */
  void
  set_empty() {
    empty = true;
    ++empty_notifications;
  }

  /*!
    @verifies PPL-SPEC-001240
  */
  bool restrict(dimension_type i, const T& native, bool lower) {
    if (i >= intervals.size()) {
      throw std::logic_error("Bad coordinate");
    }
    if constexpr (std::is_floating_point_v<T>) {
      if (!std::isfinite(native)) {
        throw std::logic_error("Nonfinite callback");
      }
    }
    Q bound;
    assign_r(bound, native, ROUND_NOT_NEEDED);
    calls.push_back({i, lower, bound});
    auto& interval = intervals[i];
    auto& endpoint = lower ? interval.lower : interval.upper;
    if (!endpoint || (lower ? bound > *endpoint : bound < *endpoint)) {
      endpoint = bound;
    }
    if (interval.lower && interval.upper &&
        *interval.lower > *interval.upper) {
      empty = true;
    }
    if (empty && !empty_at) {
      empty_at = PPL_Test::checked_integer_cast<unsigned>(calls.size());
    }
    if (throw_at && calls.size() == throw_at) {
      if (allocation_exception) {
        throw std::bad_alloc();
      }
      throw std::runtime_error("Destination callback");
    }
    return !empty;
  }

  /*!
    @verifies PPL-SPEC-001240
  */
  bool
  restrict_lower(dimension_type i, const T& b) {
    return restrict(i, b, true);
  }

  /*!
    @verifies PPL-SPEC-001240
  */
  bool
  restrict_upper(dimension_type i, const T& b) {
    return restrict(i, b, false);
  }

  /*!
    @verifies PPL-SPEC-001240
  */
  template <typename Other>
  bool
  restrict_lower(dimension_type, const Other&) = delete;
  /*!
    @verifies PPL-SPEC-001240
  */
  template <typename Other>
  bool
  restrict_upper(dimension_type, const Other&) = delete;
};

/*!
  @verifies PPL-SPEC-001240
*/
template <typename T>
std::string
record(const Octagonal_Shape<T>& source) {
  std::ostringstream out;
  source.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001240
*/
bool
endpoint(const Endpoint& actual, std::optional<Q> lower,
         std::optional<Q> upper) {
  return actual.lower == lower && actual.upper == upper;
}

/*!
  @verifies PPL-SPEC-001240
*/
template <typename T>
bool
unsigned_profile() {
  const Variable x(0);
  for (int weight : {0, 1, 2, 3, 4, 5}) {
    Octagonal_Shape<T> source(1);
    source.add_constraint(2 * x >= -weight);
    source.add_constraint(x <= 2);
    Destination<T> dest(2);
    dest.intervals[1] = {Q(3), Q(4)};
    source.export_interval_constraints(dest);
    if (!source.OK() || dest.empty || dest.empty_notifications ||
        !endpoint(dest.intervals[1], Q(3), Q(4)) ||
        !endpoint(dest.intervals[0],
                  weight == 0 ? std::optional<Q>(0) : std::nullopt, Q(2))) {
      return false;
    }
    for (const auto& call : dest.calls) {
      if (call.coordinate != 0 ||
          (call.lower && (weight != 0 || call.value != 0))) {
        return false;
      }
    }
    // Every source point lies above its mathematical lower endpoint and
    // satisfies the exported upper side; in particular zero must remain.
    if (dest.intervals[0].lower && *dest.intervals[0].lower > 0) {
      return false;
    }
    Destination<T> already_empty(1);
    already_empty.intervals[0].lower = 3;
    source.export_interval_constraints(already_empty);
    if (!already_empty.empty || !already_empty.empty_at ||
        already_empty.calls.size() != already_empty.empty_at) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001240 */
bool
unsigned_negative_lower_bounds() {
  return unsigned_profile<unsigned char>() &&
         unsigned_profile<unsigned short>() &&
         unsigned_profile<unsigned int>() &&
         unsigned_profile<unsigned long>() &&
         unsigned_profile<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-001240
*/
template <typename T>
bool
exact_small_hull() {
  const Variable x(0), y(1);
  Octagonal_Shape<T> source(2);
  source.add_constraint(x >= -1);
  source.add_constraint(x - y <= 1);
  source.add_constraint(y >= 0);
  source.add_constraint(y <= 1);
  Destination<T> dest(3);
  dest.intervals[0].lower = 0;
  dest.intervals[2] = {Q(2), Q(3)};
  // Independently: 0<=y<=1, -1<=x<=y+1, hence the unary hull
  // is [-1,2]x[0,1]. Intersecting x>=0 retains [0,2]x[0,1].
  source.export_interval_constraints(dest);
  if (!source.OK() || dest.empty ||
      !endpoint(dest.intervals[0], Q(0), Q(2)) ||
      !endpoint(dest.intervals[1], Q(0), Q(1)) ||
      !endpoint(dest.intervals[2], Q(2), Q(3))) {
    return false;
  }
  C_Polyhedron expected(2);
  expected.add_constraint(x >= -1);
  expected.add_constraint(x - y <= 1);
  expected.add_constraint(y >= 0);
  expected.add_constraint(y <= 1);
  if (C_Polyhedron(source.constraints()) != expected) {
    return false;
  }
  Destination<T> repeated(2);
  source.export_interval_constraints(repeated);
  return source.OK() && C_Polyhedron(source.constraints()) == expected &&
         endpoint(repeated.intervals[0], Q(-1), Q(2)) &&
         endpoint(repeated.intervals[1], Q(0), Q(1));
}

/*! @verifies PPL-SPEC-001240 */
bool
correlated_sources_and_destination_intersections() {
  return exact_small_hull<mpq_class>() && exact_small_hull<mpz_class>() &&
         exact_small_hull<std::int8_t>() &&
         exact_small_hull<std::int16_t>() &&
         exact_small_hull<std::int32_t>() && exact_small_hull<std::int64_t>();
}

/*!
  @verifies PPL-SPEC-001240
*/
template <typename T>
bool
odd_halves() {
  const Variable x(0);
  for (int lower : {-3, -1, 0, 1, 3}) {
    Octagonal_Shape<T> source(1);
    source.add_constraint(2 * x >= lower);
    source.add_constraint(2 * x <= 5);
    Destination<T> dest(1);
    source.export_interval_constraints(dest);
    Q expected_lower = std::numeric_limits<T>::is_integer
                         ? Q(lower >= 0 ? lower / 2 : (lower - 1) / 2)
                         : Q(lower, 2);
    expected_lower.canonicalize();
    const Q expected_upper =
      std::numeric_limits<T>::is_integer ? Q(3) : Q(5, 2);
    if (!source.OK() || dest.empty ||
        !endpoint(dest.intervals[0], expected_lower, expected_upper)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001240 */
bool
signed_and_rational_directed_halves() {
  return odd_halves<mpq_class>() && odd_halves<mpz_class>() &&
         odd_halves<std::int8_t>() && odd_halves<std::int16_t>() &&
         odd_halves<std::int32_t>() && odd_halves<std::int64_t>();
}

/*! @verifies PPL-SPEC-001240 */
bool
dimensions_empty_universe_and_callback_failures() {
  const Variable x(0), y(1);
  using Shape = Octagonal_Shape<mpq_class>;
  for (unsigned n : {0U, 2U}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      Shape source(n, kind);
      Destination<mpq_class> dest(n + 1);
      source.export_interval_constraints(dest);
      if (!source.OK() || source.space_dimension() != n ||
          source.is_empty() != (kind == EMPTY) || !dest.calls.empty() ||
          dest.empty != (kind == EMPTY) ||
          bool(dest.empty_notifications) != (kind == EMPTY)) {
        return false;
      }
    }
  }
  Shape lazy(2);
  lazy.add_constraint(x >= 1);
  lazy.add_constraint(x <= 0);
  Destination<mpq_class> emptied(3);
  lazy.export_interval_constraints(emptied);
  if (!lazy.OK() || !emptied.empty || !emptied.empty_notifications ||
      !emptied.calls.empty()) {
    return false;
  }
  for (auto kind : {EMPTY, UNIVERSE}) {
    Shape source(2, kind);
    const auto before = record(source);
    Destination<mpq_class> small(1);
    try {
      source.export_interval_constraints(small);
      return false;
    } catch (const std::invalid_argument&) {
    }
    if (record(source) != before || !small.calls.empty() ||
        small.empty_notifications) {
      return false;
    }
  }
  Shape source(2);
  source.add_constraint(x >= -1);
  source.add_constraint(x <= 1);
  source.add_constraint(y >= -1);
  source.add_constraint(y <= 1);
  for (bool reject_lower : {false, true}) {
    Destination<mpq_class> dest(2);
    if (reject_lower) {
      dest.intervals[1].upper = -2;
    } else {
      dest.intervals[1].lower = 2;
    }
    source.export_interval_constraints(dest);
    if (!dest.empty || !dest.empty_at || dest.calls.size() != dest.empty_at ||
        !source.OK()) {
      return false;
    }
  }
  Destination<mpq_class> baseline(2);
  source.export_interval_constraints(baseline);
  if (baseline.calls.empty()) {
    return false;
  }
  for (unsigned position = 1; position <= baseline.calls.size(); ++position) {
    for (bool allocation : {false, true}) {
      Destination<mpq_class> dest(2);
      dest.throw_at = position;
      dest.allocation_exception = allocation;
      bool caught = false;
      try {
        source.export_interval_constraints(dest);
      } catch (const std::bad_alloc&) {
        caught = allocation;
      } catch (const std::runtime_error&) {
        caught = !allocation;
      }
      if (!caught || dest.calls.size() != position || !source.OK()) {
        return false;
      }
      Destination<mpq_class> reused(2);
      source.export_interval_constraints(reused);
      if (reused.empty || !endpoint(reused.intervals[0], Q(-1), Q(1))) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001240
*/
template <typename T>
bool
native_halving_boundary() {
  T tiny = std::numeric_limits<T>::denorm_min();
  if (tiny == 0) {
    tiny = std::numeric_limits<T>::min();
  }
  Octagonal_Shape<T> source(1);
  Parma_Polyhedra_Library::Octagonal_Shape_Status_Test_Access::tiny_unaries(
    source, tiny);
  Destination<T> dest(1);
  const int incoming = std::fegetround();
  source.export_interval_constraints(dest);
  Q exact_tiny;
  assign_r(exact_tiny, tiny, ROUND_NOT_NEEDED);
  return source.OK() && std::fegetround() == incoming && !dest.empty &&
         dest.intervals[0].lower && dest.intervals[0].upper &&
         *dest.intervals[0].lower <= -exact_tiny / 2 &&
         *dest.intervals[0].upper >= exact_tiny / 2 &&
         *dest.intervals[0].lower == -exact_tiny &&
         *dest.intervals[0].upper == exact_tiny;
}

/*! @verifies PPL-SPEC-001240 */
bool
supported_native_floating_boundaries() {
#if PPL_SUPPORTED_FLOAT
  if (!odd_halves<float>() || !exact_small_hull<float>() ||
      !native_halving_boundary<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!odd_halves<double>() || !exact_small_hull<double>() ||
      !native_halving_boundary<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!odd_halves<long double>() || !exact_small_hull<long double>() ||
      !native_halving_boundary<long double>()) {
    return false;
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-001240
*/
template <typename T>
bool
protocol_boundaries() {
  const Variable x(0);
  for (unsigned dimension : {0U, 2U}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      Octagonal_Shape<T> source(dimension, kind);
      Destination<T> dest(dimension + 1);
      dest.intervals[dimension] = {Q(2), Q(3)};
      source.export_interval_constraints(dest);
      if (!source.OK() || source.space_dimension() != dimension ||
          source.is_empty() != (kind == EMPTY) || !dest.calls.empty() ||
          dest.empty != (kind == EMPTY) ||
          bool(dest.empty_notifications) != (kind == EMPTY) ||
          !endpoint(dest.intervals[dimension], Q(2), Q(3))) {
        return false;
      }
    }
  }
  for (auto kind : {EMPTY, UNIVERSE}) {
    Octagonal_Shape<T> source(2, kind);
    if (kind == UNIVERSE) {
      source.add_constraint(x <= 0);
    }
    // For the nonempty case this includes a cold cache: dimension rejection
    // must precede normalization as well as every destination callback.
    const auto before = record(source);
    Destination<T> small(1);
    bool rejected = false;
    try {
      source.export_interval_constraints(small);
    } catch (const std::invalid_argument&) {
      rejected = true;
    }
    if (!rejected || record(source) != before || !small.calls.empty() ||
        small.empty_notifications || small.empty) {
      return false;
    }
  }
  for (bool lower : {false, true}) {
    Octagonal_Shape<T> one_sided(2);
    if (lower) {
      one_sided.add_constraint(x >= 0);
    } else {
      one_sided.add_constraint(x <= 0);
    }
    Destination<T> dest(2);
    one_sided.export_interval_constraints(dest);
    if (!one_sided.OK() || dest.empty ||
        !endpoint(dest.intervals[0],
                  lower ? std::optional<Q>(0) : std::nullopt,
                  lower ? std::nullopt : std::optional<Q>(0)) ||
        !endpoint(dest.intervals[1], std::nullopt, std::nullopt)) {
      return false;
    }
  }
  Octagonal_Shape<T> singleton_axis(2);
  singleton_axis.add_constraint(x == 0);
  for (bool reject_lower : {false, true}) {
    Destination<T> dest(2);
    if (reject_lower) {
      dest.intervals[0].upper = -1;
    } else {
      dest.intervals[0].lower = 1;
    }
    singleton_axis.export_interval_constraints(dest);
    if (!singleton_axis.OK() || !dest.empty || !dest.empty_at ||
        dest.calls.size() != dest.empty_at) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001240 Checks dimension rejection, explicit emptiness,
 * zero dimension, free and one-sided axes, and stopping after the first
 * conjunction that empties the destination for every assessed scalar type. */
bool
generic_protocol_boundaries() {
  return protocol_boundaries<unsigned char>() &&
         protocol_boundaries<unsigned short>() &&
         protocol_boundaries<unsigned int>() &&
         protocol_boundaries<unsigned long>() &&
         protocol_boundaries<unsigned long long>() &&
         protocol_boundaries<std::int8_t>() &&
         protocol_boundaries<std::int16_t>() &&
         protocol_boundaries<std::int32_t>() &&
         protocol_boundaries<std::int64_t>() &&
         protocol_boundaries<mpq_class>() && protocol_boundaries<mpz_class>()
#if PPL_SUPPORTED_FLOAT
         && protocol_boundaries<float>()
#endif
#if PPL_SUPPORTED_DOUBLE
         && protocol_boundaries<double>()
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
         && protocol_boundaries<long double>()
#endif
    ;
}

} // namespace

BEGIN_MAIN
DO_TEST(generic_protocol_boundaries);
DO_TEST(unsigned_negative_lower_bounds);
DO_TEST(correlated_sources_and_destination_intersections);
DO_TEST(signed_and_rational_directed_halves);
DO_TEST(dimensions_empty_universe_and_callback_failures);
DO_TEST(supported_native_floating_boundaries);
END_MAIN

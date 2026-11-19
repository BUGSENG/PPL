/* Internal interval boundary normalization, transforms and cut extrema.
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

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl-config.h"
#include "Rational_Interval.hh"
#include "Integer_Interval.hh"
#include "Checked_Number_inlines.hh"
#include "checked_numeric_limits.hh"
#include "Interval_inlines.hh"
#include "intervalboundaryupdateoracle.hh"
#include <cfenv>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <iostream>
using namespace Parma_Polyhedra_Library;
namespace NB = Parma_Polyhedra_Library::Boundary_NS;

namespace {

using namespace Interval_Boundary_Update_Oracle;
/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
using M = Info<true, true, false>;
/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
using C = Info<true, false, false>;
/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
using E = Info<false, true, true>;
/*!
  \brief Exact scalar carrier for outward boundary update controls.
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
using ME = Info<true, true, true>;
/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
using Q = Checked_Number<mpq_class, Extended_Number_Policy>;

/*!
  @verifies PPL-SPEC-001082
*/
struct Relation_Row {
  Result input;
  bool strict;
};

/*! @verifies PPL-SPEC-001082 */
bool
normalized_numerical_results() {
  const Relation_Row lower[] = {{V_EQ, false}, {V_GE, false}, {V_GT, true}};
  const Relation_Row upper[] = {{V_EQ, false}, {V_LE, false}, {V_LT, true}};
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool existing : {false, true}) {
      for (bool open : {false, true}) {
        const Relation_Row* rows = side == NB::LOWER ? lower : upper;
        for (unsigned i = 0; i != 3; ++i) {
          mpq_class value = 1;
          M info;
          initialize_target(value, info, side);
          info.set_boundary_property(side, NB::OPEN, existing);
          M expected = info;
          expected.set_boundary_property(side, NB::OPEN,
                                         existing || open || rows[i].strict);
          const std::string payload = scalar_record(value);
          const Result result =
            NB::adjust_boundary(side, value, info, open, rows[i].input);
          const Result wanted = rows[i].input;
          if (result != wanted || scalar_record(value) != payload ||
              flags(info) != flags(expected)) {
            return false;
          }
        }
        {
          int value = side == NB::LOWER ? std::numeric_limits<int>::max()
                                        : std::numeric_limits<int>::min();
          const int payload = value;
          M info;
          initialize_target(value, info, side);
          value = payload;
          info.set_boundary_property(side, NB::OPEN, existing);
          M expected = info;
          expected.set_boundary_property(side, NB::OPEN, true);
          const Result overflow = side == NB::LOWER ? V_GT_SUP : V_LT_INF;
          const Result wanted = side == NB::LOWER ? V_GT : V_LT;
          if (NB::adjust_boundary(side, value, info, open, overflow) !=
                wanted ||
              value != payload || flags(info) != flags(expected)) {
            return false;
          }
        }
        for (unsigned kind = 0; kind != 3; ++kind) {
          for (bool unrepresentable : {false, true}) {
            const bool strict = kind == 2;
            mpq_class value = 42;
            M info;
            initialize_target(value, info, side);
            info.set_boundary_property(side, NB::OPEN, existing);
            M expected = info;
            expected.set_boundary_property(side, NB::SPECIAL, true);
            expected.set_boundary_property(side, NB::OPEN,
                                           existing || open || strict);
            Result input =
              side == NB::LOWER
                ? (strict ? V_GT_MINUS_INFINITY : V_EQ_MINUS_INFINITY)
                : (strict ? V_LT_PLUS_INFINITY : V_EQ_PLUS_INFINITY);
            if (kind == 1) {
              input = static_cast<Result>(
                (side == NB::LOWER ? unsigned(V_GE) : unsigned(V_LE)) |
                (side == NB::LOWER ? unsigned(VC_MINUS_INFINITY)
                                   : unsigned(VC_PLUS_INFINITY)));
            }
            if (unrepresentable) {
              input = input | V_UNREPRESENTABLE;
            }
            const std::string payload = scalar_record(value);
            if (NB::adjust_boundary(side, value, info, open, input) != V_EQ ||
                scalar_record(value) != payload ||
                flags(info) != flags(expected)) {
              return false;
            }
          }
        }
        for (bool reverse : {false, true}) {
          for (unsigned kind = 0; kind != 3; ++kind) {
            if (reverse && kind != 0) {
              continue;
            }
            const bool strict = kind == 2;
            Q value;
            E info;
            initialize_target(value, info, side);
            const int sign =
              (side == NB::LOWER ? -1 : 1) * (reverse ? -1 : 1);
            if (sign < 0) {
              assign_r(value, MINUS_INFINITY, ROUND_NOT_NEEDED);
            } else {
              assign_r(value, PLUS_INFINITY, ROUND_NOT_NEEDED);
            }
            info.set_boundary_property(side, NB::OPEN, existing);
            E expected = info;
            expected.set_boundary_property(side, NB::OPEN,
                                           existing || open || strict);
            const Result input =
              kind == 1
                ? static_cast<Result>(
                    (side == NB::LOWER ? unsigned(V_GE) : unsigned(V_LE)) |
                    (side == NB::LOWER ? unsigned(VC_MINUS_INFINITY)
                                       : unsigned(VC_PLUS_INFINITY)))
                : (sign < 0
                     ? (strict ? V_GT_MINUS_INFINITY : V_EQ_MINUS_INFINITY)
                     : (strict ? V_LT_PLUS_INFINITY : V_EQ_PLUS_INFINITY));
            const std::string payload = scalar_record(value);
            if (NB::adjust_boundary(side, value, info, open, input) !=
                  input ||
                scalar_record(value) != payload ||
                flags(info) != flags(expected)) {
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
  @verifies PPL-SPEC-001082
*/
template <typename T>
bool
native_weak_overflow() {
  const T maximum = std::numeric_limits<T>::max();
  for (auto side : {NB::LOWER, NB::UPPER}) {
    T value;
    const Result result = side == NB::LOWER
                            ? sub_assign_r(value, -maximum, T(1), ROUND_DOWN)
                            : add_assign_r(value, maximum, T(1), ROUND_UP);
    const Result expected = static_cast<Result>(
      (side == NB::LOWER ? unsigned(V_GE) : unsigned(V_LE)) |
      (side == NB::LOWER ? unsigned(VC_MINUS_INFINITY)
                         : unsigned(VC_PLUS_INFINITY)));
    E info;
    info.clear();
    const auto before = flags(info);
    if (result != expected ||
        NB::adjust_boundary(side, value, info, false, result) != expected ||
        flags(info) != before || !std::isinf(value)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001082 Checks weak natural infinities produced by
    genuine native overflow without changing the floating environment. */
bool
weak_overflow_normalization() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  if (std::fesetround(FE_UPWARD) != 0) {
    std::fesetenv(&saved);
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  okay = native_weak_overflow<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = native_weak_overflow<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = native_weak_overflow<long double>() && okay;
#endif
  okay = std::fegetround() == FE_UPWARD && okay;
  okay = std::fesetenv(&saved) == 0 && okay;
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <typename To, typename TI, typename From, typename FI>
bool
assignment_case(const Boundary<From, FI>& source, bool shrink) {
  To output;
  TI info;
  initialize_target(output, info, source.side);
  const TI entry = info;
  const Cut expected = requested(source.cut, source.side, shrink);
  if (!can_encode<To, TI>(expected, source.side)) {
    return true;
  }
  const std::string value = scalar_record(source.value),
                    information = flags(source.info);
  const Result r = NB::assign(source.side, output, info, source.side,
                              source.value, source.info, shrink);
  const Cut actual = observe(source.side, output, info);
  if (!encloses(actual, expected, source.side) ||
      (exact_cut<To, TI>(expected, source.side) &&
       compare(actual, expected) != 0) ||
      !unrelated(info, entry, source.side) ||
      scalar_record(source.value) != value ||
      flags(source.info) != information) {
    return false;
  }
  return r != V_NAN && finite_result_holds(r, actual, expected);
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <typename To, typename TI, typename From, typename FI>
bool
assignment_profiles() {
  for (const auto& source : finite_cases<From, FI>()) {
    for (bool shrink : {false, true}) {
      if (!assignment_case<To, TI>(source, shrink)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001082
    @verifies PPL-SPEC-001083 */
bool
outward_assignment_and_infinity_encoding() {
  if (!assignment_profiles<mpq_class, M, mpq_class, M>() ||
      !assignment_profiles<int, M, mpq_class, M>() ||
      !assignment_profiles<mpz_class, C, mpq_class, M>() ||
      !assignment_profiles<Q, E, mpq_class, M>() ||
      !assignment_profiles<mpq_class, M, int, M>()) {
    return false;
  }
  for (auto side : {NB::LOWER, NB::UPPER}) {
    const Cut ordinary{side == NB::LOWER ? -1 : 1, 0, open_rank(side)};
    if (!assignment_case<mpq_class, M>(make<mpq_class, M>(ordinary, side),
                                       false) ||
        !assignment_case<Q, E>(make<mpq_class, M>(ordinary, side), false)) {
      return false;
    }
    const Cut included{side == NB::LOWER ? -1 : 1, 0, 0};
    if (!assignment_case<mpq_class, ME>(make<mpq_class, ME>(included, side),
                                        false)) {
      return false;
    }
    for (int sign : {-1, 1}) {
      for (bool open : {false, true}) {
        const Cut numeric{sign, 0, open ? open_rank(side) : 0};
        if (!assignment_case<Q, E>(make<Q, E>(numeric, side), false)) {
          return false;
        }
        if (sign == (side == NB::LOWER ? -1 : 1) &&
            !assignment_case<mpq_class, ME>(make<Q, E>(numeric, side),
                                            false)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <typename To, typename TI, typename From, typename FI>
bool
transform_case(const Boundary<From, FI>& source, bool negation) {
  const auto side = opposite(source.side);
  const Cut expected =
    negation ? inverted(source.cut) : complemented(source.cut, side);
  if (!can_encode<To, TI>(expected, side)) {
    return true;
  }
  // The signed-infinity setters require an open infinity on its natural side.
  if (!negation && expected.infinity && expected.rank &&
      expected.infinity != (side == NB::LOWER ? -1 : 1)) {
    return true;
  }
  To output;
  TI info;
  initialize_target(output, info, side);
  const TI entry = info;
  const std::string value = scalar_record(source.value),
                    information = flags(source.info);
  Result r;
  if constexpr (std::is_same<typename Storage<To>::Type,
                             typename Storage<From>::Type>::value) {
    r = negation ? NB::neg_assign(side, output, info, source.side,
                                  source.value, source.info)
                 : NB::complement(side, output, info, source.side,
                                  source.value, source.info);
  } else {
    if (negation) {
      return false;
    }
    r = NB::complement(side, output, info, source.side, source.value,
                       source.info);
  }
  const Cut actual = observe(side, output, info);
  return r != V_NAN && finite_result_holds(r, actual, expected) &&
         encloses(actual, expected, side) &&
         (!exact_cut<To, TI>(expected, side) ||
          compare(actual, expected) == 0) &&
         unrelated(info, entry, side) &&
         scalar_record(source.value) == value &&
         flags(source.info) == information;
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <typename To, typename TI, typename From, typename FI>
bool
transform_profiles() {
  for (const auto& source : finite_cases<From, FI>()) {
    if (!transform_case<To, TI>(source, false)) {
      return false;
    }
    if constexpr (std::is_same<typename Storage<To>::Type,
                               typename Storage<From>::Type>::value) {
      if (!transform_case<To, TI>(source, true)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001082
    @verifies PPL-SPEC-001084 */
bool
complementary_and_additively_inverted_cuts() {
  if (!transform_profiles<mpq_class, M, mpq_class, M>() ||
      !transform_profiles<int, M, mpq_class, M>() ||
      !transform_profiles<mpz_class, C, mpq_class, M>() ||
      !transform_profiles<Q, E, mpq_class, M>()) {
    return false;
  }
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (int sign : {-1, 1}) {
      for (bool open : {false, true}) {
        const auto source =
          make<Q, E>(Cut{sign, 0, open ? open_rank(side) : 0}, side);
        if (!transform_case<Q, E>(source, false) ||
            !transform_case<Q, E>(source, true)) {
          return false;
        }
      }
    }
  }
  for (auto side : {NB::LOWER, NB::UPPER}) {
    const auto source = make<mpq_class, M>(
      Cut{side == NB::LOWER ? -1 : 1, 0, open_rank(side)}, side);
    if (!transform_case<mpq_class, M>(source, true)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001083
    @verifies PPL-SPEC-001084 */
bool
composed_properties_and_scalar_aliases() {
  for (auto side : {NB::LOWER, NB::UPPER}) {
    mpq_class source = 1;
    M from;
    from.clear();
    M target;
    target.clear();
    target.set_boundary_property(side, NB::OPEN, true);
    mpq_class to = 2;
    const M expected = target;
    if (NB::assign(side, to, target, side, source, from) != V_EQ || to != 1 ||
        flags(target) != flags(expected)) {
      return false;
    }
    target.set_boundary_property(side, NB::SPECIAL, true);
    const M retained = target;
    if (NB::assign(side, to, target, side, source, from) != V_EQ || to != 1 ||
        flags(target) != flags(retained)) {
      return false;
    }
    for (const auto& entry : finite_cases<mpq_class, M>()) {
      if (entry.side == side) {
        auto value = entry;
        const std::string saved = scalar_record(value.value);
        const M original = value.info;
        if (NB::assign(side, value.value, value.info, side, value.value,
                       value.info) != V_EQ ||
            scalar_record(value.value) != saved ||
            flags(value.info) != flags(original)) {
          return false;
        }
        for (bool negation : {false, true}) {
          value = entry;
          const auto destination = opposite(side);
          value.info.clear_boundary_properties(destination);
          const Cut wanted = negation ? inverted(entry.cut)
                                      : complemented(entry.cut, destination);
          const Result r =
            negation ? NB::neg_assign(destination, value.value, value.info,
                                      side, value.value, value.info)
                     : NB::complement(destination, value.value, value.info,
                                      side, value.value, value.info);
          if (r != V_EQ ||
              compare(observe(destination, value.value, value.info),
                      wanted) != 0 ||
              value.info.get_boundary_property(side, NB::OPEN) !=
                entry.info.get_boundary_property(side, NB::OPEN)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001085
*/
template <typename To, typename TI, typename From, typename FI>
bool
binary_extrema(const std::vector<Boundary<From, FI>>& values) {
  for (const auto& a : values) {
    for (const auto& b : values) {
      for (bool maximum : {false, true}) {
        const int order = compare(a.cut, b.cut);
        const auto& chosen = (maximum ? order > 0 : order < 0) ? a : b;
        if (!can_encode<To, TI>(chosen.cut, chosen.side)) {
          continue;
        }
        To output;
        TI info;
        initialize_target(output, info, chosen.side);
        const TI entry = info;
        const std::string av = scalar_record(a.value),
                          bv = scalar_record(b.value);
        const std::string ai = flags(a.info), bi = flags(b.info);
        const Result r =
          maximum ? NB::max_assign(chosen.side, output, info, a.side, a.value,
                                   a.info, b.side, b.value, b.info)
                  : NB::min_assign(chosen.side, output, info, a.side, a.value,
                                   a.info, b.side, b.value, b.info);
        const Cut actual = observe(chosen.side, output, info);
        if (r == V_NAN || !finite_result_holds(r, actual, chosen.cut) ||
            !encloses(actual, chosen.cut, chosen.side) ||
            (exact_cut<To, TI>(chosen.cut, chosen.side) &&
             compare(actual, chosen.cut) != 0) ||
            !unrelated(info, entry, chosen.side) ||
            scalar_record(a.value) != av || scalar_record(b.value) != bv ||
            flags(a.info) != ai || flags(b.info) != bi) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001083
    @verifies PPL-SPEC-001085 */
bool
independent_extrema_and_admitted_aliases() {
  const auto values = finite_cases<mpq_class, M>();
  if (!binary_extrema<int, M>(values)) {
    return false;
  }
  auto extended = finite_cases<Q, E>();
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (int sign : {-1, 1}) {
      for (bool open : {false, true}) {
        extended.push_back(
          make<Q, E>(Cut{sign, 0, open ? open_rank(side) : 0}, side));
      }
    }
  }
  if (!binary_extrema<Q, E>(extended)) {
    return false;
  }
  for (const auto& a : extended) {
    for (const auto& b : extended) {
      for (bool maximum : {false, true}) {
        const int order = compare(a.cut, b.cut);
        const bool wins = maximum ? order < 0 : order > 0;
        if (wins && a.side != b.side) {
          continue;
        }
        auto update = a;
        const E original = update.info;
        const auto& expected = wins ? b : a;
        const Result r = maximum
                           ? NB::max_assign(a.side, update.value, update.info,
                                            b.side, b.value, b.info)
                           : NB::min_assign(a.side, update.value, update.info,
                                            b.side, b.value, b.info);
        if (compare(observe(a.side, update.value, update.info),
                    expected.cut) != 0 ||
            !unrelated(update.info, original, a.side) ||
            (!wins && (r != V_EQ || flags(update.info) != flags(original)))) {
          return false;
        }
      }
    }
  }
  for (const auto& a : values) {
    for (const auto& b : values) {
      for (bool maximum : {false, true}) {
        const int order = compare(a.cut, b.cut);
        const auto& chosen = (maximum ? order > 0 : order < 0) ? a : b;
        mpq_class output;
        M info;
        initialize_target(output, info, chosen.side);
        const M entry = info;
        const Result r =
          maximum ? NB::max_assign(chosen.side, output, info, a.side, a.value,
                                   a.info, b.side, b.value, b.info)
                  : NB::min_assign(chosen.side, output, info, a.side, a.value,
                                   a.info, b.side, b.value, b.info);
        if (r != V_EQ ||
            compare(observe(chosen.side, output, info), chosen.cut) != 0 ||
            !unrelated(info, entry, chosen.side)) {
          return false;
        }
        const bool wins = maximum ? order < 0 : order > 0;
        if (wins && a.side != b.side) {
          continue;
        }
        auto update = a;
        const M old = update.info;
        const Result u = maximum
                           ? NB::max_assign(a.side, update.value, update.info,
                                            b.side, b.value, b.info)
                           : NB::min_assign(a.side, update.value, update.info,
                                            b.side, b.value, b.info);
        const auto& expected = wins ? b : a;
        if (u != V_EQ ||
            compare(observe(a.side, update.value, update.info),
                    expected.cut) != 0 ||
            !unrelated(update.info, old, a.side) ||
            (!wins && flags(update.info) != flags(old))) {
          return false;
        }
      }
    }
  }
  for (const auto& entry : values) {
    for (bool maximum : {false, true}) {
      auto self = entry;
      const M flags_before = self.info;
      const Result r = maximum
                         ? NB::max_assign(self.side, self.value, self.info,
                                          self.side, self.value, self.info)
                         : NB::min_assign(self.side, self.value, self.info,
                                          self.side, self.value, self.info);
      if (r != V_EQ ||
          compare(observe(self.side, self.value, self.info), entry.cut) !=
            0 ||
          flags(self.info) != flags(flags_before)) {
        return false;
      }
    }
  }
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool maximum : {false, true}) {
      mpq_class output = maximum ? 1 : 2, source = maximum ? 2 : 1;
      M shared;
      shared.clear();
      const Result r =
        maximum ? NB::max_assign(side, output, shared, side, source, shared)
                : NB::min_assign(side, output, shared, side, source, shared);
      if (r != V_EQ || output != source ||
          shared.get_boundary_property(side, NB::OPEN)) {
        return false;
      }
      shared.set_boundary_property(side, NB::OPEN, true);
      output = maximum ? 1 : 2;
      const Result b = maximum
                         ? NB::max_assign(side, output, shared, side, output,
                                          shared, side, source, shared)
                         : NB::min_assign(side, output, shared, side, output,
                                          shared, side, source, shared);
      if (b != V_EQ || output != source ||
          !shared.get_boundary_property(side, NB::OPEN)) {
        return false;
      }
    }
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <typename F>
bool
second_source_ties() {
  using Closed = Info<false, false, false>;
  const long long first = 1;
  const F second = 1;
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool maximum : {false, true}) {
      Closed target, info1, info2;
      target.clear();
      info1.clear();
      info2.clear();
      F output = 0;
      const Result result =
        maximum ? NB::max_assign(side, output, target, side, first, info1,
                                 side, second, info2)
                : NB::min_assign(side, output, target, side, first, info1,
                                 side, second, info2);
      if (result != V_EQ || output != 1 || first != 1 || second != 1) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <typename F>
bool
floating_profile() {
  using FI = Info<false, true, false>;
  return assignment_profiles<F, FI, mpq_class, M>() &&
         assignment_profiles<mpq_class, M, F, FI>() &&
         transform_profiles<F, FI, mpq_class, M>() &&
         transform_profiles<mpq_class, M, F, FI>() && second_source_ties<F>();
}
#endif
/*! @verifies PPL-SPEC-001082
    @verifies PPL-SPEC-001083
    @verifies PPL-SPEC-001084 */
bool
floating_conversions_and_environment() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  if (std::fesetround(FE_UPWARD) != 0) {
    std::fesetenv(&saved);
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  ok = floating_profile<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = floating_profile<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = floating_profile<long double>() && ok;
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

/*!
  \brief Strict metadata policy for exact endpoint conversion controls.
  \tparam Open Whether the interval policy can represent excluded endpoints.
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <bool Open>
struct Strict_Update_Policy : Policy<true, Open, false> {
  static constexpr bool check_inexact = true;
};

/*!
  \brief Strict metadata policy for exact endpoint conversion controls.
  \tparam Open Whether the interval policy can represent excluded endpoints.
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <bool Open>
using Strict_Update_Info =
  Interval_Info_Bitset<unsigned, Strict_Update_Policy<Open>>;

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <bool Open>
bool
strict_policy_conversions() {
  using SI = Strict_Update_Info<Open>;
  for (auto source_side : {NB::LOWER, NB::UPPER}) {
    for (int sign : {-1, 1}) {
      for (bool source_open : {false, true}) {
        for (bool complement : {false, true}) {
          const auto source =
            make<mpq_class, M>(Cut{0, mpq_class(sign, 3),
                                   source_open ? open_rank(source_side) : 0},
                               source_side);
          const auto side = complement ? opposite(source_side) : source_side;
          const Cut expected =
            complement ? complemented(source.cut, side) : source.cut;
          int output = -17;
          SI info;
          initialize_target(output, info, side);
          const SI entry = info;
          const auto value = scalar_record(source.value),
                     properties = flags(source.info);
          const Result r = complement
                             ? NB::complement(side, output, info, source.side,
                                              source.value, source.info)
                             : NB::assign(side, output, info, source.side,
                                          source.value, source.info);
          const Result wanted = side == NB::LOWER ? V_GT : V_LT;
          const int expected_payload =
            side == NB::LOWER ? (sign < 0 ? -1 : 0) : (sign < 0 ? 0 : 1);
          if (r != wanted || output != expected_payload ||
              !encloses(observe(side, output, info), expected, side) ||
              !unrelated(info, entry, side) ||
              scalar_record(source.value) != value ||
              flags(source.info) != properties) {
            return false;
          }
        }
      }
    }
  }
  return transform_profiles<mpq_class, SI, mpq_class, M>();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Native strict conversion policy for outward endpoint controls.
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
struct Native_Strict_Update_Policy : Policy<false, false, false> {
  static constexpr bool check_inexact = true;
};

/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <typename F>
bool
observable_strict_conversion_type() {
  using SI = Interval_Info_Bitset<unsigned, Native_Strict_Update_Policy>;
  for (auto source_side : {NB::LOWER, NB::UPPER}) {
    for (bool complement : {false, true}) {
      const long long source = 1;
      C from;
      from.clear();
      const auto source_flags = flags(from);
      const auto side = complement ? opposite(source_side) : source_side;
      F output = 0;
      SI info;
      initialize_target(output, info, side);
      const SI entry = info;
      const Result r =
        complement
          ? NB::complement(side, output, info, source_side, source, from)
          : NB::assign(side, output, info, source_side, source, from);
      if (r != V_EQ || output != 1 || source != 1 ||
          flags(from) != source_flags || !unrelated(info, entry, side)) {
        return false;
      }
    }
  }
  return true;
}
#endif
/*!
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
bool
observable_strict_conversion_probe() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  if (std::fesetround(FE_UPWARD) != 0) {
    std::fesetenv(&saved);
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  okay = observable_strict_conversion_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = observable_strict_conversion_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = observable_strict_conversion_type<long double>() && okay;
#endif
  if (std::fegetround() != FE_UPWARD) {
    okay = false;
  }
  if (std::fesetenv(&saved) != 0) {
    okay = false;
  }
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001082
    @verifies PPL-SPEC-001083
    @verifies PPL-SPEC-001084 */
bool
strict_policy_and_metadata_complement() {
  if (!strict_policy_conversions<false>() ||
      !strict_policy_conversions<true>() ||
      !transform_profiles<mpq_class, C, mpq_class, M>()) {
    return false;
  }
  for (auto side : {NB::LOWER, NB::UPPER}) {
    const auto source = make<mpq_class, M>(
      Cut{side == NB::LOWER ? -1 : 1, 0, open_rank(side)}, side);
    if (!transform_case<Q, E>(source, false)) {
      return false;
    }
    if (!assignment_case<mpq_class, M>(source, true)) {
      return false;
    }
  }
  return observable_strict_conversion_probe();
}

/*!
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
template <class I>
I
entry_metadata(NB::Boundary_Type side, bool open) {
  if constexpr (!std::is_default_constructible<I>::value) {
    return I(open);
  } else {
    I info;
    info.clear();
    info.set_boundary_property(side, NB::OPEN, open);
    info.set_boundary_property(opposite(side), NB::OPEN, true);
    info.set_boundary_property(opposite(side), NB::SPECIAL, true);
    info.set_interval_property(CARDINALITY_IS, true);
    info.set_interval_property(CARDINALITY_0, false);
    info.set_interval_property(CARDINALITY_1, true);
    return info;
  }
}

/*!
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
template <class T, class I>
bool
shared_entry_extrema_type() {
  static_assert(!I::store_special || !std::numeric_limits<T>::has_infinity);
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool maximum : {false, true}) {
      for (bool open : {false, true}) {
        if (open && !I::store_open) {
          continue;
        }
        for (int offset : {-4, 0}) {
          for (unsigned choice : {0U, 1U, 2U}) {
            int old_value = maximum ? 1 : 2;
            int source_value = maximum ? 2 : 1;
            if (choice == 1) {
              std::swap(old_value, source_value);
            }
            if (choice == 2) {
              source_value = old_value;
            }
            T output, source;
            assign_r(output, old_value + offset, ROUND_NOT_NEEDED);
            assign_r(source, source_value + offset, ROUND_NOT_NEEDED);
            I shared = entry_metadata<I>(side, open);
            const I entry(shared);
            const std::string saved_source = scalar_record(source);
            const bool wins = choice == 0;
            const mpq_class expected =
              (wins ? source_value : old_value) + offset;
            const Result result =
              maximum
                ? NB::max_assign(side, output, shared, side, source, shared)
                : NB::min_assign(side, output, shared, side, source, shared);
            if (result != V_EQ || finite_value(output) != expected ||
                shared.get_boundary_property(side, NB::OPEN) != open ||
                flags(shared) != flags(entry) ||
                scalar_record(source) != saved_source) {
              return false;
            }
            T control;
            assign_r(control, old_value + offset, ROUND_NOT_NEEDED);
            I to_info(entry), from_info(entry);
            const Result copied = maximum
                                    ? NB::max_assign(side, control, to_info,
                                                     side, source, from_info)
                                    : NB::min_assign(side, control, to_info,
                                                     side, source, from_info);
            if (copied != result || finite_value(control) != expected ||
                flags(to_info) != flags(shared) ||
                flags(from_info) != flags(entry)) {
              return false;
            }
          }
        }
        T self;
        assign_r(self, -2, ROUND_NOT_NEEDED);
        I info = entry_metadata<I>(side, open);
        const I before(info);
        const Result result =
          maximum ? NB::max_assign(side, self, info, side, self, info)
                  : NB::min_assign(side, self, info, side, self, info);
        if (result != V_EQ || finite_value(self) != -2 ||
            flags(info) != flags(before)) {
          return false;
        }
        T other;
        assign_r(other, maximum ? -3 : -1, ROUND_NOT_NEEDED);
        I comparison_info(info);
        comparison_info.clear_boundary_properties(opposite(side));
        const Result unchanged =
          maximum ? NB::max_assign(side, self, info, opposite(side), other,
                                   comparison_info)
                  : NB::min_assign(side, self, info, opposite(side), other,
                                   comparison_info);
        if (unchanged != V_EQ || finite_value(self) != -2 ||
            flags(info) != flags(before)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001085
*/
template <class T>
bool
scalar_alias_with_independent_metadata() {
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool maximum : {false, true}) {
      const bool source_open = maximum == (side == NB::LOWER);
      M source_info = entry_metadata<M>(side, source_open);
      M target_info = entry_metadata<M>(side, !source_open);
      const M source_before(source_info), target_before(target_info);
      T value;
      assign_r(value, 1, ROUND_NOT_NEEDED);
      const Result result =
        maximum
          ? NB::max_assign(side, value, target_info, side, value, source_info)
          : NB::min_assign(side, value, target_info, side, value,
                           source_info);
      if (result != V_EQ || finite_value(value) != 1 ||
          target_info.get_boundary_property(side, NB::OPEN) != source_open ||
          !unrelated(target_info, target_before, side) ||
          flags(source_info) != flags(source_before)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001085 Checks selected, unchanged and self updates
    with shared entry information and literal finite cuts for all supplied
    information families, preserving opposite-side and interval properties. */
bool
shared_metadata_extrema_preserve_entry_properties() {
  using Null = Interval_Info_Null<Rational_Interval_Info_Policy>;
  using Null_Open = Interval_Info_Null_Open<Rational_Interval_Info_Policy>;
  using Small =
    Checked_Number<signed char, Check_Overflow_Policy<signed char>>;
  return shared_entry_extrema_type<mpq_class, Rational_Interval_Info>() &&
         shared_entry_extrema_type<mpz_class, Integer_Interval_Info>() &&
         shared_entry_extrema_type<int, M>() &&
         shared_entry_extrema_type<Small, M>() &&
         shared_entry_extrema_type<Q, E>() &&
         shared_entry_extrema_type<mpq_class, Null>() &&
         shared_entry_extrema_type<mpq_class, Null_Open>() &&
         scalar_alias_with_independent_metadata<mpq_class>();
}

/*!
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <class T, class I>
Cut
metadata_cut(NB::Boundary_Type side, const T& value, const I& info) {
  Cut cut = observe(side, value, info);
  if (cut.infinity == (side == NB::LOWER ? -1 : 1) &&
      !I::may_contain_infinity) {
    cut.rank = open_rank(side);
  }
  return cut;
}

/*!
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <class T, class SI, class TI>
bool
special_natural_transforms_type() {
  static_assert(SI::store_special && TI::store_special);
  static_assert(!std::numeric_limits<T>::has_infinity);
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool stored_open : {false, true}) {
      for (bool negate : {false, true}) {
        for (bool shrink : {false, true}) {
          for (bool alias : {false, true}) {
            if (negate && shrink) {
              continue;
            }
            const bool actual_open =
              !SI::may_contain_infinity || (SI::store_open && stored_open);
            const bool requested_open = actual_open || shrink;
            if (!requested_open && !TI::may_contain_infinity) {
              continue;
            }
            SI from = entry_metadata<SI>(side, stored_open);
            from.set_boundary_property(side, NB::SPECIAL, true);
            const auto to_side = negate ? opposite(side) : side;
            TI separate = entry_metadata<TI>(to_side, false);
            separate.clear_boundary_properties(to_side);
            T source, output;
            assign_r(source, 42, ROUND_NOT_NEEDED);
            assign_r(output, -17, ROUND_NOT_NEEDED);
            TI* destination = &separate;
            if constexpr (std::is_same<SI, TI>::value) {
              if (alias) {
                if (negate) {
                  from.clear_boundary_properties(to_side);
                }
                destination = &from;
              }
            } else if (alias) {
              continue;
            }
            const SI source_entry(from);
            const TI target_entry(*destination);
            const std::string source_value = scalar_record(source);
            T& target = alias ? source : output;
            const Result result =
              negate ? NB::neg_assign(to_side, target, *destination, side,
                                      source, from)
                     : NB::assign(to_side, target, *destination, side, source,
                                  from, shrink);
            const Cut expected{to_side == NB::LOWER ? -1 : 1, 0,
                               requested_open ? open_rank(to_side) : 0};
            if (result != V_EQ ||
                compare(metadata_cut(to_side, target, *destination),
                        expected) != 0 ||
                !unrelated(*destination, target_entry, to_side) ||
                (!alias && (flags(from) != flags(source_entry) ||
                            scalar_record(source) != source_value))) {
              return false;
            }
            if (alias && negate &&
                (from.get_boundary_property(side, NB::OPEN) !=
                   source_entry.get_boundary_property(side, NB::OPEN) ||
                 from.get_boundary_property(side, NB::SPECIAL) !=
                   source_entry.get_boundary_property(side, NB::SPECIAL))) {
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
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
*/
template <class SI>
bool
special_complement_membership_type() {
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool stored_open : {false, true}) {
      const bool actual_open =
        !SI::may_contain_infinity || (SI::store_open && stored_open);
      // A closed natural infinity would require an unsupported empty cut.
      if (!actual_open) {
        continue;
      }
      SI from = entry_metadata<SI>(side, stored_open);
      from.set_boundary_property(side, NB::SPECIAL, true);
      const SI entry(from);
      const mpq_class source(42);
      Q output;
      assign_r(output, -17, ROUND_NOT_NEEDED);
      E to = entry_metadata<E>(opposite(side), false);
      to.clear_boundary_properties(opposite(side));
      const E target_entry(to);
      const Result result =
        NB::complement(opposite(side), output, to, side, source, from);
      const Cut expected{side == NB::LOWER ? -1 : 1, 0, 0};
      if (!result_representable(result) ||
          compare(observe(opposite(side), output, to), expected) != 0 ||
          !unrelated(to, target_entry, opposite(side)) ||
          flags(from) != flags(entry) || source != 42) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
template <class T, class I>
bool
numerical_infinity_membership_type() {
  static_assert(!I::store_special && std::numeric_limits<T>::has_infinity);
  for (auto side : {NB::LOWER, NB::UPPER}) {
    for (bool stored_open : {false, true}) {
      for (bool negate : {false, true}) {
        I from = entry_metadata<I>(side, stored_open);
        const I entry(from);
        const bool open =
          !I::may_contain_infinity || (I::store_open && stored_open);
        T source;
        if (side == NB::LOWER) {
          assign_r(source, MINUS_INFINITY, ROUND_NOT_NEEDED);
        } else {
          assign_r(source, PLUS_INFINITY, ROUND_NOT_NEEDED);
        }
        const std::string source_value = scalar_record(source);
        const auto to_side = negate ? opposite(side) : side;
        T output;
        assign_r(output, -17, ROUND_NOT_NEEDED);
        E to = entry_metadata<E>(to_side, false);
        to.clear_boundary_properties(to_side);
        const E target_entry(to);
        const Result result =
          negate ? NB::neg_assign(to_side, output, to, side, source, from)
                 : NB::assign(to_side, output, to, side, source, from);
        const Cut expected{to_side == NB::LOWER ? -1 : 1, 0,
                           open ? open_rank(to_side) : 0};
        if (!result_representable(result) ||
            compare(observe(to_side, output, to), expected) != 0 ||
            !unrelated(to, target_entry, to_side) ||
            flags(from) != flags(entry) ||
            scalar_record(source) != source_value) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001083
    @verifies PPL-SPEC-001084 Checks carrier exclusion and stored membership
    independently for metadata infinities, cross-information conversion,
    in-place inversion and admitted reverse-infinity complements. */
bool
special_infinity_transforms_preserve_membership() {
  using Null = Interval_Info_Null<Policy<false, false, true>>;
  using Null_Open = Interval_Info_Null_Open<Policy<false, true, true>>;
  return special_natural_transforms_type<mpq_class, ME, ME>() &&
         special_natural_transforms_type<mpq_class, M, ME>() &&
         special_natural_transforms_type<mpz_class, Integer_Interval_Info,
                                         M>() &&
         special_natural_transforms_type<int, ME, ME>() &&
         special_complement_membership_type<ME>() &&
         special_complement_membership_type<M>() &&
         special_complement_membership_type<Integer_Interval_Info>() &&
         numerical_infinity_membership_type<Q, E>() &&
         numerical_infinity_membership_type<Q, Null>() &&
         numerical_infinity_membership_type<Q, Null_Open>();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
template <class T>
constexpr const char*
native_type_name() {
  if constexpr (std::is_same_v<T, float>) {
    return "float";
  } else if constexpr (std::is_same_v<T, double>) {
    return "double";
  } else {
    return "long double";
  }
}

/*!
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
template <class T>
bool
native_payload_records() {
  const T one = 1;
  const T two = 2;
  const T positive_zero = 0;
  const T negative_zero = -T(0);
  const T positive_infinity = std::numeric_limits<T>::infinity();
  const T negative_infinity = -positive_infinity;
  if (scalar_record(one) == scalar_record(two) ||
      scalar_record(positive_zero) == scalar_record(negative_zero) ||
      scalar_record(positive_infinity) == scalar_record(negative_infinity)) {
    return false;
  }
  using Binary = typename Float<T>::Binary;
  T first = std::numeric_limits<T>::quiet_NaN();
  T second;
  std::memcpy(&second, &first, sizeof(T));
  auto* second_bytes = reinterpret_cast<unsigned char*>(&second);
#ifdef PPL_WORDS_BIGENDIAN
  constexpr std::size_t payload_byte =
    std::is_same_v<Binary, float_intel_double_extended>
      ? offsetof(float_intel_double_extended, lsp) + sizeof(std::uint64_t) - 1
      : sizeof(T) - 1;
#else
  constexpr std::size_t payload_byte = 0;
#endif
  second_bytes[payload_byte] ^= 1;
  if (!std::isnan(second) || scalar_record(first) == scalar_record(second)) {
    return false;
  }
  if constexpr (std::is_same_v<Binary, float_intel_double_extended>) {
    first = 1;
    std::memcpy(&second, &first, sizeof(T));
    auto* first_bytes = reinterpret_cast<unsigned char*>(&first);
#ifdef PPL_WORDS_BIGENDIAN
    constexpr std::size_t exponent = offsetof(Binary, msp)
                                      + sizeof(std::uint32_t)
                                      - sizeof(std::uint16_t);
#else
    constexpr std::size_t exponent = offsetof(Binary, msp);
#endif
    for (std::size_t i = 0; i != sizeof(T); ++i) {
      const bool value_byte =
        (i >= offsetof(Binary, lsp) &&
         i < offsetof(Binary, lsp) + sizeof(std::uint64_t)) ||
        (i >= exponent && i < exponent + sizeof(std::uint16_t));
      if (!value_byte) {
        first_bytes[i] = 0x35;
        second_bytes[i] = 0xca;
      }
    }
    if (first != second || scalar_record(first) != scalar_record(second)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
template <class T>
bool
native_metadata_updates_type() {
  using NI = Info<false, true, true>;
  if (!native_payload_records<T>()) {
    std::cerr << native_type_name<T>() << ": payload record controls failed\n";
    return false;
  }
  if (!shared_entry_extrema_type<T, NI>()) {
    std::cerr << native_type_name<T>()
              << ": shared metadata extrema failed; rounding="
              << std::fegetround() << '\n';
    return false;
  }
  if (!numerical_infinity_membership_type<T, NI>()) {
    std::cerr << native_type_name<T>()
              << ": numerical infinity membership failed; rounding="
              << std::fegetround() << '\n';
    return false;
  }
  return true;
}
#endif

/*! @verifies PPL-SPEC-001083
    @verifies PPL-SPEC-001084
    @verifies PPL-SPEC-001085 Checks supported native payloads under a saved
    upward caller environment, preserving infinity membership and entry cuts.
 */
bool
guarded_native_metadata_updates() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  if (std::fesetround(FE_UPWARD) != 0) {
    std::fesetenv(&saved);
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  okay = native_metadata_updates_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = native_metadata_updates_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = native_metadata_updates_type<long double>() && okay;
#endif
  if (std::fegetround() != FE_UPWARD) {
    std::cerr << "native metadata updates changed caller rounding to "
              << std::fegetround() << '\n';
    okay = false;
  }
  if (std::fesetenv(&saved) != 0) {
    std::cerr << "native metadata updates could not restore caller environment\n";
    okay = false;
  }
#endif
  return okay;
}
} // namespace

/*!
  \brief Run the intervalboundaryupdatesspec1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001082
  @verifies PPL-SPEC-001083
  @verifies PPL-SPEC-001084
  @verifies PPL-SPEC-001085
*/
int
main() {
  const bool outcomes[] = {
    normalized_numerical_results(),
    outward_assignment_and_infinity_encoding(),
    complementary_and_additively_inverted_cuts(),
    composed_properties_and_scalar_aliases(),
    independent_extrema_and_admitted_aliases(),
    floating_conversions_and_environment(),
    strict_policy_and_metadata_complement(),
    shared_metadata_extrema_preserve_entry_properties(),
    special_infinity_transforms_preserve_membership(),
    guarded_native_metadata_updates(),
    weak_overflow_normalization()};
  const char* names[] = {"normalized_numerical_results",
                         "outward_assignment_and_infinity_encoding",
                         "complementary_and_additively_inverted_cuts",
                         "composed_properties_and_scalar_aliases",
                         "independent_extrema_and_admitted_aliases",
                         "floating_conversions_and_environment",
                         "strict_policy_and_metadata_complement",
                         "shared_metadata_extrema_preserve_entry_properties",
                         "special_infinity_transforms_preserve_membership",
                         "guarded_native_metadata_updates",
                         "weak_overflow_normalization"};
  bool ok = true;
  for (unsigned i = 0; i != 11; ++i) {
    if (!outcomes[i]) {
      std::cerr << names[i] << " failed\n";
      ok = false;
    }
  }
  return ok ? 0 : 1;
}

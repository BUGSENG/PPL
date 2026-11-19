/* Checked divisor domains and special-value outcomes.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <array>
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace {

//! A mathematical source value, independent of any storage sentinel.
/*!
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-001661
  @verifies PPL-SPEC-001662
*/
enum class Value_Kind { FINITE, MINUS_INF, PLUS_INF, NAN_VALUE };

//! One finite integer or an explicitly selected special source value.
/*!
  @verifies PPL-SPEC-001662
*/
struct Cell {
  Value_Kind kind;
  int finite;
};

/*!
  @verifies PPL-SPEC-001661
  @verifies PPL-SPEC-001662
*/
constexpr std::array<Cell, 8> cells = {{
  {Value_Kind::FINITE, -7}, {Value_Kind::FINITE, -1},
  {Value_Kind::FINITE, 0}, {Value_Kind::FINITE, 1},
  {Value_Kind::FINITE, 7}, {Value_Kind::MINUS_INF, 0},
  {Value_Kind::PLUS_INF, 0}, {Value_Kind::NAN_VALUE, 0}
}};

/*!
  @verifies PPL-SPEC-001661
  @verifies PPL-SPEC-001662
*/
const std::array<Rounding_Dir, 8> requests = {{
  ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
  ROUND_DOWN | ROUND_STRICT_RELATION,
  ROUND_UP | ROUND_STRICT_RELATION,
  ROUND_IGNORE | ROUND_STRICT_RELATION,
  ROUND_NOT_NEEDED, ROUND_NOT_NEEDED | ROUND_STRICT_RELATION
}};

//! Constructs a cell through checked assignment, without raw sentinel access.
/*!
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-001661
  @verifies PPL-SPEC-001662
*/
template <typename Raw, typename Policy>
bool
set_cell(Checked_Number<Raw, Policy>& output, const Cell cell) {
  if (cell.kind == Value_Kind::FINITE) {
    return assign_r(output, Raw(cell.finite), ROUND_NOT_NEEDED) == V_EQ;
  }
  const Result status = cell.kind == Value_Kind::MINUS_INF
    ? assign_r(output, MINUS_INFINITY, ROUND_IGNORE)
    : cell.kind == Value_Kind::PLUS_INF
      ? assign_r(output, PLUS_INFINITY, ROUND_IGNORE)
      : assign_r(output, NOT_A_NUMBER, ROUND_IGNORE);
  return result_class(status) == (cell.kind == Value_Kind::MINUS_INF
    ? VC_MINUS_INFINITY : cell.kind == Value_Kind::PLUS_INF
      ? VC_PLUS_INFINITY : VC_NAN);
}

//! Checks a source without asking native arithmetic to interpret a special.
/*!
  @verifies PPL-SPEC-000909
  @verifies PPL-SPEC-001661
  @verifies PPL-SPEC-001662
*/
template <typename Raw, typename Policy>
bool
matches(const Checked_Number<Raw, Policy>& value, const Cell cell) {
  if (cell.kind == Value_Kind::NAN_VALUE) {
    return is_not_a_number(value);
  }
  if (cell.kind == Value_Kind::MINUS_INF) {
    return infinity_sign(value) == -1;
  }
  if (cell.kind == Value_Kind::PLUS_INF) {
    return infinity_sign(value) == 1;
  }
  return result_class(value.classify()) == VC_NORMAL
    && value.raw_value() == Raw(cell.finite);
}

//! Copies a finite, small integral output into independent exact storage.
/*!
  @verifies PPL-SPEC-001661
  @verifies PPL-SPEC-001662
*/
template <typename Raw, typename Policy>
mpz_class
exact_output(const Checked_Number<Raw, Policy>& value) {
  if constexpr (std::is_same_v<Raw, mpz_class>) {
    return value.raw_value();
  }
  else {
    return mpz_class(static_cast<long>(value.raw_value()));
  }
}

//! Checks identities or rejection across values, requests and shared sources.
/*!
  @verifies PPL-SPEC-001661
  @verifies PPL-SPEC-001662
*/
template <typename Raw, typename Policy>
bool
bezout_matrix() {
  using Number = Checked_Number<Raw, Policy>;
  for (const Cell a : cells) {
    for (const Cell b : cells) {
      for (bool shared : {false, true}) {
        if (shared && (a.kind != b.kind || a.finite != b.finite)) {
          continue;
        }
        const bool reject = a.kind != Value_Kind::FINITE
          || b.kind != Value_Kind::FINITE;
        for (const Rounding_Dir direction : requests) {
          const auto fail = [&](const char* phase) {
            nout << "Bezout matrix: " << phase << ", bytes=" << sizeof(Raw)
                 << ", mpz=" << std::is_same_v<Raw, mpz_class>
                 << ", floating=" << std::is_floating_point_v<Raw>
                 << ", debug-policy="
                 << std::is_same_v<Policy, Debug_WRD_Extended_Number_Policy>
                 << ", a=(" << static_cast<int>(a.kind) << ',' << a.finite
                 << "), b=(" << static_cast<int>(b.kind) << ',' << b.finite
                 << "), shared=" << shared << ", dir=" << direction << '\n';
            return false;
          };
          if (reject && (direction == ROUND_NOT_NEEDED
              || direction == (ROUND_NOT_NEEDED | ROUND_STRICT_RELATION))) {
            // Exactness is a precondition, not a request to reject bad input.
            continue;
          }
          Number x;
          Number y;
          Number g;
          Number s;
          Number t;
          if (!set_cell(x, a) || !set_cell(y, b)
              || assign_r(g, Raw(17), ROUND_NOT_NEEDED) != V_EQ
              || assign_r(s, Raw(19), ROUND_NOT_NEEDED) != V_EQ
              || assign_r(t, Raw(23), ROUND_NOT_NEEDED) != V_EQ) {
            return fail("initialization");
          }
          const Result status = gcdext_assign_r(g, s, t, x,
                                                 shared ? x : y, direction);
          if (!matches(x, a) || !matches(y, b)) {
            return fail("source preservation");
          }
          if (reject) {
            if (status != V_NAN || !is_not_a_number(g)
                || !matches(s, {Value_Kind::FINITE, 19})
                || !matches(t, {Value_Kind::FINITE, 23})) {
              return fail("rejection outcome");
            }
            // A fresh successful assignment, rather than a failed payload,
            // establishes that all surviving outputs can be reused.
            if (assign_r(g, Raw(3), ROUND_NOT_NEEDED) != V_EQ
                || !matches(g, {Value_Kind::FINITE, 3})) {
              return fail("recovery");
            }
          }
          else {
            if (status != V_EQ
                || result_class(g.classify()) != VC_NORMAL
                || result_class(s.classify()) != VC_NORMAL
                || result_class(t.classify()) != VC_NORMAL) {
              return fail("finite result");
            }
            mpz_class expected;
            const mpz_class first(a.finite);
            const mpz_class second(b.finite);
            mpz_gcd(expected.get_mpz_t(), first.get_mpz_t(),
                    second.get_mpz_t());
            if (exact_output(g) != expected
                || exact_output(s) * first + exact_output(t) * second
                     != expected) {
              return fail("finite identity");
            }
          }
        }
      }
    }
  }
  return true;
}

//! Runs both policy variants for each selected storage type.
/*!
  @verifies PPL-SPEC-001661
  @verifies PPL-SPEC-001662
*/
template <typename... Raw>
bool
all_bezout_matrices() {
  return ((bezout_matrix<Raw, Extended_Number_Policy>()
           && bezout_matrix<Raw, Debug_WRD_Extended_Number_Policy>()) && ...);
}

/*! @verifies PPL-SPEC-001662 Checks identities and nonfinite rejection.
    @verifies PPL-SPEC-001661 Checks small integral floating identities.

  All admitted small Euclidean intermediates fit even signed-char storage.
  Special values are classified before inspecting any raw payload.
*/
bool
checked_bezout_domains_across_storage_and_policies() {
  return all_bezout_matrices<signed char, int, mpz_class
#if PPL_SUPPORTED_FLOAT
    , float
#endif
#if PPL_SUPPORTED_DOUBLE
    , double
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    , long double
#endif
    >();
}

/*! @verifies PPL-SPEC-001662 Checks a destination without NaN storage. */
bool
bezout_rejection_without_nan_storage_preserves_coefficients() {
  using Source = Checked_Number<int, Extended_Number_Policy>;
  for (const Cell a : cells) {
    for (const Cell b : cells) {
      if (a.kind == Value_Kind::FINITE && b.kind == Value_Kind::FINITE) {
        continue;
      }
      for (const Rounding_Dir direction : requests) {
        if (direction == ROUND_NOT_NEEDED
            || direction == (ROUND_NOT_NEEDED | ROUND_STRICT_RELATION)) {
          continue;
        }
        Source x;
        Source y;
        int g = 17;
        int s = 19;
        int t = 23;
        if (!set_cell(x, a) || !set_cell(y, b)
            || gcdext_assign_r(g, s, t, x, y, direction)
                 != (V_NAN | V_UNREPRESENTABLE)
            || s != 19 || t != 23 || !matches(x, a) || !matches(y, b)) {
          return false;
        }
        // No value is promised for g until a new assignment succeeds.
        if (assign_r(g, 3, ROUND_NOT_NEEDED) != V_EQ || g != 3) {
          return false;
        }
      }
    }
  }
  return true;
}

//! Records the single named-operation decision and optionally throws.
/* @verifies PPL-SPEC-000909
   @verifies PPL-SPEC-001662 */
struct Recording_Policy : Extended_Number_Policy {
  static constexpr Rounding_Dir ROUND_DEFAULT_FUNCTION = ROUND_IGNORE;
  static inline unsigned calls = 0;
  static inline Result outcome = V_EQ;
  static inline bool throw_on_nan = false;

  /* @verifies PPL-SPEC-000909
     @verifies PPL-SPEC-001662 */
  static void handle_result(const Result result) {
    ++calls;
    outcome = result;
    if (throw_on_nan && result_class(result) == VC_NAN) {
      throw std::domain_error("nonfinite Bezout input");
    }
  }
};

/*! @verifies PPL-SPEC-001662 Checks one handler call after rejection updates.
    @verifies PPL-SPEC-000909 Checks returning and throwing handlers.
*/
bool
named_bezout_rejection_reports_once_after_output_updates() {
  using Number = Checked_Number<mpz_class, Recording_Policy>;
  for (bool throwing : {false, true}) {
    Number x;
    Number y;
    Number g;
    Number s;
    Number t;
    if (!set_cell(x, {Value_Kind::MINUS_INF, 0})
        || !set_cell(y, {Value_Kind::FINITE, 7})
        || assign_r(g, mpz_class(17), ROUND_NOT_NEEDED) != V_EQ
        || assign_r(s, mpz_class(19), ROUND_NOT_NEEDED) != V_EQ
        || assign_r(t, mpz_class(23), ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    Recording_Policy::calls = 0;
    Recording_Policy::outcome = V_EQ;
    Recording_Policy::throw_on_nan = throwing;
    bool caught = false;
    try {
      gcdext_assign(g, s, t, x, y);
    }
    catch (const std::domain_error&) {
      caught = true;
    }
    Recording_Policy::throw_on_nan = false;
    if (caught != throwing || Recording_Policy::calls != 1
        || Recording_Policy::outcome != V_NAN || !is_not_a_number(g)
        || !matches(s, {Value_Kind::FINITE, 19})
        || !matches(t, {Value_Kind::FINITE, 23})
        || !matches(x, {Value_Kind::MINUS_INF, 0})
        || !matches(y, {Value_Kind::FINITE, 7})) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001662 Checks raw finite source endpoints. */
bool
raw_native_endpoints_are_not_checked_policy_sentinels() {
  for (bool reverse : {false, true}) {
    const int endpoint = std::numeric_limits<int>::max();
    const int zero = 0;
    int g = 0;
    int s = 0;
    int t = 0;
    const Result result = reverse
      ? gcdext_assign_r(g, s, t, zero, endpoint, ROUND_NOT_NEEDED)
      : gcdext_assign_r(g, s, t, endpoint, zero, ROUND_NOT_NEEDED);
    if (result != V_EQ || g != endpoint
        || (reverse ? s != 0 || t != 1 : s != 1 || t != 0)) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(checked_bezout_domains_across_storage_and_policies);
DO_TEST(bezout_rejection_without_nan_storage_preserves_coefficients);
DO_TEST(named_bezout_rejection_reports_once_after_output_updates);
DO_TEST(raw_native_endpoints_are_not_checked_policy_sentinels);
END_MAIN

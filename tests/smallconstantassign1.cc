/* Small exact-constant assignment regression tests.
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
#include <cfenv>
#include <climits>
#include <limits>
#include <type_traits>

namespace {

/*!
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-001636
*/
template <typename T>
struct Observed_Policy : Check_Overflow_Policy<T> {
  static constexpr bool has_infinity = std::is_same_v<T, mpz_class>
    || std::is_same_v<T, mpq_class> || Check_Overflow_Policy<T>::has_infinity;
  static inline unsigned calls = 0;
  /* @verifies PPL-SPEC-000341
     @verifies PPL-SPEC-000342 */
  static void handle_result(Result) { ++calls; }
};

/*!
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-001636
*/
template <typename T, typename Policy, int Value>
bool
constant_assignment(Rounding_Dir dir) {
  Checked_Number<T, Policy> destination;
  if constexpr (Policy::has_infinity) {
    assign_r(destination, PLUS_INFINITY, ROUND_IGNORE);
  }
  else {
    assign_r(destination, 9, ROUND_NOT_NEEDED);
  }
  Policy::calls = 0;
  const Result result = assign_r(destination, Value, dir);
  if (destination.raw_value() != Value || result_class(result) != VC_NORMAL
      || (result_relation(result) & VR_EQ) == 0 || Policy::calls != 0) {
    return false;
  }
  if constexpr (!std::is_floating_point_v<T>
                || std::numeric_limits<T>::digits > CHAR_BIT * sizeof(int)) {
    if (result != V_EQ) {
      return false;
    }
  }
  if constexpr (std::is_floating_point_v<T> && Value == 0) {
    if (std::signbit(destination.raw_value())) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-001636
*/
template <typename T>
bool
constants(Rounding_Dir dir) {
  using Policy = Observed_Policy<T>;
  return (std::is_unsigned_v<T>
          || constant_assignment<T, Policy, -1>(dir))
      && constant_assignment<T, Policy, 0>(dir)
      && constant_assignment<T, Policy, 1>(dir)
      && constant_assignment<T, Policy, 2>(dir)
      && constant_assignment<T, Policy, 7>(dir);
}

/*! @verifies PPL-SPEC-000161 */
bool
small_integral_constants_preserve_exact_values_and_status() {
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                                 ROUND_NOT_NEEDED}) {
    for (bool strict : {false, true}) {
      const Rounding_Dir dir = strict ? direction | ROUND_STRICT_RELATION
                                      : direction;
      if (!constants<char>(dir) || !constants<signed char>(dir)
          || !constants<unsigned char>(dir) || !constants<short>(dir)
          || !constants<unsigned short>(dir) || !constants<int>(dir)
          || !constants<unsigned int>(dir) || !constants<long>(dir)
          || !constants<unsigned long>(dir) || !constants<long long>(dir)
          || !constants<unsigned long long>(dir)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001636 */
bool
small_gmp_constants_replace_extended_values_exactly() {
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                                 ROUND_NOT_NEEDED}) {
    for (bool strict : {false, true}) {
      const Rounding_Dir dir = strict ? direction | ROUND_STRICT_RELATION
                                      : direction;
      if (!constants<mpz_class>(dir) || !constants<mpq_class>(dir)) {
        return false;
      }
    }
  }
  return true;
}

#if PPL_CAN_CONTROL_FPU && defined(PPL_HAVE_FENV_H)
/* @verifies PPL-SPEC-000341
   @verifies PPL-SPEC-000342 */
class Environment_Guard {
public:
  /* @verifies PPL-SPEC-000341
     @verifies PPL-SPEC-000342 */
  Environment_Guard() : valid_(std::feholdexcept(&saved_) == 0) {}
  /* @verifies PPL-SPEC-000341
     @verifies PPL-SPEC-000342 */
  ~Environment_Guard() { if (valid_) { std::fesetenv(&saved_); } }
  /*!
    @verifies PPL-SPEC-000341
    @verifies PPL-SPEC-000342
  */
  bool valid() const { return valid_; }
private:
  std::fenv_t saved_;
  bool valid_;
};

/*!
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
*/
template <typename F>
bool
floating_constants(Rounding_Dir dir, int mode) {
  if (std::fesetround(mode) != 0) {
    return false;
  }
  std::feclearexcept(FE_ALL_EXCEPT);
  if (!constants<F>(dir) || std::fegetround() != mode) {
    return false;
  }
  // These exact finite inputs cannot overflow or create an invalid result.
  return (std::fetestexcept(FE_INVALID | FE_OVERFLOW | FE_UNDERFLOW
                            | FE_DIVBYZERO) == 0);
}

/*!
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
*/
bool
all_floating_formats(Rounding_Dir dir, int mode) {
#if PPL_SUPPORTED_FLOAT
  if (!floating_constants<float>(dir, mode)) { return false; }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!floating_constants<double>(dir, mode)) { return false; }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!floating_constants<long double>(dir, mode)) { return false; }
#endif
  return true;
}
#endif

/*! @verifies PPL-SPEC-000341
    @verifies PPL-SPEC-000342 */
bool
small_floating_constants_preserve_values_requests_and_rounding_state() {
#if PPL_CAN_CONTROL_FPU && defined(PPL_HAVE_FENV_H)
  const Environment_Guard saved;
  if (!saved.valid()) { return false; }
  // Potentially inexact directed conversions require PPL's upward entry mode.
  for (Rounding_Dir dir : {ROUND_UP, ROUND_DOWN,
                           ROUND_UP | ROUND_STRICT_RELATION,
                           ROUND_DOWN | ROUND_STRICT_RELATION}) {
    if (!all_floating_formats(dir, FE_UPWARD)) { return false; }
  }
  // Delegated and exactness requests admit all four entry directions.
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    for (Rounding_Dir dir : {ROUND_IGNORE, ROUND_NOT_NEEDED}) {
      if (!all_floating_formats(dir, mode)) { return false; }
    }
  }
#endif
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(small_integral_constants_preserve_exact_values_and_status);
  DO_TEST(small_gmp_constants_replace_extended_values_exactly);
  DO_TEST(small_floating_constants_preserve_values_requests_and_rounding_state);
END_MAIN

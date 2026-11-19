/* Test single-output real constraints at native representation limits.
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
#include <cmath>
#include <limits>
#include <type_traits>

namespace {

/*!
  \brief Check exact rational point constraints preserve their cutoff.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000686
*/
bool
exact_rational_point_constraints_preserve_their_cutoff() {
  for (const mpq_class& cutoff :
       {mpq_class(0), mpq_class(1, 3), mpq_class(-2, 7), mpq_class(17)}) {
    for (Result relation : {V_EQ, V_NE}) {
      const I_Constraint<mpq_class, By_Ref> constraint(relation, cutoff,
                                                       true);
      mpq_class output(19);
      if (constraint.convert_real(output) != relation || output != cutoff) {
        return false;
      }
    }
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/* @verifies PPL-SPEC-000686 */
class Environment_Guard {
  std::fenv_t saved;
  bool held;

public:
  /* @verifies PPL-SPEC-000686 */
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  /* @verifies PPL-SPEC-000686 */
  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /* @verifies PPL-SPEC-000686 */
  bool
  valid() const {
    return held;
  }
};

// Exact binary decomposition is independent of PPL's float/GMP codecs.
/* @verifies PPL-SPEC-000686 */
template <typename T>
mpq_class
exact_native_value(T value) {
  if (value == 0) {
    return mpq_class(0);
  }
  const bool negative = std::signbit(value);
  if (negative) {
    value = -value;
  }
  int exponent;
  T fraction = std::frexp(value, &exponent);
  mpz_class numerator(0), denominator(1);
  for (int i = 0; i < std::numeric_limits<T>::digits; ++i) {
    numerator <<= 1;
    fraction = std::ldexp(fraction, 1);
    if (fraction >= 1) {
      ++numerator;
      fraction -= 1;
    }
  }
  const int shift = exponent - std::numeric_limits<T>::digits;
  if (shift < 0) {
    denominator <<= static_cast<unsigned>(-shift);
  } else {
    numerator <<= static_cast<unsigned>(shift);
  }
  if (negative) {
    numerator = -numerator;
  }
  mpq_class result(numerator, denominator);
  result.canonicalize();
  return result;
}

/* @verifies PPL-SPEC-000686 */
template <typename T>
bool
native_exact_point(T value) {
  const mpq_class cutoff = exact_native_value(value);
  for (Result relation : {V_EQ, V_NE}) {
    const I_Constraint<mpq_class, By_Ref> constraint(relation, cutoff, true);
    T output = T(19);
    if (constraint.convert_real(output) != relation || output != value) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000686 */
template <typename T>
bool
inactive_disequality_result(const mpq_class& cutoff) {
  const I_Constraint<mpq_class, By_Ref> constraint(V_NE, cutoff, true);
  T inactive_output = T(19);
  // No native point equals this cutoff. Over real-valued intervals, the
  // universe is the sound outward approximation by one atomic constraint.
  // This result has no active payload.
  return constraint.convert_real(inactive_output) == V_LGE;
}

/* @verifies PPL-SPEC-000686 */
template <typename T>
bool
strict_lower_bracket(const mpq_class& cutoff) {
  for (Result relation : {V_GT, V_GE}) {
    const I_Constraint<mpq_class, By_Ref> constraint(relation, cutoff, true);
    T output = T(19);
    const Result converted = constraint.convert_real(output);
    const T greatest = std::numeric_limits<T>::max();
    if (std::isinf(output)) {
      if (!(output < 0) || converted != V_GT_MINUS_INFINITY ||
          !(cutoff < -exact_native_value(greatest))) {
        return false;
      }
      continue;
    }
    if (!std::isfinite(output) || converted != V_GT ||
        !(exact_native_value(output) < cutoff)) {
      return false;
    }
    if (output == greatest) {
      if (!(exact_native_value(greatest) < cutoff)) {
        return false;
      }
      continue;
    }
    const T next = std::nextafter(output, std::numeric_limits<T>::infinity());
    if (!std::isfinite(next) || !(cutoff < exact_native_value(next))) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000686 */
template <typename T>
bool
native_point_cells(unsigned scenario) {
  Environment_Guard environment;
  if (!environment.valid()) {
    return false;
  }
  if (scenario == 0) {
    // Scalar calls avoid GCC12's malformed extreme-value initializer tables.
    return native_exact_point(T(0)) && native_exact_point(T(1.5)) &&
           native_exact_point(T(-0.625)) &&
           native_exact_point(std::numeric_limits<T>::denorm_min()) &&
           native_exact_point(std::numeric_limits<T>::min()) &&
           native_exact_point(std::numeric_limits<T>::max()) &&
           native_exact_point(-std::numeric_limits<T>::max());
  }
  mpq_class positive(1, 3);
  if (scenario == 4 || scenario == 5) {
    positive.get_num() <<=
      static_cast<unsigned>(std::numeric_limits<T>::max_exponent + 4);
  } else if (scenario == 6) {
    positive.get_den() <<=
      static_cast<unsigned>(std::numeric_limits<T>::digits -
                            std::numeric_limits<T>::min_exponent + 4);
  }
  positive.canonicalize();
  const mpq_class negative = -positive;
  if (scenario >= 5) {
    return strict_lower_bracket<T>(positive) &&
           strict_lower_bracket<T>(negative);
  }
  return inactive_disequality_result<T>(positive) &&
         inactive_disequality_result<T>(negative);
}

#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE

/* @verifies PPL-SPEC-000686 */
bool
all_native_point_cells(unsigned scenario) {
  PPL_USED(scenario);
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_point_cells<float>(scenario) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_point_cells<double>(scenario) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = native_point_cells<long double>(scenario) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check native dyadic equalities and disequalities keep their cutoff.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000686
*/
bool
native_dyadic_equalities_and_disequalities_keep_their_cutoff() {
  return all_native_point_cells(0);
}

/*!
  \brief Check overflowed rational disequalities have no active bound.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000686
*/
bool
overflowed_rational_disequalities_have_no_active_bound() {
  return all_native_point_cells(4);
}

/*!
  \brief Check both overflowed lower cutoffs have adjacent extended bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000686
*/
bool
both_overflowed_lower_cutoffs_have_adjacent_extended_bounds() {
  return all_native_point_cells(5);
}

/*!
  \brief Check both subnormal lower cutoffs have adjacent finite bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000686
*/
bool
both_subnormal_lower_cutoffs_have_adjacent_finite_bounds() {
  return all_native_point_cells(6);
}

// A conversion describes a half-space over the destination lattice. For a
// nonrepresentable cutoff, an outward adjacent bound must become strict.
// The integer form additionally removes the fractional part of the cutoff.
/* @verifies PPL-SPEC-000686
   @verifies PPL-SPEC-000688 */
template <typename T>
mpq_class
constraint_payload(const T& value) {
  if constexpr (std::is_same<T, mpq_class>::value) {
    return value;
  } else if constexpr (std::is_same<T, mpz_class>::value) {
    return mpq_class(value);
  }
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  else {
    return exact_native_value(value);
  }
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
}

/* @verifies PPL-SPEC-000686
   @verifies PPL-SPEC-000688 */
template <typename T>
bool
cutoff_is_representable(const mpq_class& cutoff) {
  if constexpr (std::is_same<T, mpq_class>::value) {
    return true;
  } else if constexpr (std::is_same<T, mpz_class>::value) {
    return cutoff.get_den() == 1;
  } else {
    const mpz_class denominator = cutoff.get_den();
    // All numerators have magnitude below16, within every native precision.
    return (denominator & (denominator - 1)) == 0;
  }
}

/* @verifies PPL-SPEC-000686
   @verifies PPL-SPEC-000688 */
template <typename T>
bool
converted_bound_is_adjacent(const T& output, const mpq_class& cutoff,
                            bool upper) {
  const mpq_class actual = constraint_payload(output);
  if (upper ? actual <= cutoff : actual >= cutoff) {
    return false;
  }
  if constexpr (std::is_same<T, mpz_class>::value) {
    return upper ? actual - 1 < cutoff : actual + 1 > cutoff;
  } else if constexpr (std::is_same<T, mpq_class>::value) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  else {
    const T toward = upper ? -std::numeric_limits<T>::infinity()
                           : std::numeric_limits<T>::infinity();
    return upper
             ? constraint_payload(std::nextafter(output, toward)) < cutoff
             : constraint_payload(std::nextafter(output, toward)) > cutoff;
  }
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
}

/* @verifies PPL-SPEC-000686
   @verifies PPL-SPEC-000688 */
bool
constraint_witness_holds(Result relation, const mpq_class& bound,
                         const mpq_class& witness) {
  switch (relation) {
  case V_LT:
    return witness < bound;
  case V_LE:
    return witness <= bound;
  case V_EQ:
    return witness == bound;
  case V_GE:
    return witness >= bound;
  case V_GT:
    return witness > bound;
  case V_NE:
    return witness != bound;
  case V_EMPTY:
    return false;
  case V_LGE:
    return true;
  default:
    return false;
  }
}

/* @verifies PPL-SPEC-000686
   @verifies PPL-SPEC-000688 */
template <typename T>
bool
finite_constraint_conversion_matrix(unsigned family, bool integer) {
  const mpq_class cutoffs[] = {
    mpq_class(-13, 4), mpq_class(-2),   mpq_class(-1, 3), mpq_class(0),
    mpq_class(1, 3),   mpq_class(3, 2), mpq_class(3)};
  for (const mpq_class& cutoff : cutoffs) {
    for (Result relation :
         {V_LT, V_LE, V_EQ, V_NE, V_GE, V_GT, V_EMPTY, V_LGE}) {
      const unsigned selected = relation == V_LT || relation == V_LE   ? 0
                                : relation == V_GE || relation == V_GT ? 1
                                : relation == V_EQ || relation == V_NE ? 2
                                                                       : 3;
      if (selected != family) {
        continue;
      }
      const bool exact = cutoff_is_representable<T>(cutoff);
      const I_Constraint<mpq_class, By_Ref> source(relation, cutoff, true);
      T output(19);
      const Result actual = integer ? source.convert_integer(output)
                                    : source.convert_real(output);
      Result expected = relation;
      mpq_class expected_bound(cutoff);
      if (integer) {
        mpz_class rounded;
        const bool integral = cutoff.get_den() == 1;
        if (family == 0) {
          mpz_fdiv_q(rounded.get_mpz_t(), cutoff.get_num_mpz_t(),
                     cutoff.get_den_mpz_t());
          expected_bound = rounded;
          if (relation == V_LT && integral) {
            --expected_bound;
          }
          expected = V_LE;
        } else if (family == 1) {
          mpz_cdiv_q(rounded.get_mpz_t(), cutoff.get_num_mpz_t(),
                     cutoff.get_den_mpz_t());
          expected_bound = rounded;
          if (relation == V_GT && integral) {
            ++expected_bound;
          }
          expected = V_GE;
        } else if (relation == V_EQ && !integral) {
          expected = V_EMPTY;
        } else if (relation == V_NE && !integral) {
          expected = V_LGE;
        }
      } else if (!exact) {
        if (family == 0) {
          expected = V_LT;
        } else if (family == 1) {
          expected = V_GT;
        } else if (relation == V_EQ) {
          expected = V_EMPTY;
        } else if (relation == V_NE) {
          expected = V_LGE;
        }
      }
      if (actual != expected || source.value() != cutoff) {
        nout << "constraint matrix: family=" << family
             << ", integer=" << integer << ", cutoff=" << cutoff
             << ", relation=" << relation << ", expected=" << expected
             << ", computed=" << actual << '\n';
        return false;
      }
      if (actual == V_EMPTY || actual == V_LGE) {
        continue; // There is no active output payload in these cases.
      }
      const mpq_class bound = constraint_payload(output);
      if ((integer || exact)
            ? bound != expected_bound
            : !converted_bound_is_adjacent(output, cutoff, family == 0)) {
        return false;
      }
      // Every small integer is exactly representable in every destination.
      // These independent ordered-set witnesses verify all strict endpoints.
      for (int witness = -5; witness <= 5; ++witness) {
        if (constraint_witness_holds(relation, cutoff, mpq_class(witness)) !=
            constraint_witness_holds(actual, bound, mpq_class(witness))) {
          return false;
        }
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000686
   @verifies PPL-SPEC-000688 */
bool
supported_constraint_conversion_matrix(unsigned family, bool integer) {
  bool good =
    finite_constraint_conversion_matrix<mpz_class>(family, integer) &&
    finite_constraint_conversion_matrix<mpq_class>(family, integer);
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Environment_Guard environment;
  if (!environment.valid()) {
    return false;
  }
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
#if PPL_SUPPORTED_FLOAT
  good = finite_constraint_conversion_matrix<float>(family, integer) && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = finite_constraint_conversion_matrix<double>(family, integer) && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good =
    finite_constraint_conversion_matrix<long double>(family, integer) && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Check real upper constraint matrix uses adjacent strict bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000686
*/
bool
real_upper_constraint_matrix_uses_adjacent_strict_bounds() {
  return supported_constraint_conversion_matrix(0, false);
}

/*!
  \brief Check real lower constraint matrix uses adjacent strict bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000686
*/
bool
real_lower_constraint_matrix_uses_adjacent_strict_bounds() {
  return supported_constraint_conversion_matrix(1, false);
}

/*!
  \brief Check real disequalities and exact equalities match the destination
  lattice.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000686
*/
bool
real_disequalities_and_exact_equalities_match_the_destination_lattice() {
  return supported_constraint_conversion_matrix(2, false);
}

/*!
  \brief Check real constant constraint matrix has no active output.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000686
*/
bool
real_constant_constraint_matrix_has_no_active_output() {
  return supported_constraint_conversion_matrix(3, false);
}

/*!
  \brief Check integer upper constraint matrix matches literal floor sets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000688
*/
bool
integer_upper_constraint_matrix_matches_literal_floor_sets() {
  return supported_constraint_conversion_matrix(0, true);
}

/*!
  \brief Check integer lower constraint matrix matches literal ceiling sets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000688
*/
bool
integer_lower_constraint_matrix_matches_literal_ceiling_sets() {
  return supported_constraint_conversion_matrix(1, true);
}

/*!
  \brief Check integer disequalities and exact equalities match literal sets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000688
*/
bool
integer_disequalities_and_exact_equalities_match_literal_sets() {
  return supported_constraint_conversion_matrix(2, true);
}

/*!
  \brief Check integer constant constraint matrix has no active output.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000688
*/
bool
integer_constant_constraint_matrix_has_no_active_output() {
  return supported_constraint_conversion_matrix(3, true);
}

/*!
  \brief Check precise fractional equalities have no integer output payload.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000688
*/
bool
precise_fractional_equalities_have_no_integer_output_payload() {
  const mpq_class cutoffs[] = {mpq_class(-13, 4), mpq_class(-1, 3),
                               mpq_class(-1, 2),  mpq_class(1, 2),
                               mpq_class(1, 3),   mpq_class(13, 4)};
  for (const mpq_class& cutoff : cutoffs) {
    // The named cutoff outlives this borrowed descriptor and both calls.
    const I_Constraint<mpq_class, By_Ref> constraint(V_EQ, cutoff, true);
    mpz_class upward(19);
    if (assign_r(upward, cutoff, ROUND_CHECK) != V_LT) {
      return false;
    }
    mpz_class output(23);
    if (constraint.convert_real(output) != V_EMPTY ||
        constraint.convert_integer(output) != V_EMPTY ||
        constraint.value() != cutoff) {
      return false;
    }
    // Both descriptors are inactive. Their output payload is not inspected.
  }
  return true;
}

/*!
  \brief Check exact large integer equalities keep the confirmed finite
  cutoff.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000688
*/
bool
exact_large_integer_equalities_keep_the_confirmed_finite_cutoff() {
  mpz_class magnitude(1);
  magnitude <<= 257;
  magnitude += 19;
  for (int sign : {-1, 0, 1}) {
    const mpq_class cutoff(sign * magnitude);
    const I_Constraint<mpq_class, By_Ref> constraint(V_EQ, cutoff, true);
    mpz_class real_output(19), integer_output(23);
    if (constraint.convert_real(real_output) != V_EQ ||
        constraint.convert_integer(integer_output) != V_EQ ||
        real_output != cutoff.get_num() ||
        integer_output != cutoff.get_num() || constraint.value() != cutoff) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(exact_rational_point_constraints_preserve_their_cutoff);
DO_TEST(native_dyadic_equalities_and_disequalities_keep_their_cutoff);
DO_TEST(overflowed_rational_disequalities_have_no_active_bound);
DO_TEST(both_overflowed_lower_cutoffs_have_adjacent_extended_bounds);
DO_TEST(both_subnormal_lower_cutoffs_have_adjacent_finite_bounds);
DO_TEST(real_upper_constraint_matrix_uses_adjacent_strict_bounds);
DO_TEST(real_lower_constraint_matrix_uses_adjacent_strict_bounds);
DO_TEST(
  real_disequalities_and_exact_equalities_match_the_destination_lattice);
DO_TEST(real_constant_constraint_matrix_has_no_active_output);
DO_TEST(integer_upper_constraint_matrix_matches_literal_floor_sets);
DO_TEST(integer_lower_constraint_matrix_matches_literal_ceiling_sets);
DO_TEST(integer_disequalities_and_exact_equalities_match_literal_sets);
DO_TEST(integer_constant_constraint_matrix_has_no_active_output);
DO_TEST(precise_fractional_equalities_have_no_integer_output_payload);
DO_TEST(exact_large_integer_equalities_keep_the_confirmed_finite_cutoff);
END_MAIN

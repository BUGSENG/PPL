/* Test Box wrapping with bounds wider than Coefficient.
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
#include "Integer_Interval.hh"
#include <array>
#include <initializer_list>

namespace {

/*!
  @verifies PPL-SPEC-001041
  @verifies PPL-SPEC-001043
*/
Rational_Interval
quadrant(Bounded_Integer_Type_Width width,
         Bounded_Integer_Type_Representation representation) {
  mpz_class lo(0), hi(1);
  mpz_mul_2exp(hi.get_mpz_t(), hi.get_mpz_t(),
               representation == UNSIGNED ? width : width - 1);
  if (representation == SIGNED_2_COMPLEMENT) {
    lo = -hi;
  }
  --hi;
  Rational_Interval result;
  result.build(i_constraint(GREATER_OR_EQUAL, lo),
               i_constraint(LESS_OR_EQUAL, hi));
  return result;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001043 */
bool
integer_width_and_overflow_policies_preserve_exact_residue_limits() {
  const Variable A(0);
  const Variables_Set vars(A);
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const Rational_Interval limits = quadrant(width, representation);
      for (auto overflow :
           {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED, OVERFLOW_IMPOSSIBLE}) {
        Rational_Box universe(1);
        universe.wrap_assign(vars, width, representation, overflow);
        if (universe.is_empty() || universe.get_interval(A) != limits) {
          return false;
        }
        Rational_Box empty(1, EMPTY);
        empty.wrap_assign(vars, width, representation, overflow);
        if (!empty.is_empty()) {
          return false;
        }
        // max + 1 fits GMP even in a checked-int8 Coefficient build.
        const mpq_class above = limits.upper() + 1;
        Rational_Box point(1);
        point.set_interval(A, Rational_Interval(above));
        point.wrap_assign(vars, width, representation, overflow);
        if (overflow == OVERFLOW_WRAPS) {
          if (point.is_empty() || !point.get_interval(A).is_singleton() ||
              point.get_interval(A).lower() != limits.lower()) {
            return false;
          }
        } else if (overflow == OVERFLOW_UNDEFINED) {
          if (point.is_empty() || point.get_interval(A) != limits) {
            return false;
          }
        } else if (!point.is_empty()) {
          return false;
        }
        Constraint_System cs;
        cs.insert(A >= 0);
        Rational_Box refined(1);
        refined.wrap_assign(vars, width, representation, overflow, &cs);
        Rational_Interval nonnegative(limits);
        nonnegative.add_constraint(i_constraint(GREATER_OR_EQUAL, 0));
        // The existing constraint-assisted undefined-overflow path forgets
        // the coordinate when overflow can occur. Preserve that contract.
        if (overflow == OVERFLOW_UNDEFINED) {
          if (!refined.is_universe()) {
            return false;
          }
        } else if (refined.is_empty() ||
                   refined.get_interval(A) != nonnegative) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001043 */
bool
configured_interval_limits_and_empty_variable_set_are_portable() {
  const Variable A(0);
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64}) {
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      BOX_INSTANCE expected;
      expected.assign(quadrant(width, representation));
      for (auto overflow :
           {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED, OVERFLOW_IMPOSSIBLE}) {
        TBox box(1);
        box.wrap_assign(Variables_Set(A), width, representation, overflow);
        if (box.is_empty() || box.get_interval(A) != expected) {
          return false;
        }
      }
    }
  }
  // An empty variable set only applies its constraints, without constructing
  // huge integer limits. Dimension mismatch still throws before refinement.
  Constraint_System cs;
  cs.insert(Linear_Expression(0) == 1);
  Rational_Box box(1);
  box.wrap_assign(Variables_Set(), BITS_128, UNSIGNED, OVERFLOW_WRAPS, &cs);
  if (!box.is_empty()) {
    return false;
  }
  bool rejected = false;
  try {
    box.wrap_assign(Variables_Set(Variable(1)), BITS_128, UNSIGNED,
                    OVERFLOW_WRAPS);
  } catch (const std::invalid_argument&) {
    rejected = true;
  }
  return rejected;
}

/*!
  \brief Checked native carrier for box wrapping endpoint-limit controls.
  @verifies PPL-SPEC-001043
*/
using Wrap_Native_Integer = Interval<int, Integer_Interval_Info>;

/*!
  @verifies PPL-SPEC-001041
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001043
*/
template <typename ITV>
ITV
wrap_integer_bounds(const mpz_class& lower, const mpz_class& upper) {
  ITV result;
  result.build(i_constraint(GREATER_OR_EQUAL, lower, true),
               i_constraint(LESS_OR_EQUAL, upper, true));
  return result;
}

/*!
  @verifies PPL-SPEC-001041
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001043
*/
mpz_class
wrap_model_residue(const mpz_class& source, Bounded_Integer_Type_Width width,
                   Bounded_Integer_Type_Representation representation) {
  mpz_class period(1);
  period <<= width;
  mpz_class residue;
  mpz_fdiv_r(residue.get_mpz_t(), source.get_mpz_t(), period.get_mpz_t());
  if (representation == SIGNED_2_COMPLEMENT && residue >= period / 2) {
    residue -= period;
  }
  return residue;
}

/*!
  @verifies PPL-SPEC-001041
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001043
*/
template <typename ITV>
ITV
wrap_integer_quadrant(Bounded_Integer_Type_Width width,
                      Bounded_Integer_Type_Representation representation) {
  mpz_class upper(1);
  upper <<= representation == UNSIGNED ? width : width - 1;
  const mpz_class lower =
    representation == UNSIGNED ? mpz_class(0) : mpz_class(-upper);
  --upper;
  return wrap_integer_bounds<ITV>(lower, upper);
}

// Model only integer inputs and closed, integral refinements inside the
// target quadrant. Every enumerated modular image is a soundness witness;
// no best-hull promise is imposed on general real-interval wrapping.
/*!
  @verifies PPL-SPEC-001041
  @verifies PPL-SPEC-001042
*/
template <typename ITV>
bool
wrap_integer_model(const mpz_class& first, unsigned span,
                   Bounded_Integer_Type_Width width,
                   Bounded_Integer_Type_Representation representation,
                   const ITV& refinement) {
  const ITV saved_refinement(refinement);
  const ITV donor = wrap_integer_bounds<ITV>(first, mpz_class(first + span));
  const ITV saved_donor(donor);
  ITV actual(donor);
  actual.wrap_assign(width, representation, refinement);
  if (!actual.OK() || !refinement.contains(actual) ||
      refinement != saved_refinement || donor != saved_donor) {
    return false;
  }
  for (unsigned i = 0; i <= span; ++i) {
    const mpz_class old_value = first + i;
    const mpz_class residue =
      wrap_model_residue(old_value, width, representation);
    const ITV witness(residue);
    if (refinement.contains(witness) && !actual.contains(witness)) {
      nout << "integer wrapping lost " << old_value << " -> " << residue
           << ", span=" << span << ", width=" << width
           << ", representation=" << representation << ", result=" << actual
           << ", refinement=" << refinement << endl;
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001041
  @verifies PPL-SPEC-001042
*/
template <typename ITV>
bool
wrap_small_models(unsigned family) {
  const auto run =
    [family](Bounded_Integer_Type_Representation representation) {
      const ITV quadrant = wrap_integer_quadrant<ITV>(BITS_8, representation);
      const bool is_unsigned = representation == UNSIGNED;
      if (family == 0) {
        // Translated cells that do not cross a residue discontinuity.
        const std::array<int, 4> starts =
          is_unsigned ? std::array<int, 4>{{0, 16, 288, -480}}
                      : std::array<int, 4>{{-80, 16, 160, -480}};
        for (int start : starts) {
          if (!wrap_integer_model<ITV>(mpz_class(start), 17, BITS_8,
                                       representation, quadrant)) {
            return false;
          }
        }
      } else if (family == 1) {
        const std::array<int, 3> starts =
          is_unsigned ? std::array<int, 3>{{-12, 250, -270}}
                      : std::array<int, 3>{{120, -140, 380}};
        for (int start : starts) {
          if (!wrap_integer_model<ITV>(mpz_class(start), 23, BITS_8,
                                       representation, quadrant)) {
            return false;
          }
        }
      } else if (family == 2) {
        // Refinements are applied to wrapped values, not to old inputs.
        const std::array<int, 3> starts =
          is_unsigned ? std::array<int, 3>{{-12, 250, 506}}
                      : std::array<int, 3>{{120, -140, 376}};
        for (int start : starts) {
          const int lower = is_unsigned ? 0 : -128;
          for (int offset : {0, 40, 112, 224}) {
            const ITV context = wrap_integer_bounds<ITV>(
              mpz_class(lower + offset), mpz_class(lower + offset + 15));
            if (!wrap_integer_model<ITV>(mpz_class(start), 25, BITS_8,
                                         representation, context)) {
              return false;
            }
          }
        }
      } else if (family == 3) {
        // A complete-period endpoint equality is held separately. These
        // intervals strictly exceed a period and have many witnesses.
        for (int start : {-400, -128, 0, 64}) {
          for (unsigned span : {257U, 300U, 511U}) {
            if (!wrap_integer_model<ITV>(mpz_class(start), span, BITS_8,
                                         representation, quadrant)) {
              return false;
            }
          }
        }
      } else if (family == 4) {
        for (int start : {-768, -512, -256, 0, 256, 512, 768}) {
          if (!wrap_integer_model<ITV>(mpz_class(start), 0, BITS_8,
                                       representation, quadrant)) {
            return false;
          }
        }
      } else if (family == 5) {
        const std::array<int, 8> starts =
          is_unsigned
            ? std::array<int, 8>{{-257, -256, -1, 0, 255, 256, 511, 512}}
            : std::array<int, 8>{{-257, -129, -128, -1, 0, 127, 128, 255}};
        for (int start : starts) {
          if (!wrap_integer_model<ITV>(mpz_class(start), 0, BITS_8,
                                       representation, quadrant)) {
            return false;
          }
        }
      } else if (family == 6) {
        const int lower = is_unsigned ? 16 : -64;
        const int upper = is_unsigned ? 48 : 64;
        const ITV context =
          wrap_integer_bounds<ITV>(mpz_class(lower), mpz_class(upper));
        for (unsigned shape = 0; shape != 3; ++shape) {
          ITV actual(UNIVERSE);
          if (shape == 1) {
            actual.add_constraint(i_constraint(GREATER_OR_EQUAL, 1000));
          }
          if (shape == 2) {
            actual.add_constraint(i_constraint(LESS_OR_EQUAL, -1000));
          }
          actual.wrap_assign(BITS_8, representation, context);
          if (!actual.OK() || !context.contains(actual)) {
            return false;
          }
          for (int point = lower; point <= upper; ++point) {
            if (!actual.contains(ITV(point))) {
              return false;
            }
          }
        }
      } else if (family == 7) {
        const int lower = is_unsigned ? 3 : -23;
        const int upper = is_unsigned ? 19 : -3;
        const ITV context =
          wrap_integer_bounds<ITV>(mpz_class(lower), mpz_class(upper));
        const ITV saved_context(context);
        ITV actual(EMPTY);
        actual.wrap_assign(BITS_8, representation, context);
        if (!actual.OK() || !actual.is_empty()) {
          return false;
        }
        actual.assign(lower);
        actual.wrap_assign(BITS_8, representation, context);
        if (!actual.OK() || !actual.contains(ITV(lower))) {
          return false;
        }
        const ITV saved_actual(actual);
        actual.wrap_assign(BITS_8, representation, context);
        if (!actual.OK() || actual != saved_actual) {
          return false;
        }
        actual.assign(EMPTY);
        actual.wrap_assign(BITS_8, representation, context);
        return actual.OK() && actual.is_empty() && context == saved_context;
      }
      return true;
    };
  return run(UNSIGNED) && run(SIGNED_2_COMPLEMENT);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_native_translated_cells() {
  // The helper covers both target representations to compare shared
  // numerical cells without relying on either implementation as oracle.
  return wrap_small_models<Wrap_Native_Integer>(0);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_gmp_translated_cells() {
  return wrap_small_models<Integer_Interval>(0);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_native_discontinuity_witnesses() {
  return wrap_small_models<Wrap_Native_Integer>(1);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_gmp_discontinuity_witnesses() {
  return wrap_small_models<Integer_Interval>(1);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_native_post_image_refinements() {
  return wrap_small_models<Wrap_Native_Integer>(2);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_gmp_post_image_refinements() {
  return wrap_small_models<Integer_Interval>(2);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_native_multiple_period_witnesses() {
  return wrap_small_models<Wrap_Native_Integer>(3);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_gmp_multiple_period_witnesses() {
  return wrap_small_models<Integer_Interval>(3);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_native_period_origin_singletons() {
  return wrap_small_models<Wrap_Native_Integer>(4);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_gmp_period_origin_singletons() {
  return wrap_small_models<Integer_Interval>(4);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_native_sign_boundary_singletons() {
  return wrap_small_models<Wrap_Native_Integer>(5);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_gmp_sign_boundary_singletons() {
  return wrap_small_models<Integer_Interval>(5);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_native_unbounded_sources() {
  return wrap_small_models<Wrap_Native_Integer>(6);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_gmp_unbounded_sources() {
  return wrap_small_models<Integer_Interval>(6);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_native_empty_and_idempotent_histories() {
  return wrap_small_models<Wrap_Native_Integer>(7);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_gmp_empty_and_idempotent_histories() {
  return wrap_small_models<Integer_Interval>(7);
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_gmp_all_width_boundary_singletons() {
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const Integer_Interval target =
        wrap_integer_quadrant<Integer_Interval>(width, representation);
      const mpz_class lower = target.lower();
      const mpz_class upper = target.upper();
      const mpz_class period = upper - lower + 1;
      for (const mpz_class& value :
           {mpz_class(lower - 1), lower, upper, mpz_class(upper + 1),
            mpz_class(lower - period + 3), mpz_class(upper + period - 3)}) {
        if (!wrap_integer_model<Integer_Interval>(value, 0, width,
                                                  representation, target)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
integer_wrap_gmp_all_width_crossing_cells() {
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const Integer_Interval target =
        wrap_integer_quadrant<Integer_Interval>(width, representation);
      const mpz_class period = target.upper() - target.lower() + 1;
      for (int translation : {-2, 0, 2}) {
        const mpz_class first = target.upper() - 8 + translation * period;
        if (!wrap_integer_model<Integer_Interval>(first, 17, width,
                                                  representation, target)) {
          return false;
        }
      }
    }
  }
  return true;
}

// A period M=2^w contains every residue class.  These controls distinguish
// that fact from any precision claim for arbitrary real interval inputs.
/*!
  @verifies PPL-SPEC-001041
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001043
*/
template <typename ITV>
ITV
exact_period_source(const mpz_class& first, const mpz_class& period,
                    bool lower_open, bool upper_open) {
  const mpz_class last = first + period;
  ITV source;
  source.build(
    i_constraint(lower_open ? GREATER_THAN : GREATER_OR_EQUAL, first, true),
    i_constraint(upper_open ? LESS_THAN : LESS_OR_EQUAL, last, true));
  return source;
}

/*!
  @verifies PPL-SPEC-001041
  @verifies PPL-SPEC-001042
*/
template <typename ITV>
bool
exact_period_integer_witnesses(
  const mpz_class& first, Bounded_Integer_Type_Width width,
  Bounded_Integer_Type_Representation representation, const ITV& refinement,
  bool lower_open, bool upper_open, bool require_full_refinement) {
  mpz_class period(1);
  period <<= width;
  const ITV source =
    exact_period_source<ITV>(first, period, lower_open, upper_open);
  const ITV saved_source(source), saved_refinement(refinement);
  ITV result(source);
  result.wrap_assign(width, representation, refinement);
  if (!result.OK() || !refinement.contains(result) ||
      source != saved_source || refinement != saved_refinement) {
    return false;
  }
  if (require_full_refinement && result != refinement) {
    return false;
  }
  const std::array<mpz_class, 5> offsets{{mpz_class(0), mpz_class(1),
                                          mpz_class(period / 2),
                                          mpz_class(period - 1), period}};
  for (const mpz_class& offset : offsets) {
    if ((offset == 0 && lower_open) || (offset == period && upper_open)) {
      continue;
    }
    const mpz_class residue =
      wrap_model_residue(mpz_class(first + offset), width, representation);
    const ITV point_value(residue);
    if (refinement.contains(point_value) && !result.contains(point_value)) {
      nout << "exact-period wrap lost " << first + offset << " -> " << residue
           << ", result=" << result << endl;
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
exact_period_native_closed_integer_residue_ranges() {
  for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    const auto refinement =
      wrap_integer_quadrant<Wrap_Native_Integer>(BITS_8, representation);
    for (int first : {-384, -256, -1, 0, 32, 256, 511}) {
      if (!exact_period_integer_witnesses<Wrap_Native_Integer>(
            mpz_class(first), BITS_8, representation, refinement, false,
            false, true)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
exact_period_gmp_closed_ranges_at_every_supported_width() {
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    mpz_class period(1);
    period <<= width;
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const auto refinement =
        wrap_integer_quadrant<Integer_Interval>(width, representation);
      for (int translate : {-2, 0, 2}) {
        const mpz_class first = translate * period + 3;
        if (!exact_period_integer_witnesses<Integer_Interval>(
              first, width, representation, refinement, false, false, true)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
exact_period_rational_open_endpoints_preserve_integer_witnesses() {
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    mpz_class period(1);
    period <<= width;
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const auto refinement =
        wrap_integer_quadrant<Rational_Interval>(width, representation);
      for (unsigned flags = 0; flags != 4; ++flags) {
        const bool lower_open = (flags & 1U) != 0;
        const bool upper_open = (flags & 2U) != 0;
        if (!exact_period_integer_witnesses<Rational_Interval>(
              mpz_class(-period + 3), width, representation, refinement,
              lower_open, upper_open, !lower_open || !upper_open)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
exact_period_gmp_post_image_refinements_retain_every_residue() {
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const int low = representation == UNSIGNED ? 3 : -23;
      const int high = representation == UNSIGNED ? 19 : -3;
      const auto refinement = wrap_integer_bounds<Integer_Interval>(
        mpz_class(low), mpz_class(high));
      if (!exact_period_integer_witnesses<Integer_Interval>(
            mpz_class(0), width, representation, refinement, false, false,
            true)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001043 */
bool
exact_period_public_rational_box_closed_residue_ranges() {
  const Variable A(0);
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    mpz_class period(1);
    period <<= width;
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      for (int translate : {-1, 0, 1}) {
        const mpz_class first = translate * period + 3;
        Rational_Box actual(1);
        actual.set_interval(A, exact_period_source<Rational_Interval>(
                                 first, period, false, false));
        actual.wrap_assign(Variables_Set(A), width, representation,
                           OVERFLOW_WRAPS);
        const auto refinement =
          wrap_integer_quadrant<Rational_Interval>(width, representation);
        if (actual.is_empty() || !actual.OK() ||
            actual.get_interval(A) != refinement) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001043 */
bool
exact_period_public_open_box_sources_keep_concrete_modular_images() {
  const Variable A(0);
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    mpz_class period(1);
    period <<= width;
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      for (unsigned flags = 0; flags != 4; ++flags) {
        const bool lower_open = (flags & 1U) != 0;
        const bool upper_open = (flags & 2U) != 0;
        Rational_Box actual(1);
        actual.set_interval(
          A, exact_period_source<Rational_Interval>(mpz_class(0), period,
                                                    lower_open, upper_open));
        actual.wrap_assign(Variables_Set(A), width, representation,
                           OVERFLOW_WRAPS);
        const Rational_Interval result(actual.get_interval(A));
        const auto refinement =
          wrap_integer_quadrant<Rational_Interval>(width, representation);
        if (!actual.OK() || !refinement.contains(result)) {
          return false;
        }
        // The interior integer1 is present for every endpoint policy.
        const mpz_class one(1);
        const mpz_class residue =
          wrap_model_residue(one, width, representation);
        if (!result.contains(Rational_Interval(residue))) {
          return false;
        }
        if ((!lower_open || !upper_open) && result != refinement) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001042 */
bool
exact_period_stock_dyadic_policy_residue_witnesses() {
  for (auto width : {BITS_8, BITS_16}) {
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const BOX_INSTANCE refinement =
        wrap_integer_quadrant<BOX_INSTANCE>(width, representation);
      for (unsigned flags = 0; flags != 4; ++flags) {
        if (!exact_period_integer_witnesses<BOX_INSTANCE>(
              mpz_class(3), width, representation, refinement,
              (flags & 1U) != 0, (flags & 2U) != 0, flags != 3)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001041
    @verifies PPL-SPEC-001043 */
bool
exact_period_public_box_constraint_refinements_keep_literal_ranges() {
  const Variable A(0);
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    mpz_class period(1);
    period <<= width;
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const int low = representation == UNSIGNED ? 3 : -23;
      const int high = representation == UNSIGNED ? 19 : -3;
      Constraint_System constraints;
      constraints.insert(A >= low);
      constraints.insert(A <= high);
      Rational_Box actual(1);
      actual.set_interval(A, exact_period_source<Rational_Interval>(
                               mpz_class(0), period, false, false));
      actual.wrap_assign(Variables_Set(A), width, representation,
                         OVERFLOW_WRAPS, &constraints);
      const auto literal = wrap_integer_bounds<Rational_Interval>(
        mpz_class(low), mpz_class(high));
      if (!actual.OK() || actual.is_empty() ||
          actual.get_interval(A) != literal) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(integer_width_and_overflow_policies_preserve_exact_residue_limits);
DO_TEST(configured_interval_limits_and_empty_variable_set_are_portable);
DO_TEST(integer_wrap_native_translated_cells);
DO_TEST(integer_wrap_gmp_translated_cells);
DO_TEST(integer_wrap_native_discontinuity_witnesses);
DO_TEST(integer_wrap_gmp_discontinuity_witnesses);
DO_TEST(integer_wrap_native_post_image_refinements);
DO_TEST(integer_wrap_gmp_post_image_refinements);
DO_TEST(integer_wrap_native_multiple_period_witnesses);
DO_TEST(integer_wrap_gmp_multiple_period_witnesses);
DO_TEST(integer_wrap_native_period_origin_singletons);
DO_TEST(integer_wrap_gmp_period_origin_singletons);
DO_TEST(integer_wrap_native_sign_boundary_singletons);
DO_TEST(integer_wrap_gmp_sign_boundary_singletons);
DO_TEST(integer_wrap_native_unbounded_sources);
DO_TEST(integer_wrap_gmp_unbounded_sources);
DO_TEST(integer_wrap_native_empty_and_idempotent_histories);
DO_TEST(integer_wrap_gmp_empty_and_idempotent_histories);
DO_TEST(integer_wrap_gmp_all_width_boundary_singletons);
DO_TEST(integer_wrap_gmp_all_width_crossing_cells);
DO_TEST(exact_period_native_closed_integer_residue_ranges);
DO_TEST(exact_period_gmp_closed_ranges_at_every_supported_width);
DO_TEST(exact_period_rational_open_endpoints_preserve_integer_witnesses);
DO_TEST(exact_period_gmp_post_image_refinements_retain_every_residue);
DO_TEST(exact_period_public_rational_box_closed_residue_ranges);
DO_TEST(exact_period_public_open_box_sources_keep_concrete_modular_images);
DO_TEST(exact_period_stock_dyadic_policy_residue_witnesses);
DO_TEST(exact_period_public_box_constraint_refinements_keep_literal_ranges);
END_MAIN

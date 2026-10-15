/* Test Box wrapping with bounds wider than Coefficient.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include "Integer_Interval.hh"
#include <array>
#include <initializer_list>

namespace {

Rational_Interval quadrant(Bounded_Integer_Type_Width width,
                           Bounded_Integer_Type_Representation representation) {
  mpz_class lo(0), hi(1);
  mpz_mul_2exp(hi.get_mpz_t(), hi.get_mpz_t(),
               representation == UNSIGNED ? width : width - 1);
  if (representation == SIGNED_2_COMPLEMENT) lo = -hi;
  --hi;
  Rational_Interval result;
  result.build(i_constraint(GREATER_OR_EQUAL, lo), i_constraint(LESS_OR_EQUAL, hi));
  return result;
}

bool test01() {
  const Variable A(0);
  const Variables_Set vars(A);
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}) {
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      const Rational_Interval limits = quadrant(width, representation);
      for (auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED, OVERFLOW_IMPOSSIBLE}) {
        Rational_Box universe(1);
        universe.wrap_assign(vars, width, representation, overflow);
        if (universe.is_empty() || universe.get_interval(A) != limits) return false;
        Rational_Box empty(1, EMPTY);
        empty.wrap_assign(vars, width, representation, overflow);
        if (!empty.is_empty()) return false;
        // max + 1 fits GMP even in a checked-int8 Coefficient build.
        const mpq_class above = limits.upper() + 1;
        Rational_Box point(1);
        point.set_interval(A, Rational_Interval(above));
        point.wrap_assign(vars, width, representation, overflow);
        if (overflow == OVERFLOW_WRAPS) {
          if (point.is_empty() || !point.get_interval(A).is_singleton()
              || point.get_interval(A).lower() != limits.lower()) return false;
        }
        else if (overflow == OVERFLOW_UNDEFINED) {
          if (point.is_empty() || point.get_interval(A) != limits) return false;
        }
        else if (!point.is_empty()) return false;
        Constraint_System cs;
        cs.insert(A >= 0);
        Rational_Box refined(1);
        refined.wrap_assign(vars, width, representation, overflow, &cs);
        Rational_Interval nonnegative(limits);
        nonnegative.add_constraint(i_constraint(GREATER_OR_EQUAL, 0));
        // The existing constraint-assisted undefined-overflow path forgets
        // the coordinate when overflow can occur. Preserve that contract.
        if (overflow == OVERFLOW_UNDEFINED) {
          if (!refined.is_universe()) return false;
        }
        else if (refined.is_empty() || refined.get_interval(A) != nonnegative)
          return false;
      }
    }
  }
  return true;
}

bool test02() {
  const Variable A(0);
  for (auto width : {BITS_8, BITS_16, BITS_32, BITS_64}) {
    for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
      BOX_INSTANCE expected;
      expected.assign(quadrant(width, representation));
      for (auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED, OVERFLOW_IMPOSSIBLE}) {
        TBox box(1);
        box.wrap_assign(Variables_Set(A), width, representation, overflow);
        if (box.is_empty() || box.get_interval(A) != expected) return false;
      }
    }
  }
  // An empty variable set only applies its constraints, without constructing
  // huge integer limits. Dimension mismatch still throws before refinement.
  Constraint_System cs;
  cs.insert(Linear_Expression(0) == 1);
  Rational_Box box(1);
  box.wrap_assign(Variables_Set(), BITS_128, UNSIGNED, OVERFLOW_WRAPS, &cs);
  if (!box.is_empty()) return false;
  bool rejected = false;
  try { box.wrap_assign(Variables_Set(Variable(1)), BITS_128, UNSIGNED,
                         OVERFLOW_WRAPS); }
  catch (const std::invalid_argument&) { rejected = true; }
  return rejected;
}


using Wrap_Native_Integer = Interval<int, Integer_Interval_Info>;

template <typename ITV>
ITV
wrap_integer_bounds(const mpz_class& lower, const mpz_class& upper) {
  ITV result;
  result.build(i_constraint(GREATER_OR_EQUAL, lower, true),
               i_constraint(LESS_OR_EQUAL, upper, true));
  return result;
}

mpz_class
wrap_model_residue(const mpz_class& source, Bounded_Integer_Type_Width width,
                   Bounded_Integer_Type_Representation representation) {
  mpz_class period(1);
  period <<= width;
  mpz_class residue;
  mpz_fdiv_r(residue.get_mpz_t(), source.get_mpz_t(), period.get_mpz_t());
  if (representation == SIGNED_2_COMPLEMENT && residue >= period/2) {
    residue -= period;
  }
  return residue;
}

template <typename ITV>
ITV
wrap_integer_quadrant(Bounded_Integer_Type_Width width,
                      Bounded_Integer_Type_Representation representation) {
  mpz_class upper(1);
  upper <<= representation == UNSIGNED ? width : width - 1;
  const mpz_class lower = representation == UNSIGNED ? mpz_class(0)
                                                    : mpz_class(-upper);
  --upper;
  return wrap_integer_bounds<ITV>(lower, upper);
}

// Model only integer inputs and closed, integral refinements inside the
// target quadrant. Every enumerated modular image is a soundness witness;
// no best-hull promise is imposed on general real-interval wrapping.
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
  if (!actual.OK() || !refinement.contains(actual)
      || refinement != saved_refinement || donor != saved_donor) {
    return false;
  }
  for (unsigned i = 0; i <= span; ++i) {
    const mpz_class old_value = first + i;
    const mpz_class residue = wrap_model_residue(old_value, width, representation);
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

template <typename ITV>
bool
wrap_small_models(unsigned family) {
  const auto run = [family](Bounded_Integer_Type_Representation representation) {
    const ITV quadrant = wrap_integer_quadrant<ITV>(BITS_8, representation);
    const bool is_unsigned = representation == UNSIGNED;
    if (family == 0) {
      // Translated cells that do not cross a residue discontinuity.
      const std::array<int, 4> starts = is_unsigned
        ? std::array<int, 4>{{0,16,288,-480}}
        : std::array<int, 4>{{-80,16,160,-480}};
      for (int start : starts) {
        if (!wrap_integer_model<ITV>(mpz_class(start), 17, BITS_8,
                                     representation, quadrant)) return false;
      }
    }
    else if (family == 1) {
      const std::array<int, 3> starts = is_unsigned
        ? std::array<int, 3>{{-12,250,-270}}
        : std::array<int, 3>{{120,-140,380}};
      for (int start : starts) {
        if (!wrap_integer_model<ITV>(mpz_class(start), 23, BITS_8,
                                     representation, quadrant)) return false;
      }
    }
    else if (family == 2) {
      // Refinements are applied to wrapped values, not to old inputs.
      const std::array<int, 3> starts = is_unsigned
        ? std::array<int, 3>{{-12,250,506}}
        : std::array<int, 3>{{120,-140,376}};
      for (int start : starts) {
        const int lower = is_unsigned ? 0 : -128;
        for (int offset : {0,40,112,224}) {
          const ITV context = wrap_integer_bounds<ITV>(mpz_class(lower+offset),
                                                       mpz_class(lower+offset+15));
          if (!wrap_integer_model<ITV>(mpz_class(start), 25, BITS_8,
                                       representation, context)) return false;
        }
      }
    }
    else if (family == 3) {
      // A complete-period endpoint equality is held separately. These
      // intervals strictly exceed a period and have many witnesses.
      for (int start : {-400,-128,0,64}) {
        for (unsigned span : {257U,300U,511U}) {
          if (!wrap_integer_model<ITV>(mpz_class(start), span, BITS_8,
                                       representation, quadrant)) return false;
        }
      }
    }
    else if (family == 4) {
      for (int start : {-768,-512,-256,0,256,512,768}) {
        if (!wrap_integer_model<ITV>(mpz_class(start), 0, BITS_8,
                                     representation, quadrant)) return false;
      }
    }
    else if (family == 5) {
      const std::array<int, 8> starts = is_unsigned
        ? std::array<int, 8>{{-257,-256,-1,0,255,256,511,512}}
        : std::array<int, 8>{{-257,-129,-128,-1,0,127,128,255}};
      for (int start : starts) {
        if (!wrap_integer_model<ITV>(mpz_class(start), 0, BITS_8,
                                     representation, quadrant)) return false;
      }
    }
    else if (family == 6) {
      const int lower = is_unsigned ? 16 : -64;
      const int upper = is_unsigned ? 48 : 64;
      const ITV context = wrap_integer_bounds<ITV>(mpz_class(lower),mpz_class(upper));
      for (unsigned shape = 0; shape != 3; ++shape) {
        ITV actual(UNIVERSE);
        if (shape == 1) actual.add_constraint(i_constraint(GREATER_OR_EQUAL, 1000));
        if (shape == 2) actual.add_constraint(i_constraint(LESS_OR_EQUAL, -1000));
        actual.wrap_assign(BITS_8, representation, context);
        if (!actual.OK() || !context.contains(actual)) return false;
        for (int point = lower; point <= upper; ++point) {
          if (!actual.contains(ITV(point))) return false;
        }
      }
    }
    else if (family == 7) {
      const int lower = is_unsigned ? 3 : -23;
      const int upper = is_unsigned ? 19 : -3;
      const ITV context = wrap_integer_bounds<ITV>(mpz_class(lower),mpz_class(upper));
      const ITV saved_context(context);
      ITV actual(EMPTY);
      actual.wrap_assign(BITS_8, representation, context);
      if (!actual.OK() || !actual.is_empty()) return false;
      actual.assign(lower);
      actual.wrap_assign(BITS_8, representation, context);
      if (!actual.OK() || !actual.contains(ITV(lower))) return false;
      const ITV saved_actual(actual);
      actual.wrap_assign(BITS_8, representation, context);
      if (!actual.OK() || actual != saved_actual) return false;
      actual.assign(EMPTY);
      actual.wrap_assign(BITS_8, representation, context);
      return actual.OK() && actual.is_empty() && context == saved_context;
    }
    return true;
  };
  return run(UNSIGNED) && run(SIGNED_2_COMPLEMENT);
}

bool integer_wrap_native_translated_cells() {
  // The helper covers both target representations to compare shared
  // numerical cells without relying on either implementation as oracle.
  return wrap_small_models<Wrap_Native_Integer>(0);
}
bool integer_wrap_gmp_translated_cells() {
  return wrap_small_models<Integer_Interval>(0);
}
bool integer_wrap_native_discontinuity_witnesses() {
  return wrap_small_models<Wrap_Native_Integer>(1);
}
bool integer_wrap_gmp_discontinuity_witnesses() {
  return wrap_small_models<Integer_Interval>(1);
}
bool integer_wrap_native_post_image_refinements() {
  return wrap_small_models<Wrap_Native_Integer>(2);
}
bool integer_wrap_gmp_post_image_refinements() {
  return wrap_small_models<Integer_Interval>(2);
}
bool integer_wrap_native_multiple_period_witnesses() {
  return wrap_small_models<Wrap_Native_Integer>(3);
}
bool integer_wrap_gmp_multiple_period_witnesses() {
  return wrap_small_models<Integer_Interval>(3);
}
bool integer_wrap_native_period_origin_singletons() {
  return wrap_small_models<Wrap_Native_Integer>(4);
}
bool integer_wrap_gmp_period_origin_singletons() {
  return wrap_small_models<Integer_Interval>(4);
}
bool integer_wrap_native_sign_boundary_singletons() {
  return wrap_small_models<Wrap_Native_Integer>(5);
}
bool integer_wrap_gmp_sign_boundary_singletons() {
  return wrap_small_models<Integer_Interval>(5);
}
bool integer_wrap_native_unbounded_sources() {
  return wrap_small_models<Wrap_Native_Integer>(6);
}
bool integer_wrap_gmp_unbounded_sources() {
  return wrap_small_models<Integer_Interval>(6);
}
bool integer_wrap_native_empty_and_idempotent_histories() {
  return wrap_small_models<Wrap_Native_Integer>(7);
}
bool integer_wrap_gmp_empty_and_idempotent_histories() {
  return wrap_small_models<Integer_Interval>(7);
}

bool
integer_wrap_gmp_all_width_boundary_singletons() {
  for (auto width : {BITS_8,BITS_16,BITS_32,BITS_64,BITS_128}) {
    for (auto representation : {UNSIGNED,SIGNED_2_COMPLEMENT}) {
      const Integer_Interval target = wrap_integer_quadrant<Integer_Interval>(
        width,representation);
      const mpz_class lower = target.lower();
      const mpz_class upper = target.upper();
      const mpz_class period = upper-lower+1;
      for (const mpz_class& value : {mpz_class(lower-1),lower,upper,
             mpz_class(upper+1),mpz_class(lower-period+3),
             mpz_class(upper+period-3)}) {
        if (!wrap_integer_model<Integer_Interval>(value,0,width,representation,
                                                   target)) return false;
      }
    }
  }
  return true;
}

bool
integer_wrap_gmp_all_width_crossing_cells() {
  for (auto width : {BITS_8,BITS_16,BITS_32,BITS_64,BITS_128}) {
    for (auto representation : {UNSIGNED,SIGNED_2_COMPLEMENT}) {
      const Integer_Interval target = wrap_integer_quadrant<Integer_Interval>(
        width,representation);
      const mpz_class period = target.upper()-target.lower()+1;
      for (int translation : {-2,0,2}) {
        const mpz_class first = target.upper()-8+translation*period;
        if (!wrap_integer_model<Integer_Interval>(first,17,width,representation,
                                                   target)) return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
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
END_MAIN

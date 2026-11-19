/* Test consuming Grid batch insertion and failure cleanup.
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
#include "boxallocationfixture.hh"
#include <sstream>
#include <utility>

namespace {
/* @verifies PPL-SPEC-001276 */
using Cgs_Add = void (Grid::*)(Congruence_System&&);
/* @verifies PPL-SPEC-001272 */
using Ggs_Add = void (Grid::*)(Grid_Generator_System&&);
static_assert(requires { static_cast<Cgs_Add>(&Grid::add_congruences); });
static_assert(requires { static_cast<Ggs_Add>(&Grid::add_grid_generators); });

/* @verifies PPL-SPEC-001272
   @verifies PPL-SPEC-001276 */
template <class T>
std::string encoding(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}
/* @verifies PPL-SPEC-001272
   @verifies PPL-SPEC-001276
   @verifies PPL-SPEC-001282
   @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001303
   @verifies PPL-SPEC-001307
   @verifies PPL-SPEC-001308
   @verifies PPL-SPEC-001309
   @verifies PPL-SPEC-001310 */
Grid integer_plane(Representation rep) {
  Grid_Generator_System gs(rep);
  gs.insert(grid_point(0*Variable(1)));
  gs.insert(parameter(Variable(0)));
  gs.insert(parameter(Variable(1)));
  return Grid(gs);
}
/* @verifies PPL-SPEC-001272
   @verifies PPL-SPEC-001276 */
Congruence_System restrictions(Representation rep) {
  Congruence_System cs(rep);
  cs.insert(Variable(0) == Variable(1));
  cs.insert((Variable(0) %= 0) / 2);
  return cs;
}
/* @verifies PPL-SPEC-001272
   @verifies PPL-SPEC-001276
   @verifies PPL-SPEC-001282
   @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001303 */
Grid_Generator_System images(Representation rep) {
  Grid_Generator_System gs(rep);
  gs.insert(grid_point(2*Variable(0) + 3*Variable(1), 2));
  gs.insert(parameter(Variable(0), 2));
  gs.insert(grid_line(Variable(1)));
  return gs;
}
/*! @verifies PPL-SPEC-001276
    @verifies PPL-SPEC-001272 */
bool geometry_storage_caches_and_const_rvalues() {
  const Variable a(0), b(1);
  Grid_Generator_System diagonal;
  diagonal.insert(grid_point(0*b));
  diagonal.insert(parameter(2*a + 2*b));
  const Grid restricted(diagonal);
  Grid_Generator_System half_plane;
  half_plane.insert(grid_point(0*b));
  half_plane.insert(parameter(a, 2));
  half_plane.insert(grid_line(b));
  const Grid enlarged(half_plane);
  for (Representation from : {DENSE, SPARSE})
    for (Representation to : {DENSE, SPARSE})
      for (unsigned cache = 0; cache != 3; ++cache) {
        const auto input = restrictions(from);
        const auto before = encoding(input);
        Grid seed = integer_plane(to);
        if (cache == 1) (void)seed.minimized_congruences();
        if (cache == 2) (void)seed.minimized_grid_generators();
        Grid result(seed), preserved(seed), const_rvalue(seed);
        Congruence_System donor(input);
        result.add_congruences(std::move(donor));
        preserved.add_congruences(input);
        const_rvalue.add_congruences(std::move(input));
        if (result != restricted || preserved != restricted
            || const_rvalue != restricted || encoding(input) != before
            || !result.OK()) return false;
        for (bool empty : {false, true}) {
          Grid initial = empty ? Grid(2, EMPTY) : seed;
          const auto rows = images(from);
          const auto saved = encoding(rows);
          Grid actual(initial), copied(initial), const_copy(initial);
          Grid_Generator_System owned(rows);
          actual.add_grid_generators(std::move(owned));
          copied.add_grid_generators(rows);
          const_copy.add_grid_generators(std::move(rows));
          if (actual != enlarged || copied != enlarged || const_copy != enlarged
              || encoding(rows) != saved || !actual.OK()) return false;
        }
        Congruence_System lower(from);
        lower.insert((a %= 0) / 2);
        Grid copied_lower(seed), moved_lower(seed);
        copied_lower.add_congruences(lower);
        moved_lower.add_congruences(std::move(lower));
        if (moved_lower != copied_lower) return false;
        Grid_Generator_System lower_gs(from);
        lower_gs.insert(grid_point(a, 2));
        Grid copied_gs(seed), moved_gs(seed);
        copied_gs.add_grid_generators(lower_gs);
        moved_gs.add_grid_generators(std::move(lower_gs));
        if (copied_gs != moved_gs) return false;
        for (bool half_step : {false, true}) {
          Grid_Generator_System additions(from), expected_rows(to);
          additions.insert(grid_line(b));
          expected_rows.insert(grid_point(0*b));
          expected_rows.insert(grid_line(b));
          if (half_step) additions.insert(parameter(a, 2));
          expected_rows.insert(parameter(a, half_step ? 2 : 1));
          Grid point_free(seed);
          point_free.add_grid_generators(std::move(additions));
          if (point_free != Grid(expected_rows) || !point_free.OK()) return false;
        }
      }
  return true;
}
/*! @verifies PPL-SPEC-001276
    @verifies PPL-SPEC-001272 */
bool empty_zero_dimension_and_rejections() {
  for (Representation rep : {DENSE, SPARSE})
    for (bool empty : {false, true}) {
      Grid seed = empty ? Grid(2, EMPTY) : integer_plane(rep);
      Grid a(seed), b(seed);
      Congruence_System cs(rep); cs.set_space_dimension(2);
      Grid_Generator_System gs(2, rep);
      a.add_congruences(std::move(cs));
      b.add_grid_generators(std::move(gs));
      if (a != seed || b != seed) return false;
      for (bool no_rows : {false, true}) {
        Grid target(seed);
        const auto before = encoding(target);
        Congruence_System bad(rep);
        if (!no_rows) bad.insert(Variable(2) == 0);
        bad.set_space_dimension(3);
        bool caught = false;
        try { target.add_congruences(std::move(bad)); }
        catch (const std::invalid_argument&) { caught = true; }
        if (!caught || encoding(target) != before) return false;
        Grid_Generator_System bad_gs(3, rep);
        if (!no_rows) bad_gs.insert(grid_point(Variable(2)));
        caught = false;
        try { target.add_grid_generators(std::move(bad_gs)); }
        catch (const std::invalid_argument&) { caught = true; }
        if (!caught || encoding(target) != before) return false;
      }
      for (bool false_constraint : {false, true}) {
        Grid zero(0, empty ? EMPTY : UNIVERSE);
        Congruence_System constant(rep);
        constant.insert(Linear_Expression(false_constraint ? 1 : 0) == 0);
        zero.add_congruences(std::move(constant));
        if (zero != Grid(0, empty || false_constraint ? EMPTY : UNIVERSE))
          return false;
      }
      Grid zero(0, empty ? EMPTY : UNIVERSE);
      Grid_Generator_System point(rep);
      point.insert(grid_point(Linear_Expression(0)));
      zero.add_grid_generators(std::move(point));
      if (zero != Grid(0, UNIVERSE)) return false;
      Grid_Generator_System lines(rep);
      lines.insert(grid_line(Variable(0)));
      Grid without_points(2, EMPTY);
      bool caught = false;
      try { without_points.add_grid_generators(std::move(lines)); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught) return false;
    }
  return true;
}
/*! @verifies PPL-SPEC-001276
    @verifies PPL-SPEC-001272 */
bool divisor_rescaling_and_latent_inconsistency() {
  const Variable a(0), b(1);
  Grid_Generator_System expected_rows;
  expected_rows.insert(grid_point(0*b));
  expected_rows.insert(parameter(a, 6));
  expected_rows.insert(grid_line(b));
  const Grid expected_scaled(expected_rows);
  const Grid expected_image(images(SPARSE));
  for (Representation from : {DENSE, SPARSE})
    for (Representation to : {DENSE, SPARSE}) {
      Grid_Generator_System thirds(to);
      thirds.insert(grid_point(0*b));
      thirds.insert(parameter(a, 3));
      thirds.insert(parameter(b, 3));
      Grid scaled(thirds);
      auto incoming = images(from);
      scaled.add_grid_generators(std::move(incoming));
      if (scaled != expected_scaled) return false;
      Congruence_System contradiction(to);
      contradiction.insert(a == 0);
      contradiction.insert(a == 1);
      contradiction.set_space_dimension(2);
      Grid latent(contradiction), constrained(latent), generated(latent);
      auto cs = restrictions(from);
      constrained.add_congruences(std::move(cs));
      if (constrained != Grid(2, EMPTY)) return false;
      auto gs = images(from);
      generated.add_grid_generators(std::move(gs));
      if (generated != expected_image) return false;
      Grid_Generator_System lines(from);
      lines.insert(grid_line(b));
      bool caught = false;
      try { latent.add_grid_generators(std::move(lines)); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught) return false;
    }
  return true;
}


/* @verifies PPL-SPEC-001249
   @verifies PPL-SPEC-001282
   @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001301
   @verifies PPL-SPEC-001303
   @verifies PPL-SPEC-001307
   @verifies PPL-SPEC-001308
   @verifies PPL-SPEC-001309
   @verifies PPL-SPEC-001310 */
void warm_caller(Grid& g, unsigned cache) {
  if (cache == 1) (void)g.minimized_grid_generators();
  else if (cache == 2) (void)g.minimized_congruences();
}

/*! @verifies PPL-SPEC-001291
    @verifies PPL-SPEC-001292 */
bool consuming_affine_callers_preserve_values() {
  const Variable a(0), b(1);
  for (Representation rep : {DENSE, SPARSE})
    for (unsigned cache = 0; cache != 3; ++cache) {
      Grid_Generator_System diagonal(rep), image_rows(rep), line_rows(rep);
      diagonal.insert(grid_point(0*b));
      diagonal.insert(parameter(2*a + 2*b));
      image_rows.insert(grid_point(0*b));
      image_rows.insert(parameter(4*a + 2*b));
      line_rows.insert(grid_point(0*b));
      line_rows.insert(grid_line(a));
      Grid image(diagonal), preimage(diagonal);
      warm_caller(image, cache); warm_caller(preimage, cache);
      image.generalized_affine_image(a, EQUAL, 2*b);
      preimage.generalized_affine_preimage(a, EQUAL, 2*b);
      if (image != Grid(image_rows) || preimage != Grid(line_rows)) return false;
      Congruence_System sum(rep), difference(rep), integral_sum(rep);
      sum.insert((a+b %= 0) / 2);
      difference.insert((a-b %= 0) / 2);
      integral_sum.insert((a+b %= 0) / 1);
      Grid overlapping_image = integer_plane(rep);
      Grid overlapping_preimage(sum);
      warm_caller(overlapping_image, cache);
      warm_caller(overlapping_preimage, cache);
      overlapping_image.generalized_affine_image(a+b, EQUAL, a-b);
      overlapping_preimage.generalized_affine_preimage(a+b, EQUAL, a-b);
      if (overlapping_image != Grid(integral_sum)
          || overlapping_preimage != Grid(difference)
          || !image.OK() || !preimage.OK()
          || !overlapping_image.OK() || !overlapping_preimage.OK()) return false;
    }
  return true;
}

/*! @verifies PPL-SPEC-001282
    @verifies PPL-SPEC-001285
    @verifies PPL-SPEC-001303 */
bool consuming_join_time_and_context_callers_preserve_values() {
  const Variable a(0), b(1);
  for (Representation from : {DENSE, SPARSE})
    for (Representation to : {DENSE, SPARSE})
      for (unsigned cache = 0; cache != 3; ++cache) {
        const Grid added(images(from));
        Grid joined = integer_plane(to);
        warm_caller(joined, cache);
        joined.upper_bound_assign(added);
        if (joined != added) return false;
        Grid self(joined);
        self.upper_bound_assign(self);
        if (self != joined) return false;
        Grid_Generator_System rates(from), expected(to), origin(to);
        rates.insert(grid_point(a, 3));
        rates.insert(parameter(a, 2)); rates.insert(grid_line(b));
        expected.insert(grid_point(0*b));
        expected.insert(parameter(a, 6)); expected.insert(grid_line(b));
        origin.insert(grid_point(0*b));
        const Grid rate(rates);
        Grid elapsed(origin);
        warm_caller(elapsed, cache);
        elapsed.time_elapse_assign(rate);
        if (elapsed != Grid(expected) || rate != Grid(rates)) return false;
        Grid self_time = integer_plane(to);
        self_time.time_elapse_assign(self_time);
        if (self_time != integer_plane(to)) return false;
        Congruence_System lhs(to), rhs(from);
        lhs.insert((a %= 0) / 2); lhs.insert(b == 0);
        rhs.insert(a == 0); rhs.insert((b %= 0) / 2);
        const Grid original(lhs), context(rhs);
        Grid reduced(original), intersection(original);
        intersection.intersection_assign(context);
        warm_caller(reduced, cache);
        if (!reduced.simplify_using_context_assign(context)
            || !reduced.contains(original)) return false;
        reduced.intersection_assign(context);
        if (reduced != intersection || !joined.OK() || !elapsed.OK()
            || !reduced.OK()) return false;
      }
  return true;
}

/*! @verifies PPL-SPEC-001249
    @verifies PPL-SPEC-001301 */
bool consuming_integer_and_expansion_callers_preserve_values() {
  const Variable a(0), b(1), c(2), d(3);
  for (Representation rep : {DENSE, SPARSE})
    for (unsigned cache = 0; cache != 3; ++cache) {
      Grid_Generator_System fractional(rep);
      fractional.insert(grid_point(a, 2));
      fractional.insert(parameter(b));
      Grid no_integer(fractional);
      fractional.insert(parameter(a, 2));
      Grid has_integer(fractional);
      warm_caller(no_integer, cache); warm_caller(has_integer, cache);
      if (no_integer.contains_integer_point()
          || !has_integer.contains_integer_point()) return false;
      Congruence_System input(rep), expected(rep);
      input.insert((a-b %= 0) / 2);
      expected.insert((a-b %= 0) / 2);
      expected.insert((c-b %= 0) / 2);
      expected.insert((d-b %= 0) / 2);
      Grid expanded(input);
      warm_caller(expanded, cache);
      expanded.expand_space_dimension(a, 2);
      if (expanded != Grid(expected) || !expanded.OK()) return false;
    }
  return true;
}

/*! @verifies PPL-SPEC-001307
    @verifies PPL-SPEC-001308
    @verifies PPL-SPEC-001309
    @verifies PPL-SPEC-001310 */
bool consuming_widening_callers_preserve_values_and_tokens() {
  const Variable a(0), b(1);
  for (Representation from : {DENSE, SPARSE})
    for (Representation to : {DENSE, SPARSE})
      for (unsigned cache = 0; cache != 3; ++cache) {
        Grid_Generator_System coarse(from);
        coarse.insert(grid_point(0*b));
        coarse.insert(parameter(2*a)); coarse.insert(parameter(2*b));
        const Grid y(coarse);
        Congruence_System limits(from);
        limits.insert((a %= 0) / 1); limits.set_space_dimension(2);
        for (unsigned op = 0; op != 6; ++op)
          for (unsigned supplied : {0U, 1U}) {
            Grid target = integer_plane(to);
            warm_caller(target, cache);
            unsigned tokens = supplied;
            switch (op) {
            case 0: target.congruence_widening_assign(y, &tokens); break;
            case 1: target.generator_widening_assign(y, &tokens); break;
            case 2: target.widening_assign(y, &tokens); break;
            case 3: target.limited_congruence_extrapolation_assign(y, limits, &tokens); break;
            case 4: target.limited_generator_extrapolation_assign(y, limits, &tokens); break;
            default: target.limited_extrapolation_assign(y, limits, &tokens); break;
            }
            const Grid expected = supplied ? integer_plane(to)
                                  : op < 3 ? Grid(2) : Grid(limits);
            if (target != expected || tokens != 0 || !target.OK()) return false;
          }
        Grid_Generator_System partly_coarse(from);
        partly_coarse.insert(grid_point(0*b));
        partly_coarse.insert(parameter(2*a));
        partly_coarse.insert(parameter(b));
        Congruence_System stable(to);
        stable.insert((b %= 0) / 1);
        for (unsigned op = 0; op != 3; ++op) {
          Grid target = integer_plane(to);
          warm_caller(target, cache);
          const Grid subset(partly_coarse);
          if (op == 0) target.congruence_widening_assign(subset);
          else if (op == 1) target.generator_widening_assign(subset);
          else target.widening_assign(subset);
          if (target != Grid(stable) || !target.OK()) return false;
        }
      }
  return true;
}

/*! @verifies PPL-SPEC-001276
    @verifies PPL-SPEC-001272 */
bool allocation_failures_leave_destructible_owners() {
  for (Representation rep : {DENSE, SPARSE})
    for (bool generators : {false, true}) {
      const Grid seed = integer_plane(rep);
      const auto input_cs = restrictions(rep);
      const auto input_gs = images(rep);
      Grid expected(seed);
      // Warm temporary pools before observing resources acquired by the call.
      if (generators) {
        auto warm = input_gs;
        expected.add_grid_generators(std::move(warm));
      }
      else {
        auto warm = input_cs;
        expected.add_congruences(std::move(warm));
      }
      bool completed = false;
      for (long failure = 0; !completed && failure != 256; ++failure) {
        {
          Grid target(seed);
          Congruence_System cs(input_cs);
          Grid_Generator_System gs(input_gs);
          {
            Box_Allocation::Observe observe;
            Box_Allocation::fail_after = failure;
            try {
              if (generators) target.add_grid_generators(std::move(gs));
              else target.add_congruences(std::move(cs));
              completed = true;
            }
            catch (const std::bad_alloc&) {}
            Box_Allocation::fail_after = -1;
          }
          if (completed && (target != expected || !target.OK())) return false;
        }
        if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0)
          return false;
      }
      if (!completed) return false;
    }
  return true;
}
}
BEGIN_MAIN
DO_TEST(geometry_storage_caches_and_const_rvalues);
DO_TEST(empty_zero_dimension_and_rejections);
DO_TEST(divisor_rescaling_and_latent_inconsistency);
DO_TEST(consuming_affine_callers_preserve_values);
DO_TEST(consuming_join_time_and_context_callers_preserve_values);
DO_TEST(consuming_integer_and_expansion_callers_preserve_values);
DO_TEST(consuming_widening_callers_preserve_values_and_tokens);
DO_TEST(allocation_failures_leave_destructible_owners);
END_MAIN

/* Box construction from independently modeled numerical domains.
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
#include <utility>
#include "boxconversionoracle.hh"
#include "boxallocationfixture.hh"
#include "polyhedroncachefixture.hh"
#include <limits>

namespace {

using namespace Box_Conversion_Oracle;
/*!
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001045
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
  @verifies PPL-SPEC-001051
*/
using B = Rational_Box;
/*!
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001045
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
  @verifies PPL-SPEC-001051
*/
const Complexity_Class complexities[] = {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY,
                                         POLYNOMIAL_COMPLEXITY};

/*!
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001045
  @verifies PPL-SPEC-001046
*/
template <typename F>
bool
rejects(F construct) {
  try {
    construct();
  } catch (const std::invalid_argument&) {
    return true;
  }
  return false;
}

/*! @verifies PPL-SPEC-001044 Checks unary rational conjunctions, strict
 * bounds, constants, contradictions, dimensions and both const-source
 * overloads. */
bool
constraint_conjunctions() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const auto& rows : unary_rows(n)) {
      const Constraint_System cs = constraints(n, rows);
      const std::string saved = record(cs);
      const Product expected = projection(n, rows);
      B ordinary(cs), recycled(std::move(cs));
      if (!matches(ordinary, expected) || !matches(recycled, expected) ||
          record(cs) != saved) {
        return false;
      }
      if (n && !ordinary.is_empty()) {
        ordinary.set_interval(Variable(0), Rational_Interval(0));
      }
      if (record(cs) != saved || !matches(recycled, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001044 Checks all-row admission even after falsehood,
 * and outward integral conversion of fractional unary bounds. */
bool
constraint_rejections_and_rounding() {
  const Variable x(0), y(1);
  for (bool false_first : {false, true}) {
    Constraint_System cs;
    cs.set_space_dimension(2);
    if (false_first) {
      cs.insert(Linear_Expression(0) == 1);
    }
    cs.insert(x + y >= 1);
    const std::string saved = record(cs);
    if (!rejects([&] {
          B result(cs);
        }) ||
        !rejects([&] {
          B result(std::move(cs));
        }) ||
        record(cs) != saved) {
      return false;
    }
  }
  Constraint_System strict;
  strict.insert(x > 0);
  if (!rejects([&] {
        Box<Integer_Interval> result(strict);
      }) ||
      !rejects([&] {
        Box<Integer_Interval> result(std::move(strict));
      })) {
    return false;
  }
  for (const auto& rows :
       std::vector<std::vector<Linear>>{{{{3}, -1, 0}},
                                        {{{3}, -1, 1}, {{-3}, 2, 1}},
                                        {{{3}, -1, 0}, {{3}, -2, 0}}}) {
    const Constraint_System cs = constraints(1, rows);
    Box<Integer_Interval> actual(cs), recycled(std::move(cs));
    if (!encloses(actual, projection(1, rows)) ||
        !encloses(recycled, projection(1, rows))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001045 Checks rational singleton intersections,
 * constant proper congruences, zero dimensions and const-source recycle
 * agreement. */
bool
congruence_conjunctions() {
  for (unsigned n = 0; n <= 3; ++n) {
    std::vector<std::vector<Linear>> sets{
      {}, {{std::vector<int>(n), 0, 0}}, {{std::vector<int>(n), 1, 0}}};
    if (n) {
      std::vector<int> x(n);
      x[0] = 3;
      sets.push_back({{x, -1, 0}});
      sets.push_back({{x, -1, 0}, {x, -2, 0}});
      x[0] = -2;
      sets.push_back({{x, 1, 0}});
    }
    for (const auto& rows : sets) {
      Congruence_System cgs;
      cgs.set_space_dimension(n);
      for (const Linear& row : rows) {
        cgs.insert(congruence(row, 0));
      }
      const std::string saved = record(cgs);
      B actual(cgs), recycled(std::move(cgs));
      if (!matches(actual, projection(n, rows)) ||
          !matches(recycled, projection(n, rows)) || record(cgs) != saved) {
        return false;
      }
      Box<Integer_Interval> rounded(cgs);
      if (!encloses(rounded, projection(n, rows))) {
        return false;
      }
    }
    for (int constant : {0, 1, 2}) {
      Congruence_System cgs;
      cgs.set_space_dimension(n);
      cgs.insert(congruence({std::vector<int>(n), constant, 0}, 2));
      Product expected = universe(n);
      expected.forced_empty = constant % 2 != 0;
      const std::string saved = record(cgs);
      if (!matches(B(cgs), expected) ||
          !matches(B(std::move(cgs)), expected) ||
          record(cgs) != saved) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001045 Checks unsupported equality/proper rows,
 * including after an inconsistent row. */
bool
congruence_rejections() {
  for (bool false_first : {false, true}) {
    for (bool relational : {false, true}) {
      Congruence_System cgs;
      cgs.set_space_dimension(2);
      if (false_first) {
        cgs.insert(congruence({{0, 0}, 1, 0}, 0));
      }
      cgs.insert(
        congruence({{1, relational ? 1 : 0}, 0, 0}, relational ? 0 : 2));
      const std::string saved = record(cgs);
      if (!rejects([&] {
            B result(cgs);
          }) ||
          !rejects([&] {
            B result(std::move(cgs));
          }) ||
          record(cgs) != saved) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001046 Checks exact finite extrema and attainment,
 * direction signs/zero components, order, repeated extrema and both generator
 * overloads. */
bool
generator_coordinate_hulls() {
  const std::vector<std::vector<Vector>> cases = {
    {},
    {{POINT, {0, 0}, 1}},
    {{POINT, {1, -2}, 3}, {POINT, {-1, 2}, 2}},
    {{POINT, {0, 0}, 1}, {CLOSURE, {-2, 3}, 1}, {CLOSURE, {3, -2}, 2}},
    {{CLOSURE, {-2, 0}, 1}, {POINT, {-2, 1}, 1}, {POINT, {3, 0}, 1}},
    {{POINT, {1, 2}, 3}, {RAY, {1, 0}, 1}},
    {{POINT, {1, 2}, 3}, {RAY, {-1, 0}, 1}},
    {{POINT, {1, 2}, 3}, {LINE, {0, -1}, 1}},
    {{POINT, {0, 0}, 1}, {RAY, {1, -1}, 1}, {LINE, {1, 0}, 1}},
    {{POINT, {0, 0}, 1},
     {CLOSURE, {1, 2}, 3},
     {CLOSURE, {-1, -2}, 3},
     {RAY, {0, 1}, 1}}};
  for (auto vectors : cases) {
    for (bool reverse : {false, true}) {
      if (reverse) {
        std::reverse(vectors.begin(), vectors.end());
      }
      const Generator_System gs = generators(2, vectors);
      const std::string saved = record(gs);
      const Product expected = generator_hull(2, vectors);
      B result(gs), recycled(std::move(gs));
      if (!matches(result, expected) || !matches(recycled, expected) ||
          record(gs) != saved) {
        return false;
      }
      Box<Integer_Interval> rounded(gs);
      if (!encloses(rounded, expected)) {
        return false;
      }
    }
  }
  for (unsigned n : {0U, 1U, 3U}) {
    const Generator_System empty = generators(n, {});
    Product expected = universe(n);
    expected.forced_empty = true;
    if (!matches(B(empty), expected) ||
        !matches(B(std::move(empty)), expected)) {
      return false;
    }
    if (n == 0) {
      const Generator_System origin = generators(0, {{POINT, {}, 1}});
      if (!matches(B(origin), universe(0))) {
        return false;
      }
    }
    for (const auto& vectors : std::vector<std::vector<Vector>>{
           {{CLOSURE, std::vector<int>(n), 1}}}) {
      const Generator_System no_point = generators(n, vectors);
      if (!rejects([&] {
            B result(no_point);
          }) ||
          !rejects([&] {
            B result(std::move(no_point));
          })) {
        return false;
      }
    }
  }
  for (Kind k : {RAY, LINE}) {
    const Generator_System no_point = generators(2, {{k, {1, -1}, 1}});
    if (!rejects([&] {
          B result(no_point);
        }) ||
        !rejects([&] {
          B result(std::move(no_point));
        })) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001047 Checks implied unary difference bounds against
 * exact elimination over chain, cycle, fractional, empty and unbounded
 * systems. */
bool
difference_shape_projections() {
  const std::vector<std::vector<Linear>> systems = {
    {},
    {{{1, 0}, 2, 1}, {{-1, 0}, 3, 1}},
    {{{1, -1}, 1, 1}, {{0, 1}, 2, 1}, {{-1, 0}, 3, 1}},
    {{{2, -2}, 1, 1}, {{0, 3}, -1, 1}, {{-3, 0}, 7, 1}},
    {{{1, -1}, -2, 1}, {{-1, 1}, 1, 1}},
    {{{0, 0}, -1, 1}},
    {{{0, 1}, -1, 0}, {{1, -1}, 0, 0}}};
  for (const auto& rows : systems) {
    for (bool cached : {false, true}) {
      for (Complexity_Class complexity : complexities) {
        const Constraint_System cs = constraints(2, rows);
        BD_Shape<mpq_class> source(cs);
        const BD_Shape<mpq_class> saved(source);
        if (cached) {
          (void)source.minimized_constraints();
        }
        const Product expected = projection(2, rows);
        B actual(source, complexity);
        Box<Integer_Interval> rounded(source, complexity);
        if (!matches(actual, expected) || !encloses(rounded, expected) ||
            source != saved) {
          return false;
        }
      }
    }
  }
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    for (unsigned n : {0U, 3U}) {
      BD_Shape<mpq_class> source(n, kind);
      Product expected = universe(n);
      expected.forced_empty = kind == EMPTY;
      if (!matches(B(source), expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001048 Checks strong octagonal closure, signed sums,
 * factor-two extrema, equalities and empty/zero dimensions against exact
 * elimination. */
bool
octagonal_projections() {
  const std::vector<std::vector<Linear>> systems = {
    {},
    {{{1, 1}, -1, 1}, {{1, -1}, 2, 1}, {{-1, 0}, 3, 1}},
    {{{1, 1}, -1, 0}, {{1, -1}, 0, 0}},
    {{{2, 2}, -1, 1}, {{-2, 2}, 3, 1}, {{0, -1}, 2, 1}},
    {{{1, 1}, -2, 1}, {{-1, -1}, 1, 1}},
    {{{0, 0}, -1, 1}},
    {{{0, -3}, 2, 1}}};
  for (const auto& rows : systems) {
    for (bool cached : {false, true}) {
      for (Complexity_Class complexity : complexities) {
        const Constraint_System cs = constraints(2, rows);
        Octagonal_Shape<mpq_class> source(cs);
        const Octagonal_Shape<mpq_class> saved(source);
        if (cached) {
          (void)source.minimized_constraints();
        }
        const Product expected = projection(2, rows);
        B actual(source, complexity);
        Box<Integer_Interval> rounded(source, complexity);
        if (!matches(actual, expected) || !encloses(rounded, expected) ||
            source != saved) {
          return false;
        }
      }
    }
  }
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    for (unsigned n : {0U, 3U}) {
      Octagonal_Shape<mpq_class> source(n, kind);
      Product expected = universe(n);
      expected.forced_empty = kind == EMPTY;
      if (!matches(B(source), expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001049 Checks independently projected correlated
 * polyhedra under exact, relaxed-open and bounded-propagation complexity
 * choices and generator-cache histories. */
bool
polyhedral_projections() {
  const std::vector<std::vector<Linear>> systems = {
    {},
    {{{1, 0}, 2, 1}, {{-1, 0}, 3, 1}},
    {{{1, 1}, -1, 1}, {{1, -1}, 2, 1}, {{-1, 0}, 3, 1}},
    {{{2, 1}, -1, 0}, {{0, 1}, 2, 2}, {{0, -1}, 3, 2}},
    {{{1, 1}, -1, 2}, {{-1, -1}, 1, 1}},
    {{{0, 0}, -1, 1}},
    {{{1, 0}, 0, 2}, {{-1, 0}, 2, 2}, {{0, 1}, 1, 1}}};
  for (const auto& rows : systems) {
    for (bool cached : {false, true}) {
      for (Complexity_Class complexity : complexities) {
        NNC_Polyhedron source(constraints(2, rows));
        if (cached) {
          (void)source.generators();
        }
        const NNC_Polyhedron saved(source);
        const Product expected = projection(2, rows);
        B actual(source, complexity);
        if (!encloses(actual, expected) || source != saved) {
          return false;
        }
        if (complexity == ANY_COMPLEXITY && !matches(actual, expected)) {
          return false;
        }
        if (complexity == SIMPLEX_COMPLEXITY && !empty(expected) &&
            !subset(observe(actual), closed(expected))) {
          return false;
        }
        if (complexity == ANY_COMPLEXITY) {
          Box<Integer_Interval> rounded(source);
          if (!encloses(rounded, expected)) {
            return false;
          }
        }
      }
    }
  }
  for (const auto& rows : systems) {
    if (std::none_of(rows.begin(), rows.end(), [](const Linear& row) {
          return row.relation == 2;
        })) {
      for (Complexity_Class complexity :
           {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
        C_Polyhedron source(constraints(2, rows));
        if (!matches(B(source, complexity), projection(2, rows))) {
          return false;
        }
      }
    }
  }
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    for (unsigned n : {0U, 3U}) {
      for (Complexity_Class complexity : complexities) {
        NNC_Polyhedron source(n, kind);
        Product expected = universe(n);
        expected.forced_empty = kind == EMPTY;
        if (!matches(B(source, complexity), expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001050 Checks coordinate-fixed affine lattices against
 * independent base-point, parameter and real-line projection models,
 * including redundant/cached representations. */
bool
lattice_projections() {
  const std::vector<std::vector<Vector>> systems = {
    {},
    {{POINT, {1, -2}, 3}},
    {{POINT, {1, -2}, 3}, {RAY, {0, 2}, 3}},
    {{POINT, {1, -2}, 3}, {LINE, {2, -1}, 1}},
    {{POINT, {1, 2}, 2}, {POINT, {1, 5}, 2}},
    {{POINT, {1, 2}, 2}, {RAY, {2, 0}, 3}, {RAY, {4, 0}, 3}},
    {{POINT, {1, 1}, 1}, {RAY, {2, -3}, 1}, {LINE, {0, 1}, 1}}};
  for (const auto& vectors : systems) {
    for (bool congruence_cache : {false, true}) {
      for (Complexity_Class complexity : complexities) {
        Grid source = grid(2, vectors);
        if (congruence_cache) {
          const Congruence_System cgs = source.congruences();
          source = Grid(cgs);
        }
        const Grid saved(source);
        const Product expected = lattice_hull(2, vectors);
        B actual(source, complexity);
        Box<Integer_Interval> rounded(source, complexity);
        if (!matches(actual, expected) || !encloses(rounded, expected) ||
            source != saved) {
          return false;
        }
      }
    }
  }
  for (unsigned n : {0U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      Grid source(n, kind);
      Product expected = universe(n);
      expected.forced_empty = kind == EMPTY;
      if (!matches(B(source), expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001051 Checks independent component intersections and
 * the deliberate loss of cross-component consistency in direct-product
 * conversion. */
bool
product_component_enclosures() {
  using Direct = Domain_Product<C_Polyhedron, Grid>::Direct_Product;
  using Reverse = Domain_Product<Grid, C_Polyhedron>::Direct_Product;
  const Variable x(0), y(1);
  for (Complexity_Class complexity : complexities) {
    Direct source(2);
    source.refine_with_constraint(x >= 2);
    source.refine_with_constraint(x <= 4);
    source.refine_with_constraint(y == 1);
    source.refine_with_congruence((x %= 1) / 5);
    const Direct saved(source);
    const Product expected{{bounded(2, 4), bounded(1, 1)}, false};
    if (!matches(B(source, complexity), expected) || source != saved) {
      return false;
    }
    Reverse reversed(2);
    reversed.refine_with_constraint(x >= 2);
    reversed.refine_with_constraint(x <= 4);
    reversed.refine_with_constraint(y == 1);
    reversed.refine_with_congruence((x %= 1) / 5);
    if (!matches(B(reversed, complexity), expected)) {
      return false;
    }
    Direct fixed(2);
    fixed.refine_with_constraint(x >= -2);
    fixed.refine_with_constraint(x <= 3);
    fixed.refine_with_congruence(Congruence(2 * x == 1));
    fixed.refine_with_congruence(Congruence(y == 0));
    if (!matches(
          B(fixed, complexity),
          Product{{bounded(q(1, 2), q(1, 2)), bounded(0, 0)}, false})) {
      return false;
    }
    for (unsigned n : {0U, 2U}) {
      for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
        Direct degenerate(n, kind);
        Product p = universe(n);
        p.forced_empty = kind == EMPTY;
        if (!matches(B(degenerate, complexity), p)) {
          return false;
        }
      }
    }
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001045
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
template <typename F>
bool
native_profile() {
  using I = Interval<F, Floating_Real_Open_Interval_Info>;
  using Target = Box<I>;
  const auto rows =
    std::vector<Linear>{{{3, 0}, -1, 1}, {{-3, 0}, 2, 1}, {{0, 2}, 1, 0}};
  const Product expected = projection(2, rows);
  const Constraint_System cs = constraints(2, rows);
  const Congruence_System cgs =
    Congruence_System(congruence({{3, 0}, -1, 0}, 0));
  const auto vectors =
    std::vector<Vector>{{POINT, {1, 1}, 3}, {POINT, {2, -1}, 3}};
  const Generator_System gs = generators(2, vectors);
  const Grid lattice = grid(2, {{POINT, {1, 1}, 3}, {RAY, {0, 1}, 1}});
  const BD_Shape<mpq_class> difference(cs);
  const Octagonal_Shape<mpq_class> octagon(cs);
  const C_Polyhedron poly(cs);
  return encloses(Target(cs), expected) &&
         encloses(Target(std::move(cs)), expected) &&
         encloses(Target(cgs), projection(2, {{{3, 0}, -1, 0}})) &&
         encloses(Target(std::move(cgs)),
                  projection(2, {{{3, 0}, -1, 0}})) &&
         encloses(Target(gs), generator_hull(2, vectors)) &&
         encloses(Target(std::move(gs)), generator_hull(2, vectors)) &&
         encloses(Target(difference), expected) &&
         encloses(Target(octagon), expected) &&
         encloses(Target(poly), expected) &&
         encloses(Target(lattice),
                  lattice_hull(2, {{POINT, {1, 1}, 3}, {RAY, {0, 1}, 1}})) &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001044
    @verifies PPL-SPEC-001045
    @verifies PPL-SPEC-001046
    @verifies PPL-SPEC-001047
    @verifies PPL-SPEC-001048
    @verifies PPL-SPEC-001049
    @verifies PPL-SPEC-001050 Checks supported native endpoint profiles with
   exact rational containment and preserved required rounding mode. */
bool
native_outward_profiles() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT
  result = native_profile<float>() && result;
#endif
#if PPL_SUPPORTED_DOUBLE
  result = native_profile<double>() && result;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = native_profile<long double>() && result;
#endif
  return result;
}

/*!
  @verifies PPL-SPEC-001044
  @verifies PPL-SPEC-001045
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
  @verifies PPL-SPEC-001051
*/
template <typename Construct>
bool
construction_cleanup(Construct construct) {
  {
    B warm = construct();
    if (!warm.OK()) {
      return false;
    }
  }
  for (long position = 0; position < 512; ++position) {
    bool completed = false;
    {
      Box_Allocation::Observe observation;
      Box_Allocation::fail_after = position;
      try {
        {
          B result = construct();
          completed = result.OK();
        }
      } catch (const std::bad_alloc&) {
      }
      Box_Allocation::fail_after = -1;
      if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
        return false;
      }
    }
    if (completed) {
      return true;
    }
  }
  return false;
}

/*! @verifies PPL-SPEC-001044
    @verifies PPL-SPEC-001045
    @verifies PPL-SPEC-001046
    @verifies PPL-SPEC-001047
    @verifies PPL-SPEC-001048
    @verifies PPL-SPEC-001049
    @verifies PPL-SPEC-001050
    @verifies PPL-SPEC-001051 Checks release of every observed C++ allocation
   at constructor failure positions and subsequent successful retry with
   preserved sources. */
bool
constructor_allocation_cleanup() {
  const Constraint_System cs =
    constraints(2, {{{1, 0}, 2, 1}, {{-1, 0}, 3, 1}, {{0, 2}, -1, 0}});
  Congruence_System cgs;
  cgs.set_space_dimension(2);
  cgs.insert(congruence({{2, 0}, -1, 0}, 0));
  const Generator_System gs = generators(
    2, {{POINT, {-1, 2}, 2}, {POINT, {3, -2}, 3}, {RAY, {0, 1}, 1}});
  const BD_Shape<mpq_class> difference(cs);
  const Octagonal_Shape<mpq_class> octagon(cs);
  const C_Polyhedron poly(cs);
  const Grid lattice = grid(2, {{POINT, {1, 1}, 3}, {RAY, {0, 1}, 1}});
  using Direct = Domain_Product<C_Polyhedron, Grid>::Direct_Product;
  const Direct product(poly);
  const auto saved_cs = record(cs), saved_cgs = record(cgs),
             saved_gs = record(gs);
  return construction_cleanup([&] {
           return B(cs);
         }) &&
         construction_cleanup([&] {
           return B(std::move(cs));
         }) &&
         construction_cleanup([&] {
           return B(cgs);
         }) &&
         construction_cleanup([&] {
           return B(std::move(cgs));
         }) &&
         construction_cleanup([&] {
           return B(gs);
         }) &&
         construction_cleanup([&] {
           return B(std::move(gs));
         }) &&
         construction_cleanup([&] {
           return B(difference);
         }) &&
         construction_cleanup([&] {
           return B(octagon);
         }) &&
         construction_cleanup([&] {
           return B(poly, ANY_COMPLEXITY);
         }) &&
         construction_cleanup([&] {
           return B(poly, SIMPLEX_COMPLEXITY);
         }) &&
         construction_cleanup([&] {
           return B(poly, POLYNOMIAL_COMPLEXITY);
         }) &&
         construction_cleanup([&] {
           return B(lattice);
         }) &&
         construction_cleanup([&] {
           return B(product);
         }) &&
         record(cs) == saved_cs && record(cgs) == saved_cgs &&
         record(gs) == saved_gs;
}

/*! @verifies PPL-SPEC-001044
    @verifies PPL-SPEC-001045
    @verifies PPL-SPEC-001046 Checks allocation-free oversized descriptor
   dimensions and both constructor guards with preserved source metadata.
    @verifies PPL-SPEC-001049 Checks a generator-cache history with a pending
   strict constraint under every complexity option. */
bool
dimension_guards_and_pending_generator_history() {
  const dimension_type maximum = B::max_space_dimension();
  if (maximum < Constraint_System::max_space_dimension() &&
      maximum < Congruence_System::max_space_dimension() &&
      maximum < Generator_System::max_space_dimension()) {
    const dimension_type oversized = maximum + 1;
    Constraint_System cs;
    cs.set_space_dimension(oversized);
    Congruence_System cgs;
    cgs.set_space_dimension(oversized);
    Generator_System gs;
    gs.set_space_dimension(oversized);
    const auto length_rejected = [](const auto& source, bool recycle) {
      try {
        if (recycle) {
          B result(std::move(source));
        } else {
          B result(source);
        }
      } catch (const std::length_error&) {
        return true;
      }
      return false;
    };
    const auto cs_saved = record(cs), cgs_saved = record(cgs),
               gs_saved = record(gs);
    for (bool recycle : {false, true}) {
      if (!length_rejected(cs, recycle) || !length_rejected(cgs, recycle) ||
          !length_rejected(gs, recycle)) {
        return false;
      }
    }
    if (cs.space_dimension() != oversized ||
        cgs.space_dimension() != oversized ||
        gs.space_dimension() != oversized || record(cs) != cs_saved ||
        record(cgs) != cgs_saved || record(gs) != gs_saved) {
      return false;
    }
  }
  const Variable x(0);
  const Product expected{{bounded(0, 2, false, true)}, false};
  for (Complexity_Class complexity : complexities) {
    NNC_Polyhedron source(1);
    source.add_constraint(x >= 0);
    source.add_constraint(x <= 3);
    (void)source.generators();
    source.add_constraint(x < 2);
    const NNC_Polyhedron saved(source);
    const B result(source, complexity);
    if (!encloses(result, expected) || source != saved) {
      return false;
    }
    if (complexity == ANY_COMPLEXITY && !matches(result, expected)) {
      return false;
    }
    if (complexity == SIMPLEX_COMPLEXITY &&
        !subset(observe(result), closed(expected))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001049 Sweeps fresh constraint-backed optimization and
 * propagation allocations, checking constructor cleanup, unchanged valid
 * sources and successful retry. */
bool
fresh_optimization_allocation_cleanup() {
  const long count_limit = std::numeric_limits<long>::max();
  const Constraint_System cs =
    constraints(2, {{{1, 1}, -1, 2}, {{-1, 0}, 3, 1}, {{0, -1}, 2, 1}});
  const NNC_Polyhedron seed(cs);
  for (Complexity_Class complexity :
       {SIMPLEX_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
    {
      const NNC_Polyhedron warm_source(seed);
      B warm(warm_source, complexity);
      if (!warm.OK()) {
        return false;
      }
    }
    long allocations = 0;
    {
      const NNC_Polyhedron source(seed);
      {
        Box_Allocation::Observe observation;
        Box_Allocation::fail_after = count_limit;
        {
          B result(source, complexity);
          allocations = count_limit - Box_Allocation::fail_after;
          Box_Allocation::fail_after = -1;
          if (!result.OK()) {
            return false;
          }
        }
      }
    }
    if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
      return false;
    }
    bool reached_success = false;
    for (long position = 0; position <= allocations; ++position) {
      bool completed = false;
      {
        const NNC_Polyhedron source(seed), saved(source);
        {
          Box_Allocation::Observe observation;
          Box_Allocation::fail_after = position;
          try {
            {
              B result(source, complexity);
              Box_Allocation::fail_after = -1;
              completed = result.OK();
            }
          } catch (const std::bad_alloc&) {
          }
          Box_Allocation::fail_after = -1;
        }
        if (!source.OK() || source != saved) {
          return false;
        }
      }
      if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
        return false;
      }
      if (completed) {
        reached_success = true;
        break;
      }
    }
    if (!reached_success) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001049
*/
NNC_Polyhedron
allocation_cache_source(unsigned history) {
  const Variable x(0);
  NNC_Polyhedron source(
    constraints(2, {{{1, 1}, -1, 2}, {{-1, 0}, 3, 1}, {{0, -1}, 2, 1}}));
  if (history == 0) {
    return source;
  }
  (void)source.minimized_constraints();
  (void)source.minimized_generators();
  Partial_Function permutation;
  permutation.insert(0, 1);
  permutation.insert(1, 0);
  source.map_space_dimensions(permutation);
  if (history >= 2) {
    source.add_constraint(x <= (history == 2 ? 2 : 1));
  }
  return source;
}

/*!
  @verifies PPL-SPEC-001049
*/
bool
generator_cache_allocation_frontier(unsigned history) {
  std::vector<Linear> rows =
    history == 0
      ? std::vector<Linear>{{{1, 1}, -1, 2}, {{-1, 0}, 3, 1}, {{0, -1}, 2, 1}}
      : std::vector<Linear>{
          {{1, 1}, -1, 2}, {{0, -1}, 3, 1}, {{-1, 0}, 2, 1}};
  if (history >= 2) {
    rows.push_back({{-1, 0}, history == 2 ? 2 : 1, 1});
  }
  const Product expected = projection(2, rows);
  const auto make = [history] {
    return allocation_cache_source(history);
  };
  const auto operation = [](const NNC_Polyhedron& source,
                            const NNC_Polyhedron&, std::optional<B>& result) {
    result.emplace(source, ANY_COMPLEXITY);
  };
  const auto check = [&expected](const std::optional<B>& result) {
    return result && matches(*result, expected);
  };
  const char* const names[] = {
    "fresh generator cache", "permuted generator cache",
    "duplicate pending constraint cache", "pending constraint conversion"};
  return Polyhedron_Cache_Fixture::frontier<std::optional<B>>(
    names[history], make, operation, check);
}

/*! @verifies PPL-SPEC-001049 Checks complete allocation frontiers of fresh,
    permuted and duplicate-pending source caches, preserving source geometry
    and validity and permitting a successful subsequent conversion. */
bool
generator_cache_allocation_source_preservation() {
  for (unsigned history = 0; history < 3; ++history) {
    if (!generator_cache_allocation_frontier(history)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001049 Checks a nonredundant pending constraint,
    preserving source geometry and validity through successful conversions. */
bool
pending_constraint_cache_conversion_preserves_source() {
  const auto make = [] {
    return allocation_cache_source(3);
  };
  const Product expected =
    projection(2, {{{1, 1}, -1, 2}, {{0, -1}, 3, 1}, {{-1, 0}, 1, 1}});
  const auto operation = [](const NNC_Polyhedron& source,
                            const NNC_Polyhedron&, std::optional<B>& result) {
    result.emplace(source, ANY_COMPLEXITY);
  };
  const auto check = [&expected](const std::optional<B>& result) {
    return result && matches(*result, expected);
  };
  const auto trial = Polyhedron_Cache_Fixture::trial<std::optional<B>>(
    make, operation, check, false, 0);
  return trial.completed && trial.valid;
}
} // namespace

BEGIN_MAIN
DO_TEST(constraint_conjunctions);
DO_TEST(constraint_rejections_and_rounding);
DO_TEST(congruence_conjunctions);
DO_TEST(congruence_rejections);
DO_TEST(generator_coordinate_hulls);
DO_TEST(difference_shape_projections);
DO_TEST(octagonal_projections);
DO_TEST(polyhedral_projections);
DO_TEST(lattice_projections);
DO_TEST(product_component_enclosures);
DO_TEST(native_outward_profiles);
DO_TEST(constructor_allocation_cleanup);
DO_TEST(dimension_guards_and_pending_generator_history);
DO_TEST(fresh_optimization_allocation_cleanup);
DO_TEST(generator_cache_allocation_source_preservation);
DO_TEST(pending_constraint_cache_conversion_preserves_source);
END_MAIN

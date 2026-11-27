/* Public generator and generator-system contracts.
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
#include <algorithm>
#include <cfenv>
#include <limits>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
*/
using Coordinates = std::vector<int>;
/* @verifies PPL-SPEC-000181
   @verifies PPL-SPEC-000182
   @verifies PPL-SPEC-000183
   @verifies PPL-SPEC-000184
   @verifies PPL-SPEC-000185
   @verifies PPL-SPEC-000186
   @verifies PPL-SPEC-000187
   @verifies PPL-SPEC-000188
   @verifies PPL-SPEC-000189
   @verifies PPL-SPEC-000190
   @verifies PPL-SPEC-000191
   @verifies PPL-SPEC-000192
   @verifies PPL-SPEC-000193
   @verifies PPL-SPEC-000194
   @verifies PPL-SPEC-000195
   @verifies PPL-SPEC-000196
   @verifies PPL-SPEC-000197
   @verifies PPL-SPEC-000198
   @verifies PPL-SPEC-000199
   @verifies PPL-SPEC-000200 */
const Representation representations[] = {DENSE, SPARSE};
/*!
  @verifies PPL-SPEC-000185
  @verifies PPL-SPEC-000186
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000188
  @verifies PPL-SPEC-000189
  @verifies PPL-SPEC-000190
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
  @verifies PPL-SPEC-000193
  @verifies PPL-SPEC-000194
  @verifies PPL-SPEC-000200
*/
const Generator::Type kinds[] = {Generator::LINE, Generator::RAY,
                                 Generator::POINT, Generator::CLOSURE_POINT};

/*!
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
*/
mpz_class
integer_value(Coefficient_traits::const_reference value) {
#ifdef PPL_GMP_INTEGERS
  return value;
#else
  return mpz_class(std::to_string(value.raw_value()));
#endif
}

/*!
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
*/
Linear_Expression
expression(const Coordinates& coordinates, int constant = 0,
           Representation r = SPARSE) {
  Linear_Expression e(r);
  e.set_space_dimension(coordinates.size());
  e.set_inhomogeneous_term(Coefficient(constant));
  for (dimension_type i = 0; i < coordinates.size(); ++i) {
    e.set_coefficient(Variable(i), Coefficient(coordinates[i]));
  }
  return e;
}

/*!
  @verifies PPL-SPEC-000185
  @verifies PPL-SPEC-000186
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000188
  @verifies PPL-SPEC-000189
  @verifies PPL-SPEC-000190
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
  @verifies PPL-SPEC-000193
  @verifies PPL-SPEC-000194
  @verifies PPL-SPEC-000200
*/
Generator
generator(Generator::Type kind, const Coordinates& coordinates,
          int divisor = 1, Representation r = SPARSE, int constant = 0) {
  const Linear_Expression e = expression(coordinates, constant, r);
  switch (kind) {
  case Generator::LINE:
    return Generator::line(e, r);
  case Generator::RAY:
    return Generator::ray(e, r);
  case Generator::POINT:
    return Generator::point(e, Coefficient(divisor), r);
  case Generator::CLOSURE_POINT:
    return Generator::closure_point(e, Coefficient(divisor), r);
  }
  throw std::logic_error("Invalid test generator kind.");
}

/*!
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
*/
bool
matches_geometry(const Generator& actual, Generator::Type kind,
                 const Coordinates& expected, int divisor = 1) {
  if (actual.type() != kind || actual.space_dimension() != expected.size() ||
      !actual.OK()) {
    return false;
  }
  if (kind == Generator::POINT || kind == Generator::CLOSURE_POINT) {
    if (actual.divisor() <= 0) {
      return false;
    }
    for (dimension_type i = 0; i < expected.size(); ++i) {
      mpq_class observed(integer_value(actual.coefficient(Variable(i))),
                         integer_value(actual.divisor()));
      mpq_class wanted(expected[i], divisor);
      observed.canonicalize();
      wanted.canonicalize();
      if (observed != wanted) {
        return false;
      }
    }
    return true;
  }
  auto pivot = std::find_if(expected.begin(), expected.end(), [](int value) {
    return value != 0;
  });
  if (pivot == expected.end()) {
    return false;
  }
  const dimension_type index = pivot - expected.begin();
  mpq_class ratio(integer_value(actual.coefficient(Variable(index))),
                  mpz_class(*pivot));
  ratio.canonicalize();
  if (ratio == 0 || (kind == Generator::RAY && ratio < 0)) {
    return false;
  }
  for (dimension_type i = 0; i < expected.size(); ++i) {
    if (mpq_class(integer_value(actual.coefficient(Variable(i)))) !=
        ratio * expected[i]) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000185
  @verifies PPL-SPEC-000186
  @verifies PPL-SPEC-000190
  @verifies PPL-SPEC-000192
  @verifies PPL-SPEC-000200
*/
bool
same_fields(const Generator& a, const Generator& b) {
  if (a.type() != b.type() || a.space_dimension() != b.space_dimension()) {
    return false;
  }
  if (!a.is_line_or_ray() && a.divisor() != b.divisor()) {
    return false;
  }
  for (dimension_type i = 0; i < a.space_dimension(); ++i) {
    if (a.coefficient(Variable(i)) != b.coefficient(Variable(i))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000181 Checks kinds and exact rational/directional
   meaning.
    @verifies PPL-SPEC-000182 Checks directional construction, ignored
   constants and zero rejection. */
bool
line_and_ray_construction() {
  for (Representation r : representations) {
    for (const Coordinates& coordinates :
         {Coordinates{0, -4, 2, 0}, Coordinates{2, 0, -6}}) {
      const Linear_Expression e = expression(coordinates, 7, r);
      const Generator forms[] = {Generator::line(e, r), line(e, r),
                                 Generator::ray(e, r), ray(e, r)};
      for (unsigned i = 0; i < 4; ++i) {
        if (!matches_geometry(forms[i],
                              i < 2 ? Generator::LINE : Generator::RAY,
                              coordinates) ||
            forms[i].representation() != r) {
          return false;
        }
      }
      if (forms[0].coefficient(Variable(coordinates[0] == 0 ? 1 : 0)) <= 0 ||
          e.inhomogeneous_term() != 7) {
        return false;
      }
    }
  }
  for (Representation r : representations) {
    for (const Coordinates& coordinates :
         {Coordinates{}, Coordinates{0, 0, 0}}) {
      const Linear_Expression zero = expression(coordinates, 7, r);
      for (bool is_line : {false, true}) {
        try {
          const Generator invalid = is_line ? line(zero, r) : ray(zero, r);
          return false;
        } catch (const std::invalid_argument&) {
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000183 Checks rational factories, divisor
   signs/defaults and input aliases.
    @verifies PPL-SPEC-000184 Checks default and shared zero-dimensional
   origins. */
bool
rational_point_and_closure_factories() {
  static_assert(Generator::default_representation == SPARSE);
  if (!matches_geometry(Generator::zero_dim_point(), Generator::POINT,
                        Coordinates{}) ||
      !matches_geometry(Generator::zero_dim_closure_point(),
                        Generator::CLOSURE_POINT, Coordinates{})) {
    return false;
  }
  for (Representation r : representations) {
    const Coordinates coordinates{2, 0, -6, 0};
    const Linear_Expression e = expression(coordinates, 4, r);
    for (int divisor : {-4, -1, 1, 4}) {
      const Generator forms[] = {
        Generator::point(e, Coefficient(divisor), r),
        point(e, Coefficient(divisor), r),
        Generator::closure_point(e, Coefficient(divisor), r),
        closure_point(e, Coefficient(divisor), r)};
      for (unsigned i = 0; i < 4; ++i) {
        if (!matches_geometry(
              forms[i], i < 2 ? Generator::POINT : Generator::CLOSURE_POINT,
              coordinates, divisor) ||
            forms[i].representation() != r) {
          return false;
        }
      }
    }
    const Generator unit[] = {Generator::point(e, r), point(e, r),
                              Generator::closure_point(e, r),
                              closure_point(e, r)};
    for (unsigned i = 0; i < 4; ++i) {
      if (!matches_geometry(
            unit[i], i < 2 ? Generator::POINT : Generator::CLOSURE_POINT,
            coordinates)) {
        return false;
      }
    }
    const Generator origins[] = {Generator(r), Generator::point(r), point(r),
                                 Generator::closure_point(r),
                                 closure_point(r)};
    for (unsigned i = 0; i < 5; ++i) {
      if (!matches_geometry(
            origins[i], i < 3 ? Generator::POINT : Generator::CLOSURE_POINT,
            Coordinates{})) {
        return false;
      }
    }
    const Generator borrowed = point(e, e.inhomogeneous_term(), r);
    if (!matches_geometry(borrowed, Generator::POINT, coordinates, 4) ||
        e.inhomogeneous_term() != 4) {
      return false;
    }
    for (bool closure : {false, true}) {
      try {
        const Generator bad = closure ? closure_point(e, Coefficient(0), r)
                                      : point(e, Coefficient(0), r);
        return false;
      } catch (const std::invalid_argument&) {
      }
    }
  }
  return matches_geometry(point(), Generator::POINT, Coordinates{}) &&
         matches_geometry(closure_point(), Generator::CLOSURE_POINT,
                          Coordinates{});
}

/*! @verifies PPL-SPEC-000185 Checks owned copies, assignment and swaps.
    @verifies PPL-SPEC-000186 Checks exact fields across storage conversions.
    @verifies PPL-SPEC-000190 Checks public kind predicates, bounds and
   borrowed views. */
bool
generator_values_storage_and_views() {
  const Coordinates coordinates{2, 0, -3, 0};
  for (Generator::Type kind : kinds) {
    for (Representation r : representations) {
      for (Representation s : representations) {
        Generator source = generator(kind, coordinates, 2, r), copy(source),
                  changed(source, s), assigned;
        if (!same_fields(source, copy) || !same_fields(source, changed) ||
            copy.representation() != r || changed.representation() != s ||
            &(assigned = source) != &assigned) {
          return false;
        }
        Generator& alias = assigned;
        if (&(assigned = alias) != &assigned) {
          return false;
        }
        Generator moved(std::move(source));
        if (!same_fields(source, moved) ||
            &(assigned = std::move(source)) != &assigned ||
            !same_fields(source, assigned)) {
          return false;
        }
        if (source.is_line() != (kind == Generator::LINE) ||
            source.is_ray() != (kind == Generator::RAY) ||
            source.is_point() != (kind == Generator::POINT) ||
            source.is_closure_point() != (kind == Generator::CLOSURE_POINT) ||
            source.is_line_or_ray() !=
              (kind == Generator::LINE || kind == Generator::RAY)) {
          return false;
        }
        if (source.is_line_or_ray()) {
          try {
            (void)source.divisor();
            return false;
          } catch (const std::invalid_argument&) {
          }
        }
        const auto view = source.expression();
        Linear_Expression materialized(view);
        if (materialized.inhomogeneous_term() != 0 ||
            materialized.space_dimension() != 4) {
          return false;
        }
        for (dimension_type i = 0; i < 4; ++i) {
          if (materialized.coefficient(Variable(i)) !=
              source.coefficient(Variable(i))) {
            return false;
          }
        }
        for (dimension_type index : {dimension_type(4), dimension_type(8)}) {
          try {
            (void)source.coefficient(Variable(index));
            return false;
          } catch (const std::invalid_argument&) {
          }
        }
        source.set_representation(s);
        source.set_representation(s);
        if (!same_fields(source, copy) || source.representation() != s) {
          return false;
        }
        source.set_space_dimension(2);
        if (copy.space_dimension() != 4 ||
            materialized.space_dimension() != 4) {
          return false;
        }
        source.m_swap(copy);
        swap(source, copy);
        source.m_swap(source);
        swap(source, source);
        std::unique_ptr<Generator> survivor;
        {
          Generator owner(copy);
          survivor.reset(new Generator(owner));
        }
        if (!same_fields(*survivor, copy)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000187 Checks dimensioned copies and valid resizing.
    @verifies PPL-SPEC-000188 Checks permutations and inserted zero
   coordinates.
    @verifies PPL-SPEC-000189 Checks coordinate removal and collapsed
   directions. */
bool
generator_coordinate_transformations() {
  const Coordinates original{2, 0, -3, 1, 0};
  for (Generator::Type kind : kinds) {
    for (Representation r : representations) {
      const Generator source = generator(kind, original, 2, r);
      Generator resized(source, dimension_type(2)),
        extended(source, dimension_type(7), r);
      if (!matches_geometry(resized, kind, Coordinates{2, 0}, 2) ||
          !matches_geometry(extended, kind, Coordinates{2, 0, -3, 1, 0, 0, 0},
                            2)) {
        return false;
      }
      resized.set_space_dimension(5);
      if (!matches_geometry(resized, kind, Coordinates{2, 0, 0, 0, 0}, 2)) {
        return false;
      }
      Generator changed(source);
      changed.swap_space_dimensions(Variable(0), Variable(3));
      if (!matches_geometry(changed, kind, Coordinates{1, 0, -3, 2, 0}, 2)) {
        return false;
      }
      changed = source;
      changed.permute_space_dimensions(
        {Variable(0), Variable(2), Variable(3)});
      if (!matches_geometry(changed, kind, Coordinates{1, 0, 2, -3, 0}, 2)) {
        return false;
      }
      changed.permute_space_dimensions({});
      changed.permute_space_dimensions({Variable(1)});
      for (dimension_type insertion :
           {dimension_type(0), dimension_type(2), dimension_type(5)}) {
        changed = source;
        changed.shift_space_dimensions(Variable(insertion), 2);
        Coordinates expected = original;
        expected.insert(expected.begin() + insertion, 2, 0);
        if (!matches_geometry(changed, kind, expected, 2)) {
          return false;
        }
      }
      changed = source;
      if (!changed.remove_space_dimensions(Variables_Set())) {
        return false;
      }
      Variables_Set remove;
      remove.insert(Variable(1));
      remove.insert(Variable(3));
      if (!changed.remove_space_dimensions(remove) ||
          !matches_geometry(changed, kind, Coordinates{2, -3, 0}, 2)) {
        return false;
      }
      remove = Variables_Set(Variable(0), Variable(2));
      const bool survived = changed.remove_space_dimensions(remove);
      if (kind == Generator::LINE || kind == Generator::RAY) {
        if (survived ||
            !matches_geometry(changed, Generator::POINT, Coordinates{})) {
          return false;
        }
      } else if (!survived ||
                 !matches_geometry(changed, kind, Coordinates{}, 2)) {
        return false;
      }
    }
  }
  return Generator::max_space_dimension() ==
         Linear_Expression::max_space_dimension();
}

/*! @verifies PPL-SPEC-000191 Checks geometric equivalence and stored identity
 * with rational oracles. */
bool
generator_equivalence_and_identity() {
  const Coordinates a{2, 0, -3}, scaled{4, 0, -6}, negative{-2, 0, 3};
  for (Generator::Type kind : kinds) {
    const Generator first = generator(kind, a, 2), copy(first, DENSE);
    const Generator equivalent = generator(kind, scaled, 4);
    const Generator different = generator(kind, Coordinates{2, 1, -3}, 2);
    const Generator dimensioned(first, dimension_type(4));
    if (!first.is_equivalent_to(copy) || !first.is_equal_to(copy) ||
        !(first == equivalent) || first != equivalent ||
        first.is_equivalent_to(different) ||
        first.is_equivalent_to(dimensioned)) {
      return false;
    }
    if (kind == Generator::LINE || kind == Generator::RAY) {
      const Generator opposite = generator(kind, negative);
      if (first.is_equivalent_to(opposite) != (kind == Generator::LINE)) {
        return false;
      }
    }
  }
  const Generator included = point(Variable(0)),
                  closure = closure_point(Variable(0));
  return !included.is_equivalent_to(closure);
}

/*!
  @verifies PPL-SPEC-000192
  @verifies PPL-SPEC-000195
  @verifies PPL-SPEC-000196
  @verifies PPL-SPEC-000197
  @verifies PPL-SPEC-000198
  @verifies PPL-SPEC-000199
  @verifies PPL-SPEC-000200
*/
bool
interval_membership(const Generator_System& gs, bool open,
                    bool lower_bounded_only = false) {
  const NNC_Polyhedron polyhedron(gs);
  const Variable x(0);
  for (int numerator = -2; numerator <= 6; ++numerator) {
    const Generator query = point(numerator * x, 2);
    const mpq_class coordinate(numerator, 2);
    const bool expected = lower_bounded_only ? coordinate >= 0
                          : open ? coordinate > 0 && coordinate < 2
                                 : coordinate >= 0 && coordinate <= 2;
    if (polyhedron.relation_with(query).implies(
          Poly_Gen_Relation::subsumes()) != expected) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000192
  @verifies PPL-SPEC-000193
  @verifies PPL-SPEC-000194
  @verifies PPL-SPEC-000195
  @verifies PPL-SPEC-000196
  @verifies PPL-SPEC-000197
  @verifies PPL-SPEC-000198
  @verifies PPL-SPEC-000199
  @verifies PPL-SPEC-000200
*/
Generator_System
open_segment(Representation r) {
  const Variable x(0);
  Generator_System gs(r);
  gs.insert(closure_point(0 * x));
  gs.insert(point(x));
  gs.insert(closure_point(2 * x));
  return gs;
}

/*! @verifies PPL-SPEC-000195 Checks independent closed/open hull and
   supporting-point examples.
    @verifies PPL-SPEC-000197 Checks insertion, copied-source preservation and
   recycled ownership.
    @verifies PPL-SPEC-000198 Checks container emptiness, dimensions and
   collapsed directions. */
bool
generator_system_hulls_and_insertion() {
  static_assert(Generator_System::default_representation == SPARSE);
  const Variable x(0), z(2);
  if (Generator_System::zero_dim_univ().empty() ||
      Generator_System::zero_dim_univ().space_dimension() != 0) {
    return false;
  }
  for (Representation r : representations) {
    Generator_System empty(r);
    if (!empty.empty() || empty.space_dimension() != 0) {
      return false;
    }
    empty.set_space_dimension(4);
    if (!empty.empty() || empty.space_dimension() != 4) {
      return false;
    }
    Generator_System closed(r);
    closed.insert(point(0 * x));
    closed.insert(point(2 * x));
    if (!interval_membership(closed, false)) {
      return false;
    }
    Generator_System open = open_segment(r);
    if (!interval_membership(open, true)) {
      return false;
    }
    Generator copied = point(x, 2);
    open.insert(copied);
    open.insert(*open.begin());
    if (!matches_geometry(copied, Generator::POINT, Coordinates{1}, 2) ||
        !interval_membership(open, true)) {
      return false;
    }
    Generator recycled = point(x, 2);
    open.insert(std::move(recycled));
    if (!interval_membership(open, true)) {
      return false;
    }
    Generator_System halfline(ray(x), r);
    if (halfline.empty()) {
      return false;
    }
    halfline.insert(point(0 * x));
    if (!interval_membership(halfline, false, true)) {
      return false;
    }
    Generator_System shrink(r);
    shrink.insert(point(2 * x + z, 2));
    shrink.insert(ray(z));
    shrink.insert(line(z));
    shrink.set_space_dimension(1);
    for (auto& element : shrink) {
      if (!element.is_point() ||
          !matches_geometry(element, Generator::POINT, Coordinates{2}, 2)) {
        return false;
      }
    }
    shrink.set_space_dimension(0);
    if (shrink.empty() || !shrink.begin()->is_point() ||
        shrink.begin()->space_dimension() != 0) {
      return false;
    }
    open.clear();
    if (!open.empty() || open.space_dimension() != 0 ||
        open.representation() != r) {
      return false;
    }
  }
  return Generator_System::max_space_dimension() ==
         Generator::max_space_dimension();
}

/*! @verifies PPL-SPEC-000196 Checks system owning values, swaps and
   representation conversion.
    @verifies PPL-SPEC-000199 Checks independent forward iterator positions
   and public geometry. */
bool
generator_system_values_and_iterators() {
  for (Representation r : representations) {
    for (Representation s : representations) {
      Generator_System source = open_segment(r), copied(source),
                       changed(source, s), assigned;
      if (!interval_membership(copied, true) ||
          !interval_membership(changed, true) ||
          copied.representation() != r || changed.representation() != s ||
          &(assigned = source) != &assigned) {
        return false;
      }
      Generator_System& alias = assigned;
      if (&(assigned = alias) != &assigned) {
        return false;
      }
      Generator_System moved(std::move(source));
      if (!interval_membership(moved, true) ||
          !interval_membership(source, true) ||
          &(assigned = std::move(source)) != &assigned) {
        return false;
      }
      source.set_representation(s);
      source.set_representation(s);
      if (!interval_membership(source, true) ||
          source.representation() != s) {
        return false;
      }
      auto first = source.begin(), copy(first);
      Generator_System::const_iterator empty, empty_copy(empty);
      if (&(empty_copy = first) != &empty_copy || empty_copy != first ||
          &*first != first.operator->()) {
        return false;
      }
      auto old = first++;
      if (old != copy || first == old || &++old != &old || old != first) {
        return false;
      }
      for (auto& element : source) {
        if (element.space_dimension() != 1 || element.representation() != s) {
          return false;
        }
      }
      std::unique_ptr<Generator_System> survivor;
      {
        Generator_System owner(source);
        survivor.reset(new Generator_System(owner));
      }
      source.clear();
      source.m_swap(copied);
      swap(source, copied);
      source.m_swap(source);
      swap(source, source);
      if (!source.empty() || !interval_membership(copied, true) ||
          !interval_membership(*survivor, true)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Scoped capture for no-argument serialization checks.
  @verifies PPL-SPEC-000192
  @verifies PPL-SPEC-000200
*/
class Error_Output {
public:
  /*!
    \brief Scoped capture for no-argument serialization checks.
    \param sink Stream receiving the controlled output.
    @verifies PPL-SPEC-000192
    @verifies PPL-SPEC-000200
  */
  explicit Error_Output(std::ostream& sink)
    : saved(std::cerr.rdbuf(sink.rdbuf())) {
  }

  /*!
    \brief Scoped capture for no-argument serialization checks.
    @verifies PPL-SPEC-000192
    @verifies PPL-SPEC-000200
  */
  ~Error_Output() {
    std::cerr.rdbuf(saved);
  }

private:
  std::streambuf* saved;
};

/*! @verifies PPL-SPEC-000192 Checks all-kind generator reloads and ordinary
   malformed rejection.
    @verifies PPL-SPEC-000200 Checks system reload with NNC hull and encoded
   representation. */
bool
reloadable_generators_and_systems() {
  for (Representation r : representations) {
    for (Representation s : representations) {
      for (Generator::Type kind : kinds) {
        const Generator original =
          generator(kind, Coordinates{2, 0, -3, 0}, 2, r);
        std::ostringstream output, error;
        original.ascii_dump(output);
        {
          Error_Output redirect(error);
          original.ascii_dump();
        }
        if (error.str() != output.str()) {
          return false;
        }
        Generator loaded(s);
        std::istringstream input(output.str() + " trailing");
        std::string trailing;
        if (!loaded.ascii_load(input) || !same_fields(loaded, original) ||
            loaded.representation() != s || !(input >> trailing) ||
            trailing != "trailing") {
          return false;
        }
      }
      for (bool populated : {false, true}) {
        Generator_System original(r);
        if (populated) {
          original = open_segment(r);
        } else {
          original.set_space_dimension(3);
        }
        std::ostringstream output, error;
        original.ascii_dump(output);
        {
          Error_Output redirect(error);
          original.ascii_dump();
        }
        if (output.str() != error.str()) {
          return false;
        }
        Generator_System loaded(s);
        std::istringstream input(output.str());
        if (!loaded.ascii_load(input) ||
            loaded.space_dimension() != original.space_dimension() ||
            loaded.representation() != r) {
          return false;
        }
        if (populated ? !interval_membership(loaded, true)
                      : !loaded.empty()) {
          return false;
        }
      }
    }
  }
  for (const char* invalid : {"", "size", "size 2 1", "size 1 1 bad (C)",
                              "size 1 1 P bad", "size 1 1 C (C)"}) {
    Generator target;
    std::istringstream input(invalid);
    if (target.ascii_load(input)) {
      return false;
    }
    std::istringstream replacement("size 2 2 1 P (C)");
    if (!target.ascii_load(replacement) ||
        !matches_geometry(target, Generator::POINT, Coordinates{1}, 2)) {
      return false;
    }
  }
  for (const char* invalid :
       {"", "bad", "topology bad", "topology NECESSARILY_CLOSED",
        "topology NECESSARILY_CLOSED 0 wrong"}) {
    Generator_System target;
    std::istringstream input(invalid);
    if (target.ascii_load(input)) {
      return false;
    }
    const Generator_System original = open_segment(SPARSE);
    std::ostringstream output;
    original.ascii_dump(output);
    std::istringstream replacement(output.str());
    if (!target.ascii_load(replacement) ||
        !interval_membership(target, true)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000192 Checks expression rejection before generator
    kind/topology parsing and complete replacement after failures. */
bool
failed_expression_stops_generator_reload() {
  for (Representation r : representations) {
    for (const char* prefix : {"nonsense", "size 0"}) {
      Generator target = generator(Generator::POINT, Coordinates{1}, 2, r);
      std::istringstream input(std::string(prefix) + " P (C) trailing");
      if (target.ascii_load(input)) {
        return false;
      }
      std::string kind, topology, trailing;
      if (!(input >> kind >> topology >> trailing) || kind != "P" ||
          topology != "(C)" || trailing != "trailing") {
        return false;
      }
      std::istringstream good("size 2 2 1 P (C)");
      if (!target.ascii_load(good) || target.representation() != r ||
          !matches_geometry(target, Generator::POINT, Coordinates{1}, 2)) {
        return false;
      }
    }
    for (const char* invalid :
         {"size 2 bad 1 P (C)", "size 2 2 1 P broken"}) {
      Generator target(r);
      std::istringstream input(invalid);
      if (target.ascii_load(input)) {
        return false;
      }
      // Failure can leave partial fields. Inspect only after full
      // replacement.
      std::istringstream good("size 2 2 1 P (C)");
      if (!target.ascii_load(good) || target.representation() != r ||
          !matches_geometry(target, Generator::POINT, Coordinates{1}, 2)) {
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000193 */
void
indexed_formatter(std::ostream& stream, Variable variable) {
  stream << 'v' << variable.id();
}

/*!
  \brief Scoped variable formatter for readable descriptor output checks.
  @verifies PPL-SPEC-000193
*/
class Coordinate_Formatter {
public:
  /*!
    \brief Scoped variable formatter for readable descriptor output checks.
    @verifies PPL-SPEC-000193
  */
  Coordinate_Formatter() : saved(Variable::get_output_function()) {
    Variable::set_output_function(indexed_formatter);
  }

  /*!
    \brief Scoped variable formatter for readable descriptor output checks.
    @verifies PPL-SPEC-000193
  */
  ~Coordinate_Formatter() {
    Variable::set_output_function(saved);
  }

private:
  Variable::output_function_type* saved;
};

/*! @verifies PPL-SPEC-000193 Checks literal all-kind/type displays and system
   separators.
    @verifies PPL-SPEC-000194 Checks invariant/memory queries and unchanged
   geometry. */
bool
generator_output_and_diagnostics() {
  Coordinate_Formatter names;
  const Coordinates coordinates{2, 0, -3};
  const char* text[] = {"l(2*v0 - 3*v2)", "r(2*v0 - 3*v2)",
                        "p((2*v0 - 3*v2)/2)", "c((2*v0 - 3*v2)/2)"};
  const char* types[] = {"LINE", "RAY", "POINT", "CLOSURE_POINT"};
  for (Representation r : representations) {
    for (unsigned i = 0; i < 4; ++i) {
      const Generator g = generator(kinds[i], coordinates, 2, r);
      std::ostringstream output, type, error;
      if (&IO_Operators::operator<<(output, g) != &output ||
          output.str() != text[i] ||
          &IO_Operators::operator<<(type, g.type()) != &type ||
          type.str() != types[i]) {
        return false;
      }
      {
        Error_Output redirect(error);
        g.print();
      }
      if (error.str() != text[i] || !g.OK() ||
          g.total_memory_in_bytes() !=
            sizeof(g) + g.external_memory_in_bytes()) {
        return false;
      }
    }
    Generator_System gs(r);
    std::ostringstream empty;
    if (&IO_Operators::operator<<(empty, gs) != &empty ||
        empty.str() != "false") {
      return false;
    }
    gs = open_segment(r);
    std::ostringstream output, expected, error;
    bool first = true;
    for (auto& element : gs) {
      if (!first) {
        expected << ", ";
      }
      first = false;
      IO_Operators::operator<<(expected, element);
    }
    IO_Operators::operator<<(output, gs);
    {
      Error_Output redirect(error);
      gs.print();
    }
    if (output.str() != expected.str() || error.str() != expected.str() ||
        !gs.OK() ||
        gs.total_memory_in_bytes() !=
          sizeof(gs) + gs.external_memory_in_bytes()) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001579
   @verifies PPL-SPEC-001580
   @verifies PPL-SPEC-001581
   @verifies PPL-SPEC-001582
   @verifies PPL-SPEC-001653 */
class Generator_Metric_Rounding {
public:
  /* @verifies PPL-SPEC-001579
     @verifies PPL-SPEC-001580
     @verifies PPL-SPEC-001581
     @verifies PPL-SPEC-001582
     @verifies PPL-SPEC-001653 */
  Generator_Metric_Rounding() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    saved = std::fegetround();
    ready = saved != -1 && std::fesetround(FE_UPWARD) == 0;
#endif
  }

  /* @verifies PPL-SPEC-001579
     @verifies PPL-SPEC-001580
     @verifies PPL-SPEC-001581
     @verifies PPL-SPEC-001582
     @verifies PPL-SPEC-001653 */
  ~Generator_Metric_Rounding() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    if (saved != -1) {
      std::fesetround(saved);
    }
#endif
  }

  /* @verifies PPL-SPEC-001579
     @verifies PPL-SPEC-001580
     @verifies PPL-SPEC-001581
     @verifies PPL-SPEC-001582
     @verifies PPL-SPEC-001653 */
  bool
  valid() const {
    return ready;
  }

  /* @verifies PPL-SPEC-001579
     @verifies PPL-SPEC-001580
     @verifies PPL-SPEC-001581
     @verifies PPL-SPEC-001582
     @verifies PPL-SPEC-001653 */
  bool
  unchanged() const {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    return std::fegetround() == FE_UPWARD;
#else
    return true;
#endif
  }

private:
  bool ready = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  int saved = -1;
#endif
};

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
using Generator_Metric_Number =
  Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
using Generator_Metric_Coordinates = std::vector<mpq_class>;

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename Work>
bool
supplied_generator_metric(unsigned metric, Generator_Metric_Number& result,
                          const Generator& x, const Generator& y,
                          Rounding_Dir direction) {
  Work running, first, second;
  if (metric == 0) {
    return rectilinear_distance_assign(result, x, y, direction, running,
                                       first, second);
  }
  if (metric == 1) {
    return euclidean_distance_assign(result, x, y, direction, running, first,
                                     second);
  }
  return l_infinity_distance_assign(result, x, y, direction, running, first,
                                    second);
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename Raw>
bool
generator_metric(unsigned metric, unsigned form,
                 Generator_Metric_Number& result, const Generator& x,
                 const Generator& y, Rounding_Dir direction) {
  if (form == 0) {
    return supplied_generator_metric<Raw>(metric, result, x, y, direction);
  }
  if (form == 1) {
    return supplied_generator_metric<
      Checked_Number<Raw, Extended_Number_Policy>>(metric, result, x, y,
                                                   direction);
  }
  if (form == 2) {
    if (metric == 0) {
      return rectilinear_distance_assign<Raw, mpq_class>(result, x, y,
                                                         direction);
    }
    if (metric == 1) {
      return euclidean_distance_assign<Raw, mpq_class>(result, x, y,
                                                       direction);
    }
    return l_infinity_distance_assign<Raw, mpq_class>(result, x, y,
                                                      direction);
  }
  if (metric == 0) {
    return rectilinear_distance_assign(result, x, y, direction);
  }
  if (metric == 1) {
    return euclidean_distance_assign(result, x, y, direction);
  }
  return l_infinity_distance_assign(result, x, y, direction);
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
bool
generator_metric_geometry(const Generator& value,
                          const Generator_Metric_Coordinates& model) {
  if (value.is_line_or_ray() || value.space_dimension() != model.size() ||
      !value.OK()) {
    return false;
  }
  mpq_class divisor;
  if (assign_r(divisor, value.divisor(), ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  for (dimension_type i = 0; i != model.size(); ++i) {
    mpq_class numerator;
    if (assign_r(numerator, value.coefficient(Variable(i)),
                 ROUND_NOT_NEEDED) != V_EQ ||
        numerator / divisor != model[i]) {
      return false;
    }
  }
  return true;
}

// Compare L2 through exact squared inequalities, without an approximate root.
/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
bool
generator_metric_bound(unsigned metric, const Generator_Metric_Number& result,
                       const Generator_Metric_Coordinates& x,
                       const Generator_Metric_Coordinates& y,
                       Rounding_Dir direction) {
  if (is_not_a_number(result)) {
    return false;
  }
  if (is_plus_infinity(result)) {
    return round_up(direction);
  }
  if (is_minus_infinity(result)) {
    return false;
  }
  mpq_class sum = 0, squares = 0, maximum = 0;
  for (unsigned i = 0; i != x.size(); ++i) {
    mpq_class difference = x[i] - y[i];
    if (difference < 0) {
      difference = -difference;
    }
    sum += difference;
    squares += difference * difference;
    if (difference > maximum) {
      maximum = difference;
    }
  }
  const mpq_class value = result.raw_value();
  if (metric == 1) {
    if (round_down(direction)) {
      return value >= 0 && value * value <= squares;
    }
    return value >= 0 && value * value >= squares;
  }
  const mpq_class exact = metric == 0 ? sum : maximum;
  return value >= 0 &&
         (round_down(direction) ? value <= exact : value >= exact);
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename Raw>
bool
generator_metric_pair(const Generator& x, const Generator& y,
                      const Generator_Metric_Coordinates& left,
                      const Generator_Metric_Coordinates& right) {
  if (left.size() != right.size() || !generator_metric_geometry(x, left) ||
      !generator_metric_geometry(y, right)) {
    return false;
  }
  const Generator saved_x(x), saved_y(y);
  for (Rounding_Dir direction :
       {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
        ROUND_UP | ROUND_STRICT_RELATION}) {
    for (unsigned metric = 0; metric != 3; ++metric) {
      for (unsigned form = 0; form != 4; ++form) {
        Generator_Metric_Number forward, backward, self;
        if (!generator_metric<Raw>(metric, form, forward, x, y, direction) ||
            !generator_metric_bound(metric, forward, left, right,
                                    direction) ||
            !generator_metric<Raw>(metric, form, backward, y, x, direction) ||
            !generator_metric_bound(metric, backward, right, left,
                                    direction) ||
            !generator_metric<Raw>(metric, form, self, x, x, direction) ||
            !generator_metric_bound(metric, self, left, left, direction) ||
            !x.OK() || !y.OK() || !x.is_equal_to(saved_x) ||
            !y.is_equal_to(saved_y) ||
            x.representation() != saved_x.representation() ||
            y.representation() != saved_y.representation()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename Raw>
bool
generator_sparse_metric_catalog() {
  for (unsigned pattern = 0; pattern != 9; ++pattern) {
    const dimension_type dimension = pattern == 8 ? 63 : 64;
    Linear_Expression x, y;
    x.set_space_dimension(dimension);
    y.set_space_dimension(dimension);
    Generator_Metric_Coordinates left(dimension, 0), right(dimension, 0);
    for (dimension_type i = 0; i != dimension; ++i) {
      const bool xa = pattern == 0 || pattern == 2 || pattern == 5 ? false
                      : pattern == 4 ? true : i == 1;
      const bool ya = pattern == 0 || pattern == 1 ? false
                      : pattern == 4 || pattern == 5 ? true
                      : pattern == 3 ? i == 3 : i == 1;
      if (xa) {
        x.set_coefficient(Variable(i), Coefficient(1));
        left[i] = mpq_class(1, 3);
      }
      if (ya) {
        y.set_coefficient(Variable(i), Coefficient(1));
        right[i] = mpq_class(1, 3);
      }
    }
    const Representation xr = pattern == 6 ? DENSE : SPARSE;
    const Representation yr = pattern == 7 ? DENSE : SPARSE;
    if (!generator_metric_pair<Raw>(point(x, 3, xr), closure_point(y, 3, yr),
                                     left, right)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename Raw>
bool
generator_metric_catalog() {
  const Variable x(0), y(1);
  for (Representation representation : {DENSE, SPARSE}) {
    const Generator a = point(x - 2 * y, 3, representation);
    const Generator b = closure_point(x - 2 * y, 3, representation);
    const Generator c = point(-x + y, 3, representation);
    const Generator negative = point(-x - 5 * y, 3, representation);
    const Generator integral_x = point(3 * x + 0 * y, 1, representation);
    const Generator integral_y =
      closure_point(0 * x + 4 * y, 1, representation);
    const Generator_Metric_Coordinates first = {mpq_class(1, 3),
                                                mpq_class(-2, 3)};
    const Generator_Metric_Coordinates second = {mpq_class(-1, 3),
                                                 mpq_class(1, 3)};
    const Generator_Metric_Coordinates below = {mpq_class(-1, 3),
                                                mpq_class(-5, 3)};
    if (!generator_metric_pair<Raw>(a, b, first, first) ||
        !generator_metric_pair<Raw>(a, c, first, second) ||
        !generator_metric_pair<Raw>(negative, negative, below, below) ||
        !generator_metric_pair<Raw>(integral_x, integral_y, {3, 0}, {0, 4})) {
      return false;
    }
    const Generator zero = point(representation);
    const Generator closure_zero = closure_point(representation);
    if (!generator_metric_pair<Raw>(zero, closure_zero, {}, {})) {
      return false;
    }
    const Generator incompatible[] = {ray(x, representation),
                                      line(x, representation),
                                      point(x, 3, representation)};
    for (const Generator& other : incompatible) {
      const Generator saved(other);
      for (unsigned metric = 0; metric != 3; ++metric) {
        for (unsigned form = 0; form != 4; ++form) {
          Generator_Metric_Number result;
          if (generator_metric<Raw>(metric, form, result, a, other,
                                    ROUND_DOWN) ||
              !other.OK() || !other.is_equal_to(saved) ||
              !generator_metric<Raw>(metric, form, result, zero, closure_zero,
                                     ROUND_DOWN) ||
              result != 0) {
            return false;
          }
        }
      }
    }
  }
  return generator_sparse_metric_catalog<Raw>();
}

/*!
  @verifies PPL-SPEC-001579
  @verifies PPL-SPEC-001580
  @verifies PPL-SPEC-001581
  @verifies PPL-SPEC-001582
  @verifies PPL-SPEC-001653
*/
template <typename Float>
bool
native_generator_metric_catalog() {
  bool good = generator_metric_catalog<Float>();
#ifdef PPL_GMP_INTEGERS
  if constexpr (std::numeric_limits<Float>::radix == 2) {
    mpz_class denominator = 1;
    mpz_mul_2exp(denominator.get_mpz_t(), denominator.get_mpz_t(),
                 std::numeric_limits<Float>::digits + 2);
    const Variable x(0);
    const Generator farther =
      point(Coefficient(denominator + 2) * x, Coefficient(denominator));
    const Generator nearer =
      point(Coefficient(denominator + 1) * x, Coefficient(denominator));
    const Generator farther_negative =
      point(-Coefficient(denominator + 2) * x, Coefficient(denominator));
    const Generator nearer_negative =
      point(-Coefficient(denominator + 1) * x, Coefficient(denominator));
    mpq_class first(denominator + 2, denominator);
    mpq_class second(denominator + 1, denominator);
    first.canonicalize();
    second.canonicalize();
    good = generator_metric_pair<Float>(farther, nearer, {first}, {second}) &&
           generator_metric_pair<Float>(farther_negative, nearer_negative,
                                        {-first}, {-second}) &&
           good;
  }
#endif
  return good;
}

/*! Checks directed point-coordinate norms, source frames and metric
   rejection.     @verifies PPL-SPEC-001579
    @verifies PPL-SPEC-001580
    @verifies PPL-SPEC-001581
    @verifies PPL-SPEC-001582
    @verifies PPL-SPEC-001653
*/
bool
generator_directed_distances_preserve_sources() {
  Generator_Metric_Rounding rounding;
  if (!rounding.valid()) {
    return false;
  }
  bool good = generator_metric_catalog<mpq_class>() &&
              generator_metric_catalog<mpz_class>() &&
              generator_metric_catalog<int>();
#if PPL_SUPPORTED_FLOAT
  good = native_generator_metric_catalog<float>() && good;
#endif
#if PPL_SUPPORTED_DOUBLE
  good = native_generator_metric_catalog<double>() && good;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  good = native_generator_metric_catalog<long double>() && good;
#endif
  return good && rounding.unchanged();
}

/*! @verifies PPL-SPEC-000198 Checks projected mixed point/closure-point
    systems retain truthful certificates and their exact coordinate image. */
bool
generator_dimension_shrink_preserves_valid_systems() {
  const Variable x(0);
  for (Representation storage : representations) {
    const Generator_System original = open_segment(storage);
    std::ostringstream output;
    original.ascii_dump(output);
    if (output.str().find("(sorted)") == std::string::npos) {
      return false;
    }
    for (dimension_type dimension :
         {dimension_type(0), dimension_type(1), dimension_type(3)}) {
      Generator_System changed(storage);
      std::istringstream input(output.str());
      if (!changed.ascii_load(input)) {
        return false;
      }
      changed.set_space_dimension(dimension);
      if (!changed.OK() || changed.space_dimension() != dimension ||
          changed.representation() != storage || changed.empty()) {
        return false;
      }
      for (const Generator& g : changed) {
        if (!g.OK() || g.space_dimension() != dimension) {
          return false;
        }
      }
      NNC_Polyhedron expected(dimension, UNIVERSE);
      if (dimension != 0) {
        expected.add_constraint(x > 0);
        expected.add_constraint(x < 2);
        for (dimension_type i = 1; i < dimension; ++i) {
          expected.add_constraint(Variable(i) == 0);
        }
      }
      const NNC_Polyhedron actual(changed);
      if (actual != expected || !interval_membership(original, true)) {
        return false;
      }
    }
    Generator_System empty(storage);
    empty.set_space_dimension(2);
    empty.set_space_dimension(0);
    if (!empty.OK() || !empty.empty() || empty.space_dimension() != 0) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000191
*/
Generator
promoted_comparison_generator(const Generator& source) {
  Generator_System carrier(source.representation());
  carrier.insert(source);
  carrier.insert(generator(Generator::CLOSURE_POINT,
                           Coordinates(source.space_dimension(), 0), 1,
                           source.representation()));
  for (const Generator& row : carrier) {
    if (row.type() == source.type()) {
      return row;
    }
  }
  throw std::logic_error("Missing promoted comparison generator.");
}

/*!
  @verifies PPL-SPEC-000191
*/
bool
generator_comparison_pair(const Generator& left, const Generator& right,
                          bool expected) {
  const Generator saved_left(left), saved_right(right);
  return left.is_equivalent_to(right) == expected &&
         right.is_equivalent_to(left) == expected &&
         (left == right) == expected && (left != right) != expected &&
         left.is_equal_to(saved_left) && right.is_equal_to(saved_right) &&
         left.representation() == saved_left.representation() &&
         right.representation() == saved_right.representation();
}

/*! @verifies PPL-SPEC-000191 Checks rational divisors and signed directions
    across closed/NNC topology, storage, kinds and declared dimensions. */
bool
generator_equivalence_retains_public_divisors() {
  const Coordinates coordinates{2, 0, -3};
  for (Representation storage : representations) {
    const Representation other = storage == DENSE ? SPARSE : DENSE;
    for (Generator::Type kind :
         {Generator::POINT, Generator::RAY, Generator::LINE}) {
      const Generator first = generator(kind, coordinates, 2, storage);
      const Generator same = promoted_comparison_generator(
        generator(kind, Coordinates{4, 0, -6}, 4, other));
      const Generator opposite = promoted_comparison_generator(
        generator(kind, Coordinates{-2, 0, 3}, 2, other));
      const Generator shifted = promoted_comparison_generator(
        generator(kind, Coordinates{2, 1, -3}, 2, other));
      if (!matches_geometry(first, kind, coordinates, 2) ||
          !matches_geometry(same, kind, Coordinates{4, 0, -6}, 4) ||
          !matches_geometry(opposite, kind, Coordinates{-2, 0, 3}, 2) ||
          !generator_comparison_pair(first, same, true) ||
          !generator_comparison_pair(first, opposite,
                                     kind == Generator::LINE) ||
          !generator_comparison_pair(first, shifted, false)) {
        return false;
      }
      const Generator larger(same, dimension_type(4));
      if (!generator_comparison_pair(first, larger, false)) {
        return false;
      }
    }
    const Generator first =
      generator(Generator::POINT, coordinates, 2, storage);
    const Generator different = promoted_comparison_generator(
      generator(Generator::POINT, Coordinates{4, 0, -6}, 3, other));
    if (!matches_geometry(different, Generator::POINT, Coordinates{4, 0, -6},
                          3) ||
        !generator_comparison_pair(first, different, false)) {
      return false;
    }
    const Generator nnc_first = promoted_comparison_generator(first);
    const Generator nnc_different = promoted_comparison_generator(
      generator(Generator::POINT, coordinates, 3, other));
    if (!generator_comparison_pair(nnc_first, nnc_different, false)) {
      return false;
    }
    const Generator closure =
      generator(Generator::CLOSURE_POINT, coordinates, 2, other);
    if (!generator_comparison_pair(first, closure, false) ||
        !generator_comparison_pair(closure,
                                   generator(Generator::CLOSURE_POINT,
                                             Coordinates{4, 0, -6}, 4,
                                             storage),
                                   true)) {
      return false;
    }
    const Generator origin =
      generator(Generator::POINT, Coordinates{}, 3, storage);
    if (!generator_comparison_pair(
          origin, promoted_comparison_generator(origin), true)) {
      return false;
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-000192
*/
std::string numeric_reload_record(Representation storage, long constant,
                                  const std::vector<int>& coefficients) {
  Linear_Expression expression(storage);
  expression.set_space_dimension(coefficients.size());
  expression.set_inhomogeneous_term(constant);
  for (unsigned i = 0; i < coefficients.size(); ++i)
    expression.set_coefficient(Variable(i), coefficients[i]);
  std::ostringstream out;
  expression.ascii_dump(out);
  return out.str();
}

/*! @verifies PPL-SPEC-000192 */
bool generator_reload_rejects_invalid_numeric_fields() {
  const Variable x(0);
  for (Representation source : {DENSE, SPARSE})
    for (Representation target : {DENSE, SPARSE}) {
      const Generator original = point(x, 2, source);
      std::ostringstream valid;
      original.ascii_dump(valid);
      const std::vector<std::string> bad = {
        numeric_reload_record(source, 1, {1}),
        numeric_reload_record(source, 1, {1}) + " P",
        numeric_reload_record(source, 1, {1}) + " L (C)\n",
        numeric_reload_record(source, 0, {0}) + " R (C)\n",
        numeric_reload_record(source, 0, {0}) + " L (C)\n",
        numeric_reload_record(source, 0, {2, -4}) + " R (C)\n",
        numeric_reload_record(source, -1, {1}) + " P (C)\n",
        numeric_reload_record(source, 0, {1}) + " P (C)\n",
        numeric_reload_record(source, 1, {1, -1}) + " P (NNC)\n",
        numeric_reload_record(source, 1, {1, 0}) + " P (NNC)\n",
        numeric_reload_record(source, 0, {1, 1}) + " R (NNC)\n",
        numeric_reload_record(source, 1, {}) + " P (NNC)\n"};
      for (const auto& record : bad) {
        Generator value(target);
        std::istringstream invalid(record);
        if (value.ascii_load(invalid)) return false;
        std::istringstream replacement(valid.str() + " END");
        std::string suffix;
        if (!value.ascii_load(replacement) || !value.OK()
            || value.representation() != target
            || !value.is_equivalent_to(original)
            || !(replacement >> suffix) || suffix != "END") return false;
      }
    }
  return true;
}


/*! @verifies PPL-SPEC-000200 */
bool
generator_system_reload_checks_dimension_limits() {
  const dimension_type maximum = Generator_System::max_space_dimension();
  if (maximum >= not_a_dimension()) {
    return false;
  }
  for (Representation source : {DENSE, SPARSE}) {
    const Generator_System empty(source);
    std::ostringstream header;
    empty.ascii_dump(header);
    const std::string framed = header.str();
    const auto first = framed.find(" x ") + 3;
    const auto last = framed.find_first_not_of("0123456789", first);
    Generator_System original(source);
    original.insert(point(Variable(0), 1, source));
    std::ostringstream valid;
    original.ascii_dump(valid);
    for (Representation target : {DENSE, SPARSE}) {
      for (dimension_type dimension : {dimension_type(0), dimension_type(1),
                                      dimension_type(3), maximum, maximum + 1,
                                      not_a_dimension()}) {
        std::string record = framed;
        record.replace(first, last - first, std::to_string(dimension));
        Generator_System value(target);
        std::istringstream input(record + " END");
        const bool loaded = value.ascii_load(input);
        if (loaded != (dimension <= maximum)) {
          return false;
        }
        std::string suffix;
        if (loaded && (!value.OK() || value.space_dimension() != dimension
                       || value.representation() != source
                       || !(input >> suffix) || suffix != "END")) {
          return false;
        }
        std::istringstream replacement(valid.str() + " END");
        if (!value.ascii_load(replacement) || !value.OK()
            || value.representation() != source
            || !(replacement >> suffix) || suffix != "END") {
          return false;
        }
        std::ostringstream restored;
        value.ascii_dump(restored);
        if (restored.str() != valid.str()) {
          return false;
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(line_and_ray_construction);
DO_TEST(rational_point_and_closure_factories);
DO_TEST(generator_values_storage_and_views);
DO_TEST(generator_coordinate_transformations);
DO_TEST(generator_equivalence_and_identity);
DO_TEST(generator_system_hulls_and_insertion);
DO_TEST(generator_system_values_and_iterators);
DO_TEST(reloadable_generators_and_systems);
DO_TEST(generator_output_and_diagnostics);
DO_TEST(failed_expression_stops_generator_reload);
DO_TEST(generator_directed_distances_preserve_sources);
DO_TEST(generator_dimension_shrink_preserves_valid_systems);
DO_TEST(generator_equivalence_retains_public_divisors);
  DO_TEST(generator_reload_rejects_invalid_numeric_fields);
DO_TEST(generator_system_reload_checks_dimension_limits);
END_MAIN

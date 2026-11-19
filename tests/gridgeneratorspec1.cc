/* Public grid-generator and grid-generator-system contracts.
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
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000230
  @verifies PPL-SPEC-000233
*/
using Coordinates = std::vector<int>;
/* @verifies PPL-SPEC-000221
   @verifies PPL-SPEC-000222
   @verifies PPL-SPEC-000223
   @verifies PPL-SPEC-000224
   @verifies PPL-SPEC-000225
   @verifies PPL-SPEC-000226
   @verifies PPL-SPEC-000227
   @verifies PPL-SPEC-000228
   @verifies PPL-SPEC-000229
   @verifies PPL-SPEC-000230
   @verifies PPL-SPEC-000231
   @verifies PPL-SPEC-000232
   @verifies PPL-SPEC-000233
   @verifies PPL-SPEC-000234
   @verifies PPL-SPEC-000235
   @verifies PPL-SPEC-000236
   @verifies PPL-SPEC-000237
   @verifies PPL-SPEC-000238
   @verifies PPL-SPEC-000239
   @verifies PPL-SPEC-000240 */
const Representation representations[] = {DENSE, SPARSE};
/*!
  @verifies PPL-SPEC-000225
  @verifies PPL-SPEC-000226
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000228
  @verifies PPL-SPEC-000229
  @verifies PPL-SPEC-000232
  @verifies PPL-SPEC-000233
  @verifies PPL-SPEC-000234
  @verifies PPL-SPEC-000239
  @verifies PPL-SPEC-000240
*/
const Grid_Generator::Type kinds[] = {
  Grid_Generator::LINE, Grid_Generator::PARAMETER, Grid_Generator::POINT};

/*!
  @verifies PPL-SPEC-000221
  @verifies PPL-SPEC-000222
  @verifies PPL-SPEC-000223
  @verifies PPL-SPEC-000224
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000228
  @verifies PPL-SPEC-000230
  @verifies PPL-SPEC-000231
  @verifies PPL-SPEC-000232
  @verifies PPL-SPEC-000233
  @verifies PPL-SPEC-000240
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
  @verifies PPL-SPEC-000230
  @verifies PPL-SPEC-000233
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
  @verifies PPL-SPEC-000225
  @verifies PPL-SPEC-000226
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000228
  @verifies PPL-SPEC-000229
  @verifies PPL-SPEC-000230
  @verifies PPL-SPEC-000231
  @verifies PPL-SPEC-000232
  @verifies PPL-SPEC-000233
  @verifies PPL-SPEC-000234
  @verifies PPL-SPEC-000239
  @verifies PPL-SPEC-000240
*/
Grid_Generator
generator(Grid_Generator::Type kind, const Coordinates& coordinates,
          int divisor = 1, Representation r = SPARSE, int constant = 0) {
  const Linear_Expression e = expression(coordinates, constant, r);
  switch (kind) {
  case Grid_Generator::LINE:
    return Grid_Generator::grid_line(e, r);
  case Grid_Generator::PARAMETER:
    return Grid_Generator::parameter(e, Coefficient(divisor), r);
  case Grid_Generator::POINT:
    return Grid_Generator::grid_point(e, Coefficient(divisor), r);
  }
  throw std::logic_error("Invalid test generator kind.");
}

/*!
  @verifies PPL-SPEC-000221
  @verifies PPL-SPEC-000222
  @verifies PPL-SPEC-000223
  @verifies PPL-SPEC-000224
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000228
  @verifies PPL-SPEC-000230
  @verifies PPL-SPEC-000231
  @verifies PPL-SPEC-000232
  @verifies PPL-SPEC-000233
  @verifies PPL-SPEC-000240
*/
bool
matches_geometry(const Grid_Generator& actual, Grid_Generator::Type kind,
                 const Coordinates& expected, int divisor = 1) {
  if (actual.type() != kind || actual.space_dimension() != expected.size() ||
      !actual.OK()) {
    return false;
  }
  if (kind != Grid_Generator::LINE) {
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
    return actual.all_homogeneous_terms_are_zero();
  }
  const dimension_type index = pivot - expected.begin();
  mpq_class ratio(integer_value(actual.coefficient(Variable(index))),
                  mpz_class(*pivot));
  ratio.canonicalize();
  if (ratio == 0) {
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
  @verifies PPL-SPEC-000225
  @verifies PPL-SPEC-000226
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000229
  @verifies PPL-SPEC-000232
  @verifies PPL-SPEC-000233
  @verifies PPL-SPEC-000240
*/
bool
same_fields(const Grid_Generator& a, const Grid_Generator& b) {
  if (a.type() != b.type() || a.space_dimension() != b.space_dimension()) {
    return false;
  }
  if (!a.is_line() && a.divisor() != b.divisor()) {
    return false;
  }
  for (dimension_type i = 0; i < a.space_dimension(); ++i) {
    if (a.coefficient(Variable(i)) != b.coefficient(Variable(i))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000221 Checks exact rational steps, points and
   continuous directions.
    @verifies PPL-SPEC-000222 Checks nonzero grid-line factories and
   rejection.
    @verifies PPL-SPEC-000223 Checks parameter magnitude, zero steps, divisor
   signs and aliases.
    @verifies PPL-SPEC-000224 Checks rational point/default/shared-origin
   factories. */
bool
grid_generator_factories() {
  static_assert(Grid_Generator::default_representation == SPARSE);
  if (!matches_geometry(Grid_Generator::zero_dim_point(),
                        Grid_Generator::POINT, Coordinates{})) {
    return false;
  }
  const Coordinates coordinates{2, 0, -6, 0};
  for (Representation r : representations) {
    const Linear_Expression e = expression(coordinates, 4, r);
    if (!matches_geometry(Grid_Generator::grid_line(e, r),
                          Grid_Generator::LINE, coordinates) ||
        !matches_geometry(grid_line(e, r), Grid_Generator::LINE,
                          coordinates)) {
      return false;
    }
    for (int divisor : {-4, -1, 1, 4}) {
      const Grid_Generator forms[] = {
        Grid_Generator::parameter(e, Coefficient(divisor), r),
        parameter(e, Coefficient(divisor), r),
        Grid_Generator::grid_point(e, Coefficient(divisor), r),
        grid_point(e, Coefficient(divisor), r)};
      for (unsigned i = 0; i < 4; ++i) {
        if (!matches_geometry(forms[i],
                              i < 2 ? Grid_Generator::PARAMETER
                                    : Grid_Generator::POINT,
                              coordinates, divisor) ||
            forms[i].representation() != r) {
          return false;
        }
      }
    }
    const Grid_Generator units[] = {
      Grid_Generator::parameter(e, r), parameter(e, r),
      Grid_Generator::grid_point(e, r), grid_point(e, r)};
    for (unsigned i = 0; i < 4; ++i) {
      if (!matches_geometry(units[i],
                            i < 2 ? Grid_Generator::PARAMETER
                                  : Grid_Generator::POINT,
                            coordinates)) {
        return false;
      }
    }
    const Grid_Generator defaults[] = {
      Grid_Generator(r), Grid_Generator::grid_point(r), grid_point(r),
      Grid_Generator::parameter(r), parameter(r)};
    for (unsigned i = 0; i < 5; ++i) {
      if (!matches_geometry(defaults[i],
                            i < 3 ? Grid_Generator::POINT
                                  : Grid_Generator::PARAMETER,
                            Coordinates{})) {
        return false;
      }
    }
    const Grid_Generator borrowed = parameter(e, e.inhomogeneous_term(), r);
    if (!matches_geometry(borrowed, Grid_Generator::PARAMETER, coordinates,
                          4)) {
      return false;
    }
    for (bool as_parameter : {false, true}) {
      try {
        const Grid_Generator bad = as_parameter
                                     ? parameter(e, Coefficient(0), r)
                                     : grid_point(e, Coefficient(0), r);
        return false;
      } catch (const std::invalid_argument&) {
      }
    }
    try {
      const Grid_Generator bad =
        grid_line(expression(Coordinates{0, 0}, 7, r), r);
      return false;
    } catch (const std::invalid_argument&) {
    }
    const Grid_Generator zero =
      parameter(expression(Coordinates{0, 0, 0}, 7, r), 3, r);
    if (!matches_geometry(zero, Grid_Generator::PARAMETER,
                          Coordinates{0, 0, 0}, 3) ||
        !zero.all_homogeneous_terms_are_zero() ||
        e.inhomogeneous_term() != 4) {
      return false;
    }
  }
  return matches_geometry(grid_point(), Grid_Generator::POINT,
                          Coordinates{}) &&
         matches_geometry(parameter(), Grid_Generator::PARAMETER,
                          Coordinates{});
}

/*! @verifies PPL-SPEC-000225 Checks owned copies, assignment and swaps.
    @verifies PPL-SPEC-000226 Checks exact field preservation during storage
   conversion.
    @verifies PPL-SPEC-000229 Checks kinds, coefficient/divisor access and
   borrowed views. */
bool
grid_generator_values_storage_and_views() {
  for (Grid_Generator::Type kind : kinds) {
    for (Representation r : representations) {
      for (Representation s : representations) {
        Grid_Generator source =
                         generator(kind, Coordinates{2, 0, -3, 0}, 2, r),
                       copied(source), changed(source, s), assigned;
        if (!same_fields(source, copied) || !same_fields(source, changed) ||
            copied.representation() != r || changed.representation() != s ||
            &(assigned = source) != &assigned) {
          return false;
        }
        Grid_Generator& alias = assigned;
        if (&(assigned = alias) != &assigned) {
          return false;
        }
        Grid_Generator moved(std::move(source));
        if (!same_fields(moved, source) ||
            &(assigned = std::move(source)) != &assigned ||
            !same_fields(source, assigned)) {
          return false;
        }
        if (source.is_line() != (kind == Grid_Generator::LINE) ||
            source.is_parameter() != (kind == Grid_Generator::PARAMETER) ||
            source.is_point() != (kind == Grid_Generator::POINT) ||
            source.is_line_or_parameter() !=
              (kind != Grid_Generator::POINT) ||
            source.is_parameter_or_point() !=
              (kind != Grid_Generator::LINE) ||
            source.all_homogeneous_terms_are_zero()) {
          return false;
        }
        if (source.is_line()) {
          try {
            (void)source.divisor();
            return false;
          } catch (const std::invalid_argument&) {
          }
        }
        for (dimension_type index : {dimension_type(4), dimension_type(8)}) {
          try {
            (void)source.coefficient(Variable(index));
            return false;
          } catch (const std::invalid_argument&) {
          }
        }
        const Linear_Expression view_copy(source.expression());
        if (view_copy.space_dimension() != 4 ||
            view_copy.inhomogeneous_term() != 0) {
          return false;
        }
        for (dimension_type i = 0; i < 4; ++i) {
          if (view_copy.coefficient(Variable(i)) !=
              source.coefficient(Variable(i))) {
            return false;
          }
        }
        source.set_representation(s);
        source.set_representation(s);
        if (!same_fields(source, copied) || source.representation() != s) {
          return false;
        }
        source.set_space_dimension(2);
        if (copied.space_dimension() != 4 ||
            view_copy.space_dimension() != 4) {
          return false;
        }
        source.m_swap(copied);
        swap(source, copied);
        source.m_swap(source);
        swap(source, source);
        std::unique_ptr<Grid_Generator> survivor;
        {
          Grid_Generator owner(copied);
          survivor.reset(new Grid_Generator(owner));
        }
        if (!same_fields(*survivor, copied)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000227 Checks dimensions, hidden divisor relocation and
   coordinate removal.
    @verifies PPL-SPEC-000228 Checks exact signed parameter/point
   transformations. */
bool
grid_generator_coordinate_transformations() {
  const Coordinates original{2, 0, -3, 1, 0};
  for (Grid_Generator::Type kind : kinds) {
    for (Representation r : representations) {
      const Grid_Generator source = generator(kind, original, 2, r);
      Grid_Generator shortened(source, dimension_type(2)),
        extended(source, dimension_type(7), r);
      if (!matches_geometry(shortened, kind, Coordinates{2, 0}, 2) ||
          !matches_geometry(extended, kind, Coordinates{2, 0, -3, 1, 0, 0, 0},
                            2)) {
        return false;
      }
      shortened.set_space_dimension(5);
      if (!matches_geometry(shortened, kind, Coordinates{2, 0, 0, 0, 0}, 2)) {
        return false;
      }
      Grid_Generator changed(source);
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
      Variables_Set removed;
      removed.insert(Variable(1));
      removed.insert(Variable(3));
      changed = source;
      if (!changed.remove_space_dimensions(removed) ||
          !matches_geometry(changed, kind, Coordinates{2, -3, 0}, 2)) {
        return false;
      }
      removed = Variables_Set(Variable(0), Variable(2));
      if (!changed.remove_space_dimensions(removed) ||
          !matches_geometry(changed, kind, Coordinates{}, 2)) {
        return false;
      }
    }
  }
  return Grid_Generator::max_space_dimension() + 1 ==
         Linear_Expression::max_space_dimension();
}

/*! @verifies PPL-SPEC-000230 Checks divisor replacement and borrowed input
   entry values.
    @verifies PPL-SPEC-000231 Checks exact common-divisor scaling and line
   no-op.
    @verifies PPL-SPEC-000232 Checks rational vector equality and exact
   parameter magnitude. */
bool
grid_generator_divisors_scaling_and_equivalence() {
  for (Representation r : representations) {
    for (Grid_Generator::Type kind :
         {Grid_Generator::POINT, Grid_Generator::PARAMETER}) {
      const Grid_Generator source =
        generator(kind, Coordinates{2, 0, -3}, 2, r);
      Grid_Generator changed(source);
      changed.set_divisor(Coefficient(4));
      if (!matches_geometry(changed, kind, Coordinates{2, 0, -3}, 4)) {
        return false;
      }
      changed.set_divisor(changed.coefficient(Variable(0)));
      changed.set_divisor(changed.divisor());
      if (!matches_geometry(changed, kind, Coordinates{2, 0, -3}, 2)) {
        return false;
      }
      changed.scale_to_divisor(Coefficient(6));
      if (!matches_geometry(changed, kind, Coordinates{2, 0, -3}, 2) ||
          changed.divisor() != 6 || !(changed == source) ||
          source != changed || changed.is_equal_to(source)) {
        return false;
      }
      changed.scale_to_divisor(changed.divisor());
      const Grid_Generator equivalent =
        generator(kind, Coordinates{4, 0, -6}, 4, r);
      const Grid_Generator doubled =
        generator(kind, Coordinates{4, 0, -6}, 2, r);
      const Grid_Generator opposite =
        generator(kind, Coordinates{-2, 0, 3}, 2, r);
      if (!(source == equivalent) || source == doubled ||
          source == opposite) {
        return false;
      }
    }
  }
  Grid_Generator line = grid_line(Variable(0));
  const Grid_Generator unchanged(line);
  line.scale_to_divisor(Coefficient(7));
  return line.is_equal_to(unchanged) &&
         line.is_equivalent_to(grid_line(-Variable(0)));
}

/*!
  @verifies PPL-SPEC-000233
  @verifies PPL-SPEC-000234
  @verifies PPL-SPEC-000235
  @verifies PPL-SPEC-000236
  @verifies PPL-SPEC-000237
  @verifies PPL-SPEC-000238
  @verifies PPL-SPEC-000239
  @verifies PPL-SPEC-000240
*/
Grid_Generator_System
periodic_system(Representation r) {
  const Variable x(0);
  Grid_Generator_System gs(r);
  gs.insert(grid_point(x, 2));
  gs.insert(parameter(2 * x));
  return gs;
}

/*!
  @verifies PPL-SPEC-000233
  @verifies PPL-SPEC-000235
  @verifies PPL-SPEC-000236
  @verifies PPL-SPEC-000237
  @verifies PPL-SPEC-000238
  @verifies PPL-SPEC-000240
*/
bool
periodic_membership(const Grid_Generator_System& gs) {
  const Grid grid(gs);
  const Variable x(0);
  for (int numerator = -7; numerator <= 9; ++numerator) {
    const mpq_class coordinate(numerator, 2);
    const bool expected = (numerator - 1) % 4 == 0;
    const bool actual = grid.relation_with(grid_point(numerator * x, 2))
                          .implies(Poly_Gen_Relation::subsumes());
    if (actual != expected) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000235 Checks integer-affine hull, rational offset and
   supporting points.
    @verifies PPL-SPEC-000237 Checks insertion, zero steps and recycled
   ownership.
    @verifies PPL-SPEC-000238 Checks exact row kinds/counts and container
   state. */
bool
grid_generator_system_generation_and_insertion() {
  static_assert(Grid_Generator_System::default_representation == SPARSE);
  const Variable x(0), z(2);
  if (Grid_Generator_System::zero_dim_univ().empty() ||
      !Grid_Generator_System::zero_dim_univ().has_points()) {
    return false;
  }
  for (Representation r : representations) {
    Grid_Generator_System zero(dimension_type(4), r);
    if (!zero.empty() || zero.space_dimension() != 4 || zero.has_points()) {
      return false;
    }
    zero.insert(parameter(0 * z, 2));
    if (!zero.empty() || zero.num_rows() != 0 || zero.has_points()) {
      return false;
    }
    Grid_Generator_System zero_singleton(parameter(0 * z, 2), r);
    if (zero_singleton.empty() || zero_singleton.num_parameters() != 1 ||
        zero_singleton.has_points() ||
        zero_singleton.space_dimension() != 3) {
      return false;
    }
    Grid_Generator_System lifted(r);
    lifted.insert(parameter(0 * z, 2));
    if (!lifted.empty() || lifted.space_dimension() != 3) {
      return false;
    }
    Grid_Generator_System gs = periodic_system(r);
    if (!periodic_membership(gs) || gs.num_rows() != 2 ||
        gs.num_parameters() != 1 || gs.num_lines() != 0 || !gs.has_points()) {
      return false;
    }
    gs.insert(*gs.begin());
    if (!periodic_membership(gs)) {
      return false;
    }
    Grid_Generator_System recycled = periodic_system(r);
    gs.insert(std::move(recycled));
    if (!periodic_membership(gs) || !recycled.empty() ||
        recycled.space_dimension() != 0) {
      return false;
    }
    Grid_Generator row = parameter(2 * x);
    gs.insert(std::move(row));
    if (!periodic_membership(gs)) {
      return false;
    }
    Grid_Generator_System no_point(parameter(x), r);
    if (no_point.empty() || no_point.has_points()) {
      return false;
    }
    Grid_Generator_System points(r);
    points.insert(grid_point(0 * x));
    points.insert(grid_point(2 * x));
    const Grid even(points);
    for (int integer = -3; integer <= 5; ++integer) {
      if (even.relation_with(grid_point(integer * x))
            .implies(Poly_Gen_Relation::subsumes()) != (integer % 2 == 0)) {
        return false;
      }
    }
    Grid_Generator_System continuous(r);
    continuous.insert(grid_point(0 * x));
    continuous.insert(grid_line(x));
    const Grid all_real(continuous);
    if (!all_real.relation_with(grid_point(x, 3))
           .implies(Poly_Gen_Relation::subsumes())) {
      return false;
    }
    gs.clear();
    if (!gs.empty() || gs.space_dimension() != 0 ||
        gs.representation() != r) {
      return false;
    }
  }
  return Grid_Generator_System::max_space_dimension() + 1 ==
         Grid_Generator::max_space_dimension();
}

/*! @verifies PPL-SPEC-000236 Checks system owning values, storage conversion
   and row-sequence identity.
    @verifies PPL-SPEC-000238 Checks forward iterator borrowed positions and
   entry-return semantics. */
bool
grid_generator_system_values_and_iterators() {
  for (Representation r : representations) {
    for (Representation s : representations) {
      Grid_Generator_System source = periodic_system(r), copied(source),
                            changed(source, s), assigned;
      if (!periodic_membership(copied) || !periodic_membership(changed) ||
          !source.is_equal_to(changed) || copied.representation() != r ||
          changed.representation() != s ||
          &(assigned = source) != &assigned) {
        return false;
      }
      Grid_Generator_System& alias = assigned;
      if (&(assigned = alias) != &assigned) {
        return false;
      }
      Grid_Generator_System moved(std::move(source));
      if (!periodic_membership(moved) || !periodic_membership(source) ||
          &(assigned = std::move(source)) != &assigned) {
        return false;
      }
      source.set_representation(s);
      source.set_representation(s);
      if (!periodic_membership(source) || source.representation() != s) {
        return false;
      }
      auto first = source.begin(), copy(first);
      Grid_Generator_System::const_iterator empty, empty_copy(empty);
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
      std::unique_ptr<Grid_Generator_System> survivor;
      {
        Grid_Generator_System owner(source);
        survivor.reset(new Grid_Generator_System(owner));
      }
      source.clear();
      source.m_swap(copied);
      swap(source, copied);
      source.m_swap(source);
      swap(source, source);
      if (!source.empty() || !periodic_membership(copied) ||
          !periodic_membership(*survivor)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Scoped capture for no-argument serialization checks.
  @verifies PPL-SPEC-000233
  @verifies PPL-SPEC-000240
*/
class Error_Output {
public:
  /*!
    \brief Scoped capture for no-argument serialization checks.
    \param sink Stream receiving the controlled output.
    @verifies PPL-SPEC-000233
    @verifies PPL-SPEC-000240
  */
  explicit Error_Output(std::ostream& sink)
    : saved(std::cerr.rdbuf(sink.rdbuf())) {
  }

  /*!
    \brief Scoped capture for no-argument serialization checks.
    @verifies PPL-SPEC-000233
    @verifies PPL-SPEC-000240
  */
  ~Error_Output() {
    std::cerr.rdbuf(saved);
  }

private:
  std::streambuf* saved;
};

/*! @verifies PPL-SPEC-000233 Checks complete grid-generator reload and
   ordinary malformed rejection.
    @verifies PPL-SPEC-000240 Checks system reload with rational periods and
   encoded storage. */
bool
reloadable_grid_generators_and_systems() {
  for (Representation r : representations) {
    for (Representation s : representations) {
      for (Grid_Generator::Type kind : kinds) {
        const Grid_Generator original =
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
        Grid_Generator loaded(s);
        std::istringstream input(output.str() + " trailing");
        std::string trailing;
        if (!loaded.ascii_load(input) || !same_fields(loaded, original) ||
            loaded.representation() != s || !(input >> trailing) ||
            trailing != "trailing") {
          return false;
        }
      }
      for (bool populated : {false, true}) {
        Grid_Generator_System original(dimension_type(3), r);
        if (populated) {
          original = periodic_system(r);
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
        Grid_Generator_System loaded(s);
        std::istringstream input(output.str());
        if (!loaded.ascii_load(input) ||
            loaded.space_dimension() != original.space_dimension() ||
            loaded.representation() != r) {
          return false;
        }
        if (populated ? !periodic_membership(loaded) : !loaded.empty()) {
          return false;
        }
      }
    }
  }
  for (const char* invalid : {"", "size", "size 2 0", "size 3 1 0 0 bad"}) {
    Grid_Generator target;
    std::istringstream input(invalid);
    if (target.ascii_load(input)) {
      return false;
    }
    std::istringstream replacement("size 3 2 1 0 P");
    if (!target.ascii_load(replacement) ||
        !matches_geometry(target, Grid_Generator::POINT, Coordinates{1}, 2)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000234 */
void
indexed_formatter(std::ostream& stream, Variable v) {
  stream << 'v' << v.id();
}

/*!
  \brief Scoped variable formatter for readable descriptor output checks.
  @verifies PPL-SPEC-000234
*/
class Coordinate_Formatter {
public:
  /*!
    \brief Scoped variable formatter for readable descriptor output checks.
    @verifies PPL-SPEC-000234
  */
  Coordinate_Formatter() : saved(Variable::get_output_function()) {
    Variable::set_output_function(indexed_formatter);
  }

  /*!
    \brief Scoped variable formatter for readable descriptor output checks.
    @verifies PPL-SPEC-000234
  */
  ~Coordinate_Formatter() {
    Variable::set_output_function(saved);
  }

private:
  Variable::output_function_type* saved;
};

/*! @verifies PPL-SPEC-000234 Checks literal all-kind output and public system
   separators.
    @verifies PPL-SPEC-000239 Checks invariants, accounting and source
   preservation. */
bool
grid_generator_output_and_diagnostics() {
  Coordinate_Formatter names;
  const char* text[] = {"l(2*v0 - 3*v2)", "q((2*v0 - 3*v2)/2)",
                        "p((2*v0 - 3*v2)/2)"};
  const char* types[] = {"LINE", "PARAMETER", "POINT"};
  for (Representation r : representations) {
    for (unsigned i = 0; i < 3; ++i) {
      const Grid_Generator g =
        generator(kinds[i], Coordinates{2, 0, -3}, 2, r);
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
    Grid_Generator_System gs(r);
    std::ostringstream empty;
    if (&IO_Operators::operator<<(empty, gs) != &empty ||
        empty.str() != "false") {
      return false;
    }
    gs = periodic_system(r);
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

/*! @verifies PPL-SPEC-000230 Checks line rejection without changing public
    fields, and positive point/parameter divisor replacement and aliases. */
bool
divisor_replacement_rejects_lines() {
  for (Representation storage : representations) {
    for (const Coordinates& coordinates :
         {Coordinates{1}, Coordinates{0, 1, -2, 0}, Coordinates{-2, 3}}) {
      Grid_Generator line =
        generator(Grid_Generator::LINE, coordinates, 1, storage);
      Coordinates stored(line.space_dimension());
      for (dimension_type i = 0; i < line.space_dimension(); ++i) {
        stored[i] =
          int(integer_value(line.coefficient(Variable(i))).get_si());
      }
      for (int divisor : {1, 2, 7}) {
        bool rejected = false;
        try {
          line.set_divisor(Coefficient(divisor));
        } catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (!rejected || !line.OK() || !line.is_line() ||
            line.representation() != storage ||
            line.space_dimension() != stored.size()) {
          return false;
        }
        for (dimension_type i = 0; i < line.space_dimension(); ++i) {
          if (line.coefficient(Variable(i)) != stored[i]) {
            return false;
          }
        }
      }
    }
    for (Grid_Generator::Type kind :
         {Grid_Generator::POINT, Grid_Generator::PARAMETER}) {
      const Coordinates coordinates{3, 0, -2};
      Grid_Generator value = generator(kind, coordinates, 2, storage);
      value.set_divisor(Coefficient(7));
      if (!matches_geometry(value, kind, coordinates, 7) ||
          value.representation() != storage) {
        return false;
      }
      for (dimension_type i = 0; i < coordinates.size(); ++i) {
        if (value.coefficient(Variable(i)) != coordinates[i]) {
          return false;
        }
      }
      value.set_divisor(value.coefficient(Variable(0)));
      value.set_divisor(value.divisor());
      if (!matches_geometry(value, kind, coordinates, 3) ||
          value.representation() != storage) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000233 Checks point/parameter tokens agree with loaded
    fields, across destination kinds and storage, before valid replacement. */
bool
grid_reload_rejects_kind_field_mismatches() {
  for (Representation storage : representations) {
    for (Grid_Generator::Type kind :
         {Grid_Generator::POINT, Grid_Generator::PARAMETER}) {
      const Grid_Generator source =
        generator(kind, Coordinates{2, -1}, 2, storage);
      const Grid_Generator saved(source);
      std::ostringstream output;
      source.ascii_dump(output);
      std::string mismatched = output.str();
      const std::size_t token = mismatched.find_last_not_of(" \t\r\n");
      const char correct = kind == Grid_Generator::POINT ? 'P' : 'Q';
      if (token == std::string::npos || mismatched[token] != correct) {
        return false;
      }
      mismatched[token] = correct == 'P' ? 'Q' : 'P';
      for (Representation target_storage : representations) {
        for (Grid_Generator::Type old_kind : kinds) {
          Grid_Generator target =
            generator(old_kind, Coordinates{1, -2}, 3, target_storage);
          std::istringstream invalid(mismatched);
          if (target.ascii_load(invalid)) {
            return false;
          }
          std::istringstream replacement(output.str() + " trailing");
          std::string trailing;
          if (!target.ascii_load(replacement) || !target.OK() ||
              !same_fields(target, source) ||
              target.representation() != target_storage ||
              !matches_geometry(target, kind, Coordinates{2, -1}, 2) ||
              !(replacement >> trailing) || trailing != "trailing" ||
              !same_fields(source, saved)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000227 Checks removed coordinates retain line spans and
    signed point/parameter values, including none and all removals.
    @verifies PPL-SPEC-000232 Checks transformed lines compare equivalent to
    independently constructed directions after the leading sign changes. */
bool
grid_removed_coordinates_preserve_line_equivalence() {
  const Coordinates coordinates{1, -2, 0, 3};
  const std::vector<std::vector<unsigned>> removals{
    {}, {0}, {1}, {0, 1}, {0, 1, 2, 3}};
  for (Representation storage : representations) {
    for (Grid_Generator::Type kind : kinds) {
      const Grid_Generator source = generator(kind, coordinates, 2, storage);
      const Grid_Generator saved(source);
      for (const auto& removed : removals) {
        Variables_Set vars;
        for (unsigned index : removed) {
          vars.insert(Variable(index));
        }
        Coordinates retained;
        for (unsigned index = 0; index != coordinates.size(); ++index) {
          if (std::find(removed.begin(), removed.end(), index) ==
              removed.end()) {
            retained.push_back(coordinates[index]);
          }
        }
        Grid_Generator result(source);
        if (!result.remove_space_dimensions(vars) ||
            !matches_geometry(result, kind, retained, 2) ||
            result.representation() != storage ||
            !same_fields(source, saved)) {
          return false;
        }
        if (kind == Grid_Generator::LINE &&
            std::all_of(retained.begin(), retained.end(),
                        [](int coefficient) {
                          return coefficient == 0;
                        })) {
          continue;
        }
        const Grid_Generator expected =
          generator(kind, retained, 2, storage == DENSE ? SPARSE : DENSE);
        if (!result.is_equivalent_to(expected) ||
            !expected.is_equivalent_to(result)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! Unsorted serializations retain row-kind counts; a sorted claim is
   rejected.
    @verifies PPL-SPEC-000238
    @verifies PPL-SPEC-000240
*/
bool
grid_system_counts_and_sorted_claim_rejection() {
  const Variable a(0), b(1);
  for (Representation storage : representations) {
    for (unsigned mask = 0; mask != 8; ++mask) {
      Grid_Generator_System source(dimension_type(2), storage);
      if (mask & 1U) {
        source.insert(grid_line(a, storage));
      }
      if (mask & 2U) {
        source.insert(parameter(b, 1, storage));
      }
      if (mask & 4U) {
        source.insert(grid_point(0 * b, 1, storage));
      }
      std::ostringstream dump;
      source.ascii_dump(dump);
      for (bool sorted : {false, true}) {
        std::string text = dump.str();
        const auto pos = text.find("(not_sorted)");
        if (sorted && pos != std::string::npos) {
          text.replace(pos, 12, "(sorted)");
        } else if (!sorted && pos == std::string::npos) {
          const auto at = text.find("(sorted)");
          if (at == std::string::npos) {
            return false;
          }
          text.replace(at, 8, "(not_sorted)");
        }
        Grid_Generator_System loaded;
        std::istringstream input(text + " FRAME_END");
        std::string suffix;
        if (sorted) {
          if (loaded.ascii_load(input)) {
            return false;
          }
          continue;
        }
        if (!loaded.ascii_load(input) || !loaded.OK() ||
            loaded.num_rows() != unsigned((mask & 1U) != 0) +
                                   unsigned((mask & 2U) != 0) +
                                   unsigned((mask & 4U) != 0) ||
            loaded.num_lines() != ((mask & 1U) != 0) ||
            loaded.num_parameters() != ((mask & 2U) != 0) ||
            loaded.has_points() != ((mask & 4U) != 0) ||
            !loaded.is_equal_to(source) || !(input >> suffix) ||
            suffix != "FRAME_END") {
          return false;
        }
      }
    }
  }
  return true;
}

/*! Stored identity distinguishes kinds even when their stored expressions
    coincide; the line ignores the retained parameter-divisor field.
    @verifies PPL-SPEC-000232
    @verifies PPL-SPEC-000233
*/
bool
stored_identity_retains_the_grid_kind() {
  const Variable a(0), b(1);
  for (Representation storage : representations) {
    const Grid_Generator step = parameter(2 * a - b, 3, storage);
    const Grid_Generator saved(step);
    std::ostringstream output;
    step.ascii_dump(output);
    std::string text = output.str();
    const auto token = text.find_last_not_of(" \t\r\n");
    if (token == std::string::npos || text[token] != 'Q') {
      return false;
    }
    text[token] = 'L';
    Grid_Generator direction(storage);
    std::istringstream input(text + " FRAME_END");
    std::string suffix;
    if (!direction.ascii_load(input) || !direction.OK() ||
        !direction.is_line() || direction.is_equal_to(step) ||
        step.is_equal_to(direction) ||
        !direction.is_equivalent_to(grid_line(2 * a - b, storage)) ||
        !(input >> suffix) || suffix != "FRAME_END") {
      return false;
    }
    std::ostringstream line_record;
    direction.ascii_dump(line_record);
    Grid_Generator restored;
    std::istringstream reload(line_record.str());
    if (!restored.ascii_load(reload) || !restored.OK() ||
        !direction.is_equal_to(restored) || !step.is_equal_to(saved)) {
      return false;
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-000233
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

/*! @verifies PPL-SPEC-000233 */
bool grid_reload_rejects_invalid_numeric_fields() {
  const Variable x(0);
  for (Representation source : {DENSE, SPARSE})
    for (Representation target : {DENSE, SPARSE}) {
      const Grid_Generator original = grid_point(x, 2, source);
      std::ostringstream valid;
      original.ascii_dump(valid);
      const std::vector<std::string> bad = {
        numeric_reload_record(source, 0, {0, 0}) + " Q\n",
        numeric_reload_record(source, 0, {1, -1}) + " Q\n",
        numeric_reload_record(source, -1, {1, 0}) + " P\n",
        numeric_reload_record(source, 1, {1, 2}) + " P\n",
        numeric_reload_record(source, 0, {}) + " Q\n",
        numeric_reload_record(source, 1, {1, 0}) + " L\n"};
      for (const auto& record : bad) {
        Grid_Generator value(target);
        std::istringstream invalid(record);
        if (value.ascii_load(invalid)) return false;
        std::istringstream replacement(valid.str() + " END");
        std::string suffix;
        if (!value.ascii_load(replacement) || !value.OK()
            || value.representation() != target
            || !value.is_equivalent_to(original)
            || !(replacement >> suffix) || suffix != "END") return false;
      }
      const Grid_Generator zero = parameter(source);
      Grid_Generator restored(target);
      std::ostringstream output;
      zero.ascii_dump(output);
      std::istringstream input(output.str());
      if (!restored.ascii_load(input) || !restored.OK()
          || !restored.is_equivalent_to(zero)) return false;
    }
  return true;
}


/*! @verifies PPL-SPEC-000240 */
bool
grid_generator_system_reload_checks_dimension_limits() {
  const dimension_type maximum = Grid_Generator_System::max_space_dimension();
  if (maximum >= not_a_dimension()) {
    return false;
  }
  for (Representation source : {DENSE, SPARSE}) {
    const Grid_Generator_System empty(source);
    std::ostringstream header;
    empty.ascii_dump(header);
    const std::string framed = header.str();
    const auto first = framed.find(" x ") + 3;
    const auto last = framed.find_first_not_of("0123456789", first);
    Grid_Generator_System original(source);
    original.insert(grid_point(Variable(0), 1, source));
    std::ostringstream valid;
    original.ascii_dump(valid);
    for (Representation target : {DENSE, SPARSE}) {
      for (dimension_type dimension : {dimension_type(0), dimension_type(1),
                                      dimension_type(3), maximum, maximum + 1,
                                      not_a_dimension()}) {
        std::string record = framed;
        record.replace(first, last - first, std::to_string(dimension));
        Grid_Generator_System value(target);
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
DO_TEST(grid_generator_factories);
DO_TEST(grid_generator_values_storage_and_views);
DO_TEST(grid_generator_coordinate_transformations);
DO_TEST(grid_generator_divisors_scaling_and_equivalence);
DO_TEST(grid_generator_system_generation_and_insertion);
DO_TEST(grid_generator_system_values_and_iterators);
DO_TEST(reloadable_grid_generators_and_systems);
DO_TEST(grid_generator_output_and_diagnostics);
DO_TEST(divisor_replacement_rejects_lines);
DO_TEST(grid_reload_rejects_kind_field_mismatches);
DO_TEST(grid_removed_coordinates_preserve_line_equivalence);
DO_TEST(grid_system_counts_and_sorted_claim_rejection);
DO_TEST(stored_identity_retains_the_grid_kind);
  DO_TEST(grid_reload_rejects_invalid_numeric_fields);
DO_TEST(grid_generator_system_reload_checks_dimension_limits);
END_MAIN

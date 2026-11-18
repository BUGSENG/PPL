/* Public generator topology and coordinate histories.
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
#include <sstream>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000188
  @verifies PPL-SPEC-000189
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
  @verifies PPL-SPEC-000193
  @verifies PPL-SPEC-000197
  @verifies PPL-SPEC-000199
*/
using Coordinates = std::vector<int>;
/*!
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000188
  @verifies PPL-SPEC-000189
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
  @verifies PPL-SPEC-000193
  @verifies PPL-SPEC-000197
  @verifies PPL-SPEC-000199
*/
const Representation representations[] = {DENSE, SPARSE};
/*!
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000188
  @verifies PPL-SPEC-000189
*/
const Generator::Type kinds[] = {Generator::LINE, Generator::RAY,
                                 Generator::POINT, Generator::CLOSURE_POINT};

/*!
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000188
  @verifies PPL-SPEC-000189
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
  @verifies PPL-SPEC-000197
  @verifies PPL-SPEC-000199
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
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000188
  @verifies PPL-SPEC-000189
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
  @verifies PPL-SPEC-000193
  @verifies PPL-SPEC-000197
  @verifies PPL-SPEC-000199
*/
Linear_Expression
expression(const Coordinates& coordinates, Representation representation) {
  Linear_Expression result(representation);
  result.set_space_dimension(coordinates.size());
  for (dimension_type i = 0; i < coordinates.size(); ++i) {
    result.set_coefficient(Variable(i), Coefficient(coordinates[i]));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000188
  @verifies PPL-SPEC-000189
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
  @verifies PPL-SPEC-000193
  @verifies PPL-SPEC-000197
  @verifies PPL-SPEC-000199
*/
Generator
generator(Generator::Type kind, const Coordinates& coordinates, int divisor,
          Representation representation) {
  const Linear_Expression e = expression(coordinates, representation);
  switch (kind) {
  case Generator::LINE:
    return line(e, representation);
  case Generator::RAY:
    return ray(e, representation);
  case Generator::POINT:
    return point(e, Coefficient(divisor), representation);
  case Generator::CLOSURE_POINT:
    return closure_point(e, Coefficient(divisor), representation);
  }
  throw std::logic_error("Invalid test generator kind.");
}

/*!
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000188
  @verifies PPL-SPEC-000189
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
  @verifies PPL-SPEC-000197
  @verifies PPL-SPEC-000199
*/
bool
matches(const Generator& actual, Generator::Type kind,
        const Coordinates& expected, int divisor = 1) {
  if (!actual.OK() || actual.type() != kind ||
      actual.space_dimension() != expected.size()) {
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
  const auto pivot =
    std::find_if(expected.begin(), expected.end(), [](int value) {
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
  @verifies PPL-SPEC-000187
  @verifies PPL-SPEC-000188
  @verifies PPL-SPEC-000189
  @verifies PPL-SPEC-000191
  @verifies PPL-SPEC-000192
*/
Generator
promoted(Generator::Type kind, const Coordinates& coordinates, int divisor,
         Representation representation) {
  Generator_System system(representation);
  system.insert(generator(Generator::CLOSURE_POINT,
                          Coordinates(coordinates.size(), 0), 1,
                          representation));
  system.insert(generator(kind, coordinates, divisor, representation));
  for (auto& element : system) {
    if (matches(element, kind, coordinates, divisor)) {
      return element;
    }
  }
  throw std::logic_error("The inserted generator is missing.");
}

/*! @verifies PPL-SPEC-000187 Checks NNC copies and resize histories.
    @verifies PPL-SPEC-000188 Checks NNC permutations and zero insertion.
    @verifies PPL-SPEC-000189 Checks NNC direction collapse and point removal.
 */
bool
nnc_coordinate_histories() {
  const Coordinates original{2, 0, -3, 1, 0};
  for (Representation r : representations) {
    for (Representation s : representations) {
      for (Generator::Type kind : kinds) {
        const Generator source = promoted(kind, original, 2, r);
        for (dimension_type dimension :
             {dimension_type(2), dimension_type(5), dimension_type(8)}) {
          Coordinates expected = original;
          expected.resize(dimension, 0);
          Generator copied(source, dimension),
            converted(source, dimension, s);
          if (!matches(copied, kind, expected, 2) ||
              !matches(converted, kind, expected, 2) ||
              converted.representation() != s) {
            return false;
          }
          copied.set_space_dimension(8);
          expected.resize(8, 0);
          if (!matches(copied, kind, expected, 2)) {
            return false;
          }
        }
        Generator changed(source);
        changed.swap_space_dimensions(Variable(0), Variable(2));
        if (!matches(changed, kind, Coordinates{-3, 0, 2, 1, 0}, 2)) {
          return false;
        }
        changed = source;
        changed.permute_space_dimensions(
          {Variable(0), Variable(2), Variable(3)});
        if (!matches(changed, kind, Coordinates{1, 0, 2, -3, 0}, 2)) {
          return false;
        }
        for (dimension_type index :
             {dimension_type(0), dimension_type(2), dimension_type(5)}) {
          changed = source;
          changed.shift_space_dimensions(Variable(index), 3);
          Coordinates expected = original;
          expected.insert(expected.begin() + index, 3, 0);
          if (!matches(changed, kind, expected, 2)) {
            return false;
          }
        }
        changed = source;
        Variables_Set remove;
        remove.insert(Variable(0));
        remove.insert(Variable(2));
        remove.insert(Variable(3));
        const bool survived = changed.remove_space_dimensions(remove);
        if (kind == Generator::LINE || kind == Generator::RAY) {
          if (survived ||
              !matches(changed, Generator::POINT, Coordinates{0, 0})) {
            return false;
          }
        } else if (!survived ||
                   !matches(changed, kind, Coordinates{0, 0}, 2)) {
          return false;
        }
        changed.set_space_dimension(0);
        if (!matches(changed,
                     kind == Generator::CLOSURE_POINT
                       ? Generator::CLOSURE_POINT
                       : Generator::POINT,
                     Coordinates{})) {
          return false;
        }
        if (!matches(source, kind, original, 2)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000191 Checks point equivalence across topology
 * histories. */
bool
same_points_across_topologies() {
  const Coordinates coordinates{2, 0, -3, 0};
  for (Representation r : representations) {
    for (Representation s : representations) {
      const Generator closed = generator(Generator::POINT, coordinates, 2, r);
      const Generator open = promoted(Generator::POINT, coordinates, 2, s);
      const Generator copy(open, r);
      if (!matches(open, Generator::POINT, coordinates, 2) ||
          !closed.is_equivalent_to(open) || !open.is_equivalent_to(closed) ||
          !open.is_equivalent_to(copy) || !open.is_equal_to(copy) ||
          closed.is_equal_to(open)) {
        return false;
      }
      const Generator different =
        promoted(Generator::POINT, Coordinates{2, 1, -3, 0}, 2, s);
      if (open.is_equivalent_to(different) ||
          different.is_equivalent_to(open)) {
        return false;
      }
      if (open.is_equal_to(different)) {
        return false;
      }
      const Generator line_value =
        generator(Generator::LINE, coordinates, 1, r);
      const Generator ray_value =
        generator(Generator::RAY, coordinates, 1, s);
      if (line_value.is_equal_to(ray_value) ||
          ray_value.is_equal_to(line_value)) {
        return false;
      }
      const Generator wider =
        generator(Generator::POINT, Coordinates{1, 2}, 2, r);
      const Generator narrower =
        promoted(Generator::POINT, Coordinates{1}, 2, s);
      if (wider.is_equal_to(narrower) || narrower.is_equal_to(wider) ||
          wider.is_equivalent_to(narrower)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000197 Checks NNC insertion histories.
    @verifies PPL-SPEC-000199 Checks matching-closure suppression and
   independent iterator copies. */
bool
iterator_closure_adjacencies() {
  for (Representation r : representations) {
    const Generator cp =
      generator(Generator::CLOSURE_POINT, Coordinates{2}, 2, r);
    const Generator matching =
      generator(Generator::POINT, Coordinates{3}, 3, r);
    const Generator other = generator(Generator::POINT, Coordinates{4}, 2, r);
    const Generator direction =
      generator(Generator::RAY, Coordinates{1}, 1, r);
    Generator_System alone(cp, r);
    if (alone.begin() == alone.end() || !alone.begin()->is_closure_point()) {
      return false;
    }
    auto iterator = alone.begin();
    if (++iterator != alone.end()) {
      return false;
    }
    const Generator pairs[][2] = {{cp, matching},
                                  {cp, other},
                                  {cp, direction},
                                  {direction, matching},
                                  {matching, cp}};
    for (unsigned pair = 0; pair < 5; ++pair) {
      Generator_System system(r);
      system.insert(pairs[pair][0]);
      system.insert(pairs[pair][1]);
      unsigned count = 0, points = 0, closures = 0, rays = 0;
      auto before = system.begin();
      for (auto i = before; i != system.end(); ++i) {
        if (!i->OK() || i->space_dimension() != 1) {
          return false;
        }
        ++count;
        points += i->is_point();
        closures += i->is_closure_point();
        rays += i->is_ray();
      }
      if (before != system.begin()) {
        return false;
      }
      if (pair == 0) {
        if (count != 1 || points != 1 || closures != 0 || rays != 0 ||
            !matches(*before, Generator::POINT, Coordinates{1})) {
          return false;
        }
      } else if (count != 2 ||
                 points != (pair == 1 || pair == 3 || pair == 4 ? 1u : 0u) ||
                 closures != (pair == 3 ? 0u : 1u) ||
                 rays != (pair == 2 || pair == 3 ? 1u : 0u)) {
        return false;
      }
    }
    Generator_System fractional(r);
    fractional.insert(
      generator(Generator::CLOSURE_POINT, Coordinates{1}, 6, r));
    fractional.insert(generator(Generator::POINT, Coordinates{1}, 4, r));
    auto i = fractional.begin();
    if (i == fractional.end() ||
        !matches(*i, Generator::CLOSURE_POINT, Coordinates{1}, 6)) {
      return false;
    }
    if (++i == fractional.end() ||
        !matches(*i, Generator::POINT, Coordinates{1}, 4)) {
      return false;
    }
    if (++i != fractional.end()) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000193
*/
void
indexed_formatter(std::ostream& stream, Variable variable) {
  stream << 'v' << variable.id();
}

/*!
  @verifies PPL-SPEC-000193
*/
class Coordinate_Formatter {
public:
  /*!
    @verifies PPL-SPEC-000193
  */
  Coordinate_Formatter() : saved(Variable::get_output_function()) {
    Variable::set_output_function(indexed_formatter);
  }

  /*! \brief
    Restore the variable-output formatter saved before the formatting test.

    @verifies PPL-SPEC-000193
  */
  ~Coordinate_Formatter() {
    Variable::set_output_function(saved);
  }

private:
  Variable::output_function_type* saved;
};

/*! @verifies PPL-SPEC-000193 Checks literal signs, unit coefficients and
 * coordinate-free origins. */
bool
generator_literal_signs_and_origins() {
  Coordinate_Formatter formatter;
  const Coordinates coordinates[] = {
    {-1, 0, 1}, {-2, 0, 3}, {1, 0, 2}, {0, 0, 0}};
  const char* ray_text[] = {"r(-v0 + v2)", "r(-2*v0 + 3*v2)", "r(v0 + 2*v2)"};
  const char* point_text[] = {"p((-v0 + v2)/2)", "p((-2*v0 + 3*v2)/2)",
                              "p((v0 + 2*v2)/2)", "p(0)"};
  const char* closure_text[] = {"c((-v0 + v2)/2)", "c((-2*v0 + 3*v2)/2)",
                                "c((v0 + 2*v2)/2)", "c(0)"};
  for (Representation r : representations) {
    for (unsigned index = 0; index < 4; ++index) {
      const Generator values[] = {
        generator(Generator::POINT, coordinates[index], 2, r),
        generator(Generator::CLOSURE_POINT, coordinates[index], 2, r)};
      for (unsigned kind = 0; kind < 2; ++kind) {
        std::ostringstream output;
        IO_Operators::operator<<(output, values[kind]);
        if (output.str() !=
            (kind == 0 ? point_text[index] : closure_text[index])) {
          return false;
        }
      }
      if (index < 3) {
        std::ostringstream output;
        IO_Operators::operator<<(
          output, generator(Generator::RAY, coordinates[index], 1, r));
        if (output.str() != ray_text[index]) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000192 Checks repeated reloads across valid topology
 * and kind changes. */
bool
generator_reload_topology_histories() {
  const Coordinates coordinates{2, 0, -3, 1};
  for (Representation r : representations) {
    for (Representation s : representations) {
      Generator target =
        generator(Generator::CLOSURE_POINT, coordinates, 2, s);
      const Generator values[] = {
        generator(Generator::POINT, coordinates, 2, r),
        promoted(Generator::RAY, coordinates, 1, r),
        generator(Generator::LINE, coordinates, 1, r),
        generator(Generator::CLOSURE_POINT, coordinates, 2, r),
        promoted(Generator::POINT, coordinates, 2, r),
        generator(Generator::RAY, coordinates, 1, r)};
      std::ostringstream encoded;
      for (const Generator& value : values) {
        value.ascii_dump(encoded);
      }
      std::istringstream input(encoded.str());
      for (const Generator& value : values) {
        if (!target.ascii_load(input) || !target.OK() ||
            !target.is_equal_to(value) || target.representation() != s) {
          return false;
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(nnc_coordinate_histories);
DO_TEST(same_points_across_topologies);
DO_TEST(iterator_closure_adjacencies);
DO_TEST(generator_reload_topology_histories);
DO_TEST(generator_literal_signs_and_origins);
END_MAIN

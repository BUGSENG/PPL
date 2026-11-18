/* Grid-generator dimension, identity and input histories.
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
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000232
  @verifies PPL-SPEC-000233
  @verifies PPL-SPEC-000234
  @verifies PPL-SPEC-000235
  @verifies PPL-SPEC-000237
  @verifies PPL-SPEC-000238
  @verifies PPL-SPEC-000240
*/
using Coordinates = std::vector<int>;
/*!
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000232
  @verifies PPL-SPEC-000233
  @verifies PPL-SPEC-000234
  @verifies PPL-SPEC-000235
  @verifies PPL-SPEC-000237
  @verifies PPL-SPEC-000238
  @verifies PPL-SPEC-000240
*/
const Representation representations[] = {DENSE, SPARSE};
/*!
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000232
*/
const Grid_Generator::Type kinds[] = {
  Grid_Generator::LINE, Grid_Generator::PARAMETER, Grid_Generator::POINT};

/*!
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000233
  @verifies PPL-SPEC-000235
  @verifies PPL-SPEC-000237
  @verifies PPL-SPEC-000238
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
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000232
  @verifies PPL-SPEC-000234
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
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000232
  @verifies PPL-SPEC-000234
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
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000233
  @verifies PPL-SPEC-000235
  @verifies PPL-SPEC-000237
  @verifies PPL-SPEC-000238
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

/*! @verifies PPL-SPEC-000227 Checks both dimensioned-copy forms across
 * shrinking, equal and extended dimensions. */
bool
dimensioned_grid_copy_histories() {
  const Coordinates input{2, 0, -3, 1};
  for (Representation r : representations) {
    for (Representation converted : representations) {
      for (Grid_Generator::Type kind : kinds) {
        const Grid_Generator source = generator(kind, input, 2, r);
        for (dimension_type dimension :
             {dimension_type(0), dimension_type(2), dimension_type(4),
              dimension_type(7)}) {
          Coordinates expected = input;
          expected.resize(dimension, 0);
          Grid_Generator copy(source, dimension),
            changed(source, dimension, converted);
          if (!matches_geometry(copy, kind, expected, 2) ||
              !matches_geometry(changed, kind, expected, 2) ||
              copy.representation() != r ||
              changed.representation() != converted) {
            return false;
          }
          if (!matches_geometry(source, kind, input, 2)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000232 Checks geometric inequality from distinct kinds,
 * dimensions and rational vectors. */
bool
grid_geometric_distinctions() {
  for (Representation r : representations) {
    for (Representation other : representations) {
      for (Grid_Generator::Type kind : kinds) {
        const Grid_Generator source =
          generator(kind, Coordinates{2, 0, -3}, 2, r);
        const Grid_Generator dimensioned(source, dimension_type(4), other);
        const Grid_Generator different =
          generator(kind, Coordinates{2, 1, -3}, 2, other);
        if (source.is_equivalent_to(dimensioned) ||
            dimensioned.is_equivalent_to(source) ||
            source.is_equivalent_to(different) ||
            different.is_equivalent_to(source) ||
            source.is_equal_to(different)) {
          return false;
        }
        for (Grid_Generator::Type distinct : kinds) {
          if (distinct != kind) {
            const Grid_Generator changed =
              generator(distinct, Coordinates{2, 0, -3}, 2, other);
            if (source.is_equivalent_to(changed) ||
                changed.is_equivalent_to(source)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000237 Checks larger recycled donors, empty ambient
   dimensions and aligned owned rows.
    @verifies PPL-SPEC-000238 Checks independently counted mixed row kinds.
    @verifies PPL-SPEC-000235 Checks a continuous coordinate and an integral
   coordinate. */
bool
recycled_system_dimensions_and_counts() {
  const Variable x(0), y(1);
  for (Representation r : representations) {
    for (Representation donor_representation : representations) {
      for (bool populated : {false, true}) {
        Grid_Generator_System target(grid_point(x, 2), r);
        Grid_Generator_System donor(dimension_type(4), donor_representation);
        if (populated) {
          donor.insert(parameter(2 * y));
        }
        target.insert(std::move(donor));
        if (!donor.empty() || donor.space_dimension() != 0 ||
            target.space_dimension() != 4 || !target.OK()) {
          return false;
        }
        unsigned points = 0, parameters = 0;
        for (auto& element : target) {
          if (element.space_dimension() != 4 || element.representation() != r) {
            return false;
          }
          if (element.is_point()) {
            if (!matches_geometry(element, Grid_Generator::POINT,
                                  Coordinates{1, 0, 0, 0}, 2)) {
              return false;
            }
            ++points;
          } else {
            if (!matches_geometry(element, Grid_Generator::PARAMETER,
                                  Coordinates{0, 2, 0, 0})) {
              return false;
            }
            ++parameters;
          }
        }
        if (points != 1 || parameters != unsigned(populated) ||
            target.num_parameters() != parameters ||
            target.num_rows() != points + parameters) {
          return false;
        }
      }
      Grid_Generator_System mixed(r);
      mixed.insert(parameter(y));
      mixed.insert(grid_line(x));
      mixed.insert(grid_point(0 * y));
      if (mixed.num_lines() != 1 || mixed.num_parameters() != 1 ||
          mixed.num_rows() != 3 || !mixed.has_points() || !mixed.OK()) {
        return false;
      }
      unsigned lines = 0, parameters = 0, points = 0;
      for (auto i = mixed.begin(); i != mixed.end(); ++i) {
        lines += i->is_line();
        parameters += i->is_parameter();
        points += i->is_point();
      }
      if (lines != mixed.num_lines() ||
          parameters != mixed.num_parameters() || points != 1) {
        return false;
      }
      const Grid generated(mixed);
      for (int x_numerator = -2; x_numerator <= 2; ++x_numerator) {
        for (int y_numerator = -3; y_numerator <= 3; ++y_numerator) {
          const Grid_Generator query =
            grid_point(x_numerator * x + y_numerator * y, 2);
          const bool expected = y_numerator % 2 == 0;
          if (generated.relation_with(query).implies(
                Poly_Gen_Relation::subsumes()) != expected) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000233 Checks a missing generator kind after a complete
   expression.
    @verifies PPL-SPEC-000240 Checks ordinary system header rejection and
   valid replacement. */
bool
grid_ascii_token_rejection_and_retry() {
  for (Representation r : representations) {
    Grid_Generator target(r);
    std::istringstream incomplete("size 3 2 1 0");
    if (target.ascii_load(incomplete)) {
      return false;
    }
    std::istringstream replacement("size 3 2 1 0 P");
    if (!target.ascii_load(replacement) ||
        !matches_geometry(target, Grid_Generator::POINT, Coordinates{1}, 2)) {
      return false;
    }
    Grid_Generator_System valid(dimension_type(3), r);
    std::ostringstream encoded;
    valid.ascii_dump(encoded);
    for (const char* malformed :
         {"", "topology", "topology wrong", "topology NECESSARILY_CLOSED",
          "topology NECESSARILY_CLOSED 0 wrong"}) {
      Grid_Generator_System system(grid_point(Variable(0)), r);
      std::istringstream bad(malformed);
      if (system.ascii_load(bad)) {
        return false;
      }
      std::istringstream good(encoded.str());
      if (!system.ascii_load(good) || !system.empty() ||
          system.space_dimension() != 3 || !system.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000234
*/
void
indexed_formatter(std::ostream& stream, Variable variable) {
  stream << 'v' << variable.id();
}

/*!
  @verifies PPL-SPEC-000234
*/
class Coordinate_Formatter {
public:
  /*!
    @verifies PPL-SPEC-000234
  */
  Coordinate_Formatter() : saved(Variable::get_output_function()) {
    Variable::set_output_function(indexed_formatter);
  }

  /*! \brief
    Restore the variable-output formatter saved before the formatting test.

    @verifies PPL-SPEC-000234
  */
  ~Coordinate_Formatter() {
    Variable::set_output_function(saved);
  }

private:
  Variable::output_function_type* saved;
};

/*! @verifies PPL-SPEC-000234 Checks literal positive tails, negative units,
 * origins and collapsed grid lines. */
bool
grid_literal_signs_and_origins() {
  Coordinate_Formatter formatter;
  const Coordinates coordinates[] = {{-1, 0, 1}, {1, 0, 2}, {0, 0, 0}};
  const char* point_text[] = {"p((-v0 + v2)/2)", "p((v0 + 2*v2)/2)", "p(0)"};
  const char* parameter_text[] = {"q((-v0 + v2)/2)", "q((v0 + 2*v2)/2)",
                                  "q(0/2)"};
  for (Representation r : representations) {
    for (unsigned index = 0; index < 3; ++index) {
      for (bool as_point : {false, true}) {
        const Grid_Generator g = generator(
          as_point ? Grid_Generator::POINT : Grid_Generator::PARAMETER,
          coordinates[index], 2, r);
        std::ostringstream output;
        IO_Operators::operator<<(output, g);
        if (output.str() !=
            (as_point ? point_text[index] : parameter_text[index])) {
          return false;
        }
      }
    }
    const Grid_Generator collapsed(grid_line(Variable(0), r),
                                   dimension_type(0), r);
    std::ostringstream output;
    IO_Operators::operator<<(output, collapsed);
    if (output.str() != "l(0)") {
      return false;
    }
    std::ostringstream unit;
    IO_Operators::operator<<(
      unit, generator(Grid_Generator::PARAMETER, Coordinates{1, 0, 2}, 1, r));
    if (unit.str() != "q(v0 + 2*v2)") {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(dimensioned_grid_copy_histories);
DO_TEST(grid_geometric_distinctions);
DO_TEST(recycled_system_dimensions_and_counts);
DO_TEST(grid_ascii_token_rejection_and_retry);
DO_TEST(grid_literal_signs_and_origins);
END_MAIN

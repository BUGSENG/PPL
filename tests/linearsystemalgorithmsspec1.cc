/* Internal linear-system equality, line and saturation algorithms.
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
#include <array>
#include <set>
#include <sstream>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000429
  @verifies PPL-SPEC-001649
*/
using Q = mpq_class;
/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000429
  @verifies PPL-SPEC-001649
*/
using Vector = std::vector<Q>;
/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000429
  @verifies PPL-SPEC-001649
*/
using Matrix = std::vector<Vector>;

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000429
  @verifies PPL-SPEC-001649
*/
Q
rational(const Coefficient& value) {
  std::ostringstream text;
  text << value;
  return Q(mpz_class(text.str()));
}

// This oracle pivots from the first column, independently of the PPL's
// right-to-left integral elimination and row-normalization algorithm.
/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-001649
*/
Matrix
rref(Matrix rows) {
  if (rows.empty()) {
    return rows;
  }
  const std::size_t columns = rows[0].size();
  std::size_t rank = 0;
  for (std::size_t column = 0; column < columns && rank < rows.size();
       ++column) {
    std::size_t pivot = rank;
    while (pivot < rows.size() && rows[pivot][column] == 0) {
      ++pivot;
    }
    if (pivot == rows.size()) {
      continue;
    }
    std::swap(rows[pivot], rows[rank]);
    const Q divisor = rows[rank][column];
    for (Q& value : rows[rank]) {
      value /= divisor;
    }
    for (std::size_t i = 0; i < rows.size(); ++i) {
      if (i == rank) {
        continue;
      }
      const Q factor = rows[i][column];
      for (std::size_t j = 0; j < columns; ++j) {
        rows[i][j] -= factor * rows[rank][j];
      }
    }
    ++rank;
  }
  rows.resize(rank);
  return rows;
}

/*!
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
*/
Vector
residual(Vector row, const Matrix& reduced_basis) {
  for (const Vector& basis : reduced_basis) {
    std::size_t pivot = 0;
    while (pivot < basis.size() && basis[pivot] == 0) {
      ++pivot;
    }
    if (pivot == basis.size()) {
      continue;
    }
    const Q factor = row[pivot];
    for (std::size_t j = 0; j < row.size(); ++j) {
      row[j] -= factor * basis[j];
    }
  }
  return row;
}

/*!
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
*/
Vector
positive_scale_normalized(Vector row) {
  for (const Q& value : row) {
    if (value != 0) {
      const Q scale = value < 0 ? -value : value;
      for (Q& entry : row) {
        entry /= scale;
      }
      break;
    }
  }
  return row;
}

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000429
  @verifies PPL-SPEC-001649
*/
template <typename Row>
Vector
stored_vector(const Row& row) {
  Vector result(1, Q(0));
  if constexpr (std::is_same<Row, Constraint>::value) {
    result[0] = rational(row.inhomogeneous_term());
  }
  for (dimension_type j = 0; j < row.space_dimension(); ++j) {
    result.push_back(rational(row.coefficient(Variable(j))));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000427
  @verifies PPL-SPEC-000429
  @verifies PPL-SPEC-001649
*/
template <typename Row>
Matrix
leading_vectors(const Linear_System<Row>& system, dimension_type count) {
  Matrix result;
  for (dimension_type i = 0; i < count; ++i) {
    result.push_back(stored_vector(system[i]));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-001649
*/
template <typename Row>
Row
basis_row(const Linear_Expression& e) {
  if constexpr (std::is_same<Row, Constraint>::value) {
    return e == 0;
  } else {
    return line(e);
  }
}

/*!
  @verifies PPL-SPEC-000425
*/
template <typename Row>
bool
forward_elimination_oracles() {
  const Variable x(0), y(1), z(2);
  const std::vector<std::vector<Linear_Expression>> cases = {
    {},
    {0 * x},
    {x + y - 1, y + z - 2, x + 2 * y + z - 3},
    {x - 1, y - 2, z - 3, x + y + z - 6},
    {x + y, x + y, 2 * x + 2 * y},
    {z - y, y - x}};
  for (Representation representation : {DENSE, SPARSE}) {
    for (const auto& expressions : cases) {
      if constexpr (std::is_same<Row, Generator>::value) {
        // Zero vectors and affine constants do not construct line directions.
        if (!expressions.empty() &&
            expressions[0].all_homogeneous_terms_are_zero()) {
          continue;
        }
      }
      Linear_System<Row> system(NECESSARILY_CLOSED, dimension_type(3),
                                representation);
      for (const Linear_Expression& expression : expressions) {
        system.insert(basis_row<Row>(expression));
      }
      system.set_sorted(false);
      const dimension_type count = system.num_rows();
      const Matrix input = leading_vectors(system, count);
      const Matrix independent_basis = rref(input);
      const dimension_type rank = system.gauss(count);
      if (rank != independent_basis.size() || system.num_rows() != count ||
          system.first_pending_row() != count ||
          system.space_dimension() != 3 ||
          system.representation() != representation) {
        return false;
      }
      Matrix result = leading_vectors(system, rank);
      if (rref(result) != independent_basis) {
        return false;
      }
      std::size_t previous_pivot = 5;
      for (const Vector& row : result) {
        std::size_t pivot = row.size();
        while (pivot && row[pivot - 1] == 0) {
          --pivot;
        }
        if (!pivot || pivot >= previous_pivot) {
          return false;
        }
        previous_pivot = pivot;
      }
      for (dimension_type i = rank; i < count; ++i) {
        for (const Q& value : stored_vector(system[i])) {
          if (value != 0) {
            return false;
          }
        }
      }
    }
  }
  if constexpr (std::is_same<Row, Constraint>::value) {
    for (Representation representation : {DENSE, SPARSE}) {
      Linear_System<Constraint> contradiction(NECESSARILY_CLOSED,
                                              representation);
      contradiction.insert(x == 0);
      contradiction.insert(x == 1);
      contradiction.set_sorted(false);
      const Matrix input = leading_vectors(contradiction, 2);
      if (contradiction.gauss(2) != 2 ||
          rref(leading_vectors(contradiction, 2)) != rref(input)) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks rank and row span through an independent rational oracle.
    @verifies PPL-SPEC-000425 Checks swaps, dependent tails, rightmost pivots
   and a constant pivot.
*/
bool
forward_elimination_matches_rational_rank() {
  return forward_elimination_oracles<Constraint>() &&
         forward_elimination_oracles<Generator>();
}

/*!
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
*/
using Inequality = std::pair<bool, Vector>;

/*!
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
*/
Matrix
constraint_equalities(const Linear_System<Constraint>& system) {
  Matrix result;
  for (const Constraint& row : system) {
    if (row.is_equality()) {
      result.push_back(stored_vector(row));
    }
  }
  return rref(result);
}

/*!
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
*/
std::multiset<Inequality>
constraint_quotients(const Linear_System<Constraint>& system,
                     const Matrix& basis) {
  std::multiset<Inequality> result;
  for (const Constraint& row : system) {
    if (!row.is_equality()) {
      result.insert(
        {row.is_strict_inequality(),
         positive_scale_normalized(residual(stored_vector(row), basis))});
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
*/
bool
satisfies(const Linear_System<Constraint>& system, const Vector& valuation) {
  for (const Constraint& row : system) {
    Q value = rational(row.inhomogeneous_term());
    for (dimension_type i = 0; i < row.space_dimension(); ++i) {
      value += rational(row.coefficient(Variable(i))) * valuation[i];
    }
    if (row.is_equality()
          ? value != 0
          : (row.is_strict_inequality() ? value <= 0 : value < 0)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
*/
bool
constraint_relations_agree(const Linear_System<Constraint>& before,
                           const Linear_System<Constraint>& after) {
  const Matrix basis = constraint_equalities(before);
  if (constraint_equalities(after) != basis ||
      constraint_quotients(before, basis) !=
        constraint_quotients(after, basis)) {
    return false;
  }
  std::size_t samples = 1;
  for (dimension_type i = 0; i < before.space_dimension(); ++i) {
    samples *= 7;
  }
  for (std::size_t sample = 0; sample < samples; ++sample) {
    Vector value(before.space_dimension());
    std::size_t digits = sample;
    for (Q& coordinate : value) {
      coordinate = Q(int(digits % 7) - 3, 2);
      digits /= 7;
    }
    if (satisfies(before, value) != satisfies(after, value)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
*/
Constraint
with_topology(Constraint row, Topology topology,
              Representation representation) {
  row.set_representation(representation);
  if (topology == NOT_NECESSARILY_CLOSED) {
    Linear_System<Constraint> carrier(NECESSARILY_CLOSED, representation);
    carrier.insert(row);
    carrier.set_not_necessarily_closed();
    row = carrier[0];
  }
  return row;
}

/*!
  @verifies PPL-SPEC-000426
*/
bool
constraint_back_substitution_oracles() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    for (Topology topology : {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED}) {
      for (bool certificate : {false, true}) {
        Linear_System<Constraint> system(topology, representation);
        system.insert(with_topology(z - y == 2, topology, representation));
        system.insert(with_topology(y - x == 1, topology, representation));
        system.insert(topology == NECESSARILY_CLOSED
                        ? Constraint(x + 2 * y + 3 * z >= 0)
                        : Constraint(x + 2 * y + 3 * z > 0));
        system.sort_rows();
        if (!certificate) {
          system.set_sorted(false);
        }
        Linear_System<Constraint> before(system);
        system.back_substitute(2);
        if (!system.OK() || system.num_rows() != 3 ||
            system.num_pending_rows() != 0 ||
            !constraint_relations_agree(before, system)) {
          return false;
        }
      }
    }
  }
  const Variable w(3);
  for (Representation representation : {DENSE, SPARSE}) {
    for (Topology topology : {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED}) {
      Linear_System<Constraint> system(topology, representation);
      system.insert(with_topology(w - z == 3, topology, representation));
      system.insert(with_topology(z - y == 2, topology, representation));
      system.insert(with_topology(y - x == 1, topology, representation));
      for (const Linear_Expression& e :
           {Linear_Expression(x + y + z + w),
            Linear_Expression(x + 2 * y + 3 * z + 4 * w),
            Linear_Expression(-x - y + z + w + 2)}) {
        system.insert(topology == NECESSARILY_CLOSED ? Constraint(e >= 0)
                                                     : Constraint(e > 0));
      }
      system.sort_rows();
      Linear_System<Constraint> before(system);
      system.back_substitute(3);
      if (!system.OK() || system.num_rows() != 6 ||
          !constraint_relations_agree(before, system)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
*/
Matrix
generator_line_basis(const Linear_System<Generator>& system) {
  Matrix result;
  for (const Generator& row : system) {
    if (row.is_line()) {
      Vector coefficients;
      for (dimension_type j = 0; j < row.space_dimension(); ++j) {
        coefficients.push_back(rational(row.coefficient(Variable(j))));
      }
      result.push_back(coefficients);
    }
  }
  return rref(result);
}

/*!
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
*/
using Generator_Quotients =
  std::pair<std::multiset<Vector>, std::set<Vector>>;

/*!
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
*/
Generator_Quotients
generator_quotients(const Linear_System<Generator>& system,
                    const Matrix& basis) {
  Generator_Quotients result;
  for (const Generator& row : system) {
    if (row.is_line()) {
      continue;
    }
    Vector coordinates;
    for (dimension_type j = 0; j < row.space_dimension(); ++j) {
      Q value = rational(row.coefficient(Variable(j)));
      if (row.is_point()) {
        value /= rational(row.divisor());
      }
      coordinates.push_back(value);
    }
    coordinates = residual(coordinates, basis);
    if (row.is_point()) {
      result.first.insert(coordinates);
    } else {
      coordinates = positive_scale_normalized(coordinates);
      if (std::any_of(coordinates.begin(), coordinates.end(),
                      [](const Q& value) {
                        return value != 0;
                      })) {
        result.second.insert(coordinates);
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000426
  @verifies PPL-SPEC-000427
*/
bool
generator_relations_agree(const Linear_System<Generator>& before,
                          const Linear_System<Generator>& after) {
  const Matrix basis = generator_line_basis(before);
  return generator_line_basis(after) == basis &&
         generator_quotients(before, basis) ==
           generator_quotients(after, basis);
}

/*!
  @verifies PPL-SPEC-000426
*/
bool
generator_back_substitution_oracles() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    for (bool certificate : {false, true}) {
      for (bool redundant_ray : {false, true}) {
        Linear_System<Generator> system(NECESSARILY_CLOSED, representation);
        system.insert(line(z - y));
        system.insert(line(y - x));
        system.insert(point(2 * x + y, 2));
        system.insert(redundant_ray ? ray(z - y) : ray(x + z));
        system.sort_rows();
        if (!certificate) {
          system.set_sorted(false);
        }
        Linear_System<Generator> before(system);
        system.back_substitute(2);
        if (!system.OK() || system.num_rows() != 4 ||
            !generator_relations_agree(before, system)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! Checks exact elimination modulo an independently reduced row basis.
    @verifies PPL-SPEC-000426 Checks constraint quotient inequalities and
   generator point/ray quotients.
*/
bool
back_substitution_preserves_independent_quotients() {
  return constraint_back_substitution_oracles() &&
         generator_back_substitution_oracles();
}

/*! Checks mixed and pure equality/line simplification.
    @verifies PPL-SPEC-000427 Checks independent spans and quotient semantics
   after partial basis reduction.
*/
bool
simplification_preserves_exact_relations() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Linear_System<Constraint> constraints(NECESSARILY_CLOSED, representation);
    constraints.insert(x + 2 * y + 3 * z >= 0);
    constraints.insert(-x + y + z >= -1);
    constraints.insert(x >= -5);
    constraints.insert(x - y == 1);
    constraints.insert(y - z == 2);
    constraints.insert(x - z == 3);
    constraints.insert(x - y == 1);
    constraints.set_sorted(false);
    Linear_System<Constraint> old_constraints(constraints);
    const dimension_type expected_rank =
      constraint_equalities(constraints).size();
    constraints.simplify();
    if (rref(leading_vectors(constraints, expected_rank)) !=
          constraint_equalities(old_constraints) ||
        !constraint_relations_agree(old_constraints, constraints)) {
      return false;
    }
    constraints.simplify();
    if (!constraint_relations_agree(old_constraints, constraints)) {
      return false;
    }
    Linear_System<Constraint> pure(NECESSARILY_CLOSED, representation);
    pure.insert(x - y == 1);
    pure.insert(x - y == 1);
    pure.insert(y - z == 2);
    pure.insert(x - z == 3);
    pure.set_space_dimension(3);
    pure.set_sorted(false);
    const Linear_System<Constraint> old_pure(pure);
    pure.simplify();
    if (!constraint_relations_agree(old_pure, pure)) {
      return false;
    }
    Linear_System<Generator> generators(NECESSARILY_CLOSED, representation);
    generators.insert(point(2 * x + y, 2));
    generators.insert(line(x - y));
    generators.insert(line(y - z));
    generators.insert(line(x - z));
    generators.insert(ray(x + z));
    generators.set_sorted(false);
    Linear_System<Generator> old_generators(generators);
    generators.simplify();
    if (generators.num_lines_or_equalities() != 2 ||
        generators.num_rows() != 4 ||
        !generator_relations_agree(old_generators, generators)) {
      return false;
    }
    generators.simplify();
    if (!generator_relations_agree(old_generators, generators)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000428
*/
template <typename Row>
Row
labelled(int label) {
  if constexpr (std::is_same<Row, Constraint>::value) {
    return Variable(0) >= Coefficient(label);
  } else {
    return point(Coefficient(label) * Variable(0));
  }
}

/*!
  @verifies PPL-SPEC-000428
*/
template <typename Row>
int
label(const Row& row) {
  for (int value = 0; value != 8; ++value) {
    if constexpr (std::is_same<Row, Constraint>::value) {
      if (row.inhomogeneous_term() == -value) {
        return value;
      }
    } else if (row.coefficient(Variable(0)) == value) {
      return value;
    }
  }
  return -1;
}

/*!
  @verifies PPL-SPEC-000428
*/
template <typename Row>
bool
paired_saturation_sort_oracles() {
  for (Representation representation : {DENSE, SPARSE}) {
    for (bool with_pending : {false, true}) {
      for (dimension_type prefix :
           {dimension_type(0), dimension_type(1), dimension_type(4)}) {
        const std::vector<int> processed = prefix == 4
                                             ? std::vector<int>({3, 1, 3, 2})
                                             : std::vector<int>(prefix, 3);
        Linear_System<Row> system(NECESSARILY_CLOSED, representation);
        for (int value : processed) {
          system.insert(labelled<Row>(value));
        }
        if (with_pending) {
          system.insert_pending(labelled<Row>(5));
          system.insert_pending(labelled<Row>(4));
        }
        Bit_Matrix saturation(prefix, 13);
        for (dimension_type i = 0; i < prefix; ++i) {
          saturation[i].set(processed[i]);
          saturation[i].set(processed[i] + 6);
        }
        system.sort_and_remove_with_sat(saturation);
        std::vector<int> expected = processed;
        if constexpr (std::is_same<Row, Constraint>::value) {
          std::sort(expected.begin(), expected.end(), std::greater<int>());
        } else {
          std::sort(expected.begin(), expected.end());
        }
        expected.erase(std::unique(expected.begin(), expected.end()),
                       expected.end());
        if (!system.OK() || !system.is_sorted() ||
            system.first_pending_row() != expected.size() ||
            system.num_pending_rows() != (with_pending ? 2 : 0) ||
            saturation.num_rows() != expected.size() ||
            saturation.num_columns() != 13) {
          return false;
        }
        for (dimension_type i = 0; i < expected.size(); ++i) {
          if (label(system[i]) != expected[i]) {
            return false;
          }
          for (unsigned bit = 0; bit < 13; ++bit) {
            if (saturation[i][bit] != (bit == unsigned(expected[i]) ||
                                       bit == unsigned(expected[i] + 6))) {
              return false;
            }
          }
        }
        std::set<int> pending;
        for (dimension_type i = system.first_pending_row();
             i < system.num_rows(); ++i) {
          pending.insert(label(system[i]));
        }
        if (pending !=
            (with_pending ? std::set<int>({4, 5}) : std::set<int>())) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! Checks complete row-to-saturation associations through sorting.
    @verifies PPL-SPEC-000428 Checks independent label bit sets, duplicates
   and pending survivors.
*/
bool
paired_sort_retains_saturation_associations() {
  return paired_saturation_sort_oracles<Constraint>() &&
         paired_saturation_sort_oracles<Generator>();
}

/*!
  @verifies PPL-SPEC-000429
*/
template <typename Row>
bool
new_axis_oracles() {
  const Variable x(0), y(1);
  for (Representation representation : {DENSE, SPARSE}) {
    for (Topology topology : {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED}) {
      for (dimension_type added :
           {dimension_type(1), dimension_type(2), dimension_type(3)}) {
        for (dimension_type boundary :
             {dimension_type(0), dimension_type(1), dimension_type(2)}) {
          for (bool certificate : {false, true}) {
            Linear_System<Row> system(topology, representation);
            for (int value : {2, 3}) {
              Row row = [&]() -> Row {
                if constexpr (std::is_same<Row, Constraint>::value) {
                  return x + y >= Coefficient(value);
                } else {
                  return point(Coefficient(value) * x + y, 2);
                }
              }();
              if (topology == NOT_NECESSARILY_CLOSED) {
                Linear_System<Row> carrier(NECESSARILY_CLOSED,
                                           representation);
                carrier.insert(row);
                carrier.set_not_necessarily_closed();
                row = carrier[0];
              }
              system.insert_pending(row);
            }
            system.set_sorted(false);
            system.set_index_first_pending_row(boundary);
            if (certificate) {
              system.sort_rows();
            }
            const Matrix old = leading_vectors(system, system.num_rows());
            system.add_universe_rows_and_space_dimensions(added);
            if (!system.OK() || system.num_rows() != 2 + added ||
                system.space_dimension() != 2 + added ||
                system.first_pending_row() != boundary + added ||
                system.topology() != topology ||
                system.representation() != representation) {
              return false;
            }
            std::set<dimension_type> axes;
            for (dimension_type i = 0; i < added; ++i) {
              Vector row = stored_vector(system[i]);
              if (row[0] != 0 || row[1] != 0 || row[2] != 0) {
                return false;
              }
              dimension_type nonzero = 0;
              for (dimension_type j = 2; j < 2 + added; ++j) {
                if (row[j + 1] != 0) {
                  if (row[j + 1] != 1) {
                    return false;
                  }
                  axes.insert(j);
                  ++nonzero;
                }
              }
              if (nonzero != 1 || !system[i].OK()) {
                return false;
              }
              if constexpr (std::is_same<Row, Constraint>::value) {
                if (!system[i].is_equality()) {
                  return false;
                }
              } else if (!system[i].is_line()) {
                return false;
              }
            }
            if (axes.size() != added) {
              return false;
            }
            for (dimension_type i = 0; i < 2; ++i) {
              Vector expected = old[i];
              expected.resize(3 + added, Q(0));
              if (stored_vector(system[added + i]) != expected) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! Checks new unit-axis rows and retained source coordinates.
    @verifies PPL-SPEC-000429 Checks independent axis sets and old
   processed/pending states.
*/
bool
new_axes_preserve_old_rows_and_processing_state() {
  return new_axis_oracles<Constraint>() && new_axis_oracles<Generator>();
}

/*!
  @verifies PPL-SPEC-000429
*/
template <typename Row>
bool
empty_system_new_axis_type() {
  for (Representation storage : {DENSE, SPARSE}) {
    for (Topology topology : {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED}) {
      for (dimension_type old_dimension :
           {dimension_type(0), dimension_type(1), dimension_type(3)}) {
        for (dimension_type added :
             {dimension_type(1), dimension_type(2), dimension_type(3)}) {
          for (bool certificate : {false, true}) {
            Linear_System<Row> system(topology, old_dimension, storage);
            system.set_sorted(certificate);
            system.add_universe_rows_and_space_dimensions(added);
            if (!system.OK() || system.num_rows() != added ||
                system.space_dimension() != old_dimension + added ||
                system.first_pending_row() != added ||
                system.num_pending_rows() != 0 ||
                system.topology() != topology ||
                system.representation() != storage) {
              return false;
            }
            std::set<dimension_type> axes;
            for (const Row& row : system) {
              if (!row.OK() ||
                  row.space_dimension() != old_dimension + added ||
                  row.representation() != storage) {
                return false;
              }
              if constexpr (std::is_same<Row, Constraint>::value) {
                if (!row.is_equality() || row.inhomogeneous_term() != 0) {
                  return false;
                }
              } else if (!row.is_line()) {
                return false;
              }
              dimension_type nonzero = 0;
              for (dimension_type j = 0; j < system.space_dimension(); ++j) {
                const auto& coefficient = row.coefficient(Variable(j));
                if (j < old_dimension && coefficient != 0) {
                  return false;
                }
                if (coefficient != 0) {
                  if (coefficient != 1) {
                    return false;
                  }
                  axes.insert(j);
                  ++nonzero;
                }
              }
              if (nonzero != 1) {
                return false;
              }
            }
            if (axes.size() != added) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000429
*/
template <typename Row>
bool
zero_dimensional_rows_admit_new_axes() {
  for (Representation storage : {DENSE, SPARSE}) {
    for (Topology topology : {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED}) {
      for (dimension_type added : {dimension_type(1), dimension_type(2)}) {
        for (bool certificate : {false, true}) {
          Row row = [&]() -> Row {
            if constexpr (std::is_same<Row, Constraint>::value) {
              return Linear_Expression(1) >= 0;
            } else {
              return point(Linear_Expression(0), 1, storage);
            }
          }();
          if (topology == NOT_NECESSARILY_CLOSED) {
            Linear_System<Row> layout(NECESSARILY_CLOSED, storage);
            layout.insert(row);
            layout.set_not_necessarily_closed();
            row = layout[0];
          }
          Linear_System<Row> system(topology, storage);
          system.insert(row);
          system.set_sorted(certificate);
          const Vector old = stored_vector(system[0]);
          system.add_universe_rows_and_space_dimensions(added);
          if (!system.OK() || system.space_dimension() != added ||
              system.num_rows() != 1 + added ||
              system.first_pending_row() != 1 + added ||
              system.topology() != topology ||
              system.representation() != storage) {
            return false;
          }
          const Row& retained = system[added];
          Vector expected = old;
          expected.resize(1 + added, Q(0));
          if (stored_vector(retained) != expected ||
              retained.type() != row.type()) {
            return false;
          }
          if constexpr (std::is_same<Row, Generator>::value) {
            if (retained.divisor() != row.divisor()) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000429 Checks initially empty systems at zero and
    positive dimensions, distinct positive unit axes, both topologies/storage
    choices, processed boundaries, zero-dimensional retained rows and
    truthful sorting certificates. */
bool
empty_systems_admit_new_axes() {
  return empty_system_new_axis_type<Constraint>() &&
         empty_system_new_axis_type<Generator>() &&
         zero_dimensional_rows_admit_new_axes<Constraint>() &&
         zero_dimensional_rows_admit_new_axes<Generator>();
}

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000427
*/
struct Equality_Case {
  dimension_type dimension;
  std::vector<Linear_Expression> rows;
};

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000427
*/
std::vector<Equality_Case>
constant_pivot_cases() {
  const Variable x(0), y(1);
  return {
    {0, {Linear_Expression(1)}},
    {0, {Linear_Expression(1), Linear_Expression(0), Linear_Expression(2)}},
    {1, {Linear_Expression(x), x - 1, x - 2}},
    {2, {x + y - 1, 2 * x + 2 * y - 1, x - y, 2 * x - 2 * y}},
    {2, {Linear_Expression(x), x - 1, x - 2, Linear_Expression(y), y - 1}}};
}

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-000427
*/
Linear_System<Constraint>
equality_case(const Equality_Case& model, Topology topology,
              Representation storage) {
  Linear_System<Constraint> system(topology, model.dimension, storage);
  for (const Linear_Expression& expression : model.rows) {
    system.insert(with_topology(expression == 0, topology, storage));
  }
  system.set_sorted(false);
  return system;
}

/*! @verifies PPL-SPEC-000425 Checks constant augmented pivots, independent
    rational rank and span, dependent zero tails and common metadata. */
bool
constant_pivots_preserve_augmented_rank() {
  for (Representation storage : {DENSE, SPARSE}) {
    for (Topology topology : {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED}) {
      for (const Equality_Case& model : constant_pivot_cases()) {
        auto system = equality_case(model, topology, storage);
        const dimension_type count = system.num_rows();
        const Matrix input = leading_vectors(system, count);
        const Matrix independent = rref(input);
        const dimension_type rank = system.gauss(count);
        if (!system.OK() || rank != independent.size() ||
            system.num_rows() != count || system.num_pending_rows() != 0 ||
            system.space_dimension() != model.dimension ||
            system.topology() != topology ||
            system.representation() != storage ||
            rref(leading_vectors(system, rank)) != independent) {
          return false;
        }
        std::size_t previous = model.dimension + 2;
        for (dimension_type i = 0; i < rank; ++i) {
          const Vector row = stored_vector(system[i]);
          std::size_t pivot = row.size();
          while (pivot != 0 && row[pivot - 1] == 0) {
            --pivot;
          }
          if (pivot == 0 || pivot >= previous) {
            return false;
          }
          previous = pivot;
        }
        for (dimension_type i = rank; i < count; ++i) {
          for (const Q& value : stored_vector(system[i])) {
            if (value != 0) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000427 Checks inconsistent equality conjunctions
   through simplify, mixed inequalities, repeated calls and independent row
   quotients. */
bool
simplification_retains_inconsistent_equalities() {
  for (Representation storage : {DENSE, SPARSE}) {
    for (Topology topology : {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED}) {
      for (const Equality_Case& model : constant_pivot_cases()) {
        for (bool mixed : {false, true}) {
          auto system = equality_case(model, topology, storage);
          if (mixed && model.dimension != 0) {
            const Constraint inequality = topology == NECESSARILY_CLOSED
                                            ? Constraint(Variable(0) >= -2)
                                            : Constraint(Variable(0) > -2);
            system.insert(inequality);
          }
          const Linear_System<Constraint> before(system);
          const Matrix basis = constraint_equalities(before);
          for (unsigned repetition = 0; repetition != 2; ++repetition) {
            system.simplify();
            if (!system.OK() || system.num_pending_rows() != 0 ||
                system.space_dimension() != model.dimension ||
                system.topology() != topology ||
                system.representation() != storage ||
                !constraint_relations_agree(before, system) ||
                rref(leading_vectors(system, basis.size())) != basis) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000425
*/
template <typename Row>
bool
wide_elimination_oracles() {
  for (Representation storage : {DENSE, SPARSE}) {
    for (Topology topology : {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED}) {
      for (dimension_type dimension : {dimension_type(0), dimension_type(1),
                                       dimension_type(65), dimension_type(257)}) {
        for (unsigned pattern = 0; pattern != 5; ++pattern) {
          if ((dimension == 0 && pattern != 0) ||
              (std::is_same<Row, Generator>::value && pattern == 4)) {
            continue;
          }
          for (bool certificate : {false, true}) {
            if (certificate && pattern != 0) {
              continue;
            }
            Linear_System<Row> system(NECESSARILY_CLOSED, dimension, storage);
            const dimension_type count = pattern == 0 ? 0
              : pattern >= 3 ? 2 : std::min(dimension, dimension_type(2));
            for (dimension_type i = 0; i < count; ++i) {
              const dimension_type column = pattern == 1 ? dimension - 1 - i
                : pattern == 2 ? i : dimension - 1;
              Linear_Expression expression;
              expression.set_space_dimension(dimension);
              expression.set_coefficient(Variable(column), Coefficient(1));
              if constexpr (std::is_same<Row, Constraint>::value) {
                if (pattern == 4) {
                  expression.set_inhomogeneous_term(Coefficient(i));
                }
              }
              system.insert(basis_row<Row>(expression));
            }
            if constexpr (std::is_same<Row, Constraint>::value) {
              system.insert(dimension == 0 ? Constraint(Linear_Expression(1) >= 0)
                                          : Constraint(Variable(0) >= -1));
            } else {
              system.insert(point(Linear_Expression(0)));
            }
            if (topology == NOT_NECESSARILY_CLOSED) {
              system.set_not_necessarily_closed();
            }
            system.set_sorted(certificate);
            const Matrix basis = rref(leading_vectors(system, count));
            std::ostringstream before_tail;
            system[count].ascii_dump(before_tail);
            const dimension_type rank = system.gauss(count);
            std::ostringstream after_tail;
            system[count].ascii_dump(after_tail);
            if (!system.OK() || rank != basis.size() ||
                rref(leading_vectors(system, rank)) != basis ||
                system.num_rows() != count + 1 ||
                system.first_pending_row() != count + 1 ||
                system.num_pending_rows() != 0 ||
                system.space_dimension() != dimension ||
                system.topology() != topology ||
                system.representation() != storage ||
                before_tail.str() != after_tail.str() ||
                (count == 0 && system.is_sorted() != certificate)) {
              return false;
            }
            for (dimension_type i = rank; i < count; ++i) {
              for (const Q& entry : stored_vector(system[i])) {
                if (entry != 0) {
                  return false;
                }
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000425 Checks empty and completed wide prefixes,
    full-column scans, dependent tails, augmented constant pivots,
    nonbasis rows and processing metadata against rational row reduction. */
bool
wide_prefix_elimination_preserves_rank_and_metadata() {
  return wide_elimination_oracles<Constraint>() &&
         wide_elimination_oracles<Generator>();
}

/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-001649
*/
template <typename Row>
bool
sparse_pivot_oracles() {
  for (Topology topology : {NECESSARILY_CLOSED, NOT_NECESSARILY_CLOSED}) {
    for (dimension_type dimension : {dimension_type(1), dimension_type(8),
                                     dimension_type(257)}) {
      for (unsigned pattern = 0; pattern != 9; ++pattern) {
        std::vector<Linear_Expression> expressions;
        const Variable low(0), high(dimension - 1);
        switch (pattern) {
        case 0: break;
        case 1: expressions = {low}; break;
        case 2: expressions = {low, high}; break;
        case 3: expressions = {high + low, high, low}; break;
        case 4: expressions = {high, high, high}; break;
        case 5: expressions = {low, high + low, high}; break;
        case 6:
          for (dimension_type i = 0; i < std::min(dimension, dimension_type(8));
               ++i) {
            expressions.emplace_back(Variable(i));
          }
          break;
        case 7:
          if constexpr (std::is_same_v<Row, Constraint>) {
            expressions = {Linear_Expression(1), Linear_Expression(1)};
          }
          break;
        case 8:
          if constexpr (std::is_same_v<Row, Constraint>) {
            expressions = {Linear_Expression(0), low, low + 1};
          }
          break;
        }
        Linear_System<Row> dense(NECESSARILY_CLOSED, dimension, DENSE);
        Linear_System<Row> sparse(NECESSARILY_CLOSED, dimension, SPARSE);
        for (const auto& expression : expressions) {
          dense.insert(basis_row<Row>(expression));
          sparse.insert(basis_row<Row>(expression));
        }
        const dimension_type count = dense.num_rows();
        if constexpr (std::is_same_v<Row, Constraint>) {
          dense.insert(low >= -1);
          sparse.insert(low >= -1);
        } else {
          dense.insert(point(Linear_Expression(0)));
          sparse.insert(point(Linear_Expression(0)));
        }
        if (topology == NOT_NECESSARILY_CLOSED) {
          dense.set_not_necessarily_closed();
          sparse.set_not_necessarily_closed();
        }
        dense.set_sorted(false);
        sparse.set_sorted(false);
        const Matrix input = rref(leading_vectors(dense, count));
        const Vector tail = stored_vector(sparse[count]);
        const dimension_type dense_rank = dense.gauss(count);
        const dimension_type sparse_rank = sparse.gauss(count);
        if (dense_rank != input.size() || sparse_rank != dense_rank ||
            rref(leading_vectors(sparse, sparse_rank)) != input ||
            leading_vectors(dense, count + 1) !=
              leading_vectors(sparse, count + 1) ||
            stored_vector(sparse[count]) != tail ||
            sparse.num_rows() != count + 1 ||
            sparse.first_pending_row() != count + 1 ||
            sparse.num_pending_rows() != 0 ||
            sparse.space_dimension() != dimension ||
            sparse.topology() != topology || sparse.representation() != SPARSE ||
            sparse.is_sorted() != dense.is_sorted() || !sparse.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-000425
  @verifies PPL-SPEC-001649
*/
template <typename Row>
bool
sorted_sparse_pivot_oracles() {
  const Variable x(0), y(1);
  for (Representation storage : {DENSE, SPARSE}) {
    for (bool combine : {false, true}) {
      Linear_System<Row> system(NECESSARILY_CLOSED, dimension_type(2), storage);
      system.insert(basis_row<Row>(x + y));
      if (combine) {
        system.insert(basis_row<Row>(y));
      }
      if constexpr (std::is_same_v<Row, Constraint>) {
        system.insert(x >= -1);
      } else {
        system.insert(point(Linear_Expression(0)));
      }
      system.sort_rows();
      const dimension_type count = combine ? 2 : 1;
      if (!system.is_sorted() || system.gauss(count) != count ||
          system.is_sorted() != !combine || !system.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000425
    @verifies PPL-SPEC-001649 Checks sparse pivot ties, swaps, constant-only
    pivots and zero residuals against dense elimination and rational row spans.
*/
bool
sparse_pivot_selection_matches_dense_elimination() {
  return sparse_pivot_oracles<Constraint>() && sparse_pivot_oracles<Generator>() &&
         sorted_sparse_pivot_oracles<Constraint>() &&
         sorted_sparse_pivot_oracles<Generator>();
}

} // namespace

BEGIN_MAIN
DO_TEST(forward_elimination_matches_rational_rank);
DO_TEST(wide_prefix_elimination_preserves_rank_and_metadata);
DO_TEST(sparse_pivot_selection_matches_dense_elimination);
DO_TEST(back_substitution_preserves_independent_quotients);
DO_TEST(simplification_preserves_exact_relations);
DO_TEST(paired_sort_retains_saturation_associations);
DO_TEST(new_axes_preserve_old_rows_and_processing_state);
DO_TEST(empty_systems_admit_new_axes);
DO_TEST(constant_pivots_preserve_augmented_rank);
DO_TEST(simplification_retains_inconsistent_equalities);
END_MAIN

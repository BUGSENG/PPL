/* Test steepest-edge pricing against rational score oracles.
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
#include "mip_test_declarations.hh"


namespace {

#if PPL_USE_SPARSE_MATRIX
/*!
  @verifies PPL-SPEC-001480
*/
using Pricing_Row = Sparse_Row;
#else
using Pricing_Row = Dense_Row;
#endif

/* @verifies PPL-SPEC-001480 */
template <class Tag, typename Tag::type Member>
struct Pricing_Access {
  /*!
    @verifies PPL-SPEC-001480
  */
  friend typename Tag::type member(Tag) { return Member; }
};
/*!
  @verifies PPL-SPEC-001480
*/
struct Tableau {
  using type = Matrix<Pricing_Row> MIP_Problem::*;
  /*!
    @verifies PPL-SPEC-001480
  */
  friend type member(Tableau);
};
/*!
  @verifies PPL-SPEC-001480
*/
struct Cost {
  using type = Pricing_Row MIP_Problem::*;
  /*!
    @verifies PPL-SPEC-001480
  */
  friend type member(Cost);
};
/*!
  @verifies PPL-SPEC-001480
*/
struct Basis {
  using type = std::vector<dimension_type> MIP_Problem::*;
  /*!
    @verifies PPL-SPEC-001480
  */
  friend type member(Basis);
};
/*!
  @verifies PPL-SPEC-001480
*/
struct Choose {
  using type = dimension_type (MIP_Problem::*)() const;
  /*!
    @verifies PPL-SPEC-001480
  */
  friend type member(Choose);
};
/*!
  @verifies PPL-SPEC-001480
*/
struct Choose_Float {
  using type = dimension_type (MIP_Problem::*)() const;
  /*!
    @verifies PPL-SPEC-001480
  */
  friend type member(Choose_Float);
};
template struct Pricing_Access<Tableau, &MIP_Problem::tableau>;
template struct Pricing_Access<Cost, &MIP_Problem::working_cost>;
template struct Pricing_Access<Basis, &MIP_Problem::base>;
template struct Pricing_Access<Choose,
                               &MIP_Problem::steepest_edge_exact_entering_index>;
template struct Pricing_Access<Choose_Float,
                               &MIP_Problem::steepest_edge_float_entering_index>;

/*!
  @verifies PPL-SPEC-001480
*/
Coefficient
coefficient(const mpz_class& value) {
  Coefficient result;
  assign_r(result, value, ROUND_NOT_NEEDED);
  return result;
}

/*!
  @verifies PPL-SPEC-001480
*/
mpz_class
integer(const Coefficient& value) {
  mpz_class result;
  assign_r(result, value, ROUND_NOT_NEEDED);
  return result;
}

// Floating test inputs have well-separated scores, or exact ties. The oracle
// compares rational squared scores, so no numerical tolerance is needed.
/*!
  @verifies PPL-SPEC-001480
*/
bool
floating_case(const std::vector<mpz_class>& costs,
              const std::vector<std::vector<mpz_class>>& entries,
              const std::vector<mpz_class>& bases, int sign,
              dimension_type prescribed = not_a_dimension(),
              unsigned row_bits = 0, unsigned cost_bits = 0) {
  constexpr dimension_type positions[] = {1, 3, 17, 25};
  constexpr dimension_type columns = 40;
  MIP_Problem problem;
  auto& tableau = problem.*member(Tableau{});
  auto& cost = problem.*member(Cost{});
  auto& basis = problem.*member(Basis{});
  tableau.resize(entries.size(), columns);
  cost.resize(columns);
  cost[columns - 1] = sign;
  for (size_t j = 0; j != costs.size(); ++j) {
    if (costs[j] != 0) {
      cost[positions[j]] = coefficient(mpz_class(costs[j] << cost_bits));
    }
  }
  for (size_t i = 0; i != entries.size(); ++i) {
    const mpz_class scale = mpz_class(1) << row_bits;
    basis.push_back(30 + i);
    tableau[i][basis.back()] = coefficient(mpz_class(bases[i] * scale));
    tableau[i][0] = coefficient(scale);
    tableau[i][7] = coefficient(scale); // Not a pricing candidate.
    for (size_t j = 0; j != costs.size(); ++j) {
      if (entries[i][j] != 0) {
        tableau[i][positions[j]] = coefficient(mpz_class(entries[i][j] * scale));
      }
    }
  }
  const dimension_type actual = (problem.*member(Choose_Float{}))();
  bool eligible = false;
  mpq_class best = 0;
  mpq_class selected = 0;
  for (size_t j = 0; j != costs.size(); ++j) {
    const auto& value = cost.get(positions[j]);
    if (sgn(value) != sign) {
      continue;
    }
    eligible = true;
    mpq_class norm = 1;
    for (size_t i = 0; i != entries.size(); ++i) {
      mpq_class ratio(integer(tableau[i].get(positions[j])),
                      integer(tableau[i].get(basis[i])));
      ratio.canonicalize();
      norm += ratio * ratio;
    }
    const mpz_class numerator = integer(value);
    const mpq_class score = mpq_class(numerator * numerator) / norm;
    if (score > best) {
      best = score;
    }
    if (actual == positions[j]) {
      selected = score;
    }
  }
  const bool ok = (!eligible ? actual == 0 : selected == best)
                  && (prescribed == not_a_dimension() || actual == prescribed);
  if (!ok) {
    nout << "floating choice=" << actual << " prescribed=" << prescribed
         << " selected score=" << selected << " best=" << best
         << " row bits=" << row_bits << " cost bits=" << cost_bits << '\n';
  }
  return ok;
}

/*! @verifies PPL-SPEC-001480 */
bool
floating_pricing_uses_cost_and_edge_length() {
  if (!floating_case({2, 1}, {{0, 0}}, {1}, 1, 1)
      || !floating_case({1, 1}, {{1, 2}}, {1}, 1, 1)
      || !floating_case({1, 1}, {{1, 1}}, {1}, 1, 3)
      || !floating_case({-4, -1}, {{-1, 2}}, {-1}, -1, 1)
      || !floating_case({4, -127, 3, 0}, {{4, 0, 1, 0}}, {1}, 1, 17)
      || !floating_case({1, 2}, {{0, 7}, {9, 0}}, {-3, 5}, 1, 3)
      || !floating_case({-128, -1}, {{-128, 127}}, {-128}, -1, 1)
      || !floating_case({-1, -2}, {{1, 2}}, {1}, 1, 0)
      || !floating_case({-1, 2}, {{1, 2}}, {1}, 1, 3)) {
    return false;
  }
#if PPL_COEFFICIENT_BITS != 0
  const mpz_class minimum = -(mpz_class(1) << (PPL_COEFFICIENT_BITS - 1));
  const mpz_class maximum = -minimum - 1;
  if (!floating_case({minimum, -1}, {{minimum, maximum}}, {minimum}, -1, 1)) {
    return false;
  }
#endif
  unsigned state = 12345;
  auto next = [&state]() {
    state = state * 1664525U + 1013904223U;
    return state;
  };
  for (unsigned pattern = 0; pattern != 256; ++pattern) {
    std::vector<mpz_class> costs(4);
    std::vector<mpz_class> bases(3);
    std::vector<std::vector<mpz_class>> entries(3, std::vector<mpz_class>(4));
    for (auto& value : costs) {
      value = static_cast<int>(next() % 11) - 5;
    }
    for (size_t i = 0; i != entries.size(); ++i) {
      bases[i] = 1 << (next() % 3);
      for (auto& value : entries[i]) {
        value = static_cast<int>(next() % 11) - 5;
      }
    }
    if (!floating_case(costs, entries, bases, pattern % 2 == 0 ? 1 : -1)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001480 */
bool
floating_pricing_handles_extreme_magnitudes() {
#ifdef PPL_GMP_INTEGERS
  for (unsigned bits : {64U, 1024U, 2048U, 8192U}) {
    const mpz_class scale = mpz_class(1) << bits;
    if (!floating_case({2, 1}, {{1, 2}}, {1}, 1, 1, bits, bits)
        || !floating_case({1, 1}, {{1, 2}}, {-1}, 1, 1, bits)
        || !floating_case({1, 1}, {{1, 1}}, {1}, 1, 3, bits, bits)
        || !floating_case({scale, 2}, {{scale, 1}}, {1}, 1, 3)
        || !floating_case({2, 1}, {{1, 2}}, {scale}, 1, 1)
        || !floating_case({scale, 2}, {{scale, 1}, {1, 2}},
                          {1, scale}, 1, 3)) {
      return false;
    }
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-001480 */
bool
unambiguous_columns_do_not_need_pricing_arithmetic() {
#if PPL_COEFFICIENT_BITS != 0
  const mpz_class maximum = (mpz_class(1) << (PPL_COEFFICIENT_BITS - 1)) - 1;
#else
  const mpz_class maximum = (mpz_class(1) << 8192) - 1;
#endif
  // Consecutive large basis coefficients have an LCM that is unrepresentable
  // with bounded coefficients. The answer needs only cost signs and indices.
  for (int sign : {-1, 1}) {
    for (dimension_type sole : {dimension_type{0}, dimension_type{1},
                               dimension_type{25}}) {
      MIP_Problem problem;
      auto& tableau = problem.*member(Tableau{});
      auto& cost = problem.*member(Cost{});
      auto& basis = problem.*member(Basis{});
      tableau.resize(2, 40);
      cost.resize(40);
      cost[39] = sign;
      cost[3] = -sign;
      cost[17] = 0; // Explicitly stored zero, never an eligible column.
      if (sole != 0) {
        cost[sole] = sign;
      }
      basis.push_back(30);
      basis.push_back(31);
      tableau[0][30] = coefficient(maximum);
      tableau[1][31] = coefficient(mpz_class(maximum - 1));
      tableau[0][1] = 1;
      tableau[1][25] = -1;
      if ((problem.*member(Choose{}))() != sole
          || (problem.*member(Choose_Float{}))() != sole) {
        return false;
      }
    }
  }
  return true;
}

#ifdef PPL_GMP_INTEGERS

// Populate just the tableau, basis and cost read by the pricing query.  The
// oracle sums rational squared ratios directly, without a common basis LCM,
// leading-bit bounds, pruning, or the implementation's cross products.
/*!
  @verifies PPL-SPEC-001480
*/
bool
matches_rational_scores(unsigned bits, unsigned pattern, unsigned rows) {
  constexpr dimension_type candidates[] = {1, 3, 17, 33, 65};
  constexpr dimension_type columns = 80;
  MIP_Problem problem;
  auto& tableau = problem.*member(Tableau{});
  auto& cost = problem.*member(Cost{});
  auto& basis = problem.*member(Basis{});
  tableau.resize(rows, columns);
  cost.resize(columns);
  const int sign = pattern % 2 == 0 ? 1 : -1;
  cost[columns - 1] = sign;
  const mpz_class scale = mpz_class(1) << bits;
  for (unsigned i = 0; i != rows; ++i) {
    basis.push_back(70 + i);
    tableau[i][basis.back()] = (i % 2 == 0 ? scale : -scale) + (2 * i + 1);
    if (tableau[i].get(basis.back()) == 0) {
      tableau[i][basis.back()] = 1;
    }
    tableau[i][0] = scale * scale;
    // A large entry outside the candidate set must not enter any norm.
    tableau[i][7] = scale * scale + 1;
  }
  for (unsigned j = 0; j != 5; ++j) {
    if (pattern == 0 || (pattern == 1 && j != 2)) {
      continue;
    }
    cost[candidates[j]] = sign * (pattern == 4 ? scale + j : mpz_class(j + 1));
    if (pattern >= 5) {
      cost[candidates[j]] = sign;
    }
    if (pattern == 10 && j % 2 == 0) {
      cost[candidates[j]] = -sign;
    }
    for (unsigned i = 0; i != rows; ++i) {
      mpz_class entry;
      if (pattern == 2) {
        entry = (i + 1) * (j + 1);
      }
      else if (pattern == 3 || pattern == 4) {
        entry = ((i + j) % 3 == 0 ? scale : -scale) + (3 * i + 7 * j + 1);
      }
      else if (pattern == 5) {
        entry = scale + i; // Equal scores: retain reverse column ordering.
      }
      else if (pattern == 6 || pattern == 7) {
        entry = scale + (pattern == 6 ? j : 4 - j); // Close, unequal scores.
      }
      else if (pattern == 8) {
        entry = j == 0 ? scale * scale : mpz_class(j);
      }
      else if (pattern == 9) {
        entry = j == 4 ? scale * scale : mpz_class(4 - j);
      }
      else {
        entry = (i + j) % 2 == 0 ? mpz_class(0) : scale + (i + 1) * (j + 2);
      }
      if (entry != 0) {
        tableau[i][candidates[j]] = entry;
      }
    }
  }
  dimension_type expected = 0;
  mpq_class best;
  for (unsigned j = 5; j-- > 0;) {
    const dimension_type column = candidates[j];
    if (sgn(cost.get(column)) != sign) {
      continue;
    }
    mpq_class norm = 1;
    for (unsigned i = 0; i != rows; ++i) {
      mpq_class ratio(tableau[i].get(column), tableau[i].get(basis[i]));
      ratio.canonicalize();
      norm += ratio * ratio;
    }
    const mpq_class score = mpq_class(cost.get(column) * cost.get(column)) / norm;
    if (expected == 0 || score > best) {
      expected = column;
      best = score;
    }
  }
  const dimension_type actual = (problem.*member(Choose{}))();
  if (actual != expected) {
    nout << "bits=" << bits << " pattern=" << pattern << " rows=" << rows
         << " expected=" << expected << " actual=" << actual << '\n';
    return false;
  }
  return true;
}

#endif // defined(PPL_GMP_INTEGERS)

/*! @verifies PPL-SPEC-001480 */
bool
exact_pricing_matches_rational_oracles() {
#ifdef PPL_GMP_INTEGERS
  for (unsigned bits : {0U, 16U, 64U, 256U, 1024U, 2048U, 8192U}) {
    for (unsigned pattern = 0; pattern != 11; ++pattern) {
      for (unsigned rows : {0U, 1U, 3U, 7U}) {
        if (!matches_rational_scores(bits, pattern, rows)) {
          return false;
        }
      }
    }
  }
#endif
  return true;
}

// The two independent homogeneous equalities force x=y=0 (determinant
// 24). The duplicate row must be discarded during artificial cleanup.
// Starting phase I at zero already attains its upper bound. Pricing or
// updating its discarded objective can needlessly overflow checked int8.
/*! @verifies PPL-SPEC-001475
 * @verifies PPL-SPEC-001476 */
bool
zero_auxiliary_objective_needs_only_artificial_cleanup() {
  const Variable x(0), y(1);
  for (auto pricing : {MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                       MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
                       MIP_Problem::PRICING_TEXTBOOK}) {
    for (bool incremental : {false, true}) {
      MIP_Problem problem(2);
      problem.set_control_parameter(pricing);
      problem.add_constraint(x >= 0);
      problem.add_constraint(y >= 0);
      if (incremental && !problem.is_satisfiable()) {
        return false;
      }
      problem.add_constraint(5*x + y == 0);
      problem.add_constraint(x + 5*y == 0);
      problem.add_constraint(5*x + y == 0);
      problem.set_objective_function(-x - y + 7);
      if (!problem.is_satisfiable() || !problem.OK()
          || problem.feasible_point() != point(0*y)
          || problem.solve() != OPTIMIZED_MIP_PROBLEM || !problem.OK()
          || problem.optimizing_point() != point(0*y)) {
        return false;
      }
      Coefficient numerator, denominator;
      problem.optimal_value(numerator, denominator);
      if (numerator != 7 || denominator != 1) {
        return false;
      }
      // A pending row that excludes the certified origin still requires
      // phase I and must be reported infeasible, rather than skipped.
      problem.add_constraint(x + y >= 1);
      if (problem.is_satisfiable() || !problem.OK()
          || problem.solve() != UNFEASIBLE_MIP_PROBLEM) {
        return false;
      }
    }
  }
  return true;
}

// Nonnegativity and the two equalities force the origin, attaining the
// upper bound 7 on 7-x. Eliminating x first would form 12*12 and overflow
// checked int8. Pivoting the less coupled y and z needs no such combination.
/*! @verifies PPL-SPEC-001475
 * @verifies PPL-SPEC-001476 */
bool
artificial_cleanup_avoids_unnecessary_row_fill() {
  const Variable x(0), y(1), z(2);
  for (auto pricing : {MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                       MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
                       MIP_Problem::PRICING_TEXTBOOK}) {
    MIP_Problem problem(3);
    problem.set_control_parameter(pricing);
    problem.add_constraint(x >= 0);
    problem.add_constraint(y >= 0);
    problem.add_constraint(z >= 0);
    problem.add_constraint(12*x + y == 0);
    problem.add_constraint(11*x + 12*z == 0);
    problem.add_constraint(12*x + y == 0);
    problem.set_objective_function(7 - x);
    if (!problem.is_satisfiable() || !problem.OK()
        || problem.feasible_point() != point(0*z)
        || problem.solve() != OPTIMIZED_MIP_PROBLEM || !problem.OK()
        || problem.optimizing_point() != point(0*z)) {
      return false;
    }
    Coefficient numerator, denominator;
    problem.optimal_value(numerator, denominator);
    if (numerator != 7 || denominator != 1) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_auxiliary_objective_needs_only_artificial_cleanup);
  DO_TEST(artificial_cleanup_avoids_unnecessary_row_fill);
  DO_TEST(test_pricing_bounds);
  DO_TEST(exact_pricing_matches_rational_oracles);
  DO_TEST(floating_pricing_uses_cost_and_edge_length);
  DO_TEST(floating_pricing_handles_extreme_magnitudes);
  DO_TEST(unambiguous_columns_do_not_need_pricing_arithmetic);
END_MAIN

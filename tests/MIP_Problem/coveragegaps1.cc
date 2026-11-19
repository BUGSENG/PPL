/* Test MIP coverage gaps through public interfaces.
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
#include "coefficient_test.hh"
#include <array>
#include <sstream>
#include <string>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001480
  @verifies PPL-SPEC-001481
*/
const auto prices = std::array{MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                               MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
                               MIP_Problem::PRICING_TEXTBOOK};

#if PPL_USE_SPARSE_MATRIX
/* @verifies PPL-SPEC-001475
   @verifies PPL-SPEC-001476 */
using Row = Sparse_Row;
#else
using Row = Dense_Row;
#endif

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
  @verifies PPL-SPEC-001481
*/
bool
literal(MIP_Problem& p, int expected)
{
  if (p.solve() != OPTIMIZED_MIP_PROBLEM || !p.OK())
    return false;
  Coefficient n, d;
  p.optimal_value(n, d);
  return d > 0 && MIP_Coefficient_Test::integer(n) ==
                      expected * MIP_Coefficient_Test::integer(d);
}

/*! @verifies PPL-SPEC-001481 */
bool
zero_basis_is_rejected_before_reuse()
{
  const Variable x(0);
  for (auto price : prices) {
    MIP_Problem p(1);
    p.set_control_parameter(price);
    p.add_constraint(x >= 1);
    p.set_objective_function(x);
    p.set_optimization_mode(MINIMIZATION);
    if (!literal(p, 1))
      return false;
    std::stringstream out;
    p.ascii_dump(out);
    const auto valid = out.str();
    auto bad = valid;
    auto start = bad.find("base("), close = bad.find(')', start),
         end = bad.find("last_generator", close);
    if (start == std::string::npos || close == std::string::npos ||
        end == std::string::npos)
      return false;
    bad.replace(close + 1, end - close - 1, "\n0\n");
    for (bool populated : {false, true}) {
      MIP_Problem q(populated ? 2 : 0);
      if (populated) {
        q.add_constraint(Variable(1) >= 2);
        if (!q.is_satisfiable())
          return false;
      }
      std::istringstream in(bad);
      if (q.ascii_load(in))
        return false;
      std::istringstream replacement(valid);
      if (!q.ascii_load(replacement) || !q.OK())
        return false;
      q.set_objective_function(x + 1);
      if (!literal(q, 2))
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
  @verifies PPL-SPEC-001481
*/
bool
roundtrip(MIP_Problem& p)
{
  std::stringstream s;
  p.ascii_dump(s);
  MIP_Problem q;
  if (!q.ascii_load(s) || !q.OK())
    return false;
  swap(p, q);
  return true;
}

/*! @verifies PPL-SPEC-001481 */
bool
duplicate_basis_is_rejected()
{
  const Variable x(0), y(1);
  MIP_Problem p(2);
  p.add_constraint(x >= 1);
  p.add_constraint(y >= 1);
  p.set_optimization_mode(MINIMIZATION);
  p.set_objective_function(x + y);
  if (p.solve() != OPTIMIZED_MIP_PROBLEM)
    return false;
  std::stringstream out;
  p.ascii_dump(out);
  std::string text = out.str();
  auto begin = text.find("base("), end = text.find("last_generator", begin);
  std::istringstream b(text.substr(begin + 5));
  dimension_type n, first;
  std::string closing;
  if (!(b >> n >> closing >> first) || n != 2 || closing != ")")
    return false;
  auto close = text.find(')', begin);
  text.replace(close + 1, end - close - 1,
               "\n" + std::to_string(first) + " " + std::to_string(first) +
                   "\n");
  MIP_Problem q;
  std::istringstream in(text);
  return !q.ascii_load(in);
}

/*! @verifies PPL-SPEC-001481
    @verifies PPL-SPEC-001475
    @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001480 */
bool
explicit_zero_rows_survive_reload_and_artificial_cleanup()
{
  const Variable x(0), y(1), z(2);
  for (auto price : prices) {
    MIP_Problem p(3);
    p.set_control_parameter(price);
    p.add_constraint(y >= 0);
    p.add_constraint(z >= 0);
    p.add_constraint(x - y >= 0);
    p.add_constraint(x - 2 * y >= 0);
    p.set_objective_function(x);
    p.set_optimization_mode(MINIMIZATION);
    if (!literal(p, 0))
      return false;
    std::stringstream ss;
    p.ascii_dump(ss);
    std::string s = ss.str();
    auto a = s.find("tableau\n"), b = s.find("working_cost(", a);
    if (a == std::string::npos || b == std::string::npos)
      return false;
    Matrix<Row> m;
    std::istringstream in(s.substr(a + 8));
    if (!m.ascii_load(in))
      return false;
#if PPL_USE_SPARSE_MATRIX
    for (dimension_type i = 0; i < m.num_rows(); ++i)
      for (dimension_type j = 0; j < m.num_columns(); ++j)
        if (m[i].get(j) == 0)
          m[i].insert(j, Coefficient(0));
#endif
    std::stringstream rows;
    m.ascii_dump(rows);
    s.replace(a + 8, b - a - 8, rows.str() + "\n");
    MIP_Problem q;
    std::istringstream input(s);
    if (!q.ascii_load(input) || !q.OK() || !literal(q, 0))
      return false;
    q.add_constraint(x >= 0);
    if (!literal(q, 0))
      return false;
    q.set_objective_function(x + y);
    q.set_optimization_mode(MAXIMIZATION);
    q.add_constraint(x + y <= 2);
    if (!literal(q, 2))
      return false;
    q.add_to_integer_space_dimensions(Variables_Set(x, y));
    if (!literal(q, 2) || !roundtrip(q) || !literal(q, 2))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001475
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
  @verifies PPL-SPEC-001481
*/
bool
retain_zeroes_at_basis_positions(MIP_Problem& p)
{
  std::stringstream out;
  p.ascii_dump(out);
  std::string s = out.str();
  auto a = s.find("tableau\n"), b = s.find("working_cost(", a);
  if (a == std::string::npos || b == std::string::npos)
    return false;
  Matrix<Row> rows;
  std::istringstream in(s.substr(a + 8));
  if (!rows.ascii_load(in))
    return false;
#if PPL_USE_SPARSE_MATRIX
  const auto base_start = s.find("base(");
  if (base_start == std::string::npos)
    return false;
  std::istringstream basis(s.substr(base_start + 5));
  dimension_type count{};
  std::string close;
  if (!(basis >> count >> close) || close != ")"
      || count != rows.num_rows())
    return false;
  std::vector<dimension_type> keys(count);
  for (auto& key : keys) {
    if (!(basis >> key) || key >= rows.num_columns())
      return false;
  }
  for (dimension_type i = 0; i < rows.num_rows(); ++i) {
    for (auto j : keys)
      if (rows[i].get(j) == 0)
        rows[i].insert(j, Coefficient(0));
    if (rows[i].get(0) == 0)
      rows[i].insert(0, Coefficient(0));
  }
#endif
  std::stringstream matrix;
  rows.ascii_dump(matrix);
  s.replace(a + 8, b - a - 8, matrix.str() + "\n");
  MIP_Problem q;
  std::istringstream input(s);
  if (!q.ascii_load(input) || !q.OK())
    return false;
  swap(q, p);
  return true;
}

/*! @verifies PPL-SPEC-001475
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480
    @verifies PPL-SPEC-001481 */
bool
stored_zero_cost_entries_are_skipped_in_both_phases()
{
  Variable x(0), y(1), z(2);
  // Unused coordinates retain the sparse direct-insertion path without
  // changing either mathematical problem or its objective value.
  MIP_Problem p(40);
  p.add_constraint(x == 1);
  p.add_constraint(2 * y == 1);
  if (p.solve() != OPTIMIZED_MIP_PROBLEM ||
      !retain_zeroes_at_basis_positions(p))
    return false;
  p.set_objective_function(y);
  if (p.solve() != OPTIMIZED_MIP_PROBLEM || !p.OK())
    return false;
  Coefficient n, d;
  p.optimal_value(n, d);
  if (n != 1 || d != 2)
    return false;
  MIP_Problem q(40);
  q.add_constraint(z == 0);
  q.add_constraint(y >= 0);
  q.add_constraint(x - y >= 0);
  q.add_constraint(x - 2 * y >= 0);
  q.set_objective_function(x);
  q.set_optimization_mode(MINIMIZATION);
  if (q.solve() != OPTIMIZED_MIP_PROBLEM ||
      !retain_zeroes_at_basis_positions(q))
    return false;
  q.add_constraint(x >= 0);
  if (q.solve() != OPTIMIZED_MIP_PROBLEM || !q.OK())
    return false;
  q.optimal_value(n, d);
  return n == 0;
}

// Nonnegativity and x_i + z <= 0 force x_i = z = 0. The remaining
// coordinate satisfies 0 <= v <= 1, so the literal objective extrema are known.
/*!
  @verifies PPL-SPEC-001476
  @verifies PPL-SPEC-001479
  @verifies PPL-SPEC-001480
*/
bool
stalled_model(unsigned n, bool improve, bool reload)
{
  const Variable v(0), z(n + 1);
  MIP_Problem p(n + 2);
  p.set_control_parameter(MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT);
  p.add_constraint(v >= 0);
  p.add_constraint(z >= 0);
  p.add_constraint(2 * v + z <= 2);
  Linear_Expression objective(improve ? v : 0 * v);
  for (unsigned i = 1; i <= n; ++i) {
    const Variable x(i);
    p.add_constraint(x >= 0);
    p.add_constraint(x + z <= 0);
    objective += x;
  }
  if (!p.is_satisfiable())
    return false;
  p.set_objective_function(objective);
  if (reload && !roundtrip(p))
    return false;
  if (!literal(p, improve ? 1 : 0))
    return false;
  const auto& g = p.optimizing_point();
  for (unsigned i = 1; i <= n + 1; ++i)
    if (g.coefficient(Variable(i)) != 0)
      return false;
  if (improve && g.coefficient(v) != g.divisor())
    return false;
  p.set_objective_function(-objective);
  p.set_optimization_mode(MINIMIZATION);
  return literal(p, improve ? -1 : 0);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
small_stalled_model_keeps_exact_optima()
{
  return stalled_model(6, false, false) && stalled_model(6, true, true);
}

/*! @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
floating_pricing_crosses_stall_limit_and_resumes_improvement()
{
  return stalled_model(205, false, false) && stalled_model(205, true, true);
}

/*! @verifies PPL-SPEC-001651
    @verifies PPL-SPEC-001475 */
bool
suffix_case(unsigned count, unsigned pattern)
{
  const Variable half(count);
  MIP_Problem p(count + 1);
  Variables_Set integers;
  for (unsigned i = 0; i < count; ++i) {
    Variable x(i);
    integers.insert(i);
    if ((pattern == 3 && i == 60) || (pattern == 4 && i == 4))
      p.add_constraint(2 * x == 1);
    else
      p.add_constraint(x ==
                       ((pattern == 1 && i < 5) ||
                                (pattern == 3 && (i < 4 || (i >= 40 && i < 44)))
                            ? 1
                            : 0));
  }
  p.add_constraint(2 * half == 1);
  if (p.solve() != OPTIMIZED_MIP_PROBLEM || !p.OK())
    return false;
  p.add_to_integer_space_dimensions(integers);
  const bool expected = pattern != 3 && pattern != 4;
  if (p.solve() !=
          (expected ? OPTIMIZED_MIP_PROBLEM : UNFEASIBLE_MIP_PROBLEM) ||
      !p.OK())
    return false;
  return p.is_satisfiable() == expected && p.OK();
}

/*! @verifies PPL-SPEC-001651
    @verifies PPL-SPEC-001475 */
bool
four_selected_integral_coordinates_leave_continuous_half()
{
  return suffix_case(4, 0);
}

/*! @verifies PPL-SPEC-001651
    @verifies PPL-SPEC-001475 */
bool
production_suffix_uses_scalar_dense_and_sparse_suffixes()
{
  return suffix_case(5, 0) && suffix_case(5, 4) && suffix_case(70, 0) &&
         suffix_case(70, 1) && suffix_case(70, 3);
}

/*! @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001480 */
bool
large_exact_pricing_preserves_rectangle_extrema()
{
#ifdef PPL_GMP_INTEGERS
  const Variable x(0), y(1), u(2), v(3);
  const mpz_class H = (mpz_class(1) << 1100) + 3,
                  K = (mpz_class(1) << 1200) + 1;
  // The equalities give 0 <= u <= 1/(K*H), 0 <= v <= 1. For positive
  // a and b, the exact maximum of a*u + b*v is a/(K*H) + b.
  for (int pattern = 0; pattern < 5; ++pattern) {
    MIP_Problem p(4);
    p.set_control_parameter(MIP_Problem::PRICING_STEEPEST_EDGE_EXACT);
    p.add_constraint(x >= 0);
    p.add_constraint(y >= 0);
    p.add_constraint(u >= 0);
    p.add_constraint(v >= 0);
    p.add_constraint(H * x + (K * H) * u == 1);
    p.add_constraint(H * y + v == 1);
    p.set_objective_function(x + y);
    if (p.solve() != OPTIMIZED_MIP_PROBLEM || !p.OK())
      return false;
    mpz_class a = pattern == 1   ? mpz_class(2 * K)
                  : pattern == 3 ? mpz_class(K + 1)
                  : pattern == 4 ? mpz_class(K - 1)
                                 : K;
    mpz_class b = pattern == 2 ? 2 : 1;
    p.set_objective_function(a * u + b * v);
    if (p.solve() != OPTIMIZED_MIP_PROBLEM || !p.OK())
      return false;
    Coefficient n, d;
    p.optimal_value(n, d);
    mpq_class expected(a, K * H);
    expected.canonicalize();
    expected += b;
    if (n * expected.get_den() != d * expected.get_num())
      return false;
    auto& q = p.optimizing_point();
    if (H * q.coefficient(x) + (K * H) * q.coefficient(u) != q.divisor() ||
        H * q.coefficient(y) + q.coefficient(v) != q.divisor())
      return false;
  }

#else
  nout << "SKIP: large-coefficient pricing fixture requires GMP coefficients\n";
#endif
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(zero_basis_is_rejected_before_reuse);
DO_TEST(duplicate_basis_is_rejected);
DO_TEST_COEFFICIENT_PROFILE(explicit_zero_rows_survive_reload_and_artificial_cleanup, 16);
DO_TEST(stored_zero_cost_entries_are_skipped_in_both_phases);
DO_TEST(small_stalled_model_keeps_exact_optima);
DO_TEST_COEFFICIENT_PROFILE(floating_pricing_crosses_stall_limit_and_resumes_improvement, 16);
DO_TEST(four_selected_integral_coordinates_leave_continuous_half);
DO_TEST(production_suffix_uses_scalar_dense_and_sparse_suffixes);
DO_TEST(large_exact_pricing_preserves_rectangle_extrema);
END_MAIN

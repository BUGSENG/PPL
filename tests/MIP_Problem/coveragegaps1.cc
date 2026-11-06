/* Test MIP coverage gaps through public interfaces.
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
#include "coefficient_test.hh"
#include <array>
#include <sstream>
#include <string>

namespace {

const auto prices = std::array{MIP_Problem::PRICING_STEEPEST_EDGE_FLOAT,
                               MIP_Problem::PRICING_STEEPEST_EDGE_EXACT,
                               MIP_Problem::PRICING_TEXTBOOK};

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

} // namespace

BEGIN_MAIN
DO_TEST(zero_basis_is_rejected_before_reuse);
END_MAIN

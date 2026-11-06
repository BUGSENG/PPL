/* Public exact-pricing checks with sparse keys and pending bounds.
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
#include <array>

namespace {

/*! @verifies PPL-SPEC-001480
    @verifies PPL-SPEC-001476 */
bool exact_pricing_matches_literal_polygon_vertices() {
  const Variable x(0), y(4);
  const std::array<std::array<int,2>,5> pentagon
    {{{0,0},{3,0},{3,1},{1,3},{0,3}}};
  const std::array<std::array<int,2>,3> triangle
    {{{0,0},{2,0},{0,2}}};
  for (auto mode : {MINIMIZATION,MAXIMIZATION}) {
    for (int a : {-1,0,1}) {
      for (int b : {-1,0,1}) {
        MIP_Problem model(5);
        model.set_control_parameter(MIP_Problem::PRICING_STEEPEST_EDGE_EXACT);
        model.add_constraint(x>=0);
        model.add_constraint(y>=0);
        model.add_constraint(x<=3);
        model.add_constraint(y<=3);
        model.add_constraint(x+y<=4);
        const Linear_Expression objective=a*x+b*y+1;
        model.set_objective_function(objective);
        model.set_optimization_mode(mode);
        if (!model.is_satisfiable()) {
          return false;
        }
        for (bool tightened : {false,true}) {
          if (tightened) {
            model.add_constraint(x+y<=2);
          }
          if (model.solve()!=OPTIMIZED_MIP_PROBLEM) {
            return false;
          }
          int expected=1;
          const auto observe=[&](const std::array<int,2>& vertex) {
            const int value=a*vertex[0]+b*vertex[1]+1;
            if ((mode==MINIMIZATION && value<expected)
                || (mode==MAXIMIZATION && value>expected)) {
              expected=value;
            }
          };
          if (tightened) {
            for (const auto& vertex : triangle) observe(vertex);
          } else {
            for (const auto& vertex : pentagon) observe(vertex);
          }
          Coefficient numerator,denominator;
          model.optimal_value(numerator,denominator);
          if (numerator!=expected*denominator) {
            return false;
          }
          const Generator& point=model.optimizing_point();
          const Coefficient px=point.coefficient(x);
          const Coefficient py=point.coefficient(y);
          const Coefficient q=point.divisor();
          const int limit=tightened?2:4;
          if (q<=0 || px<0 || py<0 || px>3*q || py>3*q
              || px+py>limit*q
              || numerator*q!=(a*px+b*py+q)*denominator
              || model.get_control_parameter(MIP_Problem::PRICING)
                   !=MIP_Problem::PRICING_STEEPEST_EDGE_EXACT
              || !model.objective_function().is_equal_to(objective)
              || !model.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

} // namespace
BEGIN_MAIN
DO_TEST(exact_pricing_matches_literal_polygon_vertices);
END_MAIN

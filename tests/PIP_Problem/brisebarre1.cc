/* Independently certified integer PIP regression.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>. */

#include "ppl_test.hh"
#include "pip_test_oracle.hh"
#include <array>
#include <sstream>
#include <vector>

namespace {

// Keep this large-intermediate regression in GMP builds.
#ifdef PPL_GMP_INTEGERS

/*!
  @verifies PPL-SPEC-001489
*/
bool roundtrip(PIP_Problem& original, PIP_Problem& restored) {
  std::stringstream machine;
  original.ascii_dump(machine);
  return restored.ascii_load(machine) && restored.OK();
}

// Literal matrix transcribed from the committed PPL input:
// demos/ppl_pips/examples/brisebarre.pip
// SHA256: c78b35fc72308327bc1248462c033b851af7302a68da9a695daa6c6d96ef30c8
// The upstream provenance is documented in the existing piplib regression
// README; no fixture or historical golden answer is modified by this test.
/*!
  @verifies PPL-SPEC-001489
*/
const long long brisebarre[][5] = {
 {3,0,0,0,-98300}, {-3,0,0,0,98308},
 {432,36,6,1,-14757611}, {-432,-36,-6,-1,14758510},
 {54,9,3,1,-1923190}, {-54,-9,-3,-1,1923303},
 {48,12,6,3,-1782238}, {-48,-12,-6,-3,1782339},
 {27,9,6,4,-1045164}, {-27,-9,-6,-4,1045221},
 {432,180,150,125,-17434139}, {-432,-180,-150,-125,17435038},
 {6,3,3,3,-252443}, {-6,-3,-3,-3,252456},
 {432,252,294,343,-18949275}, {-432,-252,-294,-343,18950174},
 {27,18,24,32,-1234720}, {-27,-18,-24,-32,1234777},
 {48,36,54,81,-2288453}, {-48,-36,-54,-81,2288554},
 {54,45,75,125,-2684050}, {-54,-45,-75,-125,2684163},
 {432,396,726,1331,-22386005}, {-432,-396,-726,-1331,22386904},
 {3,3,6,12,-162072}, {-3,-3,-6,-12,162080}
};

/*!
  @verifies PPL-SPEC-001489
*/
long long ceiling(long long n, long long d) {
  return n/d + (n%d > 0 ? 1 : 0);
}

// Independent integer certificate, with row numbers starting at one:
// 3*x>=98300 proves x>=32767. For that x, 125*R25+14*R22+2*R11
// gives 483*x+105*y>=17548996, hence y>=16406. At y=16406,
// 125*R20+81*R11 forces z>=1990, while 125*R25+12*R22 forces
// z<=1990. R11 and R22 then require w>=218 and w<=217: impossible.
// At y=16407, R11+R22 forces z>=1989; R11 gives w>=218 there.
// The literal (32767,16407,1989,218) satisfies every original row, proving
// its lexicographic minimality without a baseline-solver result as an oracle.
/*!
  @verifies PPL-SPEC-001489
*/
bool brisebarre_certificate() {
  const std::array<long long,4> v{{32767,16407,1989,218}};
  for (const auto& row : brisebarre) {
    long long value = row[4];
    for (std::size_t j = 0; j != v.size(); ++j) value += row[j]*v[j];
    if (value < 0) return false;
  }
  return ceiling(98300,3) == 32767
    && ceiling(17548996-483LL*32767,105) == 16406
    && ceiling(1126096009LL-28992LL*32767-10080LL*16406,5400) == 1990
    && (11950956-273LL*32767-165LL*16406)/150 == 1990
    && ceiling(17434139-432LL*32767-180LL*16406-150LL*1990,125) == 218
    && (2684163-54LL*32767-45LL*16406-75LL*1990)/125 == 217
    && ceiling(14749976-378LL*32767-135LL*16407,75) == 1989
    && ceiling(17434139-432LL*32767-180LL*16407-150LL*1989,125) == 218;
}

/*! @verifies PPL-SPEC-001489 */
bool actual_brisebarre_matches_independent_integer_certificate() {
  if (!brisebarre_certificate()) return false;
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cut, auto pivot) {
      std::vector<Constraint> input;
      for (const auto& row : brisebarre) {
        Linear_Expression expression{Coefficient(static_cast<long>(row[4]))};
        for (dimension_type j = 0; j != 4; ++j)
          expression += Coefficient(static_cast<long>(row[j]))*Variable(j);
        input.push_back(expression >= 0);
      }
      Constraint_System rows(storage);
      rows.set_space_dimension(4);
      for (std::size_t i = 0; i != input.size(); ++i)
        rows.insert(input[reverse ? input.size()-1-i : i]);
      PIP_Problem problem(4,rows.begin(),rows.end(),Variables_Set());
      problem.set_control_parameter(cut);
      problem.set_control_parameter(pivot);
      if (problem.solve() != OPTIMIZED_PIP_PROBLEM || !problem.OK()) return false;
      std::vector<Coefficient> answer;
      if (!PIP_Test_Oracle::evaluate(problem.solution(),{0,0,0,0},Variables_Set(),
                                      {Variable(0),Variable(1),Variable(2),Variable(3)},
                                      answer)
          || answer != std::vector<Coefficient>{32767,16407,1989,218}) return false;
      std::ostringstream printed;
      problem.print_solution(printed);
      PIP_Problem restored;
      return !printed.str().empty() && roundtrip(problem,restored)
        && restored.solve() == OPTIMIZED_PIP_PROBLEM && restored.OK()
        && PIP_Test_Oracle::evaluate(restored.solution(),{0,0,0,0},Variables_Set(),
                                      {Variable(0),Variable(1),Variable(2),Variable(3)},
                                      answer)
        && answer == std::vector<Coefficient>{32767,16407,1989,218};
    });
}
#endif // PPL_GMP_INTEGERS

} // namespace

BEGIN_MAIN
#ifdef PPL_GMP_INTEGERS
DO_TEST(actual_brisebarre_matches_independent_integer_certificate);
#endif
END_MAIN

/* Check independent candidate validation and verifier operation exhaustion.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
The PPL is free software; you can redistribute it and/or modify it under
the terms of the GNU Affero General Public License as published by the Free
Software Foundation; version 3 of the License only. The PPL is distributed WITHOUT ANY WARRANTY; without
even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE. See the GNU Affero General Public License for more details.
You should have received a copy of the GNU Affero General Public License along
with the PPL; see the file COPYING. If not, see <https://www.gnu.org/licenses/>.
*/

#include "ppl_pips_check.hh"
#include <iostream>
#include <sstream>

int main() try {
  namespace PPL = Parma_Polyhedra_Library;
  namespace Check = PPL_PIPS_Check;
  Check::Input input;
  input.variables = 1;
  input.parameters = 1;
  Check::Row row;
  row.coefficients = {1, -1, 0};
  input.rows.push_back(row);

  PPL::PIP_Problem problem(2);
  PPL::Variables_Set parameters;
  parameters.insert(PPL::Variable(1));
  problem.add_to_parameter_space_dimensions(parameters);
  problem.add_constraint(PPL::Variable(0) >= PPL::Variable(1));
  problem.solve();

  std::istringstream text("((identity) (list #[1 0]))");
  const Check::Reference reference = Check::parse_reference(text, 1, 1);
  const Check::Result unlimited = Check::verify(input, problem, reference);
  if (unlimited.status != 0) {
    std::cerr << "Unrestricted verification failed: "
              << unlimited.diagnostics << '\n';
    return 1;
  }
  // The original relation and trusted reference remain x>=p and x=p.
  // Deliberately substitute a PPL candidate solving the stricter x>=p+1.
  // A verifier that checks only the reference would incorrectly accept it.
  PPL::PIP_Problem wrong(problem);
  wrong.add_constraint(PPL::Variable(0) >= PPL::Variable(1) + 1);
  wrong.solve();
  const Check::Result mismatch = Check::verify(input, wrong, reference);
  if (mismatch.status != 1
      || mismatch.diagnostics.find("PPL differs") == std::string::npos) {
    std::cerr << "A wrong PPL candidate must fail independently of the reference: "
              << mismatch.status << ' ' << mismatch.diagnostics << '\n';
    return 1;
  }
  const Check::Result limited = Check::verify(input, problem, reference, 1);
  if (limited.status != 3 || limited.diagnostics.empty()) {
    std::cerr << "Operation exhaustion must report an inconclusive result: "
              << limited.status << ' ' << limited.diagnostics << '\n';
    return 1;
  }
  std::cout << "Exact proof succeeds; wrong candidates and exhausted quotas fail.\n";
  return 0;
}
catch (const std::exception& error) {
  std::cerr << error.what() << '\n';
  return 1;
}

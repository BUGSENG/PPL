/* Exact semantic checking for ppl_pips.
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

#ifndef PPL_PIPS_CHECK_HH
#define PPL_PIPS_CHECK_HH 1

#include "ppl.hh"
#include <gmpxx.h>
#include <cstddef>
#include <istream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace PPL_PIPS_Check {

// All rows use original unknowns, original parameters, then the constant.
// Context rows have zero coefficients for all unknowns. Keep these rows
// independently of PIP_Problem's solver-owned representation.
struct Row {
  bool equality = false;
  std::vector<mpz_class> coefficients;
};

struct Input {
  std::size_t variables = 0;
  std::size_t parameters = 0;
  bool big_parameter = false;
  std::vector<Row> rows;
};

// Coefficients of the original parameters, scoped local parameters, constant.
struct Affine {
  std::vector<mpq_class> coefficients;
};

struct Definition {
  std::size_t rank = 0;
  Affine numerator;
  mpz_class denominator = 1;
};

struct Node {
  enum Kind { INFEASIBLE, SOLUTION, DECISION };
  Kind kind = INFEASIBLE;
  std::vector<Definition> definitions;
  Affine condition;
  std::vector<Affine> values;
  std::unique_ptr<Node> true_child;
  std::unique_ptr<Node> false_child;
};

struct Reference {
  bool void_context = false;
  std::unique_ptr<Node> root;
};

class Parse_Error : public std::runtime_error {
public:
  explicit Parse_Error(const std::string& message)
    : std::runtime_error(message) {
  }
  ~Parse_Error() override;
};

Reference parse_reference(std::istream& input, std::size_t variables,
                          std::size_t parameters);

struct Result {
  int status = 3;
  std::string diagnostics;
};

// 0: proved; 1: semantic failure; 2: invalid/unsupported; 3: inconclusive.
// max_operations=0 leaves ISL's operation count unlimited. The caller's
// process CPU limit also covers parsing, solving and checking.
Result verify(const Input& input,
              const Parma_Polyhedra_Library::PIP_Problem& problem,
              const Reference& reference,
              unsigned long max_operations = 0);

} // namespace PPL_PIPS_Check

#endif // !defined(PPL_PIPS_CHECK_HH)

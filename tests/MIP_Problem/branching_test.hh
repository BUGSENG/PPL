/* Test exact MIP integrality and branching contracts.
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

#ifndef PPL_TEST_MIP_BRANCHING_HH
#define PPL_TEST_MIP_BRANCHING_HH 1
#include "ppl_test.hh"
#include <vector>

namespace Parma_Polyhedra_Library::Implementation::MIP_Branching_Tests {

/* @verifies PPL-SPEC-001652 */
template <class Tag, typename Tag::type Member>
struct Branching_Access {
  /* @verifies PPL-SPEC-001652 */
  friend typename Tag::type member(Tag) { return Member; }
};
/* @verifies PPL-SPEC-001652 */
struct Cached_Point {
  using type = Generator MIP_Problem::*;
  /* @verifies PPL-SPEC-001652 */
  friend type member(Cached_Point);
};
/* @verifies PPL-SPEC-001652 */
struct Input_Rows {
  using type = std::vector<Constraint*> MIP_Problem::*;
  /* @verifies PPL-SPEC-001652 */
  friend type member(Input_Rows);
};
/* @verifies PPL-SPEC-001652 */
struct Choose_Branch {
  using type = bool (*)(const MIP_Problem&, const Variables_Set&, dimension_type&);
  /* @verifies PPL-SPEC-001652 */
  friend type member(Choose_Branch);
};
template struct Branching_Access<Cached_Point, &MIP_Problem::last_generator>;
template struct Branching_Access<Input_Rows, &MIP_Problem::input_cs>;
template struct Branching_Access<Choose_Branch,
                                 &MIP_Problem::choose_branching_variable>;

/* @verifies PPL-SPEC-001652 */
inline mpz_class
exact_integer(const Coefficient& value) {
  mpz_class result;
  assign_r(result, value, ROUND_NOT_NEEDED);
  return result;
}

// Populate only the state read by the branching helper. Rows are satisfied by
// the cached rational point; tableau construction is not needed for this query.
/* @verifies PPL-SPEC-001652 */
inline void
anchor_row(MIP_Problem& problem, Linear_Expression row,
           Representation representation, bool equality, bool active) {
  const Generator& p = problem.*member(Cached_Point{});
  mpz_class product = 0;
  for (dimension_type i = 0; i != row.space_dimension(); ++i) {
    product += exact_integer(row.coefficient(Variable(i)))
               * exact_integer(p.coefficient(Variable(i)));
  }
  row *= p.divisor();
  Coefficient constant;
  assign_r(constant, mpz_class(-product + (active ? 0 : 1)), ROUND_NOT_NEEDED);
  row.set_inhomogeneous_term(constant);
  Constraint c = equality ? Constraint(row == 0) : Constraint(row >= 0);
  c.set_representation(representation);
  problem.add_constraint(c);
}

// Independent dense rational evaluation of fractional candidates and active
// constraints. The oracle does not use the optimized sparse position searches.
/* @verifies PPL-SPEC-001652 */
inline bool
branch_matches_counts(MIP_Problem& problem, const Variables_Set& integers) {
  const Generator saved(problem.*member(Cached_Point{}));
  const mpz_class divisor = exact_integer(saved.divisor());
  std::vector<dimension_type> candidates;
  for (dimension_type v : integers) {
    if (exact_integer(saved.coefficient(Variable(v))) % divisor != 0) {
      candidates.push_back(v);
    }
  }
  dimension_type expected = not_a_dimension(), maximum = 0;
  for (dimension_type v : candidates) {
    dimension_type count = 0;
    for (const Constraint* row : problem.*member(Input_Rows{})) {
      mpz_class product = exact_integer(row->inhomogeneous_term()) * divisor;
      for (dimension_type j = 0; j != row->space_dimension(); ++j) {
        product += exact_integer(row->coefficient(Variable(j)))
                   * exact_integer(saved.coefficient(Variable(j)));
      }
      if ((row->is_equality() || product == 0)
          && v < row->space_dimension()
          && row->coefficient(Variable(v)) != 0) {
        ++count;
      }
    }
    if (count >= maximum) {
      maximum = count;
      expected = v;
    }
  }
  dimension_type actual = not_a_dimension();
  const bool integral = member(Choose_Branch{})(problem, integers, actual);
  return integral == candidates.empty() && actual == expected
         && saved.is_equal_to(problem.*member(Cached_Point{}));
}

} // namespace Parma_Polyhedra_Library::Implementation::MIP_Branching_Tests
#endif // !defined(PPL_TEST_MIP_BRANCHING_HH)

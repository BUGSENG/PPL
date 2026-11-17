/* Constant-objective graph endpoints and congruence classification.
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
#include "Shape_Congruence_Queries.hh"
#include <limits>
#include <vector>

namespace {

namespace Q = Implementation::Shape_Congruence_Queries;

/*!
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001158
*/
std::vector<mpz_class>
constants() {
  std::vector<mpz_class> result = {-3, -1, 0, 1, 3};
#if PPL_COEFFICIENT_BITS > 0
  const auto minimum =
    static_cast<long long>(std::numeric_limits<Coefficient>::min());
  const auto maximum =
    static_cast<long long>(std::numeric_limits<Coefficient>::max());
  result.emplace_back(std::to_string(minimum));
  result.emplace_back(std::to_string(maximum));
#else
  result.emplace_back("-9223372036854775808");
  result.emplace_back("9223372036854775807");
  result.emplace_back("680564733841876926926749214863536422917");
#endif
  return result;
}

/*!
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001158
*/
template <bool Octagonal>
bool
constant_endpoints() {
  const mpq_class zero(0);
  const auto bound = [&](dimension_type, dimension_type) -> const mpq_class& {
    return zero;
  };
  for (const mpz_class& integer : constants()) {
    Coefficient constant;
    assign_r(constant, integer, ROUND_NOT_NEEDED);
    const Coefficient saved(constant);
    const mpq_class expected(integer);
    unsigned calls = 0;
    bool correct = false;
    const auto classify = [&](const mpq_class* lower,
                              const mpq_class* upper) {
      ++calls;
      correct = lower != nullptr && upper != nullptr && *lower == expected &&
                *upper == expected;
      return Poly_Con_Relation::is_included() &&
             Poly_Con_Relation::saturates();
    };
    const auto relation = Q::graph_endpoint_relation<Octagonal>(
      2, bound, 0, 0, 0, Coefficient(0), constant, classify);
    if (!correct || calls != 1 || constant != saved ||
        relation != (Poly_Con_Relation::is_included() &&
                     Poly_Con_Relation::saturates())) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001068
    @verifies PPL-SPEC-001158 */
bool
exact_constant_graph_endpoints_include_coefficient_limits() {
  return constant_endpoints<false>() && constant_endpoints<true>();
}

/*! @verifies PPL-SPEC-001068
    @verifies PPL-SPEC-001158 */
bool
constant_congruences_classify_nonempty_and_empty_real_shapes() {
  for (int c : {-3, -1, 0, 1, 3}) {
    const Congruence congruence = (Linear_Expression(c) %= 0) / 3;
    const auto expected = c % 3 == 0 ? Poly_Con_Relation::is_included() &&
                                         Poly_Con_Relation::saturates()
                                     : Poly_Con_Relation::is_disjoint();
    const BD_Shape<mpq_class> bd(2), empty_bd(2, EMPTY);
    const Octagonal_Shape<mpq_class> oct(2), empty_oct(2, EMPTY);
    if (bd.relation_with(congruence) != expected ||
        oct.relation_with(congruence) != expected ||
        empty_bd.relation_with(congruence) != Q::empty_relation() ||
        empty_oct.relation_with(congruence) != Q::empty_relation()) {
      return false;
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(exact_constant_graph_endpoints_include_coefficient_limits);
DO_TEST(constant_congruences_classify_nonempty_and_empty_real_shapes);
END_MAIN

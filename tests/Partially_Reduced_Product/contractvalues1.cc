/* Compound-domain mathematical value controls.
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
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <sstream>

namespace {

/*!
  @verifies PPL-SPEC-001433
  @verifies PPL-SPEC-001438
  @verifies PPL-SPEC-001439
  @verifies PPL-SPEC-001440
  @verifies PPL-SPEC-001441
  @verifies PPL-SPEC-001442
  @verifies PPL-SPEC-001464
*/
const Variable x(0);

/*!
  @verifies PPL-SPEC-001433
  @verifies PPL-SPEC-001438
  @verifies PPL-SPEC-001439
  @verifies PPL-SPEC-001440
  @verifies PPL-SPEC-001441
*/
bool
member(const Grid& g, const NNC_Polyhedron& p, int numerator,
       int denominator) {
  const Generator a = point(numerator * x, denominator);
  return g.relation_with(a).implies(Poly_Gen_Relation::subsumes()) &&
         p.relation_with(a).implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001433
  @verifies PPL-SPEC-001438
  @verifies PPL-SPEC-001439
  @verifies PPL-SPEC-001440
  @verifies PPL-SPEC-001441
*/
template <template <class, class> class Policy>
bool
check_policy() {
  for (int scale = 1; scale <= 3; ++scale) {
    for (int modulus = 1; modulus <= 4; ++modulus) {
      for (int phase = -2; phase <= 2; ++phase) {
        for (int lower = -3; lower <= 2; ++lower) {
          for (unsigned open = 0; open != 4; ++open) {
            Grid g(1);
            g.add_congruence((scale* x %= phase) / modulus);
            NNC_Polyhedron p(1);
            p.add_constraint(open & 1 ? x > lower : x >= lower);
            p.add_constraint(open & 2 ? x < lower + 2 : x <= lower + 2);
            Grid before_g(g);
            NNC_Polyhedron before_p(p);
            Policy<Grid, NNC_Polyhedron> policy;
            policy.product_reduce(g, p);
            if (!g.OK() || !p.OK() || g.space_dimension() != 1 ||
                p.space_dimension() != 1) {
              return false;
            }
            for (int denominator = 1; denominator <= 6; ++denominator) {
              for (int numerator = -4 * denominator;
                   numerator <= 5 * denominator; ++numerator) {
                if (member(g, p, numerator, denominator) !=
                    member(before_g, before_p, numerator, denominator)) {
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

/*! No reduction preserves independently constrained component membership.
 * @verifies PPL-SPEC-001433
 * @verifies PPL-SPEC-001438
 */
bool
direct_policy() {
  return check_policy<No_Reduction>();
}

/*! Smash propagates known emptiness and preserves ordinary intersections.
 * @verifies PPL-SPEC-001438
 */
bool
smash_policy() {
  Grid g(1, EMPTY);
  NNC_Polyhedron p(1);
  Smash_Reduction<Grid, NNC_Polyhedron> policy;
  policy.product_reduce(g, p);
  if (!g.is_empty() || !p.is_empty()) {
    return false;
  }
  Grid g2(1);
  NNC_Polyhedron p2(1, EMPTY);
  policy.product_reduce(g2, p2);
  return g2.is_empty() && p2.is_empty() && check_policy<Smash_Reduction>();
}

/*! Donor constraints preserve all independently enumerated product points.
 * @verifies PPL-SPEC-001439
 */
bool
constraint_policy() {
  return check_policy<Constraints_Reduction>();
}

/*! Signed rational cosets and open bounds preserve the literal intersection.
 * @verifies PPL-SPEC-001440
 */
bool
congruence_policy() {
  return check_policy<Congruences_Reduction>();
}

/*! Frequency-based bound tightening preserves the literal intersection.
 * @verifies PPL-SPEC-001441
 */
bool
shape_policy() {
  return check_policy<Shape_Preserving_Reduction>();
}

/*! Product loading rejects mismatched component dimensions.
 * @verifies PPL-SPEC-001464
 */
bool
malformed_dimensions() {
  using Product = Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product;
  std::ostringstream first, second;
  NNC_Polyhedron(1).ascii_dump(first);
  Grid(2).ascii_dump(second);
  Product loaded(0);
  std::istringstream input(
    "Partially_Reduced_Product\n+reduced\nDomain 1:\n" + first.str() +
    "Domain 2:\n" + second.str());
  return !loaded.ascii_load(input);
}

/*! A serialized marker cannot bypass the configured reduction policy.
 * @verifies PPL-SPEC-001442
 * @verifies PPL-SPEC-001464
 */
bool
loaded_reduction() {
  using Product = Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product;
  NNC_Polyhedron p(1);
  p.add_constraint(x >= 0);
  p.add_constraint(x <= 1);
  Grid g(1);
  g.add_congruence((x %= 2) / 0);
  std::ostringstream first, second;
  p.ascii_dump(first);
  g.ascii_dump(second);
  for (const char* marker : {"+reduced", "-reduced"}) {
    Product loaded(0);
    std::istringstream input(std::string("Partially_Reduced_Product\n") +
                             marker + "\nDomain 1:\n" + first.str() +
                             "Domain 2:\n" + second.str());
    if (!loaded.ascii_load(input) || !loaded.is_empty() || !loaded.OK()) {
      return false;
    }
  }
  return true;
}

/*! Every token is required, while a complete representation leaves trailing
 * input.
 * @verifies PPL-SPEC-001464
 */
bool
token_boundaries() {
  using Value = Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product;
  Value original(1);
  original.refine_with_constraint(x >= 0);
  original.refine_with_congruence((x %= 1) / 2);
  std::ostringstream output;
  original.ascii_dump(output);
  const std::string valid = output.str();
  for (std::string::size_type i = 0; i < valid.size(); ++i) {
    if (valid[i] == ' ' || valid[i] == '\n' || valid[i] == '\t' ||
        valid[i] == '\r') {
      continue;
    }
    if (i != 0 && valid[i - 1] != ' ' && valid[i - 1] != '\n' &&
        valid[i - 1] != '\t' && valid[i - 1] != '\r') {
      continue;
    }
    Value destination(0);
    std::istringstream truncated(valid.substr(0, i));
    if (destination.ascii_load(truncated)) {
      return false;
    }
  }
  Value destination(0);
  std::istringstream complete(valid + " sentinel");
  std::string sentinel;
  return destination.ascii_load(complete) && destination == original &&
         bool(complete >> sentinel) && sentinel == "sentinel";
}
} // namespace

BEGIN_MAIN
DO_TEST(direct_policy);
DO_TEST(smash_policy);
DO_TEST(constraint_policy);
DO_TEST(congruence_policy);
DO_TEST(shape_policy);
DO_TEST(malformed_dimensions);
DO_TEST(loaded_reduction);
DO_TEST(token_boundaries);
END_MAIN

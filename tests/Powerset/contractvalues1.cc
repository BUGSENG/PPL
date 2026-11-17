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
  @verifies PPL-SPEC-001397
  @verifies PPL-SPEC-001409
  @verifies PPL-SPEC-001425
*/
const Variable x(0);
/*!
  @verifies PPL-SPEC-001397
  @verifies PPL-SPEC-001409
  @verifies PPL-SPEC-001425
*/
const Variable y(1);
/*!
  @verifies PPL-SPEC-001396
  @verifies PPL-SPEC-001409
  @verifies PPL-SPEC-001425
  @verifies PPL-SPEC-001426
  @verifies PPL-SPEC-001431
*/
using Set = Pointset_Powerset<NNC_Polyhedron>;

/*!
  @verifies PPL-SPEC-001396
  @verifies PPL-SPEC-001425
  @verifies PPL-SPEC-001426
  @verifies PPL-SPEC-001431
*/
NNC_Polyhedron
interval(int lower, int upper) {
  NNC_Polyhedron p(1);
  p.add_constraint(x >= lower);
  p.add_constraint(x <= upper);
  return p;
}

/*! Exact base conversion retains union; inexact conversion removes stale
 * reduction.
 * @verifies PPL-SPEC-001396
 */
bool
cross_base_values() {
  Pointset_Powerset<C_Polyhedron> closed(C_Polyhedron(interval(0, 1)));
  closed.add_disjunct(C_Polyhedron(interval(3, 4)));
  closed.omega_reduce();
  Set nnc(closed), assigned(0);
  assigned = closed;
  if (!nnc.geometrically_equals(assigned) || nnc.space_dimension() != 1) {
    return false;
  }
  Grid first(1), second(1);
  first.add_congruence((x %= 0) / 2);
  second.add_congruence((x %= 1) / 2);
  Pointset_Powerset<Grid> grids(first);
  grids.add_disjunct(second);
  grids.omega_reduce();
  Set hulls(grids);
  hulls.omega_reduce();
  return hulls.size() == 1 && hulls.is_universe() && closed.size() == 2;
}

/*!
  @verifies PPL-SPEC-001397
*/
template <class Base>
bool
converted_product() {
  using Product = Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product;
  Product p(2);
  p.refine_with_constraint(x >= 0);
  p.refine_with_congruence((y %= 1) / 0);
  Pointset_Powerset<Base> actual(p);
  NNC_Polyhedron expected(2);
  expected.add_constraint(x >= 0);
  expected.add_constraint(y == 1);
  return actual == Pointset_Powerset<Base>(Base(expected));
}

/*! Both product components contribute to conversion into every simple base
 * family.
 * @verifies PPL-SPEC-001397
 */
bool
product_conversion() {
  return converted_product<C_Polyhedron>() &&
         converted_product<NNC_Polyhedron>() && converted_product<Grid>() &&
         converted_product<Rational_Box>() &&
         converted_product<BD_Shape<mpq_class>>() &&
         converted_product<Octagonal_Shape<mpq_class>>();
}

/*! Projection frees the selected coordinate in every disjunct.
 * @verifies PPL-SPEC-001409
 */
bool
cylindrification() {
  NNC_Polyhedron p(2);
  p.add_constraint(x == y);
  p.add_constraint(y >= 1);
  p.add_constraint(y <= 2);
  Set one(p), many(p);
  one.unconstrain(x);
  many.unconstrain(Variables_Set(x));
  NNC_Polyhedron expected(2);
  expected.add_constraint(y >= 1);
  expected.add_constraint(y <= 2);
  return one.geometrically_equals(Set(expected)) &&
         many.geometrically_equals(one);
}

/*! Wrapping and integer restriction preserve literal admitted outcomes.
 * @verifies PPL-SPEC-001425
 */
bool
integer_restriction_and_wrapping() {
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  {
    Set s(interval(0, 2));
    bool overflow = false;
    try {
      s.wrap_assign(Variables_Set(x), BITS_8, UNSIGNED, OVERFLOW_WRAPS);
    } catch (const std::overflow_error&) {
      overflow = true;
    }
    if (!overflow) return false;
  }
  Set empty(1, EMPTY);
  empty.wrap_assign(Variables_Set(x), BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  if (!empty.is_empty() || !empty.OK()) return false;
#else
  Set s(interval(255, 257));
  s.wrap_assign(Variables_Set(x), BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  NNC_Polyhedron expected(1);
  expected.add_constraint(x >= 0);
  expected.add_constraint(x <= 255);
  // Each base disjunct is convexified; the wrap therefore fills the gap.
  if (!s.geometrically_equals(Set(expected))) {
    return false;
  }
#endif
  NNC_Polyhedron fractional(2);
  fractional.add_constraint(2 * x >= 1);
  fractional.add_constraint(2 * x <= 5);
  fractional.add_constraint(2 * y == 1);
  Set selected(fractional), all(fractional);
  selected.drop_some_non_integer_points(Variables_Set(x));
  all.drop_some_non_integer_points();
  NNC_Polyhedron wanted(2);
  wanted.add_constraint(x >= 1);
  wanted.add_constraint(x <= 2);
  wanted.add_constraint(2 * y == 1);
  return selected.geometrically_equals(Set(wanted)) && all.is_empty();
}

/*! Exact merging closes adjacent pieces but retains a genuine hole.
 * @verifies PPL-SPEC-001426
 */
bool
pairwise_exact_reduction() {
  Set s(interval(0, 1));
  s.add_disjunct(interval(1, 2));
  s.add_disjunct(interval(4, 5));
  Set retained(s);
  s.pairwise_reduce();
  Set expected(interval(0, 2));
  expected.add_disjunct(interval(4, 5));
  return s.size() == 2 && s.geometrically_equals(expected) &&
         retained.size() == 3;
}

/*! Stored nonreduced decomposition and dimension round-trip as a value.
 * @verifies PPL-SPEC-001431
 * @verifies PPL-SPEC-001432
 */
bool
persistence_and_hash() {
  for (dimension_type n : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      Set source(n, kind), loaded(2);
      std::ostringstream out;
      source.ascii_dump(out);
      std::istringstream in(out.str());
      if (!loaded.ascii_load(in) || loaded.space_dimension() != n ||
          !loaded.geometrically_equals(source) ||
          loaded.hash_code() != source.hash_code()) {
        return false;
      }
    }
  }
  Set source(interval(0, 1));
  source.add_disjunct(interval(0, 1));
  source.add_disjunct(NNC_Polyhedron(1, EMPTY));
  std::ostringstream out;
  source.ascii_dump(out);
  std::istringstream in(out.str());
  Set loaded(0);
  if (!loaded.ascii_load(in) || loaded.size() != 3 ||
      !loaded.geometrically_equals(source)) {
    return false;
  }
  return loaded.OK() && loaded.total_memory_in_bytes() ==
                          sizeof(loaded) + loaded.external_memory_in_bytes();
}

/*! Malformed powerset extents and mismatching disjunct dimensions are
 * rejected.
 * @verifies PPL-SPEC-001431
 */
bool
malformed_representations() {
  std::ostringstream component;
  interval(0, 1).ascii_dump(component);
  for (const std::string& prefix :
       {std::string("size -1\nspace_dim 1\n"),
        std::string("size 1\nspace_dim -1\n"),
        std::string("size 1\nspace_dim 2\n"),
        std::string("size 0\nspace_dim ") +
          std::to_string(not_a_dimension()) + "\n"}) {
    Set loaded(0);
    std::istringstream input(prefix + component.str());
    if (loaded.ascii_load(input)) {
      return false;
    }
  }
  return true;
}

/*! Every token is required, while a complete representation leaves trailing
 * input.
 * @verifies PPL-SPEC-001431
 */
bool
token_boundaries() {
  Set original(interval(0, 1));
  original.add_disjunct(interval(3, 4));
  using Value = Set;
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
DO_TEST(cross_base_values);
DO_TEST(product_conversion);
DO_TEST(cylindrification);
DO_TEST(integer_restriction_and_wrapping);
DO_TEST(pairwise_exact_reduction);
DO_TEST(persistence_and_hash);
DO_TEST(malformed_representations);
DO_TEST(token_boundaries);
END_MAIN

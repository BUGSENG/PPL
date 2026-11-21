/* Exact H/V answers for conversion with reused saturation rows.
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
#include <utility>
#include "Polyhedron_simplify_templates.hh"
#include <algorithm>
#include <iterator>
#include <vector>

namespace Parma_Polyhedra_Library {

// Exercise the actual simplify implementation on explicitly indexed finite
// saturation sets, independently of DD conversion. These relation fixtures
// complement the valid public H/V geometry fixtures below.
struct Polyhedron_Status_Test_Access {
  /*! \brief Check bitset subsumption and coordinated source-row deletion.
      \param masks Explicit non-saturation masks for indexed source rows.
      \param expected Sorted masks that must remain after simplification.
      \param representation Coefficient-storage representation to exercise.
      \return True when retained source tags, masks and dimensions agree.
      @verifies PPL-SPEC-001724
  */
  static bool
  relation_rows(const std::vector<unsigned>& masks,
                const std::vector<unsigned>& expected,
                Representation representation) {
    Constraint_System rows(representation);
    const Variable x(0);
    for (dimension_type i = 0; i != masks.size(); ++i) {
      rows.insert(x >= static_cast<int>(i + 1));
    }
    Bit_Matrix saturation(masks.size(), 5);
    for (dimension_type i = 0; i != masks.size(); ++i) {
      for (unsigned bit = 0; bit != 5; ++bit) {
        if ((masks[i] & (1U << bit)) != 0) saturation[i].set(bit);
      }
    }
    const dimension_type rank
      = Polyhedron::simplify<Constraint_System, true>(rows, saturation);
    if (rank != 0 || std::distance(rows.begin(), rows.end())
                       != static_cast<std::ptrdiff_t>(expected.size())
        || saturation.num_rows() != expected.size() || !rows.OK()
        || !saturation.OK()) return false;
    std::vector<unsigned> actual;
    dimension_type i = 0;
    for (const auto& row : rows) {
      unsigned mask = 0;
      for (unsigned bit = 0; bit != 5; ++bit) {
        if (saturation[i][bit]) mask |= 1U << bit;
      }
      const auto found = std::find(masks.begin(), masks.end(), mask);
      if (found == masks.end()) return false;
      const dimension_type original = std::distance(masks.begin(), found);
      // Exact duplicates retain their lowest immutable analysis-stage index.
      // Matching the tagged source row also checks every coordinated swap.
      if (!row.is_equivalent_to(x >= static_cast<int>(original + 1)))
        return false;
      actual.push_back(mask);
      ++i;
    }
    std::sort(actual.begin(), actual.end());
    return actual == expected;
  }
};
} // namespace Parma_Polyhedra_Library

namespace {

/* @verifies PPL-SPEC-001327 */
template <typename System>
bool same_rows(const System& actual, const System& expected) {
  if (!actual.OK() || actual.space_dimension() != expected.space_dimension())
    return false;
  std::vector<bool> seen(std::distance(expected.begin(), expected.end()), false);
  for (const auto& row : actual) {
    std::size_t i = 0;
    for (const auto& wanted : expected) {
      if (!seen[i] && row.is_equivalent_to(wanted)) { seen[i] = true; break; }
      ++i;
    }
    if (i == seen.size()) return false;
  }
  for (bool found : seen) if (!found) return false;
  return true;
}

/* @verifies PPL-SPEC-001327 */
void box_answer(Constraint_System& h, Generator_System& v,
                dimension_type dim, bool open) {
  Variable x(0), y(1), z(2);
  h.set_space_dimension(dim); v.set_space_dimension(dim);
  if (open) {
    h.insert(x > 0); h.insert(x < 2); h.insert(y > 0); h.insert(y < 3);
  } else {
    h.insert(x >= 0); h.insert(x <= 2); h.insert(y >= 0); h.insert(y <= 3);
  }
  if (dim == 3) h.insert(z == 0);
  for (int a : {0, 2}) for (int b : {0, 3}) {
    Linear_Expression e = a*x + b*y;
    if (open) v.insert(closure_point(e)); else v.insert(point(e));
  }
  if (open) v.insert(point(x+y));
}

/* @verifies PPL-SPEC-001327 */
bool closed_rectangle(Representation rep, bool equality_prefix) {
  const dimension_type dim = equality_prefix ? 3 : 2;
  Variable x(0), y(1), z(2);
  Constraint_System expected_h(rep); Generator_System expected_v(rep);
  box_answer(expected_h, expected_v, dim, false);
  Constraint_System input_h(expected_h);
  // Distinct redundant rows touch the same vertex: equal saturation sets
  // survive syntactic row deduplication. Box facets have equal-cardinality,
  // incomparable saturation sets; the vertex-touching rows are strict cases.
  input_h.insert(x+y >= 0); input_h.insert(x+2*y >= 0);
  input_h.insert(x >= 0); input_h.insert(x <= 7);
  if (equality_prefix) {
    input_h.insert(z >= 0); input_h.insert(-z >= 0);
    input_h.insert(2*z == 0); input_h.insert(x+z >= 0);
  }
  C_Polyhedron from_h(std::move(input_h));
  if (!same_rows(from_h.minimized_generators(), expected_v) || !from_h.OK())
    return false;
  Generator_System input_v(expected_v);
  // Distinct points in the relative interior of one edge share saturation
  // sets, and are redundant to its endpoints; one interior point is redundant.
  input_v.insert(point(x)); input_v.insert(point(x, 2));
  input_v.insert(point(x+y)); input_v.insert(point());
  C_Polyhedron from_v(std::move(input_v));
  return same_rows(from_v.minimized_constraints(), expected_h) && from_v.OK();
}

/* @verifies PPL-SPEC-001327 */
bool open_generator_answer(const Generator_System& actual,
                           const Constraint_System& facets,
                           const Generator_System& expected) {
  Generator_System closures; closures.set_space_dimension(2);
  Generator_System wanted; wanted.set_space_dimension(2);
  unsigned points = 0;
  for (const auto& g : expected) if (g.is_closure_point()) wanted.insert(g);
  for (const auto& g : actual) {
    if (g.is_closure_point()) closures.insert(g);
    else if (g.is_point()) {
      ++points;
      for (const auto& f : facets) {
        Coefficient value = f.inhomogeneous_term()*g.divisor();
        for (dimension_type i = 0; i != 2; ++i)
          value += f.coefficient(Variable(i))*g.coefficient(Variable(i));
        if (value <= 0) return false;
      }
    } else return false;
  }
  return points != 0 && same_rows(closures, wanted);
}

/* @verifies PPL-SPEC-001327 */
bool open_rectangle(Representation rep) {
  Variable x(0), y(1);
  Constraint_System expected_h(rep); Generator_System expected_v(rep);
  box_answer(expected_h, expected_v, 2, true);
  Constraint_System input_h(expected_h);
  input_h.insert(x+y > 0); input_h.insert(x+2*y > 0); input_h.insert(x < 7);
  NNC_Polyhedron from_h(std::move(input_h));
  if (!open_generator_answer(from_h.minimized_generators(), expected_h, expected_v)
      || !from_h.OK()) return false;
  Generator_System input_v(expected_v);
  input_v.insert(point(x+2*y)); input_v.insert(point(x+y));
  NNC_Polyhedron from_v(std::move(input_v));
  return same_rows(from_v.minimized_constraints(), expected_h) && from_v.OK();
}

/* @verifies PPL-SPEC-001327 */
bool closed_cross_polytope(Representation rep) {
  const dimension_type dim = 4;
  Constraint_System h(rep); Generator_System v(rep);
  h.set_space_dimension(dim); v.set_space_dimension(dim);
  for (unsigned mask = 0; mask != (1U<<dim); ++mask) {
    Linear_Expression normal(0);
    for (dimension_type i=0; i!=dim; ++i)
      normal += ((mask & (1U<<i)) ? 1 : -1)*Variable(i);
    h.insert(normal <= 1);
  }
  for (dimension_type i=0; i!=dim; ++i) {
    v.insert(point(Variable(i))); v.insert(point(-Variable(i)));
  }
  Constraint_System ih(h); C_Polyhedron from_h(std::move(ih));
  if (!same_rows(from_h.minimized_generators(), v)) return false;
  Generator_System iv(v); iv.insert(point());
  C_Polyhedron from_v(std::move(iv));
  return same_rows(from_v.minimized_constraints(), h) && from_h.OK() && from_v.OK();
}


/*!
  \brief Check closed rectangles dense and sparse.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
closed_rectangles_dense_and_sparse() {
  for (Representation rep : {DENSE, SPARSE})
    if (!closed_rectangle(rep, false)) return false;
  return true;
}

/*!
  \brief Check equality prefixes dense and sparse.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
equality_prefixes_dense_and_sparse() {
  for (Representation rep : {DENSE, SPARSE})
    if (!closed_rectangle(rep, true)) return false;
  return true;
}

/*!
  \brief Check nnc rectangles dense and sparse.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
nnc_rectangles_dense_and_sparse() {
  for (Representation rep : {DENSE, SPARSE})
    if (!open_rectangle(rep)) return false;
  return true;
}

/*!
  \brief Check equal cardinality cross polytopes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
equal_cardinality_cross_polytopes() {
  for (Representation rep : {DENSE, SPARSE})
    if (!closed_cross_polytope(rep)) return false;
  return true;
}

/*!
  @verifies PPL-SPEC-001724
*/
bool
incomparable_equal_cardinality_rows_are_retained() {
  for (Representation rep : {DENSE, SPARSE}) {
    if (!Polyhedron_Status_Test_Access::relation_rows(
          {3, 5, 6, 3, 5}, {3, 5, 6}, rep)) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001724
*/
bool
strict_chains_duplicates_and_descending_deletion_stay_aligned() {
  std::vector<unsigned> masks{15, 1, 3, 5, 1, 2, 6, 15, 4, 7, 8, 12};
  for (Representation rep : {DENSE, SPARSE}) {
    // Rotate original positions so marked rows and live swap-last rows
    // cross repeatedly. The literal minimal bitsets stay the same.
    for (unsigned rotation = 0; rotation != masks.size(); ++rotation) {
      if (!Polyhedron_Status_Test_Access::relation_rows(
            masks, {1, 2, 4, 8}, rep)) return false;
      std::rotate(masks.begin(), masks.begin() + 1, masks.end());
    }
  }
  return true;
}

/*!
  \brief Check three dimensional strict face chains.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
three_dimensional_strict_face_chains() {
  const Variable x(0), y(1), z(2);
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint_System h(rep);
    Generator_System v(rep);
    for (dimension_type i = 0; i != 3; ++i) {
      h.insert(Variable(i) >= 0);
      h.insert(Variable(i) <= 2);
    }
    for (unsigned mask = 0; mask != 8; ++mask) {
      Linear_Expression p(0);
      for (dimension_type i = 0; i != 3; ++i)
        if (mask & (1U << i)) p += 2 * Variable(i);
      v.insert(point(p));
    }
    Constraint_System redundant(h);
    redundant.insert(x + y >= 0); // Edge.
    redundant.insert(x + y + z >= 0); // Vertex, strictly below that edge.
    redundant.insert(x + 2*y + z >= 0); // Same vertex, distinct coefficients.
    C_Polyhedron from_h(redundant);
    if (!same_rows(from_h.minimized_generators(), v)) return false;
    Generator_System redundant_v(v);
    redundant_v.insert(point(x)); // Edge.
    redundant_v.insert(point(x + y)); // Face, covered by the edge endpoints.
    redundant_v.insert(point(x + y + z)); // Interior.
    C_Polyhedron from_v(redundant_v);
    if (!same_rows(from_v.minimized_constraints(), h)
        || !from_h.OK(true) || !from_v.OK(true)) return false;
  }
  return true;
}

// These strict-redundancy fixtures survive the preceding saturation rule.
// In four dimensions that rule requires four saturators. Redundant rows have
// four, while their irredundant strict witnesses have five.
/*!
  \brief Check strict groups survive the saturation rule in both directions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
strict_groups_survive_the_saturation_rule_in_both_directions() {
  const Variable x(0), y(1), z(2), t(3);
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint_System bipyramid_h(rep);
    Generator_System bipyramid_v(rep);
    for (dimension_type i = 0; i != 3; ++i) {
      for (int a : {-1, 1}) for (int b : {-1, 1})
        bipyramid_h.insert(a*Variable(i) + b*t <= 1);
    }
    for (int a : {-1, 1}) for (int b : {-1, 1}) for (int c : {-1, 1})
      bipyramid_v.insert(point(a*x + b*y + c*z));
    bipyramid_v.insert(point(t));
    bipyramid_v.insert(point(-t));
    Constraint_System input_h(bipyramid_h);
    input_h.insert(x <= 1);
    input_h.insert(2*x + t <= 2); // Same four vertices, distinct coefficients.
    C_Polyhedron from_h(input_h);
    if (!same_rows(from_h.minimized_generators(), bipyramid_v)
        || !same_rows(from_h.minimized_constraints(), bipyramid_h)
        || !from_h.OK(true)) return false;

    Constraint_System product_h(rep);
    Generator_System product_v(rep);
    for (int a : {-1, 1}) for (int b : {-1, 1}) for (int c : {-1, 1})
      product_h.insert(a*x + b*y + c*z <= 1);
    product_h.insert(t >= -1);
    product_h.insert(t <= 1);
    for (dimension_type i = 0; i != 3; ++i)
      for (int a : {-1, 1}) for (int b : {-1, 1})
        product_v.insert(point(a*Variable(i) + b*t));
    Generator_System input_v(product_v);
    input_v.insert(point(x));
    input_v.insert(point(2*x + t, 2)); // Same four facets, distinct points.
    C_Polyhedron from_v(input_v);
    if (!same_rows(from_v.minimized_constraints(), product_h)
        || !same_rows(from_v.minimized_generators(), product_v)
        || !from_v.OK(true)) return false;
  }
  return true;
}

/*!
  \brief Check transitive strict groups keep a retained witness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001327
*/
bool
transitive_strict_groups_keep_a_retained_witness() {
  const Variable x(0), y(1), z(2), u(3), v(4);
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint_System h(rep);
    h.insert(z >= 0);
    h.insert(x - z >= 0);
    h.insert(y - z >= 0);
    h.insert(x - y + 2*z <= 2);
    h.insert(x + y + 2*z <= 4);
    h.insert(y - x + 2*z <= 2);
    h.insert(u >= -1); h.insert(u <= 1);
    h.insert(v >= -1); h.insert(v <= 1);
    Generator_System expected(rep);
    const Linear_Expression pyramid[]
      = {0*x, 2*x, 3*x+y, x+3*y, 2*y, x+y+z};
    for (const auto& p : pyramid)
      for (int a : {-1, 1}) for (int b : {-1, 1})
        expected.insert(point(p + a*u + b*v));
    Generator_System input(expected);
    // The inserted points have five, six and six saturated facets. The
    // literal apex corners above have seven. All survive min-saturators=5.
    // A six-facet row is dominated before the five-facet row is visited,
    // so only retained seven-facet witnesses are searched.
    input.insert(point(x+y+z));
    input.insert(point(x+y+z+u));
    input.insert(point(2*x+2*y+2*z+2*u+v, 2));
    C_Polyhedron from_v(input);
    if (!same_rows(from_v.minimized_constraints(), h)
        || !same_rows(from_v.minimized_generators(), expected)
        || !from_v.OK(true)) return false;
    C_Polyhedron from_h(h);
    if (!same_rows(from_h.minimized_generators(), expected)
        || !from_h.OK(true)) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001724
*/
bool
all_rows_pruned_before_group_planning() {
  for (Representation rep : {DENSE, SPARSE})
    if (!Polyhedron_Status_Test_Access::relation_rows({31, 31, 31}, {}, rep))
      return false;
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(closed_rectangles_dense_and_sparse);
  DO_TEST(equality_prefixes_dense_and_sparse);
  DO_TEST(nnc_rectangles_dense_and_sparse);
  DO_TEST(equal_cardinality_cross_polytopes);
  DO_TEST(incomparable_equal_cardinality_rows_are_retained);
  DO_TEST(strict_chains_duplicates_and_descending_deletion_stay_aligned);
  DO_TEST(three_dimensional_strict_face_chains);
  DO_TEST(strict_groups_survive_the_saturation_rule_in_both_directions);
  DO_TEST(transitive_strict_groups_keep_a_retained_witness);
  DO_TEST(all_rows_pruned_before_group_planning);
END_MAIN

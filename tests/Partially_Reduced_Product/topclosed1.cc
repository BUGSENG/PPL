/* Test Product<>::is_topologically_closed().
   Copyright (C) 2001-2010 Roberto Bagnara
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
#include <array>

using namespace Parma_Polyhedra_Library::IO_Operators;
#include "partially_reduced_product_test.hh"

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// is_topologically_closed() where the NNC Polyhedron is topologically
// open.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
componentwise_closedness_keeps_open_polyhedron_status() {
  Variable A(0);

  Product prp(3);
  prp.refine_with_constraint(A < 3);
  prp.refine_with_congruence((A %= 0) / 3);

  bool ok = !prp.is_topologically_closed();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// is_topologically_closed() where the Polyhedron is topologically
// closed.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
closed_polyhedron_component_gives_closed_product() {
  Variable A(0);

  Product prp(3);
  prp.refine_with_constraint(A <= 3);
  prp.refine_with_congruence((A %= 0) / 3);

  bool ok = prp.is_topologically_closed();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// is_topologically_closed() where the Polyhedron is topologically
// open and the intersection is closed.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
componentwise_closedness_can_miss_closed_intersection() {
  Variable A(0);

  Product prp(3);
  prp.refine_with_congruence((A %= 0) / 4);
  prp.refine_with_constraint(A < 3);

  bool ok = !prp.is_topologically_closed();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// These are existing open rational interval and numerical domain types.
// Both component orders matter: Grid alone is always topologically closed.
/*!
  @verifies PPL-SPEC-001465
*/
typedef Box<Test::rt_r_oc> Open_Box;
/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<NNC_Polyhedron, Open_Box>::Smash_Product
  Poly_Box_Smash;
/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<Open_Box, NNC_Polyhedron>::Smash_Product
  Box_Poly_Smash;
/*!
  @verifies PPL-SPEC-001444
  @verifies PPL-SPEC-001465
*/
typedef Domain_Product<NNC_Polyhedron, Open_Box>::Constraints_Product
  Poly_Box_Constraints;
/*!
  @verifies PPL-SPEC-001444
  @verifies PPL-SPEC-001465
*/
typedef Domain_Product<Open_Box, NNC_Polyhedron>::Constraints_Product
  Box_Poly_Constraints;

/*!
  @verifies PPL-SPEC-001444
*/
template <typename P, bool Box_First, bool Share_Constraints>
bool
closedness_component_matrix() {
  const Variable A(0);
  const Variable B(1);
  const std::array<int, 3> translations = {{-2, 0, 3}};
  for (const int translation : translations) {
    for (int h = 1; h <= 3; ++h) {
      for (unsigned c = 0; c != 5; ++c) {
        // The mixed-facet Constraints history is tested separately below
        // with explicit intersection and invariant checks.
        if (Share_Constraints && c == 3)
          continue;
        P value(2);
        const Linear_Expression u = A - translation;
        const Linear_Expression v = B + translation;
        switch (c) {
        case 1:
          // An open diagonal halfspace has no finite coordinate bounds.
          value.refine_with_constraint(u + v < 4*h);
          break;
        case 2:
          value.refine_with_constraint(u > 0);
          value.refine_with_constraint(v > 0);
          break;
        case 3:
          // The closed triangle has vertices (h,3h), (3h,h),
          // and (7h/3,7h/3).  The initial positive bounds are redundant
          // in the polyhedron, but remain open in its box approximation.
          value.refine_with_constraint(u > 0);
          value.refine_with_constraint(v > 0);
          value.refine_with_constraint(u + v >= 4*h);
          value.refine_with_constraint(u + 2*v <= 7*h);
          value.refine_with_constraint(2*u + v <= 7*h);
          break;
        case 4:
          value.refine_with_constraint(u >= -h);
          value.refine_with_constraint(u <= h);
          value.refine_with_constraint(v >= -h);
          value.refine_with_constraint(v <= h);
          break;
        default:
          break;
        }
        const bool box_closed = c == 0 || c == 1 || c == 4;
        const bool poly_closed = c == 0 || c == 3 || c == 4;
        if (value.is_topologically_closed() != (box_closed && poly_closed)
            || value.is_topologically_closed() != (box_closed && poly_closed)
            || value.domain1().is_topologically_closed()
               != (Box_First ? box_closed : poly_closed)
            || value.domain2().is_topologically_closed()
               != (Box_First ? poly_closed : box_closed)
            || !value.OK()) {
          nout << "component closedness row " << c << ", translation "
               << translation << ", scale " << h << " failed\n";
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001444
  @verifies PPL-SPEC-001461
*/
template <typename P>
bool
closedness_mutation_history() {
  const Variable A(0);
  for (int bound = -2; bound <= 2; ++bound) {
    P value(1);
    if (!value.is_topologically_closed())
      return false;
    value.refine_with_constraint(A < bound);
    if (value.is_topologically_closed())
      return false;
    P saved(value);
    value.topological_closure_assign();
    if (!value.is_topologically_closed() || saved.is_topologically_closed())
      return false;
    value.m_swap(saved);
    if (value.is_topologically_closed() || !saved.is_topologically_closed())
      return false;
    value = saved;
    value.add_space_dimensions_and_embed(1);
    if (!value.is_topologically_closed())
      return false;
    value.unconstrain(A);
    if (!value.is_topologically_closed() || !value.OK() || !saved.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
smash_closedness_covers_independent_open_box_and_polyhedron_components() {
  return closedness_component_matrix<Poly_Box_Smash, false, false>()
    && closedness_component_matrix<Box_Poly_Smash, true, false>();
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
constraints_closedness_matches_open_and_closed_literal_facets() {
  return closedness_component_matrix<Poly_Box_Constraints, false, true>()
    && closedness_component_matrix<Box_Poly_Constraints, true, true>();
}

/*!
  @verifies PPL-SPEC-001444
  @verifies PPL-SPEC-001461
*/
bool
smash_closedness_survives_closure_and_cached_value_transfers() {
  return closedness_mutation_history<Poly_Box_Smash>()
    && closedness_mutation_history<Box_Poly_Smash>();
}

/*!
  @verifies PPL-SPEC-001444
  @verifies PPL-SPEC-001461
*/
bool
constraints_closedness_survives_closure_and_cached_value_transfers() {
  return closedness_mutation_history<Poly_Box_Constraints>()
    && closedness_mutation_history<Box_Poly_Constraints>();
}

/*!
  @verifies PPL-SPEC-001465
*/
bool
literal_triangle_components(const Open_Box& box, const NNC_Polyhedron& poly,
                            const Open_Box& projection,
                            const NNC_Polyhedron& triangle) {
  // A box is convex. Containing the literal coordinate projection of the
  // triangle therefore contains its three vertices and their convex hull.
  return box.space_dimension() == 2 && poly.space_dimension() == 2
    && box.OK() && poly.OK() && box.contains(projection) && poly == triangle;
}

/*!
  @verifies PPL-SPEC-001465
*/
template <typename P, bool Box_First>
bool
check_nonfixedpoint_triangle(P& value, const Open_Box& projection,
                            const NNC_Polyhedron& triangle,
                            const char* stage) {
  const bool closed = value.is_topologically_closed();
  bool components;
  if constexpr (Box_First)
    components = literal_triangle_components(value.domain1(), value.domain2(),
                                             projection, triangle);
  else
    components = literal_triangle_components(value.domain2(), value.domain1(),
                                             projection, triangle);
  const bool invariant = value.OK();
  if (closed || !components || !invariant) {
    nout << stage << ": box-first=" << Box_First << " closed=" << closed
         << " components=" << components << " OK=" << invariant << '\n';
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001465
*/
template <typename P, bool Box_First>
bool
nonfixedpoint_constraint_sharing_histories() {
  const Variable A(0), B(1);
  const std::array<int, 3> translations = {{-2, 0, 3}};
  bool ok = true;
  for (const int t : translations) {
    for (int h = 1; h <= 3; ++h) {
      const Linear_Expression u = A - t;
      const Linear_Expression v = B + t;
      // The closed triangle has vertices (u,v)=(h,3h),(3h,h),
      // (7h/3,7h/3), so positivity is strictly redundant.
      NNC_Polyhedron triangle(2);
      triangle.refine_with_constraint(u + v >= 4*h);
      triangle.refine_with_constraint(u + 2*v <= 7*h);
      triangle.refine_with_constraint(2*u + v <= 7*h);
      Open_Box projection(2);
      projection.refine_with_constraint(u >= h);
      projection.refine_with_constraint(u <= 3*h);
      projection.refine_with_constraint(v >= h);
      projection.refine_with_constraint(v <= 3*h);
      P value(2);
      value.refine_with_constraint(u > 0);
      value.refine_with_constraint(v > 0);
      value.refine_with_constraint(u + v >= 4*h);
      value.refine_with_constraint(u + 2*v <= 7*h);
      value.refine_with_constraint(2*u + v <= 7*h);
      ok = check_nonfixedpoint_triangle<P, Box_First>
        (value, projection, triangle, "initial reduction") && ok;
      P saved(value);
      ok = check_nonfixedpoint_triangle<P, Box_First>
        (saved, projection, triangle, "copy") && ok;
      // This redundant public constraint clears the reduction cache.
      // A second sharing pass may tighten the Box without changing the
      // represented triangle or invalidating either component.
      value.refine_with_constraint(u >= -h);
      ok = check_nonfixedpoint_triangle<P, Box_First>
        (value, projection, triangle, "redundant refinement") && ok;
      value.m_swap(saved);
      ok = check_nonfixedpoint_triangle<P, Box_First>
        (value, projection, triangle, "swap") && ok;
      saved = value;
      ok = check_nonfixedpoint_triangle<P, Box_First>
        (saved, projection, triangle, "assignment") && ok;
    }
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001465
*/
bool
constraints_product_accepts_nonfixedpoint_polyhedron_box_sharing() {
  return nonfixedpoint_constraint_sharing_histories
    <Poly_Box_Constraints, false>();
}

/*!
  @verifies PPL-SPEC-001465
*/
bool
constraints_product_accepts_nonfixedpoint_box_polyhedron_sharing() {
  return nonfixedpoint_constraint_sharing_histories
    <Box_Poly_Constraints, true>();
}

// A diagnostic checker must reject structurally inconsistent components.
// Fault injection is confined to this derived test fixture; after injection
// only OK() and independent component observations are performed.
/*!
  @verifies PPL-SPEC-001465
*/
template <typename Base>
class Product_Dimension_Probe : public Base {
public:
  /*!
    @verifies PPL-SPEC-001465
  */
  Product_Dimension_Probe() : Base(1) {
    // This public operation runs on a valid pair and clears its reduced flag.
    this->refine_with_constraint(Variable(0) >= 0);
  }

  /*!
    @verifies PPL-SPEC-001465
  */
  bool rejects_component_dimension_mismatch() {
    this->d1.add_space_dimensions_and_embed(1);
    const bool components = this->d1.space_dimension() == 2
      && this->d2.space_dimension() == 1 && this->d1.OK() && this->d2.OK();
    const bool rejected = !this->OK();
    if (!components || !rejected)
      nout << "dimension fault: valid components=" << components
           << " rejected=" << rejected << '\n';
    return components && rejected;
  }
};

/*!
  @verifies PPL-SPEC-001465
*/
bool
product_invariant_rejects_individually_valid_components_of_different_dimensions() {
  Product_Dimension_Probe<Poly_Box_Constraints> poly_box;
  Product_Dimension_Probe<Box_Poly_Constraints> box_poly;
  const bool forward = poly_box.rejects_component_dimension_mismatch();
  const bool reverse = box_poly.rejects_component_dimension_mismatch();
  return forward && reverse;
}

} // namespace

BEGIN_MAIN
  DO_TEST(componentwise_closedness_keeps_open_polyhedron_status);
  DO_TEST(closed_polyhedron_component_gives_closed_product);
  DO_TEST(componentwise_closedness_can_miss_closed_intersection);
  DO_TEST(smash_closedness_covers_independent_open_box_and_polyhedron_components);
  DO_TEST(constraints_closedness_matches_open_and_closed_literal_facets);
  DO_TEST(smash_closedness_survives_closure_and_cached_value_transfers);
  DO_TEST(constraints_closedness_survives_closure_and_cached_value_transfers);
  DO_TEST(constraints_product_accepts_nonfixedpoint_polyhedron_box_sharing);
  DO_TEST(constraints_product_accepts_nonfixedpoint_box_polyhedron_sharing);
  DO_TEST(product_invariant_rejects_individually_valid_components_of_different_dimensions);
END_MAIN

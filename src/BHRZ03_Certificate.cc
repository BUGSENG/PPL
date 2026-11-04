/* BHRZ03_Certificate class implementation (non-inline member functions).
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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

#include "ppl-config.h"
#include "BHRZ03_Certificate_defs.hh"
#include "Polyhedron_defs.hh"
#include "assertions.hh"
#include <iostream>

namespace PPL = Parma_Polyhedra_Library;

PPL::BHRZ03_Certificate::BHRZ03_Certificate(const Polyhedron& ph)
  : affine_dim(0), lin_space_dim(0), num_constraints(0), num_points(0),
    num_rays_null_coord(ph.space_dimension(), dimension_type{0}) {
  // NNC statistics use the strongly minimized visible descriptions,
  // including points and unmatched closure points. See the compatibility
  // argument in the user's manual (doc/definitions.dox,
  // NNC_Widening_Certificates).

  // The computation of the certificate requires both the
  // constraint and the generator systems in minimal form.
  (void) ph.minimize();
  // It is assumed that `ph' is not an empty polyhedron.
  PPL_ASSERT(!ph.marked_empty());

  // The dimension of the polyhedron is obtained by subtracting
  // the number of equalities from the space dimension.
  // When counting constraints, for a correct reasoning, we have
  // to disregard the low-level constraints (i.e., the positivity
  // constraint and epsilon bounds).
  const dimension_type space_dim = ph.space_dimension();
  affine_dim = space_dim;
  PPL_ASSERT(num_constraints == 0);
  const Constraint_System& cs = ph.minimized_constraints();
  for (const Constraint& current_constraint : std::as_const(cs)) {
    ++num_constraints;
    if (current_constraint.is_equality()) {
      --affine_dim;
    }
  }

  PPL_ASSERT(lin_space_dim == 0);
  PPL_ASSERT(num_points == 0);
  const Generator_System& gs = ph.minimized_generators();
  for (const Generator& current_generator : std::as_const(gs)) {
    switch (current_generator.type()) {
    case Generator::POINT: // Fall through.
    case Generator::CLOSURE_POINT:
      ++num_points;
      break;
    case Generator::RAY:
      // For each i such that 0 <= j < space_dim,
      // `num_rays_null_coord[j]' will be the number of rays
      // having exactly `j' coordinates equal to 0.
      ++num_rays_null_coord[current_generator.expression().num_zeroes(dimension_type{1}, space_dim + 1)];
      break;
    case Generator::LINE:
      // Since the generator systems is minimized, the dimension of
      // the lineality space is equal to the number of lines.
      ++lin_space_dim;
      break;
    }
  }
  PPL_ASSERT(OK());

  // Strong generator minimization may invalidate constraints. Restore
  // ordinary dual minimality for subsequent widening operations. This does
  // no conversion when both descriptions are already coherent.
  if (!ph.is_necessarily_closed()) {
    (void) ph.minimize();
  }
}

int
PPL::BHRZ03_Certificate::compare(const BHRZ03_Certificate& y) const {
  // Compare the certificate components in their significance order, including
  // the ray histogram's priority for directions with more nonzero coordinates.
  PPL_ASSERT(OK() && y.OK());
  if (affine_dim != y.affine_dim) {
    return (affine_dim > y.affine_dim) ? 1 : -1;
  }
  if (lin_space_dim != y.lin_space_dim) {
    return (lin_space_dim > y.lin_space_dim) ? 1 : -1;
  }
  if (num_constraints != y.num_constraints) {
    return (num_constraints > y.num_constraints) ? 1 : -1;
  }
  if (num_points != y.num_points) {
    return (num_points > y.num_points) ? 1 : -1;
  }
  const dimension_type space_dim = num_rays_null_coord.size();
  PPL_ASSERT(num_rays_null_coord.size() == y.num_rays_null_coord.size());
  // Note: iterating upwards, because we have to check first
  // the number of rays having more NON-zero coordinates.
  for (dimension_type i = 0; i < space_dim; ++i) {
    if (num_rays_null_coord[i] != y.num_rays_null_coord[i]) {
      return (num_rays_null_coord[i] > y.num_rays_null_coord[i]) ? 1 : -1;
    }
  }
  // All components are equal.
  return 0;
}

int
PPL::BHRZ03_Certificate::compare(const Polyhedron& ph) const {
  PPL_ASSERT(ph.space_dimension() == num_rays_null_coord.size());

  // NNC statistics use the strongly minimized visible descriptions,
  // including points and unmatched closure points. See the compatibility
  // argument in the user's manual (doc/definitions.dox,
  // NNC_Widening_Certificates).

  // The computation of the certificate requires both the
  // constraint and the generator systems in minimal form.
  (void) ph.minimize();
  // It is assumed that `ph' is a polyhedron containing the
  // polyhedron described by `*this': hence, it cannot be empty.
  PPL_ASSERT(!ph.marked_empty());

  // The dimension of the polyhedron is obtained by subtracting
  // the number of equalities from the space dimension.
  // When counting constraints, for a correct reasoning, we have
  // to disregard the low-level constraints (i.e., the positivity
  // constraint and epsilon bounds).
  const dimension_type space_dim = ph.space_dimension();
  dimension_type ph_affine_dim = space_dim;
  dimension_type ph_num_constraints = 0;
  const Constraint_System& cs = ph.minimized_constraints();
  for (const Constraint& current_constraint : std::as_const(cs)) {
    ++ph_num_constraints;
    if (current_constraint.is_equality()) {
      --ph_affine_dim;
    }
  }
  // Strong constraint minimization may invalidate generators. Restore
  // ordinary dual minimality for subsequent widening operations. This does
  // no conversion when both descriptions are already coherent.
  if (!ph.is_necessarily_closed()) {
    (void) ph.minimize();
  }
  // If the dimension of `ph' is increasing, the chain is stabilizing.
  if (ph_affine_dim > affine_dim) {
    return 1;
  }
  // At this point the two polyhedra must have the same dimension.
  PPL_ASSERT(ph_affine_dim == affine_dim);

  // Speculative optimization: in order to better exploit the incrementality
  // of the comparison, we do not compute information about rays here,
  // hoping that the other components will be enough.
  dimension_type ph_lin_space_dim = 0;
  dimension_type ph_num_points = 0;
  const Generator_System& gs = ph.minimized_generators();
  for (const Generator& current_generator : std::as_const(gs)) {
    switch (current_generator.type()) {
    case Generator::POINT: // Fall through.
    case Generator::CLOSURE_POINT:
      ++ph_num_points;
      break;
    case Generator::RAY:
      break;
    case Generator::LINE:
      // Since the generator systems is minimized, the dimension of
      // the lineality space is equal to the number of lines.
      ++ph_lin_space_dim;
      break;
    }
  }
  // Strong generator minimization may invalidate constraints. Restore
  // ordinary dual minimality for subsequent widening operations. This does
  // no conversion when both descriptions are already coherent.
  if (!ph.is_necessarily_closed()) {
    (void) ph.minimize();
  }
  // If the dimension of the lineality space is increasing,
  // then the chain is stabilizing.
  if (ph_lin_space_dim > lin_space_dim) {
    return 1;
  }
  // At this point the lineality space of the two polyhedra must have
  // the same dimension.
  PPL_ASSERT(ph_lin_space_dim == lin_space_dim);

  // If the number of constraints of `ph' is decreasing, then the chain
  // is stabilizing. If it is increasing, the chain is not stabilizing.
  // If they are equal, further investigation is needed.
  if (ph_num_constraints != num_constraints) {
    return (ph_num_constraints < num_constraints) ? 1 : -1;
  }
  // If the number of points of `ph' is decreasing, then the chain
  // is stabilizing. If it is increasing, the chain is not stabilizing.
  // If they are equal, further investigation is needed.
  if (ph_num_points != num_points) {
    return (ph_num_points < num_points) ? 1 : -1;
  }
  // The speculative optimization was not worth:
  // compute information about rays.
  std::vector<dimension_type> ph_num_rays_null_coord(ph.space_dim, dimension_type{0});
  for (const Generator& current_generator : std::as_const(gs)) {
    if (current_generator.is_ray()) {
      ++ph_num_rays_null_coord[current_generator.expression().num_zeroes(dimension_type{1}, space_dim + 1)];
    }
  }
  // Compare (lexicographically) the two vectors:
  // if ph_num_rays_null_coord < num_rays_null_coord the chain is stabilizing.
  for (dimension_type i = 0; i < space_dim; ++i) {
    if (ph_num_rays_null_coord[i] != num_rays_null_coord[i]) {
      return (ph_num_rays_null_coord[i] < num_rays_null_coord[i]) ? 1 : -1;
    }
  }
  // All components are equal.
  return 0;
}

bool
PPL::BHRZ03_Certificate::OK() const {
// Check that the certificate dimension and component counts form a
// consistent signature before the certificate is used in comparisons.
#ifndef NDEBUG
  using std::endl;
  using std::cerr;
#endif

  // The dimension of the vector space.
  const dimension_type space_dim = num_rays_null_coord.size();

  if (affine_dim > space_dim) {
#ifndef NDEBUG
    cerr << "In the BHRZ03 certificate about a non-empty polyhedron:"
         << endl
         << "the affine dimension is greater than the space dimension!"
         << endl;
#endif
    return false;
  }

  if (lin_space_dim > affine_dim) {
#ifndef NDEBUG
    cerr << "In the BHRZ03 certificate about a non-empty polyhedron:"
         << endl
         << "the lineality space dimension is greater than "
         << "the affine dimension!"
         << endl;
#endif
    return false;
  }

  if (num_constraints < (space_dim - affine_dim)) {
#ifndef NDEBUG
    cerr << "In the BHRZ03 certificate about a non-empty polyhedron:"
         << endl
         << "in a vector space of dimension `n',"
         << "any polyhedron of affine dimension `k'" << endl
         << "should have `n-k' non-redundant constraints at least."
         << endl
         << "Here space_dim = " << space_dim << ", "
         << "affine_dim = " << affine_dim << ", "
         << "but num_constraints = " << num_constraints << "!"
         << endl;
#endif
    return false;
  }

  if (num_points == 0) {
#ifndef NDEBUG
    cerr << "In the BHRZ03 certificate about a non-empty polyhedron:"
         << endl
         << "the generator system has no points!"
         << endl;
#endif
    return false;
  }

  if (lin_space_dim == space_dim) {
    // This was a universe polyhedron.
    if (num_constraints > 0) {
#ifndef NDEBUG
      cerr << "In the BHRZ03 certificate about a non-empty polyhedron:"
           << endl
           << "a universe polyhedron has non-redundant constraints!"
           << endl;
#endif
      return false;
    }

    if (num_points != 1) {
#ifndef NDEBUG
      cerr << "In the BHRZ03 certificate about a non-empty polyhedron:"
           << endl
           << "a universe polyhedron has more than one non-redundant point!"
           << endl;
#endif
      return false;
    }
  }

  // All tests passed.
  return true;
}

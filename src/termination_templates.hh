/* Utilities for termination analysis: template functions.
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

#ifndef PPL_TERMINATION_TEMPLATES_HH
#define PPL_TERMINATION_TEMPLATES_HH 1

#include "globals_defs.hh"
#include "Variable_defs.hh"
#include "Generator_defs.hh"
#include "Constraint_System_defs.hh"
#include "C_Polyhedron_defs.hh"
#include "NNC_Polyhedron_defs.hh"

#include <stdexcept>
#include <vector>

#define PRINT_DEBUG_INFO 0

#if PRINT_DEBUG_INFO
#include <iostream>
#endif

namespace Parma_Polyhedra_Library {

namespace Implementation {

namespace Termination {

#if PRINT_DEBUG_INFO
static PPL_TLS dimension_type output_function_MS_n;
static PPL_TLS dimension_type output_function_MS_m;

/* Encodes which object are we printing:

   0 means input constraint system;
   1 means first output constraint system;
   2 means second output constraint system;
   3 means only output constraint system
     (i.e., when first and second are the same);
   4 means mu space.
*/
static PPL_TLS int output_function_MS_which = -1;

/*
  Debugging output function.  See the documentation of
  fill_constraint_systems_MS() for the allocation of variable indices.
*/
inline void
output_function_MS(std::ostream& s, const Variable v) {
  dimension_type id = v.id();
  switch (output_function_MS_which) {
  case 0:
    if (id < output_function_MS_n) {
      s << "x'" << id + 1;
    }
    else if (id < 2*output_function_MS_n) {
      s << "x" << id - output_function_MS_n + 1;
    }
    else {
      s << "WHAT?";
    }
    break;
  case 1:
    if (id < output_function_MS_n) {
      s << "mu" << id + 1;
    }
    else if (id == output_function_MS_n) {
      s << "WHAT?";
    }
    else if (id <= output_function_MS_n + output_function_MS_m) {
      s << "y" << id - output_function_MS_n;
    }
    else {
      s << "WHAT?";
    }
    break;
  case 2:
  case 4:
    if (id < output_function_MS_n) {
      s << "mu" << id + 1;
    }
    else if (id == output_function_MS_n) {
      s << "mu0";
    }
    else if (output_function_MS_which == 2
             && id <= output_function_MS_n + output_function_MS_m + 2) {
      s << "z" << id - output_function_MS_n;
    }
    else {
      s << "WHAT?";
    }
    break;
  case 3:
    if (id < output_function_MS_n) {
      s << "mu" << id + 1;
    }
    else if (id == output_function_MS_n) {
      s << "mu0";
    }
    else if (id <= output_function_MS_n + output_function_MS_m) {
      s << "y" << id - output_function_MS_n;
    }
    else if (id <= output_function_MS_n + 2*output_function_MS_m + 2) {
      s << "z" << id - (output_function_MS_n + output_function_MS_m);
    }
    else {
      s << "WHAT?";
    }
    break;
  default:
    abort();
    break;
  }
}

static PPL_TLS dimension_type output_function_PR_s;
static PPL_TLS dimension_type output_function_PR_r;

/*
  Debugging output function.  See the documentation of
  fill_constraint_system_PR() for the allocation of variable indices.
*/
inline void
output_function_PR(std::ostream& s, const Variable v) {
  dimension_type id = v.id();
  if (id < output_function_PR_s) {
    s << "u3_" << id + 1;
  }
  else if (id < output_function_PR_s + output_function_PR_r) {
    s << "u2_" << id - output_function_PR_s + 1;
  }
  else if (id < output_function_PR_s + 2*output_function_PR_r) {
    s << "u1_" << id - (output_function_PR_s + output_function_PR_r) + 1;
  }
  else {
    s << "WHAT?";
  }
}
#endif

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Builds a non-strict inequality relaxation in a separate empty output
  system.

  Replaces each equality by opposing inequalities and relaxes each strict
  inequality to a non-strict one. The input is preserved. The insertion
  paths require an initially empty output; this helper does not first clear
  arbitrary old rows.
*/
#endif
void
assign_all_inequalities_approximation(const Constraint_System& cs_in,
                                      Constraint_System& cs_out);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    Certifies that every before-state tuple admits an after-state tuple.

    Each non-tautological row must involve exactly one after-state variable,
    and different rows must choose different variables. Such rows can be
    solved independently, including strict inequalities. Failure of this
    sufficient test does not prove infeasibility.

    @satisfies PPL-SPEC-001506
  */
#endif
inline bool
after_constraints_are_surjective_MS(const Constraint_System& cs,
                                     dimension_type n) {
  std::vector<bool> used(n, false);
  {
    Constraint_System::const_iterator i = cs.begin();
    Constraint_System::const_iterator end = cs.end();
    for ( ; i != end; ++i) {
      dimension_type pivot = n;
      {
        Constraint::expr_type::const_iterator j = i->expression().begin();
        Constraint::expr_type::const_iterator j_end = i->expression().end();
        for ( ; j != j_end; ++j) {
          const dimension_type v = j.variable().id();
          if (v >= n) {
            break;
          }
          if (*j == 0) {
            continue;
          }
          if (pivot != n) {
            return false;
          }
          pivot = v;
        }
      }
      if ((pivot == n) || used[pivot]) {
        return false;
      }
      used[pivot] = true;
    }
  }
  return true;
}

bool
strict_constraints_are_satisfiable(const Constraint_System& cs);

/*!
  @satisfies PPL-SPEC-001506 */
template <typename PSET>
inline void
assign_all_inequalities_approximation(const PSET& pset,
                                      Constraint_System& cs) {
  assign_all_inequalities_approximation(pset.minimized_constraints(), cs);
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Builds an all-inequality description of a closed polyhedron.

  Uses minimized input constraints and expands each equality into two
  opposite inequalities. Requires a separate empty output system; no strict
  relaxation is needed for a closed polyhedron.
*/
#endif
template <>
void
assign_all_inequalities_approximation(const C_Polyhedron& ph,
                                      Constraint_System& cs);


bool
termination_test_MS(const Constraint_System& cs);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Finds one normalized MS affine ranking from a closed transition
  description.

  Requires only non-strict inequalities and an even input dimension, with
  after-state coordinates preceding before-state coordinates. On true,
  assigns a point containing the slopes followed by the constant; the
  function is nonnegative and decreases by at least one. Leaves the witness
  unchanged on false.
*/
#endif
bool
one_affine_ranking_function_MS(const Constraint_System& cs,
                               Generator& mu);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Computes the normalized MS coefficient space for a closed transition.

  Returns the same result as the overload with an uncertified transition-
  nonemptiness argument.
*/
#endif
void
all_affine_ranking_functions_MS(const Constraint_System& cs,
                                C_Polyhedron& mu_space);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Intersects the unit-decrease and nonnegative MS coefficient spaces.

  Requires an even-dimensional system of non-strict inequalities. Projects
  out the Farkas multipliers and returns slopes followed by the constant. If
  transition nonemptiness is not certified, recognizes an inconsistent
  relation and returns universe for its vacuous obligations. The true
  nonemptiness flag must be justified by the caller.
*/
#endif
void
all_affine_ranking_functions_MS(const Constraint_System& cs,
                                C_Polyhedron& mu_space,
                                bool transition_is_nonempty);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Computes the separate decreasing and nonnegative MS coefficient spaces.

  Calls the overload without a certificate of transition nonemptiness. The
  two writable outputs must be distinct.
*/
#endif
void
all_affine_quasi_ranking_functions_MS(const Constraint_System& cs,
                                      C_Polyhedron& decreasing_mu_space,
                                      C_Polyhedron& bounded_mu_space);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Projects the separate MS obligations into distinct coefficient spaces.

  The decreasing space requires a decrease of at least one and leaves the
  constant free; the bounded space requires a nonnegative function value.
  Their intersection is the normalized ranking space. If nonemptiness is not
  certified, an empty relation gives universe in both outputs. Input
  coordinates and the true nonemptiness flag obey the ranking-space helper
  contract.
*/
#endif
void
all_affine_quasi_ranking_functions_MS(const Constraint_System& cs,
                                      C_Polyhedron& decreasing_mu_space,
                                      C_Polyhedron& bounded_mu_space,
                                      bool transition_is_nonempty);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Tests the PR multiplier certificate for aligned closed transition inputs.

  Requires non-strict inequalities with before and after dimensions n and
  2n. Tests feasibility of the multiplier equalities and a strictly negative
  bound by homogeneous scaling. False is inconclusive about termination.
*/
#endif
bool
termination_test_PR(const Constraint_System& cs_before,
                    const Constraint_System& cs_after);

bool
one_affine_ranking_function_PR(const Constraint_System& cs_before,
                               const Constraint_System& cs_after,
                               Generator& mu);

void
all_affine_ranking_functions_PR(const Constraint_System& cs_before,
                                const Constraint_System& cs_after,
                                NNC_Polyhedron& mu_space);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Tests the original PR multiplier certificate for one closed transition
  system.

  Requires an even-dimensional system of non-strict inequalities. Makes the
  homogeneous strict-decrease certificate feasible by scaling it to a
  decrease bound of at least one; this scaling does not impose unit decrease
  on all returned PR coefficient tuples.
*/
#endif
bool
termination_test_PR_original(const Constraint_System& cs);

bool
one_affine_ranking_function_PR_original(const Constraint_System& cs,
                                        Generator& mu);

void
all_affine_ranking_functions_PR_original(const Constraint_System& cs,
                                         NNC_Polyhedron& mu_space);

} // namespace Termination

} // namespace Implementation

/*!
  @satisfies PPL-SPEC-001506 */
template <typename PSET>
bool
Termination_Helpers
::assign_all_inequalities_approximation_preserving_emptiness
  (const PSET& pset_before, const PSET& pset_after, Constraint_System& cs) {
  const Constraint_System& before = pset_before.minimized_constraints();
  const Constraint_System& after = pset_after.minimized_constraints();
  const bool transition_is_nonempty = Implementation::Termination
    ::after_constraints_are_surjective_MS(after, pset_before.space_dimension());
  if (!transition_is_nonempty
      && (before.has_strict_inequalities() || after.has_strict_inequalities())) {
    // Relaxing the operands separately can turn an empty intersection
    // into a nonempty relation.  Keep strict constraints until feasibility
    // of their conjunction has been established.
    cs = before;
    cs.shift_space_dimensions(Variable(0), before.space_dimension());
    for (const Constraint& current_constraint : std::as_const(after)) {
      cs.insert(current_constraint);
    }
    if (!Implementation::Termination::strict_constraints_are_satisfiable(cs)) {
      const dimension_type dim = cs.space_dimension();
      cs.clear();
      cs.insert(Linear_Expression::zero() >= 1);
      cs.set_space_dimension(dim);
      return false;
    }
    else {
      Constraint_System exact_cs;
      swap(exact_cs, cs);
      Implementation::Termination
        ::assign_all_inequalities_approximation(exact_cs, cs);
    }
    return true;
  }
  Implementation::Termination
    ::assign_all_inequalities_approximation(before, cs);
  cs.shift_space_dimensions(Variable(0), cs.space_dimension());
  Constraint_System cs_after;
  Implementation::Termination
    ::assign_all_inequalities_approximation(after, cs_after);
  // The approximation contains no strict constraints, but a copied NNC
  // system may retain its epsilon column.  Match the destination topology
  // before recycling rows; only the redundant epsilon representation changes.
  cs_after.adjust_topology_and_space_dimension(cs.topology(),
                                              cs.space_dimension());
  // Both systems now have matching topology/dimensions and no pending rows.
  cs.insert(cs_after, Recycle_Input());
  return transition_is_nonempty;
}

/*!
  @satisfies PPL-SPEC-001506 */
template <typename PSET>
void
Termination_Helpers
::assign_all_inequalities_approximation(const PSET& pset_before,
                                        const PSET& pset_after,
                                        Constraint_System& cs) {
  Implementation::Termination
    ::assign_all_inequalities_approximation(pset_before, cs);
  cs.shift_space_dimensions(Variable(0), cs.space_dimension());
  Constraint_System cs_after;
  Implementation::Termination
    ::assign_all_inequalities_approximation(pset_after, cs_after);
  // The approximation contains no strict constraints, but a copied NNC
  // system may retain its epsilon column.  Match the destination topology
  // before recycling rows; only the redundant epsilon representation changes.
  cs_after.adjust_topology_and_space_dimension(cs.topology(),
                                              cs.space_dimension());
  // Both systems now have matching topology/dimensions and no pending rows.
  cs.insert(cs_after, Recycle_Input());
}

template <typename PSET>
bool
termination_test_MS(const PSET& pset) {
  // Convert the admitted transition description to the closed inequality
  // approximation consumed by the MS certificate construction. Success
  // proves the requested ranking property for that overapproximation.
  const dimension_type space_dim = pset.space_dimension();
  if ((space_dim % 2) != 0) {
    std::ostringstream s;
    s << "PPL::termination_test_MS(pset):\n"
         "pset.space_dimension() == " << space_dim
      << " is odd.";
    throw std::invalid_argument(s.str());
  }

  using namespace Implementation::Termination;
  Constraint_System cs;
  assign_all_inequalities_approximation(pset, cs);
  return termination_test_MS(cs);
}

template <typename PSET>
bool
termination_test_MS_2(const PSET& pset_before, const PSET& pset_after) {
  // Convert the admitted transition description to the closed inequality
  // approximation consumed by the MS certificate construction. Success
  // proves the requested ranking property for that overapproximation.
  const dimension_type before_space_dim = pset_before.space_dimension();
  const dimension_type after_space_dim = pset_after.space_dimension();
  if (after_space_dim != (2*before_space_dim)) {
    std::ostringstream s;
    s << "PPL::termination_test_MS_2(pset_before, pset_after):\n"
         "pset_before.space_dimension() == " << before_space_dim
      << ", pset_after.space_dimension() == " << after_space_dim
      << ";\nthe latter should be twice the former.";
    throw std::invalid_argument(s.str());
  }

  using namespace Implementation::Termination;
  Constraint_System cs;
  Termination_Helpers
    ::assign_all_inequalities_approximation(pset_before, pset_after, cs);
  return termination_test_MS(cs);
}

template <typename PSET>
bool
one_affine_ranking_function_MS(const PSET& pset, Generator& mu) {
  // Convert the admitted transition description to the closed inequality
  // approximation consumed by the MS certificate construction. Success
  // proves the requested ranking property for that overapproximation.
  const dimension_type space_dim = pset.space_dimension();
  if ((space_dim % 2) != 0) {
    std::ostringstream s;
    s << "PPL::one_affine_ranking_function_MS(pset, mu):\n"
         "pset.space_dimension() == " << space_dim
      << " is odd.";
    throw std::invalid_argument(s.str());
  }

  using namespace Implementation::Termination;
  Constraint_System cs;
  assign_all_inequalities_approximation(pset, cs);
  return one_affine_ranking_function_MS(cs, mu);
}

template <typename PSET>
bool
one_affine_ranking_function_MS_2(const PSET& pset_before,
                                 const PSET& pset_after,
                                 Generator& mu) {
  // Convert the admitted transition description to the closed inequality
  // approximation consumed by the MS certificate construction. Success
  // proves the requested ranking property for that overapproximation.
  const dimension_type before_space_dim = pset_before.space_dimension();
  const dimension_type after_space_dim = pset_after.space_dimension();
  if (after_space_dim != (2*before_space_dim)) {
    std::ostringstream s;
    s << "PPL::one_affine_ranking_function_MS_2(pset_before, pset_after, mu):\n"
         "pset_before.space_dimension() == " << before_space_dim
      << ", pset_after.space_dimension() == " << after_space_dim
      << ";\nthe latter should be twice the former.";
    throw std::invalid_argument(s.str());
  }

  using namespace Implementation::Termination;
  Constraint_System cs;
  Termination_Helpers
    ::assign_all_inequalities_approximation(pset_before, pset_after, cs);
  return one_affine_ranking_function_MS(cs, mu);
}

template <typename PSET>
void
all_affine_ranking_functions_MS(const PSET& pset, C_Polyhedron& mu_space) {
  // An empty transition relation imposes no ranking obligations.
  // Otherwise construct the MS coefficient space from the closed inequality
  // approximation of the transition description.
  const dimension_type space_dim = pset.space_dimension();
  if ((space_dim % 2) != 0) {
    std::ostringstream s;
    s << "PPL::all_affine_ranking_functions_MS(pset, mu_space):\n"
         "pset.space_dimension() == " << space_dim
      << " is odd.";
    throw std::invalid_argument(s.str());
  }

  if (pset.is_empty()) {
    mu_space = C_Polyhedron(1 + (space_dim/2), UNIVERSE);
    return;
  }

  using namespace Implementation::Termination;
  Constraint_System cs;
  assign_all_inequalities_approximation(pset, cs);
  all_affine_ranking_functions_MS(cs, mu_space, true);
}

template <typename PSET>
void
all_affine_ranking_functions_MS_2(const PSET& pset_before,
                                  const PSET& pset_after,
                                  C_Polyhedron& mu_space) {
  // Preserve the paired transition's emptiness information when forming
  // the inequality approximation, so an empty relation leaves all ranking
  // coefficients admissible.
  const dimension_type before_space_dim = pset_before.space_dimension();
  const dimension_type after_space_dim = pset_after.space_dimension();
  if (after_space_dim != (2*before_space_dim)) {
    std::ostringstream s;
    s << "PPL::all_affine_ranking_functions_MS_2"
      << "(pset_before, pset_after, mu_space):\n"
      << "pset_before.space_dimension() == " << before_space_dim
      << ", pset_after.space_dimension() == " << after_space_dim
      << ";\nthe latter should be twice the former.";
    throw std::invalid_argument(s.str());
  }

  if (pset_before.is_empty()) {
    mu_space = C_Polyhedron(1 + before_space_dim, UNIVERSE);
    return;
  }

  using namespace Implementation::Termination;
  Constraint_System cs;
  const bool transition_is_nonempty = Termination_Helpers
    ::assign_all_inequalities_approximation_preserving_emptiness
      (pset_before, pset_after, cs);
  all_affine_ranking_functions_MS(cs, mu_space, transition_is_nonempty);
}

template <typename PSET>
void
all_affine_quasi_ranking_functions_MS(const PSET& pset,
                                      C_Polyhedron& decreasing_mu_space,
                                      C_Polyhedron& bounded_mu_space) {
  // An empty transition relation imposes no ranking obligations.
  // Otherwise construct the MS coefficient space from the closed inequality
  // approximation of the transition description.
  const dimension_type space_dim = pset.space_dimension();
  if ((space_dim % 2) != 0) {
    std::ostringstream s;
    s << "PPL::all_affine_quasi_ranking_functions_MS"
      << "(pset, decr_space, bounded_space):\n"
      << "pset.space_dimension() == " << space_dim
      << " is odd.";
    throw std::invalid_argument(s.str());
  }

  if (pset.is_empty()) {
    decreasing_mu_space = C_Polyhedron(1 + (space_dim/2), UNIVERSE);
    bounded_mu_space = decreasing_mu_space;
    return;
  }

  using namespace Implementation::Termination;
  Constraint_System cs;
  assign_all_inequalities_approximation(pset, cs);
  all_affine_quasi_ranking_functions_MS(cs,
                                        decreasing_mu_space,
                                        bounded_mu_space,
                                        true);
}

template <typename PSET>
void
all_affine_quasi_ranking_functions_MS_2(const PSET& pset_before,
                                        const PSET& pset_after,
                                        C_Polyhedron& decreasing_mu_space,
                                        C_Polyhedron& bounded_mu_space) {
  // Preserve the paired transition's emptiness information when forming
  // the inequality approximation, so an empty relation leaves all ranking
  // coefficients admissible.
  const dimension_type before_space_dim = pset_before.space_dimension();
  const dimension_type after_space_dim = pset_after.space_dimension();
  if (after_space_dim != (2*before_space_dim)) {
    std::ostringstream s;
    s << "PPL::all_affine_quasi_ranking_functions_MS_2"
      << "(pset_before, pset_after, decr_space, bounded_space):\n"
      << "pset_before.space_dimension() == " << before_space_dim
      << ", pset_after.space_dimension() == " << after_space_dim
      << ";\nthe latter should be twice the former.";
    throw std::invalid_argument(s.str());
  }

  if (pset_before.is_empty()) {
    decreasing_mu_space = C_Polyhedron(1 + before_space_dim, UNIVERSE);
    bounded_mu_space = decreasing_mu_space;
    return;
  }

  using namespace Implementation::Termination;
  Constraint_System cs;
  const bool transition_is_nonempty = Termination_Helpers
    ::assign_all_inequalities_approximation_preserving_emptiness
      (pset_before, pset_after, cs);
  all_affine_quasi_ranking_functions_MS(cs,
                                        decreasing_mu_space,
                                        bounded_mu_space,
                                        transition_is_nonempty);
}

template <typename PSET>
bool
termination_test_PR_2(const PSET& pset_before, const PSET& pset_after) {
  // Use closed inequality approximations to obtain the PR multiplier
  // certificate. The paired form retains separate before and transition
  // descriptions; the single form uses the original combined formulation.
  const dimension_type before_space_dim = pset_before.space_dimension();
  const dimension_type after_space_dim = pset_after.space_dimension();
  if (after_space_dim != (2*before_space_dim)) {
    std::ostringstream s;
    s << "PPL::termination_test_PR_2(pset_before, pset_after):\n"
      << "pset_before.space_dimension() == " << before_space_dim
      << ", pset_after.space_dimension() == " << after_space_dim
      << ";\nthe latter should be twice the former.";
    throw std::invalid_argument(s.str());
  }

  using namespace Implementation::Termination;
  Constraint_System cs_before;
  Constraint_System cs_after;
  assign_all_inequalities_approximation(pset_before, cs_before);
  assign_all_inequalities_approximation(pset_after, cs_after);
  return termination_test_PR(cs_before, cs_after);
}

template <typename PSET>
bool
termination_test_PR(const PSET& pset) {
  // Use closed inequality approximations to obtain the PR multiplier
  // certificate. The paired form retains separate before and transition
  // descriptions; the single form uses the original combined formulation.
  const dimension_type space_dim = pset.space_dimension();
  if ((space_dim % 2) != 0) {
    std::ostringstream s;
    s << "PPL::termination_test_PR(pset):\n"
      << "pset.space_dimension() == " << space_dim
      << " is odd.";
    throw std::invalid_argument(s.str());
  }

  using namespace Implementation::Termination;
  Constraint_System cs;
  assign_all_inequalities_approximation(pset, cs);
  return termination_test_PR_original(cs);
}

template <typename PSET>
bool
one_affine_ranking_function_PR_2(const PSET& pset_before,
                                 const PSET& pset_after,
                                 Generator& mu) {
  // Use closed inequality approximations to obtain the PR multiplier
  // certificate. The paired form retains separate before and transition
  // descriptions; the single form uses the original combined formulation.
  const dimension_type before_space_dim = pset_before.space_dimension();
  const dimension_type after_space_dim = pset_after.space_dimension();
  if (after_space_dim != (2*before_space_dim)) {
    std::ostringstream s;
    s << "PPL::one_affine_ranking_function_PR_2"
      << "(pset_before, pset_after, mu):\n"
      << "pset_before.space_dimension() == " << before_space_dim
      << ", pset_after.space_dimension() == " << after_space_dim
      << ";\nthe latter should be twice the former.";
    throw std::invalid_argument(s.str());
  }

  using namespace Implementation::Termination;
  Constraint_System cs_before;
  Constraint_System cs_after;
  assign_all_inequalities_approximation(pset_before, cs_before);
  assign_all_inequalities_approximation(pset_after, cs_after);
  return one_affine_ranking_function_PR(cs_before, cs_after, mu);
}

template <typename PSET>
bool
one_affine_ranking_function_PR(const PSET& pset, Generator& mu) {
  // Use closed inequality approximations to obtain the PR multiplier
  // certificate. The paired form retains separate before and transition
  // descriptions; the single form uses the original combined formulation.
  const dimension_type space_dim = pset.space_dimension();
  if ((space_dim % 2) != 0) {
    std::ostringstream s;
    s << "PPL::one_affine_ranking_function_PR(pset, mu):\n"
      << "pset.space_dimension() == " << space_dim
      << " is odd.";
    throw std::invalid_argument(s.str());
  }

  using namespace Implementation::Termination;
  Constraint_System cs;
  assign_all_inequalities_approximation(pset, cs);
  return one_affine_ranking_function_PR_original(cs, mu);
}

template <typename PSET>
void
all_affine_ranking_functions_PR_2(const PSET& pset_before,
                                  const PSET& pset_after,
                                  NNC_Polyhedron& mu_space) {
  // An empty transition relation admits every affine coefficient tuple.
  // Otherwise build the PR coefficient space from the closed inequality
  // descriptions, keeping the additive constant unrestricted.
  const dimension_type before_space_dim = pset_before.space_dimension();
  const dimension_type after_space_dim = pset_after.space_dimension();
  if (after_space_dim != (2*before_space_dim)) {
    std::ostringstream s;
    s << "PPL::all_affine_ranking_functions_MS_2"
      << "(pset_before, pset_after, mu_space):\n"
      << "pset_before.space_dimension() == " << before_space_dim
      << ", pset_after.space_dimension() == " << after_space_dim
      << ";\nthe latter should be twice the former.";
    throw std::invalid_argument(s.str());
  }

  if (pset_before.is_empty()) {
    mu_space = NNC_Polyhedron(1 + before_space_dim);
    return;
  }

  using namespace Implementation::Termination;
  const Constraint_System& before = pset_before.minimized_constraints();
  const Constraint_System& after = pset_after.minimized_constraints();
  if (!Termination_Helpers::pair_constraints_are_satisfiable(before, after)) {
    mu_space = NNC_Polyhedron(1 + before_space_dim, UNIVERSE);
    return;
  }
  Constraint_System cs_before;
  Constraint_System cs_after;
  assign_all_inequalities_approximation(before, cs_before);
  assign_all_inequalities_approximation(after, cs_after);
  all_affine_ranking_functions_PR(cs_before, cs_after, mu_space);
}

template <typename PSET>
void
all_affine_ranking_functions_PR(const PSET& pset,
                                NNC_Polyhedron& mu_space) {
  // An empty transition relation admits every affine coefficient tuple.
  // Otherwise build the PR coefficient space from the closed inequality
  // descriptions, keeping the additive constant unrestricted.
  const dimension_type space_dim = pset.space_dimension();
  if ((space_dim % 2) != 0) {
    std::ostringstream s;
    s << "PPL::all_affine_ranking_functions_PR(pset, mu_space):\n"
      << "pset.space_dimension() == " << space_dim
      << " is odd.";
    throw std::invalid_argument(s.str());
  }

  if (pset.is_empty()) {
    mu_space = NNC_Polyhedron(1 + (space_dim/2));
    return;
  }

  using namespace Implementation::Termination;
  Constraint_System cs;
  assign_all_inequalities_approximation(pset, cs);
  all_affine_ranking_functions_PR_original(cs, mu_space);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_TERMINATION_TEMPLATES_HH)

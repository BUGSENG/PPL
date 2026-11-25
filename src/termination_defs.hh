/* Utilities for termination analysis: declarations.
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

#ifndef PPL_TERMINATION_DEFS_HH
#define PPL_TERMINATION_DEFS_HH 1

#include "termination_types.hh"

#include "Generator_types.hh"
#include "C_Polyhedron_types.hh"
#include "NNC_Polyhedron_types.hh"
#include "Constraint_System_types.hh"

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Provides shared constraint encodings for affine ranking synthesis.
*/
#endif
/*!
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001513
*/
class Termination_Helpers {
public:
  /*! \brief
    Tests feasibility of the aligned before/after conjunction.

    The before-state constraints must already be known satisfiable. Returns
    early for a sufficient surjectivity certificate; otherwise aligns the
    old coordinates and tests the exact conjunction, retaining strict
    inequalities.

    @satisfies PPL-SPEC-001513
  */
  static bool pair_constraints_are_satisfiable(const Constraint_System& before,
                                       const Constraint_System& after);
  /*! \brief
    Computes the PR coefficient space from paired closed descriptions.

    Requires dimensions n and 2n, non-strict inequality inputs, and a
    nonempty aligned transition relation. Projects the strict multiplier
    certificate onto slopes, then adds the unrestricted constant coordinate.
    Preserves generator types, including closure points, when applying the
    coefficient map.
  */
  static void
  all_affine_ranking_functions_PR(const Constraint_System& cs_before,
                                  const Constraint_System& cs_after,
                                  NNC_Polyhedron& mu_space);
  /*! \brief
    Finds one PR ranking witness for paired closed descriptions.

    On true, assigns slopes obtained from a feasible multiplier point and a
    zero additive constant. The positive witness divisor may be omitted
    because positive scaling preserves PR ranking properties. Returns false
    without replacing the witness when no certificate is found.
  */
  static bool
  one_affine_ranking_function_PR(const Constraint_System& cs_before,
                                 const Constraint_System& cs_after,
                                 Generator& mu);
  /*! \brief
    Finds one PR ranking witness for a single closed transition description.

    Requires an even input dimension with after coordinates first and only
    non-strict inequalities. Maps the second multiplier block to slopes and
    selects zero for the constant; leaves the witness unchanged on false.
  */
  static bool
  one_affine_ranking_function_PR_original(const Constraint_System& cs,
                                          Generator& mu);
  /*! \brief
    Computes the original PR coefficient space for a nonempty closed
    transition.

    Projects out the first multiplier block, maps the remaining generators
    to slope tuples without losing strict boundaries, and adds an
    unrestricted constant coordinate. The public caller handles an empty
    relation before invoking this helper.
  */
  static void
  all_affine_ranking_functions_PR_original(const Constraint_System& cs,
                                           NNC_Polyhedron& mu_space);

  /*! \brief
    Aligns and relaxes paired transition constraints in an empty output
    system.

    Relaxes strict rows to non-strict inequalities and expands equalities,
    with after coordinates first and before coordinates last. Separate
    relaxation need not preserve emptiness of the aligned conjunction; use
    the emptiness-preserving helper for complete coefficient spaces.
  */
  template <typename PSET>
  static void
  assign_all_inequalities_approximation(const PSET& pset_before,
                                        const PSET& pset_after,
                                        Constraint_System& cs);
  /*! \brief
    Builds a closed transition relaxation while preserving conjunction
    emptiness.

    Requires aligned input dimensions and a separate empty output. Strict
    constraints are retained until feasibility of the conjunction is
    established, unless a sufficient surjectivity certificate already proves
    it. Returns true only when nonemptiness is known; false can also mean
    that it remains uncertified.
  */
  template <typename PSET>
  static bool
  assign_all_inequalities_approximation_preserving_emptiness
    (const PSET& pset_before, const PSET& pset_after, Constraint_System& cs);
}; // class Termination_Helpers

//! \name Functions for the Synthesis of Linear Rankings
//@{

/*! \ingroup PPL_CXX_interface
    \brief
  Termination test using an improvement of the method by Mesnard and
  Serebrenik \ref BMPZ10 "[BMPZ10]".

  \tparam PSET
  Any pointset supported by the PPL that provides the
  <CODE>minimized_constraints()</CODE> method.

  \param pset
  A pointset approximating the behavior of a loop whose termination
  is being analyzed.  The variables indices are allocated as follows:
  - \f$ x'_1, \ldots, x'_n \f$ go onto space dimensions
    \f$ 0, \ldots, n-1 \f$,
  - \f$ x_1, \ldots, x_n \f$ go onto space dimensions
    \f$ n, \ldots, 2n-1 \f$,
  .
  where unprimed variables represent the values of the loop-relevant
  program variables before the update performed in the loop body,
  and primed variables represent the values of those program variables
  after the update.

  \return
  A value of \c true certifies termination for every loop whose transitions
  are contained in \p pset. A value of \c false is inconclusive about
  termination.
  Failure to find an affine ranking function is inconclusive even when
  the input precisely describes the loop: termination may require a
  different kind of ranking function.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001507
*/
template <typename PSET>
bool
termination_test_MS(const PSET& pset);

/*! \ingroup PPL_CXX_interface
    \brief
  Termination test using an improvement of the method by Mesnard and
  Serebrenik \ref BMPZ10 "[BMPZ10]".

  \tparam PSET
  Any pointset supported by the PPL that provides the
  <CODE>minimized_constraints()</CODE> method.

  \param pset_before
  A pointset approximating the values of loop-relevant variables
  <EM>before</EM> the update performed in the loop body that is being
  analyzed.  The variables indices are allocated as follows:
  - \f$ x_1, \ldots, x_n \f$ go onto space dimensions
    \f$ 0, \ldots, n-1 \f$.

  \param pset_after
  A pointset approximating the values of loop-relevant variables
  <EM>after</EM> the update performed in the loop body that is being
  analyzed.  The variables indices are allocated as follows:
  - \f$ x'_1, \ldots, x'_n \f$ go onto space dimensions
    \f$ 0, \ldots, n-1 \f$,
  - \f$ x_1, \ldots, x_n \f$ go onto space dimensions
    \f$ n, \ldots, 2n-1 \f$,

  Note that unprimed variables represent the values of the loop-relevant
  program variables before the update performed in the loop body,
  and primed variables represent the values of those program variables
  after the update.  Note also that unprimed variables are assigned
  to different space dimensions in \p pset_before and \p pset_after.

  \return
  A value of \c true certifies termination for every loop whose transitions
  satisfy the aligned conjunction of \p pset_before and \p pset_after.
  A value of \c false is inconclusive about termination.
  Failure to find an affine ranking function is inconclusive even when
  the inputs precisely describe the loop: termination may require a
  different kind of ranking function.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001507
*/
template <typename PSET>
bool
termination_test_MS_2(const PSET& pset_before, const PSET& pset_after);

/*! \ingroup PPL_CXX_interface
    \brief
  Termination test with witness ranking function using an improvement
  of the method by Mesnard and Serebrenik \ref BMPZ10 "[BMPZ10]".

  \tparam PSET
  Any pointset supported by the PPL that provides the
  <CODE>minimized_constraints()</CODE> method.

  \param pset
  A pointset approximating the behavior of a loop whose termination
  is being analyzed.  The variables indices are allocated as follows:
  - \f$ x'_1, \ldots, x'_n \f$ go onto space dimensions
    \f$ 0, \ldots, n-1 \f$,
  - \f$ x_1, \ldots, x_n \f$ go onto space dimensions
    \f$ n, \ldots, 2n-1 \f$,
  .
  where unprimed variables represent the values of the loop-relevant
  program variables before the update performed in the loop body,
  and primed variables represent the values of those program variables
  after the update.

  \param mu
  When <CODE>true</CODE> is returned, this is assigned a point
  of space dimension \f$ n+1 \f$ encoding one (not further specified)
  affine ranking function for the loop being analyzed.
  The ranking function is of the form \f$ \mu_0 + \sum_{i=1}^n \mu_i x_i \f$
  where \f$ \mu_0, \mu_1, \ldots, \mu_n \f$ are the coefficients
  of \p mu corresponding to the space dimensions \f$ n, 0, \ldots, n-1 \f$,
  respectively.

  \return
  A value of \c true certifies termination for every loop whose transitions
  are contained in \p pset. A value of \c false is inconclusive about
  termination.
  Failure to find an affine ranking function is inconclusive even when
  the input precisely describes the loop: termination may require a
  different kind of ranking function.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001508
*/
template <typename PSET>
bool
one_affine_ranking_function_MS(const PSET& pset, Generator& mu);

/*! \ingroup PPL_CXX_interface
    \brief
  Termination test with witness ranking function using an improvement
  of the method by Mesnard and Serebrenik \ref BMPZ10 "[BMPZ10]".

  \tparam PSET
  Any pointset supported by the PPL that provides the
  <CODE>minimized_constraints()</CODE> method.

  \param pset_before
  A pointset approximating the values of loop-relevant variables
  <EM>before</EM> the update performed in the loop body that is being
  analyzed.  The variables indices are allocated as follows:
  - \f$ x_1, \ldots, x_n \f$ go onto space dimensions
    \f$ 0, \ldots, n-1 \f$.

  \param pset_after
  A pointset approximating the values of loop-relevant variables
  <EM>after</EM> the update performed in the loop body that is being
  analyzed.  The variables indices are allocated as follows:
  - \f$ x'_1, \ldots, x'_n \f$ go onto space dimensions
    \f$ 0, \ldots, n-1 \f$,
  - \f$ x_1, \ldots, x_n \f$ go onto space dimensions
    \f$ n, \ldots, 2n-1 \f$,

  Note that unprimed variables represent the values of the loop-relevant
  program variables before the update performed in the loop body,
  and primed variables represent the values of those program variables
  after the update.  Note also that unprimed variables are assigned
  to different space dimensions in \p pset_before and \p pset_after.

  \param mu
  When <CODE>true</CODE> is returned, this is assigned a point
  of space dimension \f$ n+1 \f$ encoding one (not further specified)
  affine ranking function for the loop being analyzed.
  The ranking function is of the form \f$ \mu_0 + \sum_{i=1}^n \mu_i x_i \f$
  where \f$ \mu_0, \mu_1, \ldots, \mu_n \f$ are the coefficients
  of \p mu corresponding to the space dimensions \f$ n, 0, \ldots, n-1 \f$,
  respectively.

  \return
  A value of \c true certifies termination for every loop whose transitions
  satisfy the aligned conjunction of \p pset_before and \p pset_after.
  A value of \c false is inconclusive about termination.
  Failure to find an affine ranking function is inconclusive even when
  the inputs precisely describe the loop: termination may require a
  different kind of ranking function.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001508
*/
template <typename PSET>
bool
one_affine_ranking_function_MS_2(const PSET& pset_before,
                                 const PSET& pset_after,
                                 Generator& mu);

/*! \ingroup PPL_CXX_interface
    \brief
  Termination test with ranking function space using an improvement
  of the method by Mesnard and Serebrenik \ref BMPZ10 "[BMPZ10]".

  \tparam PSET
  Any pointset supported by the PPL that provides the
  <CODE>minimized_constraints()</CODE> method.

  \param pset
  A pointset approximating the behavior of a loop whose termination
  is being analyzed.  The variables indices are allocated as follows:
  - \f$ x'_1, \ldots, x'_n \f$ go onto space dimensions
    \f$ 0, \ldots, n-1 \f$,
  - \f$ x_1, \ldots, x_n \f$ go onto space dimensions
    \f$ n, \ldots, 2n-1 \f$,
  .
  where unprimed variables represent the values of the loop-relevant
  program variables before the update performed in the loop body,
  and primed variables represent the values of those program variables
  after the update.

  \param mu_space
  This is assigned a closed polyhedron of space dimension \f$ n+1 \f$
  representing all normalized affine ranking functions for the rational
  transition relation described by the constraints returned by \p pset.
  A normalized ranking function satisfies \f$ f(x)-f(x') \geq 1 \f$
  and \f$ f(x) \geq 0 \f$ for every transition.
  These ranking functions are of the form
  \f$ \mu_0 + \sum_{i=1}^n \mu_i x_i \f$
  where \f$ \mu_0, \mu_1, \ldots, \mu_n \f$ identify any point of the
  \p mu_space polyhedron.
  The variables \f$ \mu_0, \mu_1, \ldots, \mu_n \f$
  correspond to the space dimensions of \p mu_space
  \f$ n, 0, \ldots, n-1 \f$, respectively.
  If the transition relation is empty, \p mu_space is the universe.
  Strict inequalities are preserved when deciding emptiness; for a nonempty
  relation the two non-strict obligations also hold on its closure.
  An empty \p mu_space means that no normalized affine ranking function
  exists.  This is inconclusive for termination, even for an exact input.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001509
*/
template <typename PSET>
void
all_affine_ranking_functions_MS(const PSET& pset, C_Polyhedron& mu_space);

/*! \ingroup PPL_CXX_interface
    \brief
  Termination test with ranking function space using an improvement
  of the method by Mesnard and Serebrenik \ref BMPZ10 "[BMPZ10]".

  \tparam PSET
  Any pointset supported by the PPL that provides the
  <CODE>minimized_constraints()</CODE> method.

  \param pset_before
  A pointset approximating the values of loop-relevant variables
  <EM>before</EM> the update performed in the loop body that is being
  analyzed.  The variables indices are allocated as follows:
  - \f$ x_1, \ldots, x_n \f$ go onto space dimensions
    \f$ 0, \ldots, n-1 \f$.

  \param pset_after
  A pointset approximating the values of loop-relevant variables
  <EM>after</EM> the update performed in the loop body that is being
  analyzed.  The variables indices are allocated as follows:
  - \f$ x'_1, \ldots, x'_n \f$ go onto space dimensions
    \f$ 0, \ldots, n-1 \f$,
  - \f$ x_1, \ldots, x_n \f$ go onto space dimensions
    \f$ n, \ldots, 2n-1 \f$,

  Note that unprimed variables represent the values of the loop-relevant
  program variables before the update performed in the loop body,
  and primed variables represent the values of those program variables
  after the update.  Note also that unprimed variables are assigned
  to different space dimensions in \p pset_before and \p pset_after.

  \param mu_space
  This is assigned a closed polyhedron of space dimension \f$ n+1 \f$
  representing all normalized affine ranking functions for the rational
  transition relation described by the two inputs' minimized_constraints().
  A normalized ranking function satisfies \f$ f(x)-f(x') \geq 1 \f$
  and \f$ f(x) \geq 0 \f$ for every transition.
  These ranking functions are of the form
  \f$ \mu_0 + \sum_{i=1}^n \mu_i x_i \f$
  where \f$ \mu_0, \mu_1, \ldots, \mu_n \f$ identify any point of the
  \p mu_space polyhedron.
  The variables \f$ \mu_0, \mu_1, \ldots, \mu_n \f$
  correspond to the space dimensions of \p mu_space
  \f$ n, 0, \ldots, n-1 \f$, respectively.
  The transition relation is the conjunction of the constraints from
  both inputs, with the before coordinates shifted as specified above.
  If this relation is empty, \p mu_space is the universe, including when
  neither input is empty.  Strict inequalities are preserved when deciding
  emptiness; for a nonempty relation the two non-strict obligations also
  hold on its closure.  An empty \p mu_space means that no normalized affine
  ranking function exists.  This is inconclusive for termination, even
  for exact inputs.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001509
*/
template <typename PSET>
void
all_affine_ranking_functions_MS_2(const PSET& pset_before,
                                  const PSET& pset_after,
                                  C_Polyhedron& mu_space);

/*! \ingroup PPL_CXX_interface
    \brief
  Computes the spaces of affine \e quasi ranking functions
  using an improvement of the method by Mesnard and Serebrenik
  \ref BMPZ10 "[BMPZ10]".

  \tparam PSET
  Any pointset supported by the PPL that provides the
  <CODE>minimized_constraints()</CODE> method.

  \param pset
  A pointset approximating the behavior of a loop whose termination
  is being analyzed.  The variables indices are allocated as follows:
  - \f$ x'_1, \ldots, x'_n \f$ go onto space dimensions
    \f$ 0, \ldots, n-1 \f$,
  - \f$ x_1, \ldots, x_n \f$ go onto space dimensions
    \f$ n, \ldots, 2n-1 \f$,
  .
  where unprimed variables represent the values of the loop-relevant
  program variables before the update performed in the loop body,
  and primed variables represent the values of those program variables
  after the update.

  \param decreasing_mu_space
  This is assigned a closed polyhedron of space dimension \f$ n+1 \f$
  representing all affine functions satisfying
  \f$ f(x)-f(x') \geq 1 \f$ on every transition described by the
  input constraints.  The additive constant is unrestricted.

  \param bounded_mu_space
  This is assigned a closed polyhedron of space dimension \f$ n+1 \f$
  representing all affine functions satisfying \f$ f(x) \geq 0 \f$
  before every transition described by the input constraints.
  This is the normalized nonnegative component, rather than the space of
  all functions with an arbitrary finite lower bound.

  These quasi-ranking functions are of the form
  \f$ \mu_0 + \sum_{i=1}^n \mu_i x_i \f$
  where \f$ \mu_0, \mu_1, \ldots, \mu_n \f$ identify any point of the
  \p decreasing_mu_space and \p bounded_mu_space polyhedrons.
  The variables \f$ \mu_0, \mu_1, \ldots, \mu_n \f$
  correspond to the space dimensions \f$ n, 0, \ldots, n-1 \f$, respectively.
  The rational transition relation is described by the constraints returned
  by \p pset.  If it is empty, both output spaces
  are the universe.  Strict inequalities are preserved when deciding
  emptiness; for a nonempty relation the two non-strict obligations also
  hold on its closure.  The zero affine function always belongs to
  \p bounded_mu_space.  The intersection of the two outputs is the space
  of normalized affine ranking functions.  An empty intersection means
  that no such function exists; it does not prove nontermination.
  The two output parameters must refer to distinct objects.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001510
*/
template <typename PSET>
void
all_affine_quasi_ranking_functions_MS(const PSET& pset,
                                      C_Polyhedron& decreasing_mu_space,
                                      C_Polyhedron& bounded_mu_space);

/*! \ingroup PPL_CXX_interface
    \brief
  Computes the spaces of affine \e quasi ranking functions
  using an improvement of the method by Mesnard and Serebrenik
  \ref BMPZ10 "[BMPZ10]".

  \tparam PSET
  Any pointset supported by the PPL that provides the
  <CODE>minimized_constraints()</CODE> method.

  \param pset_before
  A pointset approximating the values of loop-relevant variables
  <EM>before</EM> the update performed in the loop body that is being
  analyzed.  The variables indices are allocated as follows:
  - \f$ x_1, \ldots, x_n \f$ go onto space dimensions
    \f$ 0, \ldots, n-1 \f$.

  \param pset_after
  A pointset approximating the values of loop-relevant variables
  <EM>after</EM> the update performed in the loop body that is being
  analyzed.  The variables indices are allocated as follows:
  - \f$ x'_1, \ldots, x'_n \f$ go onto space dimensions
    \f$ 0, \ldots, n-1 \f$,
  - \f$ x_1, \ldots, x_n \f$ go onto space dimensions
    \f$ n, \ldots, 2n-1 \f$,

  Note that unprimed variables represent the values of the loop-relevant
  program variables before the update performed in the loop body,
  and primed variables represent the values of those program variables
  after the update.  Note also that unprimed variables are assigned
  to different space dimensions in \p pset_before and \p pset_after.

  \param decreasing_mu_space
  This is assigned a closed polyhedron of space dimension \f$ n+1 \f$
  representing all affine functions satisfying
  \f$ f(x)-f(x') \geq 1 \f$ on every transition described by the
  input constraints.  The additive constant is unrestricted.

  \param bounded_mu_space
  This is assigned a closed polyhedron of space dimension \f$ n+1 \f$
  representing all affine functions satisfying \f$ f(x) \geq 0 \f$
  before every transition described by the input constraints.
  This is the normalized nonnegative component, rather than the space of
  all functions with an arbitrary finite lower bound.

  These ranking functions are of the form
  \f$ \mu_0 + \sum_{i=1}^n \mu_i x_i \f$
  where \f$ \mu_0, \mu_1, \ldots, \mu_n \f$ identify any point of the
  \p decreasing_mu_space and \p bounded_mu_space polyhedrons.
  The variables \f$ \mu_0, \mu_1, \ldots, \mu_n \f$
  correspond to the space dimensions \f$ n, 0, \ldots, n-1 \f$, respectively.
  The rational transition relation is the conjunction of the constraints
  returned by both inputs' minimized_constraints(), with the before
  coordinates shifted as specified above.  If this relation is empty,
  both output spaces are the universe, including when neither input is
  empty.  Strict inequalities are preserved when deciding emptiness; for
  a nonempty relation the two non-strict obligations also hold on its
  closure.  The zero affine function always belongs to
  \p bounded_mu_space.  The intersection of the two outputs is the space
  of normalized affine ranking functions.  An empty intersection means
  that no such function exists; it does not prove nontermination.
  The two output parameters must refer to distinct objects.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001510
*/
template <typename PSET>
void
all_affine_quasi_ranking_functions_MS_2(const PSET& pset_before,
                                        const PSET& pset_after,
                                        C_Polyhedron& decreasing_mu_space,
                                        C_Polyhedron& bounded_mu_space);

/*! \ingroup PPL_CXX_interface
    \brief
  Like termination_test_MS() but using the method by Podelski and
  Rybalchenko \ref BMPZ10 "[BMPZ10]".

  \param pset
  The pointset operand.
  \return
  A value of \c true certifies termination under the selected method's
  assumptions. A value of \c false is inconclusive about termination.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001511
*/
template <typename PSET>
bool
termination_test_PR(const PSET& pset);

/*! \ingroup PPL_CXX_interface
    \brief
  Like termination_test_MS_2() but using an alternative formalization
  of the method by Podelski and Rybalchenko \ref BMPZ10 "[BMPZ10]".

  \param pset_before
  The set describing states before the transition.
  \param pset_after
  The set describing states after the transition.
  \return
  A value of \c true certifies termination under the selected method's
  assumptions. A value of \c false is inconclusive about termination.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001511
*/
template <typename PSET>
bool
termination_test_PR_2(const PSET& pset_before, const PSET& pset_after);

/*! \ingroup PPL_CXX_interface
    \brief
  Like one_affine_ranking_function_MS() but using the method by Podelski
  and Rybalchenko \ref BMPZ10 "[BMPZ10]".

  \param pset
  The pointset operand.
  \param mu
  On success, a point encoding the affine ranking-function coefficients
  in the same order as for one_affine_ranking_function_MS(). A normal
  \c false result leaves \p mu unchanged.
  \return
  A value of \c true means an affine ranking function was found and stored.
  A value of \c false is inconclusive about termination.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001512
*/
template <typename PSET>
bool
one_affine_ranking_function_PR(const PSET& pset, Generator& mu);

/*! \ingroup PPL_CXX_interface
    \brief
  Like one_affine_ranking_function_MS_2() but using an alternative
  formalization of the method by Podelski and Rybalchenko
  \ref BMPZ10 "[BMPZ10]".

  \param pset_before
  The set describing states before the transition.
  \param pset_after
  The set describing states after the transition.
  \param mu
  On success, a point encoding the affine ranking-function coefficients
  in the same order as for one_affine_ranking_function_MS(). A normal
  \c false result leaves \p mu unchanged.
  \return
  A value of \c true means an affine ranking function was found and stored.
  A value of \c false is inconclusive about termination.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001512
*/
template <typename PSET>
bool
one_affine_ranking_function_PR_2(const PSET& pset_before,
                                 const PSET& pset_after,
                                 Generator& mu);

/*! \ingroup PPL_CXX_interface
    \brief
  Computes the affine ranking function space using the method by Podelski
  and Rybalchenko \ref BMPZ10 "[BMPZ10]".
  The functions have a uniformly positive decrease and a finite lower bound;
  the unit decrease and nonnegative normalization of the MS space are not
  required.  The additive constant is unrestricted.

  \param pset
  The pointset operand.
  \param mu_space
  The space of admissible ranking coefficients.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001513
*/
template <typename PSET>
void
all_affine_ranking_functions_PR(const PSET& pset, NNC_Polyhedron& mu_space);

/*! \ingroup PPL_CXX_interface
    \brief
  Computes the affine ranking function space for two inputs using an
  alternative formalization of the method by Podelski and Rybalchenko
  \ref BMPZ10 "[BMPZ10]".
  The functions have a uniformly positive decrease and a finite lower bound;
  the unit decrease and nonnegative normalization of the MS space are not
  required.  The additive constant is unrestricted.

  \param pset_before
  The set describing states before the transition.
  \param pset_after
  The set describing states after the transition.
  \param mu_space
  The space of admissible ranking coefficients.
*/
/*!
  @satisfies PPL-SPEC-001466
  @satisfies PPL-SPEC-001506
  @satisfies PPL-SPEC-001513
*/
template <typename PSET>
void
all_affine_ranking_functions_PR_2(const PSET& pset_before,
                                  const PSET& pset_after,
                                  NNC_Polyhedron& mu_space);

//@} // Functions for the Synthesis of Linear Rankings

} // namespace Parma_Polyhedra_Library

#include "termination_templates.hh"

#endif // !defined(PPL_TERMINATION_DEFS_HH)

/* Polyhedron class implementation: simplify().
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

#ifndef PPL_POLYHEDRON_SIMPLIFY_TEMPLATES_HH
#define PPL_POLYHEDRON_SIMPLIFY_TEMPLATES_HH 1

#include "Bit_Matrix_defs.hh"
#include "Polyhedron_defs.hh"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <type_traits>
#include <vector>

namespace Parma_Polyhedra_Library {

/*!
  \return
  The rank of \p sys.

  \param sys
  The system to simplify: it will be modified;

  \param sat
  The saturation matrix corresponding to \p sys.

  \p sys may be modified by swapping some of its rows and by possibly
  removing some of them, if they turn out to be redundant.

  If \p sys is a system of constraints, then the rows of \p sat are
  indexed by constraints and its columns are indexed by generators;
  otherwise, if \p sys is a system of generators, then the rows of
  \p sat are indexed by generators and its columns by constraints.

  Given a system of constraints or a system of generators, this function
  simplifies it using Gauss' elimination method (to remove redundant
  equalities/lines), deleting redundant inequalities/rays/points and
  making back-substitution.
  The explanation that follows assumes that \p sys is a system of
  constraints. For the case when \p sys is a system of generators,
  a similar explanation can be obtain by applying duality.

  The explanation relies on the notion of <EM>redundancy</EM>.
  (See the Introduction.)

  First we make some observations that can help the reader
  in understanding the function:

  Proposition: An inequality that is saturated by all the generators
  can be transformed to an equality.

  In fact, by combining any number of generators that saturate the
  constraints, we obtain a generator that saturates the constraints too:
  \f[
    \langle \vect{c}, \vect{r}_1 \rangle = 0 \land
    \langle \vect{c}, \vect{r}_2 \rangle = 0
    \Rightarrow
    \langle \vect{c}, (\lambda_1 \vect{r}_1 + \lambda_2 \vect{r}_2) \rangle =
    \lambda_1 \langle \vect{c}, \vect{r}_1 \rangle
    + \lambda_2 \langle \vect{c}, \vect{r}_2 \rangle
    = 0,
  \f]
  where \f$\lambda_1, \lambda_2\f$ can be any real number.
  @satisfies PPL-SPEC-001049 Preserves source constraints across interrupted equality rewrites when enabled. */
template <typename Linear_System1, bool preserve_on_failure>
dimension_type
Polyhedron::simplify(Linear_System1& sys, Bit_Matrix& sat) {
  /*! \brief Preserves the authoritative conjunction before equality rewrites.

    A checkpoint is taken only when the existing equality discovery first
    reaches a possible coefficient rewrite. Exceptional exit restores row
    ownership and metadata without allocating or invoking invariant checks.
    Completed inequality deletions preserve the conjunction individually and
    need no checkpoint. The normal exit releases the retained original rows.

    @satisfies PPL-SPEC-001049
  */
  struct Constraint_Checkpoint {
    Linear_System1* target = nullptr;
    std::optional<Linear_System1> saved;

    /*! \brief Retains the unmodified row system before its first rewrite.
        The supplied system is authoritative and nonpending.
    */
    void preserve(Linear_System1& source) {
      (void) saved.emplace(source);
      target = &source;
    }

    //! Releases recovery after the simplified system has been completed.
    void release() noexcept {
      target = nullptr;
    }

    /*! \brief Restores the saved conjunction on an exceptional exit.

      Row-vector swap exchanges ownership only. All remaining writes copy
      scalar metadata; the discarded partial rows remain safely destructible.
    */
    ~Constraint_Checkpoint() noexcept {
      if (target != nullptr) {
        auto& current = target->sys;
        auto& original = saved->sys;
        current.rows.m_swap(original.rows);
        current.space_dimension_ = original.space_dimension_;
        current.row_topology = original.row_topology;
        current.index_first_pending = original.index_first_pending;
        current.sorted = original.sorted;
        current.representation_ = original.representation_;
      }
    }
  };
  struct No_Checkpoint {};
  [[maybe_unused]] std::conditional_t<preserve_on_failure,
                                      Constraint_Checkpoint, No_Checkpoint>
    checkpoint;

  dimension_type num_rows = sys.num_rows();
  const dimension_type num_cols_sat = sat.num_columns();

  using std::swap;

  // Looking for the first inequality in `sys'.
  dimension_type num_lines_or_equalities = 0;
  while (num_lines_or_equalities < num_rows
         && sys[num_lines_or_equalities].is_line_or_equality()) {
    ++num_lines_or_equalities;
  }

  // `num_saturators[i]' will contain the number of generators
  // that saturate the constraint `sys[i]'.
  if (num_rows > simplify_num_saturators_size) {
    delete [] simplify_num_saturators_p;
    simplify_num_saturators_p = nullptr;
    simplify_num_saturators_size = 0;
    const size_t max_size
      = std::numeric_limits<size_t>::max() / sizeof(dimension_type);
    const size_t new_size = compute_capacity(num_rows, max_size);
    simplify_num_saturators_p = new dimension_type[new_size];
    simplify_num_saturators_size = new_size;
  }
  dimension_type* const num_saturators = simplify_num_saturators_p;

  // Secure every new workspace allocation before equality discovery or
  // row removal. With at most one entry inequality no independence relation
  // can be tested, and promotions/pruning can only decrease that number.
  std::vector<dimension_type> independence_order;
  std::vector<unsigned char> independence_redundant;
  if (num_rows - num_lines_or_equalities >= 2) {
    independence_order.resize(num_rows);
    independence_redundant.resize(num_rows, 0);
  }

  bool sys_sorted = sys.is_sorted();

  if constexpr (preserve_on_failure) {
    if (num_lines_or_equalities != 0) {
      checkpoint.preserve(sys);
    }
  }

  // Computing the number of saturators for each inequality,
  // possibly identifying and swapping those that happen to be
  // equalities (see Proposition above).
  for (dimension_type i = num_lines_or_equalities; i < num_rows; ++i) {
    if (sat[i].empty()) {
      if constexpr (preserve_on_failure) {
        if (num_lines_or_equalities == 0) {
          checkpoint.preserve(sys);
        }
      }
      // The constraint `sys_rows[i]' is saturated by all the generators.
      // Thus, either it is already an equality or it can be transformed
      // to an equality (see Proposition above).
      sys.sys.rows[i].set_is_line_or_equality();
      // Note: simple normalization already holds.
      sys.sys.rows[i].sign_normalize();
      // We also move it just after all the other equalities,
      // so that system `sys_rows' keeps its partial sortedness.
      if (i != num_lines_or_equalities) {
        sys.sys.rows[i].m_swap(sys.sys.rows[num_lines_or_equalities]);
        swap(sat[i], sat[num_lines_or_equalities]);
        num_saturators[i] = num_saturators[num_lines_or_equalities];
      }
      ++num_lines_or_equalities;
      // `sys' is no longer sorted.
      sys_sorted = false;
    }
    else {
      // There exists a generator which does not saturate `sys[i]',
      // so that `sys[i]' is indeed an inequality.
      // We store the number of its saturators.
      num_saturators[i] = num_cols_sat - sat[i].count_ones();
    }
  }

  sys.set_sorted(sys_sorted);
  PPL_ASSERT(sys.OK());

  // At this point, all the equalities of `sys' (included those
  // inequalities that we just transformed to equalities) have
  // indexes between 0 and `num_lines_or_equalities' - 1,
  // which is the property needed by method gauss().
  // We can simplify the system of equalities, obtaining the rank
  // of `sys' as result.
  const dimension_type rank = sys.gauss(num_lines_or_equalities);

  // Now the irredundant equalities of `sys' have indexes from 0
  // to `rank' - 1, whereas the equalities having indexes from `rank'
  // to `num_lines_or_equalities' - 1 are all redundant.
  // (The inequalities in `sys' have been left untouched.)
  // The rows containing equalities are not sorted.

  if (rank < num_lines_or_equalities) {
    // We identified some redundant equalities.
    // Moving them at the bottom of `sys':
    // - index `redundant' runs through the redundant equalities
    // - index `erasing' identifies the first row that should
    //   be erased after this loop.
    // Note that we exit the loop either because we have removed all
    // redundant equalities or because we have moved all the
    // inequalities.
    {
      dimension_type redundant = rank;
      for (dimension_type erasing = num_rows;
           (redundant < num_lines_or_equalities) && (erasing > num_lines_or_equalities); ) {
        --erasing;
        sys.remove_row(redundant);
        swap(sat[redundant], sat[erasing]);
        num_saturators[redundant] = num_saturators[erasing];
        ++redundant;
      }
    }
    // Adjusting the value of `num_rows' to the number of meaningful
    // rows of `sys': `num_lines_or_equalities' - `rank' is the number of
    // redundant equalities moved to the bottom of `sys', which are
    // no longer meaningful.
    num_rows -= num_lines_or_equalities - rank;

    // If the above loop exited because it moved all inequalities, it may not
    // have removed all the rendundant rows.
    sys.remove_trailing_rows(sys.num_rows() - num_rows);

    PPL_ASSERT(sys.num_rows() == num_rows);

    sat.remove_trailing_rows(num_lines_or_equalities - rank);

    // Adjusting the value of `num_lines_or_equalities'.
    num_lines_or_equalities = rank;
  }

  const dimension_type old_num_rows = sys.num_rows();

  // Now we use the definition of redundancy (given in the Introduction)
  // to remove redundant inequalities.

  // First we check the saturation rule, which provides a necessary
  // condition for an inequality to be irredundant (i.e., it provides
  // a sufficient condition for identifying redundant inequalities).
  // Let
  //
  //   num_saturators[i] = num_sat_lines[i] + num_sat_rays_or_points[i],
  //   dim_lin_space = num_irredundant_lines,
  //   dim_ray_space
  //     = dim_vector_space - num_irredundant_equalities - dim_lin_space
  //     = num_columns - 1 - num_lines_or_equalities - dim_lin_space,
  //   min_sat_rays_or_points = dim_ray_space.
  //
  // An inequality saturated by less than `dim_ray_space' _rays/points_
  // is redundant. Thus we have the implication
  //
  //   (num_saturators[i] - num_sat_lines[i] < dim_ray_space)
  //      ==>
  //        redundant(sys[i]).
  //
  // Moreover, since every line saturates all inequalities, we also have
  //     dim_lin_space = num_sat_lines[i]
  // so that we can rewrite the condition above as follows:
  //
  //   (num_saturators[i] < num_columns - num_lines_or_equalities - 1)
  //      ==>
  //        redundant(sys[i]).
  //
  const dimension_type sys_num_columns
    = (sys.topology() == NECESSARILY_CLOSED) ? (sys.space_dimension() + 1)
                                           : (sys.space_dimension() + 2);
  const dimension_type min_saturators
    = sys_num_columns - num_lines_or_equalities - 1;
  for (dimension_type i = num_lines_or_equalities; i < num_rows; ) {
    if (num_saturators[i] < min_saturators) {
      // The inequality `sys[i]' is redundant.
      --num_rows;
      sys.remove_row(i);
      swap(sat[i], sat[num_rows]);
      swap(num_saturators[i], num_saturators[num_rows]);
    }
    else {
      ++i;
    }
  }

  // Non-saturation bits encode the independence relation.  If B_j is a
  // proper subset of B_i, then j has strictly more saturators than i.
  // Equal-cardinality rows can only cover one another when they are equal.
  // Plan on immutable owner indices, deduplicating each cardinality group
  // once and looking for strict witnesses only in earlier retained groups.
  if (num_rows - num_lines_or_equalities >= 2) {
    const dimension_type planning_num_rows = num_rows;
    const dimension_type num_inequalities
      = planning_num_rows - num_lines_or_equalities;
    for (dimension_type k = 0; k != num_inequalities; ++k) {
      independence_order[k] = num_lines_or_equalities + k;
    }

    constexpr unsigned int comparisons_per_abandon_check = 1024;
    unsigned int comparisons_until_check = comparisons_per_abandon_check;
    const auto check_abandon = [&comparisons_until_check]() {
      if (--comparisons_until_check == 0) {
        comparisons_until_check = comparisons_per_abandon_check;
        maybe_abandon();
      }
    };
    maybe_abandon();
    std::sort(independence_order.begin(),
              independence_order.begin() + num_inequalities,
              [&sat, num_saturators, &check_abandon]
              (dimension_type i, dimension_type j) {
                check_abandon();
                if (num_saturators[i] != num_saturators[j]) {
                  return num_saturators[i] > num_saturators[j];
                }
                const int relation = compare(sat[i], sat[j]);
                return relation < 0 || (relation == 0 && i < j);
              });

    // Compact retained representatives into the already consumed prefix of
    // the same index vector: writes never reach an unread sorted index.
    dimension_type retained_end = 0;
    dimension_type next = 0;
    while (next != num_inequalities) {
      const dimension_type group_count
        = num_saturators[independence_order[next]];
      const dimension_type higher_end = retained_end;
      dimension_type previous = planning_num_rows;
      do {
        const dimension_type i = independence_order[next++];
        check_abandon();
        if (previous != planning_num_rows && sat[previous] == sat[i]) {
          independence_redundant[i] = 1;
          continue;
        }
        previous = i;
        bool redundant = false;
        for (dimension_type k = 0; k != higher_end; ++k) {
          check_abandon();
          if (subset_or_equal(sat[independence_order[k]], sat[i])) {
            redundant = true;
            break;
          }
        }
        if (redundant) {
          independence_redundant[i] = 1;
        }
        else {
          independence_order[retained_end++] = i;
        }
      } while (next != num_inequalities
               && num_saturators[independence_order[next]] == group_count);
    }

    // No indexed key is consulted after this final cancellation point.
    // Delete original positions from high to low: swap-last removal cannot
    // move a row into a smaller position whose mark is still to be visited.
    // Each source removal, saturation swap and count swap stays coupled;
    // there is no allocation or cancellation point between these operations.
    maybe_abandon();
    for (dimension_type i = planning_num_rows;
         i > num_lines_or_equalities; ) {
      --i;
      if (independence_redundant[i] != 0) {
        --num_rows;
        sys.remove_row(i);
        swap(sat[i], sat[num_rows]);
        swap(num_saturators[i], num_saturators[num_rows]);
      }
    }
  }

  // Here we physically remove the `sat' rows corresponding to the redundant
  // inequalities previously removed from `sys'.
  sat.remove_trailing_rows(old_num_rows - num_rows);

  // At this point the first `num_lines_or_equalities' rows of 'sys'
  // represent the irredundant equalities, while the remaining rows
  // (i.e., those having indexes from `num_lines_or_equalities' to
  // `num_rows' - 1) represent the irredundant inequalities.
#ifndef NDEBUG
  // Check if the flag is set (that of the equalities is already set).
  for (dimension_type i = num_lines_or_equalities; i < num_rows; ++i) {
    PPL_ASSERT(sys[i].is_ray_or_point_or_inequality());
  }
#endif

  // Finally, since now the sub-system (of `sys') of the irredundant
  // equalities is in triangular form, we back substitute each
  // variables with the expression obtained considering the equalities
  // starting from the last one.
  sys.back_substitute(num_lines_or_equalities);

  // The returned value is the number of irredundant equalities i.e.,
  // the rank of the sub-system of `sys' containing only equalities.
  // (See the Introduction for definition of lineality space dimension.)
  if constexpr (preserve_on_failure) {
    checkpoint.release();
  }
  return num_lines_or_equalities;
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_POLYHEDRON_SIMPLIFY_TEMPLATES_HH)

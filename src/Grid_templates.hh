/* Grid class implementation: inline functions.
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

#ifndef PPL_GRID_TEMPLATES_HH
#define PPL_GRID_TEMPLATES_HH 1

#include "Grid_Generator_defs.hh"
#include "Grid_Generator_System_defs.hh"
#include "Grid_Generator_System_inlines.hh"
#include "Exact_Arithmetic.hh"
#include <algorithm>
#include <deque>
#include <limits>

namespace Parma_Polyhedra_Library {

template <typename Interval>
Grid::Grid(const Box<Interval>& box, Complexity_Class)
  : con_sys(),
    gen_sys() {
  space_dim = check_space_dimension_overflow(box.space_dimension(),
                                             max_space_dimension(),
                                             "PPL::Grid::",
                                             "Grid(box, from_bounding_box)",
                                             "the space dimension of box "
                                             "exceeds the maximum allowed "
                                             "space dimension");

  if (box.is_empty()) {
    // Empty grid.
    set_empty();
    PPL_ASSERT(OK());
    return;
  }

  if (space_dim == 0) {
    set_zero_dim_univ();
  }
  else {
    // Initialize the space dimension as indicated by the box.
    con_sys.set_space_dimension(space_dim);
    gen_sys.set_space_dimension(space_dim);
    // Add congruences and generators according to `box'.
    PPL_DIRTY_TEMP_COEFFICIENT(l_n);
    PPL_DIRTY_TEMP_COEFFICIENT(l_d);
    PPL_DIRTY_TEMP_COEFFICIENT(u_n);
    PPL_DIRTY_TEMP_COEFFICIENT(u_d);
    gen_sys.insert(grid_point());
    for (dimension_type k = space_dim; k-- > 0; ) {
      const Variable v_k = Variable(k);
      bool closed = false;
      if (box.has_lower_bound(v_k, l_n, l_d, closed)) {
        if (box.has_upper_bound(v_k, u_n, u_d, closed)) {
          if (l_n == u_n && l_d == u_d) {
            // A point interval sets dimension k of every point to a
            // single value.
            con_sys.insert(l_d * v_k == l_n);

            // This is declared here because it may be invalidated
            // by the call to gen_sys.insert() at the end of the loop.
            Grid_Generator& point = gen_sys.sys.rows[0];

            // Scale the point to use as divisor the lcm of the
            // divisors of the existing point and the lower bound.
            const Coefficient& point_divisor = point.divisor();
            gcd_assign(u_n, l_d, point_divisor);
            // `u_n' now holds the gcd.
            exact_div_assign(u_n, point_divisor, u_n);
            // Both divisors are positive: l_d * u_n is their lcm.
            point.scale_to_divisor(l_d * u_n);
            // Set dimension k of the point to the lower bound.
            // point[k + 1] = l_n * point_divisor / gcd(l_d, point_divisor)
            point.expr.set(Variable(k), l_n * u_n);
            PPL_ASSERT(point.OK());

            PPL_ASSERT(gen_sys.sys.OK());

            continue;
          }
        }
      }
      // A universe interval allows any value in dimension k.
      gen_sys.insert(grid_line(v_k));
    }
    // Above this crossover, classify axes from the smaller existing row set.
    //! First dimension using row-set axis classification.
    constexpr dimension_type minimum_axis_classification_dimension = 64;
    if (space_dim >= minimum_axis_classification_dimension) {
      // The box gives independent fixed axes and free coordinate lines.
      // Classify axes using the smaller of those two existing row sets.
      if (con_sys.num_rows() <= gen_sys.num_rows() - 1) {
        dim_kinds.assign(space_dim + 1, LINE);
        for (const Congruence& cg : con_sys.rows) {
          dim_kinds[cg.expression().last_nonzero()] = GEN_VIRTUAL;
        }
      }
      else {
        dim_kinds.assign(space_dim + 1, GEN_VIRTUAL);
        for (dimension_type i = 1; i < gen_sys.num_rows(); ++i) {
          dim_kinds[gen_sys[i].expression().last_nonzero()] = LINE;
        }
      }
      dim_kinds[0] = PARAMETER;
      std::reverse(gen_sys.sys.rows.begin() + 1, gen_sys.sys.rows.end());
      con_sys.insert(Congruence::zero_dim_integrality());
      con_sys.rows.back().expr.set_inhomogeneous_term(Coefficient_one());
      set_congruences_minimized();
      set_generators_minimized();
    }
    else {
      set_congruences_up_to_date();
      set_generators_up_to_date();
    }
  }

  PPL_ASSERT(OK());
}

template <typename Partial_Function>
void
Grid::map_space_dimensions(const Partial_Function& pfunc) {
  if (space_dim == 0) {
    return;
  }

  if (pfunc.has_empty_codomain()) {
    // All dimensions vanish: the grid becomes zero_dimensional.
    if (marked_empty()
        || (!generators_are_up_to_date() && !update_generators())) {
      // Removing all dimensions from the empty grid.
      space_dim = 0;
      set_empty();
    }
    else {
      // Removing all dimensions from a non-empty grid.
      set_zero_dim_univ();
    }

    PPL_ASSERT(OK());
    return;
  }

  dimension_type new_space_dimension = pfunc.max_in_codomain() + 1;

  if (new_space_dimension == space_dim) {
    // The partial function `pfunc' is indeed total and thus specifies
    // a permutation, that is, a renaming of the dimensions.  For
    // maximum efficiency, we will simply permute the columns of the
    // constraint system and/or the generator system.

    // Fixed suffix coordinates cannot participate in another permutation cycle.
    dimension_type cycle_limit = space_dim;
    dimension_type first_image = 0;
    while (cycle_limit > 0) {
      const dimension_type i = cycle_limit - 1;
      if (!pfunc.maps(i, first_image)) {
        throw_invalid_argument("map_space_dimensions(pfunc)",
                               " pfunc is inconsistent");
      }
      if (first_image != i) {
        break;
      }
      --cycle_limit;
    }
    if (cycle_limit == 0) {
      return;
    }

    std::vector<Variable> cycle;
    cycle.reserve(cycle_limit);

    // Used to mark elements as soon as they are inserted in a cycle.
    std::deque<bool> visited(space_dim);

    for (dimension_type i = cycle_limit; i-- > 0; ) {
      if (!visited[i]) {
        dimension_type j = i;
        if (i == cycle_limit - 1) {
          // Reuse the lookup that ended the fixed-suffix scan.
          visited[i] = true;
          cycle.push_back(Variable(i));
          j = first_image;
        }
        do {
          visited[j] = true;
          // The following initialization is only to make the compiler happy.
          dimension_type k = 0;
          if (!pfunc.maps(j, k)) {
            throw_invalid_argument("map_space_dimensions(pfunc)",
                                   " pfunc is inconsistent");
          }
          if (k == j) {
            break;
          }

          cycle.push_back(Variable(j));
          // Go along the cycle.
          j = k;
        } while (!visited[j]);

        // End of cycle.

        // Avoid calling clear_*_minimized() if cycle.size() is less than 2,
        // to improve efficiency.
        if (cycle.size() >= 2) {
          // Permute all that is up-to-date.
          if (congruences_are_up_to_date()) {
            con_sys.permute_space_dimensions(cycle);
            clear_congruences_minimized();
          }

          if (generators_are_up_to_date()) {
            gen_sys.permute_space_dimensions(cycle);
            clear_generators_minimized();
          }
        }

        cycle.clear();
      }
    }

    PPL_ASSERT(OK());
    return;
  }

  // If control gets here, then `pfunc' is not a permutation and some
  // dimensions must be projected away.

  const Grid_Generator_System& old_gensys = grid_generators();

  if (old_gensys.has_no_rows()) {
    // The grid is empty.
    Grid new_grid(new_space_dimension, EMPTY);
    m_swap(new_grid);
    PPL_ASSERT(OK());
    return;
  }

  // Make a local copy of the partial function.
  std::vector<dimension_type> pfunc_maps(space_dim, not_a_dimension());
  for (dimension_type j = space_dim; j-- > 0; ) {
    dimension_type pfunc_j;
    if (pfunc.maps(j, pfunc_j)) {
      pfunc_maps[j] = pfunc_j;
    }
  }

  Grid_Generator_System new_gensys;
  // Set sortedness, for the assertion met via gs::insert.
  new_gensys.set_sorted(false);
  // Get the divisor of the first point.
  Grid_Generator_System::const_iterator i;
  Grid_Generator_System::const_iterator old_gensys_end = old_gensys.end();
  for (i = old_gensys.begin(); i != old_gensys_end; ++i) {
    if (i->is_point()) {
      break;
    }
  }
  PPL_ASSERT(i != old_gensys_end);
  const Coefficient& system_divisor = i->divisor();
  for (i = old_gensys.begin(); i != old_gensys_end; ++i) {
    const Grid_Generator& old_g = *i;
    const Grid_Generator::expr_type old_g_e = old_g.expression();
    Linear_Expression expr;
    expr.set_space_dimension(new_space_dimension);
    bool all_zeroes = true;
    {
      Grid_Generator::expr_type::const_iterator j = old_g_e.begin();
      for (Grid_Generator::expr_type::const_iterator j_end = old_g_e.end();
           j != j_end; ++j) {
        const dimension_type mapped_id = pfunc_maps[j.variable().id()];
        if (mapped_id != not_a_dimension()) {
          add_mul_assign(expr, *j, Variable(mapped_id));
          all_zeroes = false;
        }
      }
    }
    switch (old_g.type()) {
    case Grid_Generator::LINE:
      if (!all_zeroes) {
        new_gensys.insert(grid_line(expr));
      }
      break;
    case Grid_Generator::PARAMETER:
      if (!all_zeroes) {
        new_gensys.insert(parameter(expr, system_divisor));
      }
      break;
    case Grid_Generator::POINT:
      new_gensys.insert(grid_point(expr, old_g.divisor()));
      break;
    }
  }

  Grid new_grid(new_gensys);
  m_swap(new_grid);

  PPL_ASSERT(OK(true));
}

// Needed for converting the congruence or grid_generator system
// to "strong minimal form".
template <typename M>
void
Grid::reduce_reduced(Swapping_Vector<typename M::row_type>& rows,
                     const dimension_type dim,
                     const dimension_type pivot_index,
                     const dimension_type start,
                     const dimension_type end,
                     const Dimension_Kinds& sys_dim_kinds,
                     const bool generators) {
  typedef typename M::row_type M_row_type;

  const M_row_type& pivot = rows[pivot_index];
  const Coefficient& pivot_dim = pivot.expr.get(dim);

  if (pivot_dim == 0) {
    return;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(pivot_dim_half);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  // Preserve truncation toward zero without forming pivot_dim+1 at the
  // positive storage endpoint. Negative pivots retain the old rounding.
  const auto pivot_value = pivot_dim.raw_value();
  using Native = std::remove_cvref_t<decltype(pivot_value)>;
  const auto half = pivot_value / 2;
  const bool odd = pivot_value % 2 != 0;
  const bool increment = (pivot_value > 0 && odd)
    || (pivot_value < 0 && !odd);
  // Division by two and this optional unit increment are representable
  // even at either signed endpoint; no coefficient checks are needed.
  pivot_dim_half.raw_value()
    = static_cast<Native>(half + (increment ? 1 : 0));
#else
  pivot_dim_half = (pivot_dim + 1) / 2;
#endif
  PPL_DIRTY_TEMP_COEFFICIENT(pivot_dim_upper);
  pivot_dim_upper = pivot_dim - pivot_dim_half;
  const Dimension_Kind row_kind = sys_dim_kinds[dim];
  const bool row_is_line_or_equality
    = (row_kind == (generators ? LINE : EQUALITY));

  PPL_DIRTY_TEMP_COEFFICIENT(num_rows_to_subtract);
  PPL_DIRTY_TEMP_COEFFICIENT(row_dim_remainder);
  {
    dimension_type kinds_index = dim;
    for (dimension_type row_index = pivot_index; row_index-- > 0; ) {
      if (generators) {
        --kinds_index;
        // Move over any virtual rows.
        while (sys_dim_kinds[kinds_index] == GEN_VIRTUAL) {
          --kinds_index;
        }
      }
      else {
        ++kinds_index;
        // Move over any virtual rows.
        while (sys_dim_kinds[kinds_index] == CON_VIRTUAL) {
          ++kinds_index;
        }
      }

      // row_kind CONGRUENCE is included as PARAMETER
      if (row_is_line_or_equality
          || ((row_kind == PARAMETER)
              && (sys_dim_kinds[kinds_index] == PARAMETER))) {
        M_row_type& row = rows[row_index];

        const Coefficient& row_dim = row.expr.get(dim);
        // num_rows_to_subtract may be positive or negative.
        num_rows_to_subtract = row_dim / pivot_dim;

        // Ensure that after subtracting num_rows_to_subtract * r_dim
        // from row_dim, -pivot_dim_half < row_dim <= pivot_dim_upper.
        // E.g., if pivot[dim] = 9, then after this reduction
        // -5 < row_dim <= 4.
        row_dim_remainder = row_dim % pivot_dim;
        if (row_dim_remainder < 0) {
          if (row_dim_remainder <= -pivot_dim_half) {
            --num_rows_to_subtract;
          }
        }
        else if ((row_dim_remainder > 0) && (row_dim_remainder > pivot_dim_upper)) {
          ++num_rows_to_subtract;
        }
        else {
          // The remainder is zero or already in the chosen centered range.
        }
        // Subtract num_rows_to_subtract copies of pivot from row i.  Only the
        // entries from dim need to be subtracted, as the preceding
        // entries are all zero.
        // If num_rows_to_subtract is negative, these copies of pivot are
        // added to row i.
        if (num_rows_to_subtract != 0) {
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
#ifdef PPL_CHECKED_INTEGERS
          // Adding one row has no oversized multiplication intermediate.
          // Reuse the sparse merge unless a proper constant needs a residue
          // outside the coefficient range before it can be admitted.
          if (num_rows_to_subtract == -1) {
            bool direct = true;
            if constexpr (std::is_same_v<M_row_type, Congruence>) {
              if (start == 0 && row.modulus() > 0) {
                const Coefficient& shift = pivot.expr.get(0);
                if (shift != 0) {
                  Implementation::Exact_Arithmetic constant(row.expr.get(0));
                  constant.add_product(shift, Coefficient_one());
                  using Native
                    = std::remove_cvref_t<decltype(shift.raw_value())>;
                  direct = constant.is_small()
                    && constant.small_value() >= std::numeric_limits<Native>::min()
                    && constant.small_value() <= std::numeric_limits<Native>::max();
                }
              }
            }
            if (direct) {
              row.expr.linear_combine(pivot.expr, Coefficient_one(),
                                      Coefficient_one(), start, end + 1);
              continue;
            }
          }
#endif
          for (dimension_type index = start; index <= end; ++index) {
            const Coefficient& factor = pivot.expr.get(index);
            if (factor == 0) continue;
            Implementation::Exact_Arithmetic value(row.expr.get(index));
            Implementation::Exact_Arithmetic multiple;
            multiple.add_product(num_rows_to_subtract, factor);
            value.subtract(multiple);
            Coefficient admitted;
            if constexpr (std::is_same_v<M_row_type, Congruence>) {
              // The proper constant alone may be replaced by a residue.
              using Native = std::remove_cvref_t<decltype(admitted.raw_value())>;
              if (index == 0 && row.modulus() > 0
                  && (!value.is_small()
                      || value.small_value() < std::numeric_limits<Native>::min()
                      || value.small_value() > std::numeric_limits<Native>::max())) {
                mpz_class exact, modulus;
                value.export_to(exact);
                assign_r(modulus, row.modulus(), ROUND_NOT_NEEDED);
                mpz_mod(exact.get_mpz_t(), exact.get_mpz_t(), modulus.get_mpz_t());
                assign_r(admitted, exact, ROUND_NOT_NEEDED);
              }
              else value.assign_to(admitted);
            }
            else value.assign_to(admitted);
            row.expr.set(index, admitted);
          }
#else
          row.expr.linear_combine(pivot.expr,
                                  Coefficient_one(), -num_rows_to_subtract,
                                  start, end + 1);
#endif
        }
      }
    }
  }
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_GRID_TEMPLATES_HH)
